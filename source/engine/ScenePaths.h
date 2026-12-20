// Horloge commune aux quatre opérateurs. L'image ne change qu'à la frontière du bloc hôte.
#pragma once
#include <cmath>
#include <algorithm>
#include "../core/ScenePaths.h"
#include "../core/Parameters.h"
#include "TopologyExchange.h"

namespace sbd {
struct SceneImage {
  ScenePaths paths;
  std::uint64_t revision;
};

class SceneClock {
 public:
  static double fraction(double x) noexcept { return x - std::floor(x); }

  template<class Host>
  bool begin(const Host& h, const ScenePaths& p, double rate) noexcept {
    const bool playing = h.valid && h.playing;
    const bool known = h.valid && h.hasPpq && std::isfinite(h.ppq);
    if (h.valid && h.hasBpm && h.bpm > 0 && std::isfinite(h.bpm)) bpm_ = h.bpm;
    if (h.valid && h.hasSignature && h.numerator > 0 && h.denominator > 0)
      bar_ = 4.0 * h.numerator / h.denominator;
    beats_ = bar_ * ScenePaths::bars[p.division];
    const double expected = position();
    step_ = bpm_ / 60.0 / rate;
    const bool jump = known && (!positioned_ || std::abs(h.ppq - expected) > step_ * .5);
    origin_ = known ? h.ppq : expected;
    elapsed_ = 0;
    positioned_ = known;
    // Seul un départ en A synchronisé attend le premier repère musical.
    // Une horloge déjà lancée (même en libre) conserve son repli au tempo.
    const bool waiting = !advanced_ && p.sync() && !p.restart() && !known;
    rolling_ = !waiting && (playing || !h.valid);
    looping_ = playing && known && h.looping && h.hasLoop && h.loopEnd > h.loopStart &&
               std::isfinite(h.loopEnd) && std::isfinite(h.loopStart);
    left_ = h.loopStart;
    right_ = h.loopEnd;
    const bool anchor = known && playing && p.sync() && !p.restart() &&
                        (jump || !playing_ || restart_);
    if (anchor) set(origin_ / beats_);
    if (!initialized_) started_ = !p.restart();
    else if (!p.restart() || !restart_) started_ = true;
    initialized_ = true;
    restart_ = p.restart();
    playing_ = playing;
    sync_ = p.sync();
    increment_ = sync_ ? step_ / beats_ : 1000000.0 / (rate * p.micros);
    return anchor;
  }

  bool attack() noexcept {
    if (!restart_) return false;
    const bool running = started_;
    started_ = true;
    set(0);
    return running;
  }
  void purge() noexcept {
    started_ = !restart_;
    set(sync_ && !restart_ && playing_ && positioned_ ? position() / beats_ : 0);
  }
  double phase() const noexcept { return phase_; }
  bool advance() noexcept {
    if (rolling_) ++elapsed_;
    if (!started_ || (sync_ && !restart_ && !rolling_)) return false;
    advanced_ = true;
    if (looping_ && position() >= right_ - step_ * 1.e-7) {
      const auto length = right_ - left_;
      origin_ = left_ + std::fmod(std::max(0., position() - right_), length);
      elapsed_ = 0;
      if (sync_ && !restart_) {
        set(origin_ / beats_);
        return true;
      }
    }
    // Addition compensée, y compris au retour à zéro des tours très lents.
    const double delta = increment_ - error_;
    const double next = phase_ + delta;
    error_ = (next - phase_) - delta;
    phase_ = next >= 1 ? fraction(next) : next;
    return false;
  }
 private:
  double position() const noexcept { return origin_ + double(elapsed_) * step_; }
  void set(double cycles) noexcept { phase_ = fraction(cycles); error_ = 0; }
  double bar_ = 4, bpm_ = 120, beats_ = 4, step_ = 0, origin_ = 0, left_ = 0, right_ = 0;
  double phase_ = 0, increment_ = 0, error_ = 0;
  std::uint64_t elapsed_ = 0;
  bool initialized_ = false, started_ = false, restart_ = false, sync_ = false;
  bool advanced_ = false;
  bool positioned_ = false, playing_ = false, rolling_ = false, looping_ = false;
};

class ScenePlayer {
  struct Pair { double pan, level; };
  struct Axis {
    Pair last{}, start{}, manual{};
    int fade = -1;
    bool valid = false;
  };
  inline static constexpr ParamId pan_[4]{ParamId::Op1Pan,ParamId::Op2Pan,ParamId::Op3Pan,ParamId::Op4Pan};
  inline static constexpr ParamId level_[4]{ParamId::Op1Level,ParamId::Op2Level,ParamId::Op3Level,ParamId::Op4Level};
  SpscExchange<SceneImage> exchange_;
  SceneImage* image_ = nullptr;
  std::atomic<std::uint64_t> revision_{0};
  std::atomic<unsigned> publishedMask_{0};
  SceneClock clock_;
  Axis axes_[4]{};
  unsigned finishing_ = 0, moving_ = 0, changed_ = 0, used_ = 0;
  int intervals_ = 1;
  bool hot_ = false, attacked_ = false;
  static Pair point(const ScenePaths::Loop& loop, double phase) noexcept {
    const double x = 256 * phase;
    const unsigned i = unsigned(x);
    auto a = loop[i & 255], b = loop[(i+1) & 255];
    return {(a.pan + (b.pan - a.pan) * (x-i)) / 16384. - 1,
            (a.level + (b.level - a.level) * (x-i)) / 32768.};
  }
 public:
  ~ScenePlayer() { delete image_; }
  auto& exchange() noexcept { return exchange_; }
  std::uint64_t revision() const noexcept { return revision_.load(std::memory_order_acquire); }
  unsigned mask() const noexcept { return publishedMask_.load(std::memory_order_acquire); }
  void prepare(bool preserve) noexcept {
    exchange_.collectGarbage();
    if (!preserve) {
      clock_ = {};
      hot_ = attacked_ = false;
      finishing_ = changed_ = used_ = 0;
      moving_ = image_ ? image_->paths.mask : 0;
      for (auto& a : axes_) a = {};
      revision_.store(0, std::memory_order_release);
      publishedMask_.store(0, std::memory_order_release);
    }
  }
  template<class Host>
  void begin(const Host& h, double rate) noexcept {
    if (exchange_.hasPending() && exchange_.canRetire()) {
      if (auto* next = exchange_.acquire()) {
        for (unsigned i = 0; i < 4; ++i) {
          if (!image_ ? next->paths.has(i) : image_->paths.loops[i] != next->paths.loops[i])
            changed_ |= 1u << i;
        }
        if (image_) exchange_.retire(image_);
        image_ = next;
        moving_ |= next->paths.mask;
        if (!hot_) moving_ = next->paths.mask;
      }
    }
    if (moving_) {
      intervals_ = int(std::round(.005 * rate));
      if (clock_.begin(h, image_->paths, rate)) changed_ |= image_->paths.mask;
    }
  }
  void attack() noexcept {
    if (moving_ && !attacked_) {
      attacked_ = true;
      if (clock_.attack()) changed_ |= image_->paths.mask;
    }
  }
  void purge() noexcept {
    clock_.purge();
    hot_ = attacked_ = false;
    changed_ = 0;
    for (auto& axis : axes_) axis = {};
  }
  bool active() const noexcept { return moving_ != 0; }
  // Installer temporairement les deux bases là où finalize les lit. MATRIX
  // peut faire deux passes, mais elles voient exactement la même position.
  template<class Values>
  void install(Values& base, Values& effective) noexcept {
    const auto& p = image_->paths;
    attacked_ = false;
    used_ = moving_;
    for (unsigned i = 0; i < 4; ++i) {
      const unsigned bit = 1u << i;
      if (!(used_ & bit)) continue;
      auto& a = axes_[i];
      const auto x = size_t(pan_[i]), y = size_t(level_[i]);
      a.manual = {base[x], base[y]};
      if (changed_ & bit) {
        a.start = a.valid ? a.last : a.manual;
        a.fade = hot_ ? 0 : -1;
      }
      Pair dest = p.has(i) ? point(p.loops[i], clock_.phase()) : a.manual;
      if (a.fade >= 0 && a.fade < intervals_) {
        const double w = .5 - .5 * std::cos(3.14159265358979323846 * a.fade++ / intervals_);
        dest = {a.start.pan + w * (dest.pan - a.start.pan),
                a.start.level + w * (dest.level - a.start.level)};
      } else {
        a.fade = -1;
        if (!p.has(i)) {
          finishing_ |= bit;  // publier la base restaurée même après le dernier CLEAR
          moving_ &= ~bit;
        }
      }
      a.last = dest;
      a.valid = p.has(i) || a.fade >= 0;
      effective[x] = base[x] = dest.pan;
      effective[y] = base[y] = dest.level;
    }
    changed_ = clock_.advance() ? p.mask : 0;
    if (!moving_) clock_ = {};
  }
  template<class Values>
  void restore(Values& base) noexcept {
    for (unsigned i = 0; i < 4; ++i) if (used_ & (1u << i)) {
      base[size_t(pan_[i])] = axes_[i].manual.pan;
      base[size_t(level_[i])] = axes_[i].manual.level;
    }
    hot_ = true;
  }
  template<class T, class Values>
  void publish(T& t, const Values& effective) noexcept {
    const unsigned pending = moving_ | finishing_;
    if (!pending) return;
    for (unsigned i = 0; i < 4; ++i) if (pending & (1u << i))
      for (auto d : {size_t(pan_[i]),size_t(level_[i])})
        t.effective[d].store(static_cast<float>(effective[d]), std::memory_order_relaxed);
    finishing_ = 0;
  }
  void finish() noexcept {
    hot_ = true;
    if (image_) {
      publishedMask_.store(moving_, std::memory_order_release);
      revision_.store(image_->revision, std::memory_order_release);
    }
  }
};
}  // namespace sbd
