// W6 and Z3 share a single reader. Only the visible page owns a request.
// All snapshots and illustration buffers belong to the message thread.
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
