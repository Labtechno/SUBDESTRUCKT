// Contrôles T5. Une erreur remonte jusqu'au critère, la suite continue.
#pragma once

#include <cstdio>

#define T5_CHECK(condition)                                                         \
  do {                                                                              \
    if (!(condition)) {                                                             \
      std::fprintf(stderr, "  ECHEC %s:%d : %s\n", __FILE__, __LINE__, #condition); \
      return false;                                                                 \
    }                                                                               \
  } while (false)

namespace t5 {
bool clockTest();
bool obsTest();
bool rtTest();
bool legacyControls();
bool txTest();
bool bindTest();
bool microTest();
bool memTest();
bool copyTest();
bool liveTest();
bool pageTest();
bool strokeTest();
bool gateTest();
bool cvTest();
bool pitchTest();
bool driftTest();
bool scopeTest();
bool composeTest();
bool diagTest();
bool undoTest();
bool isolTest();
}  // namespace t5
