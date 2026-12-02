#include "PerfScreens.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <vector>

#include "DesignTokens.h"
#include "DisplayPrefs.h"
#include "core/WtAssets.h"

namespace sbd::ui {

namespace {
constexpr double kTwoPi = 6.283185307179586476925;
constexpr int kL = WtBank::kLength;

// table d'un cycle : cos et sin de 2 pi n / 2048
const std::array<float, kL>& cosTable() {
  static const std::array<float, kL> t = [] {
    std::array<float, kL> a{};
    for (int n = 0; n < kL; ++n) a[static_cast<size_t>(n)] = static_cast<float>(std::cos(kTwoPi * n / kL));
    return a;
  }();
  return t;
}
const std::array<float, kL>& sinTable() {
  static const std::array<float, kL> t = [] {
    std::array<float, kL> a{};
    for (int n = 0; n < kL; ++n) a[static_cast<size_t>(n)] = static_cast<float>(std::sin(kTwoPi * n / kL));
    return a;
  }();
  return t;
}

// position sur un axe : même règle que le moteur (Engine::spectralUpdate)
void axis(double v, int n, int bound, int& i0, int& i1, double& f) {
  if (n == 1) {
    i0 = i1 = 0;
    f = 0.0;
    return;
  }
  double p;
  if (bound == 1) {
    p = (v - std::floor(v)) * n;
    i0 = std::min(static_cast<int>(p), n - 1);
    i1 = (i0 + 1) % n;
  } else {
    if (bound == 2) {
      const double u = std::fmod(std::fabs(v), 2.0);
      v = u <= 1.0 ? u : 2.0 - u;
    }
    p = std::clamp(v, 0.0, 1.0) * (n - 1);
    i0 = std::min(static_cast<int>(p), n - 1);
    i1 = std::min(i0 + 1, n - 1);
  }
  f = p - i0;
}
}  // namespace

float PrismModel::harmonic(int h, int p) const noexcept {
  if (h < 1 || h > kHarmonics) return 0.0f;
  const int n = (h * p * kStep) % kL;
  const float ph = phase[static_cast<size_t>(h - 1)];
  return mag[static_cast<size_t>(h - 1)] * (cosTable()[static_cast<size_t>(n)] * std::cos(ph) - sinTable()[static_cast<size_t>(n)] * std::sin(ph));
}

PrismModel buildPrism(const WtBank& B, float x, float y, int xBound, int yBound, int xMorph, int yMorph) {
  PrismModel m;
  m.nx = B.nx();
  m.ny = B.ny();
  int x0, x1, y0, y1;
  double fx, fy;
  axis(x, m.nx, xBound, x0, x1, fx);
  axis(y, m.ny, yBound, y0, y1, fy);
  if (xMorph == 1) fx = fx >= 0.5 ? 1.0 : 0.0;  // Stepped, par axe
  if (yMorph == 1) fy = fy >= 0.5 ? 1.0 : 0.0;
  const int wv[4] = {y0 * m.nx + x0, y0 * m.nx + x1, y1 * m.nx + x0, y1 * m.nx + x1};
  const double wt[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
  int dom = 0;
  for (int k = 1; k < 4; ++k)
    if (wt[k] > wt[dom]) dom = k;
  for (int k = 0; k < 4; ++k) m.waves[k] = wv[k], m.weights[k] = static_cast<float>(wt[k]);
  m.exact = wt[dom] >= 1.0 - 1e-4;  // à 1e-4 près : une position publiée en simple précision ne tombe pas au bit près sur une forme
  m.spectral = (xMorph == 2 || yMorph == 2) && B.numWaves() > 1 && !m.exact;
  // harmonique h à la position : combinaison du moteur (linéaire complexe ; Spectral : amplitudes interpolées, phase par
  // moyenne circulaire pondérée, repli sur la forme dominante)
  const auto coef = [&](int h) {
    double mm = 0.0, re = 0.0, im = 0.0;
    for (int k = 0; k < 4; ++k) {
      if (wt[k] <= 0.0) continue;
      const double mk = B.specMag(wv[k])[h - 1], pk = B.specPhase(wv[k])[h - 1];
      mm += wt[k] * mk;
      re += wt[k] * mk * std::cos(pk);
      im += wt[k] * mk * std::sin(pk);
    }
    if (m.spectral) {
      const double ph = (re * re + im * im) > 1e-18 * (mm * mm + 1e-300) ? std::atan2(im, re) : B.specPhase(wv[dom])[h - 1];
      return std::polar(mm, ph);
    }
    return std::complex<double>(re, im);
  };
  for (int h = 1; h <= PrismModel::kHarmonics; ++h) {
    const auto c = coef(h);
    m.mag[static_cast<size_t>(h - 1)] = static_cast<float>(std::abs(c));
    m.phase[static_cast<size_t>(h - 1)] = static_cast<float>(std::arg(c));
  }
  // la forme : échantillons stockés combinés (fondu Linear ou Stepped, ou position exacte) ; en fondu Spectral entre deux
  // formes, somme des 1024 harmoniques combinées (la forme que le moteur resynthétise, pleine bande)
  const int distinct = kL / PrismModel::kStep;  // 128 points par cycle
  std::array<float, kL / PrismModel::kStep> cycle{};
  if (!m.spectral) {
    for (int q = 0; q < distinct; ++q) {
      double v = 0.0;
      for (int k = 0; k < 4; ++k)
        if (wt[k] > 0.0) v += wt[k] * B.sample(wv[k], 0, q * PrismModel::kStep);
      cycle[static_cast<size_t>(q)] = static_cast<float>(v);
    }
  } else {
    std::vector<double> acc(static_cast<size_t>(distinct), 0.0);
    for (int h = 1; h <= WtBank::kHarmonics; ++h) {
      const auto c = coef(h);
      const float re = static_cast<float>(c.real()), im = static_cast<float>(c.imag());
      if (re == 0.0f && im == 0.0f) continue;
      for (int q = 0; q < distinct; ++q) {
        const auto n = static_cast<size_t>((h * q * PrismModel::kStep) % kL);
        acc[static_cast<size_t>(q)] += re * cosTable()[n] - im * sinTable()[n];
      }
    }
    for (int q = 0; q < distinct; ++q) cycle[static_cast<size_t>(q)] = static_cast<float>(acc[static_cast<size_t>(q)]);
  }
  float peak = 1.0f;
  for (int p = 0; p < PrismModel::kPoints; ++p) {
    m.front[static_cast<size_t>(p)] = cycle[static_cast<size_t>(p % distinct)];
    peak = std::max(peak, std::abs(m.front[static_cast<size_t>(p)]));
  }
  for (float a : m.mag) peak = std::max(peak, a);
  m.peak = peak;
  return m;
}

// ================================================================ écran
PrismScreen::PrismScreen(SubdestrucktProcessor& p) : proc_(p) {
  setTooltip(juce::String::fromUTF8("Prism: the wave at the played position and its first 16 harmonics, as stored in the bank. Front: the waveform. "
                                    "Side: the spectrum. Drag sideways to rotate, double-click for the front view. WT Z is not shown."));
  setMouseCursor(juce::MouseCursor::LeftRightResizeCursor);
  setTitle("Wavetable prism");
}

juce::Rectangle<float> PrismScreen::plotBox() const { return sbd::r2::hudMountContent(getLocalBounds()).reduced(6.0f, 4.0f); }

juce::String PrismScreen::sourceText() const {
  return "bank " + juce::String(model_.nx) + "x" + juce::String(model_.ny) + "  stored harmonics 1-" + juce::String(PrismModel::kHarmonics) +
         (eff_ ? "  played position" : "  set position") + (model_.spectral ? "  spectral morph" : "") + "  drag: rotate";
}

void PrismScreen::refresh() {
  if (!isVisible()) return;
  const bool eff = DisplayPrefs::reactive();
  auto& t = proc_.telemetry();
  const float x = eff ? t.wtX.load() : proc_.parameters().base(idx(ParamId::WtX));
  const float y = eff ? t.wtY.load() : proc_.parameters().base(idx(ParamId::WtY));
  const auto pv = proc_.parameters().values();
  const int xb = pv.choice(ParamId::WtXBound), yb = pv.choice(ParamId::WtYBound), xm = pv.choice(ParamId::WtXMorph), ym = pv.choice(ParamId::WtYMorph);
  const int modes = xb + 4 * yb + 16 * xm + 64 * ym;
  const auto bank = resolveBank(proc_.currentBank());
  if (bank == nullptr) return;
  // repeint seulement si la banque, la position ou les modes changent (l'angle repeint depuis la souris)
  if (fresh_ && bank.get() == bank_ && std::abs(x - x_) < 5e-4f && std::abs(y - y_) < 5e-4f && modes == modes_ && eff == eff_) return;
  fresh_ = true;
  bank_ = bank.get();
  x_ = x, y_ = y, modes_ = modes, eff_ = eff;
  model_ = buildPrism(*bank, x, y, xb, yb, xm, ym);
  ++repaints_;
  repaint();
}

void PrismScreen::setAngle(float degrees) {
  const float a = juce::jlimit(-90.0f, 90.0f, degrees);
  if (a == angle_) return;
  angle_ = a;
  ++repaints_;
  repaint();
}
void PrismScreen::mouseDown(const juce::MouseEvent&) { startAngle_ = angle_; }
void PrismScreen::mouseDrag(const juce::MouseEvent& e) { setAngle(startAngle_ + static_cast<float>(e.getDistanceFromDragStartX()) * 0.6f); }
void PrismScreen::mouseDoubleClick(const juce::MouseEvent&) { setAngle(0.0f); }

juce::Point<float> PrismScreen::project(int p, float depth, float v) const {
  const auto a = plotBox();
  const float W = a.getWidth(), half = 0.33f * W;
  const float total = 0.56f * W, dz = total / (static_cast<float>(PrismModel::kHarmonics) + 0.6f);
  const float z = depth <= 0.0f ? 0.0f : (depth + 0.6f) * dz;  // la forme devant, puis un vide, puis les harmoniques
  const float th = juce::degreesToRadians(angle_);
  const float t = -half + 2.0f * half * static_cast<float>(p) / static_cast<float>(PrismModel::kPoints - 1);
  const float hs = a.getHeight() * 0.5f * 0.92f;
  return {a.getCentreX() + t * std::cos(th) + (z - total * 0.5f) * std::sin(th), a.getCentreY() - hs * v / model_.peak};
}

void PrismScreen::paint(juce::Graphics& g) {
  sbd::r2::HudMount mt;
  mt.domain = sbd::r2::Domain::Wt;
  mt.title = juce::String::fromUTF8("WAVE  \xe2\x80\xba  HARMONICS");
  mt.source = sourceText();
  mt.natures = {eff_ ? sbd::r2::HudNature::Eff : sbd::r2::HudNature::Base};
  sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  if (!fresh_) return;
  const auto a = plotBox();
  g.saveState();
  g.reduceClipRegion(a.toNearestInt());
  const int last = PrismModel::kPoints - 1;
  // ligne de base de la forme, et axe de la profondeur (de l'harmonique 1 à la 16)
  g.setColour(tok::glassEdge);
  g.drawLine(juce::Line<float>(project(0, 0.0f, 0.0f), project(last, 0.0f, 0.0f)), 1.0f);
  g.setColour(tok::glassEdge.withAlpha(0.6f));
  g.drawLine(juce::Line<float>(project(last / 2, 1.0f, 0.0f), project(last / 2, static_cast<float>(PrismModel::kHarmonics), 0.0f)), 1.0f);
  // harmoniques, de la plus lointaine à la plus proche : de vraies sinusoïdes, à l'amplitude et à la phase stockées
  // couleur : une déclinaison du vert WT (décision du propriétaire du 2026-12-02) : clair pour la première harmonique,
  // plus profond et un peu plus bleu vers la seizième ; l'orange reste la couleur du moteur FM
  const float hue = tok::wt.getHue();
  for (int h = PrismModel::kHarmonics; h >= 1; --h) {
    if (model_.mag[static_cast<size_t>(h - 1)] < 1e-4f * model_.peak) continue;  // harmonique absente : rien à tracer
    juce::Path path;
    for (int p = 0; p <= last; ++p) {
      const auto q = project(p, static_cast<float>(h), model_.harmonic(h, p));
      p == 0 ? path.startNewSubPath(q) : path.lineTo(q);
    }
    const float near = 1.0f - static_cast<float>(h - 1) / static_cast<float>(PrismModel::kHarmonics - 1);
    g.setColour(juce::Colour::fromHSV(hue + 0.045f * (1.0f - near), 0.26f + 0.46f * (1.0f - near), 0.98f - 0.32f * (1.0f - near), 0.55f + 0.37f * near));
    g.strokePath(path, juce::PathStrokeType(1.3f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  }
  // la forme, devant
  juce::Path front;
  for (int p = 0; p <= last; ++p) {
    const auto q = project(p, 0.0f, model_.front[static_cast<size_t>(p)]);
    p == 0 ? front.startNewSubPath(q) : front.lineTo(q);
  }
  g.setColour(tok::wt);
  g.strokePath(front, juce::PathStrokeType(2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  g.restoreState();
}

}  // namespace sbd::ui
