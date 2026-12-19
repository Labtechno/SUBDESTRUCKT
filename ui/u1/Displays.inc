#ifdef SBD_U1_MATRIX_PREVIEW
// A7 M4. Both renders start at sample zero. No references to the processor
// leave the message thread. A newer selection invalidates the entire pair.
struct MatrixPreview {
  static constexpr int blocks=375, frames=512;
  using Trace=std::array<float,blocks>;
  struct Result { Trace base{},effect{}; ParamId dest{}; unsigned id=0; };
  static bool render(const PluginState& s,unsigned id,Result& result,
                     const std::atomic<unsigned>& requested,unsigned job) {
    auto other=s.mod;
    auto it=std::find_if(other.routes.begin(),other.routes.end(),[&](const auto& r){return r.id==id;});
    if(it==other.routes.end())return false;
    it->enabled=false;
    const auto dest=it->dest;
    auto bank=resolveBank(s.bank);
    RouteTable topology;
    std::string err;
    if(!bank||!topology.assign(s.routes,s.nextRouteId,err))return false;
    for(int pass=0;pass<2;++pass){
      auto compiled=compileModMatrix(pass?s.mod:other);
      if(!compiled)return false;
      auto voice=std::make_unique<Engine>(bank);
      voice->setParameters(s.params);
      voice->setSeed(s.seed);
      voice->setLfoCurves(s.lfoCurves);
      if(!voice->prepare(48000,frames,s.instance.quality))return false;
      voice->setBankImmediate(bank);
      voice->setTopologyImmediate(topology.compile());
      voice->setModMatrixImmediate(*compiled);
      auto image=std::make_unique<TensorImage>();
      if(!prepareTensorImage(s.tensor,voice->tensorRevision()+2,*image,err))return false;
      voice->beginTensorUpdate();
      voice->finishTensorUpdate(std::move(image));
      std::array<float,frames> l{},r{};
      const auto key=MidiEvent::noteOn(0,57,100);
      TransportInfo t;
      t.valid=t.playing=t.hasBpm=t.hasSamples=t.hasPpq=true;
      auto& tel=voice->telemetry();
      for(int i=0;i<blocks;++i){
        if(requested.load()!=job)return false;
        t.samples=i*frames;t.ppq=double(t.samples)/24000.;
        voice->setTransport(t);
        voice->process(l.data(),r.data(),frames,&key,i?0:1);
        auto k=size_t(idx(dest));
        float value=tel.modulated[k].load()?tel.effective[k].load():s.params[dest];
        if(!std::isfinite(value))return false;
        (pass?result.effect:result.base)[i]=value;
      }
    }
    result.id=id;result.dest=dest;
    return true;
  }
  std::atomic<unsigned> requested{0};
  std::future<Result> pending;
  unsigned job=0,selection=0;
  std::uint64_t tensorRevision=0;
  PluginState state;
  Result shown;
  bool dirty=false;
  ~MatrixPreview(){++requested;if(pending.valid())pending.wait();}
  void clear(){if(selection){++requested;selection=0;shown={};dirty=false;}}
  bool update(UiContext& ctx,unsigned id){
    auto& p=ctx.proc;
    bool changed=false;
    if(!id){clear();return false;}
    const auto revision=p.beginTensorEdit().revision();
    if(id!=selection || revision!=tensorRevision || !(p.parameters().values()==state.params) || !(state.mod==ctx.mod) ||
       p.currentRoutes()!=state.routes || p.currentBank()!=state.bank || p.quality()!=state.instance.quality ||
       p.lfoCurves()!=state.lfoCurves){
      ++requested;selection=id;tensorRevision=revision;state=p.snapshotState();dirty=true;shown={};changed=true;
    }
    if(pending.valid() && pending.wait_for(std::chrono::seconds(0))==std::future_status::ready){
      const auto result=pending.get();
      if(job==requested.load()){shown=result;changed=true;}
    }
    if(!pending.valid()&&dirty){
      dirty=false;job=requested.load();
      pending=std::async(std::launch::async,[this,id,n=job,s=state]{
        Result result;
        if(!render(s,id,result,requested,n))return Result{};
        return result;
      });
    }
    return changed;
  }
};
#else
// W6 and Z3 share a single reader. Only the visible page owns a request.
// All snapshots and illustration buffers belong to the message thread.
#ifndef SBD_U1_CROSS_READERS_ONLY
namespace wtpage {
using P = ParamId;
using S = juce::String;
using R = juce::Rectangle<int>;
using Pt = juce::Point<float>;
constexpr P types[] = {P::WtZAType,P::WtZBType};
constexpr P depths[] = {P::WtZADepth,P::WtZBDepth};
constexpr P shapes[] = {P::WtZAShape,P::WtZBShape};
constexpr P curves[] = {P::WtZACurve,P::WtZBCurve};
constexpr P operators[] = {P::Op1Enable,P::Op2Enable,P::Op3Enable,P::Op4Enable};
constexpr auto warning = "Spectral: resynthesis \xe2\x89\xa4 1/128 engine samples (audio-rate modulation attenuated).";
inline double response(int c, double x) {
  return c == 1 ? x*x : c == 2 ? x*(2.-x) : c == 3 ? x*x*(3.-2.*x) : x;
}

struct Reading {
  int profile = 0;
  std::uint64_t token = 0, sequence = 0, generation = 0, lost = 0;
  ObservationSnapshot data{};
  bool valid = false;
  std::array<Pt,32> trail{};
  size_t used = 0;

  void clear() { valid = false; used = 0; }
  void select(ObservationChannel& q, int next) {
    if (profile == next) return;
    if (profile && token == q.command()) q.request(0);
    clear();
    profile = next;
    if (next) {
      q.request(next);
      token = q.command();
    }
  }
  bool update(UiContext& ctx, const std::string& id) {
    auto& q = ctx.proc.telemetry().observation;
    const bool was = valid;
    if (!profile || q.command() != token || !ctx.watch.live()) { clear(); return was; }
    bool changed = false;
    for (int n=0; n<64; ++n) {
      auto* packet = q.front();
      if (!packet) break;
      ObservationSnapshot value{};
      const auto h = packet->header;
      std::memcpy(&value, packet->data.data(), sizeof value);
      q.pop();
      if (h.profile != profile || h.command != token ||
          (profile == 6 && (!value.bank.known || id != value.bank.id.data()))) {
        clear();
        continue;
      }
      const bool gap = !valid || generation != h.generation || sequence+1 != h.sequence || lost != h.lost ||
                       (profile == 6 && value.bank.generation != data.bank.generation);
      if (gap) used = 0;
      generation = h.generation;
      sequence = h.sequence;
      lost = h.lost;
      if (profile == 6) {
        const auto& w = value.wt;
        const auto& old = data.wt;
        changed |= gap || old.x != w.x || old.y != w.y || old.weight != w.weight ||
                   old.a.x != w.a.x || old.a.y != w.a.y || old.b.x != w.b.x || old.b.y != w.b.y ||
                   value.spectral != data.spectral || value.fade != data.fade ||
                   old.a.known != w.a.known || old.b.known != w.b.known;
      } else {
        const auto& z = value.z;
        changed |= gap || data.z.value != z.value || data.z.dose[0] != z.dose[0] || data.z.dose[1] != z.dose[1] ||
                   data.z.type[0] != z.type[0] || data.z.type[1] != z.type[1];
      }
      data = value;
      valid = true;
    }
    if (q.losses() != lost) clear();
    return changed || was != valid;
  }
  void remember(Pt p, int bx, int by) {
    if (used && trail[used-1] == p) return;
    if (used && ((bx==1 && std::abs(trail[used-1].x-p.x)>.5f) ||
                 (by==1 && std::abs(trail[used-1].y-p.y)>.5f))) used=0;
    if (used == trail.size()) {
      std::move(trail.begin()+1,trail.end(),trail.begin());
      --used;
    }
    trail[used++]=p;
  }
};

// Fixed note and full-band reference cycle. No access to a playing voice.
struct Illustration {
  static constexpr int N = WtBank::kLength;
  using Cycle = std::array<double,N>;
  using Complex = std::complex<double>;
  using Spectrum = std::array<Complex,N>;
  using Trace = std::array<float,PrismModel::kPoints>;
  Fft fft{N};
  Spectrum bins{}, source{}, work{};
  Cycle cycle{};
  std::array<Trace,5> traces{};
  std::array<float,16> amplitudes{};
  double synthesise(const Complex* c) {
    bins.fill({});
    for (int h=1; h<=N/2; ++h) {
      bins[h] = c[h]*.5;
      if (h<N/2) bins[N-h] = std::conj(bins[h]);
    }
    fft.transform(bins.data(),true);
    double peak=0.;
    for (int i=0;i<N;++i) {
      cycle[i]=bins[i].real();
      peak=std::max(peak,std::abs(cycle[i]));
    }
    return peak;
  }
  void coefficients(const PrismModel& m,const WtBank& bank) {
    for (int h=1;h<=N/2;++h) {
      Complex c{};
      double amplitude=0.;
      int dominant=0;
      for (int k=0;k<4;++k) {
        if (m.weights[k] > m.weights[dominant]) dominant=k;
        if (!m.weights[k]) continue;
        const double a = double(m.weights[k])*bank.specMag(m.waves[k])[h-1];
        amplitude+=a;
        c+=std::polar(a,double(bank.specPhase(m.waves[k])[h-1]));
      }
      source[h]=m.spectral ? std::polar(amplitude,std::norm(c)>1.e-18*(amplitude*amplitude+1.e-300)
                               ? std::arg(c) : double(bank.specPhase(m.waves[dominant])[h-1])) : c;
    }
  }
  double at(double phase, bool cubic) const {
    const double index=(phase-std::floor(phase))*N;
    const int i=int(index);
    const double f=index-i;
    const auto sample=[&](int relative){return cycle[(i+relative+N)%N];};
    const double a=sample(0),b=sample(1);
    if (!cubic) return a+(b-a)*f;
    const double l=sample(-1),r=sample(2);
    return a+.5*f*(b-l+f*(2*l-5*a+4*b-r+f*(3*(a-b)+r-l)));
  }
  void transform(const ParamValues& v,const double* dose) {
    int t[2]{};
    double amount[2]{}, shape[2]{};
    for (int i=0;i<2;++i) {
      const int j=v.flag(P::WtZOrder) ? 1-i : i;
      t[i]=v.choice(types[j]); amount[i]=dose[j]; shape[i]=v[shapes[j]];
    }
    auto spectrum=source;
    zspec::process(spectrum.data(),source.data(),work.data(),t,amount,shape,v.flag(P::WtZFund),
                   v.flag(P::WtZGain),zspec::UnitBand{},[this](const Complex* c){return synthesise(c);});
    synthesise(spectrum.data());
    for (int i=0;i<int(traces[0].size());++i) {
      double phase=double(i%128)/128.;
      traces[1][i]=float(at(phase,false));
      for (int k=0;k<2;++k) {
        if (t[k]==2) {
          const double bend=.5-.48*amount[k];
          phase=phase<bend ? .5*phase/bend : .5+.5*(phase-bend)/(1.-bend);
        } else if (t[k]==3) phase+=.075*amount[k]*std::sin(juce::MathConstants<double>::twoPi*phase);
      }
      traces[2][i]=float(at(phase,false));
      double y=at(phase,v.flag(P::WtInterp));
      traces[3][i]=float(y);
      for (int k=0;k<2;++k)
        if (t[k]==1 && amount[k]>0.) y=1.-std::abs(std::remainder(y*(1.+7.*amount[k])-1.,4.));
      traces[4][i]=float(y);
    }
  }
  void tune(const ParamValues& v,bool noSource) {
    synthesise(source.data());
    const double ratio=std::exp2((v[P::WtCoarse]+v[P::WtFine]*.01)/12.);
    const int mode=v.choice(P::WtPhaseMode), sync=noSource?0:v.choice(P::WtSync);
    const double offset=mode==2?v[P::WtPhase]:mode==3?.375:0.;
    const double amount=v[P::WtChar];
    const int profile=v.choice(P::WtCharMode);
    const double q=std::exp2(16.-14.*amount), steps=std::floor(2048.*std::exp2(-8.*amount));
    const bool cubic=v.flag(P::WtInterp);
    for (int i=0;i<int(traces[0].size());++i) {
      const double time=double(i)/128.;
      traces[0][i]=float(at(time*ratio,cubic));
      traces[1][i]=float(at(time*ratio+offset,cubic));
      const auto phase=[&](double t) {
        return sync==1 && t>=1. ? ratio*(t-1.) : sync==2 && t>=1. ? ratio*(2.-t)+offset : ratio*t+offset;
      };
      double p=phase(time);
      traces[2][i]=float(at(p,cubic));
      if (amount>0. && profile==0) p=std::floor(p*steps)/steps;
      if (amount>0. && profile==2) {
        const double hold=(1+int(63*amount))*220./48000.;
        p=phase(std::floor(time/hold)*hold);
      }
      double y=at(p,cubic);
      if (amount>0. && profile==1) y=std::round(y*q)/q;
      traces[3][i]=float(y);
      traces[4][i]=float(y*v[P::WtLevel]);
    }
  }
  void analyse() {
    for (int h=1;h<=16;++h) {
      Complex c{};
      for (int i=0;i<128;++i)
        c+=double(traces[4][i])*std::polar(1.,-juce::MathConstants<double>::twoPi*i*h/128.);
      amplitudes[h-1]=float(std::abs(c)/64.);
    }
  }
};
}  // namespace wtpage
#endif

namespace crosspage {
// X2. The two takes have the same origin. Neutralising edges in the
// compiled copy preserves evaluation order and every feedback delay.
using Samples = std::array<float,512>;
struct Demo {
  Samples before{},after{},wt{};
  double rate=0;
  bool render(const PluginState& s,bool forward,const std::shared_ptr<const WtBank>& bank) {
    rate=0;
    RouteTable routes;
    std::string error;
    if(!bank || !routes.assign(s.routes,s.nextRouteId,error)) return false;
    const auto mod=compileModMatrix(s.mod);
    if(!mod) return false;
    double fs=0;
    for(bool enabled:{false,true}) {
      auto graph=routes.compile();
      if(!enabled) for(int i=0;i<graph.numEdges;++i) {
        auto& edge=graph.edges[i];
        if(routeSlotInfo(edge.slot).kind==(forward?RouteKind::CrossForward:RouteKind::CrossReverse))
          edge.enabled=false;
      }
      auto voice=std::make_unique<Engine>(bank);
      voice->setParameters(s.params);
      voice->setSeed(s.seed);
      voice->setLfoCurves(s.lfoCurves);
      if(!voice->prepare(48000,512,s.instance.quality)) return false;
      voice->setBankImmediate(bank);
      voice->setTopologyImmediate(graph);
      voice->setModMatrixImmediate(*mod);
      auto& scope=voice->telemetry();
      scope.netScopeWanted.store(true);
      const auto key=MidiEvent::noteOn(0,57,100);
      Samples l{},r{};
      for(int block=0;block<2;block++)
        voice->process(l.data(),r.data(),512,&key,block?0:1);
      const auto& ring=forward?scope.fmScope:scope.wtScope;
      const auto end=ring.write.load();
      if(end<512 || (enabled && fs!=voice->setup().engineRate)) return false;
      fs=voice->setup().engineRate;
      auto& out=enabled?after:before;
      for(unsigned i=0;i<512;i++) {
        out[i]=ring.data[(end-512+i)%ScopeRing::kSize].load();
        if(enabled) wt[i]=scope.wtScope.data[(end-512+i)%ScopeRing::kSize].load();
        if(!std::isfinite(out[i])) return false;
      }
    }
    rate=fs;
    return fs>0;
  }
};

// X4. Apply the law separately to each aligned channel before displaying
// the mono average. Never reconstruct the active output from a later knob value.
inline double mix(int mode,bool reverse,double w,double f,double a) {
  switch(mode) {
    case 1:return std::min(1.,2.*(1.-a))*w+std::min(1.,2.*a)*f;
    case 2:return (1.-a)*(w+f)+a*2.*w*f;
    case 3:if(reverse) std::swap(w,f);
           return w+f*(1.+a*2.*w)/(1.+a);
    default:return w+f;
  }
}
struct Frame {
  Samples wt{},fm{},output{};
  std::array<Samples,4> cards{};
  double rate=0;
  float hz=0;
  void sample(size_t i,const std::array<double,8>& x,bool rev) {
    wt[i]=float(.5*(x[0]+x[1])); fm[i]=float(.5*(x[2]+x[3]));
    output[i]=float(.5*(x[5]+x[6]));
    for(int k=0;k<4;++k)
      cards[k][i]=float(.5*(mix(k,rev,x[0],x[2],x[4])+mix(k,rev,x[1],x[3],x[4])));
  }
};
struct Stream {
  std::uint64_t token=0,generation=0,date=0,sequence=0,lost=0;
  int flags=-1;
  size_t used=0;
  Frame working{};
  void select(ObservationChannel& channel,bool on) {
    if(!on) {
      if(token && channel.command()==token) channel.request(0);
      token=0; used=0; flags=-1;
    } else if(!token) {
      channel.request(4); token=channel.command();
    }
  }
  bool read(ObservationChannel& q,int wanted,float pitch,Frame& result) {
    bool ready=false;
    if(!token || token!=q.command()) return false;
    for(int n=0;n<256;n++) {
      auto* packet=q.front();
      if(!packet) break;
      const auto h=packet->header;
      if(h.command!=token || h.profile!=4 || h.flags!=wanted || h.rate<=0 || !(pitch>0)) {
        used=0; ready=false; q.pop(); continue;
      }
      if(date!=h.date || h.generation!=generation || sequence+1!=h.sequence ||
         h.flags!=flags || lost!=h.lost || working.rate!=h.rate || working.hz!=pitch) {
        used=0; ready=false;
      }
      working.rate=h.rate; working.hz=pitch;
      generation=h.generation; flags=h.flags; lost=h.lost;
      sequence=h.sequence; date=h.date+h.count;
      for(int i=0;i<h.count;i++) {
        working.sample(used++,packet->data[i],flags&4);
        if(used==512) { result=working; used=0; ready=true; }
      }
      q.pop();
    }
    if(lost!=q.losses()) { used=0; return false; }
    return ready;
  }
};
} // namespace crosspage
#endif
