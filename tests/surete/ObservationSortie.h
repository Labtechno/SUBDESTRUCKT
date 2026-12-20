#pragma once

// Only linked by the two private observation drivers. Ownership stays in
// render(), and the audio callback can only deposit a copy of the input.
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace sbd_observation {
class Take {
 public:
  explicit Take(int frames) : words_(2 * std::size_t(frames)) {
    if (active_) throw std::runtime_error("nested observation");
    active_ = this;
  }
  Take(const Take&) = delete;
  ~Take() { active_ = nullptr; }

  void expect(int offset, int size) {
    if (bad_ || expected_ || offset != end_ || size <= 0 ||
        std::size_t(offset + size) > words_.size() / 2)
      throw std::runtime_error("invalid observation block");
    expected_ = size;
  }

  static void copy(const float* left, const float* right, int frames) noexcept {
    auto* take = active_;
    if (!take) return;
    if (take->expected_ != frames || frames <= 0) {
      take->bad_ = true;
      return;
    }
    auto* dst = take->words_.data() + 2 * take->end_;
    for (int i = 0; i < frames; ++i) {
      std::memcpy(dst++, left + i, sizeof(float));
      std::memcpy(dst++, right + i, sizeof(float));
    }
    take->end_ += frames;
    take->expected_ = 0;
  }

  void complete() const {
    if (bad_ || expected_) throw std::runtime_error("missing or duplicate observation");
  }

  void write(const std::filesystem::path& audio, int latency) const {
    static_assert(sizeof(float) == sizeof(std::uint32_t));
    complete();
    if (std::size_t(end_) * 2 != words_.size()) throw std::runtime_error("short observation");
    auto dir = audio.parent_path();
    dir += ".before";
    std::filesystem::create_directories(dir);
    std::ofstream out(dir / audio.filename(), std::ios::binary);
    out.exceptions(std::ios::badbit | std::ios::failbit);
    const auto header = static_cast<std::uint32_t>(latency);
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    out.write(reinterpret_cast<const char*>(words_.data()), std::streamsize(4 * words_.size()));
    out.close();
  }

 private:
  inline static thread_local Take* active_ = nullptr;
  std::vector<std::uint32_t> words_;
  int expected_ = 0, end_ = 0;
  bool bad_ = false;
};

// Fail closed even when a broken collector would silently accept short or
// duplicated blocks, including the last one in a render.
inline void negativeTests() {
  const float sample = 0;
  for (int n : {0, 2}) {
    Take take(1);
    take.expect(0, 1);
    for (int i = 0; i < n; ++i) Take::copy(&sample, &sample, 1);
    try { take.complete(); }
    catch (const std::runtime_error&) { continue; }
    throw std::runtime_error("observation negative control failed");
  }
}
}  // namespace sbd_observation
