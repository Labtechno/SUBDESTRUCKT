// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03b) — SIGNAL FLOW de production. Contrat : FlowPanel.h.
#include "ui/FlowPanel.h"

#include <cmath>
#include <cstring>

#include "ui/DisplayPrefs.h"

namespace sbd::ui {

namespace fl = sbd::r2::flow;

namespace {

std::vector<sbd::r2::HudNature> naturesOf(fl::Mode m) {
  if (m == fl::Mode::Reactive) return {sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff, sbd::r2::HudNature::Meas, sbd::r2::HudNature::State};
  return {sbd::r2::HudNature::Base, sbd::r2::HudNature::State};
}

juce::Rectangle<float> boundsOf(const fl::Item& it) {
  auto r = it.box;
  if (!it.pts.empty()) {
    r = juce::Rectangle<float>(it.pts.front(), it.pts.front());
    for (const auto& p : it.pts) r = r.getUnion(juce::Rectangle<float>(p, p));
  }
  return r.expanded(it.kind == fl::Item::Kind::Glow ? 4.0f : 1.5f);
}

bool differs(const fl::Item& a, const fl::Item& b) {
  if (a.box != b.box || a.text != b.text || a.on != b.on || a.colour != b.colour || std::abs(a.value - b.value) > 1e-4f) return true;
  for (size_t k = 0; k < 3; ++k)
    if (std::abs(a.values[k] - b.values[k]) > 1e-4f) return true;
  return false;
}

}  // namespace

FlowPanel::FlowPanel(UiContext& ctx, juce::String title, juce::String tap) : OpticalDisplay(std::move(title), std::move(tap)), ctx_(ctx) {
  setHud(sbd::r2::Domain::Neutral, naturesOf(mode_));
}

void FlowPanel::tick() { rebuild(false); }

void FlowPanel::resized() { rebuild(true); }

void FlowPanel::rebuild(bool force) {
  const auto mode = DisplayPrefs::reactive() ? fl::Mode::Reactive : fl::Mode::Off;
  data_ = reader_.read(ctx_.proc, ctx_.watch);
  if (data_.live && ctx_.peakHold.live) data_.peakHoldDb = ctx_.peakHold.value();  // R2-I (INC-10) : même crête tenue que la barre du haut
  auto sc = fl::flowScene(content().toFloat(), data_, mode);
  const auto sig = fl::staticSignature(sc);
  lastZones_.clear();
  if (force || !built_ || sig != staticSig_ || mode != mode_) {  // structure, état, mode ou taille : tout est redessiné
    if (mode != mode_ || !built_) setHud(sbd::r2::Domain::Neutral, naturesOf(mode));
    mode_ = mode;
    staticSig_ = sig;
    staticKey_ = juce::String::toHexString(static_cast<juce::int64>(sig));
    scene_ = std::move(sc);
    built_ = true;
    ++full_;
    lastZones_.push_back(getLocalBounds());
    repaint();
    return;
  }
  // activité : mêmes éléments aux mêmes places (structure inchangée) ; seules les zones des éléments changés sont invalidées
  std::vector<const fl::Item*> a, b;
  for (const auto& it : scene_.items)
    if (it.layer == fl::Layer::Activity) a.push_back(&it);
  for (const auto& it : sc.items)
    if (it.layer == fl::Layer::Activity) b.push_back(&it);
  bool same = a.size() == b.size();
  for (size_t k = 0; same && k < a.size(); ++k) same = a[k]->kind == b[k]->kind && std::strcmp(a[k]->source, b[k]->source) == 0 && a[k]->param == b[k]->param;
  if (!same) {  // un élément d'activité paraît ou disparaît (destination modulée, mesure courante) : tout est redessiné
    scene_ = std::move(sc);
    ++full_;
    lastZones_.push_back(getLocalBounds());
    repaint();
    return;
  }
  const auto local = getLocalBounds();
  for (size_t k = 0; k < a.size(); ++k)
    if (differs(*a[k], *b[k])) {
      const auto z = boundsOf(*a[k]).getUnion(boundsOf(*b[k])).getSmallestIntegerContainer().getIntersection(local);
      if (z.isEmpty()) continue;
      lastZones_.push_back(z);
      ++zones_;
      repaint(z);
    }
  scene_ = std::move(sc);
}

int FlowPanel::stageAt(juce::Point<float> p) const {
  for (const auto& it : scene_.items)
    if (it.kind == fl::Item::Kind::Box && it.stage >= 0 && it.box.contains(p)) return it.stage;
  return -1;
}

juce::Rectangle<float> FlowPanel::stageBox(int stage) const {
  for (const auto& it : scene_.items)
    if (it.kind == fl::Item::Kind::Box && it.stage == stage) return it.box;
  return {};
}

void FlowPanel::mouseMove(const juce::MouseEvent& e) {
  setMouseCursor(onStageClick && stageAt(e.position) >= 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void FlowPanel::mouseDown(const juce::MouseEvent& e) {
  if (!onStageClick) return;
  const int st = stageAt(e.position);
  if (st >= 0) onStageClick(st);
}

void FlowPanel::paint(juce::Graphics& g) {
  if (!built_) {
    OpticalDisplay::paint(g);
    return;
  }
  cache_.paint(g, getLocalBounds(), staticKey_, [this](juce::Graphics& gg) {
    OpticalDisplay::paint(gg);
    fl::paintFlow(gg, scene_, fl::Pass::Static);
    return getLocalBounds().toFloat();
  });
  fl::paintFlow(g, scene_, fl::Pass::Activity);
}

}  // namespace sbd::ui
