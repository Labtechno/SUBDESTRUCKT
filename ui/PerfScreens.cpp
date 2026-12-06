#include "ui/day/DayStyle.h"
#include "PerfScreens.h"

#include <algorithm>
#include <cmath>
#include <complex>
#include <map>
#include <set>
#include <vector>

#include "DesignTokens.h"
#include "r2/R2Style.h"
#include "DisplayPrefs.h"
#include "core/WtAssets.h"
#include "Components.h"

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
  setTooltip(juce::String::fromUTF8("Prism: the wave at the played position and its first 16 harmonics, as stored in the bank, in 3D. Drag to rotate, "
                                    "mouse wheel to zoom, double-click for the front view. WT Z is not shown."));
  setMouseCursor(juce::MouseCursor::DraggingHandCursor);
  setTitle("Wavetable prism");
}

juce::Rectangle<float> PrismScreen::plotBox() const { return sbd::r2::hudMountContent(getLocalBounds()).reduced(6.0f, 4.0f); }

juce::String PrismScreen::sourceText() const {
  return "bank " + juce::String(model_.nx) + "x" + juce::String(model_.ny) + "  harmonics 1-" + juce::String(PrismModel::kHarmonics) +
         (eff_ ? "  played position" : "  set position") + (model_.spectral ? "  spectral morph" : "") +
         juce::String::fromUTF8("  drag: rotate \xc2\xb7 wheel: zoom \xc2\xb7 double-click: front");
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
  // repeint seulement si la banque, la position ou les modes changent (la caméra repeint depuis la souris)
  if (fresh_ && bank.get() == bank_ && std::abs(x - x_) < 5e-4f && std::abs(y - y_) < 5e-4f && modes == modes_ && eff == eff_) return;
  fresh_ = true;
  bank_ = bank.get();
  x_ = x, y_ = y, modes_ = modes, eff_ = eff;
  model_ = buildPrism(*bank, x, y, xb, yb, xm, ym);
  ++repaints_;
  repaint();
}

void PrismScreen::setView(float yaw, float pitch, float dist) {
  const float a = juce::jlimit(-kMaxYaw, kMaxYaw, yaw), b = juce::jlimit(0.0f, kMaxPitch, pitch), d = juce::jlimit(kMinDist, kMaxDist, dist);
  if (a == angle_ && b == pitch_ && d == dist_) return;
  angle_ = a, pitch_ = b, dist_ = d;
  ++repaints_;
  repaint();
}
void PrismScreen::mouseDown(const juce::MouseEvent&) {
  startAngle_ = angle_;
  startPitch_ = pitch_;
}
void PrismScreen::mouseDrag(const juce::MouseEvent& e) {
  setView(startAngle_ + static_cast<float>(e.getDistanceFromDragStartX()) * 0.6f, startPitch_ - static_cast<float>(e.getDistanceFromDragStartY()) * 0.4f, dist_);
}
void PrismScreen::mouseDoubleClick(const juce::MouseEvent&) { setView(0.0f, 0.0f, kDefaultDist); }
void PrismScreen::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& w) {
  // molette vers soi (deltaY < 0) : la scène s'éloigne ; vers l'écran : elle s'approche
  const float dy = w.isReversed ? -w.deltaY : w.deltaY;
  if (dy != 0.0f) setView(angle_, pitch_, dist_ * std::exp(-dy * 0.8f));
}

juce::Point<float> PrismScreen::project3(float x, float y, float z, float* depth) const {
  const auto a = plotBox();
  // repère de la scène : largeur 2,4, hauteur 0,92, profondeur 1,9 (proportions de la maquette n° 2)
  float X = (x - 0.5f) * 2.4f, Y = y * 0.46f, Z = (z - 0.45f) * 1.9f;
  const float yaw = juce::degreesToRadians(angle_), pit = juce::degreesToRadians(pitch_);
  const float cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pit), sp = std::sin(pit);
  const float x1 = X * cy - Z * sy, z1 = X * sy + Z * cy;
  const float y2 = Y * cp - z1 * sp, z2 = Y * sp + z1 * cp + dist_;
  if (depth != nullptr) *depth = z2;
  const float f = 2.4f / std::max(0.2f, z2);
  const float scale = std::min(a.getWidth() * 0.70f, a.getHeight() * 1.45f);  // la scène remplit l'écran à la vue par défaut
  return {a.getCentreX() + x1 * f * scale, a.getCentreY() + 0.06f * a.getHeight() - y2 * f * scale};
}

juce::Point<float> PrismScreen::project(int p, float depth, float v) const {
  const float x = static_cast<float>(p) / static_cast<float>(PrismModel::kPoints - 1);
  const float z = depth <= 0.0f ? 0.0f : 0.06f + depth / static_cast<float>(PrismModel::kHarmonics) * 0.95f;
  return project3(x, model_.peak > 0.0f ? v / model_.peak : 0.0f, z);
}

void PrismScreen::paint(juce::Graphics& g) {
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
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
  const float floorY = -1.05f;
  const juce::Colour grid = (mt.day ? juce::Colour(0xff718997) : tok::glassEdge);
  // sol quadrillé en perspective (plan y = -1,05) : lignes plus marquées tous les quarts
  for (int i = 0; i <= 20; ++i) {
    const float u = static_cast<float>(i) / 20.0f;
    g.setColour(grid.withAlpha(i % 5 == 0 ? 0.55f : 0.28f));
    g.drawLine(juce::Line<float>(project3(u, floorY, 0.0f), project3(u, floorY, 1.05f)), 1.0f);
  }
  for (int j = 0; j <= 16; ++j) {
    const float v = static_cast<float>(j) / 16.0f * 1.05f;
    g.setColour(grid.withAlpha(j % 4 == 0 ? 0.55f : 0.28f));
    g.drawLine(juce::Line<float>(project3(0.0f, floorY, v), project3(1.0f, floorY, v)), 1.0f);
  }
  // harmoniques, de la plus lointaine à la plus proche : de vraies sinusoïdes, à l'amplitude et à la phase stockées ;
  // tubes ombrés (ombre, corps, reflet) qui pâlissent avec la profondeur ; ombre portée sur le sol
  const float hue = (mt.day ? day::cyan : tok::wt).getHue();
  for (int h = PrismModel::kHarmonics; h >= 1; --h) {
    if (model_.mag[static_cast<size_t>(h - 1)] < 1e-4f * model_.peak) continue;  // harmonique absente : rien à tracer
    juce::Path path, shadow;
    for (int p = 0; p <= last; ++p) {
      const auto q = project(p, static_cast<float>(h), model_.harmonic(h, p));
      p == 0 ? path.startNewSubPath(q) : path.lineTo(q);
      const auto f = project3(static_cast<float>(p) / static_cast<float>(last), floorY, 0.06f + static_cast<float>(h) / PrismModel::kHarmonics * 0.95f);
      p == 0 ? shadow.startNewSubPath(f) : shadow.lineTo(f);
    }
    const float near = 1.0f - static_cast<float>(h - 1) / static_cast<float>(PrismModel::kHarmonics - 1);
    const juce::Colour body = juce::Colour::fromHSV(hue + 0.045f * (1.0f - near), 0.30f + 0.42f * (1.0f - near), 0.98f - 0.40f * (1.0f - near), 1.0f);
    const float w = 1.1f + 1.9f * near;
    g.setColour((mt.day ? day::cyan : tok::wt).withAlpha(0.10f + 0.12f * near));
    g.strokePath(shadow, juce::PathStrokeType(1.0f));
    g.setColour(juce::Colours::black.withAlpha(0.55f));
    g.strokePath(path, juce::PathStrokeType(w + 1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(body.withAlpha(0.45f + 0.50f * near));
    g.strokePath(path, juce::PathStrokeType(w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(juce::Colours::white.withAlpha(0.10f + 0.30f * near));
    g.strokePath(path, juce::PathStrokeType(std::max(0.6f, 0.3f * w), juce::PathStrokeType::curved), juce::AffineTransform::translation(0.0f, -0.3f * w));
  }
  // plan de la position jouée (X), qui traverse les couches
  {
    const float px = juce::jlimit(0.0f, 1.0f, x_);
    juce::Path plane;
    plane.startNewSubPath(project3(px, floorY, -0.05f));
    plane.lineTo(project3(px, 1.10f, -0.05f));
    plane.lineTo(project3(px, 1.10f, 1.05f));
    plane.lineTo(project3(px, floorY, 1.05f));
    plane.closeSubPath();
    g.setColour((mt.day ? day::cyan : tok::wt).withAlpha(0.10f));
    g.fillPath(plane);
    g.setColour((mt.day ? day::cyan : tok::wt).brighter(0.4f).withAlpha(0.45f));
    g.strokePath(plane, juce::PathStrokeType(1.0f));
    g.setFont(uiFont(10.0f, true));
    g.setColour((mt.day ? day::cyan : tok::wt).brighter(0.5f).withAlpha(0.9f));
    const auto tag = project3(px, 1.10f, -0.05f);
    g.drawText("X " + juce::String(px, 2), juce::Rectangle<float>(tag.x + 4.0f, tag.y - 6.0f, 60.0f, 14.0f), juce::Justification::centredLeft, false);
  }
  // la forme, devant : lumineuse (halo, corps, reflet)
  juce::Path front;
  for (int p = 0; p <= last; ++p) {
    const auto q = project(p, 0.0f, model_.front[static_cast<size_t>(p)]);
    p == 0 ? front.startNewSubPath(q) : front.lineTo(q);
  }
  g.setColour((mt.day ? day::cyan : tok::wt).withAlpha(0.16f));
  g.strokePath(front, juce::PathStrokeType(9.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  g.setColour((mt.day ? day::cyan : tok::wt).withAlpha(0.28f));
  g.strokePath(front, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  g.setColour((mt.day ? day::cyan : tok::wt).brighter(0.35f));
  g.strokePath(front, juce::PathStrokeType(2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  // numéros de couches (1, 4, 8, 16) à gauche, repère d'axes en bas à gauche
  g.setFont(uiFont(9.0f));
  for (int h : {1, 4, 8, 16}) {
    const auto q = project3(-0.02f, 0.0f, 0.06f + static_cast<float>(h) / PrismModel::kHarmonics * 0.95f);
    g.setColour((mt.day ? day::ceramic : tok::textDim).withAlpha(0.85f));
    g.drawText("H" + juce::String(h), juce::Rectangle<float>(q.x - 30.0f, q.y - 6.0f, 27.0f, 12.0f), juce::Justification::centredRight, false);
  }
  {
    const juce::Point<float> o(a.getX() + 16.0f, a.getBottom() - 14.0f);
    const auto axis = [&](juce::Point<float> d, juce::Colour c, const char* t) {
      g.setColour(c);
      g.drawLine(juce::Line<float>(o, o + d), 1.6f);
      g.drawText(t, juce::Rectangle<float>(o.x + d.x * 1.3f - 5.0f, o.y + d.y * 1.3f - 5.0f, 10.0f, 10.0f), juce::Justification::centred, false);
    };
    axis({12.0f, 0.0f}, juce::Colour(230, 90, 80), "X");
    axis({0.0f, -12.0f}, juce::Colour(120, 210, 110), "Y");
    axis({-7.0f, 6.0f}, juce::Colour(100, 150, 240), "Z");
  }
  g.restoreState();
}

// ================================================================ demande de captures des moteurs (M-K5)
void setNetScopeDemand(SubdestrucktProcessor& p, const void* who, bool on) {
  static std::map<const SubdestrucktProcessor*, std::set<const void*>> holders;  // fil message seulement
  auto& h = holders[&p];
  if (on) h.insert(who);
  else h.erase(who);
  p.telemetry().netScopeWanted.store(!h.empty(), std::memory_order_relaxed);
  if (h.empty()) holders.erase(&p);
}

// ================================================================ onde FM (K-5)
FmWaveScreen::FmWaveScreen(SubdestrucktProcessor& p) : proc_(p), clock_([] { return juce::Time::getMillisecondCounterHiRes(); }) {
  setTooltip(juce::String::fromUTF8("FM wave: the FM engine signal measured at the network output (before amp envelope, filters and distortion), cut into "
                                    "windows of two periods of the played note. Each new window is born face-on, tips backward and fades in 2 s. "
                                    "Thin line: a sine at the note pitch. Drag sideways to turn, double-click for the front view."));
  setMouseCursor(juce::MouseCursor::LeftRightResizeCursor);
  setTitle("FM wave");
}
FmWaveScreen::~FmWaveScreen() { want(false); }
void FmWaveScreen::setClock(std::function<double()> nowMs) {
  clock_ = std::move(nowMs);
  traces_.clear();  // dates d'une autre horloge
  lastBirth_ = lastFrame_ = -1e9;
}
void FmWaveScreen::want(bool on) {
  if (on == wanted_) return;
  wanted_ = on;
  setNetScopeDemand(proc_, this, on);
}
void FmWaveScreen::visibilityChanged() {
  if (!isVisible()) want(false);
}
juce::Rectangle<float> FmWaveScreen::plotBox() const { return sbd::r2::hudMountContent(getLocalBounds()).reduced(6.0f, 4.0f); }
juce::String FmWaveScreen::sourceText() const {
  if (!eff_) return "measured FM engine  OFF";
  if (noteHz_ <= 0.0f) return "measured FM engine, network output  no note";
  return "measured FM engine, network output  " + juce::String(noteHz_, 1) + " Hz  2 periods  drag: turn";
}
double FmWaveScreen::ageFraction(const Trace& t) const { return std::clamp((now_ - t.born) / kLifeMs, 0.0, 1.0); }
float FmWaveScreen::traceAlpha(const Trace& t) const {
  // R2-T : naissance en fondu (plus d'apparition brusque de face), puis extinction en 2 s comme avant
  const float in = static_cast<float>(std::clamp((now_ - t.born) / kFadeInMs, 0.0, 1.0));
  return 0.70f * in * std::pow(1.0f - static_cast<float>(ageFraction(t)), 1.6f);
}

bool FmWaveScreen::capture(Trace& out) const {
  auto& T = proc_.telemetry();
  const double fsE = T.engineRate.load(std::memory_order_relaxed);
  const float hz = T.noteHz.load(std::memory_order_relaxed);
  if (fsE <= 0.0 || hz <= 0.0f) return false;
  const auto& ring = T.fmScope;
  const std::uint32_t w = ring.write.load(std::memory_order_acquire);
  const double P = fsE / static_cast<double>(hz);
  const double L = std::min(2.0 * P, static_cast<double>(ScopeRing::kSize - 64));
  if (static_cast<double>(w) < L + 2.0) return false;
  // début de fenêtre : multiple de la période dans le compteur d'échantillons (même calage pour toutes les traces)
  double S = std::floor((static_cast<double>(w) - L - 2.0) / P) * P;
  if (static_cast<double>(w) - S > static_cast<double>(ScopeRing::kSize - 8)) return false;
  // R2-T : calage sur le signal lui-même, comme un oscilloscope : dans la période qui précède, le passage à zéro montant
  // le plus raide (position au sous-échantillon) ; stable même quand le son ne suit pas exactement la note jouée
  out.zeroLocked = false;
  {
    const double lo = std::max(1.0, S - P), hi = S;
    if (static_cast<double>(w) - lo < static_cast<double>(ScopeRing::kSize - 8)) {
      float bestSlope = 0.0f;
      double best = -1.0;
      for (auto i = static_cast<std::uint32_t>(std::ceil(lo)); static_cast<double>(i) + 1.0 <= hi; ++i) {
        const float a = ring.data[i % ScopeRing::kSize].load(std::memory_order_relaxed), b = ring.data[(i + 1) % ScopeRing::kSize].load(std::memory_order_relaxed);
        if (!std::isfinite(a) || !std::isfinite(b) || !(a < 0.0f && b >= 0.0f)) continue;
        const float slope = b - a;
        if (slope >= bestSlope) {  // à pente égale, le plus récent
          bestSlope = slope;
          best = static_cast<double>(i) + static_cast<double>(-a / slope);
        }
      }
      if (best >= 0.0 && bestSlope > 1e-6f) {
        S = best;
        out.zeroLocked = true;
      }
    }
  }
  out.start = S;
  for (int j = 0; j < kPoints; ++j) {
    const double pos = S + L * static_cast<double>(j) / static_cast<double>(kPoints - 1);
    const auto i0 = static_cast<std::uint32_t>(std::floor(pos));
    const float f = static_cast<float>(pos - std::floor(pos));
    const float a = ring.data[i0 % ScopeRing::kSize].load(std::memory_order_relaxed), b = ring.data[(i0 + 1) % ScopeRing::kSize].load(std::memory_order_relaxed);
    out.v[static_cast<size_t>(j)] = std::isfinite(a) && std::isfinite(b) ? a + f * (b - a) : 0.0f;
  }
  return true;
}

void FmWaveScreen::refresh() {
  const bool eff = DisplayPrefs::reactive();
  const bool show = isShowing();
  want(show && eff);  // aucune capture demandée au moteur quand l'écran est masqué ou en REACTIVE OFF
  if (!isVisible()) return;
  now_ = clock_();
  const float hz = eff ? proc_.telemetry().noteHz.load(std::memory_order_relaxed) : 0.0f;
  bool changed = eff != eff_ || std::abs(hz - noteHz_) > 0.05f;
  eff_ = eff;
  noteHz_ = hz;
  if (!eff) {  // REACTIVE OFF : tambour arrêté, aucune trace
    changed = changed || !traces_.empty() || running_;
    traces_.clear();
    running_ = false;
  } else {
    // péremption : une trace sort après kLifeMs
    const auto before = traces_.size();
    traces_.erase(std::remove_if(traces_.begin(), traces_.end(), [&](const Trace& t) { return now_ - t.born >= kLifeMs; }), traces_.end());
    changed = changed || traces_.size() != before;
    if (hz > 0.0f && now_ - lastBirth_ >= kBirthMs) {
      Trace t;
      if (capture(t)) {
        t.born = now_;
        traces_.push_back(t);
        lastBirth_ = now_;
        changed = true;
      }
    }
    running_ = !traces_.empty();
    // R2-T : échelle lissée (montée rapide, descente lente), plus de saut quand une trace forte s'efface
    float pk = 0.0f;
    for (const auto& q : traces_)
      for (float v : q.v) pk = std::max(pk, std::abs(v));
    scaleTarget_ = std::max(1.0f, pk);
    const double dt = std::clamp(now_ - lastScaleMs_, 0.0, 1000.0);
    lastScaleMs_ = now_;
    const float scaleBefore = scale_;
    if (scaleTarget_ > scale_) scale_ = traces_.size() <= 1 ? scaleTarget_ : scale_ + (scaleTarget_ - scale_) * 0.5f;
    else scale_ = scaleTarget_ + (scale_ - scaleTarget_) * static_cast<float>(std::exp(-dt / kScaleReleaseMs));
    if (std::abs(scale_ - scaleBefore) > 1e-4f * scale_) changed = changed || !traces_.empty();
  }
  // 20 images par seconde tant que le tambour tourne ; au repos, aucun repeint
  if (changed || (running_ && now_ - lastFrame_ >= kFrameMs - 1.0)) {
    lastFrame_ = now_;
    ++repaints_;
    repaint();
  }
}

void FmWaveScreen::mouseDown(const juce::MouseEvent&) { startPivot_ = pivot_; }
void FmWaveScreen::mouseDrag(const juce::MouseEvent& e) {
  const float a = juce::jlimit(-80.0f, 80.0f, startPivot_ + static_cast<float>(e.getDistanceFromDragStartX()) * 0.5f);
  if (a == pivot_) return;
  pivot_ = a;
  ++repaints_;
  repaint();
}
void FmWaveScreen::mouseDoubleClick(const juce::MouseEvent&) {
  if (pivot_ == 0.0f) return;
  pivot_ = 0.0f;
  ++repaints_;
  repaint();
}

void FmWaveScreen::paint(juce::Graphics& g) {
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
  mt.domain = sbd::r2::Domain::Fm;
  mt.title = juce::String::fromUTF8("CARRIER  \xe2\x80\xba  FM");
  mt.source = sourceText();
  mt.natures = {eff_ ? sbd::r2::HudNature::Meas : sbd::r2::HudNature::State};
  sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  const auto a = plotBox();
  g.saveState();
  g.reduceClipRegion(a.toNearestInt());
  const float half = a.getWidth() * 0.42f, amp = a.getHeight() * 0.42f;
  const float pv = juce::degreesToRadians(pivot_), cp = std::cos(pv), sp = std::sin(pv);
  // point 3D (t en -1..1, valeur, profondeur) : pivot autour de l'axe vertical, projection orthographique
  const auto P = [&](float t, float y, float z) { return juce::Point<float>(a.getCentreX() + half * (t * cp + z * sp), a.getCentreY() - amp * y); };
  g.setColour((mt.day ? juce::Colour(0xff718997) : tok::glassEdge));
  g.drawLine(juce::Line<float>(P(-1.0f, 0.0f, 0.0f), P(1.0f, 0.0f, 0.0f)), 1.0f);
  if (eff_ && noteHz_ > 0.0f) {
    // nuage : de la plus ancienne (au fond) à la plus récente ; chaque trace tourne autour de l'axe du temps
    for (const auto& t : traces_) {
      const float q = static_cast<float>(ageFraction(t)) * juce::MathConstants<float>::halfPi;
      const float cq = std::cos(q), sq = std::sin(q);
      juce::Path path;
      for (int j = 0; j < kPoints; ++j) {
        const float tt = -1.0f + 2.0f * static_cast<float>(j) / static_cast<float>(kPoints - 1);
        const float v = t.v[static_cast<size_t>(j)] / scale_;
        const auto pt = P(tt, v * cq, v * sq * 0.6f);
        j == 0 ? path.startNewSubPath(pt) : path.lineTo(pt);
      }
      g.setColour((mt.day ? day::orange : tok::fm).withAlpha(traceAlpha(t)));
      g.strokePath(path, juce::PathStrokeType(1.3f));
    }
    // repère : sinusoïde à la hauteur de la note, fixe, de face
    juce::Path ref;
    for (int j = 0; j < kPoints; ++j) {
      const float tt = -1.0f + 2.0f * static_cast<float>(j) / static_cast<float>(kPoints - 1);
      const auto pt = P(tt, std::sin(juce::MathConstants<float>::twoPi * (tt + 1.0f)) / scale_, 0.0f);
      j == 0 ? ref.startNewSubPath(pt) : ref.lineTo(pt);
    }
    g.setColour(tok::text.withAlpha(0.85f));
    g.strokePath(ref, juce::PathStrokeType(1.8f));
  }
  g.restoreState();
}

// ================================================================ figure croisée (K-6)
struct CrossFigure::Pilot {
  explicit Pilot(SubdestrucktProcessor& p) : fwd(p, ParamId::CrossFwd, [] {}), rev(p, ParamId::CrossRev, [] {}) {}
  ParamLink fwd, rev;
};
CrossFigure::CrossFigure(SubdestrucktProcessor& p) : proc_(p), pilot_(std::make_unique<Pilot>(p)), clock_([] { return juce::Time::getMillisecondCounterHiRes(); }) {
  setTooltip(juce::String::fromUTF8("Cross figure: the WT engine (across) against the FM engine (up), measured at the network output, two periods of the "
                                    "played note. Drag across: CROSS WT>FM; drag up: CROSS FM>WT. Shift: fine. Double-click: defaults."));
  setMouseCursor(juce::MouseCursor::CrosshairCursor);
  setTitle("Symbiotic Core: X = cross.fwd, Y = cross.rev (cross figure)");  // titre accessible du pad (même opération que R2-J)
}
CrossFigure::~CrossFigure() {
  closeGesture();
  setNetScopeDemand(proc_, this, false);
}
void CrossFigure::setClock(std::function<double()> nowMs) {
  clock_ = std::move(nowMs);
  windows_.clear();
  lastTake_ = -1e9;
}
void CrossFigure::visibilityChanged() {
  if (!isVisible()) {
    closeGesture();
    setNetScopeDemand(proc_, this, false);
  }
}
juce::Rectangle<float> CrossFigure::plotBox() const {
  const auto c = sbd::r2::hudMountContent(getLocalBounds()).reduced(8.0f, 6.0f);
  const float side = std::min(c.getWidth(), c.getHeight());
  return c.withSizeKeepingCentre(side, side);
}
juce::String CrossFigure::sourceText() const {
  const juce::String set = "WT>FM " + juce::String(fwd_, 2) + "  FM>WT " + juce::String(rev_, 2);
  if (!eff_) return "measured engines  OFF  " + set;
  if (noteHz_ <= 0.0f) return "measured engines  no note  " + set;
  return "measured engines  WT across, FM up  " + set;
}
bool CrossFigure::capture(Window& out) const {
  auto& T = proc_.telemetry();
  const double fsE = T.engineRate.load(std::memory_order_relaxed);
  const float hz = T.noteHz.load(std::memory_order_relaxed);
  if (fsE <= 0.0 || hz <= 0.0f) return false;
  const std::uint32_t w = T.wtScope.write.load(std::memory_order_acquire);
  if (T.fmScope.write.load(std::memory_order_acquire) != w) return false;  // écriture en cours entre les deux anneaux : au prochain passage
  const double P = fsE / static_cast<double>(hz);
  const double L = std::min(2.0 * P, static_cast<double>(ScopeRing::kSize - 64));
  if (static_cast<double>(w) < L + 2.0) return false;
  const auto s0 = static_cast<std::uint32_t>(std::floor((static_cast<double>(w) - L - 2.0) / P) * P);
  // un point par échantillon le long de la fenêtre (au plus kPoints, pas entier) : chaque point est un couple réellement publié
  const double step = std::max(1.0, std::floor(L / static_cast<double>(kPoints - 1)));
  for (int j = 0; j < kPoints; ++j) {
    const std::uint32_t i = s0 + static_cast<std::uint32_t>(std::min(L, step * j));
    const float a = T.wtScope.data[i % ScopeRing::kSize].load(std::memory_order_relaxed), b = T.fmScope.data[i % ScopeRing::kSize].load(std::memory_order_relaxed);
    out.x[static_cast<size_t>(j)] = std::isfinite(a) ? a : 0.0f;
    out.y[static_cast<size_t>(j)] = std::isfinite(b) ? b : 0.0f;
  }
  out.start = s0;
  return true;
}
void CrossFigure::refresh() {
  const bool eff = DisplayPrefs::reactive();
  setNetScopeDemand(proc_, this, isShowing() && eff);
  if (!isVisible()) return;
  const double now = clock_();
  const float fwd = proc_.parameters().base(idx(ParamId::CrossFwd)), rev = proc_.parameters().base(idx(ParamId::CrossRev));
  const float hz = eff ? proc_.telemetry().noteHz.load(std::memory_order_relaxed) : 0.0f;
  // repère Effective du réglage CROSS (même règle que les boutons : REACTIVE, destination modulée, valeur publiée)
  auto& T = proc_.telemetry();
  const auto fi = static_cast<size_t>(idx(ParamId::CrossFwd)), ri = static_cast<size_t>(idx(ParamId::CrossRev));
  const bool modF = T.modulated[fi].load(std::memory_order_relaxed) != 0, modR = T.modulated[ri].load(std::memory_order_relaxed) != 0;
  const bool showEff = eff && (modF || modR);
  const float ex = showEff ? juce::jlimit(0.0f, 1.0f, modF ? T.effective[fi].load(std::memory_order_relaxed) : fwd) : -1.0f;
  const float ey = showEff ? juce::jlimit(0.0f, 1.0f, modR ? T.effective[ri].load(std::memory_order_relaxed) : rev) : -1.0f;
  bool changed = fwd != fwd_ || rev != rev_ || eff != eff_ || std::abs(hz - noteHz_) > 0.05f || std::abs(ex - effX_) > 1e-4f || std::abs(ey - effY_) > 1e-4f;
  fwd_ = fwd, rev_ = rev, eff_ = eff, noteHz_ = hz, effX_ = ex, effY_ = ey, effShown_ = showEff;
  if (!eff || hz <= 0.0f) {
    changed = changed || !windows_.empty();
    windows_.clear();
  } else if (now - lastTake_ >= kEveryMs) {
    lastTake_ = now;
    Window w;
    if (capture(w)) {
      // son stable : deux fenêtres calées sur la période ne diffèrent que par un décalage de moins d'un échantillon (les
      // points restent des couples publiés, sans interpolation) ; un écart inférieur à 0,6 fois le plus grand pas entre
      // deux points voisins n'est pas un changement du son : rien n'est ajouté, aucun repeint (RK-COST-01)
      bool same = false;
      if (!windows_.empty()) {
        const auto& last = windows_.back();
        float step = 0.0f, diff = 0.0f;
        for (int j = 0; j + 1 < kPoints; ++j)
          step = std::max({step, std::abs(w.x[static_cast<size_t>(j + 1)] - w.x[static_cast<size_t>(j)]), std::abs(w.y[static_cast<size_t>(j + 1)] - w.y[static_cast<size_t>(j)])});
        for (int j = 0; j < kPoints; ++j)
          diff = std::max({diff, std::abs(w.x[static_cast<size_t>(j)] - last.x[static_cast<size_t>(j)]), std::abs(w.y[static_cast<size_t>(j)] - last.y[static_cast<size_t>(j)])});
        same = diff <= 0.6f * step + 1e-4f * scale_;
      }
      if (same) {
        if (changed) {
          ++repaints_;
          repaint();
        }
        return;
      }
      windows_.push_back(w);
      if (windows_.size() > static_cast<size_t>(kTrail)) windows_.erase(windows_.begin());
      float pk = 0.0f;
      for (const auto& q : windows_)
        for (int j = 0; j < kPoints; ++j) pk = std::max({pk, std::abs(q.x[static_cast<size_t>(j)]), std::abs(q.y[static_cast<size_t>(j)])});
      scale_ = std::max(1.0f, pk);
      changed = true;
    }
  }
  if (changed) {
    ++repaints_;
    repaint();
  }
}
float CrossFigure::axisLabelPx() const { return sbd::r2::tok2::fontCritical; }
void CrossFigure::closeGesture() {
  if (!dragging_) return;
  dragging_ = false;
  pilot_->fwd.end();
  pilot_->rev.end();
}
void CrossFigure::mouseDown(const juce::MouseEvent& e) {
  if (dragging_ || e.mods.isPopupMenu() || !plotBox().expanded(6.0f).contains(e.position)) return;
  start_ = e.position;
  sx_ = pilot_->fwd.base();
  sy_ = pilot_->rev.base();
  dragging_ = true;
  pilot_->fwd.begin();
  pilot_->rev.begin();
  mouseDrag(e);
}
void CrossFigure::mouseDrag(const juce::MouseEvent& e) {
  if (!dragging_) return;
  const auto a = plotBox();
  const bool fine = e.mods.isShiftDown();
  const float x = fine ? sx_ + 0.1f * (e.position.x - start_.x) / a.getWidth() : (e.position.x - a.getX()) / a.getWidth();
  const float y = fine ? sy_ - 0.1f * (e.position.y - start_.y) / a.getHeight() : (a.getBottom() - e.position.y) / a.getHeight();
  pilot_->fwd.during(juce::jlimit(0.0f, 1.0f, x));
  pilot_->rev.during(juce::jlimit(0.0f, 1.0f, y));
  refresh();
}
void CrossFigure::mouseUp(const juce::MouseEvent&) { closeGesture(); }
void CrossFigure::userMove(float x, float y) {
  closeGesture();
  pilot_->fwd.begin();
  pilot_->rev.begin();
  pilot_->fwd.during(juce::jlimit(0.0f, 1.0f, x));
  pilot_->rev.during(juce::jlimit(0.0f, 1.0f, y));
  pilot_->fwd.end();
  pilot_->rev.end();
  refresh();
}
void CrossFigure::mouseDoubleClick(const juce::MouseEvent& e) {
  if (dragging_ || !plotBox().expanded(6.0f).contains(e.position)) return;
  pilot_->fwd.complete(pilot_->fwd.fromNorm(pilot_->fwd.param().getDefaultValue()));
  pilot_->rev.complete(pilot_->rev.fromNorm(pilot_->rev.param().getDefaultValue()));
  refresh();
}
void CrossFigure::paint(juce::Graphics& g) {
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
  mt.domain = sbd::r2::Domain::Cross;
  mt.title = juce::String::fromUTF8("WT  \xc3\x97  FM");
  mt.source = sourceText();
  mt.natures = {eff_ ? sbd::r2::HudNature::Meas : sbd::r2::HudNature::State, sbd::r2::HudNature::Base};
  sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  const auto a = plotBox();
  // axes du signal (zéro) et cadre
  g.setColour((mt.day ? juce::Colour(0xff718997) : tok::glassEdge));
  g.drawRect(a, 1.0f);
  g.setColour((mt.day ? juce::Colour(0xff718997) : tok::glassEdge).withAlpha(0.7f));
  g.drawLine(a.getX(), a.getCentreY(), a.getRight(), a.getCentreY(), 1.0f);
  g.drawLine(a.getCentreX(), a.getY(), a.getCentreX(), a.getBottom(), 1.0f);
  // libellés d'axe : repère critique (OD-06), corps de 12 px logiques
  g.setFont(uiFont(axisLabelPx(), true));
  g.setColour((mt.day ? day::cyan : tok::wt));
  g.drawText("WT", a.withTrimmedTop(a.getHeight() - 17.0f).withTrimmedLeft(a.getWidth() - 30.0f), juce::Justification::centred, false);
  g.setColour((mt.day ? day::orange : tok::fm));
  g.drawText("FM", juce::Rectangle<float>(a.getX() + 3.0f, a.getY() + 2.0f, 28.0f, 15.0f), juce::Justification::centredLeft, false);
  g.saveState();
  g.reduceClipRegion(a.toNearestInt());
  const auto P = [&](float x, float y) { return juce::Point<float>(a.getCentreX() + 0.47f * a.getWidth() * x / scale_, a.getCentreY() - 0.47f * a.getHeight() * y / scale_); };
  for (size_t k = 0; k < windows_.size(); ++k) {
    const auto& w = windows_[k];
    juce::Path path;
    for (int j = 0; j < kPoints; ++j) {
      const auto q = P(w.x[static_cast<size_t>(j)], w.y[static_cast<size_t>(j)]);
      j == 0 ? path.startNewSubPath(q) : path.lineTo(q);
    }
    const bool latest = k + 1 == windows_.size();
    const float age = static_cast<float>(windows_.size() - 1 - k) / static_cast<float>(kTrail);
    g.setColour((mt.day ? day::violet : tok::cross).withAlpha(latest ? 0.95f : 0.45f * (1.0f - age)));
    g.strokePath(path, juce::PathStrokeType(latest ? 1.8f : 1.1f));
  }
  g.restoreState();
  // réglage : WT>FM à l'horizontale, FM>WT à la verticale (0 à 1 sur le cadre)
  const juce::Point<float> r(a.getX() + fwd_ * a.getWidth(), a.getBottom() - rev_ * a.getHeight());
  if (effShown_) {  // Effective : losange de la couleur de modulation, relié au réglage (Design System : jamais confondu avec la Base)
    const juce::Point<float> e(a.getX() + effX_ * a.getWidth(), a.getBottom() - effY_ * a.getHeight());
    g.setColour((mt.day ? day::ceramic : tok::mod).withAlpha(0.55f));
    g.drawLine(juce::Line<float>(r, e), 1.0f);
    juce::Path dia;
    dia.addQuadrilateral(e.x, e.y - 4.0f, e.x + 4.0f, e.y, e.x, e.y + 4.0f, e.x - 4.0f, e.y);
    g.setColour((mt.day ? day::ceramic : tok::mod));
    g.fillPath(dia);
    g.setColour(tok::carbon);
    g.strokePath(dia, juce::PathStrokeType(0.8f));
  }
  g.setColour(tok::text.withAlpha(dragging_ ? 1.0f : 0.8f));
  g.drawEllipse(r.x - 5.0f, r.y - 5.0f, 10.0f, 10.0f, 1.4f);
  g.drawLine(r.x - 9.0f, r.y, r.x - 6.0f, r.y, 1.2f);
  g.drawLine(r.x + 6.0f, r.y, r.x + 9.0f, r.y, 1.2f);
  g.drawLine(r.x, r.y - 9.0f, r.x, r.y - 6.0f, 1.2f);
  g.drawLine(r.x, r.y + 6.0f, r.x, r.y + 9.0f, 1.2f);
}

}  // namespace sbd::ui
