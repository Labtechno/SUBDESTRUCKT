// FO-REG, FO-ÉTAT. The reference export writes once into a new private directory.
#include "core/PresetOps.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#ifdef FO_HOST
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#else
#include "plugin/PluginProcessor.h"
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
#ifndef FO_HOST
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
void hosted(const fs::path& dir, const Str& bundle) {
  juce::ScopedJuceInitialiser_GUI gui;
  juce::VST3PluginFormatHeadless format;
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
}
#endif
int main(int argc,char** argv) try {
  CHECK(argc>=2 && fs::create_directory(argv[1]));
#ifdef FO_HOST
  CHECK(argc==3);
  hosted(argv[1],argv[2]);
#else
  archive(argv[1]);
#endif
  return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
