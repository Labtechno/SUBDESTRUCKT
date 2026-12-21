// FO-REG, FO-ÉTAT. The reference export writes once into a new private directory.
#include "core/PresetOps.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#ifdef FO_HOST
#if FO_REFERENCE
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#else
#include <juce_audio_processors/juce_audio_processors.h>
#endif
#else
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#endif

namespace fs = std::filesystem;
using namespace sbd;
using Id = ParamId;
using Str = std::string;
#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__) + " " #x); } while (false)
constexpr Id types[] = {Id::FltWtType,Id::FltFmType,Id::FltGlType};
constexpr const char* labels[] = {"Off","F1 Multimode","F2 Comb","F3 Nonlinear","F4 Modal","F5 Formant"};
constexpr int count = FO_REFERENCE ? 782 : 788;
static_assert(kNumParams == count);
int choice(int code, int i) { return code / (i == 0 ? 25 : i == 1 ? 5 : 1) % 5; }
void verify(const PluginState& s, int code) {
  for (int i=0;i<3;++i) CHECK(s.params[types[i]] == choice(code,i));
  for (int i=782;i<kNumParams;++i) CHECK(s.params.v[size_t(i)] == 0);
}
void save(const fs::path& path, const Str& data) {
  CHECK(!fs::exists(path));
  std::ofstream out(path,std::ios::binary);
  out.exceptions(std::ios::badbit | std::ios::failbit);
  out.write(data.data(), std::streamsize(data.size()));
  out.close();
}
PluginState restore(const Str& body) {
  PluginState s;
  Str err;
  if (!decodeState(body,s,err)) throw std::runtime_error(err);
  return s;
}
Str readFile(const fs::path& path) {
  std::ifstream f(path,std::ios::binary);
  CHECK(f);
  return Str(std::istreambuf_iterator<char>(f),{});
}
#ifndef FO_HOST
#if !FO_REFERENCE
void v11(SubdestrucktProcessor& p, const fs::path& dir, const fs::path& root) {
  auto copy=std::make_unique<SubdestrucktProcessor>(dir.string());
  const auto base=defaultState();
  const auto path=restore(readFile(root/"codec/0-1.state")).paths;
  int roundtrips=0, rejects=0;
  auto roundtrip=[&](const PluginState& s, StateScope scope) {
    auto bytes=encodeState(s,"FO",scope);
    const bool song=scope==StateScope::Daw;
    CHECK(bytes.find("SUBDESTRUCKT_STATE 11\n")!=Str::npos);
    CHECK((bytes.find("\ntensor_begin 2\n")!=Str::npos)==song);
    const auto decoded=restore(bytes);
    CHECK(decoded.paths==s.paths && decoded.mod==s.mod);
    CHECK(encodeState(decoded,"FO",scope)==bytes);
    if(song) {
      p.setStateInformation(bytes.data(),int(bytes.size()));
      copy->setStateInformation(bytes.data(),int(bytes.size()));
    } else {
      auto old=p.snapshotState();
      CHECK(p.applyPresetState(decoded,"FO") && copy->applyPresetState(decoded,"FO"));
      auto now=p.snapshotState();
      CHECK(now.tensor==old.tensor);
      for(int i=735;i<782;++i) CHECK(now.params.v[i]==old.params.v[i]);
    }
    for(auto* q:{&p,copy.get()}) CHECK(encodeState(q->snapshotState(),"FO",scope)==bytes);
    ++roundtrips;
  };
  for(int mask=0;mask<8;++mask) for(bool paths:{false,true}) for(bool on:{false,true}) {
    auto s=base;
    if(paths) s.paths=path;
    s.params[Id::TensorEnabled]=float(on);
    for(int j=0;j<3;++j) {
      auto t=types[j];
      s.params[t]=(mask&(1<<j))?5.f:float(j+1);
      s.params[vowelFor(t)]=float(j+1)/7;
      s.params[shiftFor(t)]=float(j-1)*11.5f;
    }
    roundtrip(s,StateScope::Daw);
    roundtrip(s,StateScope::Preset);
  }
  for(auto t:types) {
    auto s=base;
    s.params[t]=5;
    roundtrip(s,StateScope::Daw);
    roundtrip(s,StateScope::Preset);
    for(auto id:{vowelFor(t),shiftFor(t)}) {
      auto link=base;
      ModRoute r;
      r.source=ModSource::Lfo1; r.dest=id; r.depth=.75f; r.enabled=false;
      CHECK(modAdd(link.mod,r).ok);
      roundtrip(link,StateScope::Daw);
      roundtrip(link,StateScope::Preset);
    }
  }
  auto s=base;
  s.params[types[0]]=5;
  s.paths=path;
  auto valid=encodeState(s,"FO",StateScope::Daw);
  auto reject=[&](const Str& bytes) {
    auto target=s;
    Str error;
    CHECK(!decodeState(bytes,target,error) && target==s && !error.empty());
    const auto before=p.snapshotState();
    p.setStateInformation(bytes.data(),int(bytes.size()));
    CHECK(before==p.snapshotState());
    ++rejects;
  };
  auto replace=[](Str a,const Str& key,const Str& value) {
    auto pos=a.find(key); CHECK(pos!=Str::npos);
    return a.replace(pos,key.size(),value);
  };
  reject(replace(valid,"STATE 11","STATE 12"));
  reject(replace(valid,"PATHS 1","PATHS 2"));
  reject(replace(valid,"scope daw","scope preset"));
  reject(replace(valid,"flt.wt.type 0x40a00000","flt.wt.type 0x40c00000"));
  reject(replace(valid,"flt.wt.vowel 0x00000000","flt.wt.vowel 0x7fc00000"));
  reject(valid.substr(0,valid.size()/2));
  auto at=valid.find("param flt.fm.shift ");
  CHECK(at!=Str::npos);
  auto line=valid.substr(at,valid.find('\n',at)-at+1);
  reject(replace(valid,line,""));
  reject(replace(valid,line,line+line));
  auto old=readFile(root/"codec/0-0.state");
  reject(replace(old,"flt.wt.type 0x00000000","flt.wt.type 0x40a00000"));
  reject(replace(old,"param flt.wt.type ",line+"param flt.wt.type "));
  CHECK(p.applyState(base));
  CHECK(encodeState(p.snapshotState(),"FO",StateScope::Daw)==encodeState(base,"FO",StateScope::Daw));
  std::cout<<roundtrips<<" v11 paired restores, "<<rejects<<" invalid states refused atomically PASS\n";
}
void matrixCases() {
  using S=ModSource;
  auto instance=std::make_unique<Engine>();
  auto& e=*instance;
  int cases=0, changed=0;
  auto prepare=[&](ParamValues p,const ModMatrixState& m) {
    auto image=std::make_unique<TensorImage>();
    image->generation=e.tensorRevision();
    for(auto& pattern:image->patterns) {
      pattern.length=4;
      for(int i=0;i<tensor::stepCount;i++) pattern.curves[0].original[i]=65535;
    }
    e.setProjectParameters(p,e.tensorRevision());
    e.publishTensor(std::move(image));
    e.setModMatrixImmediate(*compileModMatrix(m));
    CHECK(e.prepare(48000,64));
  };
  auto render=[&](ParamValues p,Id d,double expected,bool active) {
    std::array<float,4096> out{};
    TransportInfo t;
    t.valid=t.playing=t.hasPpq=t.hasSamples=t.hasBpm=true;
    t.bpm=120;
    for(int i=-2048;i<2048;i+=64) {
      t.samples=i+2048; t.ppq=t.samples/24000.;
      e.setTransport(t);
      e.setProjectParameters(p,e.tensorRevision());
      float l[64],r[64];
      auto on=MidiEvent::noteOn(0,60,112);
      e.process(l,r,64,&on,i==0?1:0);
      if(i<0) continue;
      if(active) CHECK(e.testSource(S::TensorA)==1.);
      if(std::abs(e.testEffective(d)-expected)>1.e-6)
        std::cerr<<"matrix "<<cases<<" dest "<<idx(d)<<" read "<<e.testEffective(d)<<" expected "<<expected<<std::endl;
      CHECK(std::abs(e.testEffective(d)-expected)<=1.e-6);
      for(int k=0;k<64;++k) {out[i+k]=l[k];out[i+2048+k]=r[k];}
    }
    CHECK(std::all_of(out.begin(),out.end(),[](float f){return std::isfinite(f);}));
    CHECK(*std::max_element(out.begin(),out.end())>0.);
    return out;
  };
  for(auto t:types) for(auto d:{vowelFor(t),shiftFor(t)}) {
    const bool vowel=d==vowelFor(t);
    const double scale=vowel?1.:24.;
    for(auto rate:{ModRate::Control,ModRate::Audio}) for(bool via:{false,true})
    for(bool enabled:{false,true}) for(float base:{0.f,.5f,1.f}) for(float depth:{-.75f,.75f}) {
      auto p=ParamValues::defaults();
      p[Id::TensorEnabled]=float(enabled);
      p[Id::Macro1]=.5f;
      p[t]=5;
      p[d]=float((base-(vowel?0.:.5))*scale);
      const auto original=p;
      ModRoute route;
      route.source=via?S::Macro1:S::TensorA;
      route.dest=d; route.rate=rate; route.depth=depth;
      if(via) route.via=S::TensorA;
      ModMatrixState matrix;
      CHECK(modAdd(matrix,route).ok && modRouteStatus(matrix).front()==ModInactive::Active);
      auto expected=(std::clamp(base+(enabled?depth*(via?.5:1.):0.),0.,1.)-(vowel?0.:.5))*scale;
      prepare(p,matrix);
      auto sound=render(p,d,expected,enabled);
      auto direct=p;
      direct[d]=float(expected);
      prepare(direct,{});
      auto reference=render(direct,d,expected,enabled);
      CHECK(sound==reference);
      prepare(p,{});
      auto clean=render(p,d,p[d],enabled);
      CHECK((sound!=clean)==(expected!=p[d]));
      changed+=sound!=clean;
      // The assignment survives an inactive type, which must not colour the dry sound.
      auto dry=p; dry[t]=0;
      prepare(dry,matrix);
      auto ignored=render(dry,d,expected,enabled);
      prepare(dry,{});
      CHECK(render(dry,d,p[d],enabled)==ignored);
      prepare(p,matrix);
      CHECK(render(p,d,expected,enabled)==sound);
      e.modExchange().collectGarbage();
      e.modExchange().publish(compileModMatrix({}));
      float l[64],r[64];
      for(int n=0;n<32;n++) e.process(l,r,64,nullptr,0);
      CHECK(e.testEffective(d)==p[d] && original.v==p.v);
      ++cases;
    }
    std::cout<<"FO-MATRIX "<<idx(d)<<" cumulative "<<cases<<" changes "<<changed<<std::endl;
  }
  CHECK(cases==288 && changed==96);
}
void historyMidi(const fs::path& dir, const fs::path& root) {
  auto owner=std::make_unique<SubdestrucktProcessor>(dir.string());
  auto& p=*owner;
  p.prepareToPlay(48000,64);
  auto song=[&](){return encodeState(p.snapshotState(),"FO",StateScope::Daw);};
  CHECK(!p.dirty());
  auto initial=song();
  CHECK(p.transact([](PluginState& s){s.params[Id::WtLevel]=.25f;return true;},"WT"));
  CHECK(p.dirty() && p.undo() && song()==initial && p.dirty());
  auto sound=defaultState();
  for(auto t:types) sound.params[t]=5;
  CHECK(p.applyPresetState(sound,"FO") && !p.dirty());
  std::vector<Str> states{song()};
  int n=0;
  auto paths=restore(readFile(root/"codec/0-1.state")).paths;
  for(auto t:types) for(auto d:{vowelFor(t),shiftFor(t)}) {
    CHECK(p.transact([&](PluginState& s){s.params[d]=d==vowelFor(t)?.75f:-7.f;return true;},"Formant"));
    CHECK(p.dirty());
    states.push_back(song());
    std::uint64_t rev=0;
    p.scenePaths(rev);
    CHECK(p.editPaths((n&1)?ScenePaths{}:paths,rev));
    states.push_back(song());
    CHECK(p.setTensorParameter(Id::TensorTimingDivision,(n&1)?3:5));
    states.push_back(song());
    ++n;
  }
  for(size_t i=states.size()-1;i>0;--i) CHECK(p.undo() && song()==states[i-1]);
  CHECK(p.dirty()); // Q-1: the transaction flag persists until a preset load.
  for(size_t i=1;i<states.size();++i) CHECK(p.redo() && song()==states[i]);
  CHECK(p.dirty() && p.applyPresetState(sound,"FO") && !p.dirty());
  for(auto t:types) CHECK(p.parameters().base(idx(t))==5);
  std::cout<<"FO-history 18 Undo + 18 Redo"<<std::endl;
  auto cc=[&](int number,int value) {
    juce::AudioBuffer<float> audio(2,64);
    audio.clear();
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::controllerEvent(1,number,value),0);
    p.processBlock(audio,midi);
    p.serviceMessageThread();
  };
  for(int i=782;i<788;i++) {
    int number=20+i-782;
    CHECK(p.setMidiLearnTarget(i));
    cc(number,0);
    CHECK(p.midiLearn().ccToParam[number]==i);
    auto* a=p.parameters().param(i);
    for(int k:{127,64,0}) {
      cc(number,k);
      CHECK(std::abs(a->getValue()-k/127.f)<1.e-6f);
    }
    p.clearMidiLearn(number);
    CHECK(p.midiLearn().ccToParam[number]==-1);
  }
  for(auto t:types) CHECK(!p.setMidiLearnTarget(idx(t)));
  p.loadDefaultPreset();
  auto init=p.snapshotState();
  for(auto t:types) CHECK(init.params[t]==0 && init.params[vowelFor(t)]==0 && init.params[shiftFor(t)]==0);
  CHECK(encodeState(init,"FO",StateScope::Preset)==encodeState(restore(initial),"FO",StateScope::Preset));
  std::cout<<"FO-MIDI 6 learns, 18 values, 6 removals, 3 TYPE refusals, Init"<<std::endl;
  p.releaseResources();
}
void reload(const fs::path& dir, const fs::path& root) {
  juce::ScopedJuceInitialiser_GUI gui;
  MidiLearnMap::setPathOverride((dir/"midi").string());
  ui::DisplayPrefs::setPathOverride((dir/"display").string());
  ui::help::Prefs::setPathOverride((dir/"help").string());
  auto active=defaultState();
  for(auto id:types) {
    active.params[id]=5;
    active.params[vowelFor(id)]=.75f;
    active.params[shiftFor(id)]=-7;
  }
  auto p=std::make_unique<SubdestrucktProcessor>(dir.string());
  p->prepareToPlay(48000,64);
  for(int n=0;n<125;++n) for(int path=0;path<2;++path)
    for(auto scope:{StateScope::Daw,StateScope::Preset}) {
      const auto name=std::to_string(n)+"-"+std::to_string(path)+(scope==StateScope::Daw?".state":".sdpreset");
      auto bytes=readFile(root/"codec"/name);
      CHECK(bytes==readFile(dir/name));
      auto s=restore(bytes);
      verify(s,n);
      CHECK(encodeState(s,"FO",scope)==bytes);
      for(int j=0;j<3;++j) CHECK(choiceLabel(types[j],s.params.choice(types[j]))==Str(labels[choice(n,j)]));
      CHECK(p->applyState(active));
      if(scope==StateScope::Daw) p->setStateInformation(bytes.data(),int(bytes.size()));
      else CHECK(p->loadPreset(PresetInfo{name,(dir/name).string()}));
      const auto after=p->snapshotState();
      verify(after,n);
      CHECK(after.paths==s.paths && encodeState(after,"FO",scope)==bytes);
    }
  auto bad=restore(readFile(root/"codec/124-0.state"));
  bad.params[types[0]]=5;
  bool detected=false;
  try {verify(bad,124);} catch(const std::runtime_error&) {detected=true;}
  CHECK(detected);
  std::cout<<"500 frozen files, active Formant, negative Modal substitution PASS\n";
  for(bool editor:{false,true}) {
    std::unique_ptr<juce::AudioProcessorEditor> view(editor?p->createEditor():nullptr);
    CHECK(bool(view)==editor);
    for(int n=0;n<125;++n) {
      auto name=std::to_string(n)+".sdpreset";
      auto bytes=readFile(root/"host"/name);
      auto file=dir/name;
      if(!editor) save(file,bytes);
      CHECK(p->applyState(active));
      CHECK(p->loadPreset(PresetInfo{name,file.string()}));
      juce::AudioBuffer<float> buf(2,64); buf.clear();
      juce::MidiBuffer midi;
      p->processBlock(buf,midi);
      auto after=p->snapshotState();
      verify(after,n);
      CHECK(encodeState(after,"FO",StateScope::Preset)==bytes);
      for(int j=0;j<3;++j) {
        auto* a=p->parameters().param(idx(types[j]));
        CHECK(a->getCurrentValueAsText()==labels[choice(n,j)] && !a->isAutomatable());
        CHECK(std::abs(a->getValue()-choice(n,j)/5.f)<=1.e-6f);
      }
      auto saved=p->encodeCurrentState(StateScope::Preset);
      CHECK(p->applyPresetState(restore(saved),"FO"));
      verify(p->snapshotState(),n);
    }
    std::cout<<"125 product presets editor="<<editor<<" PASS\n";
  }
  v11(*p,dir,root);
  historyMidi(dir,root);
  matrixCases();
  p->releaseResources();
}
#endif
void archive(const fs::path& dir) {
  for(int n=0;n<125;++n) for(int path=0;path<2;++path) {
    auto state=defaultState();
    for(int i=0;i<3;++i) state.params[types[i]]=float(choice(n,i));
    if(path) {
      state.paths.mask=1;
      for(unsigned j=0;j<256;++j)
        state.paths.loops[0][j]={std::uint16_t(j*128),std::uint16_t(32768-j)};
      CHECK(state.paths.valid());
    }
    for(auto scope:{StateScope::Daw,StateScope::Preset}) {
      auto bytes=encodeState(state,"FO",scope);
      auto decoded=restore(bytes);
      verify(decoded,n);
      CHECK(decoded.paths==state.paths && bytes==encodeState(decoded,"FO",scope));
      save(dir/(std::to_string(n)+"-"+std::to_string(path)+(scope==StateScope::Daw?".state":".sdpreset")),bytes);
    }
  }
  std::cout<<"500 codec files verified\n";
}
#else
PluginState observed(const juce::MemoryBlock& data) {
  auto xml=juce::AudioProcessor::getXmlFromBinary(data.getData(),int(data.getSize()));
  CHECK(xml && xml->hasTagName("VST3PluginState"));
  auto* node=xml->getChildByName("IComponent");
  juce::MemoryBlock chunk;
  CHECK(node && chunk.fromBase64Encoding(node->getAllSubText()));
  Str text(static_cast<const char*>(chunk.getData()),chunk.getSize());
  auto end=text.find("\nend\n");
  CHECK(end!=Str::npos);
  return restore(text.substr(0,end+5));
}
void hosted(const fs::path& dir, const Str& bundle, const fs::path& root) {
  juce::ScopedJuceInitialiser_GUI gui;
#if FO_REFERENCE
  juce::VST3PluginFormatHeadless format;
#else
  juce::VST3PluginFormat format;
#endif
  juce::OwnedArray<juce::PluginDescription> classes;
  format.findAllTypesForFile(classes,bundle);
  CHECK(classes.size()==1 && classes[0]->name=="SUBDESTRUCKT");
  juce::String error;
  auto p=format.createInstanceFromDescription(*classes[0],48000,64,error);
  CHECK(p);
  p->setRateAndBufferSizeDetails(48000,64);
  p->prepareToPlay(48000,64);
  std::ofstream log(dir/"host.tsv");
  log.exceptions(std::ios::badbit|std::ios::failbit);
  auto& params=p->getParameters();
  CHECK(params.size()==count+2081);
  for(int i=0;i<params.size();++i) {
    auto* a=dynamic_cast<juce::HostedAudioProcessorParameter*>(params[i]);
    CHECK(a && a->getParameterIndex()==i);
    log<<i<<'\t'<<a->getParameterID()<<'\t'<<a->getName(256)<<'\t'<<a->getLabel()<<'\t'
       <<std::hexfloat<<a->getDefaultValue()<<'\t'<<a->getNumSteps()<<'\t'<<a->isAutomatable()<<'\n';
  }
  for(Id id:types) {
    auto* a=params[idx(id)];
    CHECK(a->getName(256)==paramSpec(idx(id)).name && !a->isAutomatable());
    CHECK(a->getNumSteps()==(FO_REFERENCE?5:6) && a->getDefaultValue()==0);
  }
#if !FO_REFERENCE
  for(int i=782;i<788;++i) {
    auto* a=params[i];
    CHECK(a->isAutomatable() && a->getName(256)==paramSpec(i).name);
    for(int step=0;step<=256;++step) {
      const float v=step/256.f;
      a->setValueNotifyingHost(v);
      juce::AudioBuffer<float> audio(2,64);
      audio.clear(); juce::MidiBuffer midi;
      p->processBlock(audio,midi);
      CHECK(std::abs(a->getValue()-v)<=1.e-6f);
      juce::MemoryBlock data;
      p->getStateInformation(data);
      float x=observed(data).params.v[i];
      CHECK(std::abs((i%2?(x+12)/24:x)-v)<=1.e-6f);
    }
  }
  for(bool editor:{false,true}) {
    std::unique_ptr<juce::AudioProcessorEditor> view(editor?p->createEditorIfNeeded():nullptr);
    CHECK(bool(view)==editor);
    for(int n=0;n<125;++n) {
      auto bytes=readFile(root/"host"/(std::to_string(n)+".blob"));
      for(int pass=0;pass<2;++pass) {
        for(auto id:types) params[idx(id)]->setValueNotifyingHost(1.f);
        juce::AudioBuffer<float> b(2,64);
        b.clear(); juce::MidiBuffer midi;
        p->processBlock(b,midi);
        juce::MemoryBlock before;
        p->getStateInformation(before);
        auto active=observed(before);
        for(auto id:types) CHECK(active.params[id]==5);
        p->setStateInformation(bytes.data(),int(bytes.size()));
        b.clear(); p->processBlock(b,midi);
        juce::MemoryBlock data;
        p->getStateInformation(data);
        verify(observed(data),n);
        for(int i=0;i<3;++i) {
          auto* a=params[idx(types[i])];
          log<<editor<<'\t'<<n<<'\t'<<pass<<'\t'<<i<<'\t'<<a->getValue()<<'\t'<<a->getCurrentValueAsText()<<'\n'<<std::flush;
          CHECK(!a->isAutomatable() && a->getCurrentValueAsText()==labels[choice(n,i)]);
          CHECK(std::abs(a->getValue()-choice(n,i)/5.f)<=1.e-6f);
        }
        bytes.assign(static_cast<const char*>(data.getData()),data.getSize());
      }
    }
    if(view) p->editorBeingDeleted(view.get());
    std::cout<<"125 VST3 blocks read twice editor="<<editor<<" PASS\n";
  }
  p->releaseResources();
#else
  for(int n=0;n<125;++n) {
    for(int i=0;i<3;++i) params[idx(types[i])]->setValueNotifyingHost(float(choice(n,i))/4);
    juce::AudioBuffer<float> b(2,64);
    b.clear();
    juce::MidiBuffer midi;
    p->processBlock(b,midi);
    juce::MemoryBlock data;
    p->getStateInformation(data);
    auto s=observed(data);
    verify(s,n);
    for(int i=0;i<3;++i) {
      auto* a=params[idx(types[i])];
      log<<n<<'\t'<<i<<'\t'<<a->getValue()<<'\t'<<a->getCurrentValueAsText()<<'\n'<<std::flush;
      CHECK(a->getCurrentValueAsText()==labels[choice(n,i)]);
    }
    save(dir/(std::to_string(n)+".blob"),Str(static_cast<const char*>(data.getData()),data.getSize()));
    save(dir/(std::to_string(n)+".sdpreset"),encodeState(s,"FO",StateScope::Preset));
  }
  p->releaseResources();
  std::cout<<"125 VST3 states and presets verified\n";
#endif
}
#endif
int main(int argc,char** argv) try {
  CHECK(argc>=2 && fs::create_directory(argv[1]));
#ifdef FO_HOST
  CHECK(argc==(FO_REFERENCE?3:4));
  hosted(argv[1],argv[2],FO_REFERENCE?"":argv[3]);
#else
  archive(argv[1]);
#if !FO_REFERENCE
  CHECK(argc==3);
  reload(argv[1],argv[2]);
#endif
#endif
  return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
