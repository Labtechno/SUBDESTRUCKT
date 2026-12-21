#if defined(FO_CPU)
// FO-CPU. Chronologie et contrôles de préparation du banc TRAJETS.
#include "dsp/Filters.h"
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
  const int count=mode.at(1)-'0';
  const bool dual=mode.at(2)=='D', motion=mode.at(3)=='M';
  require(count==0 || count==1 || count==3,"count");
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
  const ParamId flt[]{ParamId::FltGlType,ParamId::FltWtType,ParamId::FltFmType};
  require(state.params[ParamId::WtLevel]>0 && state.params[ParamId::Op1Level]>0 &&
          state.params[ParamId::Op1Enable] && !state.params[ParamId::Op1Mute],"branches");
  double prev[3]{};
  unsigned changes=0;
#if FO_REFERENCE
  require(count==0 && !motion && !dual,"legacy");
#else
  for(int j=0;j<3;++j) {
    auto t=flt[j];
    require(state.params[t]==0,"ancien type");
    if(mode.at(4)=='H') continue;
    state.params[t]=j<count ? 5.f : 0.f;
    state.params[ParamId(idx(t)+int(FltOff::Stereo))]=dual;
    state.params[ParamId(idx(t)+int(FltOff::Spread))]=dual?.5f:0.f;
    state.params[vowelFor(t)]=.5f;
    if(motion && j<(mode.at(4)-'0')) {
      ModRoute r; r.source=ModSource::Lfo1; r.dest=vowelFor(t); r.rate=ModRate::Audio; r.depth=.4f;
      require(modAdd(state.mod,r).ok && modRouteStatus(state.mod).back()==ModInactive::Active,"LFO");
    }
  }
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
#if !FO_REFERENCE
    if(i>256) for(int j=0;j<count;++j) {
      auto id=flt[j];
      require(p->engine().testEffective(id)==5,"type");
      double v=p->engine().testEffective(vowelFor(id));
      if(i>257 && v!=prev[j]) changes|=1u<<j;
      prev[j]=v;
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
  require(changes==(motion ? (1u<<count)-1 : 0u),"modulation");
  require(active || p->engine().testCurrentNote()==60,"clavier");
  if (active) require(emitted && curves == 15, "notes ou courbes TENSOR absentes");
  require(sound, "silence");
  if (!proof) for (auto v : times) out << v << '\n';
  out.close();
  return 0;
} catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }

#else
// FO-SON. A case contains the historical state, MIDI schedule and every stereo word.
#include "plugin/PluginProcessor.h"
#include "core/PresetOps.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace sbd;
using Id=ParamId;
namespace fs=std::filesystem;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

int main(int argc,char** argv) try {
  CHECK(argc==4 || (!FO_REFERENCE && argc==5));
  const bool moving=argc==5;
  juce::ScopedJuceInitialiser_GUI gui;
  fs::path dir(argv[1]);
  const int rate=std::stoi(argv[2]), block=std::stoi(argv[3]);
  CHECK(fs::create_directory(dir));
  MidiLearnMap::setPathOverride((dir/"midi").string());
  ui::DisplayPrefs::setPathOverride((dir/"display").string());
  ui::help::Prefs::setPathOverride((dir/"help").string());
  auto bank=factoryPresets();
  CHECK(bank.size()==7);
  const Id types[]{Id::FltWtType,Id::FltFmType,Id::FltGlType};
  std::ofstream out(dir/"scenes.bin",std::ios::binary);
  out.exceptions(std::ios::badbit|std::ios::failbit);
  auto word=[&](auto x){out.write(reinterpret_cast<const char*>(&x),sizeof x);};
  int done=0;
  for(auto q:{Quality::Eco,Quality::Normal,Quality::High}) for(bool offline:{false,true}) {
    for(int n=-7;n<125;++n) {
      auto s=n<0?bank[size_t(7+n)].second:defaultState();
      if(n>=0) {
        s.params[types[0]]=float(n/25);
        s.params[types[1]]=float(n/5%5);
        s.params[types[2]]=float(n%5);
        CHECK(s.params[Id::WtLevel]>0 && s.params[Id::Op1Level]>0 && s.params[Id::Op1Enable]>0);
      }
      auto p=std::make_unique<SubdestrucktProcessor>(dir.string());
      CHECK(p->applyPresetState(s,"FO"));
      p->setQuality(q);
      p->setNonRealtime(offline);
      p->prepareToPlay(rate,block);
      CHECK(p->engine().setup().supported && p->quality()==q);
      word(n); word(int(q)); word(offline); word(p->getLatencySamples());
      const auto bytes=encodeState(p->snapshotState(),"FO",StateScope::Daw);
      word(bytes.size()); out<<bytes;
      float peak=0;
      const int total=rate/4;
      for(int pos=0;pos<total;pos+=block) {
        const int length=std::min(block,total-pos);
        juce::AudioBuffer<float> buf(2,length);
        buf.clear();
        juce::MidiBuffer midi;
        auto event=[&](int at,const juce::MidiMessage& msg){
          if(at>=pos && at<pos+length) midi.addEvent(msg,at-pos);
        };
        event(rate/100,juce::MidiMessage::noteOn(1,60,juce::uint8(103)));
        event(rate/8,juce::MidiMessage::noteOff(1,60));
        if(pos<=rate/14 && pos+length>rate/14 && n>=0) {
          for(auto id:types) {
            auto* a=p->parameters().param(idx(id));
            a->setValueNotifyingHost(a->convertTo0to1(float((int(s.params[id])+1)%5)));
          }
        }
#if !FO_REFERENCE
        if(moving) for(int j=782;j<788;++j)
          p->parameters().param(j)->setValueNotifyingHost(float(((pos/block)+j)%17)/16.f);
#endif
        p->processBlock(buf,midi);
        word(length); word(midi.getNumEvents());
        for(const auto meta:midi) {
          word(meta.samplePosition); word(meta.numBytes);
          out.write(reinterpret_cast<const char*>(meta.data),meta.numBytes);
        }
        for(int i=0;i<length;++i) for(int c=0;c<2;++c) {
          float x=buf.getSample(c,i);
          CHECK(std::isfinite(x));
          peak=std::max(peak,std::abs(x));
          word(x);
        }
      }
      CHECK(peak>0);
      p->releaseResources();
      ++done;
    }
  }
  out.close();
  CHECK(done==792);
  std::cout<<rate<<" "<<block<<" "<<done<<" scenes\n";
  return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
#endif
