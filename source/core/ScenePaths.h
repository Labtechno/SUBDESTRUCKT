// Les quatre boucles appartiennent au son. La phase appartient à l'instance.
#pragma once
#include <array>
#include <cstdint>

namespace sbd {
struct ScenePaths {
  struct Point {
    std::uint16_t pan = 0, level = 0;
    bool operator==(const Point& p) const noexcept { return pan == p.pan && level == p.level; }
  };
  using Loop = std::array<Point, 256>;
  inline static constexpr std::array<double, 17> bars{
      1./32, 1./16, 1./8, .25, .5, 1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64};
  std::uint8_t mask = 0, flags = 1, division = 5, reserved = 0;
  std::uint32_t micros = 2000000;
  std::array<Loop, 4> loops{};
  bool sync() const noexcept { return (flags & 1) != 0; }
  bool restart() const noexcept { return (flags & 2) != 0; }
  bool has(unsigned op) const noexcept { return (mask & (1u << op)) != 0; }
  bool valid() const noexcept {
    if (mask > 15 || flags > 3 || division >= bars.size() || reserved ||
        micros < 60000 || micros > 300000000) return false;
    for (unsigned i = 0; i < loops.size(); ++i) {
      bool moves = false;
      for (auto p : loops[i]) {
        if (p.pan > 32768 || p.level > 32768 || (!has(i) && (p.pan || p.level))) return false;
        moves |= !(p == loops[i][0]);
      }
      if (moves != has(i)) return false;
    }
    return true;
  }
  bool operator==(const ScenePaths& p) const noexcept {
    return mask == p.mask && flags == p.flags && division == p.division &&
           reserved == p.reserved && micros == p.micros && loops == p.loops;
  }
  bool operator!=(const ScenePaths& p) const noexcept { return !(*this == p); }
};
static_assert(sizeof(ScenePaths) == 4104);
}  // namespace sbd
