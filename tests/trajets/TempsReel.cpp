// Mesures séparées des interceptions. Même chronologie TENSOR que le banc U1.
#ifdef TR_ENGINE
#include "engine/Engine.h"
static sbd::ScenePaths movingPaths(unsigned mask, bool fast, int shift=0) {
  sbd::ScenePaths paths;
  paths.mask=std::uint8_t(mask);
  paths.flags=fast?2:1;
  paths.micros=60000;
  paths.division=16;
  for(unsigned op=0;op<4;++op) if(paths.has(op))
    for(int i=0;i<256;++i) {
      auto x=std::abs(((i+shift+int(op)*16)&255)-128);
      paths.loops[op][size_t(i)]={std::uint16_t(x*256),std::uint16_t(32768-x*256)};
    }
  return paths;
}
#endif
#ifdef TR_CPU
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#include "support/TensorTestAccess.h"
#include "support/TensorPatterns.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace sbd;
namespace {
void require(bool ok, const char* cause) { if (!ok) throw std::runtime_error(cause); }
struct ClockHost final : juce::AudioPlayHead {
  PositionInfo pos;
  juce::Optional<PositionInfo> getPosition() const override { return pos; }
};
}

int main(int argc, char** argv) try {
  require(argc == 7, "arguments");
  const std::string mode(argv[1]);
  const int preset = std::stoi(argv[2]), rate = std::stoi(argv[3]), n = std::stoi(argv[4]);
  const bool active = mode.at(0) == 'A', proof = std::string(argv[5]) == "preuve";
  const bool isolated=mode.at(1)=='M';
  const int count=mode.at(2)-'0';
  require(count==0 || count==1 || count==4,"count");
  const auto dir = std::filesystem::path(argv[6]).parent_path().string();
  juce::ScopedJuceInitialiser_GUI gui;
  MidiLearnMap::setPathOverride(dir + "/midi");
  ui::DisplayPrefs::setPathOverride(dir + "/display");
  ui::help::Prefs::setPathOverride(dir + "/help");
  ClockHost host;
  host.pos.setIsPlaying(true);
  host.pos.setBpm(120);
  auto p = std::make_unique<SubdestrucktProcessor>(dir);
  auto bank = factoryPresets();
  auto state = bank.at(preset).second;
  require(bank.at(preset).first.name == (preset ? "Cross Metal" : "Init (0.1.0-b5)"), "preset");
  // Le juge compare l'audio exact. Pour les paires avec mouvement, isoler le
  // retour stéréo des OP sur les DEUX arbres. Les OP modulent toujours WT.
  if(isolated) for(auto id:{ParamId::Op1Mute,ParamId::Op2Mute,ParamId::Op3Mute,ParamId::Op4Mute})
    state.params[id]=1;
#ifdef TR_ENGINE
  const auto mask=(1u<<count)-1;
  state.paths=movingPaths(mask,mode.at(3)=='B');
  unsigned changes=0;
  double prev[4]{};
#else
  require(!count,"référence");
#endif
  state.params[ParamId::TensorEnabled] = active;
  if (active) {
    tensor::Sequencer seq(48000);
    t2::load(seq);
    require(editTensorMemory(state.tensor, 0, seq.patterns[0]).changed(), "motif");
    const ParamId dest[]{ParamId::WtX, ParamId::WtY, ParamId::WtLevel, ParamId::Op1Level};
    for (int i = 0; i < 4; ++i) {
      ModRoute r;
      r.source = static_cast<ModSource>(int(ModSource::TensorA) + i);
      r.dest = dest[i];
      r.rate = ModRate::Audio;
      r.depth = 0.125f;
      require(modAdd(state.mod, r).ok && modRouteStatus(state.mod).back() == ModInactive::Active, "route");
    }
  }
  require(p->applyPresetState(state, bank[preset].first.name), "chargement");
  p->setQuality(Quality::Normal);
  // Le preset charge le son seul. Installer séparément le projet sans
  // réarmer les réglages de son neutralisés par le chargement du preset.
  auto project = p->snapshotState();
  project.tensor = state.tensor;
  project.params[ParamId::TensorEnabled] = state.params[ParamId::TensorEnabled];
  require(p->applyState(project), "projet TENSOR");
  p->setPlayHead(&host);
  p->prepareToPlay(rate, n);
  require(p->engine().setup().supported, "préparation");
  const auto installed = p->snapshotState();
  require(installed.params.flag(ParamId::TensorEnabled) == active, "interrupteur TENSOR");
  require(installed.tensor == state.tensor, "mémoire TENSOR");
  require(installed.mod == state.mod, "liaisons TENSOR");
  bool emitted = false;
  unsigned curves = 0;
  std::ofstream out(argv[6], std::ios::binary);
  out.exceptions(std::ios::failbit | std::ios::badbit);
  juce::AudioBuffer<float> audio(2, n);
  juce::MidiBuffer midi;
  using Clock = std::chrono::steady_clock;
  std::array<long long, 2048> times{};
  bool sound=false; float peak=0;
  for (int i = 0; i < 2304; ++i) {
    host.pos.setTimeInSamples(int64_t(i) * n);
    host.pos.setPpqPosition(2.0 * i * n / rate);
    midi.clear();
    if (!active && !i) midi.addEvent(juce::MidiMessage::noteOn(1, 60, juce::uint8(100)), 17);
    audio.clear();
    const auto start = Clock::now();
    p->processBlock(audio, midi);
    const auto end = Clock::now();
#ifdef TR_ENGINE
    require(p->engine().activePaths()==mask,"masque lu");
    const ParamId pans[]{ParamId::Op1Pan,ParamId::Op2Pan,ParamId::Op3Pan,ParamId::Op4Pan};
    for (int j=0;j<count;++j) {
      double value=p->engine().testEffective(pans[j]);
      if(i>256 && value!=prev[j]) changes|=1u<<j;
      prev[j]=value;
    }
#endif
    // Lire le pont après le chronométrage sur les deux arbres.
    const auto& bridge = TensorTestAccess::bridge(p->engine());
    emitted |= bridge.emitted() == 48 || bridge.emitted() == 72;
    for (int c = 0; c < 4; ++c)
      if (bridge.output().curves[c] != 0) curves |= 1u << c;
    if (!active) require(!bridge.batches() && bridge.emitted() == -1 && !curves, "activité TENSOR sur OFF");
    if (i >= 256) times[i-256] = std::chrono::duration_cast<std::chrono::nanoseconds>(end-start).count();
    for(int k=0;k<n;++k) for(int c=0;c<2;++c) {
      float v=audio.getSample(c,k);
      require(std::isfinite(v),"non fini");
      if(i>=256) peak=std::max(peak,std::abs(v));
      sound |= v!=0;
      if(proof) {
        out.write(reinterpret_cast<const char*>(&v),4);
      }
    }
  }
  if(proof) std::printf("peak=%f emitted=%d curves=%u limiter=%d\n",peak,int(emitted),curves,int(installed.params.flag(ParamId::OutLimiter)));
#ifdef TR_ENGINE
  require(changes==mask && installed.paths==state.paths,"progression");
#endif
  require(active || p->engine().testCurrentNote()==60,"clavier");
  if (active) require(emitted && curves == 15, "notes ou courbes TENSOR absentes");
  require(sound, "silence");
  if (!proof) for (auto v : times) out << v << '\n';
  out.close();
  return 0;
} catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }

#else
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "engine/Engine.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
#include <new>
#include <pthread.h>
#include <thread>
#include <unistd.h>
#include <os/lock.h>

namespace {
thread_local bool armed = false;
thread_local unsigned calls[5]{};
void hit(int i) noexcept { if (armed) ++calls[i]; }
#define VERIFY(x) do { if (!(x)) { std::fprintf(stderr,"%d %s\n",__LINE__,#x); std::exit(1); } } while (false)
}
void* operator new(size_t n) {
  hit(0);
  if (auto* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](size_t n) { return ::operator new(n); }
void operator delete(void* p) noexcept { hit(1); std::free(p); }
void operator delete[](void* p) noexcept { ::operator delete(p); }
void operator delete(void* p, size_t) noexcept { ::operator delete(p); }
void operator delete[](void* p, size_t) noexcept { ::operator delete(p); }

// Les vrais symboles sont résolus avant le début du domaine mesuré.
#define PROBE(result,name,signature,arguments,category) \
  extern "C" result name signature { \
    static auto fn = reinterpret_cast<decltype(&name)>(dlsym(RTLD_NEXT,#name)); \
    if (!fn) std::abort(); \
    hit(category); \
    return fn arguments; \
  }
PROBE(int,pthread_mutex_lock,(pthread_mutex_t* m),(m),2)
PROBE(void,os_unfair_lock_lock,(os_unfair_lock_t m),(m),2)
PROBE(int,usleep,(useconds_t t),(t),3)
PROBE(ssize_t,write,(int fd,const void* ptr,size_t n),(fd,ptr,n),4)
PROBE(ssize_t,read,(int fd,void* ptr,size_t n),(fd,ptr,n),4)

int main(int argc,char** argv) {
  using namespace sbd;
  pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
  os_unfair_lock lock = OS_UNFAIR_LOCK_INIT;
  for (int pass = 0; pass <= 1; ++pass) {
    armed = pass != 0;
    void* memory = ::operator new(256);
    ::operator delete(memory);
    pthread_mutex_lock(&m);
    pthread_mutex_unlock(&m);
    os_unfair_lock_lock(&lock);
    os_unfair_lock_unlock(&lock);
    usleep(1);
    char c = 0;
    write(-1,&c,1);
    read(-1,&c,1);
    armed = false;
  }
  for (auto& n : calls) { VERIFY(n); n = 0; }
  static_assert(std::atomic<uint64_t>::is_always_lock_free && std::atomic<uint32_t>::is_always_lock_free);

  static_assert(std::atomic<float>::is_always_lock_free);
  VERIFY(argc==2);
  juce::ScopedJuceInitialiser_GUI gui;
  std::string dir=argv[1];
  MidiLearnMap::setPathOverride(dir+"/midi");
  ui::DisplayPrefs::setPathOverride(dir+"/display");
  ui::help::Prefs::setPathOverride(dir+"/help");
  static_assert(std::atomic<void*>::is_always_lock_free);
#ifdef TR_ENGINE
  {
    auto e=std::make_unique<Engine>();
    VERIFY(e->prepare(48000,64));
    auto& q=e->pathExchange();
    auto send=[&](unsigned rev) {
      q.publish(std::make_unique<SceneImage>(SceneImage{movingPaths(15,false,int(rev)),rev}));
    };
    float l[512],r[512];
    auto take=[&](unsigned revision) {
      armed=true;
      e->process(l,r,512,nullptr,0);
      armed=false;
      for(auto n:calls) VERIFY(!n);
      VERIFY(e->pathRevision()==revision && e->activePaths()==15);
      auto data=movingPaths(15,false,int(revision));
      ParamId px[]{ParamId::Op1Pan,ParamId::Op2Pan,ParamId::Op3Pan,ParamId::Op4Pan};
      ParamId py[]{ParamId::Op1Level,ParamId::Op2Level,ParamId::Op3Level,ParamId::Op4Level};
      for(int op=0;op<4;++op) {
        auto x=e->testEffective(px[op]),y=e->testEffective(py[op]);
        VERIFY(std::abs(x+2*y-1)<1.e-6);
        VERIFY(std::abs(x-(data.loops[size_t(op)][0].pan/16384.-1))<.03);
      }
    };
    for(unsigned rev=1;rev<=65;++rev) {send(rev);take(rev);}
    VERIFY(!q.canRetire());
    for(unsigned rev=66;rev<=200;++rev) send(rev);
    take(65);
    VERIFY(q.hasPending());
    q.collectGarbage();
    take(200);
    VERIFY(!q.hasPending());
  }
#endif
  int blocks=0;
  for(bool offline:{false,true}) for(bool open:{false,true}) {
    auto a=std::make_unique<SubdestrucktProcessor>(dir);
    auto b=std::make_unique<SubdestrucktProcessor>(dir);
    auto bank=factoryPresets();
    std::vector<std::unique_ptr<juce::AudioProcessorEditor>> editors;
    for(auto* p:{a.get(),b.get()}) {
      VERIFY(p->applyPresetState(bank.at(6).second,"Ring Destroyer"));
      p->setNonRealtime(offline);
      p->prepareToPlay(48000,64);
      if(open) editors.emplace_back(p->createEditor());
    }
    juce::AudioBuffer<float> data(2,257);
    juce::MidiBuffer midi;
    midi.ensureSize(4096);
    float peak=0;
    for(int i=0;i<2757;++i) for(auto* p:{a.get(),b.get()}) {
      if(open && i==1900 && p==a.get()) editors.clear();
#ifdef TR_ENGINE
      const unsigned mask=i<919?0:i<1838?1:15;
      std::uint64_t before;
      p->scenePaths(before);
      if(i==919 || i==1838 || (i>=2000 && i<2100))
        VERIFY(p->editPaths(movingPaths(mask,p==a.get(),i),before));
      std::uint64_t expected;
      p->scenePaths(expected);
#endif
      const int sizes[]{1,17,64,257,32};
      data.setSize(2,sizes[i%5],false,false,true);
      midi.clear();
      if(i%128==0) midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(110)),0);
      if(i%128==120) midi.addEvent(juce::MidiMessage::noteOff(1,60),0);
      if(i%128==0) p->parameters().param(idx(ParamId::OutLimiter))->setValue((i/128)%2);
      armed=true;
      p->processBlock(data,midi);
      armed=false;
      for(auto count:calls) VERIFY(!count);
#ifdef TR_ENGINE
      VERIFY(p->engine().pathRevision()==expected && p->engine().activePaths()==mask);
#endif
      peak=std::max(peak,data.getMagnitude(0,data.getNumSamples()));
      ++blocks;
    }
    VERIFY(peak>.9885531f);
  }
  VERIFY(blocks==22056);
  std::printf("TR-RT %d blocks 0 new/delete/locks/waits/IO\n",blocks);
}
#endif
