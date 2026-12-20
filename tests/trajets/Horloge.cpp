// TR-POS, TR-START, TR-SYNC et TR-MIX. L'oracle emploie les équations
// des côtés du losange et les dates hôte, sans relire les points du produit.
#include "engine/Engine.h"
#include <iostream>
#include <stdexcept>
using namespace sbd;
using Id = ParamId;
using Event = MidiEvent;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

namespace {
constexpr Id pan[]{Id::Op1Pan,Id::Op2Pan,Id::Op3Pan,Id::Op4Pan};
constexpr Id lvl[]{Id::Op1Level,Id::Op2Level,Id::Op3Level,Id::Op4Level};
double worst=0;
long long checked=0;
void near(double actual,double expected) {
  worst=std::max(worst,std::abs(actual-expected));
  ++checked;
  if(!std::isfinite(actual) || !(std::abs(actual-expected)<=1.e-6))
    throw std::runtime_error("observé="+std::to_string(actual)+" attendu="+std::to_string(expected));
}

ScenePaths diamond(int flags=0, int mask=15) {
  ScenePaths p;
  p.flags=std::uint8_t(flags);
  p.mask=std::uint8_t(mask);
  for(unsigned op=0;op<4;++op) if(p.has(op)) for(int i=0;i<256;++i) {
    auto x = i<64 ? i : i<192 ? 128-i : i-256;
    p.loops[op][size_t(i)]={std::uint16_t(16384+x*256),std::uint16_t(std::abs(i-128)*256)};
  }
  CHECK(p.valid());
  return p;
}
struct Pair { double pan,level; };
Pair oracle(double time) {
  auto t=time-std::floor(time);
  return {t<.25?4*t:t<.75?2-4*t:4*t-4,std::abs(1-2*t)};
}
TransportInfo playing(double at=0) {
  TransportInfo t;
  t.hasBpm=t.hasPpq=t.valid=t.playing=t.hasSignature=true;
  t.ppq=at;
  return t;
}
struct Rig {
  std::unique_ptr<Engine> e=std::make_unique<Engine>();
  std::uint64_t revision=0;
  TransportInfo host{};
  float l[4097]{},r[4097]{};
  Rig(const ScenePaths& p, int rate=48000, Quality q=Quality::Normal, int block=64) {
    e->setParameters(ParamValues::defaults());
    CHECK(e->prepare(rate,block,q));
    send(p);
  }
  void send(const ScenePaths& p) {
    e->pathExchange().collectGarbage();
    e->pathExchange().publish(std::make_unique<SceneImage>(SceneImage{p,++revision}));
  }
  void render(int frames, std::initializer_list<Event> events={}) {
    CHECK(frames>0 && frames<=4097);
    e->setTransport(host);
    e->process(l,r,frames,events.begin(),int(events.size()));
    for(int i=0;i<frames;++i) CHECK(std::isfinite(l[i]) && std::isfinite(r[i]));
    CHECK(e->pathRevision()==revision);
    if(host.playing) host.ppq+=frames*host.bpm/(60*e->setup().hostRate);
  }
  void skip(int n,int block=512) {
    while(n>0) { auto m=std::min(n,block);render(m);n-=m; }
  }
  Pair read(int op) const { return {e->testEffective(pan[op]),e->testEffective(lvl[op])}; }
  void verify(Pair expected, int mask=15) {
    for(int i=0;i<4;++i) if((mask>>i)&1) {
      auto a=read(i);
      near(a.pan,expected.pan);
      near(a.level,expected.level);
      near(e->telemetry().effective[size_t(pan[i])].load(),a.pan);
      near(e->telemetry().effective[size_t(lvl[i])].load(),a.level);
    }
  }
};

void dates() {
  for(int mode:{0,1}) {
    Rig rig(diamond(mode));
    rig.host=playing();
    int n=0;
    for(int frame:{0,12000,24000,48000,72000,95999,96000}) {
      rig.skip(frame-n);
      rig.render(1);
      rig.verify(oracle(frame/96000.));
      n=frame+1;
    }
  }
  for(int rate:{44100,48000,88200,96000}) for(auto q:{Quality::Normal,Quality::High})
    for(int block:{1,64,257,512,4097}) for(bool exportMode:{false,true}) {
      auto p=diamond(1);
      Rig r(p,rate,q,std::min(block,64));
      r.host=playing(-.75);
      r.host.offline=exportMode;
      r.host.bpm=123.456;
      r.skip(4097,block);
      double t=(4097.-1./r.e->setup().oversampling)/rate;
      r.verify(oracle((-.75+t*123.456/60.)/4.));
    }
  for(int flags:{0,1,2,3}) {
    Rig r(diamond(flags));
    r.host=playing();
    r.render(1,{Event::noteOn(0,60,100)});
    r.verify({0,1});
    r.skip(35999);
    auto previous=r.read(0);
    r.render(1,{Event::noteOn(0,60,100,Event::Origin::Tensor),Event::noteOn(0,62,100)});
    r.verify(flags&2?previous:oracle(.375));
    CHECK(r.e->testCurrentNote()==62);
    r.skip(11999);
    r.render(1);
    r.verify(flags&2?Pair{.5,.75}:Pair{0,0});
  }
  Rig r(diamond(2));
  r.skip(500);
  r.verify({0,1});
  auto params=ParamValues::defaults();
  params[Id::VoiceMode]=1;
  r.e->setParameters(params);
  r.render(1,{Event::noteOn(0,60,127)});
  r.skip(600);
  r.verify(oracle(600./96000));
  for(auto ev:{Event::noteOn(0,60,110),Event::noteOn(0,62,95),Event::noteOn(0,64,93,Event::Origin::Tensor)}) {
    const auto a=r.read(0);
    r.render(1,{ev});
    r.verify(a);
    r.skip(500);
    r.verify(oracle(500./96000));
  }
  r.render(500,{Event::controller(0,64,127),Event::noteOff(1,64,Event::Origin::Tensor),
                Event::noteOff(2,62),Event::noteOn(3,60,0),Event::controller(4,64,0)});
  r.verify(oracle(1000./96000));
  r.skip(100);
  r.verify(oracle(1100./96000));
  r.render(512,{Event::allSoundOff(0)});
  r.skip(2000);
  r.verify({0,1});
  CHECK(r.e->testCurrentNote()<0);
  r.render(1,{Event::noteOn(0,67,100)});
  r.skip(800);
  r.verify(oracle(800./96000));
}

void sync() {
  auto host=playing();
  auto p=diamond(1);
  auto travel=[&](int n,int rate) {
    SceneClock c;
    c.begin(host,p,rate);
    for(int i=0;i<n;++i) c.advance();
    return c.phase();
  };
  auto distance=[](double t) { return std::abs(t-std::round(t)); };
  int durations[]{3000,6000,12000,24000,48000,96000,192000,288000,384000,576000,
                  768000,1152000,1536000,2304000,3072000,4608000,6144000};
  for(unsigned i=0;i<17;++i) {
    p.division=std::uint8_t(i);
    CHECK(distance(travel(durations[i]-1,48000)+1./durations[i])<1.e-10);
    CHECK(distance(travel(durations[i],48000))<1.e-10);
  }
  p.division=5;
  host.numerator=3;
  near(travel(36000,48000),.5);
  CHECK(distance(travel(72000,48000))<1.e-10);
  p.flags=0;
  for(unsigned us:{60000u,10000000u,300000000u,2135371u}) {
    p.micros=us;
    const auto n=48000.*us/1000000.;
    near(travel(int(n/2),48000),int(n/2)/n);
    CHECK(distance(travel(int(n),48000)-int(n)/n)<1.e-10);
  }
  for(int rate:{44100,48000,88200,96000}) {
    p.micros=300000000;
    CHECK(distance(travel(3000*rate,rate))*rate*300<.5);
  }
  p=diamond(1);
  Rig r(p);
  r.host=playing();
  r.skip(24000);
  r.host.bpm=60;
  r.skip(48001);
  r.verify(oracle(.5));
  r.host.playing=false;
  r.skip(1000);
  r.verify(oracle(.5+1./192000));
  r.host=playing(1);
  r.skip(601);
  r.verify(oracle(.25+600./96000));
  r.host=playing(-1);
  r.skip(601);
  r.verify(oracle(.75+600./96000));
  r.host=playing(1.99);
  r.host.hasLoop=r.host.looping=true;
  r.host.loopStart=.5;
  r.host.loopEnd=2;
  r.render(841);
  r.verify(oracle(.125+600./96000));

  SceneClock c;
  host=playing();
  c.begin(host,p,48000);
  for(int i=0;i<24000;++i)c.advance();
  host.ppq=1;
  host.numerator=3;
  c.begin(host,p,48000);
  near(c.phase(),.25);
  for(int i=0;i<18000;++i)c.advance();
  near(c.phase(),.5);
  host.hasPpq=false;
  host.bpm=std::numeric_limits<double>::quiet_NaN();
  p.division=6;
  c.begin(host,p,48000);
  near(c.phase(),.5);
  for(int i=0;i<36000;++i)c.advance();
  near(c.phase(),.75);
  p.flags=2;
  host.playing=false;
  c.begin(host,p,48000);
  near(c.phase(),.75);
  for(int i=0;i<12000;++i)c.advance();
  near(c.phase(),.875);
  c.attack();
  near(c.phase(),0);
  p.flags=3;
  c.begin(host,p,48000);
  for(int i=0;i<36000;++i)c.advance();
  near(c.phase(),.25);
  host=playing(3);
  c.begin(host,p,48000);
  near(c.phase(),.25);
  p.flags=1;
  c.begin(host,p,48000);
  near(c.phase(),.375);
  host.valid=false;
  c.begin(host,p,48000);
  for(int i=0;i<24000;++i)c.advance();
  near(c.phase(),.5);
  std::cout<<"TR-POS TR-SYNC TR-START PASS\n";
}
Pair mix(Pair from,Pair to,int i) {
  const double w=std::pow(std::sin(i*std::acos(-1.)/480.),2);
  return {from.pan*(1-w)+to.pan*w,from.level*(1-w)+to.level*w};
}
void fades() {
  Rig r({});
  r.render(1,{Event::noteOn(0,60,120)});
  r.skip(5000);
  const auto manual=r.read(0);
  r.send(diamond(0,1));
  for(int k=0;k<=240;++k) {
    r.render(1);
    r.verify(mix(manual,oracle(k/96000.),k),1);
  }
  r.send({});
  auto start=r.read(0);
  for(int k=0;k<=80;++k) {
    r.render(1);
    r.verify(mix(start,manual,k),1);
  }
  start=r.read(0);
  r.send(diamond(0,3));
  for(int k=0;k<=240;++k) {
    r.render(1);
    auto dest=oracle((322+k)/96000.);
    r.verify(mix(start,dest,k),1);
    r.verify(mix({0,0},dest,k),2);
  }
  auto p=ParamValues::defaults();
  p[Id::Op1Pan]=.75f;
  p[Id::Op1Level]=.25f;
  r.e->setParameters(p);
  r.skip(40000);
  r.send({});
  start=r.read(0);
  for(int k=0;k<=240;++k) {
    r.render(1);
    r.verify(mix(start,{.75,.25},k),1);
  }
  CHECK(!r.e->activePaths());
  r.skip(250);
  near(r.read(0).pan,.75);
  near(r.read(0).level,.25);
}
void matrix() {
  for(int op=0;op<4;++op) for(auto rate:{ModRate::Audio,ModRate::Control}) {
    Rig r(diamond(0,1<<op));
    ModMatrixState m;
    for(int k=0;k<64;++k) {
      ModRoute route;
      route.rate=k<2?rate:ModRate::Control;
      route.source=ModSource::Expression;
      route.dest=k==0?pan[op]:k==1?lvl[op]:Id::WtX;
      route.depth=k==0?.1f:k==1?-.25f:float(k)*.0001f;
      CHECK(modAdd(m,route).ok);
    }
    CHECK(m.routes.size()==64);
    r.e->setModMatrixImmediate(*compileModMatrix(m));
    r.skip(12001);
    r.verify({.70,.50},1<<op);
    r.skip(12000);
    r.verify({1,.25},1<<op);
    r.skip(24000);
    r.verify({.2,0},1<<op);
    m.routes[0].depth=-.1f;
    m.routes[1].depth=.75f;
    r.e->setModMatrixImmediate(*compileModMatrix(m));
    r.skip(24000);
    r.verify({-1,1},1<<op);
  }
  for(auto rate:{ModRate::Control,ModRate::Audio}) {
    Rig r(diamond());
    ModMatrixState m;
    ModRoute a;
    a.rate=rate;
    a.source=ModSource::TensorA;
    a.dest=Id::Op1Pan;
    a.depth=.125f;
    CHECK(modAdd(m,a).ok);
    a.source=ModSource::Expression;
    a.via=ModSource::TensorB;
    a.dest=Id::Op1Level;
    a.depth=-.125f;
    CHECK(modAdd(m,a).ok);
    auto image=std::make_unique<TensorImage>();
    for(auto& pattern:image->patterns)
      for(int k=0;k<tensor::stepCount;++k) {
        pattern.curves[0].original[k]=44000;
        pattern.curves[1].original[k]=32000;
      }
    auto p=ParamValues::defaults();
    p[Id::TensorEnabled]=1;
    r.e->setProjectParameters(p,r.e->tensorRevision());
    r.e->publishTensor(std::move(image));
    r.e->setModMatrixImmediate(*compileModMatrix(m));
    CHECK(r.e->prepare(48000,64));
    r.host=playing();
    int frame=0;
    for(int on:{1,0,1}) {
      // Comme le témoin T5B, obtenir une visite dès la reprise. En milieu de
      // pas TENSOR conserve A et B à zéro jusqu'à la visite suivante.
      r.host.playing=on!=0;
      r.host.ppq=0;
      p[Id::TensorEnabled]=float(on);
      r.e->setProjectParameters(p,r.e->tensorRevision());
      for(int i=0;i<512;++i) {
        r.render(1);
        auto dest=oracle(frame++/96000.);
        auto x=r.e->testTensorContribution(m.routes[0].id);
        auto y=r.e->testTensorContribution(m.routes[1].id);
        if(i==511) std::cout<<"rate="<<int(rate)<<" on="<<on<<" source="<<x<<" via="<<y
          <<" A="<<r.e->testSource(ModSource::TensorA)<<" B="<<r.e->testSource(ModSource::TensorB)
          <<" expression="<<r.e->testSource(ModSource::Expression)<<" ids="<<m.routes[0].id<<","<<m.routes[1].id<<"\n";
        if(i==511) CHECK(on?(x>0 && y<0):(x==0 && y==0));
        r.verify({dest.pan+x,dest.level+y},1);
        r.verify(dest,14);
      }
    }
  }
  std::cout<<"TR-MIX 64 routes, TENSOR Source/Via, raccords PASS\n";
}
} // namespace
int main() try {
  dates();
  sync();
  fades();
  matrix();
  std::cout<<"axes "<<checked<<" erreur max "<<worst<<"\n";
  return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
