#pragma once

#include <algorithm>
#include <cmath>

namespace sbd::outputSafety {
// Final sample-peak guard, after all processing including PANIC.
// The cap is rounded down to binary32, so a rounded result cannot cross it.
inline constexpr double threshold = 0.9885530946569389;    // -0.10 dBFS
inline constexpr double ceiling = 0.998849332332611083984375; // -0.01 dBFS
inline void shape(float& sample) noexcept {
  const double a = std::abs(static_cast<double>(sample));
  if (a <= threshold) return;
  const double h = ceiling - threshold;
  const double d = a - threshold;
  const double y = threshold + (h * d) / (h + d);
  sample = std::copysign(static_cast<float>(std::min(y, ceiling)), sample);
}

inline void process(float* left, float* right, int count) noexcept {
  for (int i = 0; i < count; ++i) {
    if (!std::isfinite(left[i]) || !std::isfinite(right[i])) {
      left[i] = right[i] = 0.0f;
      continue;
    }
    shape(left[i]);
    shape(right[i]);
  }
}
}  // namespace sbd::outputSafety
