// SUBDESTRUCKT — R2-R (étape 6, INC-21) : brouillon de BANK LAB (voir BankDraft.h).
#include "ui/BankDraft.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace sbd::ui::bank {

namespace {
constexpr std::size_t kL = static_cast<std::size_t>(kLen);
}  // namespace

Selection Selection::block(Cell a, Cell b) {
  Selection s;
  s.kind = Kind::Shapes;
  s.t0 = std::min(a.t, b.t);
  s.t1 = std::max(a.t, b.t);
  s.c0 = std::min(a.c, b.c);
  s.c1 = std::max(a.c, b.c);
  return s;
}

Selection Selection::columns(int a, int b, int ny) {
  Selection s;
  s.kind = Kind::Columns;
  s.c0 = std::min(a, b);
  s.c1 = std::max(a, b);
  s.t0 = 0;
  s.t1 = std::max(0, ny - 1);
  return s;
}

Selection Selection::tables(int a, int b, int nx) {
  Selection s;
  s.kind = Kind::Tables;
  s.t0 = std::min(a, b);
  s.t1 = std::max(a, b);
  s.c0 = 0;
  s.c1 = std::max(0, nx - 1);
  return s;
}

Selection Selection::clampedTo(int nx, int ny) const {
  Selection s = *this;
  auto cl = [](int v, int n) { return std::clamp(v, 0, std::max(0, n - 1)); };
  s.c0 = cl(c0, nx);
  s.c1 = cl(c1, nx);
  s.t0 = cl(t0, ny);
  s.t1 = cl(t1, ny);
  if (kind == Kind::Columns) s.t0 = 0, s.t1 = std::max(0, ny - 1);
  if (kind == Kind::Tables) s.c0 = 0, s.c1 = std::max(0, nx - 1);
  return s;
}

void Draft::reset(std::shared_ptr<const WtBank> base) {
  base_ = std::move(base);
  if (base_ && static_cast<int>(base_->raw().size()) == base_->nx() * base_->ny() * kLen) {
    nx_ = base_->nx();
    ny_ = base_->ny();
    raw_ = base_->raw();
  } else {
    nx_ = ny_ = 1;
    raw_.assign(kL, 0.0f);
  }
  changes_ = 0;
  ++version_;
}

const float* Draft::baseShape(Cell x) const noexcept {
  if (!base_ || x.t < 0 || x.c < 0 || x.t >= base_->ny() || x.c >= base_->nx()) return nullptr;
  const auto& r = base_->raw();
  const std::size_t o = static_cast<std::size_t>(x.t * base_->nx() + x.c) * kL;
  return o + kL <= r.size() ? r.data() + o : nullptr;
}

bool Draft::changed(Cell x) const {
  if (!valid(x)) return false;
  if (maskVersion_ != version_) {
    mask_.assign(static_cast<std::size_t>(waves()), 0);
    for (int t = 0; t < ny_; ++t)
      for (int c = 0; c < nx_; ++c) {
        const float* b = baseShape({t, c});
        mask_[static_cast<std::size_t>(t * nx_ + c)] = (b == nullptr || std::memcmp(b, shape({t, c}), kL * sizeof(float)) != 0) ? 1 : 0;
      }
    maskVersion_ = version_;
  }
  return mask_[static_cast<std::size_t>(x.t * nx_ + x.c)] != 0;
}

void Draft::touched() {
  ++changes_;
  ++version_;
}

Result Draft::moveShape(int t, int from, int to) {
  if (t < 0 || t >= ny_ || from < 0 || from >= nx_ || to < 0 || to >= nx_) return Result::refused(Refusal::NoChange);
  if (from == to) return Result::refused(Refusal::NoChange);
  float* row = raw_.data() + static_cast<std::size_t>(t * nx_) * kL;
  if (from < to) std::rotate(row + from * kL, row + (from + 1) * kL, row + (to + 1) * kL);
  else std::rotate(row + to * kL, row + from * kL, row + (from + 1) * kL);
  touched();
  return {};
}

Result Draft::moveColumn(int from, int to) {
  if (from < 0 || from >= nx_ || to < 0 || to >= nx_ || from == to) return Result::refused(Refusal::NoChange);
  for (int t = 0; t < ny_; ++t) {
    float* row = raw_.data() + static_cast<std::size_t>(t * nx_) * kL;
    if (from < to) std::rotate(row + from * kL, row + (from + 1) * kL, row + (to + 1) * kL);
    else std::rotate(row + to * kL, row + from * kL, row + (from + 1) * kL);
  }
  touched();
  return {};
}

Result Draft::moveTable(int from, int to) {
  if (from < 0 || from >= ny_ || to < 0 || to >= ny_ || from == to) return Result::refused(Refusal::NoChange);
  const std::size_t rowLen = static_cast<std::size_t>(nx_) * kL;
  float* b = raw_.data();
  if (from < to) std::rotate(b + from * rowLen, b + (from + 1) * rowLen, b + (to + 1) * rowLen);
  else std::rotate(b + to * rowLen, b + from * rowLen, b + (from + 1) * rowLen);
  touched();
  return {};
}

Result Draft::swapShapes(Cell a, Cell b) {
  if (!valid(a) || !valid(b) || a == b) return Result::refused(Refusal::NoChange);
  std::swap_ranges(at(a), at(a) + kL, at(b));
  touched();
  return {};
}

Result Draft::copyOnto(Cell src, Cell dst) {
  if (!valid(src) || !valid(dst) || src == dst) return Result::refused(Refusal::NoChange);
  std::memcpy(at(dst), shape(src), kL * sizeof(float));
  touched();
  return {};
}

Clip Draft::copy(const Selection& s0) const {
  Clip clip;
  const Selection s = s0.clampedTo(nx_, ny_);
  clip.nt = s.numTables();
  clip.nc = s.numColumns();
  clip.data.reserve(static_cast<std::size_t>(clip.nt * clip.nc) * kL);
  for (int t = s.t0; t <= s.t1; ++t)
    for (int c = s.c0; c <= s.c1; ++c) clip.data.insert(clip.data.end(), shape({t, c}), shape({t, c}) + kL);
  return clip;
}

Result Draft::paste(const Clip& clip, Cell where) {
  if (clip.empty() || clip.data.size() != static_cast<std::size_t>(clip.nt * clip.nc) * kL) return Result::refused(Refusal::NothingCopied);
  if (!valid(where)) return Result::refused(Refusal::NoChange);
  for (int i = 0; i < clip.nt && where.t + i < ny_; ++i)
    for (int j = 0; j < clip.nc && where.c + j < nx_; ++j)
      std::memcpy(at({where.t + i, where.c + j}), clip.data.data() + static_cast<std::size_t>(i * clip.nc + j) * kL, kL * sizeof(float));
  touched();
  return {};
}

Result Draft::insert(const Selection& s0) {
  const Selection s = s0.clampedTo(nx_, ny_);
  if (tablesMode(s)) {
    const int n = s.numTables();
    if (ny_ + n > kMaxY) return Result::refused(Refusal::MaxTables);
    const std::size_t rowLen = static_cast<std::size_t>(nx_) * kL;
    std::vector<float> copyRows(raw_.begin() + static_cast<std::ptrdiff_t>(s.t0 * rowLen), raw_.begin() + static_cast<std::ptrdiff_t>((s.t1 + 1) * rowLen));
    raw_.insert(raw_.begin() + static_cast<std::ptrdiff_t>((s.t1 + 1) * rowLen), copyRows.begin(), copyRows.end());
    ny_ += n;
  } else {
    const int n = s.numColumns();
    if (nx_ + n > kMaxX) return Result::refused(Refusal::MaxColumns);
    std::vector<float> out;
    out.reserve(static_cast<std::size_t>((nx_ + n) * ny_) * kL);
    for (int t = 0; t < ny_; ++t) {
      for (int c = 0; c <= s.c1; ++c) out.insert(out.end(), shape({t, c}), shape({t, c}) + kL);
      for (int c = s.c0; c <= s.c1; ++c) out.insert(out.end(), shape({t, c}), shape({t, c}) + kL);  // copies, juste après
      for (int c = s.c1 + 1; c < nx_; ++c) out.insert(out.end(), shape({t, c}), shape({t, c}) + kL);
    }
    raw_ = std::move(out);
    nx_ += n;
  }
  touched();
  return {};
}

Result Draft::remove(const Selection& s0) {
  const Selection s = s0.clampedTo(nx_, ny_);
  if (tablesMode(s)) {
    const int n = s.numTables();
    if (ny_ - n < 1) return Result::refused(Refusal::MinTables);
    const std::size_t rowLen = static_cast<std::size_t>(nx_) * kL;
    raw_.erase(raw_.begin() + static_cast<std::ptrdiff_t>(s.t0 * rowLen), raw_.begin() + static_cast<std::ptrdiff_t>((s.t1 + 1) * rowLen));
    ny_ -= n;
  } else {
    const int n = s.numColumns();
    if (nx_ - n < 1) return Result::refused(Refusal::MinColumns);
    std::vector<float> out;
    out.reserve(static_cast<std::size_t>((nx_ - n) * ny_) * kL);
    for (int t = 0; t < ny_; ++t)
      for (int c = 0; c < nx_; ++c)
        if (c < s.c0 || c > s.c1) out.insert(out.end(), shape({t, c}), shape({t, c}) + kL);
    raw_ = std::move(out);
    nx_ -= n;
  }
  touched();
  return {};
}

Result Draft::setShape(Cell where, const std::vector<float>& samples) {
  if (!valid(where) || samples.size() != kL) return Result::refused(Refusal::BadShape);
  for (float v : samples)
    if (!std::isfinite(v)) return Result::refused(Refusal::BadShape);
  if (std::memcmp(at(where), samples.data(), kL * sizeof(float)) == 0) return Result::refused(Refusal::NoChange);
  std::memcpy(at(where), samples.data(), kL * sizeof(float));
  touched();
  return {};
}

std::vector<float> sineShape() {
  std::vector<float> s(kL);
  for (std::size_t i = 0; i < kL; ++i) s[i] = static_cast<float>(std::sin(2.0 * 3.14159265358979323846 * static_cast<double>(i) / static_cast<double>(kL)));
  return s;
}

void invertShape(std::vector<float>& s) {
  for (auto& v : s) v = -v;
}

void reverseShape(std::vector<float>& s) {
  if (s.size() < 2) return;
  std::reverse(s.begin() + 1, s.end());  // x'(0) = x(0), x'(n) = x(N - n)
}

}  // namespace sbd::ui::bank
