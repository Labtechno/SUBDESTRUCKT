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
  CHECK(argc==4);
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
