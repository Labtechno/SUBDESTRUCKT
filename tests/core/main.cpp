// SUBDESTRUCKT — tests natifs du cœur (sans hôte, sans JUCE). Identifiants de critères : docs/V1-ARCH-G3-PLAN.md §7.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

#include "TestKit.h"

// ---- compteur d'allocations (G-18) : toute allocation pendant Engine::process est comptée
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

void runDspTests();
void runTopologyTests();
void runCrossSwitchTests();
void runStateTests();
void runEngineTests();
void test_tensor_clock();
void test_tensor_offline();
void test_tensor_voice();
void test_tensor_safety();
void test_tensor_random();
void test_tensor_mod();
void test_tensor_state();
void runTensorCompositionTests();
void runTensorPlaybackTests();
void runTensorProjectTests();
void runG4Tests();
void runG4FeatureTests();
void runFilterTests();
void runDestructionTests();
void runStateTests2();
void runFactoryCatalogTests();
void test_random_context();
void runPresetBrowserTests();
void test_random_bank();
void test_random_reset();
void runPerfTests();
void runG41Tests();
void runAuditTests();
void runG42Tests();
void runG43Tests();
void runG43TaTests();
void runG43D2Tests();
void runG43ZTests();
void runG43R1Tests();
void runUi04R1Tests();
void runR2KMk5Tests();
void runMM2Tests();
void runMM3Tests();
void runEnvModulationTests();  // Q-DEFAUTS-4-DEC (Q-7) : ENV-MOD-01
void runMM4Tests();
void runR2TTests();  // R2-T (T-1) : FM VOLUME
void runR2RTests();  // R2-R (R-4) : BL-MEM-01a
void runDspLockTests();  // remise en ordre, phase 4 : verrou du DSP (LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01)
int main() {
  std::printf("SUBDESTRUCKT ARCH-G3 — tests natifs du coeur\n");
  // SBD_ONLY=<groupe> : exécution ciblée pendant le développement (la CI exécute toujours la suite complète)
  const char* only = std::getenv("SBD_ONLY");
  auto run = [only](const char* name, void (*fn)()) {
    if (!only || std::strcmp(only, name) == 0) fn();
  };
  run("dsp", runDspTests);
  run("topology", runTopologyTests);
  run("crossswitch", runCrossSwitchTests);
  run("state", runStateTests);
  run("engine", runEngineTests);
  run("tensor", test_tensor_clock);
  run("tensor", test_tensor_offline);
  run("tensor", test_tensor_voice);
  run("tensor", test_tensor_safety);
  run("tensor", test_tensor_random);
  run("tensor", test_tensor_mod);
  run("tensor", test_tensor_state);
  run("tensor", runTensorCompositionTests);
  run("tensor", runTensorPlaybackTests);
  run("tensor", runTensorProjectTests);
  run("g4", runG4Tests);
  run("g4features", runG4FeatureTests);
  run("filters", runFilterTests);
  run("destruction", runDestructionTests);
  run("state2", runStateTests2);
  run("factorycatalog", runFactoryCatalogTests);
  run("randomcontext", test_random_context);
  run("presetbrowser", runPresetBrowserTests);
  run("randombank", test_random_bank);
  run("randomreset", test_random_reset);
  run("g41", runG41Tests);
  run("audit", runAuditTests);
  run("g42", runG42Tests);
  run("g43", runG43Tests);
  run("g43ta", runG43TaTests);
  run("g43d2", runG43D2Tests);
  run("g43z", runG43ZTests);
  run("g43r1", runG43R1Tests);
  run("ui04r1", runUi04R1Tests);
  run("perf", runPerfTests);
  run("r2k", runR2KMk5Tests);
  run("mm2", runMM2Tests);
  run("mm3", runMM3Tests);
  run("envmod", runEnvModulationTests);
  run("mm4", runMM4Tests);
  run("r2t", runR2TTests);
  run("r2r", runR2RTests);
  run("dsplock", runDspLockTests);
  return tk::finish("core_tests");
}
