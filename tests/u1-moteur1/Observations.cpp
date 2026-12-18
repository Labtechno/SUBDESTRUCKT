// Attentes indépendantes du lecteur. Aucun appel de production supplémentaire sur le moteur testé.
#include "engine/Engine.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <tuple>

namespace {
using namespace sbd;
#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__) + " " #x); } while (false)
using Pair = std::array<double,2>;
using Row = std::array<double,8>;
void identical(double a, double b) {
  if (std::memcmp(&a, &b, sizeof a) || !std::isfinite(a)) {
    std::fprintf(stderr, "attendu %a, reçu %a\n", a, b);
    throw std::runtime_error("valeur");
  }
}

// Les sept autres témoins sont définis avant les prises, sans accès au canal.
namespace witness {
double cross(int mode, int reverse, double f, double w, double t) {
  if (mode == 0) return w + f;
  if (mode == 1) return std::min(1.,2.*(1.-t))*w + std::min(1.,2.*t)*f;
  if (mode == 2) return (1.-t)*(w+f) + t*2.*w*f;
  if (reverse) std::swap(w,f);
  return w + f*(1.+t*2.*w)/(1.+t);
}
struct Levels {
  Follower follower[3];
  Pair next(int index, Pair aligned) {
    const double input = .5*(aligned[0]+aligned[1]);
    return {input, follower[index].process(input)};
  }
};
struct Axis { int a,b; double fraction; };
Axis axis(double x, int n, int edge, bool stepped) {
  if (n == 1) return {0,0,0};
  if (edge == 2) x = 1. - std::abs(1. - std::fmod(std::abs(x),2.));
  const double u = edge == 1 ? (x-std::floor(x))*n : std::clamp(x,0.,1.)*(n-1);
  const int a = std::min(int(u),n-1), b = edge == 1 ? (a+1)%n : std::min(n-1,a+1);
  return {stepped && u-a >= .5 ? b : a,b,stepped ? 0. : u-a};
}
double weight(int remaining) { return 1. - remaining/128.; }
double dose(double z, double depth, int curve) {
  const double u = std::clamp(z,0.,1.);
  const double v[] = {u,u*u,1.-(1.-u)*(1.-u),u*u*(3.-2.*u)};
  return depth*v[curve];
}
struct Shape {
  long long age = 0;
  bool held = false, primed = false;
  double phase = 0, last = 0, smooth = 0;
  void trigger() { age = 0; held = false; phase = 0; }
  Pair next(double raw, double inc, int delay, int rise, double tau, bool single) {
    phase += inc;
    held = single && phase >= 1.;
    if (!held) last = raw;
    const double k = age < delay ? 0. : age < delay+rise ? double(age-delay)/rise : 1.;
    const double v = age++ < delay ? 0. : last*k;
    if (!primed || tau == 0) smooth = v;
    else smooth += -std::expm1(-1./(tau*48000.))*(v-smooth);
    primed = true;
    return {smooth,k};
  }
};
struct Random {
  RngStream rng;
  double phase = 0;
  Pair state{};
  Random(uint64_t seed, StreamId id) {
    rng.init(seed,id);
    state = {rng.bipolar(),rng.bipolar()};
  }
  bool advance(double hz) {
    phase += hz/48000.;
    if (phase < 1.) return false;
    phase -= 1.;
    state = {state[1],rng.bipolar()};
    return true;
  }
};
struct Lorenz {
  double x,y = 0,z = 0;
  explicit Lorenz(uint64_t seed) : x(.1+double(seed%1000)*1e-6) {}
  Pair next(double hz) {
    const double h = hz/48000.*.5;
    const auto slope = [](double a, double b, double c) {
      return std::array<double,3>{10.*(b-a),a*(28.-c)-b,a*b-(8./3.)*c};
    };
    const auto u = slope(x,y,z), v = slope(x+h*u[0],y+h*u[1],z+h*u[2]);
    x += .5*h*(u[0]+v[0]);
    y += .5*h*(u[1]+v[1]);
    z += .5*h*(u[2]+v[2]);
    if (!std::isfinite(x) || std::abs(x)>100.) { x=.1; y=z=0.; }
    return {x,z};
  }
};
}  // namespace witness

// PRE/POST, emplacement physique et non indice d'exécution. Un second
// ensemble d'objets, sans ProcessingChain, produit les quatre paires attendues.
constexpr int length = 20480;
long long windows = 0;
void replay(int loc, bool post, Quality quality, int test) {
  const double rate = quality == Quality::High ? 192000. : 48000.;
  auto chain = std::make_unique<ProcessingChain>();
  chain->configure(loc,rate,quality);
  auto filter = std::make_unique<FilterSlot>();
  filter->configure(rate);
  DestructionSlot d[2];
  for (int j = 0; j < 2; ++j) d[j].configure(rate,0xD5700000ULL+2*loc+j,quality);
  const int fb = idx(ParamId::FltWtType) + loc*int(FltOff::Count);
  const int a = idx(ParamId::DstWt1Type) + 2*loc*int(DstOff::Count), b = a + int(DstOff::Count);
  std::array<double,kNumParams> p;
  const auto base = ParamValues::defaults();
  std::copy(base.v.begin(),base.v.end(),p.begin());
  const int fft = test >= 8 && test <= 11 ? test-8 : 3;
  const bool dry = test == 12;
  p[fb] = dry ? 0 : test%5;
  p[fb+int(FltOff::Pos)] = post;
  p[fb+int(FltOff::Exc)] = 1;
  p[a] = std::min(test,8);
  p[b] = test == 0 ? 0 : test < 8 ? 8-test : 8;
  for (int slot : {a,b}) {
    p[slot+int(DstOff::S2Fft)] = fft;
    p[slot+int(DstOff::Mix)] = dry ? 0. : .75;
    p[slot+int(DstOff::Arm)] = 1;
  }
  ChainFrame frame;
  ChainContext cc;
  cc.fs = rate;
  cc.quality = quality;
  cc.observation = &frame;
  cc.observedChain = loc;
  std::vector<Row> actual(length), expected(length);
  std::array<int,4> delay{};
  bool frozen = false, tail = false, changed = false;
  for (int i = 0; i < length; ++i) {
    if (i == 12288 && !dry) for (int slot : {a,b})
      p[slot+int(DstOff::D2Freeze)] = p[slot+int(DstOff::S2Freeze)] = 1;
    if (test == 13 && i == 14336) p[a] = 1;
    cc.noteOnEdge = i == 2048;
    cc.voiceIdle = i >= 13312;
    const double note = i >= 2048 && !cc.voiceIdle && !dry ? .25*std::sin((i-2048)*.03125) : 0.;
    double l = i == 1024 ? .5 : note, r = i == 1536 ? -.5 : -note*.75;
    auto& w = expected[i];
    w[0] = l; w[1] = r;
    double x = l, y = r;
    FilterContext fc{rate,cc.noteHz,cc.noteOnEdge,cc.voiceIdle};
    DestructionContext dc{rate,cc.voiceIdle,quality};
    int elapsed = 0;
    for (int j = 0; j < 3; ++j) {
      const int slot = (j+(post ? 1 : 0))%3;
      if (!slot) filter->process(x,y,p.data(),fb,fc);
      else {
        auto& fx = d[slot-1];
        fx.process(x,y,p.data(),slot == 1 ? a : b,dc);
        const int t = fx.activeType();
        const int lag = t == 8 ? 512 << fft : t == 1 ? n1LatencyFor(quality) : 0;
        CHECK(lag == fx.latency());
        elapsed += lag;
        frozen |= fx.frozen();
      }
      delay[j+1] = elapsed;
      w[2*j+2] = x; w[2*j+3] = y;
    }
    chain->process(l,r,p.data(),cc);
    identical(x,l); identical(y,r);
    const auto& meta = frame.layout;
    CHECK(meta.post == post && meta.type[0] == filter->activeType());
    CHECK(meta.type[1] == d[0].activeType() && meta.type[2] == d[1].activeType());
    CHECK(elapsed == chain->latency());
    for (int j = 0; j < 4; ++j) CHECK(meta.delay[j] == delay[j]);
    actual[i] = frame.values;
    for (int j = 0; j < 8; ++j) identical(w[j],actual[i][j]);
    changed |= test == 13 && i > 14336 && meta.type[1] == 1;
    tail |= cc.voiceIdle && (x != 0 || y != 0);
    // Fenêtre à dates sources égales. Ne jamais franchir un changement de retard.
    if (i >= elapsed && (test != 13 || i < 14336)) {
      for (int j = 0; j < 4; ++j) for (int c = 0; c < 2; ++c) {
        const auto value = actual[i-elapsed+meta.delay[j]][2*j+c];
        identical(expected[i-elapsed+delay[j]][2*j+c],value);
        if (dry) CHECK(value == expected[i-elapsed][c]);
      }
      ++windows;
    }
  }
  if (test == 13) CHECK(changed);
  if (test == 6 || (test >= 8 && test <= 11)) CHECK(frozen && tail);
  if (dry) CHECK(delay[3] == 8192);
}

std::vector<Row> stream(int profile) {
  auto e = std::make_unique<Engine>();
  CHECK(e->prepare(48000,64));
  auto& channel = e->telemetry().observation;
  CHECK(channel.request(profile));
  std::vector<Row> rows;
  float l[513],r[513];
  for (int block = 0; block < 60; ++block) {
    const auto key = block ? MidiEvent::noteOff(13,60) : MidiEvent::noteOn(7,60,106);
    e->process(l,r,513,&key,block == 0 || block == 30);
    while (const auto* packet = channel.front()) {
      const auto& h = packet->header;
      CHECK(h.profile == profile && h.date == rows.size() && h.factor == 1 && h.rate == 48000);
      CHECK(h.count > 0 && h.count <= 64 && h.layout.delay[3] == 0);
      for (int i = 0; i < h.count; ++i) {
        const auto& v = packet->data[i];
        for (int k = 2; k < 8; ++k) identical(v[k%2],v[k]);
        rows.push_back(v);
      }
      channel.pop();
    }
  }
  CHECK(rows.size() == 60*513 && !channel.losses());
  return rows;
}

void observations() {
  int trials = 0;
  for (int loc = 0; loc < 3; ++loc) for (bool post : {false,true})
    for (auto q : {Quality::Normal,Quality::High}) for (int test = 0; test < 14; ++test) {
      try { replay(loc,post,q,test); }
      catch (...) {
        std::fprintf(stderr,"chaîne %d POST %d qualité %d cas %d\n",loc,post,int(q),test);
        throw;
      }
      ++trials;
    }
  CHECK(trials == 168 && windows > 0);
  const auto wt = stream(1), fm = stream(2), g = stream(3);
  bool sound = false;
  for (size_t t = 0; t < g.size(); ++t) for (int c = 0; c < 2; ++c) {
    identical(wt[t][c]+fm[t][c],g[t][c]);
    sound |= g[t][c] != 0;
  }
  CHECK(sound);
  std::printf("U1M-P3 PASS %d/168 dates=%d fenêtres=%lld moteur=%zu\n",trials,trials*length,windows,3*g.size());
}

// Stimulus privé, indépendant de P3. Les D2 gelés relisent les valeurs
// binaires exactes des deux captures. Le chemin sec de S2 retarde WT de
// 512 dates. L'alignement doit donc retarder FM d'autant.
Pair capture(int source, int i) {
  if (i < 0) return {};
  i %= 4096;
  if (i == 32) return source ? Pair{.5,.5} : Pair{.25,.25};
  if (i >= 256 && i < 512) return source ? Pair{.25,-.25} : Pair{.75,-.75};
  if (i >= 1024 && i < 2048) return source ? Pair{-.5,.25} : Pair{.25,.5};
  return {};
}

void mixTest(int profile, int mode, int reverse, double amount) {
  auto p = ParamValues::defaults();
  p[ParamId::CrossAudioMode] = float(mode);
  p[ParamId::CrossAmDir] = float(reverse);
  p[ParamId::CrossAudioAmount] = float(amount);
  auto captures = std::make_unique<CaptureSet>();
  for (int k : {0,1}) {
    const auto base = k ? ParamId::DstFm1Type : ParamId::DstWt1Type;
    const auto set = [&](DstOff d, float value) { p.v[idx(base)+int(d)] = value; };
    set(DstOff::Type,6);
    set(DstOff::Arm,1);
    set(DstOff::D2Freeze,1);
    set(DstOff::D2Xfade,0);
    set(DstOff::D2Speed,1);
    CaptureAsset asset{2*k,0,48000,4096,{}};
    for (int i = 0; i < 4096; ++i)
      for (double v : capture(k,i)) asset.data.push_back(float(v));
    captures->items.push_back(std::move(asset));
  }
  p[ParamId::DstWt2Type] = 8;
  p[ParamId::DstWt2Mix] = 0;
  p[ParamId::DstWt2S2Fft] = 0;
  auto engine = std::make_unique<Engine>();
  engine->setParameters(p);
  CHECK(engine->prepare(48000,256));
  TransportInfo transport;
  transport.valid = transport.playing = true;
  engine->setTransport(transport);
  float l[256],r[256];
  for (int i = 0; i < 8; ++i) engine->process(l,r,256,nullptr,0);
  auto& tele = engine->telemetry();
  CHECK(tele.autonomyAuthorized.load());
  engine->captureExchange().publish(std::move(captures));
  auto& q = tele.observation;
  CHECK(q.request(profile));
  witness::Levels levels;
  for (int k = 0; k < 3; ++k)
    levels.follower[k].setup(48000,p.v[idx(ParamId::Fol1Attack)+2*k],p.v[idx(ParamId::Fol1Release)+2*k]);
  const int total = profile == 4 ? 8192 : 192000;
  int i = 0;
  while (i < total) {
    engine->process(l,r,256,nullptr,0);
    int end = i+256;
    while (const auto* packet = q.front()) {
      const auto& h = packet->header;
      CHECK(h.profile == profile && h.date == uint64_t(i+2048) && h.count == 64);
      CHECK(h.layout.delay[0] == 512 && h.layout.delay[1] == 0);
      if (profile == 4) CHECK(h.flags == (mode | (reverse << 2)));
      for (int j = 0; j < h.count; ++j,++i) {
        const auto w = capture(0,i-512), f = capture(1,i-512);
        const auto& row = packet->data[j];
        Pair g{};
        for (int c = 0; c < 2; ++c) {
          g[c] = witness::cross(mode,reverse,f[c],w[c],amount);
          if (profile == 4) {
            identical(w[c],row[c]);
            identical(f[c],row[2+c]);
            identical(amount,row[4]);
            identical(g[c],row[5+c]);
          }
        }
        if (profile == 5 || profile == 14) for (int k = 0; k < 3; ++k) {
          const auto prior = levels.follower[k].value();
          const auto ref = levels.next(k,k == 0 ? w : k == 1 ? f : g);
          identical(ref[0],row[2*k]);
          identical(ref[1],row[2*k+1]);
          if (i == end-1) {
            const auto mod = int(ModSource::Follower1)+k;
            identical(float(prior),tele.sources[mod].load());
          }
        }
      }
      q.pop();
    }
    CHECK(i == end && !q.losses());
  }
}

void mixAndLevels() {
  for (int mode = 0; mode < 4; ++mode) for (int dir : {0,1})
    for (double a : {0.,.5,1.}) mixTest(4,mode,dir,a);
  // Vérifier aussi les deux extrêmes de balance sur une vraie note.
  for (int side : {-1,1}) {
    auto p = ParamValues::defaults();
    p[ParamId::PerfBalance] = float(side);
    auto e = std::make_unique<Engine>();
    e->setParameters(p);
    CHECK(e->prepare(48000,256));
    auto& q = e->telemetry().observation;
    CHECK(q.request(4));
    float l[2048],r[2048];
    const auto key = MidiEvent::noteOn(0,60,104);
    e->process(l,r,2048,&key,1);
    int dates = 0;
    bool heard = false;
    while (const auto* packet = q.front()) {
      for (int j = 0; j < packet->header.count; ++j) {
        const auto& v = packet->data[j];
        for (int c = 0; c < 2; ++c) {
          CHECK(v[(side > 0 ? 0 : 2)+c] == 0.);
          identical(v[c]+v[2+c],v[5+c]);
          heard |= v[5+c] != 0;
        }
        ++dates;
      }
      q.pop();
    }
    CHECK(heard && dates == 2048);
  }
  std::puts("U1M-X4 PASS 24/24 dates=196608 balances=2/2");
  mixTest(5,0,0,.5);
  std::puts("U1M-R6 PASS 192000/192000 valeurs=1152000");
}

// Une seule publication et la dernière date du bloc hôte, même découpé.
// La mémoire de transport est partagée avec les séries.
ObservationSnapshot snapshot(Engine& e, int profile, int n, uint64_t date, const MidiEvent* key = nullptr) {
  float l[512],r[512];
  CHECK(n <= 512);
  e.process(l,r,n,key,key ? 1 : 0);
  auto& channel = e.telemetry().observation;
  const auto* packet = channel.front();
  CHECK(packet && packet->header.profile == profile && packet->header.count == 1);
  CHECK(packet->header.date == date && !channel.losses());
  ObservationSnapshot result{};
  if (profile == 7) result.z = ZPoint{};
  std::memcpy(&result,packet->data.data(),sizeof result);
  channel.pop();
  CHECK(!channel.front());
  return result;
}

void ports(Engine& e, ParamValues p, int profile) {
  p[ParamId::Op1Tune] = 1;
  p[ParamId::Op1Ac] = 0;
  e.setParameters(p);
  CHECK(e.prepare(48000,64));
  RouteTable routes;
  using Op = RouteTable::Op;
  CHECK(routes.apply({Op::add(kNodeOP1,kPortWtX),Op::add(kNodeOP1,kPortWtY),Op::add(kNodeOP1,kPortWtZ)}).ok);
  e.setTopologyImmediate(routes.compile());
  CHECK(e.telemetry().observation.request(profile));
}

void tableTests() {
  const auto saw = FactoryBanks::get("factory:saw");
  const auto grid = FactoryBanks::get("factory:pwm");
  CHECK(saw && grid && grid->numWaves() == 16);
  // 4 x 4, les deux axes passent les bords. Même matériau que la banque PWM.
  std::string err;
  const auto square = WtBank::build("u1:4x4","4x4",4,4,grid->raw(),WtBank::Options{},err);
  CHECK(square);
  const auto event = MidiEvent::controller(257,1,55);
  for (const auto& bank : {saw,square}) for (int edge = 0; edge < 3; ++edge)
    for (double v : {-.25,0.,.5,1.,1.25}) for (int stepped : {0,1}) {
      auto e = std::make_unique<Engine>(bank);
      auto p = ParamValues::defaults();
      p[ParamId::WtX] = p[ParamId::WtY] = .5f;
      p[ParamId::WtXBound] = p[ParamId::WtYBound] = float(edge);
      p[ParamId::WtXMorph] = p[ParamId::WtYMorph] = float(stepped);
      p[ParamId::Op1Fixed] = 12000;  // 257 tours de quart de cycle, sinus = +1
      p[ParamId::DepthOp1WtX] = float(v-.5);
      p[ParamId::DepthOp1WtY] = float(.5-v);
      ports(*e,p,6);
      auto s = snapshot(*e,6,258,257,&event);
      CHECK(s.bank.known && bank->id() == s.bank.id.data() && s.bank.nx == bank->nx() && s.bank.ny == bank->ny());
      CHECK(!s.spectral && s.wt.a.known && !s.wt.b.known);
      identical(v,s.wt.x); identical(1.-v,s.wt.y);
      const auto x = witness::axis(v,bank->nx(),edge,stepped);
      const auto y = witness::axis(1.-v,bank->ny(),edge,stepped);
      const auto& a = s.wt.a;
      CHECK(a.x0 == x.a && a.x1 == x.b && a.y0 == y.a && a.y1 == y.b);
      identical(x.fraction,a.fx); identical(y.fraction,a.fy);
    }
  // Lecture principale en synchro dure, l'ancienne trajectoire ne doit
  // pas l'écraser. À chaque 4e date le maître OP1 revient exactement à 0.
  auto e = std::make_unique<Engine>(saw);
  auto p = ParamValues::defaults();
  p[ParamId::Op1Fixed] = 12000;
  p[ParamId::WtSync] = p[ParamId::WtSyncSrc] = 1;
  ports(*e,p,6);
  const auto note = MidiEvent::noteOn(0,69,100);
  double phase = 0.;
  for (int i = 0; i < 128; ++i) {
    if (i%4 == 0) phase = 0.;
    const auto s = snapshot(*e,6,1,i,i ? nullptr : &note);
    identical(phase,s.wt.phase);
    identical(saw->read(0,phase,440./48000.,false,false),s.wt.sample);
    phase += 440./48000.;
  }
  e = std::make_unique<Engine>(square);
  p = ParamValues::defaults();
  p[ParamId::WtXMorph] = 2;
  p[ParamId::WtX] = .25f;
  p[ParamId::DepthOp1WtX] = .5f;
  p[ParamId::Op1Fixed] = 93.75f;  // sinus = 0 puis +1 à la date 128
  ports(*e,p,6);
  auto first = snapshot(*e,6,128,127);
  for (int i = 0; i < 128; ++i) {
    auto s = snapshot(*e,6,1,128+i);
    CHECK(s.spectral && s.wt.a.known && s.wt.b.known);
    identical(.25,s.wt.a.x); identical(.75,s.wt.b.x);
    identical(witness::weight(127-i),s.wt.weight);
  }
  e->bankExchange().publish(std::make_unique<BankRef>(BankRef{saw}));
  auto down = snapshot(*e,6,64,319);
  CHECK(down.bank.generation == first.bank.generation && down.fade == -1);
  identical(81./144.,down.wt.gain);
  auto up = snapshot(*e,6,128,447);
  CHECK(up.bank.generation > first.bank.generation && up.bank.known && up.bank.id.data() == saw->id());
  CHECK(up.fade == 1 && !up.spectral && up.wt.a.known && !up.wt.b.known);
  identical(1.-97./144.,up.wt.gain);
  CHECK(e->telemetry().observation.request(0));
  e->process(nullptr,nullptr,0,nullptr,0);
  auto& channel = e->telemetry().observation;
  for (int view : {6,7}) {
    CHECK(channel.request(view));
    float l[129],r[129];
    const auto loss = channel.losses();
    for (int i = 0; i < 66; ++i) e->process(l,r,129,nullptr,0);
    CHECK(channel.losses() == loss+2);
    for (int i = 0; i < 64; ++i) {
      auto packet = channel.front();
      CHECK(packet && packet->header.profile == view && packet->header.count == 1);
      channel.pop();
    }
    CHECK(!channel.front());
  }
  std::puts("U1M-W6 PASS 60/60 synchro=128/128 poids=128/128 banque=2/2");
}

void zTests() {
  auto e = std::make_unique<Engine>();
  const auto event = MidiEvent::controller(257,1,55);
  for (double z : {-.25,0.,.5,1.,1.25}) for (int curve = 0; curve < 4; ++curve)
    for (int order : {0,1}) for (float depth : {0.f,.5f}) {
      auto p = ParamValues::defaults();
      p[ParamId::WtZ] = .5f;
      p[ParamId::Op1Fixed] = 12000;
      p[ParamId::DepthOp1WtZ] = float(z-.5);
      p[ParamId::WtZOrder] = float(order);
      p[ParamId::WtZAType] = 2;
      p[ParamId::WtZBType] = 0;
      p[ParamId::WtZADepth] = depth;
      p[ParamId::WtZBDepth] = .75f;
      p[ParamId::WtZACurve] = float(curve);
      p[ParamId::WtZBCurve] = float(3-curve);
      ports(*e,p,7);
      const auto s = snapshot(*e,7,258,257,&event);
      identical(std::clamp(z,0.,1.),s.z.value);
      CHECK(s.z.reverse == order && s.z.type[0] == 2 && s.z.type[1] == 0);
      identical(witness::dose(z,depth,curve),s.z.dose[0]);
      identical(witness::dose(z,.75,3-curve),s.z.dose[1]);
      CHECK(s.z.active[0] == (depth > 0 && z > 0) && !s.z.active[1]);
    }
  std::puts("U1M-Z3 PASS 80/80 doses=160/160");
}

void lfoTests() {
  // 4 secondes par forme et par mode, au départ réel. Deux notes dans le
  // premier bloc, le legato de la troisième variante ne doit pas relancer.
  for (int k = 0; k < 4; ++k) for (int variant = 0; variant < 3; ++variant) {
    const bool free = variant == 1, bypass = variant == 2;
    const int view = 8+k;
    auto p = ParamValues::defaults();
    const int b = idx(ParamId::Lfo1Shape)+6*k, d = idx(ParamId::Lfo1Delay)+4*k;
    p.v[b] = 2;
    p.v[b+1] = 3;
    p.v[b+2] = free;
    p.v[b+3] = 5;
    p.v[b+4] = 0;
    p.v[b+5] = !free;
    p[ParamId::VoiceMode] = bypass;
    p.v[d] = bypass ? 0.f : .001f;
    p.v[d+1] = bypass ? 0.f : .008f;
    p.v[d+2] = bypass ? 0.f : .002f;
    p.v[d+3] = !bypass && !free;
    auto e = std::make_unique<Engine>();
    e->setParameters(p);
    CHECK(e->prepare(48000,128));
    auto& q = e->telemetry().observation;
    CHECK(q.request(view));
    witness::Shape model;
    double phase = 0;
    float l[128],r[128];
    MidiEvent notes[] = {MidiEvent::noteOn(0,60,106),MidiEvent::noteOn(91,67,103)};
    int tick = 0;
    while (tick < 192000) {
      TransportInfo transport;
      transport.valid = transport.hasPpq = transport.hasBpm = transport.playing = true;
      transport.bpm = 120;
      transport.looping = transport.hasLoop = true;
      transport.loopStart = 0;
      transport.loopEnd = 4;
      transport.ppq = double(tick%96000)/24000.;
      e->setTransport(transport);
      e->process(l,r,128,notes,tick ? 0 : 2);
      const int end = tick+128;
      double ppq = transport.ppq;
      while (const auto* packet = q.front()) {
        const auto& h = packet->header;
        CHECK(h.date == uint64_t(tick) && h.profile == view && h.count && h.count <= 64);
        for (int j = 0; j < h.count; ++j,++tick) {
          const bool start = !tick || (variant == 0 && tick == 91);
          if (start) { model.trigger(); phase = 0.; }
          if (free) phase = ppq-std::floor(ppq);
          const double inc = (free ? 2. : 3.)/48000.;
          const auto ref = model.next(2.*phase-1.,inc,bypass ? 0 : 48,bypass ? 0 : 384,p.v[d+2],variant == 0);
          const int flags = (start ? free ? 4 : 2 : 0) | (model.held ? 1 : 0);
          CHECK(h.flags == flags);
          identical(ref[0],packet->data[j][0]);
          identical(ref[1],packet->data[j][1]);
          phase += inc;
          phase -= std::floor(phase);
          ppq += 2./48000.;
        }
        q.pop();
      }
      CHECK(tick == end && !q.losses());
    }
    // Une réouverture ne crée aucune origine de phase fictive.
    CHECK(q.request(0));
    e->process(l,r,1,nullptr,0);
    CHECK(q.request(view));
    e->process(l,r,1,nullptr,0);
    CHECK(q.front() && !(q.front()->header.flags & 6));
    q.pop();
  }
  std::puts("U1M-L4 PASS 12/12 dates=2304000 réouvertures=12/12");
}

// R2, R4, puis page commune. Les deux flux PCG du témoin sont privés.
// À 100 Hz, 480 additions binaires de 100/48000 restent juste sous 1.
// La date 0 fournit les couples initiaux, la fenêtre va de 1 à 192000.
void randomTest(int profile) {
  const bool random = profile != 13, chaos = profile != 12;
  auto p = ParamValues::defaults();
  p[ParamId::RndHoldRate] = p[ParamId::RndSmoothRate] = 100;
  p[ParamId::ChaosRate] = 1;
  auto e = std::make_unique<Engine>();
  e->setParameters(p);
  CHECK(e->prepare(48000,64));
  auto& channel = e->telemetry().observation;
  CHECK(channel.request(profile));
  uint64_t date = 0, generation = 0;
  float l[480],r[480];
  for (int pass = 0; pass < 2; ++pass) {
    const uint64_t seed = pass ? 1031 : 20261218;
    e->setSeed(seed);
    witness::Random hold(seed,StreamId::RandomHold), smooth(seed,StreamId::RandomSmooth);
    witness::Lorenz model(seed);
    int edges[2]{}, initial = 0;
    double rates[] = {100.,100.,1.};
    const double targets[] = {13.,47.,17.};
    int cursor = 0;
    const int limit = pass ? 48000 : 192001;
    while (cursor < limit) {
      // Même rampe de 20 ms, horloge du témoin indépendante.
      if ((pass && !cursor) || (!pass && cursor == 96001)) {
        if (pass) {
          p[ParamId::RndHoldRate] = 13;
          p[ParamId::RndSmoothRate] = 47;
        }
        p[ParamId::ChaosRate] = 17;
        e->setParameters(p);
      }
      const int n = !pass && !cursor ? 1 : 480;
      const int end = cursor+n;
      e->process(l,r,n,nullptr,0);
      while (const auto* packet = channel.front()) {
        const auto& h = packet->header;
        CHECK(h.date == date && h.profile == profile && h.count && h.count <= 64 && h.flags <= 4);
        if (!cursor) { CHECK(h.generation > generation); generation = h.generation; }
        CHECK(h.generation == generation);
        int index = 0;
        const auto event = [&](int source, bool first, Pair expected) {
          CHECK(index < h.flags);
          const auto& v = packet->events[index++];
          CHECK(v.date == date && v.source == source && v.initial == first);
          identical(expected[0],v.pair[0]);
          identical(expected[1],v.pair[1]);
          if (first) ++initial;
          else ++edges[source];
        };
        for (int i = 0; i < h.count; ++i,++date,++cursor) {
          const auto& data = packet->data[i];
          if (random && !cursor) {
            event(0,true,hold.state);
            event(1,true,smooth.state);
          }
          for (int k = 0; k < 3; ++k) {
            const int pos = pass ? cursor : cursor-96001;
            if (k == 2 && pass) rates[k] = 17.;
            else if ((pass || k == 2) && pos >= 0 && pos < 960) {
              rates[k] += (targets[k]-(k == 2 ? 1. : 100.))/960.;
              if (pos == 959) rates[k] = targets[k];
            }
          }
          if (random) {
            if (profile == 12) identical(hold.state[0],data[0]);
            if (hold.advance(rates[0])) event(0,false,hold.state);
            if (smooth.advance(rates[1])) event(1,false,smooth.state);
          }
          if (chaos) {
            const auto pair = model.next(rates[2]);
            const int col = profile == 14 ? 6 : 0;
            identical(pair[0],data[col]);
            identical(pair[1],data[col+1]);
          }
          if (profile == 14) for (int k = 0; k < 6; ++k) CHECK(data[k] == 0.);
        }
        CHECK(index == h.flags);
        channel.pop();
      }
      CHECK(cursor == end && !channel.losses());
    }
    if (random) {
      CHECK(initial == 2);
      if (!pass) CHECK(edges[0] == 400 && edges[1] == 400);
      else CHECK(edges[0] > 0 && edges[1] > edges[0]);
    }
  }
}

void randomAndChaos() {
  randomTest(12);
  std::puts("U1M-R2 PASS 800/800 initiaux=2/2 changement_de_graine=1/1 vitesses_variables=2/2");
  randomTest(13);
  randomTest(14);
  mixTest(14,0,0,.5);
  std::puts("U1M-R4 PASS 192000/192000 changement_de_graine=1/1 simultané=240001/240001 suiveurs_actifs=192000/192000");
}

void queues() {
  float l[6400],r[6400];
  auto a = std::make_unique<Engine>(), b = std::make_unique<Engine>();
  CHECK(a->prepare(48000,64) && b->prepare(96000,64,Quality::High));
  auto& u = a->telemetry().observation;
  auto& v = b->telemetry().observation;
  CHECK(!u.request(255) && !u.front());
  CHECK(u.request(1) && v.request(2));
  for (int i = 0; i < 260; ++i) a->process(l,r,64,nullptr,0);
  CHECK(u.losses() == 4 && !v.front());
  for (int i = 0; i < 256; ++i) {
    auto packet = u.front();
    CHECK(packet && packet->header.sequence == uint64_t(i) && packet->header.date == uint64_t(64*i));
    CHECK(packet->header.profile == 1 && packet->header.count == 64);
    u.pop();
  }
  CHECK(!u.front());
  a->process(l,r,1,nullptr,0);
  CHECK(u.front() && u.front()->header.sequence == 260 && u.front()->header.date == 16640);
  CHECK(u.front()->header.lost == 4);
  auto gen = u.front()->header.generation;
  u.pop();
  for (int i = 0; i < 90; ++i) {
    CHECK(u.request(1+i%3));
    a->process(l,r,17,nullptr,0);
    CHECK(u.front() && u.front()->header.profile == 1+i%3 && u.front()->header.generation > gen);
    gen = u.front()->header.generation;
    CHECK(u.request(0) && !u.front());
    a->process(l,r,7,nullptr,0);
    CHECK(!u.front());
    b->process(l,r,3200,nullptr,0);  // 30 Hz, 192 kHz internes
    int dates = 0;
    while (auto packet = v.front()) {
      const auto& h = packet->header;
      CHECK(h.profile == 2 && h.factor == 2 && h.rate == 192000 && h.count == 64);
      CHECK(h.date == uint64_t(i*6400+dates) && h.sequence == h.date/64);
      dates += h.count;
      v.pop();
    }
    CHECK(dates == 6400 && !v.losses());
  }
  CHECK(u.request(3));
  a->process(l,r,257,nullptr,0);
  CHECK(u.front());
  gen = u.front()->header.generation;
  while (u.front()) u.pop();
  a->setSeed(879);
  a->process(l,r,1,nullptr,0);
  CHECK(u.front() && u.front()->header.generation > gen);
  std::printf("U1M-FILE PASS 90/90 saturations=4/4 dates=576000 réserve=%zu index_et_état=%zu\n",
              sizeof(ObservationPacket)*256,sizeof u);
}
}
int main() try { observations(); queues(); mixAndLevels(); tableTests(); zTests(); lfoTests(); randomAndChaos(); return 0; }
catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }
