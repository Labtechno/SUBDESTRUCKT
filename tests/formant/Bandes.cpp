// FO-HZ, FO-GLISSE, FO-STABLE. Isolated bank, no dependency on the plug-in or host.
#include "dsp/Formant.h"
#include <algorithm>
#include <array>
#include <complex>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <cstdint>
using sbd::Formant;
using C = std::complex<double>;
using Triple = std::array<double,3>;
constexpr double pi=3.14159265358979323846, c4=261.6255653005986;
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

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
void measure(std::vector<double>& ir,double fs,double f,double q) {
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

void sumTest(std::vector<C>& data,const Triple& hz,double fs,double q) {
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
    bounded(largestSum,std::abs(data[k]-expect),.0001);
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
      for(int j=0;j<3;++j) measure(ir[ch*3+j],fs,hz[j],q);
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
  double prev=0, previousError=0, expected=0;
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
    double error=b.process(0,x)-independent.run(x,frequencies(expected),fs,5+19*res);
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
