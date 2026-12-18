#include "Chain.h"

namespace sbd {

void ProcessingChain::configure(int location, double fs, Quality q) {
  location_ = location;
  static constexpr ParamId kFilt[3] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
  static constexpr ParamId kDst[3][2] = {{ParamId::DstWt1Type, ParamId::DstWt2Type},
                                         {ParamId::DstFm1Type, ParamId::DstFm2Type},
                                         {ParamId::DstGl1Type, ParamId::DstGl2Type}};
  pFilterBase_ = kFilt[location];
  pDstBase_ = {kDst[location][0], kDst[location][1]};
  filter_.configure(fs);
  for (int k = 0; k < 2; ++k)
    dst_[static_cast<size_t>(k)].configure(fs, 0xD5700000ULL + static_cast<std::uint64_t>(location * 2 + k), q);
}

void ProcessingChain::reset() noexcept {
  filter_.reset();
  for (auto& d : dst_) d.reset();
}

void ProcessingChain::process(double& L, double& R, const double* E, const ChainContext& c) noexcept {
  const int fb = idx(pFilterBase_);
  const bool post = E[fb + static_cast<int>(FltOff::Pos)] >= 0.5;
  FilterContext fc;
  fc.fs = c.fs;
  fc.noteHz = c.noteHz;
  fc.voiceIdle = c.voiceIdle;
  const int exc = static_cast<int>(E[fb + static_cast<int>(FltOff::Exc)] + 0.5);
  fc.excite = (exc == 1 && c.noteOnEdge) || (exc == 2 && c.manualExcite);
  DestructionContext dc;
  dc.fs = c.fs;
  dc.voiceIdle = c.voiceIdle;
  dc.quality = c.quality;
  auto* frame = c.observedChain == location_ ? c.observation : nullptr;
  if (frame) {
    frame->values[0] = L;
    frame->values[1] = R;
  }
  if (!post) filter_.process(L, R, E, fb, fc);
  if (frame && !post) {
    frame->values[2] = L;
    frame->values[3] = R;
  }
  dst_[0].process(L, R, E, idx(pDstBase_[0]), dc);
  if (frame) {
    frame->values[post ? 2 : 4] = L;
    frame->values[post ? 3 : 5] = R;
  }
  dst_[1].process(L, R, E, idx(pDstBase_[1]), dc);
  if (frame && post) {
    frame->values[4] = L;
    frame->values[5] = R;
  }
  if (post) filter_.process(L, R, E, fb, fc);
  if (frame) {
    frame->values[6] = L;
    frame->values[7] = R;
    auto& layout = frame->layout;
    layout.post = post;
    layout.type = {static_cast<std::uint8_t>(filter_.activeType()), static_cast<std::uint8_t>(dst_[0].activeType()),
                   static_cast<std::uint8_t>(dst_[1].activeType())};
    const auto first = static_cast<std::uint16_t>(dst_[0].latency());
    const auto total = static_cast<std::uint16_t>(first + dst_[1].latency());
    layout.delay = post ? std::array<std::uint16_t, 4>{0, first, total, total}
                        : std::array<std::uint16_t, 4>{0, 0, first, total};
  }
}

int ProcessingChain::latency() const noexcept { return dst_[0].latency() + dst_[1].latency(); }

int ProcessingChain::latencyFor(int location, const ParamValues& p, double, Quality q) noexcept {
  static constexpr ParamId kDst[3][2] = {{ParamId::DstWt1Type, ParamId::DstWt2Type},
                                         {ParamId::DstFm1Type, ParamId::DstFm2Type},
                                         {ParamId::DstGl1Type, ParamId::DstGl2Type}};
  int lat = 0;
  for (int k = 0; k < 2; ++k) {
    const int base = idx(kDst[location][k]);
    lat += DestructionSlot::latencyFor(static_cast<int>(p.v[static_cast<size_t>(base)] + 0.5f),
                                       static_cast<int>(p.v[static_cast<size_t>(base + static_cast<int>(DstOff::S2Fft))] + 0.5f), q);
  }
  return lat;
}

bool ProcessingChain::autonomousActive() const noexcept {
  return filter_.selfOscillating() || dst_[0].frozen() || dst_[1].frozen();
}

void ProcessingChain::tailGuardPurge() noexcept { reset(); }

}  // namespace sbd
