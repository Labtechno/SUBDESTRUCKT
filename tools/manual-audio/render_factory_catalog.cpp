// Real-engine previews: each bank's X scan, then its Y scan, with no external effects.
// c++ -std=c++17 -O2 -Isource .../render_factory_catalog.cpp <core library> -pthread -o render_catalog
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include "engine/Engine.h"

using namespace sbd;
namespace fs = std::filesystem;
void writeWav(const fs::path& path, const std::vector<float>& audio) {
  std::ofstream out(path, std::ios::binary);
  auto le = [&](std::uint32_t x, int n) { for (int i=0;i<n;++i) out.put(static_cast<char>((x>>(8*i))&255)); };
  const auto bytes=static_cast<std::uint32_t>(audio.size()*3);
  out.write("RIFF",4);le(bytes+36,4);out.write("WAVEfmt ",8);le(16,4);le(1,2);le(1,2);
  le(48000,4);le(144000,4);le(3,2);le(24,2);out.write("data",4);le(bytes,4);
  for(float v:audio) {
    if(!std::isfinite(v)||std::abs(v)>=1)throw std::runtime_error("Invalid audio");
    le(static_cast<std::uint32_t>(static_cast<std::int32_t>(std::lround(v*8388607))),3);
  }
  if(!out)throw std::runtime_error("WAV write failed");
}
int main(int argc,char** argv) try {
  if(argc!=2)throw std::runtime_error("Usage: render_factory_catalog <output>");
  const fs::path dir(argv[1]);fs::create_directories(dir);
  std::ofstream index(dir/"catalogue.tsv");
  index<<"bank\tname\tx\ty\tstart_seconds\tpeak_dbfs\n";
  std::vector<float> reel;
  for(const auto& id:FactoryBanks::ids()) {
    const auto bank=FactoryBanks::get(id);
    auto engine=std::make_unique<Engine>(bank);
    auto p=ParamValues::defaults();
    p[ParamId::WtLevel]=.8f;p[ParamId::Op1Level]=0;p[ParamId::Op2Level]=0;
    p[ParamId::Op3Level]=0;p[ParamId::Op4Level]=0;p[ParamId::CrossMaster]=0;
    p[ParamId::AmpSustain]=1;p[ParamId::AmpAttack]=.006f;p[ParamId::AmpRelease]=.12f;
    p[ParamId::WtPhaseMode]=1;p[ParamId::OutGain]=-6;
    engine->setParameters(p);engine->prepare(48000,256,Quality::Normal);
    RouteTable empty;engine->setTopologyImmediate(empty.compile());
    std::vector<float> audio(3*48000);std::array<float,256> l{},r{};
    double peak=0;
    for(int pos=0;pos<int(audio.size());pos+=256) {
      const auto t=double(pos)/48000;
      p[ParamId::WtX]=t<1.4?float(std::clamp((t-.1)/1.2,0.,1.)):.5f;
      p[ParamId::WtY]=t<1.4?.5f:float(std::clamp((t-1.5)/1.2,0.,1.));
      engine->setParameters(p);
      const int n=std::min(256,int(audio.size())-pos);MidiEvent ev[2];int count=0;
      if(pos==0)ev[count++]=MidiEvent::noteOn(0,45,100);
      constexpr int off=134400;
      if(off>=pos&&off<pos+n)ev[count++]=MidiEvent::noteOff(off-pos,45);
      engine->process(l.data(),r.data(),n,ev,count);
      for(int k=0;k<n;++k){audio[pos+k]=(l[k]+r[k])*.5f;peak=std::max(peak,std::abs(double(audio[pos+k])));}
    }
    if(engine->telemetry().nonFiniteResets.load()||engine->telemetry().outputClampHits.load())
      throw std::runtime_error("DSP guard: "+id);
    index<<id<<'\t'<<bank->name()<<'\t'<<bank->nx()<<'\t'<<bank->ny()<<'\t'
         <<double(reel.size())/48000<<'\t'<<20*std::log10(std::max(peak,1e-12))<<'\n';
    writeWav(dir/(id.substr(8)+".wav"),audio);
    reel.insert(reel.end(),audio.begin(),audio.end());reel.resize(reel.size()+12000);
    std::cout<<id<<" rendered\n";
  }
  writeWav(dir/"Catalogue-30-X-Y.wav",reel);
  return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
