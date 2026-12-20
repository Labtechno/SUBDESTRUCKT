// TR-ETAT. Extraction de l’état du composant selon le banc de sûreté.
#include "core/PresetOps.h"
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef TR_HOST
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#else
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#endif
using namespace sbd;
using Id = ParamId;
using Str = std::string;
constexpr auto lim = Id::OutLimiter;
constexpr float initial = 1;
#define REQUIRE(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__) + " " #x); } while (false)
ScenePaths drawing(unsigned mask) {
  ScenePaths p;
  p.mask = std::uint8_t(mask);
  for(unsigned i=0;i<4;++i) if(p.has(i))
    for(unsigned j=0;j<256;++j)
      p.loops[i][j]={std::uint16_t(128*j), std::uint16_t(32768-(i+1)*j)};
  return p;
}

#ifdef TR_HOST
using Plugin = juce::AudioPluginInstance;
// Lecture du composant VST3 comme pour T5B-HOST-01.
PluginState observed(Plugin& p) {
  juce::MemoryBlock data;
  p.getStateInformation(data);
  auto xml = juce::AudioProcessor::getXmlFromBinary(data.getData(), static_cast<int>(data.getSize()));
  REQUIRE(xml && xml->hasTagName("VST3PluginState"));
  auto* component = xml->getChildByName("IComponent");
  juce::MemoryBlock chunk;
  REQUIRE(component && chunk.fromBase64Encoding(component->getAllSubText()));
  Str text(static_cast<const char*>(chunk.getData()), chunk.getSize());
  const auto end = text.find("\nend\n");
  REQUIRE(end != Str::npos);
  PluginState state;
  Str error;
  REQUIRE(decodeState(text.substr(0, end + 5), state, error));
  return state;
}

void inject(Plugin& p, const PluginState& s) {
  const auto text = encodeState(s, "T5B");
  juce::XmlElement state("VST3PluginState");
  state.createNewChildElement("IComponent")->addTextElement(
      juce::MemoryBlock(text.data(), text.size()).toBase64Encoding());
  juce::MemoryBlock data;
  juce::AudioProcessor::copyXmlToBinary(state, data);
  p.setStateInformation(data.getData(), static_cast<int>(data.getSize()));
  REQUIRE(observed(p) == s);
}

int main(int argc, char** argv) try {
  juce::ScopedJuceInitialiser_GUI gui;
  REQUIRE(argc == 2);
  const Str bundle=argv[1];
  constexpr int maximum=64;
  juce::VST3PluginFormatHeadless format;
  juce::OwnedArray<juce::PluginDescription> types;
  format.findAllTypesForFile(types, juce::String(bundle));
  REQUIRE(types.size()==1);
  auto open = [&] {
    juce::String err;
    auto p = format.createInstanceFromDescription(*types[0],48000,maximum,err);
    REQUIRE(p);
    p->setRateAndBufferSizeDetails(48000,maximum);
    p->prepareToPlay(48000,maximum);
    REQUIRE(!p->getActiveEditor() && observed(*p).params[lim]==initial);
    return p;
  };
  auto a=open(), b=open();

  auto s=observed(*a);
  s.paths=drawing(15);
  s.paths.flags=2;
  s.paths.micros=60000;
  inject(*a,s);
  REQUIRE(observed(*b).paths==ScenePaths{});
  juce::MemoryBlock data;
  a->getStateInformation(data);
  b->setStateInformation(data.getData(),int(data.getSize()));
  REQUIRE(observed(*b)==s);
  a->releaseResources();
  a.reset();
  a=open();
  a->setStateInformation(data.getData(),int(data.getSize()));
  REQUIRE(observed(*a)==s);
  auto other=s;
  other.paths=drawing(3);
  inject(*b,other);
  REQUIRE(observed(*a)==s);
  a->releaseResources();
  b->releaseResources();
  std::cout<<"TR-ETAT VST3 duplication, isolation et réouverture PASS\n";
  return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
#else

void codec() {
  int trials=0, refused=0;
  PluginState s=defaultState(), out, sentinel=defaultState();
  sentinel.paths=drawing(4);
  Str err;
  for(unsigned mask=0;mask<16;++mask) for(int f=0;f<4;++f)
    for(int div=0;div<17;++div) for(auto us:{60000u,10000000u,300000000u})
      for(auto scope:{StateScope::Daw,StateScope::Preset}) {
        auto body=encodeState(defaultState(),"TR",scope);
        s.paths=drawing(mask);
        s.paths.flags=std::uint8_t(f);
        s.paths.division=std::uint8_t(div);
        s.paths.micros=us;
        auto raw=encodeState(s,"TR",scope);
        REQUIRE(raw.size()==body.size()+8230 && raw.substr(8230)==body);
        REQUIRE(raw.substr(0,21)=="SUBDESTRUCKT_PATHS 1\n" && raw[8229]=='\n');
        REQUIRE(decodeState(raw,out,err) && out==s && encodeState(out,"TR",scope)==raw);
        ++trials;
      }
  REQUIRE(trials==6528);
  s.paths=drawing(1);
  auto raw=encodeState(s,"TR");
  REQUIRE(raw.substr(21,24)=="01010500001e848000008000");
  auto reject=[&](const Str& text) {
    auto result=sentinel;
    REQUIRE(!decodeState(text,result,err) && result==sentinel);
    ++refused;
  };
  for(size_t n=0;n<raw.size();++n) reject(raw.substr(0,n));
  for(auto [offset,value]:std::initializer_list<std::pair<int,Str>>{
       {19,"2"},{21,"10"},{23,"04"},{25,"11"},{27,"01"},{29,"0000ea5f"},{29,"11e1a301"},
       {37,"8001"},{41,"8001"},{37,"000A"},{37,"--xx"},{37,Str(2048,'0')},
       {2085,"0001"},{8229," "},{8230,"SUBDESTRUCKT_STATE 11\n"}})
    reject(Str(raw).replace(offset,value.size(),value));
  reject(raw+"\n");
  reject(raw+"x");
  reject(raw.substr(0,8230)+raw);
  reject("SUBDESTRUCKT_STATE 11\n");
  for(int action=0;action<4;++action) {
    auto run=[&](PluginState& a) {
      RandomOptions o;
      if(action==0) REQUIRE(randomizeState(a,o).ok);
      if(action==1) REQUIRE(mutateState(a,o).ok);
      if(action>=2) {
        Evolver e;
        e.start(a,o,action==2?EvolveMode::Anchored:EvolveMode::Drift,2);
        for(int i=0;i<100;++i) e.step(.02);
        REQUIRE(e.commit(a));
      }
    };
    auto a=s,b=defaultState();
    run(a); run(b);
    REQUIRE(a.paths==s.paths && a.streamCounters==b.streamCounters);
    a.paths={};
    REQUIRE(a==b);
  }
  std::cout<<"TR-ETAT "<<trials<<" états, "<<refused<<" refus, quatre tirages PASS\n";
}
struct Listener : juce::AudioProcessorListener {
  int dirty=0;
  void audioProcessorParameterChanged(juce::AudioProcessor*, int, float) override {}
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails& d) override {
    if(d.nonParameterStateChanged) ++dirty;
  }
};
int main(int argc, char** argv) try {
  juce::ScopedJuceInitialiser_GUI gui;
  REQUIRE(argc==2);
  codec();
  Str dir=argv[1];
  MidiLearnMap::setPathOverride(dir+"/midi");
  ui::DisplayPrefs::setPathOverride(dir+"/display");
  ui::help::Prefs::setPathOverride(dir+"/help");
  Listener listener;
  auto p=std::make_unique<SubdestrucktProcessor>(dir);
  p->addListener(&listener);
  auto initialState=p->snapshotState();
  REQUIRE(initialState.paths==ScenePaths{} && initialState.params[lim]==1);
  auto write=[&](const ScenePaths& next,bool preview=false) {
    std::uint64_t revision;
    auto old=p->scenePaths(revision);
    int prior=listener.dirty;
    REQUIRE(p->editPaths(next,revision,preview));
    REQUIRE(listener.dirty==prior+int(!preview && old!=next));
    REQUIRE(p->snapshotState().paths==(preview?old:next));
  };
  auto one=drawing(1), two=drawing(3);
  write(one,true); write({}); write({});
  REQUIRE(!p->canUndo());
  write(one);
  write(one);
  REQUIRE(p->dirty() && p->canUndo());
  REQUIRE(p->setTensorParameter(Id::TensorEnabled,1));
  REQUIRE(p->transact([](PluginState& a){ a.params[Id::WtLevel]=.25f; return true; },"Level"));
  write(two);
  auto speed=two;
  for(unsigned i=0;i<30;++i) {speed.micros+=1000; write(speed,true);}
  write(speed);
  p->parameters().setExact(idx(Id::Op1Pan),.75f);
  REQUIRE(p->undo() && p->snapshotState().paths==two);
  REQUIRE(p->undo() && p->snapshotState().paths==one);
  REQUIRE(p->snapshotState().params[Id::Op1Pan]==.75f);
  REQUIRE(p->undo() && p->snapshotState().params[Id::WtLevel]==initialState.params[Id::WtLevel]);
  REQUIRE(p->undo() && !p->tensorEnabled());
  REQUIRE(p->undo() && !p->canUndo() && p->snapshotState().paths==ScenePaths{});
  for(int i=0;i<5;++i) REQUIRE(p->redo());
  REQUIRE(!p->canRedo() && p->tensorEnabled() && p->snapshotState().paths==speed);
  REQUIRE(p->savePreset("Trajets",{}));
  auto identity=p->currentPresetIdentity();
  REQUIRE(!identity.empty());
  write({});
  REQUIRE(p->currentPresetIdentity()==identity);
  bool found=false;
  for(auto& info:p->presets()) if(info.name=="Trajets") {
    REQUIRE(p->loadPreset(info) && p->snapshotState().paths==speed && p->tensorEnabled());
    found=true;
  }
  REQUIRE(found);
  auto project=p->snapshotState();
  project.params[Id::DstWt1Arm]=1;
  auto raw=encodeState(project,"TR");
  int prior=listener.dirty;
  p->setStateInformation(raw.data(),int(raw.size()));
  REQUIRE(listener.dirty==prior && p->snapshotState()==project && !p->autonomyAuthorized());
  REQUIRE(p->applyPresetState(project,"TR") && !anyArmed(p->snapshotState()));
  p->loadDefaultPreset();
  REQUIRE(p->snapshotState().paths==ScenePaths{} && p->snapshotState().params[lim]==1 && p->tensorEnabled());
  REQUIRE(p->applyPresetState(defaultState(),"legacy") && p->snapshotState().paths==ScenePaths{});
  p->removeListener(&listener);
  std::cout<<"TR-HIST notifications, domaines, annulation et presets PASS\n";
  return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
#endif
