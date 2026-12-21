// FO-HZ, FO-GLISSE, FO-STABLE. Isolated bank, no dependency on the plug-in or host.
#include "dsp/Formant.h"
#include <algorithm>
#include <array>
#include <complex>
#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>
#include <cstdint>
using sbd::Formant;
using C = std::complex<double>;
using Triple = std::array<double,3>;
constexpr double pi=3.14159265358979323846, c4=261.6255653005986;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

#ifndef FO_RAW
namespace {
constexpr double table[3][8]={{684,530,365,308,300,381,383,315},
                              {1256,1718,1961,2064,1750,1417,793,764},
                              {2503,2558,2644,2976,2120,2235,2283,2027}};
constexpr double weights[]={.5,.3,.2};
Triple frequencies(double v,double semis=0) {
  const int a=std::min(6,int(v*7));
  const double u=v*7-a, h=3*u*u-2*u*u*u;
  Triple result{};
  for(int j=0;j<3;++j) result[j]=std::pow(table[j][a],1-h)*std::pow(table[j][a+1],h)*
                                     std::pow(2.,std::clamp(semis,-24.,24.)/12);
  return result;
}
// Independent transcription of the F2 ceilings, dB by vowel and RES.
// The test has no dependence on the product table, the pitch or the signal.
double referenceDb(double position,double res) {
  constexpr double expected[15][5]={
    {9.57, 11.83, 15.05, 16.60, 0.00},
    {9.57, 10.15, 11.86, 12.91, 0.00},
    {8.91, 9.16, 9.71, 10.13, 0.00},
    {9.03, 9.28, 9.67, 9.96, 0.00},
    {9.06, 9.56, 10.47, 10.42, 0.00},
    {10.32, 11.95, 14.83, 16.28, 0.00},
    {9.49, 10.02, 10.95, 11.42, 0.00},
    {9.66, 10.49, 11.70, 12.42, 0.00},
    {9.81, 11.01, 12.71, 13.63, 0.00},
    {10.51, 12.51, 15.64, 17.02, 0.00},
    {9.56, 10.08, 11.62, 12.37, 0.00},
    {8.56, 9.07, 10.70, 11.69, 0.00},
    {8.65, 9.73, 11.53, 12.54, 0.00},
    {10.20, 11.91, 14.48, 15.66, 0.00},
    {9.44, 9.98, 10.91, 11.41, 0.00},
  };
  constexpr double knots[]={0.,.20,.60,.85,1.};
  int v=std::min(int(position*14),13),k=0;
  while(k<3 && res>knots[k+1]) ++k;
  const double u=14.*position-v,t=(res-knots[k])/(knots[k+1]-knots[k]);
  return (1.-u)*((1.-t)*expected[v][k]+t*expected[v][k+1])
        +u*((1.-t)*expected[v+1][k]+t*expected[v+1][k+1]);
}

struct GainReference {
  double db=-1,slope=0;
  int left=0;
  double tick(double fs,double v,double r,bool idle=false) {
    if(idle && db>=0) left=0;
    else {
      if(!left) {
        left=int(std::ceil(fs/1000.));
        const double target=referenceDb(v,r);
        if(db<0) db=target;
        slope=std::clamp((target-db)*(1-std::exp(-left/(.020*fs)))/left,-1000./fs,1000./fs);
      }
      --left;
      db+=slope;
    }
    return std::pow(10.,db/20.);
  }
};

double largestHz=0, largestDb=0, largestWidth=0, largestSum=0, largestMove=0;
double largestError=0, largestDelta=0, largestTail=0, largestJoin=0;
long long bandCount=0, frames=0, sums=0, stable=0;
void bounded(double& worst,double x,double limit) {
  CHECK(std::isfinite(x));
  worst=std::max(worst,std::abs(x));
  if(std::abs(x)>limit) {
    std::cerr<<"observed "<<x<<" limit "<<limit<<'\n';
    throw std::runtime_error("tolerance");
  }
}

// Fourier transform of the actual impulse. Keep the two-second observation including its tail.
double magnitude(const std::vector<double>& ir,double f,double fs) {
  const double c=2*std::cos(2*pi*f/fs);
  double a=0,b=0;
  for(double x:ir) { const double t=x+c*a-b; b=a; a=t; }
  return std::sqrt(std::max(0.,a*a+b*b-c*a*b));
}
void measure(std::vector<double>& ir,double fs,double f,double q,double gain,double db) {
  // Bound the absolute error of every Fourier ordinate by the L1 norm of the
  // omitted tail. The recording itself is always two seconds.
  double omitted=0;
  while(ir.size()>1 && omitted+std::abs(ir.back())<1.e-13) {
    omitted+=std::abs(ir.back());
    ir.pop_back();
  }
  // Half-power roots of the bilinear image of the analog resonator.
  double g=std::tan(pi*f/fs), r=.5/q, d=std::hypot(1.,r);
  double low=fs/pi*std::atan(g*(d-r)), high=fs/pi*std::atan(g*(d+r));
  const double width=high-low;
  // Search around the predicted apex. The independent gain test also rejects a missing peak.
  double left=f-.4*width, right=f+.4*width;
  while(right-left>.05) {
    double a=left+(right-left)/3,b=right-(right-left)/3;
    if(magnitude(ir,a,fs)>magnitude(ir,b,fs)) right=b; else left=a;
  }
  double peak=(left+right)*.5;
  bounded(largestHz,peak-f,std::max(1.,.0025*f));
  double level=magnitude(ir,peak,fs);
  bounded(largestDb,20*std::log10(level),.1);
  bounded(largestDb,20*std::log10(level*gain)-db,.1);
  auto edge=[&](double outside) {
    double inside=peak;
    CHECK(magnitude(ir,outside,fs)<level/std::sqrt(2.));
    while(std::abs(inside-outside)>.01) {
      double test=(inside+outside)/2;
      if(magnitude(ir,test,fs)>level/std::sqrt(2.)) inside=test; else outside=test;
    }
    return (inside+outside)/2;
  };
  bounded(largestWidth,(edge(high+width*.25)-edge(low-width*.25))/width-1.,.03);
  ++bandCount;
}

void spectrum(std::vector<C>& a) {
  const size_t n=a.size();
  for(size_t i=1,j=0;i<n;++i) {
    size_t bit=n/2;
    while(j&bit) { j^=bit; bit>>=1; }
    j|=bit;
    if(i<j) std::swap(a[i],a[j]);
  }
  for(size_t m=2;m<=n;m*=2) {
    const C step=std::polar(1.,-2*pi/double(m));
    for(size_t i=0;i<n;i+=m) {
      C w=1;
      for(size_t j=0;j<m/2;++j) {
        const C v=a[i+j+m/2]*w, u=a[i+j];
        a[i+j]=u+v; a[i+j+m/2]=u-v;
        w*=step;
      }
    }
  }
}

void sumTest(std::vector<C>& data,const Triple& hz,double fs,double q,double gain=1.) {
  spectrum(data);
  const double df=fs/double(data.size());
  for(int i=0;i<2048;++i) {
    const size_t k=size_t(std::llround((40.+15960.*i/2047)/df));
    const double s=std::tan(pi*double(k)/double(data.size()));
    C expect=0;
    for(int j=0;j<3;++j) {
      const double u=s/std::tan(pi*hz[j]/fs);
      expect+=weights[j]/C(1.,q*(u-1./u));
    }
    bounded(largestSum,std::abs(data[k]-gain*expect),.0001);
    ++sums;
  }
  if(q==24) for(double f:hz) {
    bool found=false;
    for(size_t k=size_t(std::ceil(.97*f/df));double(k)*df<=1.03*f;++k)
      if(std::norm(data[k])>std::norm(data[k-1]) && std::norm(data[k])>std::norm(data[k+1])) {
        found=true;
        break;
      }
    CHECK(found);
  }
}

void impulse(double fs,int anchor,double res,double shift,double key,int oct,bool dual,double spread,bool full) {
  Formant b;
  b.configure(fs);
  const double pos=anchor/14.,q=5+19*res;
  b.tune(pos,shift,res,key,c4*std::exp2(oct),dual,spread);
  auto mixed=b;
  const double gain=b.compensation(false);
  const double db=referenceDb(pos,res);
  const int n=int(fs*2);
  size_t len=1;
  while(len<size_t(n))len*=2;
  std::array<std::vector<double>,6> ir;
  for(auto& row:ir) row.resize(n);
  std::vector<C> out(full?len:0);
  for(int i=0;i<n;++i) {
    auto l=b.bands(0,i==0), r=b.bands(1,i==0);
    if(!dual) CHECK(l==r);
    for(int j=0;j<3;++j) { ir[j][i]=l[j];ir[j+3][i]=r[j]; }
    if(full) {
      out[i]=mixed.process(0,i==0);
      CHECK(out[i].real()==mixed.process(1,i==0));
    }
  }
  for(int ch=0;ch<2;++ch) {
    const auto hz=frequencies(pos,shift+12*key*oct+(dual?(ch?-6:6)*spread:0));
    // For identical impulse responses (checked sample by sample) one transform suffices.
    if(ch==0 || dual)
      for(int j=0;j<3;++j) measure(ir[ch*3+j],fs,hz[j],q,gain,db);
    else bandCount+=3;
    if(full && ch==0) sumTest(out,hz,fs,q);
  }
  if(dual) {
    b.reset();
    b.tune(pos,shift,res,key,c4,dual,spread);
    for(int i=0;i<4096;++i) {
      b.process(0,i==0);
      CHECK(b.process(1,0)==0);
    }
  }
}

// Independent implicit trapezoidal integration of the continuous band and low states.
struct Reference {
  Triple band{},low{};
  double run(double x,const Triple& hz,double fs,double q) {
    double y=0;
    for(int j=0;j<3;++j) {
      double g=std::tan(pi*hz[j]/fs);
      double mid=(band[j]+g*(x-low[j]))/(1+g/q+g*g);
      low[j]+=2*g*mid;
      band[j]+=2*(mid-band[j]);
      y+=weights[j]*mid/q;
    }
    return y;
  }
};
void glide(double fs,double res,double duration,int kind) {
  const int count=int(std::round(fs*duration));
  const double speed=200/fs;
  Formant b;
  b.configure(fs);
  Reference independent;
  GainReference curve;
  double prev=0, previousError=0, previousScaled=0, expected=0;
  uint32_t seed=19;
  bool rejectsJump=false;
  for(int n=0;n<=2*count+(duration==.005 ? 64 : 0);++n) {
    // At 5 ms, the steps start exactly at a 64-sample boundary.
    const double ramp=double(n<=count?n:2*count-n)/count;
    const double target=duration==.005 ? double(n>=64 && n<64+count) : ramp;
    expected+=std::clamp(target-expected,-speed,speed);
    b.tune(target,0,res,0,c4,false,0);
    const double v=b.position();
    bounded(largestMove,v-expected,1.e-6);
    CHECK(std::abs(v-prev)<=speed+1.e-9);
    CHECK(target>=prev ? v>=prev : v<=prev);
    if(std::abs(target-prev)>speed+1.e-9) rejectsJump=true;
    prev=v;
    seed=1664525u*seed+1013904223u;
    double phase=220.*n/fs;
    double x=kind==0 ? std::sin(2*pi*phase) : kind==1 ? double(seed)/2147483648.-1. :
                         2*(phase-std::floor(phase))-1;
    x*=std::pow(10.,-.9);
    double raw=b.process(0,x), ref=independent.run(x,frequencies(expected),fs,5+19*res);
    double error=raw-ref;
    const double scaled=raw*b.compensation(false)-ref*curve.tick(fs,expected,res);
    bounded(largestError,scaled,1.e-5);
    bounded(largestDelta,scaled-previousScaled,2.e-5);
    previousScaled=scaled;
    bounded(largestError,error,1.e-5);
    bounded(largestDelta,error-previousError,2.e-5);
    previousError=error;
    ++frames;
  }
  CHECK(duration!=.005 || rejectsJump);
}
void stress(double fs) {
  Formant bank[3];
  for(auto& b:bank) b.configure(fs);
  for(int n=0;n<int(60*fs);++n) {
    const double pitch=((n/997)%2)?8.1757989:12543.854;
    for(int j=0;j<3;++j) {
      auto& b=bank[j];
      b.tune(((n/137+j)%2),j*12.-12.,1.,1.,pitch,true,1.);
      for(int ch=0;ch<2;++ch) {
        double y=b.process(ch,(n%487==0 ? 1. : 0.)+.1*std::sin((j+1)*n*.09));
        CHECK(std::isfinite(y));
      }
    }
    ++stable;
  }
  for(auto& b:bank) {
    b.reset();
    b.tune(4./7.,-12,1,1,c4/2,false,0);
    for(int i=0;i<4*fs;++i) {
      const double y=b.process(0,i==0);
      if(i>=3*fs) { bounded(largestTail,y,1.e-5); CHECK(std::abs(y)<1.e-5); }
    }
  }
}

}  // namespace
#endif

#if defined(FO_LEVEL)
#include "dsp/Filters.h"
#include <iomanip>
using namespace sbd;

// Compile this entry point separately with the frozen source tree and namespace.
extern "C" void beforeGain(double*, double*, int, const double*, int, double, double);
#if defined(FO_RAW)
extern "C" void beforeGain(double* l,double* r,int n,const double* p,int base,double fs,double hz) {
  FilterSlot slot;
  slot.configure(fs);
  FilterContext ctx{fs,hz,false,false};
  for(int i=0;i<n;++i) slot.process(l[i],r[i],p,base,ctx);
}
#else
namespace {
using Samples = std::vector<double>;
Samples stimulus(int fs,double hz,bool noise) {
  Samples a(3*fs);
  if(noise) {
    std::uint32_t seed=0x425871b7u;
    for(double& x:a) {
      seed^=seed<<13; seed^=seed>>17; seed^=seed<<5;
      x=std::ldexp(double(seed),-31)-1.;
    }
  } else {
    for(int h=1;h*hz<.5*fs;++h) {
      const double omega=2*pi*hz*h/fs;
      const double step=2*std::cos(omega);
      double prev=-std::sin(omega)/h, now=0;
      for(double& x:a) {
        x+=now;
        const double next=step*now-prev;
        prev=now;
        now=next;
      }
    }
  }
  double peak=0;
  for(double x:a) peak=std::max(peak,std::abs(x));
  CHECK(peak>0);
  for(double& x:a) x*=std::pow(10.,-18./20)/peak;
  return a;
}

struct Level {
  double l=0,r=0,peak=0;
  void sample(int i,int fs,double a,double b) {
    CHECK(std::isfinite(a) && std::isfinite(b));
    peak=std::max({peak,std::abs(a),std::abs(b)});
    if(i>=fs) { l+=a*a; r+=b*b; }
  }
  double db(int fs) const {
    CHECK(l+r>0);
    return 10*std::log10((l+r)/(4.*fs));
  }
  void print(int fs,const char* name) const {
    std::cout<<" "<<name<<" rms "<<db(fs)<<" L "<<10*std::log10(l/(2.*fs))
             <<" R "<<10*std::log10(r/(2.*fs))<<" peak "<<20*std::log10(peak);
  }
};

bool level(const Samples& in,int fs,ParamId type,int vowel,int midi,double res,
           bool dual,double spread,bool noise) {
  double hz=c4*std::exp2((midi-60)/12.);
  const int base=idx(type);
  auto init=ParamValues::defaults();
  std::array<double,kNumParams> p{};
  std::copy(init.v.begin(),init.v.end(),p.begin());
  // Independent factory Multimode reference, including its default stereo mode.
  auto mm=p;
  mm[base+int(FltOff::Type)]=1.;
  mm[base+int(FltOff::Res)]=res;
  auto set=[&](FltOff k,double x){p[base+int(k)]=x;};
  set(FltOff::Res,res);
  set(FltOff::Stereo,dual);
  set(FltOff::Spread,spread);
  set(FltOff::Mix,1);
  set(FltOff::Out,0);
  set(FltOff::Key,0);
  set(FltOff::Exc,0);
  p[idx(vowelFor(type))]=vowel/7.;
  p[idx(shiftFor(type))]=0;
  set(FltOff::Type,5);
  Samples l=in,r=in;
  beforeGain(l.data(),r.data(),int(in.size()),p.data(),base,fs,hz);
  const double db=referenceDb(vowel/7.,res), gain=std::pow(10.,db/20);
  FilterSlot slots[3];
  for(auto& slot:slots) slot.configure(fs);
  FilterContext ctx{double(fs),hz,false,false};
  Level off,multi,raw,after;
  double error=0;
  for(int i=0;i<3*fs;++i) {
    auto feed=[&](int slot,int which,Level& m) {
      set(FltOff::Type,which);
      double a=in[i],b=a;
      slots[slot].process(a,b,which==1 ? mm.data() : p.data(),base,ctx);
      if(!which) CHECK(a==in[i] && b==a);
      m.sample(i,fs,a,b);
      if(which==5 && i>=fs)
        error=std::max({error,std::abs(a-gain*l[i]),std::abs(b-gain*r[i])});
    };
    raw.sample(i,fs,l[i],r[i]);
    feed(0,0,off);
    feed(1,1,multi);
    feed(2,5,after);
  }
  const double delta=after.db(fs)-off.db(fs);
  std::cout<<"FO-level "<<(type==ParamId::FltWtType?"WT":type==ParamId::FltFmType?"FM":"GLOBAL")
           <<" fs "<<fs<<" vowel "<<vowel<<" midi "<<midi<<" hz "<<hz<<" res "<<res
           <<" dual "<<dual<<" spread "<<spread<<" "<<(noise?"white":"saw")
           <<" gain "<<db;
  off.print(fs,"off"); multi.print(fs,"multi"); raw.print(fs,"F2"); after.print(fs,"new");
  const double vsMulti=after.db(fs)-multi.db(fs);
  const bool ok=error<=1.e-5 && after.peak<1. && (noise || delta<=1.);
  std::cout<<" modelError "<<error<<" delta "<<delta<<" vsMulti "<<vsMulti
           <<" lowObservation "<<(noise && vsMulti< -6.)<<" upper "<<(noise?"info":"+1")
           <<" "<<(ok?"PASS":"FAIL")<<std::endl;
  return ok;
}
} // namespace
#if defined(FO_FIT)
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),q=std::stoi(argv[2]);
  const int fs=host*(host==44100?2:1)*(q==2?2:1);
  const int fade=int(std::lround(.002*fs));
  const auto noise=stimulus(fs,0,true);
  std::cout<<std::setprecision(16);
  for(int midi:{36,48,60,72}) {
    const double hz=c4*std::exp2((midi-60)/12.);
    const auto saw=stimulus(fs,hz,false);
    for(int a=0;a<15;++a) for(double r:{0.,.20,.60,.85}) {
      auto limits=[&](double spread,double shift,double key,bool white) {
        const auto& input=white?noise:saw;
        Formant f;
        f.configure(fs);
        f.tune(a/14.,shift,r,key,hz,spread>0.,spread);
        double peakLimit=1.e10,dry=0,wet=0;
        for(int i=0;i<3*fs;++i) {
          const double alpha=std::min(1.,double(i)/fade);
          const double x=input[i],b=x*(1.-alpha);
          for(int ch=0;ch<2;++ch) {
            double y=f.process(ch,x);
            if(i>=fs) {dry+=x*x; wet+=y*y;}
            y*=alpha;
            if(y!=0.) peakLimit=std::min(peakLimit,(1.-std::copysign(1.,y)*b)/std::abs(y));
          }
        }
        CHECK(dry>0 && wet>0 && peakLimit>0);
        std::cout<<"limit "<<a<<" "<<r<<" "<<midi<<" "<<spread<<" "<<shift<<" "<<key
                 <<" "<<white<<" "<<20*std::log10(peakLimit)<<" "<<1.-10*std::log10(wet/dry)<<'\n';
      };
      for(double spread:{0.,.5,1.}) for(bool white:{false,true}) limits(spread,0,0,white);
      if(r==.85 && a%2==0) for(double s:{-12.,12.}) for(double k:{.5,1.}) limits(0,s,k,false);
    }
  }
  return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
#elif defined(FO_EXTRA)
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),q=std::stoi(argv[2]);
  const int fs=host*(host==44100?2:1)*(q==2?2:1);
  int bad=0;
  std::cout<<std::setprecision(14);
  for(int midi:{36,48,60,72}) {
    const double hz=c4*std::exp2((midi-60)/12.);
    const auto in=stimulus(fs,hz,false);
    FilterContext ctx{double(fs),hz,false,false};
    for(auto type:{ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType}) {
      auto init=ParamValues::defaults();
      const int base=idx(type);
      std::array<double,kNumParams> p{};
      std::copy(init.v.begin(),init.v.end(),p.begin());
      auto run=[&](int anchor,double shift,double key) {
        p[base+int(FltOff::Res)]=.85;
        p[base+int(FltOff::Key)]=key;
        p[idx(vowelFor(type))]=anchor/14.;
        p[idx(shiftFor(type))]=shift;
        p[base]=5;
        auto rawL=in,rawR=in;
        beforeGain(rawL.data(),rawR.data(),int(in.size()),p.data(),base,fs,hz);
        FilterSlot slot,off;
        slot.configure(fs);
        off.configure(fs);
        Level after,dry;
        double err=0.;
        const double gain=referenceDb(anchor/14.,.85);
        const double scalar=std::pow(10.,gain/20.);
        for(int i=0;i<3*fs;++i) {
          double l=in[i],r=l;
          p[base]=0;
          off.process(l,r,p.data(),base,ctx);
          CHECK(l==in[i] && r==in[i]);
          dry.sample(i,fs,l,r);
          p[base]=5;
          slot.process(l,r,p.data(),base,ctx);
          after.sample(i,fs,l,r);
          if(i>=fs) err=std::max({err,std::abs(l-rawL[i]*scalar),std::abs(r-rawR[i]*scalar)});
        }
        const double delta=after.db(fs)-dry.db(fs);
        bool ok=delta<=1. && err<=1.e-5 && after.peak<1;
        bad+=!ok;
        std::cout<<"extra "<<(type==ParamId::FltWtType?"WT":type==ParamId::FltFmType?"FM":"GLOBAL")
                 <<" midi "<<midi<<" anchor "<<anchor<<" shift "<<shift<<" key "<<key
                 <<" gain "<<gain<<" modelError "<<err<<" delta "<<delta;
        dry.print(fs,"off");after.print(fs,"new");
        std::cout<<" "<<(ok?"PASS":"FAIL")<<std::endl;
      };
      for(int a=1;a<14;a+=2) run(a,0.,0.);
      for(int a=0;a<=14;a+=2) for(double s:{-12.,12.}) for(double k:{.5,1.}) run(a,s,k);
    }
  }
  return bad?2:0;
} catch(const std::exception& e){std::cerr<<"INVALID "<<e.what()<<std::endl;return 1;}
#else
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int rate=std::stoi(argv[1]),q=std::stoi(argv[2]);
  const int fs=rate*(rate==44100?2:1)*(q==2?2:1);
  std::cout<<std::setprecision(14)<<"host "<<rate<<" quality "<<q<<std::endl;
  int failures=0;
  const auto noise=stimulus(fs,0,true);
  std::array<Samples,4> saw;
  for(int m=0;m<4;++m) saw[m]=stimulus(fs,c4*std::exp2(m-2.),false);
  for(auto type:{ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType})
    for(int v=0;v<8;++v) for(int m=0;m<4;++m) for(double res:{.20,.60,.85})
      for(double width:{-1.,.5,0.,1.}) for(bool white:{false,true})
        failures+=!level(white?noise:saw[m],fs,type,v,36+12*m,res,width>=0,std::max(width,0.),white);
  return failures ? 2 : 0;
} catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<std::endl;return 1;}
#endif
#endif
#elif defined(FO_EXC)
#include "engine/Chain.h"
using namespace sbd;
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),q=std::stoi(argv[2]);
  const int fs=host*(host==44100?2:1)*(q==2?2:1);
  int failures=0;
  auto init=ParamValues::defaults();
  std::array<double,kNumParams> p{};
  std::copy(init.v.begin(),init.v.end(),p.begin());
  for(auto id:{ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType}) {
    const int base=idx(id);
    FilterSlot slot;
    slot.configure(fs);
    FilterContext c{double(fs),c4,false,false};
    auto set=[&](FltOff f,double value){p[base+int(f)]=value;};
    set(FltOff::Type,5);
    set(FltOff::Mix,1);
    set(FltOff::Out,0);
    set(FltOff::ExcLevel,1);
    set(FltOff::Exc,1);
    for(double res:{0.,.20,.60,.85,1.}) for(int a=0;a<15;++a) for(double spread:{-1.,0.,.5,1.}) {
      set(FltOff::Res,res);
      set(FltOff::Stereo,spread>=0.);
      set(FltOff::Spread,std::max(spread,0.));
      p[idx(vowelFor(id))]=a/14.;
      slot.reset();
      double peak=0.;
      for(int i=-fs/250;i<fs/5;++i) {
        double l=i==0?.125:0.,r=l;
        c.excite=i==0;
        slot.process(l,r,p.data(),base,c);
        CHECK(std::isfinite(l) && std::isfinite(r));
        peak=std::max({peak,std::abs(l),std::abs(r)});
      }
      const bool ok=peak>0. && peak<1.;
      failures+=!ok;
      std::cout<<std::setprecision(16)<<"exc "<<base<<" anchor "<<a<<" res "<<res
               <<" spread "<<spread<<" peak "<<peak<<" "<<(ok?"PASS":"FAIL")<<'\n';
    }
  }
  return failures?2:0;
} catch(const std::exception& e){std::cerr<<"INVALID "<<e.what()<<std::endl;return 1;}
#elif defined(FO_DYNAMIC)
#include "engine/Engine.h"
#include "core/StateCodec.h"
#include <iomanip>
using namespace sbd;
namespace {
void motion(int host,Quality q,int loc,int mask,bool matrix) {
  const int fs=host*Engine::oversamplingFor(host,q);
  const ParamId types[]={ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType};
  auto type=types[loc];
  const int base=idx(type);
  const ParamId ids[]={vowelFor(type),shiftFor(type),ParamId(base+int(FltOff::Res))};
  auto p=ParamValues::defaults();
  p[type]=5;
  ModMatrixState mat;
  for(int j=0;j<3;++j) if(mask&(1<<j)) {
    p[ids[j]]=j==1?-12.f:0.f;
    if(matrix) {
      ModRoute link;
      link.dest=ids[j]; link.depth=1.f; link.source=ModSource::ModWheel; link.rate=ModRate::Audio;
      CHECK(modAdd(mat,link).ok && modRouteStatus(mat).back()==ModInactive::Active);
    }
  }
  auto engine=std::make_unique<Engine>();
  engine->setParameters(p);
  engine->setModMatrixImmediate(*compileModMatrix(mat));
  CHECK(engine->prepare(host,64,q));
  std::array<double,kNumParams> values{};
  std::copy(p.v.begin(),p.v.end(),values.begin());
  FilterContext ctx{double(fs),c4,false,false};
  FilterSlot slot;
  slot.configure(fs);
  Formant monitor;
  monitor.configure(fs);
  GainReference curve;
  Reference reference;
  double pos=0,previous=0,worst=0,step=0,last=0,slope=0;
  int changed=0,neg=0;
  const int period=64*int(std::ceil(.04*host/64));
  for(int i=0;i<4*period;++i) {
    const bool high=(i/period)%2;
    if(!matrix && i%period==0) {
      for(int j=0;j<3;++j) if(mask&(1<<j)) p[ids[j]]=j==1?(high?12.f:-12.f):float(high);
      engine->setParameters(p);
    }
    const auto cc=MidiEvent::controller(0,1,high?127:0);
    float a=0,b=0;
    engine->process(&a,&b,1,&cc,int(matrix && i%period==0));
    for(int j=0;j<3;++j) {
      values[idx(ids[j])]=engine->testEffective(ids[j]);
      if(high && values[idx(ids[j])]>(j==1?11.:.99)) changed|=1<<j;
    }
    const auto v=values[idx(ids[0])],s=values[idx(ids[1])],r=values[idx(ids[2])];
    pos+=std::clamp(v-pos,-200./fs,200./fs);
    monitor.tune(v,s,r,0,c4,false,0);
    const double gain=monitor.compensation(false);
    if(last>0) slope=std::max(slope,std::abs(20.*std::log10(gain/last))*fs/1000.);
    last=gain;
    double l=.12589254117941673*std::sin(2*pi*220*i/fs),rr=0;
    const auto centres=frequencies(pos,s);
    const double raw=reference.run(l,centres,fs,5+19*r);
    const double expected=raw*curve.tick(fs,pos,r);
    slot.process(l,rr,values.data(),base,ctx);
    if(i>fs*.003) {
      const auto diff=l-expected;
      worst=std::max(worst,std::abs(diff));
      step=std::max(step,std::abs(diff-previous));
      previous=diff;
      if(std::abs(raw-expected)>1.e-5) neg|=1;
      if(i==period && std::abs(l+.01-expected)>1.e-5) neg|=2;
      if(std::abs(l+.01*reference.band[0]-expected)>1.e-5) neg|=4;
    }
  }
  const bool ok=changed==mask && neg==7 && worst<=1.e-5 && step<=2.e-5 && slope<=1.;
  std::cout<<std::setprecision(14)<<"motion "<<loc<<" mask "<<mask<<" matrix "<<matrix
           <<" active "<<changed<<" counter "<<neg<<" error "<<worst<<" delta "<<step
           <<" slope "<<slope<<" "<<(ok?"PASS":"FAIL")<<std::endl;
  CHECK(ok);
}
void changes(int rate,Quality quality,int loc,bool legato) {
  const int fs=rate*Engine::oversamplingFor(rate,quality);
  const ParamId types[]={ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType};
  auto e=std::make_unique<Engine>();
  auto state=defaultState();
  RouteTable routes;
  std::string err;
  CHECK(routes.assign(state.routes,state.nextRouteId,err));
  auto& p=state.params;
  const auto type=types[loc];
  p[type]=5;
  p[ParamId(idx(type)+int(FltOff::Res))]=.85f;
  const double res=double(.85f);
  e->setParameters(p);
  e->setTopologyImmediate(routes.compile());
  CHECK(e->prepare(rate,128,quality));
  auto& obs=e->telemetry().observation;
  CHECK(obs.request(loc+1));
  GainReference curve;
  Reference ref;
  Formant monitor;
  monitor.configure(fs);
  double prev=0,lastGain=0,maxSlope=0,maxErr=0,maxDelta=0,droneHz=0,peak=0;
  int idleFrames=0,droneFrames=0,events=0;
  long long count=0;
  auto segment=[&](int size,int start,int stop,bool drone,bool rest) {
    MidiEvent ev[2]{};
    int n=0;
    if(start>=0) {ev[n++]=MidiEvent::noteOn(0,start,100);++events;}
    if(stop>=0) ev[n++]=MidiEvent::noteOff(legato && start>=0?1:0,stop);
    while(size>0) {
      const auto length=std::min(128,size);
      float a[128],b[128];
      e->process(a,b,length,ev,n);
      n=0;
      const double hz=e->testF0();
      if(start>=0) CHECK(e->testCurrentNote()==start);
      if(drone) CHECK(e->autonomyAuthorized() && hz==droneHz && e->testCurrentNote()==48);
      const bool idle=e->testEnvStage(0)==Envelope::Stage::Idle;
      if(rest) CHECK(idle);
      while(auto packet=obs.front()) {
        CHECK(packet->header.profile==loc+1 && packet->header.layout.type[0]==5);
        for(int k=0;k<packet->header.count;++k) {
          const auto& x=packet->data[k];
          monitor.tune(0.,0.,res,0.,hz,false,0.);
          const double actual=monitor.compensation(idle);
          const double expected=curve.tick(fs,0.,res,idle);
          if(lastGain>0) {
            const double slope=std::abs(20.*std::log10(actual/lastGain))*fs/1000.;
            maxSlope=std::max(maxSlope,slope);
            if(rest) CHECK(actual==lastGain);
          }
          lastGain=actual;
          const double y=ref.run(x[0],frequencies(0),fs,5+19*res)*expected;
          const double diff=x[2]-y;
          if(count>=fs*.01) {
            maxErr=std::max(maxErr,std::abs(diff));
            maxDelta=std::max(maxDelta,std::abs(diff-prev));
          }
          prev=diff;
          ++count;
          peak=std::max({peak,std::abs(x[2]),std::abs(x[3])});
          idleFrames+=rest; droneFrames+=drone;
        }
        obs.pop();
      }
      size-=length;
    }
  };
  segment(rate/16,-1,-1,false,true);
  int prevNote=-1;
  const int pitches[]={36,60,48,72,36,72,60,48};
  for(int j=0;j<8;++j) {
    const int unit=legato?rate/4:((j+1)*rate/8-j*rate/8);
    segment(unit,pitches[j],prevNote,false,false);
    prevNote=pitches[j];
  }
  droneHz=e->testF0();
  e->setAutonomyAuthorized(true);
  e->setDrone(true);
  segment(rate/2,-1,48,true,false);
  e->setDrone(false);
  segment(rate,-1,-1,false,false);
  segment(rate/4,-1,-1,false,true);
  segment(rate/4,60,-1,false,false);
  const bool pass=events==9 && peak<1 && peak>0 && maxErr<=1.e-5 && maxDelta<=2.e-5 &&
                  maxSlope<=1. && idleFrames>0 && droneFrames>0 && !obs.losses();
  std::cout<<std::setprecision(12)<<"FO-notes "<<rate<<" "<<int(quality)<<" "<<loc
           <<" legato "<<legato<<" slope "<<maxSlope<<" error "<<maxErr<<" delta "<<maxDelta
           <<" drone "<<droneFrames<<" idle "<<idleFrames<<" peak "<<peak
           <<" "<<(pass?"PASS":"FAIL")<<std::endl;
  CHECK(pass);
}
}
int main(int argc,char** argv) {
  if(argc!=3) return 1;
  int bad=0;
#if defined(FO_MOTION)
  for(int loc=0;loc<3;++loc) for(bool matrix:{false,true}) for(int mask:{1,2,4,7}) try {
    motion(std::stoi(argv[1]),Quality(std::stoi(argv[2])),loc,mask,matrix);
  } catch(const std::exception& e){++bad;std::cerr<<loc<<" "<<matrix<<" "<<mask<<" "<<e.what()<<std::endl;}
#else
  for(int loc=0;loc<3;++loc) for(bool legato:{false,true}) try {
    changes(std::stoi(argv[1]),Quality(std::stoi(argv[2])),loc,legato);
  } catch(const std::exception& e){++bad;std::cerr<<loc<<" "<<legato<<" "<<e.what()<<std::endl;}
#endif
  return bad?2:0;
}
#elif defined(FO_MODULE)
#include "engine/Chain.h"
using namespace sbd;
#include "engine/Engine.h"
#include <memory>
// Sample the integrated targets at single-frame boundaries. Feed them to
// a real slot with a known input so that oscillator phase cannot hide a reset.
void jumpCases(int rate, Quality quality) {
  using P=ParamId;
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  auto e=std::make_unique<Engine>();
  const int k=Engine::oversamplingFor(rate,quality);
  const double fs=rate*k;
  long checked=0;
  for(float res:{.2f,1.f}) for(int kind:{0,1,2}) {
    auto p=ParamValues::defaults();
    ModMatrixState m;
    p[P::Lfo1Shape]=4; p[P::Lfo1Rate]=100;
    for(auto t:types) {
      p[t]=5; p[P(idx(t)+int(FltOff::Res))]=res;
      if(kind) {
        ModRoute r;
        r.source=kind==1?ModSource::Lfo1:ModSource::ModWheel;
        r.dest=vowelFor(t); r.rate=ModRate::Audio; r.depth=1.f;
        CHECK(modAdd(m,r).ok && modRouteStatus(m).back()==ModInactive::Active);
      }
    }
    e->setParameters(p);
    e->setModMatrixImmediate(*compileModMatrix(m));
    CHECK(e->prepare(rate,64,quality));
    FilterSlot slot;
    slot.configure(fs);
    FilterContext c;
    c.fs=fs;
    std::array<double,kNumParams> values{};
    std::copy(p.v.begin(),p.v.end(),values.begin());
    GainReference curve;
    for(int i=0;i<.003*fs;i++){
      curve.tick(fs,0,res);
      double l=0,r=0;
      slot.process(l,r,values.data(),idx(types[0]),c);
    }
    Reference ref;
    const int half=64*int(std::ceil(.024*rate/64));
    double pos=0,prev=0;
    bool up=false,down=false;
    for(int i=0;i<64+2*half;++i) {
      const bool on=i>=64 && i<64+half;
      bool edge=i==64 || i==64+half;
      if(!kind && edge) {
        for(auto t:types) p[vowelFor(t)]=float(on);
        e->setParameters(p);
      }
      auto cc=MidiEvent::controller(0,1,on?127:0);
      float a=0,b=0;
      e->process(&a,&b,1,&cc,kind==2 && edge?1:0);
      const double ramp=std::clamp(double(i-63-(on?0:half))/(rate*.02),0.,1.);
      const double expected=kind==2?double(on):kind==1?
        std::clamp(e->testSource(ModSource::Lfo1),0.,1.):i<64?0.:on?ramp:1.-ramp;
      for(auto t:types) CHECK(std::abs(e->testEffective(vowelFor(t))-expected)<1.e-6);
      if(expected>.99) up=true;
      if(up && expected<.01) down=true;
      values[idx(vowelFor(types[0]))]=e->testEffective(vowelFor(types[0]));
      pos+=std::clamp(expected-pos,-200/fs,200/fs);
      double x=.12589254117941673*std::sin(2*pi*220*i/fs);
      double l=x,r=0;
      slot.process(l,r,values.data(),idx(types[0]),c);
      double err=l-curve.tick(fs,pos,res)*ref.run(x,frequencies(pos),fs,5+19*double(res));
      bounded(largestError,err,1.e-5);
      bounded(largestDelta,err-prev,2.e-5);
      prev=err;
      ++checked;
    }
    CHECK(up && down);
  }
  std::cout<<"FO-jumps "<<checked<<std::endl;
}
#include "../../plugin/OutputSafety.h"
bool engineStress(int rate, Quality quality) {
  auto owner=std::make_unique<Engine>();
  auto& e=*owner;
  using P=ParamId;
  auto p=ParamValues::defaults();
  ModMatrixState m;
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  for(auto t:types) {
    p[t]=5;
    auto id=[&](FltOff f){ return P(idx(t)+int(f)); };
    p[id(FltOff::Res)]=1;
    p[id(FltOff::Key)]=1;
    p[id(FltOff::Stereo)]=1;
    p[id(FltOff::Spread)]=1;
    p[id(FltOff::Exc)]=t==P::FltFmType?2:1;
    p[id(FltOff::ExcLevel)]=1;
    p[vowelFor(t)]=.5f;
  }
  p[P::Lfo1Shape]=4; p[P::Lfo1Rate]=120;
  for(int j=0;j<64;j++){
    ModRoute r;
    r.dest=P(782+j%6);
    r.source=ModSource(int(ModSource::Lfo1)+j/6);
    r.rate=j<16?ModRate::Audio:ModRate::Control;
    r.depth=j<6?.9f:.01f;
    CHECK(modAdd(m,r).ok);
  }
  auto status=modRouteStatus(m);
  CHECK(status.size()==64 && std::count(status.begin(),status.end(),ModInactive::Active)==64);
  e.setParameters(p);
  auto compiled=compileModMatrix(m);
  CHECK(compiled->numRoutes==64);
  e.setModMatrixImmediate(*compiled);
  CHECK(e.prepare(rate,257,quality));
  CHECK(e.setup().engineRate==rate*(rate==44100?2:1)*(quality==Quality::High?2:1));
  int latency=e.setup().latencySamples;
  float l[257],r[257];
  double peak=0, tail=0, guarded=0;
  long long overs=0, reductions=0;
  bool low=false,high=false;
  for(int sec=0;sec<61;++sec) {
    if(sec==12 || sec==36) p[types[sec==12?0:1]]=0;
    if(sec==13 || sec==37) for(auto t:types) p[t]=5;
    if(sec==60) p[P::Lfo1Rate]=1;
    for(int i=0;i<rate;i+=257) {
      auto on=MidiEvent::noteOn(0,(sec&1)?127:0,120);
      auto off=MidiEvent::noteOff(0,(sec&1)?0:127);
      MidiEvent events[]{off,on};
      const bool panic=sec==60 || sec==25;
      if(panic) events[0]=MidiEvent::allSoundOff(0);
      if(!panic && i%(257*31)==0) e.requestManualExcite();
      p[P::FltFmShift]=(i/257)%2?12:-12;
      e.setParameters(p);
      const int n=std::min(257,rate-i);
      e.process(l,r,n,events,i?0:panic?1:2);
      CHECK(e.setup().latencySamples==latency && e.telemetry().nonFiniteResets.load()==0);
      const double v=e.testEffective(P::FltGlVowel);
      low|=v<.05; high|=v>.95;
      for(int k=0;k<n;++k) for(float x:{l[k],r[k]}) {
        CHECK(std::isfinite(x));
        overs+=std::abs(x)>std::pow(10.,-.01/20.);
        float copy=x;
        outputSafety::shape(copy);
        CHECK(std::abs(copy)<=outputSafety::ceiling);
        guarded=std::max(guarded,std::abs(double(copy)));
        reductions+=copy!=x;
        peak=std::max(peak,std::abs(double(x)));
        if(sec==60 && i>=rate/2) tail=std::max(tail,std::abs(double(x)));
      }
    }
  }
  std::cout<<std::setprecision(17)<<"FO-engine "<<rate<<" "<<int(quality)<<" peak "<<peak<<" final "<<tail
           <<" overs "<<overs<<" guarded "<<guarded<<" reductions "<<reductions
           <<" ELP "<<e.testCounters().elp<<" clamp "<<e.testCounters().clamp
           <<" limiter "<<e.testCounters().limiter<<" panics "<<e.telemetry().panics.load()<<" extremes "<<low<<high<<std::endl;
  CHECK(low && high && peak>0 && tail<1.e-5 && e.telemetry().panics.load()==2);
  return overs==0;
}
void module(double fs, Quality quality, int loc) {
  const ParamId base[]={ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType};
  auto type=base[loc];
  int offset=idx(type);
  auto p=ParamValues::defaults();
  std::array<double,kNumParams> e{};
  std::copy(p.v.begin(),p.v.end(),e.begin());
  auto set=[&](FltOff f,double v){ e[offset+int(f)]=v; };
  set(FltOff::Type,5);
  set(FltOff::Mix,1);
  set(FltOff::Out,0);
  set(FltOff::Key,0);
  set(FltOff::Stereo,0);
  FilterSlot slot;
  slot.configure(fs);
  FilterContext c;
  c.fs=fs;
  c.noteHz=c4;
  auto process=[&](double l,double r) {
    slot.process(l,r,e.data(),offset,c);
    CHECK(slot.activeType()==5 && std::isfinite(l) && std::isfinite(r));
    return std::array<double,2>{l,r};
  };
  auto warm=[&]() {
    slot.reset();
    for(int i=0;i<fs*.003;i++) process(0,0);
  };
  for(int a=0;a<15;++a) for(double r:{.2,0.,1.}) {
    double v=a/14.;
    set(FltOff::Res,r);
    e[idx(vowelFor(type))]=v;
    warm();
    size_t len=1;
    while(len<size_t(fs*2)) len*=2;
    std::vector<C> out(len);
    for(int i=0;i<int(2*fs);++i) {
      auto y=process(i==0,i==0);
      CHECK(y[0]==y[1]);
      out[i]=y[0];
    }
    sumTest(out,frequencies(v),fs,5+19*r,std::pow(10.,referenceDb(v,r)/20));
  }
  for(double r:{.2,1.}) for(double length:{7.,.07,.005}) {
    set(FltOff::Res,r);
    e[idx(vowelFor(type))]=0;
    warm();
    const int count=int(std::round(length*fs));
    GainReference curve;
    for(int i=0;i<fs*.003;i++) curve.tick(fs,0,r);
    double v=0,previous=0;
    Reference ref;
    for(int i=0;i<=2*count+64;++i) {
      double target=length==.005 ? double(i>=64 && i<64+count) :
                    std::clamp(double(i<=count?i:2*count-i)/count,0.,1.);
      e[idx(vowelFor(type))]=target;
      v+=std::clamp(target-v,-200/fs,200/fs);
      double x=.12589254117941673*std::sin(2*pi*220*i/fs);
      auto y=process(x,0);
      CHECK(y[1]==0);
      double err=y[0]-curve.tick(fs,v,r)*ref.run(x,frequencies(v),fs,5+19*r);
      bounded(largestError,err,1.e-5);
      bounded(largestDelta,err-previous,2.e-5);
      previous=err;
      ++frames;
    }
  }
  for(int arm:{1,0}) {
    set(FltOff::Arm,arm);
    set(FltOff::Key,1);
    e[idx(vowelFor(type))]=4./7.;
    e[idx(shiftFor(type))]=-12;
    c.noteHz=c4/2;
    warm();
    for(int i=0;i<4*fs;++i) {
      auto y=process(i==0,0);
      if(!i) CHECK(y[0]>0.);
      if(i>=3*fs) { bounded(largestTail,y[0],1.e-5); CHECK(std::abs(y[0])<1.e-5); }
    }
  }
  ProcessingChain chain;
  chain.configure(loc,fs,quality);
  const int latency=chain.latency();
  ChainFrame observation{};
  ChainContext cc;
  cc.observation=&observation;
  cc.observedChain=loc;
  cc.fs=fs; cc.quality=quality; cc.noteHz=c4;
  set(FltOff::Key,0);
  set(FltOff::Res,.2);
  e[idx(shiftFor(type))]=0;
  e[idx(vowelFor(type))]=.5;
  for(int post:{0,1}) for(int excite:{0,1,2}) for(double level:{0.,1.})
  for(double mix:{0.,.5,1.}) for(int db:{-24,0,24}) for(int trigger:{1,2}) {
    set(FltOff::Pos,post);
    set(FltOff::Exc,excite);
    set(FltOff::ExcLevel,level);
    set(FltOff::Mix,mix);
    set(FltOff::Out,db);
    chain.reset();
    Reference ref;
    const int pre=int(.003*fs);
    for(int i=-pre;i<128;++i) {
      double x=i==0?.125:0.,l=x,r=x;
      cc.manualExcite=i==0 && trigger==2;
      cc.noteOnEdge=i==0 && trigger==1;
      chain.process(l,r,e.data(),cc);
      CHECK(chain.latency()==latency && observation.layout.post==post && observation.layout.type[0]==5);
      if(i<0) continue;
      auto& a=observation.values;
      int start=post?4:0;
      for(int ch=0;ch<2;ch++) CHECK(a[start+ch]==x);
      double wet=ref.run(x+((i==0 && trigger==excite)?level:0.),frequencies(.5),fs,8.8);
      wet*=std::pow(10.,referenceDb(.5,.2)/20.);
      double expect=(x+mix*(wet-x))*std::pow(10.,db/20.);
      for(int ch=0;ch<2;ch++) bounded(largestError,a[start+2+ch]-expect,1.e-5);
      if(!db && !mix) CHECK(l==x && r==x);
    }
    ++stable;
  }
}
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),quality=std::stoi(argv[2]);
  const double fs=host*(host==44100?2:1)*(quality==2?2:1);
  const bool safe=engineStress(host,static_cast<Quality>(quality));
  for(int loc=0;loc<3;++loc) module(fs,static_cast<Quality>(quality),loc);
  std::cout<<"FO-module "<<host<<" "<<quality<<" bins "<<sums<<" complex "<<largestSum
           <<" glides "<<frames<<" error "<<largestError<<" delta "<<largestDelta
           <<" tails "<<largestTail<<" controls "<<stable<<std::endl;
  jumpCases(host,static_cast<Quality>(quality));
  return safe?0:2;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
#else
int main(int argc,char** argv) try {
  CHECK(argc==3);
  const int host=std::stoi(argv[1]),quality=std::stoi(argv[2]);
  const double fs=host*(host==44100?2:1)*(quality==2?2:1);
  for(size_t j=1;j<7;++j) for(size_t b=0;b<3;++b)
    bounded(largestJoin,Formant::segment(j-1,1)[b]-Formant::segment(j,0)[b],1.e-6);
  for(int a=0;a<15;++a) for(double r:{0.,.2,1.}) {
    impulse(fs,a,r,0,0,0,false,0,true);
    for(double shift:{-12.,12.}) {
      for(double key:{0.,.5,1.}) for(int octave:{-1,0,1}) {
        // Linked does not depend on spread. Dual tests both signs.
        impulse(fs,a,r,shift,key,octave,false,1,false);
        for(double spread:{0.,.5,1.}) impulse(fs,a,r,shift,key,octave,true,spread,false);
      }
    }
  }
  std::cout<<"FO-HZ "<<host<<" "<<quality<<" fs "<<fs<<" bands "<<bandCount
           <<" Hz "<<largestHz<<" dB "<<largestDb<<" width "<<largestWidth
           <<" complex "<<sums<<" error "<<largestSum<<std::endl;
  for(double r:{.2,1.}) for(double t:{7.,.07,.005})
    for(int kind=0;kind<3;++kind) glide(fs,r,t,kind);
  std::cout<<"FO-GLISSE "<<frames<<" position "<<largestMove<<" join "<<largestJoin
           <<" signal "<<largestError<<" delta "<<largestDelta<<std::endl;
  stress(fs);
  std::cout<<"FO-STABLE "<<stable<<" tail "<<largestTail<<std::endl;
  return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
#endif
