// T5 — contrôles du moteur et de la publication, sans JUCE.
#include "Support.h"
#include "TestKit.h"

#include <cstdlib>
#include <new>

// Même compteur par fil que G-18. RTSan couvre aussi malloc/free et les verrous.
void* operator new(std::size_t n) {
  if (tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  if (void* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete(void* p) noexcept {
  if (p && tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  std::free(p);
}
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { operator delete(p); }

int main() {
  constexpr struct {
    const char* id;
    bool (*test)();
    const char* detail;
  } criteria[] = {
      {"T5-CLOCK-01", t5::clockTest, "transport, horloge et lecture"},
      {"T5-OBS-01", t5::obsTest, "observations et historique des quatre pistes"},
      {"T5-RT-01", t5::rtTest, "publication, export, Panic et suspension"},
  };
  int checks = 0, failures = 0;
  for (const auto& criterion : criteria) {
    const bool ok = criterion.test();
    ++checks;
    if (!ok) ++failures;
    std::printf("RESULT %s %s %s\n", criterion.id, ok ? "PASS" : "FAIL", criterion.detail);
    std::fflush(stdout);
  }
  std::printf("\nt5_audio : %d controles, %d echecs, %d criteres rapportes\n", checks, failures, checks);
  return failures ? 1 : 0;
}
