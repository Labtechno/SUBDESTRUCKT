#include "ui/day/DayStyle.h"
#include "Monitors.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>
#include <cmath>
#include <complex>

#include "Components.h"
#include "DesignTokens.h"
#include "NeuralViews.h"  // R2-O (O-3) : netConnect
#include "DisplayPrefs.h"
#include "core/WtAssets.h"
#include "dsp/Fft.h"

namespace sbd::ui {

ScopeView::ScopeView(SubdestrucktProcessor& p) : proc_(p) {
  setTooltip(juce::String::fromUTF8("Tap: final plugin output (after output gain, limiter and PANIC ramp), mono sum (L+R)/2, "
                                    "every 2nd sample, unfiltered (fs/2). Spectrum: interface-side FFT of this capture, band 20 Hz – fs/4, "
                                    "aliasing possible: INDICATIVE."));
}

void ScopeView::refresh() {
  if (!isVisible()) return;
  // B2-06 (INT-10) : sans bloc audio traité, aucune trace figée présentée comme mesure ; repeint au seul changement d'état
  const TelAvail a = avail();
  if (a != shownAvail_) {
    shownAvail_ = a;
    repaint();
  }
  if (a != TelAvail::Live) return;
  auto& ring = proc_.telemetry().scope;
  const std::uint32_t w = ring.write.load(std::memory_order_acquire);
  if (w == lastWrite_) return;  // aucune donnée neuve : aucune invalidation (repos sans audio)
  lastWrite_ = w;
  const int n = static_cast<int>(buf_.size());
  for (int i = 0; i < n; ++i) buf_[static_cast<size_t>(i)] = ring.data[(w - static_cast<std::uint32_t>(n) + static_cast<std::uint32_t>(i)) % ScopeRing::kSize].load(std::memory_order_relaxed);
  if (spectrum_) {
    static Fft fft(2048);
    std::vector<std::complex<double>> c(2048);
    for (int i = 0; i < 2048; ++i) c[static_cast<size_t>(i)] = buf_[static_cast<size_t>(i)] * (0.5 - 0.5 * std::cos(2.0 * 3.14159265358979 * i / 2048.0));
    fft.transform(c.data(), false);
    for (int k = 0; k < 1024; ++k) {
      const double m = 20.0 * std::log10(std::abs(c[static_cast<size_t>(k)]) * 4.0 / 2048.0 + 1e-9);
      mag_[static_cast<size_t>(k)] = static_cast<float>(0.7 * mag_[static_cast<size_t>(k)] + 0.3 * m);
    }
  }
  repaint();
}

void ScopeView::paint(juce::Graphics& g) {
  // Cybernetic HUD R1 : Scope (MEAS) ou Spectrum (INDICATIVE) ; données publiées seulement
  sbd::r2::paintHud(g, {spectrum_ ? sbd::r2::HudVariant::Spectrum : sbd::r2::HudVariant::Scope, sbd::r2::Domain::Neutral, hudData(), getLocalBounds(), false, day::active(*this)}, &mount_);
}

sbd::r2::DisplayData ScopeView::hudData() const {
  sbd::r2::DisplayData d;
  d.demo = false;
  const double fsHost = proc_.telemetry().hostRate.load();
  const double fsDec = fsHost > 0 ? fsHost / 2.0 : 0.0;  // B2-06 : fréquence inconnue = aucune bande affichée (CD-06)
  d.decimatedRate = static_cast<float>(fsDec);
  d.fixedFreqAxis = true;  // Q-3 (SPEC-AX-01) : même note au même endroit à toutes les fréquences d'échantillonnage
  const TelAvail a = avail();
  if (a != TelAvail::Live) d.unavailable = juce::String(kTelNoData) + ": " + availReason(a);
  if (!spectrum_) {
    int start = 0;  // déclenchement sur front montant pour une image stable
    for (int i = 1; i < 1024; ++i)
      if (buf_[static_cast<size_t>(i - 1)] < 0.0f && buf_[static_cast<size_t>(i)] >= 0.0f) {
        start = i;
        break;
      }
    if (d.unavailable.isEmpty()) d.samples.assign(buf_.begin() + start, buf_.begin() + start + 1024);
    d.title = nomenclatureText("perf.monitor.scope", nomen::kOut, "SCOPE");
    d.source = juce::String::fromUTF8("final output, mono (L+R)/2, every 2nd sample, ±1 = 0 dBFS");
  } else {
    if (d.unavailable.isEmpty()) d.spectrumDb = mag_;
    d.title = nomenclatureText("perf.monitor.spectrum", nomen::kOut, "SPECTRE");
    d.source = juce::String::fromUTF8("interface FFT, decimated final output, 20 Hz – ") +
               (fsDec > 0 ? juce::String(std::min(fsDec / 2.0, 20000.0) / 1000.0, 1) + " kHz" : juce::String::fromUTF8("fs/4 (host rate unknown)"));
  }
  return d;
}

void XYView::refresh() {
  if (!isVisible()) return;
  auto& t = proc_.telemetry();
  const float bx = proc_.parameters().base(idx(ParamId::WtX)), by = proc_.parameters().base(idx(ParamId::WtY));
  // G-03a (mode OFF, groupe 2) : point Effective masqué et Z de base ; REACTIVE : positions Effective publiées
  const bool eff = DisplayPrefs::reactive();
  const float ex = eff ? t.wtX.load() : bx, ey = eff ? t.wtY.load() : by, z = eff ? t.wtZ.load() : proc_.parameters().base(idx(ParamId::WtZ));
  int nx = nx_, ny = ny_;
  if (auto b = resolveBank(proc_.currentBank())) {
    nx = b->nx();
    ny = b->ny();
  }
  // R2-C : repeint seulement si une grandeur affichée change (la vue est permanente dans la plaque WT ; GS-03)
  if (fresh_ && bx == bx_ && by == by_ && ex == ex_ && ey == ey_ && z == z_ && nx == nx_ && ny == ny_ && eff == eff_) return;
  fresh_ = true;
  eff_ = eff;
  bx_ = bx;
  by_ = by;
  ex_ = ex;
  ey_ = ey;
  z_ = z;
  nx_ = nx;
  ny_ = ny;
  repaint();
}

juce::String XYView::sourceText() const {
  if (!eff_) return "bank " + juce::String(nx_) + "x" + juce::String(ny_) + juce::String::fromUTF8("  ○ Base (registry)  |  Z base  ·  REACTIVE OFF");
  return "bank " + juce::String(nx_) + "x" + juce::String(ny_) + juce::String::fromUTF8("  ○ Base (registry)  ● Effective (engine)  |  Z");
}

void XYView::paint(juce::Graphics& g) {
  // monture Cybernetic HUD R1 (DB2-05) ; contenu XY 0.4.1 conservé dans la zone de contenu
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
  mt.domain = sbd::r2::Domain::Wt;
  mt.title = nomenclatureText("perf.monitor.xy", nomen::kOut, "XY");
  mt.source = sourceText();
  mt.natures = eff_ ? std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff} : std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base};
  auto r = sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  auto a = r.reduced(6.0f).withTrimmedRight(22.0f);
  g.setColour(col::control);
  for (int i = 0; i < nx_; ++i) {
    const float x = a.getX() + (nx_ > 1 ? a.getWidth() * i / (nx_ - 1.0f) : a.getWidth() * 0.5f);
    g.drawVerticalLine(static_cast<int>(x), a.getY(), a.getBottom());
  }
  for (int j = 0; j < ny_; ++j) {
    const float y = a.getBottom() - (ny_ > 1 ? a.getHeight() * j / (ny_ - 1.0f) : a.getHeight() * 0.5f);
    g.drawHorizontalLine(static_cast<int>(y), a.getX(), a.getRight());
  }
  auto pos = [&](float x, float y) {
    x = juce::jlimit(0.0f, 1.0f, x);
    y = juce::jlimit(0.0f, 1.0f, y);
    return juce::Point<float>(a.getX() + a.getWidth() * x, a.getBottom() - a.getHeight() * y);
  };
  const auto pb = pos(bx_, by_), pe = pos(ex_, ey_);
  g.setColour(col::wt.withAlpha(0.5f));
  g.drawEllipse(pb.x - 6, pb.y - 6, 12, 12, 1.5f);
  if (eff_) {  // G-03a : point Effective (REACTIVE seulement)
    g.setColour(col::wt);
    g.fillEllipse(pe.x - 4, pe.y - 4, 8, 8);
  }
  // Z : barre séparée (transformation, non stockée)
  auto zb = r.reduced(6.0f).removeFromRight(12.0f);
  g.setColour(col::control);
  g.fillRect(zb);
  g.setColour(col::cross);
  g.fillRect(zb.withTrimmedTop(zb.getHeight() * (1.0f - juce::jlimit(0.0f, 1.0f, z_))));
}

// ---- R2-J (INC-02) : afficheur XY pilotable
struct XYView::Pilot {
  explicit Pilot(SubdestrucktProcessor& p) : x(p, ParamId::WtX, [] {}), y(p, ParamId::WtY, [] {}), z(p, ParamId::WtZ, [] {}) {}
  ParamLink x, y, z;
};
XYView::XYView(SubdestrucktProcessor& p) : proc_(p) {}
XYView::~XYView() { closeGesture(); }
void XYView::enablePilot() {
  if (pilot_ == nullptr) pilot_ = std::make_unique<Pilot>(proc_);
  setMouseCursor(juce::MouseCursor::CrosshairCursor);
}
juce::Rectangle<float> XYView::plotBox() const { return sbd::r2::hudMountContent(getLocalBounds()).reduced(6.0f).withTrimmedRight(22.0f); }
juce::Rectangle<float> XYView::zBox() const {
  const auto r = sbd::r2::hudMountContent(getLocalBounds()).reduced(6.0f);
  return r.withLeft(r.getRight() - 20.0f);
}
void XYView::closeGesture() {
  if (pilot_ == nullptr || drag_ == 0) return;
  if (drag_ == 1) {
    pilot_->x.end();
    pilot_->y.end();
  } else {
    pilot_->z.end();
  }
  drag_ = 0;
}
void XYView::mouseDown(const juce::MouseEvent& e) {
  if (pilot_ == nullptr || drag_ != 0 || e.mods.isPopupMenu()) return;
  const auto a = plotBox(), zb = zBox();
  start_ = e.position;
  sx_ = pilot_->x.base();
  sy_ = pilot_->y.base();
  sz_ = pilot_->z.base();
  if (zb.contains(e.position)) {
    drag_ = 2;
    pilot_->z.begin();
  } else if (a.expanded(4.0f).contains(e.position)) {
    drag_ = 1;
    pilot_->x.begin();
    pilot_->y.begin();
  } else {
    return;
  }
  mouseDrag(e);
}
void XYView::mouseDrag(const juce::MouseEvent& e) {
  if (pilot_ == nullptr || drag_ == 0) return;
  const auto a = plotBox();
  const bool fine = e.mods.isShiftDown();  // Maj : déplacement relatif, dix fois plus fin
  if (drag_ == 1) {
    const float x = fine ? sx_ + 0.1f * (e.position.x - start_.x) / a.getWidth() : (e.position.x - a.getX()) / a.getWidth();
    const float y = fine ? sy_ - 0.1f * (e.position.y - start_.y) / a.getHeight() : (a.getBottom() - e.position.y) / a.getHeight();
    pilot_->x.during(juce::jlimit(0.0f, 1.0f, x));
    pilot_->y.during(juce::jlimit(0.0f, 1.0f, y));
  } else {
    const float z = fine ? sz_ - 0.1f * (e.position.y - start_.y) / a.getHeight() : (a.getBottom() - e.position.y) / a.getHeight();
    pilot_->z.during(juce::jlimit(0.0f, 1.0f, z));
  }
  refresh();
}
void XYView::mouseUp(const juce::MouseEvent&) { closeGesture(); }
void XYView::mouseDoubleClick(const juce::MouseEvent& e) {
  if (pilot_ == nullptr || drag_ != 0) return;
  if (zBox().contains(e.position)) {
    pilot_->z.complete(pilot_->z.fromNorm(pilot_->z.param().getDefaultValue()));
  } else if (plotBox().expanded(4.0f).contains(e.position)) {
    pilot_->x.complete(pilot_->x.fromNorm(pilot_->x.param().getDefaultValue()));
    pilot_->y.complete(pilot_->y.fromNorm(pilot_->y.param().getDefaultValue()));
  }
  refresh();
}

// ================================================================ R2-K (K-3) : écran X-Y de la wavetable
struct XyScope::Pilot {
  explicit Pilot(SubdestrucktProcessor& p) : x(p, ParamId::WtX, [] {}), y(p, ParamId::WtY, [] {}) {}
  ParamLink x, y;
};
XyScope::XyScope(SubdestrucktProcessor& p) : proc_(p), pilot_(std::make_unique<Pilot>(p)), clock_([] { return juce::Time::getMillisecondCounterHiRes(); }) {
  setMouseCursor(juce::MouseCursor::CrosshairCursor);
}
XyScope::~XyScope() { closeGesture(); }
void XyScope::setClock(std::function<double()> nowMs) {
  clock_ = std::move(nowMs);
  trail_.clear();  // les dates déjà prises appartiennent à l'ancienne horloge : elles ne se comparent plus
  fresh_ = false;
}
juce::Rectangle<float> XyScope::plotBox() const {
  // R2-T (remontée du 2026-12-05, 22 h 07) : pavé carré, centré dans le cadre
  const auto r = sbd::r2::hudMountContent(getLocalBounds()).reduced(8.0f);
  const float side = std::min(r.getWidth(), r.getHeight());
  return r.withSizeKeepingCentre(side, side);
}
juce::String XyScope::sourceText() const {
  return "bank " + juce::String(nx_) + "x" + juce::String(ny_) +
         juce::String::fromUTF8(eff_ ? "  \xe2\x97\x8b set  \xe2\x97\x8f played" : "  \xe2\x97\x8b set  \xc2\xb7  OFF");
}
void XyScope::closeGesture() {
  if (!dragging_) return;
  pilot_->x.end();
  pilot_->y.end();
  dragging_ = false;
}
void XyScope::refresh() {
  if (!isVisible()) return;
  auto& t = proc_.telemetry();
  const float bx = proc_.parameters().base(idx(ParamId::WtX)), by = proc_.parameters().base(idx(ParamId::WtY));
  const bool eff = DisplayPrefs::reactive();
  const float ex = eff ? t.wtX.load() : bx, ey = eff ? t.wtY.load() : by;
  int nx = nx_, ny = ny_;
  if (auto b = resolveBank(proc_.currentBank())) {
    nx = b->nx();
    ny = b->ny();
  }
  const double now = clock_();
  bool trailMoved = false;
  if (!eff) {  // REACTIVE OFF : plus de trace
    trailMoved = !trail_.empty();
    trail_.clear();
  } else {
    // une position n'entre dans la trace que si elle a été lue et diffère de la précédente (aucune interpolation) ;
    // position immobile depuis la lecture précédente : la trace se réduit au point (un seul repeint), puis plus aucun
    // repeint tant que rien ne bouge (RG-REST : au repos, au plus une invalidation)
    if (trail_.empty() || std::abs(trail_.back().x - ex) > 1e-4f || std::abs(trail_.back().y - ey) > 1e-4f) {
      trail_.push_back({ex, ey, now});
      trailMoved = true;
    } else if (trail_.size() > 1) {
      trail_.erase(trail_.begin(), trail_.end() - 1);
      trailMoved = true;
    }
    // péremption : on garde le dernier point (position courante), les autres sortent après kTrailMs
    size_t drop = 0;
    while (drop + 1 < trail_.size() && now - trail_[drop].t > kTrailMs) ++drop;
    if (drop > 0) {
      trail_.erase(trail_.begin(), trail_.begin() + static_cast<std::ptrdiff_t>(drop));
      trailMoved = true;
    }
  }
  const bool fading = trail_.size() > 1;  // une trace qui s'efface (position en mouvement) est redessinée ; un point seul, non
  if (fresh_ && !trailMoved && !fading && bx == bx_ && by == by_ && ex == ex_ && ey == ey_ && nx == nx_ && ny == ny_ && eff == eff_) return;
  fresh_ = true;
  bx_ = bx, by_ = by, ex_ = ex, ey_ = ey, nx_ = nx, ny_ = ny, eff_ = eff;
  ++repaints_;
  repaint();
}
void XyScope::paint(juce::Graphics& g) {
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
  mt.domain = sbd::r2::Domain::Wt;
  mt.title = nomenclatureText("perf.monitor.xy", nomen::kOut, "XY");  // titre validé de l afficheur XY (R2-K, K-7)
  mt.source = sourceText();
  mt.natures = eff_ ? std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff} : std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base};
  const auto r = sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  const auto a = r.reduced(8.0f);
  // grille : une ligne par forme (X) et par table (Y), aux positions où le réglage les atteint
  g.setColour((mt.day ? juce::Colour(0xff718997) : col::control));
  for (int i = 0; i < nx_; ++i) g.drawVerticalLine(static_cast<int>(a.getX() + (nx_ > 1 ? a.getWidth() * static_cast<float>(i) / static_cast<float>(nx_ - 1) : a.getWidth() * 0.5f)), a.getY(), a.getBottom());
  for (int j = 0; j < ny_; ++j) g.drawHorizontalLine(static_cast<int>(a.getBottom() - (ny_ > 1 ? a.getHeight() * static_cast<float>(j) / static_cast<float>(ny_ - 1) : a.getHeight() * 0.5f)), a.getX(), a.getRight());
  g.setColour((mt.day ? juce::Colour(0xff718997) : col::control).brighter(0.25f));
  g.drawRect(a, 1.0f);
  const auto pos = [&a](float x, float y) {
    return juce::Point<float>(a.getX() + a.getWidth() * juce::jlimit(0.0f, 1.0f, x), a.getBottom() - a.getHeight() * juce::jlimit(0.0f, 1.0f, y));
  };
  // trace rémanente : segments entre lectures consécutives rapprochées, points isolés sinon ; opacité selon l'âge
  if (eff_ && trail_.size() > 1) {
    const double now = trail_.back().t;
    for (size_t k = 1; k < trail_.size(); ++k) {
      const float age = static_cast<float>(juce::jlimit(0.0, 1.0, (now - trail_[k].t) / kTrailMs));
      g.setColour((mt.day ? day::cyan : tok::fm).withAlpha(0.75f * (1.0f - age) * (1.0f - age)));
      const auto p0 = pos(trail_[k - 1].x, trail_[k - 1].y), p1 = pos(trail_[k].x, trail_[k].y);
      if (trail_[k].t - trail_[k - 1].t <= 120.0 && p0.getDistanceFrom(p1) <= 0.25f * a.getWidth()) g.drawLine(p0.x, p0.y, p1.x, p1.y, 1.6f);
      else g.fillEllipse(p1.x - 1.5f, p1.y - 1.5f, 3.0f, 3.0f);
    }
  }
  // réticule : réglage (Base)
  const auto pb = pos(bx_, by_);
  g.setColour((mt.day ? day::cyan : col::wt));
  g.drawEllipse(pb.x - 7.0f, pb.y - 7.0f, 14.0f, 14.0f, 1.5f);
  for (const auto d : {juce::Point<float>(1.0f, 0.0f), juce::Point<float>(-1.0f, 0.0f), juce::Point<float>(0.0f, 1.0f), juce::Point<float>(0.0f, -1.0f)})
    g.drawLine(pb.x + d.x * 4.0f, pb.y + d.y * 4.0f, pb.x + d.x * 12.0f, pb.y + d.y * 12.0f, 1.2f);
  // point : position jouée (Effective), seulement en REACTIVE
  if (eff_) {
    const auto pe = pos(ex_, ey_);
    g.setColour((mt.day ? day::ceramic : tok::fm.brighter(0.5f)));
    g.fillEllipse(pe.x - 3.5f, pe.y - 3.5f, 7.0f, 7.0f);
  }
}
void XyScope::mouseDown(const juce::MouseEvent& e) {
  if (dragging_ || e.mods.isPopupMenu() || !plotBox().expanded(6.0f).contains(e.position)) return;
  start_ = e.position;
  sx_ = pilot_->x.base();
  sy_ = pilot_->y.base();
  dragging_ = true;
  pilot_->x.begin();
  pilot_->y.begin();
  mouseDrag(e);
}
void XyScope::mouseDrag(const juce::MouseEvent& e) {
  if (!dragging_) return;
  const auto a = plotBox();
  const bool fine = e.mods.isShiftDown();  // Maj : déplacement relatif, dix fois plus fin
  const float x = fine ? sx_ + 0.1f * (e.position.x - start_.x) / a.getWidth() : (e.position.x - a.getX()) / a.getWidth();
  const float y = fine ? sy_ - 0.1f * (e.position.y - start_.y) / a.getHeight() : (a.getBottom() - e.position.y) / a.getHeight();
  pilot_->x.during(juce::jlimit(0.0f, 1.0f, x));
  pilot_->y.during(juce::jlimit(0.0f, 1.0f, y));
  refresh();
}
void XyScope::mouseUp(const juce::MouseEvent&) { closeGesture(); }
void XyScope::mouseDoubleClick(const juce::MouseEvent& e) {
  if (dragging_ || !plotBox().expanded(6.0f).contains(e.position)) return;
  pilot_->x.complete(pilot_->x.fromNorm(pilot_->x.param().getDefaultValue()));
  pilot_->y.complete(pilot_->y.fromNorm(pilot_->y.param().getDefaultValue()));
  refresh();
}

void NetworkView::refresh() {
  if (!isVisible()) return;
  auto routes = proc_.currentRoutes();
  auto& t = proc_.telemetry();
  std::array<float, kMaxRoutes> depth{}, gain{};
  // G-03a (mode OFF, groupe 1) : profondeurs configurées (registre), sans fondu ; REACTIVE : profondeurs effectives publiées
  const bool act = DisplayPrefs::reactive();
  for (int s = 0; s < kMaxRoutes; ++s) {
    depth[static_cast<size_t>(s)] = act ? t.effectiveDepth[static_cast<size_t>(s)].load() : proc_.parameters().base(idx(routeSlotInfo(s).depthParam));
    gain[static_cast<size_t>(s)] = act ? t.edgeGain[static_cast<size_t>(s)].load() : 1.0f;
  }
  // repeint conditionnel (CE-B2-06, GS-03) : le panneau pleine page n'est invalidé que si le graphe ou une grandeur affichée
  // change (paint ne lit que routes_, depth_ et gain_) ; rendu identique, aucun repeint à 30 Hz au repos
  if (routes == routes_ && depth == depth_ && gain == gain_ && act == act_) return;
  act_ = act;
  routes_ = std::move(routes);
  depth_ = depth;
  gain_ = gain;
  repaint();
}

juce::String NetworkView::sourceText() const {
  if (editable())  // R2-O (O-3) : mots simplifiés
    return juce::String::fromUTF8("solid: immediate \xc2\xb7 dashed: one sample later (loop)") + (act_ ? juce::String() : juce::String::fromUTF8("; set depths (display OFF)"));
  return juce::String::fromUTF8("actual compiled graph; solid = Immediate, dashed = Delayed (T2)") + (act_ ? juce::String() : juce::String::fromUTF8("; configured depths (REACTIVE OFF)"));
}

// ================================================================ R2-O (O-3) : réseau modifiable sur place
NetworkView::NetworkView(SubdestrucktProcessor& p) : proc_(p) {}
NetworkView::NetworkView(UiContext& c) : proc_(c.proc), ctx_(&c) {}
NetworkView::~NetworkView() {
  if (depthLink_ != nullptr) depthLink_->end();
}

bool NetworkView::editable() const { return ctx_ != nullptr && ctx_->netEdit; }

namespace {
const int kWtPorts[7] = {kPortWtPhase, kPortWtFreq, kPortWtX, kPortWtY, kPortWtZ, kPortWtLevel, kPortWtChar};
const char* const kWtPortNames[7] = {"PHASE", "FREQ", "X", "Y", "Z", "LVL", "CHAR"};  // mêmes noms que CROSS NETWORK
juce::String routeTitle(const Route& r) { return networkLinkText(r); }
}  // namespace

int NetworkView::nodeAt(juce::Point<float> p) const {
  const auto& L = layout();
  for (int n = 0; n < kNumNodes; ++n)
    if (L.nodes[static_cast<size_t>(n)].getDistanceFrom(p) <= NetworkLayout::kNodeRadius + 2.0f) return n;
  return -1;
}

int NetworkView::labelAt(juce::Point<float> p) const {
  const auto& L = layout();
  for (const auto& lb : L.labels)
    if (lb.box.expanded(1.0f).contains(p)) return lb.route;
  return -1;
}

int NetworkView::routeAt(juce::Point<float> p) const {
  const int l = labelAt(p);
  if (l >= 0 || nodeAt(p) >= 0) return l;
  const auto& L = layout();
  int best = -1;
  float bestD = 6.0f;
  for (size_t i = 0; i < L.links.size() && i < routes_.size(); ++i) {
    const auto& lk = L.links[i];
    if (lk.loop) {
      const float d = std::fabs(lk.loopBox.getCentre().getDistanceFrom(p) - lk.loopBox.getWidth() * 0.5f);
      if (d < bestD) bestD = d, best = static_cast<int>(i);
      continue;
    }
    for (int k = 0; k <= 32; ++k) {
      const float d = lk.at(static_cast<float>(k) / 32.0f).getDistanceFrom(p);
      if (d < bestD) bestD = d, best = static_cast<int>(i);
    }
  }
  return best;
}

int NetworkView::connectPort(int from, int to) const {
  if (from < 0 || to < 0 || from >= kNumNodes || to >= kNumNodes) return -1;
  if (from == kNodeWT) return to >= kNodeOP1 && to <= kNodeOP4 && routeSlot(kNodeWT, to) >= 0 ? to : -1;  // sortie de WT -> opérateur
  if (to == kNodeWT) return from >= kNodeOP1 && from <= kNodeBUS ? kNumPorts : -1;                       // entrée de WT à choisir
  if (from == kNodeBUS || to == kNodeBUS) return -1;                                                     // BUS : vers WT seulement
  return routeSlot(from, to) >= 0 ? to : -1;                                                             // FM, rétroaction comprise
}

juce::PopupMenu NetworkView::portMenu(int src) const {
  juce::PopupMenu m;
  if (src < kNodeOP1 || src > kNodeBUS) return m;
  m.addSectionHeader("Connect " + juce::String(nodeName(src)) + juce::String::fromUTF8(" to WT \xe2\x80\xba"));
  for (int i = 0; i < 7; ++i) {
    const int port = kWtPorts[i];
    if (routeSlot(src, port) < 0) continue;
    bool linked = false;
    for (const auto& r : routes_) linked = linked || (r.src == src && r.dst == port);
    m.addItem(port + 1, kWtPortNames[i], true, linked);
  }
  return m;
}

void NetworkView::connectTo(int src, int port) {
  netConnect(proc_, src, port);  // une transaction ; déjà reliés : rien
  refresh();
}

void NetworkView::portMenuAction(int src, int item) {
  const int port = item - 1;
  if (port < 0 || routeSlot(src, port) < 0) return;
  connectTo(src, port);
}

juce::PopupMenu NetworkView::routeMenu(int route) const {
  juce::PopupMenu m;
  if (route < 0 || route >= static_cast<int>(routes_.size())) return m;
  const auto& r = routes_[static_cast<size_t>(route)];
  const int slot = routeSlot(r.src, r.dst);
  if (slot < 0) return m;
  const auto id = routeSlotInfo(slot).depthParam;
  m.addSectionHeader(routeTitle(r) + juce::String::fromUTF8(" \xc2\xb7 ") + displayValue(id, proc_.parameters().base(idx(id))));
  m.addItem(1, juce::String::fromUTF8("Set depth\xe2\x80\xa6"));
  m.addItem(2, "Remove");
  if (ctx_ != nullptr && ctx_->navigate) m.addItem(3, "Open in ENGINEERING");
  return m;
}

void NetworkView::routeMenuAction(int route, int item) {
  if (route < 0 || route >= static_cast<int>(routes_.size())) return;
  const auto r = routes_[static_cast<size_t>(route)];
  if (item == 1) {
    beginDepthEntry(route);
  } else if (item == 2) {
    proc_.applyTopology({RouteTable::Op::remove(r.id)});  // transaction validée (Undo)
    hover_ = -1;
    refresh();
  } else if (item == 3 && ctx_ != nullptr && ctx_->navigate) {
    const int slot = routeSlot(r.src, r.dst);
    ctx_->navigate(2, slot >= 0 && routeSlotInfo(slot).kind == RouteKind::Internal ? 0 : 1);  // FM NETWORK ou CROSS NETWORK
  }
}

void NetworkView::beginDepthEntry(int route) {
  if (route < 0 || route >= static_cast<int>(routes_.size())) return;
  const auto& r = routes_[static_cast<size_t>(route)];
  const int slot = routeSlot(r.src, r.dst);
  if (slot < 0) return;
  const auto id = routeSlotInfo(slot).depthParam;
  juce::Rectangle<float> at = juce::Rectangle<float>(90.0f, 20.0f).withCentre(getLocalBounds().toFloat().getCentre());
  for (const auto& lb : layout().labels)
    if (lb.route == route) at = lb.box.withWidth(std::max(lb.box.getWidth(), 90.0f)).withHeight(20.0f);
  entry_ = std::make_unique<juce::TextEditor>();
  entryRoute_ = route;
  addAndMakeVisible(*entry_);
  entry_->setBounds(at.constrainedWithin(getLocalBounds().toFloat()).toNearestInt());
  entry_->setFont(numFont(11.0f));
  entry_->setJustification(juce::Justification::centred);
  entry_->setText(juce::String(proc_.parameters().base(idx(id)), 2), juce::dontSendNotification);
  entry_->setTitle(juce::String::fromUTF8("Depth ") + routeTitle(r));
  entry_->selectAll();
  const auto close = [this, id](bool commit) {
    if (entry_ == nullptr) return;
    if (commit) {
      const auto t = entry_->getText().trim().replaceCharacter(',', '.').retainCharacters("0123456789.-+");
      if (t.isNotEmpty()) {
        const auto& spec = paramSpec(id);
        ParamLink link(proc_, id, nullptr);
        link.complete(juce::jlimit(spec.minValue, spec.maxValue, t.getFloatValue()));  // un geste, une annulation
      }
    }
    juce::Component::SafePointer<NetworkView> safe(this);
    juce::MessageManager::callAsync([safe] {  // jamais détruit dans son propre rappel
      if (safe != nullptr) {
        safe->entry_.reset();
        safe->entryRoute_ = -1;
        safe->refresh();
        safe->repaint();
      }
    });
  };
  entry_->onReturnKey = [close] { close(true); };
  entry_->onEscapeKey = [close] { close(false); };
  entry_->onFocusLost = [close] { close(false); };
  entry_->grabKeyboardFocus();
}

void NetworkView::mouseMove(const juce::MouseEvent& e) {
  if (!editable()) return;
  const int l = labelAt(e.position);
  const int keep = hover_ >= 0 && l < 0 && hoverBox().contains(e.position) ? hover_ : l;  // étiquette agrandie au survol
  if (keep != hover_) {
    hover_ = keep;
    repaint();
  }
  setMouseCursor(hover_ >= 0 ? juce::MouseCursor::UpDownResizeCursor : (nodeAt(e.position) >= 0 ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor));
}

void NetworkView::mouseExit(const juce::MouseEvent&) {
  if (hover_ >= 0 && depthLink_ == nullptr) {
    hover_ = -1;
    repaint();
  }
}

void NetworkView::mouseDown(const juce::MouseEvent& e) {
  dragging_ = false;
  dragFrom_ = dragOver_ = dragPort_ = -1;
  if (!editable()) return;
  if (e.mods.isPopupMenu()) {  // clic droit : menu de la liaison
    const int rt = hover_ >= 0 && hoverBox().contains(e.position) ? hover_ : routeAt(e.position);
    auto m = routeMenu(rt);
    if (m.getNumItems() == 0) return;
    juce::Component::SafePointer<NetworkView> safe(this);
    if (menuHook) {
      menuHook(m, [safe, rt](int res) {
        if (safe != nullptr && res > 0) safe->routeMenuAction(rt, res);
      });
      return;
    }
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withMousePosition(), [safe, rt](int res) {
      if (safe != nullptr && res > 0) safe->routeMenuAction(rt, res);
    });
    return;
  }
  const int l = hover_ >= 0 && hoverBox().contains(e.position) ? hover_ : labelAt(e.position);
  if (l >= 0 && l < static_cast<int>(routes_.size())) {  // profondeur : tirer l'étiquette (un geste hôte, une annulation)
    const auto& r = routes_[static_cast<size_t>(l)];
    const int slot = routeSlot(r.src, r.dst);
    if (slot < 0) return;
    depthLink_ = std::make_unique<ParamLink>(proc_, routeSlotInfo(slot).depthParam, nullptr);
    depthLink_->begin();
    depthRoute_ = hover_ = l;
    depthStart_ = e.position;
    depthStartNorm_ = depthLink_->norm();
    depthFine_ = e.mods.isShiftDown();
    repaint();
    return;
  }
  const int n = nodeAt(e.position);
  if (n >= 0) {
    dragFrom_ = n;
    downPos_ = dragPos_ = e.position;
  }
}

void NetworkView::mouseDrag(const juce::MouseEvent& e) {
  if (depthLink_ != nullptr) {
    const double fine = depthFine_ ? tok::fineFactor : 1.0;
    const float n = juce::jlimit(0.0f, 1.0f, depthStartNorm_ + static_cast<float>(-(e.position.y - depthStart_.y) / tok::dragPixelsFull * fine));
    depthLink_->during(depthLink_->fromNorm(n));
    if (e.mods.isShiftDown() != depthFine_) {
      depthFine_ = e.mods.isShiftDown();
      depthStart_ = e.position;
      depthStartNorm_ = n;
    }
    repaint();
    return;
  }
  if (dragFrom_ < 0) return;
  if (!dragging_ && e.position.getDistanceFrom(downPos_) < 4.0f) return;
  dragging_ = true;
  dragPos_ = e.position;
  dragOver_ = nodeAt(e.position);
  dragPort_ = connectPort(dragFrom_, dragOver_);
  repaint();
}

void NetworkView::mouseUp(const juce::MouseEvent&) {
  if (depthLink_ != nullptr) {
    depthLink_->end();
    depthLink_.reset();
    depthRoute_ = -1;
    refresh();
    repaint();
    return;
  }
  const bool was = dragging_;
  const int from = dragFrom_, port = dragPort_;
  dragging_ = false;
  dragFrom_ = dragOver_ = dragPort_ = -1;
  if (!was) return;
  repaint();
  if (port == kNumPorts) {  // sur WT : la liste des entrées
    auto m = portMenu(from);
    juce::Component::SafePointer<NetworkView> safe(this);
    if (menuHook) {
      menuHook(m, [safe, from](int res) {
        if (safe != nullptr && res > 0) safe->portMenuAction(from, res);
      });
      return;
    }
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withMousePosition(), [safe, from](int res) {
      if (safe != nullptr && res > 0) safe->portMenuAction(from, res);
    });
  } else if (port >= 0) {
    connectTo(from, port);
  }
}

void NetworkView::mouseDoubleClick(const juce::MouseEvent& e) {
  if (!editable()) return;
  if (depthLink_ != nullptr) {
    depthLink_->end();
    depthLink_.reset();
  }
  const int l = hover_ >= 0 && hoverBox().contains(e.position) ? hover_ : labelAt(e.position);
  if (l >= 0) beginDepthEntry(l);
}

juce::Rectangle<float> NetworkView::hoverBox() const {
  if (hover_ < 0 || hover_ >= static_cast<int>(routes_.size())) return {};
  for (const auto& lb : layout().labels) {
    if (lb.route != hover_) continue;
    const auto& r = routes_[static_cast<size_t>(hover_)];
    const int slot = routeSlot(r.src, r.dst);
    if (slot < 0) return {};
    const auto id = routeSlotInfo(slot).depthParam;
    const auto t = lb.text + juce::String::fromUTF8(" \xc2\xb7 ") + displayValue(id, proc_.parameters().base(idx(id)));
    const float w = std::ceil(juce::GlyphArrangement::getStringWidth(uiFont(NetworkLayout::kLabelPx), t)) + 24.0f;
    return juce::Rectangle<float>(lb.box.getX(), lb.box.getY(), w, lb.box.getHeight()).constrainedWithin(layout().content);
  }
  return {};
}

// ================================================================ réseau FM / CROSS : géométrie et étiquettes (R2-I, INC-04)
juce::String networkLinkText(const Route& r) {
  return juce::String(nodeName(r.src)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + juce::String(portName(r.dst)) + (!r.enabled ? " · OFF" : "");
}
// R2-K (K-7) : forme courte, posée quand la forme longue ne trouve aucune place libre (réseau réduit de la nouvelle
// PERFORMANCE) : « 2→1 » pour OP2 → OP1, « WT→1 », « 1→WT.FREQ » ; les ronds portent les noms complets
juce::String networkLinkTextShort(const Route& r) {
  const auto shortName = [](const char* n) {
    const juce::String s(n);
    return s.startsWith("OP") ? s.substring(2) : s;
  };
  return shortName(nodeName(r.src)) + juce::String::fromUTF8("\xe2\x86\x92") + shortName(portName(r.dst)) + (!r.enabled ? " OFF" : "");
}

namespace {
// variantes de pose (R2-K) : forme des étiquettes (0 : longue puis courte si aucune place ; 1 : courte d'emblée) et jeu
// de positions le long de la liaison (0 : neuf positions de R2-I ; 1 : onze, jusqu'à 0,12 et 0,88 de la liaison)
// R2-T : loopsLast : les arcs entre opérateurs passent avant les boucles (une boucle a des places hors de l'intervalle
// entre deux ronds, un arc n'en a pas ; cas de « Recursive Stack » dans le réseau de SOUND DESIGN à 1440 x 900)
NetworkLayout layoutVariant(juce::Rectangle<float> content, const std::vector<Route>& routes, int form, int positions, bool loopsLast = false) {
  NetworkLayout L;
  L.content = content;
  const auto a = content.reduced(16.0f);
  // WT à gauche, BUS à droite, OP1..OP4 en colonne centrale (CROSS au centre de la lecture)
  L.nodes[kNodeWT] = {a.getX(), a.getCentreY()};
  L.nodes[kNodeBUS] = {a.getRight(), a.getCentreY()};
  for (int k = 0; k < 4; ++k) L.nodes[static_cast<size_t>(1 + k)] = {a.getCentreX(), a.getY() + a.getHeight() * static_cast<float>(k) / 3.0f};
  L.moreBox = juce::Rectangle<float>(content.getRight() - 28.0f, content.getBottom() - NetworkLayout::kLabelH, 28.0f, NetworkLayout::kLabelH);
  std::vector<int> side(routes.size(), 0);  // arcs entre opérateurs : +1 à droite de l'axe, -1 à gauche
  for (size_t i = 0; i < routes.size(); ++i) {
    const auto& rt = routes[i];
    const int dn = portNode(rt.dst);
    NetworkLayout::Link lk;
    lk.from = L.nodes[static_cast<size_t>(rt.src)];
    lk.to = L.nodes[static_cast<size_t>(dn)];
    const auto mid = (lk.from + lk.to) * 0.5f;
    if (rt.src == dn) {
      lk.loop = true;
      lk.loopBox = {lk.from.x + 8.0f, lk.from.y - 16.0f, 16.0f, 16.0f};
      lk.ctrl = mid;
    } else if (std::abs(lk.from.x - lk.to.x) < 0.5f) {
      // deux opérateurs : arc de flèche 7 px (voisins) ou qui contourne les ronds sautés (18 px, puis 27 px)
      const int span = std::abs(rt.src - dn);
      const float dev = span <= 1 ? 7.0f : NetworkLayout::kNodeRadius + 5.0f + 9.0f * static_cast<float>(span - 2);
      side[i] = rt.src > dn ? 1 : -1;
      lk.ctrl = mid + juce::Point<float>(2.0f * dev * static_cast<float>(side[i]), 0.0f);
    } else {
      lk.ctrl = mid + juce::Point<float>(0.0f, rt.src < dn ? -14.0f : 14.0f);  // tracé 0.4.1
    }
    L.links.push_back(lk);
  }
  // ---- étiquettes : première place libre parmi des candidats le long de la liaison ; sinon aucune (compteur « +N »)
  const auto font = uiFont(NetworkLayout::kLabelPx);
  const auto hitsNode = [&L](juce::Rectangle<float> b) {
    const float rr = NetworkLayout::kNodeRadius + 2.0f;
    for (const auto& c : L.nodes) {
      const float dx = std::max({b.getX() - c.x, 0.0f, c.x - b.getRight()}), dy = std::max({b.getY() - c.y, 0.0f, c.y - b.getBottom()});
      if (dx * dx + dy * dy < rr * rr) return true;
    }
    return false;
  };
  const auto isFree = [&](juce::Rectangle<float> b) {
    if (!content.contains(b) || hitsNode(b) || b.intersects(L.moreBox)) return false;
    for (const auto& l : L.labels)
      if (l.box.expanded(2.0f).intersects(b)) return false;
    return true;
  };
  static constexpr float kTAll[] = {0.5f, 0.42f, 0.58f, 0.34f, 0.66f, 0.26f, 0.74f, 0.18f, 0.82f, 0.12f, 0.88f};
  const std::vector<float> kT(std::begin(kTAll), std::begin(kTAll) + (positions == 0 ? 9 : 11));
  // deux passes : d'abord les liaisons entre opérateurs et les boucles (peu de places possibles, près de la colonne
  // centrale), puis les liaisons avec WT (longues courbes, beaucoup de places) ; dans chaque passe, ordre des routes
  std::vector<size_t> order;
  if (!loopsLast) {
    for (int pass = 0; pass < 2; ++pass)
      for (size_t i = 0; i < routes.size(); ++i)
        if ((L.links[i].loop || side[i] != 0) == (pass == 0)) order.push_back(i);
  } else {
    for (size_t i = 0; i < routes.size(); ++i)
      if (side[i] != 0) order.push_back(i);
    for (size_t i = 0; i < routes.size(); ++i)
      if (L.links[i].loop) order.push_back(i);
    for (size_t i = 0; i < routes.size(); ++i)
      if (!L.links[i].loop && side[i] == 0) order.push_back(i);
  }
  for (const size_t i : order) {
   bool done = false;
   for (int f = form; f < 2 && !done; ++f) {  // forme longue, puis forme courte (R2-K)
    const auto& lk = L.links[i];
    const auto text = f == 0 ? networkLinkText(routes[i]) : networkLinkTextShort(routes[i]);
    const float w = std::ceil(juce::GlyphArrangement::getStringWidth(font, text)) + 8.0f, h = NetworkLayout::kLabelH;
    std::vector<juce::Rectangle<float>> cand;
    const auto centred = [w, h](juce::Point<float> p) { return juce::Rectangle<float>(p.x - w * 0.5f, p.y - h * 0.5f, w, h); };
    if (lk.loop) {
      const auto c = lk.loopBox.getCentre();
      cand.push_back({lk.loopBox.getRight() + 3.0f, c.y - h * 0.5f, w, h});
      cand.push_back({c.x - w * 0.5f, lk.loopBox.getY() - 3.0f - h, w, h});
      cand.push_back({lk.from.x - NetworkLayout::kNodeRadius - 3.0f - w, c.y - h * 0.5f, w, h});
      cand.push_back({lk.loopBox.getRight() + 3.0f, c.y + h * 0.5f + 2.0f, w, h});
    } else {
      // places candidates, toujours contre la liaison (à 5 px au plus de sa courbe), de la plus naturelle à la moins
      // naturelle : d'abord tous les points pour une même pose, puis la pose suivante
      const auto poses = [&](juce::Point<float> p) {
        std::vector<juce::Rectangle<float>> v;
        const juce::Rectangle<float> right(p.x + 4.0f, p.y - h * 0.5f, w, h), left(p.x - 4.0f - w, p.y - h * 0.5f, w, h);
        const juce::Rectangle<float> above(p.x - w * 0.5f, p.y - 3.0f - h, w, h), below(p.x - w * 0.5f, p.y + 3.0f, w, h);
        if (side[i] > 0) v = {right, centred(p), right.translated(0.0f, -h * 0.5f - 2.0f), right.translated(0.0f, h * 0.5f + 2.0f), above, below};        // arc à droite de l'axe
        else if (side[i] < 0) v = {left, centred(p), left.translated(0.0f, -h * 0.5f - 2.0f), left.translated(0.0f, h * 0.5f + 2.0f), above, below};  // arc à gauche
        else v = {centred(p), above, below, right, left, above.translated(w * 0.5f + 4.0f, 0.0f), above.translated(-w * 0.5f - 4.0f, 0.0f), below.translated(w * 0.5f + 4.0f, 0.0f),
                  below.translated(-w * 0.5f - 4.0f, 0.0f)};  // liaison avec WT
        return v;
      };
      const size_t nPoses = poses(lk.at(0.5f)).size();
      for (size_t k = 0; k < nPoses; ++k)
        for (const float t : kT) cand.push_back(poses(lk.at(t))[k]);
    }
    for (const auto& b : cand)
      if (isFree(b)) {
        L.labels.push_back({static_cast<int>(i), text, b});
        done = true;
        break;
      }
   }
   if (!done) ++L.unlabelled;
  }
  return L;
}
}  // namespace

// R2-I (INC-04) ; R2-K (K-7) : la pose de R2-I (formes longues, neuf positions) est gardée si elle étiquette tout ; sinon la
// variante qui laisse le moins de liaisons sans étiquette (à égalité, la première dans l'ordre : longues avant courtes)
// R2-T : puis les mêmes variantes, boucles après les arcs (une pose qui étiquetait déjà tout ne change pas)
NetworkLayout computeNetworkLayout(juce::Rectangle<float> content, const std::vector<Route>& routes) {
  NetworkLayout best = layoutVariant(content, routes, 0, 0);
  for (const bool loopsLast : {false, true})
    for (const auto& [form, positions] : {std::pair<int, int>{0, 0}, {0, 1}, {1, 0}, {1, 1}}) {
      if (best.unlabelled == 0) return best;
      if (!loopsLast && form == 0 && positions == 0) continue;  // déjà calculée
      auto v = layoutVariant(content, routes, form, positions, loopsLast);
      if (v.unlabelled < best.unlabelled) best = std::move(v);
    }
  return best;
}

const NetworkLayout& NetworkView::layout() const {
  const auto content = sbd::r2::hudMountContent(getLocalBounds());
  if (!layoutValid_ || content != layout_.content || routes_ != layoutRoutes_) {
    layout_ = computeNetworkLayout(content, routes_);
    layoutRoutes_ = routes_;
    layoutValid_ = true;
  }
  return layout_;
}

void NetworkView::paint(juce::Graphics& g) {
  // monture Cybernetic HUD R1 (DB2-05) ; graphe 0.4.1 conservé dans la zone de contenu
  sbd::r2::HudMount mt;
  mt.day = day::active(*this);
  mt.domain = sbd::r2::Domain::Cross;
  mt.title = juce::String::fromUTF8("FM / CROSS NETWORK");
  // R2-C : dans une colonne étroite (plaque FM de PERFORMANCE en STANDARD), le titre complet serait tronqué : libellé validé
  // du même afficheur dans le moniteur (perf.monitor.net)
  if (getWidth() < 230) mt.title = nomenclatureText("perf.monitor.net", nomen::kOut, "RESEAU");
  mt.source = sourceText();
  mt.natures = act_ ? std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Eff, sbd::r2::HudNature::State}
                    : std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base, sbd::r2::HudNature::State};
  mt.flat = flat_;
  sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  // R2-I (INC-04) : géométrie et étiquettes calculées hors du rendu (computeNetworkLayout), gardées tant que le graphe et
  // la taille ne changent pas
  const auto& L = layout();
  const auto colourOf = [](const Route& rt) {
    if (!rt.enabled) return col::text.withAlpha(0.45f);
    const int slot = routeSlot(rt.src, rt.dst);
    return (slot >= 0 ? routeSlotInfo(slot).kind : RouteKind::Internal) == RouteKind::Internal ? col::fm : col::cross;
  };
  for (size_t i = 0; i < routes_.size() && i < L.links.size(); ++i) {
    const auto& rt = routes_[i];
    const auto& lk = L.links[i];
    const int slot = routeSlot(rt.src, rt.dst);
    const float d = std::fabs(slot >= 0 && rt.enabled ? depth_[static_cast<size_t>(slot)] : 0.0f), gn = slot >= 0 ? gain_[static_cast<size_t>(slot)] : 0.0f;
    g.setColour(colourOf(rt).withAlpha(rt.enabled ? 0.25f + 0.75f * juce::jlimit(0.0f, 1.0f, gn) : 0.35f));
    const float th = 1.0f + std::min(d, 4.0f);
    if (lk.loop) {
      g.drawEllipse(lk.loopBox, th);
    } else {
      juce::Path p;
      p.startNewSubPath(lk.from);
      p.quadraticTo(lk.ctrl, lk.to);
      if (rt.cls == CausalClass::Delayed || !rt.enabled) {
        const float dash[2] = {rt.enabled ? 5.0f : 1.5f, 4.0f};
        juce::Path dashed;
        juce::PathStrokeType(th).createDashedStroke(dashed, p, dash, 2);
        g.fillPath(dashed);
      } else {
        g.strokePath(p, juce::PathStrokeType(th));
      }
    }
  }
  for (int n = 0; n < kNumNodes; ++n) {
    const auto p = L.nodes[static_cast<size_t>(n)];
    const float rr = NetworkLayout::kNodeRadius;
    g.setColour(n == kNodeWT ? col::wt : (n == kNodeBUS ? col::cross : col::fm));
    g.fillEllipse(p.x - rr, p.y - rr, 2.0f * rr, 2.0f * rr);
    g.setColour(col::display);
    g.setFont(sans(10.0f, true));
    g.drawText(nodeName(n), juce::Rectangle<float>(p.x - rr, p.y - 7, 2.0f * rr, 14), juce::Justification::centred);
  }
  // étiquettes par-dessus les liaisons et jamais sous un rond : plaque sombre, filet à la couleur de la liaison
  g.setFont(uiFont(NetworkLayout::kLabelPx));
  for (const auto& lb : L.labels) {
    const auto c = colourOf(routes_[static_cast<size_t>(lb.route)]);
    g.setColour(col::display.withAlpha(0.92f));
    g.fillRoundedRectangle(lb.box, 3.0f);
    g.setColour(c.withAlpha(0.60f));
    g.drawRoundedRectangle(lb.box.reduced(0.5f), 3.0f, 1.0f);
    g.setColour(col::text);
    g.drawText(lb.text, lb.box, juce::Justification::centred, false);
  }
  if (editable() && hover_ >= 0 && hover_ < static_cast<int>(routes_.size())) {  // O-3 : profondeur sur l'étiquette survolée
    const auto b = hoverBox();
    const auto& r = routes_[static_cast<size_t>(hover_)];
    const int slot = routeSlot(r.src, r.dst);
    if (!b.isEmpty() && slot >= 0) {
      const auto id = routeSlotInfo(slot).depthParam;
      juce::String name;
      for (const auto& lb : L.labels)
        if (lb.route == hover_) name = lb.text;
      const auto c = colourOf(r);
      g.setColour(col::display);
      g.fillRoundedRectangle(b, 3.0f);
      g.setColour(c);
      g.drawRoundedRectangle(b.reduced(0.5f), 3.0f, 1.4f);
      g.setColour(col::text);
      g.setFont(uiFont(NetworkLayout::kLabelPx));
      g.drawText(name + juce::String::fromUTF8(" \xc2\xb7 ") + displayValue(id, proc_.parameters().base(idx(id))), b.withTrimmedLeft(4.0f).withTrimmedRight(14.0f),
                 juce::Justification::centredLeft, false);
      g.setColour(c);
      g.drawText(juce::String::fromUTF8("\xe2\x86\x95"), b.withLeft(b.getRight() - 14.0f), juce::Justification::centred, false);
    }
  }
  if (dragging_ && dragFrom_ >= 0) {  // O-3 : liaison en cours de tirage, cible permise allumée
    const auto from = L.nodes[static_cast<size_t>(dragFrom_)];
    const auto accent = dragFrom_ == kNodeWT || dragOver_ == kNodeWT || dragFrom_ == kNodeBUS ? col::cross : col::fm;
    if (dragOver_ >= 0 && dragPort_ >= 0) {
      const auto to = L.nodes[static_cast<size_t>(dragOver_)];
      const float rr = NetworkLayout::kNodeRadius;
      g.setColour(accent.withAlpha(0.25f));
      g.fillEllipse(to.x - rr - 6.0f, to.y - rr - 6.0f, 2.0f * rr + 12.0f, 2.0f * rr + 12.0f);
      g.setColour(accent);
      g.drawEllipse(to.x - rr - 3.0f, to.y - rr - 3.0f, 2.0f * rr + 6.0f, 2.0f * rr + 6.0f, 1.8f);
    }
    juce::Path p, d;
    p.startNewSubPath(from);
    p.lineTo(dragPos_);
    const float dash[2] = {5.0f, 4.0f};
    juce::PathStrokeType(1.6f).createDashedStroke(d, p, dash, 2);
    g.setColour(accent.withAlpha(dragPort_ >= 0 || dragOver_ < 0 ? 0.95f : 0.4f));
    g.fillPath(d);
  }
  if (L.unlabelled > 0) {  // liaisons sans place libre pour leur étiquette (liste complète : ENGINEERING › NETWORK)
    g.setColour(col::dim);
    g.setFont(mono(tok::fontMicro, true));
    g.drawText("+" + juce::String(L.unlabelled), L.moreBox, juce::Justification::centredRight, false);
  }
}

// ================================================================ sélecteur de mode (SYNAPTIC TRACK, segments)
ModeSelector::ModeSelector() {
  setWantsKeyboardFocus(true);
  setTitle(juce::String::fromUTF8("Monitor: display mode"));
}
sbd::r2::TrackView ModeSelector::view() const {
  sbd::r2::TrackView v;
  v.mode = sbd::r2::TrackMode::Segments;
  v.domain = sbd::r2::Domain::Neutral;
  // R2-I (INC-03, essai en main du 2026-12-02) : le réseau n'est plus dans le MONITOR (doublon du cadre FM ; il reste aussi
  // dans ENGINEERING › NETWORK)
  // R2-J (INC-02) : l'afficheur XY n'est plus dans le MONITOR non plus (doublon de celui de WAVETABLE)
  v.options = {nomenclatureText("perf.monitor.scope", nomen::kOut, "SCOPE"), nomenclatureText("perf.monitor.spectrum", nomen::kOut, "SPECTRE")};
  v.index = index_;
  v.hover = hover_;
  v.focus = sbd::ui::focusShown(*this, false);
  // R2-C : aucun libellé tronqué. Segments égaux (R1) s'ils tiennent tous ; sinon segments proportionnels au libellé si
  // la piste est assez large (colonne HUD de 268 px) ; sinon liste R1 (mode affiché et rang ; clic : menu ; flèches
  // inchangées), en COMPACT.
  const auto f = sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true);
  const auto fits = [&] {
    for (int k = 0; k < v.options.size(); ++k)
      if (juce::GlyphArrangement::getStringWidth(f, v.options[k]) > sbd::r2::trackSegment(getLocalBounds(), v, k).getWidth() - 6.0f) return false;
    return true;
  };
  if (!fits()) {
    v.fitted = true;
    if (!fits()) {
      v.fitted = false;
      v.mode = sbd::r2::TrackMode::List;
      v.hover = hover_ >= 0 ? 0 : -1;
    }
  }
  return v;
}
void ModeSelector::setIndex(int k) {
  if (k != index_) {
    index_ = k;
    repaint();
  }
}
bool ModeSelector::listMode() const { return view().mode == sbd::r2::TrackMode::List; }
bool ModeSelector::fittedMode() const { return view().fitted; }
juce::Rectangle<float> ModeSelector::segmentBox(int k) const { return sbd::r2::trackSegment(getLocalBounds(), view(), k); }
void ModeSelector::paint(juce::Graphics& g) {
  if (day::active(*this)) day::track(g,getLocalBounds(),view(),day::titanium);
  else sbd::r2::paintTrack(g,getLocalBounds(),view());
}
void ModeSelector::mouseDown(const juce::MouseEvent& e) {
  if (view().mode == sbd::r2::TrackMode::List) {
    juce::PopupMenu menu;
    const auto v = view();
    for (int k = 0; k < v.options.size(); ++k) menu.addItem(k + 1, v.options[k], true, k == index_);
    juce::Component::SafePointer<ModeSelector> safe(this);
    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withMinimumWidth(getWidth()), [safe](int r) {
      if (safe == nullptr || r <= 0) return;
      safe->setIndex(r - 1);
      if (safe->onChange) safe->onChange(r - 1);
    });
    return;
  }
  for (int k = 0; k < kModes; ++k)
    if (segmentBox(k).contains(e.position)) {
      setIndex(k);
      if (onChange) onChange(k);
    }
}
void ModeSelector::mouseMove(const juce::MouseEvent& e) {
  int h = -1;
  if (view().mode == sbd::r2::TrackMode::List) h = 0;
  else
    for (int k = 0; k < kModes; ++k)
      if (segmentBox(k).contains(e.position)) h = k;
  if (h != hover_) {
    hover_ = h;
    repaint();
  }
}
void ModeSelector::mouseExit(const juce::MouseEvent&) {
  if (hover_ != -1) {
    hover_ = -1;
    repaint();
  }
}
bool ModeSelector::keyPressed(const juce::KeyPress& k) {
  int d = 0;
  if (k.getKeyCode() == juce::KeyPress::rightKey) d = 1;
  if (k.getKeyCode() == juce::KeyPress::leftKey) d = -1;
  if (d == 0) return false;
  setIndex((index_ + d + kModes) % kModes);
  if (onChange) onChange(index_);
  return true;
}

MonitorPanel::MonitorPanel(SubdestrucktProcessor& p) : scope_(p) {
  modes_.onChange = [this](int k) { show(k); };
  help::tag(scope_, "ui.perf.monitor", help::Gest::Enlarge, "MONITOR");  // R2-P (texte validé le 2026-12-05 à 1 h 40) ; R2-T : geste (23 h 00)
  addAndMakeVisible(modes_);
  addAndMakeVisible(scope_);
  show(0);
}

void MonitorPanel::show(int k) {
  k = juce::jlimit(0, ModeSelector::kModes - 1, k);
  mode_ = k;
  modes_.setIndex(k);
  scope_.setSpectrum(k == 1);
}

void MonitorPanel::refresh() {
  scope_.refresh();
}

void MonitorPanel::resized() {
  if (header_) {  // R2-J : sélecteur dans la ligne du titre de la plaque, oscilloscope sur tout le reste
    auto r = getLocalBounds();
    modes_.setBounds(r.removeFromTop(26).withTrimmedLeft(titleW_).reduced(4, 2));
    scope_.setBounds(r.reduced(6, 2).withTrimmedBottom(4));
    return;
  }
  auto r = getLocalBounds().reduced(4);
  modes_.setBounds(r.removeFromTop(26));
  r.removeFromTop(4);
  scope_.setBounds(r);
}

void MonitorPanel::paint(juce::Graphics& g) {
  if (header_) return;  // la plaque porte le fond et le titre
  g.setColour(col::panel);
  g.fillRoundedRectangle(getLocalBounds().toFloat(), 4.0f);
}

}  // namespace sbd::ui
