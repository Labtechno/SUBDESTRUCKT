// FO-HZ, FO-GLISSE, FO-STABLE. Isolated bank, no dependency on the plug-in or host.
#include "dsp/Formant.h"
#include <algorithm>
#include <array>
#include <complex>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstdint>
using sbd::Formant;
using C = std::complex<double>;
using Triple = std::array<double,3>;
constexpr double pi=3.14159265358979323846, c4=261.6255653005986;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

namespace {
constexpr double table[3][8]={{684,530,365,308,300,381,383,315},
                              {1256,1718,1961,2064,1750,1417,793,764},
                              {2503,2558,2644,2976,2120,2235,2283,2027}};
constexpr double weights[]={.5,.3,.2};
Triple frequencies(double v,double semis=0) {
  const int a=std::min(6,int(v*7));
  const double u=v*7-a, h=3*u*u-2*u*u*u;
  Triple result{};
  for(int j=0;j<3;++j) result[j]=std::pow(table[j][a],1-h)*std::pow(table[j][a+1],h)*
                                     std::pow(2.,std::clamp(semis,-24.,24.)/12);
  return result;
}
double largestHz=0, largestDb=0, largestWidth=0, largestSum=0, largestMove=0;
double largestError=0, largestDelta=0, largestTail=0, largestJoin=0;
long long bandCount=0, frames=0, sums=0, stable=0;
void bounded(double& worst,double x,double limit) {
  CHECK(std::isfinite(x));
  worst=std::max(worst,std::abs(x));
  if(std::abs(x)>limit) {
    std::cerr<<"observed "<<x<<" limit "<<limit<<'\n';
    throw std::runtime_error("tolerance");
  }
}

// Fourier transform of the actual impulse. Keep the two-second observation including its tail.
double magnitude(const std::vector<double>& ir,double f,double fs) {
  const double c=2*std::cos(2*pi*f/fs);
  double a=0,b=0;
  for(double x:ir) { const double t=x+c*a-b; b=a; a=t; }
  return std::sqrt(std::max(0.,a*a+b*b-c*a*b));
}
void measure(std::vector<double>& ir,double fs,double f,double q) {
  // Bound the absolute error of every Fourier ordinate by the L1 norm of the
  // omitted tail. The recording itself is always two seconds.
  double omitted=0;
  while(ir.size()>1 && omitted+std::abs(ir.back())<1.e-13) {
    omitted+=std::abs(ir.back());
    ir.pop_back();
  }
  // Half-power roots of the bilinear image of the analog resonator.
  double g=std::tan(pi*f/fs), r=.5/q, d=std::hypot(1.,r);
  double low=fs/pi*std::atan(g*(d-r)), high=fs/pi*std::atan(g*(d+r));
  const double width=high-low;
  // Search around the predicted apex. The independent gain test also rejects a missing peak.
  double left=f-.4*width, right=f+.4*width;
  while(right-left>.05) {
    double a=left+(right-left)/3,b=right-(right-left)/3;
    if(magnitude(ir,a,fs)>magnitude(ir,b,fs)) right=b; else left=a;
  }
  double peak=(left+right)*.5;
  bounded(largestHz,peak-f,std::max(1.,.0025*f));
  double level=magnitude(ir,peak,fs);
  bounded(largestDb,20*std::log10(level),.1);
  auto edge=[&](double outside) {
    double inside=peak;
    CHECK(magnitude(ir,outside,fs)<level/std::sqrt(2.));
    while(std::abs(inside-outside)>.01) {
      double test=(inside+outside)/2;
      if(magnitude(ir,test,fs)>level/std::sqrt(2.)) inside=test; else outside=test;
    }
    return (inside+outside)/2;
  };
  bounded(largestWidth,(edge(high+width*.25)-edge(low-width*.25))/width-1.,.03);
  ++bandCount;
}

void spectrum(std::vector<C>& a) {
  const size_t n=a.size();
  for(size_t i=1,j=0;i<n;++i) {
    size_t bit=n/2;
    while(j&bit) { j^=bit; bit>>=1; }
    j|=bit;
    if(i<j) std::swap(a[i],a[j]);
  }
  for(size_t m=2;m<=n;m*=2) {
    const C step=std::polar(1.,-2*pi/double(m));
    for(size_t i=0;i<n;i+=m) {
      C w=1;
      for(size_t j=0;j<m/2;++j) {
        const C v=a[i+j+m/2]*w, u=a[i+j];
        a[i+j]=u+v; a[i+j+m/2]=u-v;
        w*=step;
      }
    }
  }
}

void sumTest(std::vector<C>& data,const Triple& hz,double fs,double q) {
  spectrum(data);
  const double df=fs/double(data.size());
  for(int i=0;i<2048;++i) {
    const size_t k=size_t(std::llround((40.+15960.*i/2047)/df));
    const double s=std::tan(pi*double(k)/double(data.size()));
    C expect=0;
    for(int j=0;j<3;++j) {
      const double u=s/std::tan(pi*hz[j]/fs);
      expect+=weights[j]/C(1.,q*(u-1./u));
    }
    bounded(largestSum,std::abs(data[k]-expect),.0001);
    ++sums;
  }
  if(q==24) for(double f:hz) {
    bool found=false;
    for(size_t k=size_t(std::ceil(.97*f/df));double(k)*df<=1.03*f;++k)
      if(std::norm(data[k])>std::norm(data[k-1]) && std::norm(data[k])>std::norm(data[k+1])) {
        found=true;
        break;
      }
    CHECK(found);
  }
}

void impulse(double fs,int anchor,double res,double shift,double key,int oct,bool dual,double spread,bool full) {
  Formant b;
  b.configure(fs);
  const double pos=anchor/14.,q=5+19*res;
  b.tune(pos,shift,res,key,c4*std::exp2(oct),dual,spread);
  auto mixed=b;
  const int n=int(fs*2);
  size_t len=1;
  while(len<size_t(n))len*=2;
  std::array<std::vector<double>,6> ir;
  for(auto& row:ir) row.resize(n);
  std::vector<C> out(full?len:0);
  for(int i=0;i<n;++i) {
    auto l=b.bands(0,i==0), r=b.bands(1,i==0);
    if(!dual) CHECK(l==r);
    for(int j=0;j<3;++j) { ir[j][i]=l[j];ir[j+3][i]=r[j]; }
    if(full) {
      out[i]=mixed.process(0,i==0);
      CHECK(out[i].real()==mixed.process(1,i==0));
    }
  }
  for(int ch=0;ch<2;++ch) {
    const auto hz=frequencies(pos,shift+12*key*oct+(dual?(ch?-6:6)*spread:0));
    // For identical impulse responses (checked sample by sample) one transform suffices.
    if(ch==0 || dual)
      for(int j=0;j<3;++j) measure(ir[ch*3+j],fs,hz[j],q);
    else bandCount+=3;
    if(full && ch==0) sumTest(out,hz,fs,q);
  }
  if(dual) {
    b.reset();
    b.tune(pos,shift,res,key,c4,dual,spread);
    for(int i=0;i<4096;++i) {
      b.process(0,i==0);
      CHECK(b.process(1,0)==0);
    }
  }
}

// Independent implicit trapezoidal integration of the continuous band and low states.
struct Reference {
  Triple band{},low{};
  double run(double x,const Triple& hz,double fs,double q) {
    double y=0;
    for(int j=0;j<3;++j) {
      double g=std::tan(pi*hz[j]/fs);
      double mid=(band[j]+g*(x-low[j]))/(1+g/q+g*g);
      low[j]+=2*g*mid;
      band[j]+=2*(mid-band[j]);
      y+=weights[j]*mid/q;
    }
    return y;
  }
};
void glide(double fs,double res,double duration,int kind) {
  const int count=int(std::round(fs*duration));
  const double speed=200/fs;
  Formant b;
  b.configure(fs);
  Reference independent;
  double prev=0, previousError=0, expected=0;
  uint32_t seed=19;
  bool rejectsJump=false;
  for(int n=0;n<=2*count+(duration==.005 ? 64 : 0);++n) {
    // At 5 ms, the steps start exactly at a 64-sample boundary.
    const double ramp=double(n<=count?n:2*count-n)/count;
    const double target=duration==.005 ? double(n>=64 && n<64+count) : ramp;
    expected+=std::clamp(target-expected,-speed,speed);
    b.tune(target,0,res,0,c4,false,0);
    const double v=b.position();
    bounded(largestMove,v-expected,1.e-6);
    CHECK(std::abs(v-prev)<=speed+1.e-9);
    CHECK(target>=prev ? v>=prev : v<=prev);
    if(std::abs(target-prev)>speed+1.e-9) rejectsJump=true;
    prev=v;
    seed=1664525u*seed+1013904223u;
    double phase=220.*n/fs;
    double x=kind==0 ? std::sin(2*pi*phase) : kind==1 ? double(seed)/2147483648.-1. :
                         2*(phase-std::floor(phase))-1;
    x*=std::pow(10.,-.9);
    double error=b.process(0,x)-independent.run(x,frequencies(expected),fs,5+19*res);
    bounded(largestError,error,1.e-5);
    bounded(largestDelta,error-previousError,2.e-5);
    previousError=error;
    ++frames;
  }
  CHECK(duration!=.005 || rejectsJump);
}
void stress(double fs) {
  Formant bank[3];
  for(auto& b:bank) b.configure(fs);
  for(int n=0;n<int(60*fs);++n) {
    const double pitch=((n/997)%2)?8.1757989:12543.854;
    for(int j=0;j<3;++j) {
      auto& b=bank[j];
      b.tune(((n/137+j)%2),j*12.-12.,1.,1.,pitch,true,1.);
      for(int ch=0;ch<2;++ch) {
        double y=b.process(ch,(n%487==0 ? 1. : 0.)+.1*std::sin((j+1)*n*.09));
        CHECK(std::isfinite(y));
      }
    }
    ++stable;
  }
  for(auto& b:bank) {
    b.reset();
    b.tune(4./7.,-12,1,1,c4/2,false,0);
    for(int i=0;i<4*fs;++i) {
      const double y=b.process(0,i==0);
      if(i>=3*fs) { bounded(largestTail,y,1.e-5); CHECK(std::abs(y)<1.e-5); }
    }
  }
}

}  // namespace

#if defined(FO_MODULE)
#include "engine/Chain.h"
using namespace sbd;
#include "engine/Engine.h"
#include <memory>
// Sample the integrated targets at single-frame boundaries. Feed them to
// a real slot with a known input so that oscillator phase cannot hide a reset.
void jumpCases(int rate, Quality quality) {
  using P=ParamId;
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  auto e=std::make_unique<Engine>();
  const int k=Engine::oversamplingFor(rate,quality);
  const double fs=rate*k;
  long checked=0;
  for(float res:{.2f,1.f}) for(int kind:{0,1,2}) {
    auto p=ParamValues::defaults();
    ModMatrixState m;
    p[P::Lfo1Shape]=4; p[P::Lfo1Rate]=100;
    for(auto t:types) {
      p[t]=5; p[P(idx(t)+int(FltOff::Res))]=res;
      if(kind) {
        ModRoute r;
        r.source=kind==1?ModSource::Lfo1:ModSource::ModWheel;
        r.dest=vowelFor(t); r.rate=ModRate::Audio; r.depth=1.f;
        CHECK(modAdd(m,r).ok && modRouteStatus(m).back()==ModInactive::Active);
      }
    }
    e->setParameters(p);
    e->setModMatrixImmediate(*compileModMatrix(m));
    CHECK(e->prepare(rate,64,quality));
    FilterSlot slot;
    slot.configure(fs);
    FilterContext c;
    c.fs=fs;
    std::array<double,kNumParams> values{};
    std::copy(p.v.begin(),p.v.end(),values.begin());
    for(int i=0;i<.003*fs;i++){
      double l=0,r=0;
      slot.process(l,r,values.data(),idx(types[0]),c);
    }
    Reference ref;
    const int half=64*int(std::ceil(.024*rate/64));
    double pos=0,prev=0;
    bool up=false,down=false;
    for(int i=0;i<64+2*half;++i) {
      const bool on=i>=64 && i<64+half;
      bool edge=i==64 || i==64+half;
      if(!kind && edge) {
        for(auto t:types) p[vowelFor(t)]=float(on);
        e->setParameters(p);
      }
      auto cc=MidiEvent::controller(0,1,on?127:0);
      float a=0,b=0;
      e->process(&a,&b,1,&cc,kind==2 && edge?1:0);
      const double ramp=std::clamp(double(i-63-(on?0:half))/(rate*.02),0.,1.);
      const double expected=kind==2?double(on):kind==1?
        std::clamp(e->testSource(ModSource::Lfo1),0.,1.):i<64?0.:on?ramp:1.-ramp;
      for(auto t:types) CHECK(std::abs(e->testEffective(vowelFor(t))-expected)<1.e-6);
      if(expected>.99) up=true;
      if(up && expected<.01) down=true;
      values[idx(vowelFor(types[0]))]=e->testEffective(vowelFor(types[0]));
      pos+=std::clamp(expected-pos,-200/fs,200/fs);
      double x=.12589254117941673*std::sin(2*pi*220*i/fs);
      double l=x,r=0;
      slot.process(l,r,values.data(),idx(types[0]),c);
      double err=l-ref.run(x,frequencies(pos),fs,5+19*double(res));
      bounded(largestError,err,1.e-5);
      bounded(largestDelta,err-prev,2.e-5);
      prev=err;
      ++checked;
    }
    CHECK(up && down);
  }
  std::cout<<"FO-jumps "<<checked<<std::endl;
}
void engineStress(int rate, Quality quality) {
  auto owner=std::make_unique<Engine>();
  auto& e=*owner;
  using P=ParamId;
  auto p=ParamValues::defaults();
  ModMatrixState m;
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  for(auto t:types) {
    p[t]=5;
    auto id=[&](FltOff f){ return P(idx(t)+int(f)); };
    p[id(FltOff::Res)]=1;
    p[id(FltOff::Key)]=1;
    p[id(FltOff::Stereo)]=1;
    p[id(FltOff::Spread)]=1;
    p[id(FltOff::Exc)]=t==P::FltFmType?2:1;
    p[id(FltOff::ExcLevel)]=1;
    p[vowelFor(t)]=.5f;
  }
  p[P::Lfo1Shape]=4; p[P::Lfo1Rate]=120;
  for(int j=0;j<64;j++){
    ModRoute r;
    r.dest=P(782+j%6);
    r.source=ModSource(int(ModSource::Lfo1)+j/6);
    r.rate=j<16?ModRate::Audio:ModRate::Control;
    r.depth=j<6?.9f:.01f;
    CHECK(modAdd(m,r).ok);
  }
  auto status=modRouteStatus(m);
  CHECK(status.size()==64 && std::count(status.begin(),status.end(),ModInactive::Active)==64);
  e.setParameters(p);
  auto compiled=compileModMatrix(m);
  CHECK(compiled->numRoutes==64);
  e.setModMatrixImmediate(*compiled);
  CHECK(e.prepare(rate,257,quality));
  CHECK(e.setup().engineRate==rate*(rate==44100?2:1)*(quality==Quality::High?2:1));
  int latency=e.setup().latencySamples;
  float l[257],r[257];
  double peak=0, tail=0;
  bool low=false,high=false;
  for(int sec=0;sec<61;++sec) {
    if(sec==12 || sec==36) p[types[sec==12?0:1]]=0;
    if(sec==13 || sec==37) for(auto t:types) p[t]=5;
    if(sec==60) p[P::Lfo1Rate]=1;
    for(int i=0;i<rate;i+=257) {
      auto on=MidiEvent::noteOn(0,(sec&1)?127:0,120);
      auto off=MidiEvent::noteOff(0,(sec&1)?0:127);
      MidiEvent events[]{off,on};
      const bool panic=sec==60 || sec==25;
      if(panic) events[0]=MidiEvent::allSoundOff(0);
      if(!panic && i%(257*31)==0) e.requestManualExcite();
      p[P::FltFmShift]=(i/257)%2?12:-12;
      e.setParameters(p);
      const int n=std::min(257,rate-i);
      e.process(l,r,n,events,i?0:panic?1:2);
      CHECK(e.setup().latencySamples==latency && e.telemetry().nonFiniteResets.load()==0);
      const double v=e.testEffective(P::FltGlVowel);
      low|=v<.05; high|=v>.95;
      for(int k=0;k<n;++k) for(float x:{l[k],r[k]}) {
        CHECK(std::isfinite(x) && std::abs(x)<=std::pow(10.,-.01/20.));
        peak=std::max(peak,std::abs(double(x)));
        if(sec==60 && i>=rate/2) tail=std::max(tail,std::abs(double(x)));
      }
    }
  }
  std::cout<<"FO-engine "<<rate<<" "<<int(quality)<<" peak "<<peak<<" final "<<tail
           <<" panics "<<e.telemetry().panics.load()<<" extremes "<<low<<high<<std::endl;
  CHECK(low && high && peak>0 && tail<1.e-5 && e.telemetry().panics.load()==2);
}
void module(double fs, Quality quality, int loc) {
  const ParamId base[]={ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType};
  auto type=base[loc];
  int offset=idx(type);
  auto p=ParamValues::defaults();
  std::array<double,kNumParams> e{};
  std::copy(p.v.begin(),p.v.end(),e.begin());
  auto set=[&](FltOff f,double v){ e[offset+int(f)]=v; };
  set(FltOff::Type,5);
  set(FltOff::Mix,1);
  set(FltOff::Out,0);
  set(FltOff::Key,0);
  set(FltOff::Stereo,0);
  FilterSlot slot;
  slot.configure(fs);
  FilterContext c;
  c.fs=fs;
  c.noteHz=c4;
  auto process=[&](double l,double r) {
    slot.process(l,r,e.data(),offset,c);
    CHECK(slot.activeType()==5 && std::isfinite(l) && std::isfinite(r));
    return std::array<double,2>{l,r};
  };
  auto warm=[&]() {
    slot.reset();
    for(int i=0;i<fs*.003;i++) process(0,0);
  };
  for(int a=0;a<15;++a) for(double r:{.2,0.,1.}) {
    double v=a/14.;
    set(FltOff::Res,r);
    e[idx(vowelFor(type))]=v;
    warm();
    size_t len=1;
    while(len<size_t(fs*2)) len*=2;
    std::vector<C> out(len);
    for(int i=0;i<int(2*fs);++i) {
      auto y=process(i==0,i==0);
      CHECK(y[0]==y[1]);
      out[i]=y[0];
    }
    sumTest(out,frequencies(v),fs,5+19*r);
  }
  for(double r:{.2,1.}) for(double length:{7.,.07,.005}) {
    set(FltOff::Res,r);
    e[idx(vowelFor(type))]=0;
    warm();
    const int count=int(std::round(length*fs));
    double v=0,previous=0;
    Reference ref;
    for(int i=0;i<=2*count+64;++i) {
      double target=length==.005 ? double(i>=64 && i<64+count) :
                    std::clamp(double(i<=count?i:2*count-i)/count,0.,1.);
      e[idx(vowelFor(type))]=target;
      v+=std::clamp(target-v,-200/fs,200/fs);
      double x=.12589254117941673*std::sin(2*pi*220*i/fs);
      auto y=process(x,0);
      CHECK(y[1]==0);
      double err=y[0]-ref.run(x,frequencies(v),fs,5+19*r);
      bounded(largestError,err,1.e-5);
      bounded(largestDelta,err-previous,2.e-5);
      previous=err;
      ++frames;
    }
  }
  for(int arm:{1,0}) {
    set(FltOff::Arm,arm);
    set(FltOff::Key,1);
    e[idx(vowelFor(type))]=4./7.;
    e[idx(shiftFor(type))]=-12;
    c.noteHz=c4/2;
    warm();
    for(int i=0;i<4*fs;++i) {
      auto y=process(i==0,0);
      if(!i) CHECK(y[0]>0.);
      if(i>=3*fs) { bounded(largestTail,y[0],1.e-5); CHECK(std::abs(y[0])<1.e-5); }
    }
  }
  ProcessingChain chain;
  chain.configure(loc,fs,quality);
  const int latency=chain.latency();
  ChainFrame observation{};
  ChainContext cc;
  cc.observation=&observation;
  cc.observedChain=loc;
  cc.fs=fs; cc.quality=quality; cc.noteHz=c4;
  set(FltOff::Key,0);
  set(FltOff::Res,.2);
  e[idx(shiftFor(type))]=0;
  e[idx(vowelFor(type))]=.5;
  for(int post:{0,1}) for(int excite:{0,1,2}) for(double level:{0.,1.})
  for(double mix:{0.,.5,1.}) for(int db:{-24,0,24}) for(int trigger:{1,2}) {
    set(FltOff::Pos,post);
    set(FltOff::Exc,excite);
    set(FltOff::ExcLevel,level);
    set(FltOff::Mix,mix);
    set(FltOff::Out,db);
    chain.reset();
    Reference ref;
    const int pre=int(.003*fs);
    for(int i=-pre;i<128;++i) {
      double x=i==0?.125:0.,l=x,r=x;
      cc.manualExcite=i==0 && trigger==2;
      cc.noteOnEdge=i==0 && trigger==1;
      chain.process(l,r,e.data(),cc);
      CHECK(chain.latency()==latency && observation.layout.post==post && observation.layout.type[0]==5);
      if(i<0) continue;
      auto& a=observation.values;
      int start=post?4:0;
      for(int ch=0;ch<2;ch++) CHECK(a[start+ch]==x);
      double wet=ref.run(x+((i==0 && trigger==excite)?level:0.),frequencies(.5),fs,8.8);
      double expect=(x+mix*(wet-x))*std::pow(10.,db/20.);
      for(int ch=0;ch<2;ch++) bounded(largestError,a[start+2+ch]-expect,1.e-5);
      if(!db && !mix) CHECK(l==x && r==x);
    }
    ++stable;
  }
}
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),quality=std::stoi(argv[2]);
  const double fs=host*(host==44100?2:1)*(quality==2?2:1);
  jumpCases(host,static_cast<Quality>(quality));
  engineStress(host,static_cast<Quality>(quality));
  for(int loc=0;loc<3;++loc) module(fs,static_cast<Quality>(quality),loc);
  std::cout<<"FO-module "<<host<<" "<<quality<<" bins "<<sums<<" complex "<<largestSum
           <<" glides "<<frames<<" error "<<largestError<<" delta "<<largestDelta
           <<" tails "<<largestTail<<" controls "<<stable<<std::endl;
  return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
#else
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),quality=std::stoi(argv[2]);
  const double fs=host*(host==44100?2:1)*(quality==2?2:1);
  for(size_t j=1;j<7;++j) for(size_t b=0;b<3;++b)
    bounded(largestJoin,Formant::segment(j-1,1)[b]-Formant::segment(j,0)[b],1.e-6);
  for(int a=0;a<15;++a) for(double r:{0.,.2,1.}) {
    impulse(fs,a,r,0,0,0,false,0,true);
    for(double shift:{-12.,12.}) {
      for(double key:{0.,.5,1.}) for(int octave:{-1,0,1}) {
        // Linked does not depend on spread. Dual tests both signs.
        impulse(fs,a,r,shift,key,octave,false,1,false);
        for(double spread:{0.,.5,1.}) impulse(fs,a,r,shift,key,octave,true,spread,false);
      }
    }
  }
  std::cout<<"FO-HZ "<<host<<" "<<quality<<" fs "<<fs<<" bands "<<bandCount
           <<" Hz "<<largestHz<<" dB "<<largestDb<<" width "<<largestWidth
           <<" complex "<<sums<<" error "<<largestSum<<std::endl;
  for(double r:{.2,1.}) for(double t:{7.,.07,.005})
    for(int kind=0;kind<3;++kind) glide(fs,r,t,kind);
  std::cout<<"FO-GLISSE "<<frames<<" position "<<largestMove<<" join "<<largestJoin
           <<" signal "<<largestError<<" delta "<<largestDelta<<std::endl;
  stress(fs);
  std::cout<<"FO-STABLE "<<stable<<" tail "<<largestTail<<std::endl;
  return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
#endif
