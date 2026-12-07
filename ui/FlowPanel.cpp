// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03b) — SIGNAL FLOW de production. Contrat : FlowPanel.h.
#include "ui/FlowPanel.h"

#include <cmath>
#include <cstring>

#include "ui/DisplayPrefs.h"
#include "ui/day/DayStyle.h"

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

// Workflow presentation uses the very same ordered Data and stable stage identities.
// It adds no signal-level estimate: stage markers remain published Effective values.
fl::Scene workflowScene(juce::Rectangle<float> area, const fl::Data& d, fl::Mode mode) {
  fl::Scene s;
  s.area = area;
  s.mode = mode;
  const bool live = mode == fl::Mode::Reactive && d.live;
  const auto ink = juce::Colour(0xffedf2f4);
  const float gap = area.getWidth() >= 1100.0f ? 20.0f : 12.0f;
  const float cell = (area.getWidth() - 9.0f * gap) / 10.0f;
  const float em = area.getWidth() >= 1100.0f ? 14.0f : 12.0f;
  const float yTop = area.getY() + 34.0f, yBottom = yTop + 46.0f, yMid = yTop + 23.0f;
  const auto boxAt = [&](int col, float y, float h = 36.0f) {
    return juce::Rectangle<float>(area.getX() + float(col) * (cell + gap), y, cell, h);
  };
  const auto text = [&](juce::Rectangle<float> r, const juce::String& value, float size, bool bold, fl::Layer layer = fl::Layer::Structure, const char* source = "registry") {
    fl::Item t;
    t.kind = fl::Item::Kind::Text; t.box = r; t.clip = r; t.text = value; t.size = size; t.bold = bold; t.colour = ink; t.layer = layer; t.source = source;
    s.items.push_back(t);
  };
  const auto box = [&](juce::Rectangle<float> r, const juce::String& label, juce::Colour accent, int stage = -1, bool off = false) {
    fl::Item b;
    b.kind = fl::Item::Kind::Box; b.box = r; b.colour = accent; b.stage = stage; b.on = off;
    s.items.push_back(b);
    text(r.reduced(5.0f, 2.0f), label, em, true);
  };
  const auto link = [&](juce::Point<float> from, juce::Point<float> to) {
    fl::Item l;
    l.kind = fl::Item::Kind::Link; l.colour = ink.withAlpha(0.8f); l.pts = {from, to}; s.items.push_back(l);
  };
  const auto next = [&](juce::Rectangle<float> a, juce::Rectangle<float> b) { link({a.getRight() + 2.0f, a.getCentreY()}, {b.getX() - 3.0f, b.getCentreY()}); };
  text(area.withWidth(std::min(460.0f, area.getWidth() * 0.48f)).withHeight(25.0f), juce::String::fromUTF8("SIGNAL FLOW — ORDRE RÉEL"), 17.0f, true);
  text(area.withX(area.getRight() - 400.0f).withWidth(400.0f).withHeight(25.0f), "Clic sur FLT / DST : choix du type", 12.0f, false);
  for (int ch = 0; ch < 3; ++ch) {
    const auto& stages = ch == 0 ? d.wt : ch == 1 ? d.fm : d.gl;
    const auto colour = ch == 0 ? day::cyan : ch == 1 ? day::orange : ink;
    const float y = ch == 0 ? yTop : ch == 1 ? yBottom : yMid;
    if (ch < 2) box(boxAt(0, y), ch == 0 ? "WT" : "FM", colour);
    for (int k = 0; k < 3; ++k) {
      const auto& st = stages[static_cast<size_t>(k)];
      const int slot = st.slot == "FLT" ? 0 : st.slot == "DST1" ? 1 : 2;
      const auto r = boxAt((ch < 2 ? 1 : 5) + k, y);
      box(r, st.slot + "  " + st.type, colour.withAlpha(st.off ? 0.45f : 0.9f), ch * 3 + slot, st.off);
      if (ch < 2 || k > 0) next(boxAt((ch < 2 ? 0 : 4) + k, y), r);
      if (live && !st.off && st.eff) {
        fl::Item marker;
        marker.kind = fl::Item::Kind::Bar; marker.layer = fl::Layer::Activity; marker.box = r.reduced(7.0f, 0).withY(r.getBottom() - 5.0f).withHeight(2.0f);
        marker.colour = day::cyan; marker.value = *st.eff; marker.param = st.effParam; marker.source = "T-11 effective"; s.items.push_back(marker);
      }
    }
  }
  const char* modes[] = {"MIX", "XFADE", "RING", "AM"};
  const auto cross = boxAt(4, yMid - 7.0f, 50.0f);
  box(cross, "CROSS AUDIO\n" + juce::String(modes[juce::jlimit(0, 3, d.crossMode)]), day::violet);
  next(boxAt(3, yTop), cross); next(boxAt(3, yBottom), cross); next(cross, boxAt(5, yMid));
  box(boxAt(8, yMid), "GAIN\n" + juce::String(d.outGainDb, 1) + " dB", ink);
  box(boxAt(9, yMid), juce::String("OUTPUT\nLIM ") + (d.limiter ? "ON" : "OFF"), ink);
  next(boxAt(7, yMid), boxAt(8, yMid)); next(boxAt(8, yMid), boxAt(9, yMid));
  const auto footer = area.withY(yBottom + 40.0f).withHeight(20.0f);
  text(footer.withWidth(area.getWidth() * 0.47f), "WT / FM en parallele, apres AMP et BALANCE  " + juce::String(d.balance, 2), 11.5f, false);
  const auto output = footer.withX(area.getX() + area.getWidth() * 0.49f).withWidth(area.getWidth() * 0.51f);
  if (live) {
    const float peak = d.peakHoldDb.value_or(d.peakDb);
    text(output, "Sortie " + juce::String(peak, 1) + " dBFS" + (d.peakHoldDb ? " HOLD" : "") + " / " + d.transport + " / " + d.execution, 11.5f, false, fl::Layer::Activity, "T-17 peak / T-18 state");
  } else {
    text(output, "Chaine globale apres CROSS AUDIO / " + (mode == fl::Mode::Off ? juce::String("affichage reactif OFF") : d.unavailable), 11.5f, false, fl::Layer::States, "display state");
  }
  return s;
}

void paintWorkflow(juce::Graphics& g, const fl::Scene& scene, fl::Pass pass) {
  fl::Scene standard = scene;
  standard.items.clear();
  for (const auto& item : scene.items) {
    const bool activity = item.layer == fl::Layer::Activity;
    if ((pass == fl::Pass::Activity) != activity) continue;
    if (item.kind == fl::Item::Kind::Box) {
      g.setGradientFill(juce::ColourGradient(juce::Colour(0xff61737e), item.box.getX(), item.box.getY(), juce::Colour(0xff3e505b), item.box.getRight(), item.box.getBottom(), false));
      g.fillRoundedRectangle(item.box, 8.0f);
      g.setColour(item.colour);
      g.drawRoundedRectangle(item.box.reduced(1.0f), 8.0f, 2.0f);
      if (item.on) {
        juce::Graphics::ScopedSaveState save(g);
        g.reduceClipRegion(item.box.reduced(3.0f).toNearestInt());
        g.setColour(juce::Colours::white.withAlpha(0.10f));
        for (float x = item.box.getX() - item.box.getHeight(); x < item.box.getRight(); x += 8.0f)
          g.drawLine(x, item.box.getBottom(), x + item.box.getHeight(), item.box.getY(), 1.0f);
      }
    } else if (item.kind == fl::Item::Kind::Text) {
      g.setColour(item.colour); g.setFont(uiFont(item.size, item.bold));
      g.drawFittedText(item.text, item.box.toNearestInt(), juce::Justification::centred, item.text.containsChar('\n') ? 2 : 1, 0.9f);
    } else standard.items.push_back(item);
  }
  fl::paintFlow(g, standard, pass);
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
  workflow_ = day::workflow(*this) && getHeight() >= 150;
  auto sc = workflow_ ? workflowScene(getLocalBounds().toFloat().reduced(18.0f, 8.0f), data_, mode) : fl::flowScene(content().toFloat(), data_, mode);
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
    if (workflow_) {
      auto r = getLocalBounds().toFloat().reduced(1.0f);
      gg.setGradientFill(juce::ColourGradient(juce::Colour(0xff506773), r.getX(), r.getY(), juce::Colour(0xff354852), r.getRight(), r.getBottom(), false));
      gg.fillRoundedRectangle(r, 9.0f);
      gg.setColour(juce::Colour(0xffdce2e6)); gg.drawRoundedRectangle(r.reduced(1.0f), 9.0f, 1.5f);
      paintWorkflow(gg, scene_, fl::Pass::Static);
      return getLocalBounds().toFloat();
    }
    OpticalDisplay::paint(gg);
    fl::paintFlow(gg, scene_, fl::Pass::Static);
    return getLocalBounds().toFloat();
  });
  if (workflow_) paintWorkflow(g, scene_, fl::Pass::Activity);
  else fl::paintFlow(g, scene_, fl::Pass::Activity);
}

}  // namespace sbd::ui
