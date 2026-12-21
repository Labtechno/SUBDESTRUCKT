// FO-RT, mêmes interceptions que TRAJETS, deux compilations indépendantes.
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
  int blocks=0;
  for(bool offline:{false,true}) for(bool open:{false,true}) {
    auto a=std::make_unique<SubdestrucktProcessor>(dir);
    auto b=std::make_unique<SubdestrucktProcessor>(dir);
    auto bank=factoryPresets();
    std::vector<std::unique_ptr<juce::AudioProcessorEditor>> editors;
    for(auto* p:{a.get(),b.get()}) {
      auto state=bank.at(6).second;
#if !FO_REFERENCE
      for(auto t:{ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType}) {
        state.params[t]=5;
        state.params[vowelFor(t)]=.5f;
        ModRoute route;
        route.dest=vowelFor(t); route.source=ModSource::Lfo1; route.rate=ModRate::Audio; route.depth=.5f;
        VERIFY(modAdd(state.mod,route).ok);
      }
#endif
      VERIFY(p->applyPresetState(state,"Ring Destroyer"));
      p->setNonRealtime(offline);
      p->prepareToPlay(48000,64);
      if(open) editors.emplace_back(p->createEditor());
    }
    juce::AudioBuffer<float> data(2,4097);
    juce::MidiBuffer midi;
    midi.ensureSize(4096);
    float peak=0;
    for(int i=0;i<2757;++i) for(auto* p:{a.get(),b.get()}) {
      if(open && i==1900 && p==a.get()) editors.clear();

      const int sizes[]{1,64,257,512,4097};
      data.setSize(2,sizes[i%107==0?4:i%4],false,false,true);
      midi.clear();
      if(i%128==0) midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(110)),0);
      if(i%128==120) midi.addEvent(juce::MidiMessage::noteOff(1,60),0);
      if(i%128==0) p->parameters().param(idx(ParamId::OutLimiter))->setValue((i/128)%2);
      armed=true;
      p->processBlock(data,midi);
      armed=false;
      for(auto count:calls) VERIFY(!count);

      peak=std::max(peak,data.getMagnitude(0,data.getNumSamples()));
      ++blocks;
    }
    VERIFY(peak>0 && std::isfinite(peak));
  }
  VERIFY(blocks==22056);
  std::printf("FO-RT %d blocks 0 new/delete/locks/waits/IO\n",blocks);
}
