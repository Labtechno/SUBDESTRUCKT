#include "ui/RandomLinksChanges.h"

#include <algorithm>
#include <map>
#include <vector>

#include "core/StateCodec.h"
#include "ui/Components.h"
#include "ui/day/DayStyle.h"
#include "ui/r2/R2Style.h"

namespace sbd::ui {
namespace {
juce::String u8(const char* s) { return juce::String::fromUTF8(s); }
enum class Change { Added, Removed, Modified };
struct ChangeRow {
  Change kind = Change::Modified;
  int network = 0;  // FM, CROSS, MODULATION
  juce::String beforeSource, beforeDest, afterSource, afterDest, beforeValue, afterValue, detail;
  bool reconnected() const { return beforeSource != afterSource || beforeDest != afterDest; }
  juce::String path(bool before) const {
    return (before ? beforeSource : afterSource) + u8(" → ") + (before ? beforeDest : afterDest);
  }
  juce::String values() const {
    if (kind == Change::Added) return afterValue;
    if (kind == Change::Removed) return beforeValue;
    return beforeValue + u8(" → ") + afterValue;
  }
  juce::String text() const {
    const char* names[] = {"FM", "CROSS", "MODULATION"};
    const auto action = kind == Change::Added ? u8("Ajoutée") : kind == Change::Removed ? u8("Retirée") : u8("Modifiée");
    auto route = kind == Change::Removed ? path(true) : path(false);
    if (kind == Change::Modified && reconnected()) route = u8("Avant : ") + path(true) + u8(" ; après : ") + path(false);
    return action + " · " + names[network] + " · " + route + " · " + values() + (detail.isEmpty() ? juce::String() : " · " + detail);
  }
};

juce::Colour accent(int network) { return network == 0 ? day::orange : network == 1 ? day::cyan : day::violet; }

class Row final : public juce::Component, public juce::SettableTooltipClient {
 public:
  explicit Row(ChangeRow row) : row_(std::move(row)) {
    setTitle(row_.text());
    setDescription(u8("Modification constatée lors du dernier tirage. Lecture seule."));
    setTooltip(row_.text());
    setAccessible(true);
  }
  const ChangeRow& data() const { return row_; }
  int heightFor(int width) const {
    if (row_.kind == Change::Modified && row_.reconnected()) return (width < 540 ? 78 : 56) + (row_.detail.isEmpty() ? 0 : 22);
    return width < 540 || row_.detail.isNotEmpty() ? 56 : 36;
  }
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::listItem);
  }
  void paint(juce::Graphics& g) override {
    auto r = getLocalBounds().toFloat().reduced(5, 0);
    const auto col = accent(row_.network);
    g.setColour(day::ceramic.withAlpha(0.10f));
    g.drawHorizontalLine(getHeight() - 1, 5, getWidth() - 5);
    g.setColour(col);
    g.setFont(sbd::r2::labelFont(14, true));
    const auto mark = row_.kind == Change::Added ? "+" : row_.kind == Change::Removed ? u8("−") : u8("Δ");
    g.drawText(mark, r.removeFromLeft(22), juce::Justification::centred, false);
    const char* names[] = {"FM", "CROSS", "MOD"};
    g.setFont(sbd::r2::labelFont(11, true));
    g.drawText(names[row_.network], r.removeFromLeft(44), juce::Justification::centredLeft, false);
    r.removeFromLeft(3);
    const bool rewired = row_.kind == Change::Modified && row_.reconnected();
    const bool narrow = getWidth() < 540;
    if (rewired) {
      auto top = r.removeFromTop(25);
      drawPath(g, top.withTrimmedRight(narrow ? 0 : 140), row_.beforeSource, row_.beforeDest, day::ceramic.withAlpha(0.65f));
      if (!narrow) drawValue(g, top.removeFromRight(136), row_.beforeValue);
      auto bottom = r.removeFromTop(25);
      drawPath(g, bottom.withTrimmedRight(narrow ? 0 : 140), row_.afterSource, row_.afterDest, day::ceramic);
      if (!narrow) drawValue(g, bottom.removeFromRight(136), row_.afterValue);
      else drawValue(g, r.removeFromTop(23), row_.values());
      if (row_.detail.isNotEmpty()) drawValue(g, r.withHeight(22), row_.detail);
    } else {
      auto main = (narrow || row_.detail.isNotEmpty()) ? r.removeFromTop(28) : r;
      if (!narrow) drawValue(g, main.removeFromRight(154), row_.values());
      drawPath(g, main, row_.kind == Change::Removed ? row_.beforeSource : row_.afterSource,
               row_.kind == Change::Removed ? row_.beforeDest : row_.afterDest, day::ceramic);
      if (narrow) drawValue(g, r.withHeight(23), row_.values() + (row_.detail.isEmpty() ? juce::String() : " · " + row_.detail));
      else if (row_.detail.isNotEmpty()) drawValue(g, r.withHeight(23), row_.detail);
    }
  }
 private:
  static void drawValue(juce::Graphics& g, juce::Rectangle<float> r, const juce::String& text) {
    g.setColour(day::ceramic.withAlpha(0.82f));
    g.setFont(sbd::r2::valueFont(11));
    g.drawFittedText(text, r.toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
  }
  static void drawPath(juce::Graphics& g, juce::Rectangle<float> r, const juce::String& from, const juce::String& to, juce::Colour col) {
    const float fromW = std::min(104.0f, r.getWidth() * 0.34f);
    g.setColour(col);
    g.setFont(sbd::r2::labelFont(12));
    g.drawFittedText(from, r.removeFromLeft(fromW).toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
    const auto arrow = r.removeFromLeft(24);
    const auto y = arrow.getCentreY();
    g.drawLine(arrow.getX() + 2, y, arrow.getRight() - 4, y, 1.2f);
    g.drawLine(arrow.getRight() - 8, y - 3, arrow.getRight() - 4, y, 1.2f);
    g.drawLine(arrow.getRight() - 8, y + 3, arrow.getRight() - 4, y, 1.2f);
    g.drawFittedText(to, r.toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
  }
  ChangeRow row_;
};

juce::String destName(ParamId id) {
  return id == ParamId::Count ? u8("Aucune destination") : juce::String::fromUTF8(paramSpec(id).name);
}
juce::String modDetails(const ModRoute& before, const ModRoute& after) {
  juce::StringArray changes;
  if (before.enabled != after.enabled) changes.add(after.enabled ? u8("activée") : u8("désactivée"));
  bool curveChanged = before.curve != after.curve || before.numPoints != after.numPoints;
  for (int i = 0; i < std::min(before.numPoints, after.numPoints); ++i)
    curveChanged = curveChanged || before.px[static_cast<size_t>(i)] != after.px[static_cast<size_t>(i)] || before.py[static_cast<size_t>(i)] != after.py[static_cast<size_t>(i)];
  if (curveChanged) changes.add(u8("courbe modifiée"));
  if (before.via != after.via || before.viaAmount != after.viaAmount) changes.add(u8("Via modifié"));
  if (before.polarity != after.polarity || before.invert != after.invert || before.offset != after.offset) changes.add(u8("polarité modifiée"));
  if (before.rate != after.rate) changes.add(u8("cadence modifiée"));
  if (before.smoothMs != after.smoothMs) changes.add(u8("lissage modifié"));
  if (before.locked != after.locked) changes.add(after.locked ? u8("verrouillée") : u8("déverrouillée"));
  return changes.joinIntoString(" · ");
}
ChangeRow modRow(Change kind, const ModRoute& before, const ModRoute& after) {
  ChangeRow r;
  r.kind = kind; r.network = 2;
  r.beforeSource = juce::String::fromUTF8(modSourceLabel(before.source)); r.beforeDest = destName(before.dest);
  r.afterSource = juce::String::fromUTF8(modSourceLabel(after.source)); r.afterDest = destName(after.dest);
  r.beforeValue = juce::String(before.depth, 3); r.afterValue = juce::String(after.depth, 3);
  if (kind == Change::Modified) r.detail = modDetails(before, after);
  else if (!(kind == Change::Added ? after.enabled : before.enabled)) r.detail = u8("désactivée");
  return r;
}
}  // namespace

class RandomLinksChanges::Content final : public juce::Component {
 public:
  std::vector<std::unique_ptr<Row>> rows;
  void add(ChangeRow row) {
    auto r = std::make_unique<Row>(std::move(row));
    addAndMakeVisible(*r);
    rows.push_back(std::move(r));
  }
  void layout(int width) {
    int y = 0;
    for (auto& row : rows) {
      const auto h = row->heightFor(width);
      row->setBounds(0, y, width, h); y += h;
    }
    setSize(width, y);
  }
};

RandomLinksChanges::RandomLinksChanges() : content_(std::make_unique<Content>()) {
  setComponentID("random.links.changes");
  setTitle(u8("Dernier tirage · liaisons"));
  setDescription(u8("Historique des connexions ajoutées, retirées et modifiées lors du dernier Randomize ou Mutate. Annuler ne réécrit pas ce relevé."));
  setTooltip(getDescription());
  viewport_.setViewedComponent(content_.get(), false);
  viewport_.setScrollBarsShown(true, false);
  viewport_.setTitle(u8("Liaisons modifiées lors du dernier tirage"));
  addAndMakeVisible(viewport_);
}
RandomLinksChanges::~RandomLinksChanges() { viewport_.setViewedComponent(nullptr, false); }

void RandomLinksChanges::clear() {
  content_->rows.clear(); added_ = removed_ = modified_ = 0; result_ = false;
  viewport_.setViewPosition(0, 0); resized(); repaint();
}
int RandomLinksChanges::rowCount() const { return static_cast<int>(content_->rows.size()); }
juce::String RandomLinksChanges::rowText(int index) const {
  return index >= 0 && index < rowCount() ? content_->rows[static_cast<size_t>(index)]->data().text() : juce::String();
}

void RandomLinksChanges::setStates(const PluginState& before, const PluginState& after) {
  clear(); result_ = true;
  const auto add = [this](ChangeRow row) {
    if (row.kind == Change::Added) ++added_;
    else if (row.kind == Change::Removed) ++removed_;
    else ++modified_;
    content_->add(std::move(row));
  };
  using Pair = std::pair<int, int>;
  std::map<Pair, const Route*> b, a;
  for (const auto& r : before.routes) b[{r.src, r.dst}] = &r;
  for (const auto& r : after.routes) a[{r.src, r.dst}] = &r;
  const auto topologyRow = [&](Change kind, Pair pair, const Route* old, const Route* now) {
    const int slot = routeSlot(pair.first, pair.second);
    if (slot < 0) return;
    const auto& info = routeSlotInfo(slot);
    ChangeRow r;
    r.kind = kind; r.network = info.kind == RouteKind::Internal ? 0 : 1;
    r.beforeSource = r.afterSource = nodeName(pair.first);
    r.beforeDest = r.afterDest = portName(pair.second);
    r.beforeValue = displayValue(info.depthParam, before.params[info.depthParam]);
    r.afterValue = displayValue(info.depthParam, after.params[info.depthParam]);
    if (old && now && old->cls != now->cls) r.detail = now->cls == CausalClass::Delayed ? u8("rétroaction retardée") : u8("liaison immédiate");
    add(std::move(r));
  };
  for (const auto& [pair, r] : b) {
    const auto it = a.find(pair);
    if (it == a.end()) topologyRow(Change::Removed, pair, r, nullptr);
    else {
      const int slot = routeSlot(pair.first, pair.second);
      if (slot >= 0 && (before.params[routeSlotInfo(slot).depthParam] != after.params[routeSlotInfo(slot).depthParam] || r->cls != it->second->cls))
        topologyRow(Change::Modified, pair, r, it->second);
    }
  }
  for (const auto& [pair, r] : a) if (b.count(pair) == 0) topologyRow(Change::Added, pair, nullptr, r);

  // IDs match rewires. A newly generated ID with an unchanged pair is compared
  // by endpoints, so an identical connection does not masquerade as two changes.
  std::vector<int> matches(before.mod.routes.size(), -1);
  std::vector<bool> used(after.mod.routes.size(), false);
  for (size_t i = 0; i < before.mod.routes.size(); ++i)
    for (size_t j = 0; j < after.mod.routes.size(); ++j)
      if (!used[j] && before.mod.routes[i].id == after.mod.routes[j].id) { matches[i] = static_cast<int>(j); used[j] = true; break; }
  // Plusieurs connexions peuvent partager la même paire : apparier d'abord le
  // contenu identique évite de signaler des modifications dues à leur seul ordre.
  for (size_t i = 0; i < before.mod.routes.size(); ++i) if (matches[i] < 0)
    for (size_t j = 0; j < after.mod.routes.size(); ++j)
      if (!used[j] && before.mod.routes[i].sameConnection(after.mod.routes[j])) { matches[i] = static_cast<int>(j); used[j] = true; break; }
  for (size_t i = 0; i < before.mod.routes.size(); ++i) if (matches[i] < 0)
    for (size_t j = 0; j < after.mod.routes.size(); ++j)
      if (!used[j] && before.mod.routes[i].source == after.mod.routes[j].source && before.mod.routes[i].dest == after.mod.routes[j].dest) {
        matches[i] = static_cast<int>(j); used[j] = true; break;
      }
  for (size_t i = 0; i < before.mod.routes.size(); ++i) {
    const auto& old = before.mod.routes[i];
    if (matches[i] < 0) add(modRow(Change::Removed, old, old));
    else {
      const auto& now = after.mod.routes[static_cast<size_t>(matches[i])];
      if (!old.sameConnection(now)) add(modRow(Change::Modified, old, now));
    }
  }
  for (size_t j = 0; j < after.mod.routes.size(); ++j) if (!used[j]) add(modRow(Change::Added, after.mod.routes[j], after.mod.routes[j]));
  resized(); repaint();
}

void RandomLinksChanges::paint(juce::Graphics& g) {
  auto r = getLocalBounds().toFloat().reduced(0.5f);
  g.setGradientFill(juce::ColourGradient(day::smoke.brighter(0.12f), r.getX(), r.getY(), day::smoke, r.getRight(), r.getBottom(), false));
  g.fillRoundedRectangle(r, 6);
  g.setColour(day::titanium); g.drawRoundedRectangle(r, 6, 1);
  auto header = r.reduced(10, 0).removeFromTop(30);
  g.setColour(day::ceramic); g.setFont(sbd::r2::labelFont(12.5f, true));
  g.drawText(u8("DERNIER TIRAGE · LIAISONS"), header.removeFromLeft(std::min(250.0f, header.getWidth() * 0.51f)), juce::Justification::centredLeft, false);
  g.setFont(sbd::r2::valueFont(11));
  g.drawText("+ " + juce::String(added_) + u8("   − ") + juce::String(removed_) + u8("   Δ ") + juce::String(modified_), header, juce::Justification::centredRight, false);
  g.setColour(day::ceramic.withAlpha(0.7f)); g.setFont(sbd::r2::labelFont(10.5f));
  g.drawText(u8("Avant → après · historique de l’action"), r.reduced(10, 0).removeFromBottom(21), juce::Justification::centredLeft, false);
  if (rowCount() == 0) {
    g.setFont(sbd::r2::labelFont(12));
    g.drawFittedText(result_ ? u8("Aucune liaison modifiée lors du dernier tirage.") : u8("Les changements de liaisons apparaîtront ici après Randomize ou Mutate."),
                     getLocalBounds().reduced(16).withTrimmedTop(25).withTrimmedBottom(18), juce::Justification::centred, 2);
  }
}
void RandomLinksChanges::resized() {
  viewport_.setBounds(getLocalBounds().reduced(6, 0).withTrimmedTop(31).withTrimmedBottom(23));
  content_->layout(std::max(1, viewport_.getWidth() - viewport_.getScrollBarThickness()));
}

}  // namespace sbd::ui
