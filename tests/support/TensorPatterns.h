// Motifs de T2-PLAN. Chacun repart des seize mémoires T1 et ne programme que A1.
#pragma once

#include "tensor/Sequencer.h"

namespace t2 {

inline void empty(tensor::Sequencer& s) {
  s = tensor::Sequencer(48000.0);
  s.setGeneration(0x12345678, true);
  s.setTiming(tensor::Timing{});  // 1/16, sans Swing
}

inline void gates(tensor::Sequencer& s, int probability = 100) {
  empty(s);
  auto& p = s.patterns[0];
  p.length = 4;
  p.steps[0] = 128 + 60;
  p.steps[2] = 128 + 67;
  p.steps[3] = 128 + 72;
  p.articulation[0] = {1, 1, false};
  p.articulation[2] = {64, 50, false};
  p.articulation[3] = {127, 99, false};
  for (int i = 0; i < p.length; ++i) p.articulation[i].probability = static_cast<std::uint8_t>(probability);
}

inline void ties(tensor::Sequencer& s, bool descending = false, bool toRest = false, bool wrap = false) {
  empty(s);
  auto& p = s.patterns[0];
  p.length = 4;
  // Variante circulaire : le silence précède le début de la phrase au pas 4.
  for (int i = 0; i < 3; ++i) {
    const int k = (i + (wrap ? 3 : 0)) % 4;
    p.steps[k] = static_cast<std::uint8_t>(128 + ((i == 0) != descending ? 60 : 64));
    p.articulation[k].tie = i < 2 || toRest;
  }
}

inline void curves(tensor::Sequencer& s, bool invert = false, int level = 100, bool drift = false) {
  empty(s);
  auto& p = s.patterns[0];
  p.length = 4;
  constexpr std::uint16_t values[]{0, 16384, 49151, 65535};
  for (int i = 0; i < tensor::curveCount; ++i) {
    p.curves[i].linear = (i % 2) != 0;
    for (int k = 0; k < tensor::stepCount; ++k) p.curves[i].original[k] = values[(k + i) % 4];
    tensor::CurveGeneration g;
    g.bipolar = (i >= 2) != invert;
    g.level = level;
    g.enabled = drift;
    g.probability = 75;
    g.deviation = 65;
    s.setCurveGeneration(i, g);
  }
}

inline void load(tensor::Sequencer& s, int length = 64) {
  curves(s, false, 100, true);
  auto& p = s.patterns[0];
  p.length = static_cast<std::uint8_t>(length);
  for (int k = 0; k < p.length; ++k) {
    p.steps[k] = static_cast<std::uint8_t>(128 + ((k % 2) ? 72 : 48));
    p.articulation[k].tie = k % 4 == 3;
  }
  tensor::MutationSettings m;
  m.enabled = true;
  m.probability = 75;
  s.setMutation(m);
}

}  // namespace t2
