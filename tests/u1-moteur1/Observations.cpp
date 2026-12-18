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
int main() try { observations(); queues(); return 0; }
catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }
