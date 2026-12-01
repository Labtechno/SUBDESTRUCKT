#include "Monitors.h"

#include <cmath>
#include <complex>

#include "Components.h"
#include "DesignTokens.h"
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
  sbd::r2::paintHud(g, {spectrum_ ? sbd::r2::HudVariant::Spectrum : sbd::r2::HudVariant::Scope, sbd::r2::Domain::Neutral, hudData(), getLocalBounds()}, &mount_);
}

sbd::r2::DisplayData ScopeView::hudData() const {
  sbd::r2::DisplayData d;
  d.demo = false;
  const double fsHost = proc_.telemetry().hostRate.load();
  const double fsDec = fsHost > 0 ? fsHost / 2.0 : 0.0;  // B2-06 : fréquence inconnue = aucune bande affichée (CD-06)
  d.decimatedRate = static_cast<float>(fsDec);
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
               (fsDec > 0 ? juce::String(fsDec / 2000.0, 1) + " kHz" : juce::String::fromUTF8("fs/4 (host rate unknown)"));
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
  return juce::String::fromUTF8("actual compiled graph; solid = Immediate, dashed = Delayed (T2)") + (act_ ? juce::String() : juce::String::fromUTF8("; configured depths (REACTIVE OFF)"));
}

void NetworkView::paint(juce::Graphics& g) {
  // monture Cybernetic HUD R1 (DB2-05) ; graphe 0.4.1 conservé dans la zone de contenu
  sbd::r2::HudMount mt;
  mt.domain = sbd::r2::Domain::Cross;
  mt.title = juce::String::fromUTF8("FM / CROSS NETWORK");
  // R2-C : dans une colonne étroite (plaque FM de PERFORMANCE en STANDARD), le titre complet serait tronqué : libellé validé
  // du même afficheur dans le moniteur (perf.monitor.net)
  if (getWidth() < 230) mt.title = nomenclatureText("perf.monitor.net", nomen::kOut, "RESEAU");
  mt.source = sourceText();
  mt.natures = act_ ? std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Eff, sbd::r2::HudNature::State}
                    : std::vector<sbd::r2::HudNature>{sbd::r2::HudNature::Base, sbd::r2::HudNature::State};
  mt.flat = flat_;
  auto r = sbd::r2::paintHudMount(g, getLocalBounds(), mt, &mount_);
  auto a = r.reduced(16.0f);
  // WT à gauche, BUS à droite, OP1..OP4 en colonne centrale (CROSS au centre de la lecture)
  std::array<juce::Point<float>, kNumNodes> P;
  P[kNodeWT] = {a.getX(), a.getCentreY()};
  P[kNodeBUS] = {a.getRight(), a.getCentreY()};
  for (int k = 0; k < 4; ++k) P[static_cast<size_t>(1 + k)] = {a.getCentreX(), a.getY() + a.getHeight() * k / 3.0f};
  for (const auto& rt : routes_) {
    const int slot = routeSlot(rt.src, rt.dst);
    const auto from = P[static_cast<size_t>(rt.src)], to = P[static_cast<size_t>(portNode(rt.dst))];
    const float d = std::fabs(slot >= 0 ? depth_[static_cast<size_t>(slot)] : 0.0f), gn = slot >= 0 ? gain_[static_cast<size_t>(slot)] : 0.0f;
    const auto kind = slot >= 0 ? routeSlotInfo(slot).kind : RouteKind::Internal;
    const juce::Colour c = kind == RouteKind::Internal ? col::fm : col::cross;
    g.setColour(c.withAlpha(0.25f + 0.75f * juce::jlimit(0.0f, 1.0f, gn)));
    if (rt.src == portNode(rt.dst)) {
      g.drawEllipse(from.x + 8, from.y - 16, 16, 16, 1.0f + std::min(d, 4.0f));
    } else {
      juce::Path p;
      const auto mid = (from + to) * 0.5f + juce::Point<float>(0.0f, rt.src < portNode(rt.dst) ? -14.0f : 14.0f);
      p.startNewSubPath(from);
      p.quadraticTo(mid, to);
      const float th = 1.0f + std::min(d, 4.0f);
      if (rt.cls == CausalClass::Delayed) {
        const float dash[2] = {5.0f, 4.0f};
        juce::Path dashed;
        juce::PathStrokeType(th).createDashedStroke(dashed, p, dash, 2);
        g.fillPath(dashed);
      } else {
        g.strokePath(p, juce::PathStrokeType(th));
      }
      g.setFont(mono(9.0f));
      g.drawText(juce::String(portName(rt.dst)) + (rt.cls == CausalClass::Delayed ? " D" : " I"), juce::Rectangle<float>(mid.x - 30, mid.y - 6, 60, 12), juce::Justification::centred);
    }
  }
  for (int n = 0; n < kNumNodes; ++n) {
    const auto p = P[static_cast<size_t>(n)];
    g.setColour(n == kNodeWT ? col::wt : (n == kNodeBUS ? col::cross : col::fm));
    g.fillEllipse(p.x - 13, p.y - 13, 26, 26);
    g.setColour(col::display);
    g.setFont(sans(10.0f, true));
    g.drawText(nodeName(n), juce::Rectangle<float>(p.x - 13, p.y - 7, 26, 14), juce::Justification::centred);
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
  v.options = {nomenclatureText("perf.monitor.scope", nomen::kOut, "SCOPE"), nomenclatureText("perf.monitor.spectrum", nomen::kOut, "SPECTRE"),
               nomenclatureText("perf.monitor.xy", nomen::kOut, "XY"), nomenclatureText("perf.monitor.net", nomen::kOut, "RESEAU")};
  v.index = index_;
  v.hover = hover_;
  v.focus = hasKeyboardFocus(false);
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
void ModeSelector::paint(juce::Graphics& g) { sbd::r2::paintTrack(g, getLocalBounds(), view()); }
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
  for (int k = 0; k < 4; ++k)
    if (segmentBox(k).contains(e.position)) {
      setIndex(k);
      if (onChange) onChange(k);
    }
}
void ModeSelector::mouseMove(const juce::MouseEvent& e) {
  int h = -1;
  if (view().mode == sbd::r2::TrackMode::List) h = 0;
  else
    for (int k = 0; k < 4; ++k)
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
  setIndex((index_ + d + 4) % 4);
  if (onChange) onChange(index_);
  return true;
}

MonitorPanel::MonitorPanel(SubdestrucktProcessor& p) : scope_(p), xy_(p), net_(p) {
  modes_.onChange = [this](int k) { show(k); };
  addAndMakeVisible(modes_);
  addAndMakeVisible(scope_);
  addChildComponent(xy_);
  addChildComponent(net_);
  show(0);
}

void MonitorPanel::show(int k) {
  mode_ = k;
  modes_.setIndex(k);
  scope_.setVisible(k <= 1);
  scope_.setSpectrum(k == 1);
  xy_.setVisible(k == 2);
  net_.setVisible(k == 3);
}

void MonitorPanel::refresh() {
  if (mode_ <= 1) scope_.refresh();
  else if (mode_ == 2) xy_.refresh();
  else net_.refresh();
}

void MonitorPanel::resized() {
  auto r = getLocalBounds().reduced(4);
  modes_.setBounds(r.removeFromTop(26));
  r.removeFromTop(4);
  scope_.setBounds(r);
  xy_.setBounds(r);
  net_.setBounds(r);
}

void MonitorPanel::paint(juce::Graphics& g) {
  g.setColour(col::panel);
  g.fillRoundedRectangle(getLocalBounds().toFloat(), 4.0f);
}

}  // namespace sbd::ui
