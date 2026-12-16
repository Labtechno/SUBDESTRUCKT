// Ce fichier s'exécute après les appels originaux. Il n'alimente ni le
// moteur, ni la garde du témoin. Les comparaisons portent sur les mots bruts.
#include "observations.h"
#include <string>
#include <cmath>

namespace report_dc {
namespace {
constexpr int N = 14336;
int path, count[2], total, files;
Point slots[4][2][64];
double taps[4][64];
float output[4][2][64];
FILE* signals = nullptr;
FILE* logData = nullptr;
Guard a[2];
State b[2], c[2], onWitness[2], previous[2], priorWitness[2];

std::uint64_t bits(double x) {
  std::uint64_t v;
  std::memcpy(&v,&x,sizeof v);
  return v;
}
unsigned bits(float x) {
  unsigned v;
  std::memcpy(&v,&x,sizeof v);
  return v;
}
void hex(FILE* f, double x) { std::fprintf(f,"\t0x%016llx", (unsigned long long)bits(x)); }
void hex(FILE* f, float x) { std::fprintf(f,"\t0x%08x",bits(x)); }
void point(FILE* f,const Point& v,float sample) {
  hex(f,v.input); hex(f,v.before.x1); hex(f,v.before.y1);
  hex(f,v.result); hex(f,sample);
}
bool equal(State x, State y) { return !std::memcmp(&x,&y,sizeof x); }
bool equal(const Point& x,const Point& y) {
  return equal(x.before,y.before) && equal(x.after,y.after) &&
         bits(x.input)==bits(y.input) && bits(x.result)==bits(y.result);
}
bool state(const Point& v) {
  return bits(v.input)==bits(v.after.x1) && bits(v.result)==bits(v.after.y1) &&
         bits(v.before.r)==bits(v.after.r);
}
Point calculate(State& st, double x,bool fused) {
  const State before = st;
  const double y = fused ? std::fma(st.r,st.y1,x-st.x1) : (x-st.x1)+(st.r*st.y1);
  st.x1=x;
  st.y1=y;
  return {before,x,y,st};
}
} // namespace

void setPath(int k) { path=k; count[0]=count[1]=0; }
void record(int channel,const Point& p) {
  auto& at = count[channel];
  require(at<64);
  slots[path][channel][at++] = p;
}
void capture(int k,const double* tap,const float* l,const float* r) {
  if (!signals) signals = std::fopen("interface.bin","wb");
  require(signals && path==k);
  // Même unité de banc liée successivement au cœur intact et au cœur observé.
  require(std::fwrite(tap,sizeof(double),64,signals)==64);
  require(std::fwrite(l,sizeof(float),64,signals)==64);
  require(std::fwrite(r,sizeof(float),64,signals)==64);
  std::memcpy(taps[k],tap,sizeof taps[k]);
  std::memcpy(output[k][0],l,sizeof output[k][0]);
  std::memcpy(output[k][1],r,sizeof output[k][1]);
  if (std::getenv("DC_INTACT")) { require(!count[0] && !count[1]); return; }
  require(count[0]==64 && count[1]==64);
}

void frame(const char* direction,const char* name,int hz,int n,int j,
           const Point& witness,float sample,double baseGain,double amount) {
  if (std::getenv("DC_INTACT")) return;
  if (!n) {
    ++files;
    std::string file = std::string(direction)+"-"+std::to_string(hz)+"-"+name+".tsv";
    logData = std::fopen(file.c_str(),"w");
    require(logData);
    std::fputs("n\tcanal\tr",logData);
    for (auto k:{"produit","temoin","A","B","C","B_temoin"})
      for (auto field:{"x","x1","y1","double","float32"})
        std::fprintf(logData,"\t%s_%s",k,field);
    std::fputs("\tentree_brute\tentree_temoin_canal\tchaines\tA_B_produit\tC_temoin\tB_temoin_produit\n",logData);
    const double r = std::exp(-2.0 * 3.14159265358979323846 * 5.0 / hz);
    for (int h=0;h<2;++h) {
      native_setup(&a[h],hz);
      a[h].reset();
      previous[h]=priorWitness[h]=b[h]=c[h]=onWitness[h]={r,0.,0.};
    }
  }
  for (int h=0;h<2;++h) {
    ++total;
    const auto& prod=slots[0][h][j];
    const auto signal=output[0][h][j];
    const auto raw=slots[3][h][j].input;
    const auto recomputed=raw*(baseGain*amount);
    const auto before=read(a[h]);
    const double y=native_process(&a[h],prod.input);
    const Point A{before,prod.input,y,read(a[h])};
    const auto B=calculate(b[h],prod.input,true);
    const auto C=calculate(c[h],prod.input,false);
    const auto WB=calculate(onWitness[h],witness.input,true);
    const bool chain=state(prod) && state(witness) && state(A) && state(B) && state(C) && state(WB) &&
      equal(previous[h],prod.before) && equal(priorWitness[h],witness.before) &&
      bits(prod.input)==bits(taps[0][j]) && bits(raw)==bits(taps[3][j]) &&
      bits(witness.input)==bits(recomputed) && bits(signal)==bits(float(prod.result)) &&
      bits(sample)==bits(float(witness.result));
    previous[h]=prod.after;
    priorWitness[h]=witness.after;
    const bool ab=equal(A,prod)&&equal(A,B)&&bits(float(A.result))==bits(signal);
    const bool cw=equal(C,witness)&&bits(float(C.result))==bits(sample);
    const bool wb=equal(WB,prod)&&bits(float(WB.result))==bits(signal);
    std::fprintf(logData,"%d\t%c",n,"GD"[h]); hex(logData,prod.before.r);
    point(logData,prod,signal); point(logData,witness,sample);
    for (const auto* d : {&A,&B,&C,&WB}) point(logData,*d,float(d->result));
    hex(logData,raw); hex(logData,recomputed);
    std::fprintf(logData,"\t%d\t%d\t%d\t%d\n",int(chain),int(ab),int(cw),int(wb));
  }
  if (n==N-1) { require(std::fclose(logData)==0); logData=nullptr; }
}
void finish() {
  require(signals && std::fclose(signals)==0);
  if (!std::getenv("DC_INTACT")) require(!logData && total==68*N && files==34);
}
} // namespace report_dc
