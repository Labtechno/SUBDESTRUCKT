#include "plugin/PluginProcessor.h"
#ifndef SURETE_REFERENCE
#include "plugin/OutputSafety.h"
#endif
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <limits>
#include <cstring>

using namespace sbd;
using Id=ParamId;
#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

#ifndef SURETE_REFERENCE
static unsigned bits(float f) { unsigned i; std::memcpy(&i,&f,4); return i; }

static void boundary() {
  const long double t=std::pow(10.L,-.10L/20), limit=std::pow(10.L,-.01L/20);
  float c=float(limit);
  if (c>limit) c=std::nextafter(c,0.f);
  CHECK(c<=limit && std::nextafter(c,1.f)>limit && bits(c)==0x3f7fb497);
  float below=float(t);
  if (below>t) below=std::nextafter(below,0.f);
  std::vector<float> grid{0,std::numeric_limits<float>::denorm_min(),below,std::nextafter(below,1.f),
                          c,1,2,16,32,std::numeric_limits<float>::max()};
  for (int i=0;i<1000000;++i) grid.push_back(i/500000.f);
  std::sort(grid.begin(),grid.end());
  float prev=0;
  unsigned worst=0;
  for (float a:grid) {
    float l[]{a,-a,0,-0.f}, r[]{-a,a,.123f,-.5f};
    outputSafety::process(l,r,4);
    CHECK(bits(l[0])==bits(r[1]) && bits(-l[0])==bits(r[0]) && bits(l[1])==bits(r[0]));
    CHECK(bits(l[2])==0 && bits(l[3])==0x80000000 && r[2]==.123f && r[3]==-.5f);
    CHECK(l[0]>=prev && l[0]<=c);
    prev=l[0];
    if (a<=t) CHECK(bits(a)==bits(l[0]));
    else {
      auto expected=float(t+1.L/(1.L/(c-t)+1.L/(a-t)));
      worst=std::max(worst,unsigned(std::abs(int(bits(expected))-int(bits(l[0])))));
      CHECK(worst<=1 && (a<1 || l[0]<a));
    }
  }
  for (float v:{NAN,INFINITY,-INFINITY}) {
    float l[]{v,1,32,0}, r[]{1,v,-.125f,0};
    outputSafety::process(l,r,4);
    CHECK(!l[0] && !l[1] && !r[0] && !r[1] && l[2]<=c && r[2]==-.125f && !l[3] && !r[3]);
  }
  std::cout<<"SUR-GARDE "<<grid.size()<<" amplitudes x 2 signs x 2 channels, worst ULP "<<worst<<"\n";
}
#endif

int main(int argc,char** argv) try {
  CHECK(argc==2);
  juce::ScopedJuceInitialiser_GUI gui;
  std::string dir=argv[1];
  MidiLearnMap::setPathOverride(dir+"/midi");
#ifndef SURETE_REFERENCE
  boundary();
#endif
  const auto bank=factoryPresets();
  int total=0;
  for (int rate:{44100,48000,88200,96000}) for (bool offline:{false,true})
    for (int mode=0;mode<12;++mode) {
      auto p=std::make_unique<SubdestrucktProcessor>(dir);
      if (mode==0) {
#ifdef SURETE_REFERENCE
        p->parameters().param(idx(Id::OutLimiter))->setValue(1);
#endif
        CHECK(p->snapshotState().params.flag(Id::OutLimiter));
      } else if (mode==1) {
        auto bytes=encodeState(defaultState(),"SUR");
        p->setStateInformation(bytes.data(),int(bytes.size()));
        CHECK(!p->snapshotState().params.flag(Id::OutLimiter));
      } else {
        const float levels[]{-24,-6,-.3f,0,-6};
        auto s=bank.at(6).second;
        s.params[Id::OutLimiter]=float(mode%2);
        s.params[Id::OutCeiling]=levels[(mode-2)/2];
        if (mode>=10) {
          ModRoute r; r.source=ModSource::Macro1; r.dest=Id::OutCeiling; r.depth=-.25f;
          s.params[Id::Macro1]=1;
          CHECK(modAdd(s.mod,r).ok && modRouteStatus(s.mod).back()==ModInactive::Active);
        }
        CHECK(p->applyPresetState(s,"Ring Destroyer"));
      }
      p->setQuality(Quality::Normal);
      p->setNonRealtime(offline);
      p->prepareToPlay(rate,64);
      std::ofstream out(dir+"/case-"+std::to_string(total++)+".bin",std::ios::binary);
      const int latency=p->getLatencySamples();
      CHECK(latency==(rate==44100?32:0));
      out.write(reinterpret_cast<const char*>(&latency),4);
      float peak=0;
      const int sizes[]{1,17,64,257,55,3,121};
      const int stop=rate/4;
      for (int pos=0,i=0;pos<rate/3;++i) {
        const int n=std::min(sizes[i%7],(pos<stop?stop:rate/3)-pos);
        juce::AudioBuffer<float> a(2,n); juce::MidiBuffer midi;
        if (pos<=17 && pos+n>17) midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(100)),17-pos);
        if (pos==stop) {
          CHECK(!p->telemetry().panics.load());
          p->requestPanic();
        }
        p->processBlock(a,midi);
        for (int j=0;j<n;++j) for (int ch=0;ch<2;++ch) {
          const float v=a.getSample(ch,j);
          CHECK(std::isfinite(v) && (pos+j<stop+std::lround(.005*rate) || !v));
          peak=std::max(peak,std::abs(v));
          out.write(reinterpret_cast<const char*>(&v),4);
        }
        pos+=n;
      }
      out.close();
      CHECK(out && peak>0 && p->telemetry().panics.load()==1 && p->getLatencySamples()==latency);
    }
  std::cout<<"SUR-CHAINE "<<total<<" renders\n";
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
