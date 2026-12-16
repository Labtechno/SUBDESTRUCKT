// T2-MOD-01. Deux moteurs en parallèle, mêmes liaisons et polarités opposées.
// Le calcul témoin ne lit ni le masque du moteur ni ses accumulateurs.
#include "TestKit.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

namespace {
using namespace sbd;

void identifiers() {
  const char* names[] = {"none", "velocity", "note", "bend", "modwheel", "breath", "expression", "pressure",
                         "sustain", "env.amp", "env.wt", "env.fm", "env.aux1", "env.aux2",
                         "lfo1", "lfo2", "lfo3", "lfo4", "rnd.hold", "rnd.smooth", "chaos",
                         "macro1", "macro2", "macro3", "macro4", "fol1", "fol2", "fol3",
                         "y2.wt1", "y2.wt2", "y2.fm1", "y2.fm2", "y2.gl1", "y2.gl2",
                         "tensor.a", "tensor.b", "tensor.c", "tensor.d"};
  static_assert(std::size(names) == kNumModSources);
  for (int i = 0; i < kNumModSources; ++i) {
    auto source = static_cast<ModSource>(i);
    auto decoded = ModSource::None;
    TK_CHECK(std::string(modSourceName(source)) == names[i]);
    TK_CHECK(modSourceFromName(names[i], decoded) && decoded == source);
    if (i < 34) {
      TK_CHECK(!isTensorSource(source) && modSourceBipolar(source, 15) == modSourceBipolar(source));
    } else {
      TK_CHECK(tensorCurveIndex(source) == i - 34 && modSourceAudioStage(source) == -1);
      TK_CHECK(std::string(modSourceLabel(source)) == std::string("TENSOR ") + char('A' + i - 34));
      for (unsigned mask = 0; mask < 16; ++mask)
        TK_CHECK(modSourceBipolar(source, mask) == bool(mask & (1u << (i - 34))));
    }
  }
}

void limits() {
  ModMatrixState m;
  ModRoute r;
  r.rate = ModRate::Audio;
  r.dest = ParamId::WtX;
  r.source = ModSource::TensorA;
  r.via = ModSource::TensorC;
  for (int n = 0; n < 64; ++n) {
    r.depth = float(n + 1) / 64;
    TK_CHECK(modAdd(m, r).ok);
  }
  const auto full = m;
  TK_CHECK(!modAdd(m, r).ok && m == full);
  const auto c = compileModMatrix(m);
  TK_CHECK(c->numRoutes == 16);
  for (int i = 0; i < 64; ++i)
    TK_CHECK(c->status[i] == static_cast<int>(i < 16 ? ModInactive::Active : ModInactive::AudioRateBudget));
  m = {};
  r.source = ModSource::Macro1;
  r.dest = ParamId::Macro2;
  r.rate = ModRate::Control;
  TK_CHECK(modAdd(m, r).ok);
  const auto before = m;
  r.source = ModSource::TensorD;
  r.via = ModSource::Macro2;
  r.dest = ParamId::Macro1;
  TK_CHECK(!modAdd(m, r).ok && m == before);
}

struct Instance {
  Engine engine;
  tensor::Sequencer native{48000};
  tensor::Output out;
  int frame = 0;
  unsigned mask;
  double value = 0, slope = 0, filtered = 0, worst = 0;

  explicit Instance(bool opposite) : mask(opposite ? 3u : 12u) {
    t2::curves(native, opposite);
    TensorTestAccess::bridge(engine).initial = native;
    auto on = sbd::ParamValues::defaults();
    on[sbd::ParamId::TensorEnabled] = 1;
    engine.setParameters(on);
    TK_CHECK(engine.prepare(48000, 256));
  }

  void change(const ModRoute& r) {
    ModMatrixState m;
    m.nextId = static_cast<std::uint32_t>(frame + 1);
    TK_CHECK(modAdd(m, r).ok);
    auto c = compileModMatrix(m);
    TK_CHECK(c->usesTensor && c->numRoutes == 1);
    c->serial = m.routes.front().id;
    engine.modExchange().collectGarbage();
    engine.modExchange().publish(std::move(c));
    value = slope = filtered = 0;
  }

  void tick(const ModRoute& r, int src, int via, bool muted) {
    const auto bi = [&](int i) { return (mask & (1u << i)) != 0; };
    TransportInfo t;
    t.valid = t.playing = t.hasPpq = t.hasBpm = true;
    t.ppq = frame / 24000.0;
    engine.setTransport(t);
    if (frame % 64 == 0) {
      tensor::Transport transport;
      transport.hostPattern = transport.playing = true;
      transport.position = t.ppq * tensor::quarter;
      transport.barStart = std::floor(t.ppq / 4) * 4 * tensor::quarter;
      out = native.render(transport, false, false);
      TensorTestAccess::bridge(engine).switches[via] = !muted;
      if (muted) out.curves[via] = 0;
    }
    float l, right;
    engine.process(&l, &right, 1, nullptr, 0);
    TK_CHECK(engine.telemetry().tensorBipolarMask.load() == mask);
    for (int k = 0; k < 4; ++k)
      TK_CHECK(engine.telemetry().sources[34 + k].load() == static_cast<float>(out.curves[k]));
    double x = out.curves[src];
    if (r.invert) x = bi(src) ? -x : 1 - x;
    if (r.polarity == ModPolarity::Free) x += r.offset;
    const double factor = bi(via) ? (out.curves[via] + 1) / 2 : out.curves[via];
    const double target = x * r.depth * (1.0 + r.viaAmount * (factor - 1));
    if (r.rate == ModRate::Audio) value = target;
    else {
      if (frame % 48 == 0) slope = (target - value) / 48;
      value += slope;
    }
    if (r.smoothMs > 0) filtered += (value - filtered) * (1 - std::exp(-1.0 / (48 * r.smoothMs)));
    else filtered = value;
    const double error = std::abs(engine.testEffective(ParamId::WtX) - filtered);
    if (!TK_CHECK(error <= 1e-6) && worst <= 1e-6)
      tk::info("T2-MOD-01 frame %d, masque %u, attendu %.12g, obtenu %.12g", frame, mask, filtered,
               engine.testEffective(ParamId::WtX));
    worst = std::max(worst, error);
    ++frame;
  }
};
}  // namespace

void test_tensor_mod() {
  const int before = tk::state().failures;
  identifiers();
  limits();
  auto a = std::make_unique<Instance>(false);
  auto b = std::make_unique<Instance>(true);
  for (int i = 0; i < 4; ++i)
    for (auto rate : {ModRate::Control, ModRate::Audio})
      for (auto polarity : {ModPolarity::Centered, ModPolarity::Free})
        for (bool invert : {false, true})
          for (float part : {0.0f, 0.25f, 1.0f})
            for (float smooth : {0.0f, 1.5f}) {
              const int j = (i + 1) % 4;
              ModRoute r;
              r.source = static_cast<ModSource>(34 + i);
              r.via = static_cast<ModSource>(34 + j);
              r.depth = 0.25f;
              r.dest = ParamId::WtX;
              r.rate = rate;
              r.polarity = polarity;
              r.offset = 0.125f;
              r.invert = invert;
              r.viaAmount = part;
              r.smoothMs = smooth;
              a->change(r);
              b->change(r);
              for (int k = 0; k < 192; ++k) {
                a->tick(r, i, j, k == 64);
                b->tick(r, i, j, false);
              }
            }
  tk::result("T2-MOD-01", tk::state().failures == before,
             "37 sources, deux masques, 64/16, cycle, %d points, écart maximal %.12g",
             a->frame + b->frame, std::max(a->worst, b->worst));
}
