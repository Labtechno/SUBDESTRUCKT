// SUR-INIT, SUR-ETAT. Le processus hôte n'est lié à aucun objet du plugin.
#include "core/PresetOps.h"
#include <fstream>
#include <iomanip>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef SURETE_HOST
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
#ifdef SURETE_REFERENCE
constexpr float initial = 0;
#else
constexpr float initial = 1;
#endif
#define REQUIRE(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__) + " " #x); } while (false)
#ifdef SURETE_HOST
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

struct SceneB final : juce::AudioPlayHead {
  int frame=0;
  mutable int reads=0;
  juce::Optional<PositionInfo> getPosition() const override {
    ++reads;
    PositionInfo info;
    info.setIsPlaying(true);
    info.setTimeSignature(TimeSignature{4,4});
    info.setTimeInSamples(frame);
    info.setTimeInSeconds(double(frame)/48000);
    info.setBpm(120);
    const double ppq=frame/24000.;
    info.setPpqPosition(ppq);
    info.setPpqPositionOfLastBarStart(4*std::floor(ppq/4));
    return info;
  }
};

void run(const Str& dir, const Str& bundle, const Str& mode) {
  SceneB head;
  const bool playing=mode!="hot" && mode!="prepared-stop";
  const bool prepare=mode=="prepared" || mode=="prepared-stop";
  constexpr int maximum=64;
  REQUIRE(mode=="hot" || mode=="playing" || prepare);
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
  auto parameter=[&](Id id) {
    for (auto* q:a->getParameters()) if(q->getName(256)==juce::String(paramSpec(idx(id)).name)) return q;
    throw std::runtime_error("VST3 parameter");
  };
  auto* ceiling=parameter(Id::OutCeiling);
  auto* key=parameter(lim);
  REQUIRE(key->getDefaultValue()==0 && !key->isAutomatable() && ceiling->isAutomatable());
  std::ofstream meta(dir+"/host.txt");
  for (auto* p:a->getParameters()) {
    auto* hp=dynamic_cast<juce::HostedAudioProcessorParameter*>(p);
    REQUIRE(hp);
    meta<<p->getParameterIndex()<<' '<<hp->getParameterID()<<' '<<p->getName(256)<<' '
        <<p->getNumSteps()<<' '<<p->isAutomatable()<<' '<<std::hexfloat<<p->getDefaultValue()<<'\n';
  }
  meta.close();
  REQUIRE(meta);
  juce::AudioBuffer<float> audio(2,maximum);
  juce::MidiBuffer midi;
  auto process=[&](Plugin& p,bool play,int n=64) {
    audio.setSize(2,n,false,false,true);
    midi.clear(); audio.clear();
    if (play) midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(100)),17-head.frame);
    p.processBlock(audio,midi);

  };
  process(*a,false);
  REQUIRE(observed(*a).params[lim]==initial);
  for (int bit:{0,1}) {
    head.frame=0; head.reads=0;
    auto s=factoryPresets().at(6).second;
    s.params[lim]=float(bit);
    inject(*a,s);
    ceiling->setValue(0.75f);
    if (playing) a->setPlayHead(&head);
    if (prepare) {
      a->releaseResources();
      a->prepareToPlay(48000,maximum);
    }
    const int latency=a->getLatencySamples();
    std::vector<float> samples(15360*2);
    float peak=0;
    int peakAt=-1, channel=-1;
    while (head.frame<15360) {
      constexpr int n=64;
      process(*a,head.frame<=17 && head.frame+n>17,n);
      for (int j=0;j<n;++j) for (int ch=0;ch<2;++ch) {
        const float v=audio.getSample(ch,j);
        REQUIRE(std::isfinite(v));
        samples[2*(head.frame+j)+ch]=v;
        if(std::abs(v)>peak) { peak=std::abs(v); peakAt=head.frame+j; channel=ch; }
      }
      head.frame+=n;
    }
    auto now=observed(*a);
    const Str stem=dir+"/"+mode+"-"+std::to_string(bit);
    std::ofstream out(stem+".bin",std::ios::binary);
    out.write(reinterpret_cast<const char*>(&latency),4);
    out.write(reinterpret_cast<const char*>(samples.data()),samples.size()*sizeof(float));
    out.close();
    std::ofstream state(stem+".state");
    state<<encodeState(now,"SUR");
    state.close();
    std::cout<<std::setprecision(12)<<"VST3 "<<mode<<" peak="<<peak<<" frame="<<peakAt<<" ch="<<channel
             <<" limiter="<<now.params[lim]<<" ceiling="<<now.params[Id::OutCeiling]
             <<" gain="<<now.params[Id::OutGain]<<" tensor="<<now.params[Id::TensorEnabled]
             <<" latency="<<latency<<" rate=48000 block="<<maximum<<" prepared="<<prepare
             <<" playing="<<playing<<" bpm="<<(playing?120:0)<<" reads="<<head.reads
             <<" frames="<<head.frame<<std::endl;
    REQUIRE(out && state && a->getLatencySamples()==latency && (!playing || head.reads>0));
    REQUIRE(now.params[lim]==bit && now.params[Id::OutCeiling]==-6 && peak>0);
    // Une restauration à chaud ne recrée pas l'attaque du moteur préparé.
    // Les deux parcours restent obligatoires sur chacun des deux VST3.
    if (!bit && prepare)
      REQUIRE(initial ? peak<=0.9988493323326111f && peak>0.9885530946569389 : peak>1);
    if (!bit && !prepare) REQUIRE(peak<0.9885530946569389);
    REQUIRE(observed(*b).params[lim]==initial);
    juce::MemoryBlock data;
    a->getStateInformation(data);
    auto c=open();
    c->setStateInformation(data.getData(),int(data.getSize()));
    process(*c,false);
    REQUIRE(observed(*c)==now);
    c->releaseResources();

  }
  a->releaseResources(); b->releaseResources();
}
#else
using Processor=SubdestrucktProcessor;
Str legacy(int v, StateScope scope, int bit) {
  auto s=defaultState();
  s.params[lim]=float(bit);
  if (v==7) s.routes.back().enabled=false;
  if (v==8) {
    ModRoute r; r.source=ModSource::TensorA; r.dest=Id::WtX; r.depth=.25f;
    REQUIRE(modAdd(s.mod,r).ok);
    s.params[Id::TensorEnabled]=1;
  }
  if (v>=9) s.params[Id::TensorPattern]=1;
  std::istringstream input(encodeState(s,"SUR",scope));
  Str text="SUBDESTRUCKT_STATE "+std::to_string(v)+"\n", line;
  int i=0;
  while (std::getline(input,line)) {
    if (!line.find("SUBDESTRUCKT_STATE ")) continue;
    if (!line.find("param ")) {
      if (paramSpec(i++).version>v) continue;
    } else if (v==1 && line.find("topology ") && line.find("route ") && line!="end") continue;
    if (v==9 && !line.find("tensor_param tensor.enabled ")) continue;
    if (v==9 && line=="tensor_begin 2") line="tensor_begin 1";
    text+=line+"\n";
  }
  REQUIRE(i==kNumSoundParams);
  return text;
}

void run(const Str& dir,const Str&) {
  MidiLearnMap::setPathOverride(dir+"/midi");
  ui::DisplayPrefs::setPathOverride(dir+"/display");
  ui::help::Prefs::setPathOverride(dir+"/help");
  auto p=std::make_unique<Processor>(dir);
  std::ofstream canonical(dir+"/states.txt");
  auto save=[&] {
    juce::MemoryBlock data;
    p->getStateInformation(data);
    PluginState s; Str error;
    REQUIRE(decodeState(Str(static_cast<const char*>(data.getData()),data.getSize()),s,error));
    REQUIRE(s.params[lim]==p->parameters().base(idx(lim)));
    return s;
  };
  auto creation=[&](bool direct=false) {
    auto s=save();
    const auto modified=p->dirty();
    std::cout<<"SUR-INIT direct="<<direct<<" limiter="<<s.params[lim]<<" dirty="<<modified
             <<" name=["<<p->presetName()<<"] identity=["<<p->currentPresetIdentity()<<"]"<<std::endl;
    REQUIRE(s.params[lim]==initial);
    REQUIRE(modified==direct);
    s.params[lim]=1;
    canonical<<encodeState(s,"SUR");
  };
  REQUIRE(!p->canUndo() && !p->canRedo() && kNumParams==782);
  creation();
  for (int i=0;i<kNumParams;++i) {
    auto* a=p->parameters().param(i);
    const auto& spec=paramSpec(i);
    REQUIRE(a->getParameterIndex()==i && a->getDefaultValue()==a->convertTo0to1(spec.defaultValue));
    canonical<<a->getParameterID()<<' '<<a->getName(256)<<' '<<std::hexfloat<<spec.minValue<<' '
      <<spec.maxValue<<' '<<spec.defaultValue<<' '<<int(spec.type)<<' '<<a->isAutomatable()<<'\n';
    for (int k=0;k<=100;++k) canonical<<a->convertFrom0to1(k/100.f)<<' ';
    canonical<<'\n';
  }
  for (int rate:{44100,48000,96000}) {
    p->prepareToPlay(rate,64);
    juce::AudioBuffer<float> a(2,64); juce::MidiBuffer m;
    p->processBlock(a,m);
    REQUIRE(save().params[lim]==initial && !p->canUndo());
  }
  for (const auto& entry:factoryPresets()) {
    canonical<<encodeState(entry.second,"SUR",StateScope::Preset);
    REQUIRE(p->loadPreset(entry.first));
    if (entry.first.name=="Init (0.1.0-b5)") creation();
    else canonical<<encodeState(save(),"SUR");
  }
  REQUIRE(p->currentPresetIdentity()=="factory:Ring Destroyer" && !p->dirty());
  const auto baseline=p->snapshotState();
  p->loadDefaultPreset();
  creation(true);
  REQUIRE(p->presetName()=="Ring Destroyer" && p->currentPresetIdentity().empty());
  // Apply the same two states without loading a preset or replacing the comparison base.
  const auto reset=p->snapshotState();
  REQUIRE(p->applyState(baseline,true) && !p->dirty() && p->currentPresetIdentity().empty());
  REQUIRE(p->applyState(reset,true) && p->dirty() && p->currentPresetIdentity().empty());
  std::cout<<"SUR-INIT base=Ring Destroyer dirty=0/1"<<std::endl;
  for (int bit:{1,0}) {
    auto change=[](PluginState& s){ s.params[lim]=1-s.params[lim]; return true; };
    if (save().params[lim]!=bit) REQUIRE(p->transact(change,"limiter"));
    REQUIRE(p->transact(change,"limiter") && save().params[lim]!=bit && p->undo());
    REQUIRE(save().params[lim]==bit && p->redo() && save().params[lim]!=bit && p->undo());
    p->prepareToPlay(48000,maximum);
    { std::unique_ptr<juce::AudioProcessorEditor> editor(p->createEditor()); REQUIRE(editor); }
    REQUIRE(save().params[lim]==bit);
    p->setStateInformation(nullptr,0);
    REQUIRE(save().params[lim]==bit);
  }
  const Str name="Init (0.1.0-b5)";
  REQUIRE(p->savePreset(name,{}));
  std::filesystem::rename(std::filesystem::path(dir)/(PresetLibrary::sanitizeName(name)+".sdpreset"),
                          std::filesystem::path(dir)/(name+".sdpreset"));
  bool user=false;
  for (const auto& e:p->presets()) if (!e.factory && e.name==name) {
    p->loadDefaultPreset();
    user=p->loadPreset(e) && save().params[lim]==0;
  }
  REQUIRE(user);
  int valid=0, refused=0;
  for (int v=1;v<=10;++v) for (auto scope:{StateScope::Daw,StateScope::Preset}) {
    if ((v>=9 || v==1) && scope==StateScope::Preset) continue;
    for (int bit=0;bit<=(v>1);++bit) {
      auto text=legacy(v,scope,bit);
      Str err; PluginState s;
      REQUIRE(decodeState(text,s,err) && s.sourceVersion==v && s.params[lim]==bit);
      canonical<<text<<encodeState(s,"SUR",scope);
      p->setStateInformation(text.data(),int(text.size()));
      auto current=save();
      REQUIRE(current.params[lim]==bit);
      auto encoded=encodeState(current,"SUR");
      canonical<<encoded;
      auto clone=std::make_unique<Processor>(dir);
      clone->setStateInformation(encoded.data(),int(encoded.size()));
      REQUIRE(encodeState(clone->snapshotState(),"SUR")==encodeState(p->snapshotState(),"SUR"));
      ++valid;
      if (v==1) continue;
      auto pos=text.find("param out.limiter ");
      REQUIRE(pos!=Str::npos);
      auto line=text.substr(pos,text.find('\n',pos)+1-pos);
      for (auto replacement:{Str(),line+line,Str("param out.limiter 0x40000000 2\n")}) {
        auto bad=text; bad.replace(pos,line.size(),replacement);
        REQUIRE(!decodeState(bad,s,err));
        auto sentinel=defaultState(); sentinel.params[lim]=float(1-bit);
        REQUIRE(p->applyState(sentinel));
        auto before=p->encodeCurrentState();
        p->setStateInformation(bad.data(),int(bad.size()));
        REQUIRE(before==p->encodeCurrentState());
        ++refused;
      }
    }
  }
  canonical.close();
  REQUIRE(canonical && valid==33 && refused==96);
  std::cout<<"v1-v10 "<<valid<<" accepted "<<refused<<" refused\n";
}
#endif
int main(int argc,char** argv) try {
  juce::ScopedJuceInitialiser_GUI gui;
#ifdef SURETE_HOST
  REQUIRE(argc==4);
  run(argv[1],argv[2],argv[3]);
#else
  REQUIRE(argc==3);
  run(argv[1],argv[2]);
#endif
  return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
