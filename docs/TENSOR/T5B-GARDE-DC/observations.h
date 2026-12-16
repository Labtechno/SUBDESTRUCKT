#pragma once
#include "dsp/Envelope.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <type_traits>

// Objets externes à l'arbre mesuré. Les lectures ne donnent aucun pointeur
// modifiable aux sondes. Ordre des champs privés vérifié à chaque appel.
namespace report_dc {
using Guard = sbd::DcGuard;
struct State { double r, x1, y1; };
struct Point { State before; double input, result; State after; };
static_assert(std::is_standard_layout_v<Guard> && std::is_trivially_copyable_v<Guard>);
static_assert(sizeof(Guard) == 3 * sizeof(double) && sizeof(State) == sizeof(Guard));
inline State read(const Guard& dc) {
  State s;
  std::memcpy(&s, &dc, sizeof s);
  return s;
}
inline void require(bool test) { if (!test) std::abort(); }
void setPath(int k);
void record(int c, const Point& p);
void capture(int k, const double* tap, const float* l, const float* r);
void frame(const char* direction, const char* name, int hz, int n, int j,
           const Point& witness, float sample, double baseGain, double amount);
void finish();
extern "C" void native_setup(Guard*, int);
extern "C" double native_process(Guard*, double);
}  // namespace report_dc
