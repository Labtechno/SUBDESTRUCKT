#include "ui/NeuralViews.h"

#include <algorithm>
#include <cmath>

#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/DesignTokens.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/R2Style.h"

namespace sbd::ui {

namespace net = sbd::r2::net;

namespace {

juce::String u8(const char* s) { return juce::String::fromUTF8(s); }

// aide clavier (maquettes validées en F-02) ; le choix de vue n'est pas sauvé dans le preset (NN-23)
juce::String hintNeural() {
  return u8("Keyboard: arrows node to node \xc2\xb7 Tab links of the node \xc2\xb7 Enter edit depth or add \xc2\xb7 Delete remove (validated, Undo) \xc2\xb7 Esc leave \xc2\xb7 "
            "double-click: edit or add \xc2\xb7 the view choice is not saved in the preset");
}
juce::String hintTable() {
  return u8("Keyboard: Tab / Shift+Tab cells \xc2\xb7 Enter edit depth \xc2\xb7 Space add / remove the route (validated, Undo) \xc2\xb7 the view choice is not saved in the preset");
}

// zone de contenu d'une monture (même géométrie que le peintre ; dessin sur une image d'un pixel, rien n'est gardé)
juce::Rectangle<float> mountContent(juce::Rectangle<int> local, const sbd::r2::HudMount& m) {
  juce::Image scratch(juce::Image::ARGB, 1, 1, true);
  juce::Graphics g(scratch);
  return sbd::r2::paintHudMount(g, local, m);
}

}  // namespace

static juce::Colour accentOf(NetworkTool::Kind k) { return k == NetworkTool::Kind::Fm ? tok::fm : tok::cross; }

// ============================================================================ vue NEURAL
NeuralView::NeuralView(NeuralHost& host, const juce::String& title) : tool_(host) {
  setWantsKeyboardFocus(true);
  setTitle(title);
  setDescription(hintNeural());
}

void NeuralView::setMount(const sbd::r2::HudMount& m) {
  mount_ = m;
  resized();
  repaint();
}

void NeuralView::resized() {
  area_ = mountContent(getLocalBounds(), mount_).reduced(10.0f, 6.0f);
  ++gen_;  // G-03c : taille ou monture changée, image à refaire
}

void NeuralView::setScene(net::Scene s) {
  scene_ = std::move(s);
  ++gen_;  // G-03c : scène nouvelle (dessinée directement ; image faite si elle est redessinée sans changement)
  ++requests_;
  repaint();
}

void NeuralView::setImageCache(bool on) {
  cacheOn_ = on;
  if (!on) releaseMountCache();
}

void NeuralView::releaseMountCache() {
  img_ = {};
  imgKey_ = {};
}

void NeuralView::visibilityChanged() {
  if (!isVisible()) releaseMountCache();  // G-03c : vue masquée (TABLE), image rendue
}

void NeuralView::paintDirect(juce::Graphics& g) {
  sbd::r2::paintHudMount(g, getLocalBounds(), mount_);
  net::paintScene(g, scene_);
  if (hasKeyboardFocus(false)) {
    g.setColour(tok::focus.withAlpha(0.7f));
    g.drawRoundedRectangle(area_.expanded(4.0f), tok::radiusSmall, 1.2f);
  }
}

// G-03c : zone de l'image. Intérieur du verre (cadre plat : verre opaque, encadrement de 2,1 px, coins de 5 px) réduit de 3
// et 8 px ; ses bords sont posés sur des pixels physiques entiers (origine de la vue lue par rapport à la fenêtre, transformations
// comprises : zoom de l'éditeur). Faux : dessin direct.
bool NeuralView::planImage(juce::Graphics& g, ImagePlan& plan) const {
  if (!cacheOn_ || !mount_.flat) return false;
  const float s = g.getInternalContext().getPhysicalPixelScaleFactor();
  if (!(s > 0.2f && s < 8.0f)) return false;
  const auto in = getLocalBounds().reduced(3, 8);
  if (in.getWidth() < 16 || in.getHeight() < 16) return false;
  auto* top = getTopLevelComponent();
  if (top == nullptr) return false;
  const auto o = top->getLocalPoint(this, juce::Point<float>());
  const auto ux = top->getLocalPoint(this, juce::Point<float>(1.0f, 0.0f)) - o;
  const auto uy = top->getLocalPoint(this, juce::Point<float>(0.0f, 1.0f)) - o;
  if (!(ux.x > 0.0f) || std::abs(ux.y) > 1.0e-4f || std::abs(uy.x) > 1.0e-4f || std::abs(ux.x - uy.y) > 1.0e-4f * ux.x) return false;
  const float base = s / ux.x;  // échelle du périphérique (écran Retina : 2), zoom de l'éditeur retiré
  plan.scale = s;
  plan.origin = {o.x * base, o.y * base};
  const auto devLo = [](float v) { return static_cast<int>(std::ceil(v - 1.0e-3f)); };
  const auto devHi = [](float v) { return static_cast<int>(std::floor(v + 1.0e-3f)); };
  const int x0 = devLo(plan.origin.x + s * static_cast<float>(in.getX())), y0 = devLo(plan.origin.y + s * static_cast<float>(in.getY()));
  const int x1 = devHi(plan.origin.x + s * static_cast<float>(in.getRight())), y1 = devHi(plan.origin.y + s * static_cast<float>(in.getBottom()));
  if (x1 - x0 < 8 || y1 - y0 < 8) return false;
  plan.device = {x0, y0, x1 - x0, y1 - y0};
  const auto locLo = [&](int d, float org) { return static_cast<int>(std::ceil((static_cast<float>(d) - org) / s - 1.0e-3f)); };
  const auto locHi = [&](int d, float org) { return static_cast<int>(std::floor((static_cast<float>(d) - org) / s + 1.0e-3f)); };
  const int ix0 = locLo(x0, plan.origin.x), iy0 = locLo(y0, plan.origin.y), ix1 = locHi(x1, plan.origin.x), iy1 = locHi(y1, plan.origin.y);
  plan.inner = {ix0, iy0, std::max(0, ix1 - ix0), std::max(0, iy1 - iy0)};
  if (x0 < 0 || y0 < 0 || plan.inner.isEmpty()) return false;  // vue hors de la fenêtre (défilement) : dessin direct
  plan.canvasH = std::max(plan.device.getBottom(), juce::roundToInt(static_cast<float>(top->getHeight()) * base));
  plan.key = {gen_, hasKeyboardFocus(false), s, plan.origin.x, plan.origin.y, plan.device, plan.canvasH};
  return true;
}

// NN-25 (réserve acceptée) : coût réel du dessin du réseau, affiché par DIAGNOSTICS. G-03c : les dessins posés depuis
// l'image (scène inchangée) ne sont pas comptés ; le dessin direct et celui qui fait l'image le sont.
void NeuralView::record(juce::Graphics& g, std::int64_t t0) {
  const double ms = juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - t0) * 1000.0;
  auto& st = tool_.context().netPaint[static_cast<size_t>(tool_.toolIndex())];
  st.lastMs = ms;
  st.sumMs += ms;
  st.maxMs = std::max(st.maxMs, ms);
  ++st.frames;
  st.scale = g.getInternalContext().getPhysicalPixelScaleFactor();
}

void NeuralView::paint(juce::Graphics& g) {
  const auto t0 = juce::Time::getHighResolutionTicks();
  ++paints_;
  ImagePlan plan;
  if (!planImage(g, plan)) {
    lastKey_ = {};
    paintDirect(g);
    record(g, t0);
    return;
  }
  const bool held = img_.isValid() && plan.key == imgKey_;
  if (!held && !(plan.key == lastKey_)) {  // scène nouvelle : dessin direct
    lastKey_ = plan.key;
    paintDirect(g);
    record(g, t0);
    return;
  }
  if (!held) {
    // même scène redessinée : image faite une fois, du type d'image du contexte, avec la transformation exacte du contexte
    // (l'image commence à l'origine des pixels physiques et a la hauteur de la fenêtre ; seule la zone recopiée est dessinée
    // et occupe la mémoire) : mêmes coordonnées physiques, rendu identique au dessin direct
    const auto type = g.getInternalContext().getPreferredImageTypeForTemporaryImages();
    const int cw = plan.device.getRight(), ch = plan.canvasH;
    if (!img_.isValid() || img_.getWidth() != cw || img_.getHeight() != ch) img_ = juce::Image(juce::Image::ARGB, cw, ch, true, *type);
    {
      juce::Graphics ig(img_);
      ig.reduceClipRegion(plan.device);
      ig.addTransform(juce::AffineTransform::scale(plan.scale).translated(plan.origin.x, plan.origin.y));
      paintDirect(ig);  // le verre opaque recouvre toute la zone recopiée
    }
    imgKey_ = plan.key;
    ++builds_;
  }
  // bord dessiné directement (encadrement et coins sur le fond), puis intérieur recopié depuis l'image, sans mélange (verre
  // opaque), posé sur des pixels physiques entiers
  {
    juce::Graphics::ScopedSaveState save(g);
    g.excludeClipRegion(plan.inner);
    sbd::r2::paintHudMountFrame(g, getLocalBounds(), mount_);
  }
  {
    juce::Graphics::ScopedSaveState save(g);
    g.setOpacity(1.0f);
    g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
    g.setImageBlendMode(juce::BlendMode::source);
    g.drawImageTransformed(img_.getClippedImage(plan.device), juce::AffineTransform::scale(1.0f / plan.scale)
                                                                  .translated((static_cast<float>(plan.device.getX()) - plan.origin.x) / plan.scale,
                                                                              (static_cast<float>(plan.device.getY()) - plan.origin.y) / plan.scale));
  }
  if (held) ++blits_;
  else record(g, t0);
}

void NeuralView::mouseMove(const juce::MouseEvent& e) { tool_.hostSetHover(net::hitNode(scene_, e.position) >= 0 ? -1 : net::hitLink(scene_, e.position, 6.0f)); }

void NeuralView::mouseExit(const juce::MouseEvent&) { tool_.hostSetHover(-1); }

void NeuralView::mouseDown(const juce::MouseEvent& e) {
  grabKeyboardFocus();
  const int n = net::hitNode(scene_, e.position);
  if (n >= 0) {
    tool_.hostFocusNode(scene_.nodes[static_cast<size_t>(n)].key);
    return;
  }
  const int l = net::hitLink(scene_, e.position, 6.0f);
  if (l >= 0) {
    tool_.hostSelectLink(l, true);
    return;
  }
  tool_.hostClearSelection();
}

void NeuralView::mouseDoubleClick(const juce::MouseEvent& e) {
  if (net::hitNode(scene_, e.position) >= 0) return;
  const int l = net::hitLink(scene_, e.position, 6.0f);
  if (l < 0 || scene_.links[static_cast<size_t>(l)].bundle > 1) return;
  tool_.hostSelectLink(l, true);
  tool_.hostActivate(net::selectedLink(scene_));  // NN-27 : liaison fantôme activée par double-clic (transaction validée)
}

bool NeuralView::keyPressed(const juce::KeyPress& k) {
  const int code = k.getKeyCode();
  // flèches : nœud dans la direction (sans focus : nœud de ce côté du réseau)
  int dx = 0, dy = 0;
  if (code == juce::KeyPress::leftKey) dx = -1;
  else if (code == juce::KeyPress::rightKey) dx = 1;
  else if (code == juce::KeyPress::upKey) dy = -1;
  else if (code == juce::KeyPress::downKey) dy = 1;
  if (dx != 0 || dy != 0) {
    const int cur = scene_.focusNode;
    int best = -1;
    float bestScore = 0.0f;
    for (size_t i = 0; i < scene_.nodes.size(); ++i) {
      if (static_cast<int>(i) == cur) continue;
      const auto c = scene_.nodes[i].box.getCentre();
      float score;
      if (cur < 0) {  // projection sur la direction depuis le centre de la scène : la plus grande gagne
        const auto d = c - scene_.area.getCentre();
        score = -(d.x * static_cast<float>(dx) + d.y * static_cast<float>(dy));
      } else {
        const auto d = c - scene_.nodes[static_cast<size_t>(cur)].box.getCentre();
        const float along = d.x * static_cast<float>(dx) + d.y * static_cast<float>(dy);
        if (along <= 0.5f) continue;
        score = along + 2.0f * std::fabs(dx != 0 ? d.y : d.x);
      }
      if (best < 0 || score < bestScore) {
        best = static_cast<int>(i);
        bestScore = score;
      }
    }
    if (best >= 0) tool_.hostFocusNode(scene_.nodes[static_cast<size_t>(best)].key);
    return true;
  }
  if (code == juce::KeyPress::tabKey) {
    if (scene_.focusNode < 0) return false;  // aucun nœud : Tab passe à la commande suivante
    const auto order = net::nodeLinkOrder(scene_, scene_.focusNode);
    if (order.empty()) return true;
    const int sel = net::selectedLink(scene_);
    const int n = static_cast<int>(order.size());
    int pos = -1;
    for (int i = 0; i < n; ++i)
      if (order[static_cast<size_t>(i)] == sel) pos = i;
    const bool back = k.getModifiers().isShiftDown();
    const int next = pos < 0 ? (back ? n - 1 : 0) : (pos + (back ? n - 1 : 1)) % n;
    tool_.hostSelectLink(order[static_cast<size_t>(next)], true);
    return true;
  }
  if (code == juce::KeyPress::returnKey) {
    const int sel = net::selectedLink(scene_);
    if (sel >= 0) {
      tool_.hostActivate(sel);
      return true;
    }
    if (scene_.focusNode >= 0) {
      const auto order = net::nodeLinkOrder(scene_, scene_.focusNode);
      if (!order.empty()) tool_.hostSelectLink(order.front(), true);
      return true;
    }
    return false;
  }
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) {
    const int sel = net::selectedLink(scene_);
    if (sel < 0) return false;
    if (tool_.hostLinkPresent(sel)) tool_.hostRemove(sel);
    return true;
  }
  if (code == juce::KeyPress::escapeKey) {
    if (net::selectedLink(scene_) >= 0) {
      tool_.hostClearLink();
      return true;
    }
    if (scene_.focusNode >= 0) {
      tool_.hostClearSelection();
      return true;
    }
    return false;
  }
  return false;
}

std::unique_ptr<ContinuousControl> makeDepthControl(UiContext& c, int slot) {
  const auto& info = routeSlotInfo(slot);
  auto d = std::make_unique<ContinuousControl>(c, info.depthParam, Form::Rotary, Density::Micro);
  // même libellé courant que la cellule de route d'avant F-03a : le référentiel validé le rend « DEPTH » (NEXUS Micro)
  d->setCaption(juce::String(nodeName(info.src)) + juce::String::fromUTF8("\xe2\x80\xba") + (info.src == info.dst ? juce::String("self") : juce::String(portName(info.dst))));
  return d;
}

// ============================================================================ carte de focus
RouteFocusCard::RouteFocusCard(NetworkTool& tool) : tool_(tool), edit_(u8("EDIT DEPTH (Enter)"), accentOf(tool.kind())), route_(netRouteAddText() + " (Enter)", accentOf(tool.kind())) {
  edit_.setComponentID("action:eng.view.editdepth");
  route_.setComponentID("action:eng.view.route");
  edit_.onClick = [this] { tool_.editDepth(); };
  route_.onClick = [this] {
    if (slot_ < 0) return;
    if (tool_.present(slot_)) tool_.removeRoute(slot_);
    else tool_.addRoute(slot_);
  };
  addChildComponent(edit_);
  addChildComponent(route_);
}

juce::String RouteFocusCard::row(const juce::String& key) const {
  for (const auto& [k, v] : rows_)
    if (k == key) return v;
  return {};
}

void RouteFocusCard::update() {
  const int s = tool_.selectedSlot();
  // commande liée de la route : recréée seulement quand l'emplacement change, jamais pendant un geste ouvert
  if (s != slot_ && !(depth_ != nullptr && depth_->inGesture())) {
    slot_ = s;
    depth_.reset();
    if (s >= 0) {
      depth_ = makeDepthControl(tool_.context(), s);
      addAndMakeVisible(*depth_);
    }
  }
  rows_.clear();
  depthRow_ = -1;
  const auto& d = tool_.data();
  if (slot_ < 0) {
    int present = 0, free = 0;
    for (int x : tool_.slots()) (tool_.present(x) ? present : free) += 1;
    if (tool_.focusKey() > 0) {
      const int key = tool_.focusKey();
      title_ = "NODE  " + tool_.nodeTitle(key);
      juce::StringArray in, out;
      int avail = 0;
      for (int x : tool_.slots()) {
        const auto [a, b] = tool_.endKeys(x);
        if (a != key && b != key) continue;
        if (!tool_.present(x)) {
          ++avail;
          continue;
        }
        if (b == key) in.add(tool_.routeName(x));
        if (a == key && b != key) out.add(tool_.routeName(x));
      }
      auto list = [](const juce::StringArray& l) { return juce::String(l.size()) + (l.size() == 1 ? " route" : " routes") + (l.isEmpty() ? juce::String() : " (" + l.joinIntoString(", ") + ")"); };
      rows_ = {{"IN", list(in)}, {"OUT", list(out)}, {"AVAILABLE", juce::String(avail) + u8(" free slots (dotted when shown)")}, {"KEYS", u8("Tab: links of the node \xc2\xb7 Esc: leave")}};
    } else {
      title_ = "NO SELECTION";
      const bool fm = tool_.kind() == NetworkTool::Kind::Fm;
      rows_ = {{"NODES", fm ? u8("OP1 \xc2\xb7 OP2 \xc2\xb7 OP3 \xc2\xb7 OP4 (fixed)") : u8("WT ports PHASE \xe2\x80\xa6 CHAR, OUT \xc2\xb7 OP1 \xe2\x80\xa6 OP4, BUS (fixed)")},
               {"ROUTES", juce::String(present) + " present, " + juce::String(free) + " available"},
               {"SELECT", u8("click a node or a link, or arrows")}};
    }
    edit_.setVisible(false);
    route_.setVisible(false);
  } else {
    const bool p = tool_.present(slot_);
    const auto& spec = paramSpec(routeSlotInfo(slot_).depthParam);
    title_ = tool_.routeName(slot_);
    const juce::String cls = tool_.classToken(slot_);
    juce::String eff = u8("\xe2\x80\x94 (no route)");
    if (p) eff = d.effective ? juce::String((*d.effective)[static_cast<size_t>(slot_)], 2) + " " + juce::String(spec.unit) + " (engine)" : u8("\xe2\x80\x94 (no block published)");
    rows_.push_back({"ROUTE ID", p ? "#" + juce::String(static_cast<int>(tool_.routeId(slot_))) + "  (StableRouteID)" : u8("\xe2\x80\x94 (absent)")});
    rows_.push_back({"CLASS", p ? cls + (tool_.delayed(slot_) ? "  Delayed, sticky" : "  Immediate, sticky") : cls + "  (computed before adding)"});
    rows_.push_back({"STATUS", tool_.statusToken(slot_)});
    rows_.push_back({"DEPTH", {}});
    depthRow_ = 3;
    rows_.push_back({"STABLE ID", spec.stableId});
    rows_.push_back({"EFFECTIVE", eff});
    edit_.setVisible(p);
    route_.setVisible(true);
    route_.setButtonText(p ? netRouteRemoveText() + " (Delete)" : netRouteAddText() + " (Enter)");
    route_.setTooltip(netRouteTip(p));
    if (depth_ != nullptr) depth_->setInactive(!p, netNoRouteText());
  }
  resized();
  repaint();
}

namespace {
sbd::r2::HudMount cardMount() {
  sbd::r2::HudMount m;
  m.domain = sbd::r2::Domain::Neutral;
  m.title = "FOCUS";
  m.source = "selection (view state, not saved)";
  m.natures = {sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
  m.flat = true;
  return m;
}
constexpr float kCardTitleH = 22.0f, kCardRowH = 19.0f, kCardDepthH = 76.0f;
}  // namespace

void RouteFocusCard::resized() {
  auto c = mountContent(getLocalBounds(), cardMount()).reduced(8.0f, 6.0f);
  auto keys = c;
  for (auto* k : {&route_, &edit_})
    if (k->isVisible()) k->setBounds(keys.removeFromBottom(30.0f).reduced(0.0f, 2.0f).toNearestInt());
  c.removeFromTop(kCardTitleH + 6.0f);
  for (int i = 0; i < static_cast<int>(rows_.size()); ++i) {
    if (i == depthRow_ && depth_ != nullptr) {  // NEXUS Micro (64 x 74) à droite du nom de la rangée
      auto r = c.removeFromTop(kCardDepthH);
      depth_->setBounds(r.withTrimmedLeft(86.0f).withWidth(static_cast<float>(tok::nexusMicro.w)).withHeight(static_cast<float>(tok::nexusMicro.h)).toNearestInt());
      continue;
    }
    c.removeFromTop(kCardRowH);
  }
}

void RouteFocusCard::paint(juce::Graphics& g) {
  auto c = sbd::r2::paintHudMount(g, getLocalBounds(), cardMount()).reduced(8.0f, 6.0f);
  g.setColour(tok::text);
  g.setFont(sbd::r2::labelFont(13.0f, true));
  g.drawFittedText(title_, c.removeFromTop(kCardTitleH).toNearestInt(), juce::Justification::centredLeft, 1, 1.0f);
  c.removeFromTop(6.0f);
  for (int i = 0; i < static_cast<int>(rows_.size()); ++i) {
    auto r = c.removeFromTop(i == depthRow_ && depth_ != nullptr ? kCardDepthH : kCardRowH);
    if (i == depthRow_ && depth_ != nullptr) r = r.withHeight(kCardRowH);
    g.setFont(sbd::r2::labelFont(10.5f, true));
    g.setColour(tok::textDim);
    // rangée DEPTH : le NEXUS porte son libellé validé (« DEPTH ») ; le nom de rangée n'est pas répété
    if (i != depthRow_ || depth_ == nullptr) g.drawText(rows_[static_cast<size_t>(i)].first, r.removeFromLeft(86.0f), juce::Justification::centredLeft, false);
    g.setFont(sbd::r2::valueFont(11.0f));
    g.setColour(tok::text);
    g.drawFittedText(rows_[static_cast<size_t>(i)].second, r.toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
  }
}

// ============================================================================ vue TABLE
RouteRow::RouteRow(NetworkTool& tool, int slot)
    : tool_(tool), slot_(slot), depth_(makeDepthControl(tool.context(), slot)), action_(netRouteAddText(), accentOf(tool.kind())) {
  action_.setComponentID("action:eng.view.row.route");
  action_.onClick = [this] {
    tool_.selectSlot(slot_);
    if (tool_.present(slot_)) tool_.removeRoute(slot_);
    else tool_.addRoute(slot_);
  };
  depth_->setTooltip(juce::String(paramSpec(routeSlotInfo(slot).depthParam).stableId) + u8(" \xe2\x80\x94 depth of the route (StableID)"));
  addAndMakeVisible(*depth_);
  addAndMakeVisible(action_);
}

void RouteRow::update() {
  present_ = tool_.present(slot_);
  route_ = tool_.routeName(slot_);
  cls_ = tool_.classToken(slot_);
  status_ = tool_.statusToken(slot_);
  id_ = present_ ? "#" + juce::String(static_cast<int>(tool_.routeId(slot_))) : u8("\xe2\x80\x94");
  selected_ = tool_.selectedSlot() == slot_;
  action_.setButtonText(present_ ? netRouteRemoveText() : netRouteAddText());
  action_.setTooltip(netRouteTip(present_));
  action_.setTitle((present_ ? u8("Remove the route ") : u8("Add the route ")) + route_);
  depth_->setInactive(!present_, netNoRouteText());
  repaint();
}

void RouteRow::resized() {
  const auto w = RouteTableView::columns(static_cast<float>(getWidth()));
  float x = 0.0f;
  for (int k = 0; k < 6; ++k) {
    const juce::Rectangle<float> cell(x, 0.0f, w[static_cast<size_t>(k)], static_cast<float>(getHeight()));
    if (k == 1) depth_->setBounds(cell.withSizeKeepingCentre(static_cast<float>(tok::nexusMicro.w), static_cast<float>(tok::nexusMicro.h)).toNearestInt());
    if (k == 5) action_.setBounds(cell.reduced(4.0f, 0.0f).withSizeKeepingCentre(std::min(cell.getWidth() - 8.0f, 96.0f), 28.0f).toNearestInt());
    x += w[static_cast<size_t>(k)];
  }
}

void RouteRow::paint(juce::Graphics& g) {
  const auto r = getLocalBounds().toFloat();
  if (selected_) {
    g.setColour(accentOf(tool_.kind()).withAlpha(0.12f));
    g.fillRoundedRectangle(r.reduced(1.0f), tok::radiusSmall);
    g.setColour(accentOf(tool_.kind()).withAlpha(0.7f));
    g.drawRoundedRectangle(r.reduced(1.5f), tok::radiusSmall, 1.0f);
  }
  g.setColour(tok::glassEdge.withAlpha(0.5f));
  g.drawHorizontalLine(getHeight() - 1, 0.0f, r.getRight());
  const auto w = RouteTableView::columns(r.getWidth());
  float x = 0.0f;
  auto cell = [&](int k) {
    juce::Rectangle<float> b(x + 6.0f, 0.0f, w[static_cast<size_t>(k)] - 10.0f, r.getHeight());
    x += w[static_cast<size_t>(k)];
    return b;
  };
  g.setFont(sbd::r2::labelFont(12.0f, true));
  g.setColour(present_ ? tok::text : tok::textMute);
  g.drawText(route_, cell(0), juce::Justification::centredLeft, true);
  cell(1);
  g.setFont(sbd::r2::valueFont(11.0f, true));
  g.drawText(cls_, cell(2), juce::Justification::centredLeft, true);
  g.drawText(status_, cell(3), juce::Justification::centredLeft, true);
  g.drawText(id_, cell(4), juce::Justification::centredLeft, true);
}

void RouteRow::mouseDown(const juce::MouseEvent&) { tool_.selectSlot(slot_); }

RouteTableView::RouteTableView(NetworkTool& tool) : tool_(tool) {
  for (int s : tool.slots()) {
    rows_.push_back(std::make_unique<RouteRow>(tool, s));
    content_.addAndMakeVisible(*rows_.back());
  }
  vp_.setViewedComponent(&content_, false);
  vp_.setScrollBarsShown(true, false);
  addAndMakeVisible(vp_);
}

juce::StringArray RouteTableView::headers() { return {u8("SOURCE \xe2\x86\x92 DEST"), "DEPTH", "CLASS", "STATUS", "ID", ""}; }

std::array<float, 6> RouteTableView::columns(float width) {
  const float action = 104.0f, depth = static_cast<float>(tok::nexusMicro.w) + 16.0f;
  const float rest = std::max(0.0f, width - action - depth);
  return {rest * 0.34f, depth, rest * 0.26f, rest * 0.22f, rest * 0.18f, action};
}

std::vector<RouteRow*> RouteTableView::rows() const {
  std::vector<RouteRow*> v;
  for (const auto& r : rows_) v.push_back(r.get());
  return v;
}

RouteRow* RouteTableView::rowFor(int slot) const {
  for (const auto& r : rows_)
    if (r->slot() == slot) return r.get();
  return nullptr;
}

int RouteTableView::contentHeight() const {
  int n = 0;
  for (const auto& r : rows_) n += tool_.passesFilters(r->slot()) ? 1 : 0;
  return kHeadH + kTopPad + (n + cols_ - 1) / cols_ * kRowH;
}

void RouteTableView::update() {
  for (const auto& r : rows_) {
    r->setVisible(tool_.passesFilters(r->slot()));
    r->update();
  }
  resized();
}

void RouteTableView::scrollToSlot(int slot) {
  auto* r = rowFor(slot);
  if (r == nullptr || !r->isVisible()) return;
  const int top = vp_.getViewPositionY(), h = vp_.getViewHeight();
  if (r->getY() < top) vp_.setViewPosition(0, r->getY());
  else if (r->getBottom() > top + h) vp_.setViewPosition(0, r->getBottom() - h);
}

void RouteTableView::resized() {
  auto r = getLocalBounds().reduced(10, 6);
  r.removeFromTop(kHeadH);
  vp_.setBounds(r);
  cols_ = getWidth() >= kTwoColumnsFrom ? 2 : 1;
  const int inner = r.getWidth() - vp_.getScrollBarThickness() - 2, gap = cols_ > 1 ? 16 : 0;
  const int w = (inner - gap) / cols_;
  std::vector<RouteRow*> shown;
  for (const auto& row : rows_)
    if (row->isVisible()) shown.push_back(row.get());
  const int per = (static_cast<int>(shown.size()) + cols_ - 1) / cols_;  // ordre de lecture : colonne par colonne
  for (int k = 0; k < static_cast<int>(shown.size()); ++k)
    shown[static_cast<size_t>(k)]->setBounds((k / std::max(1, per)) * (w + gap), kTopPad + (k % std::max(1, per)) * kRowH, w, kRowH);
  content_.setSize(inner, kTopPad + per * kRowH);
}

void RouteTableView::paint(juce::Graphics& g) {
  const auto r = getLocalBounds().toFloat();
  g.setColour(tok::glass);
  g.fillRoundedRectangle(r, tok::radiusSmall);
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(r.reduced(0.5f), tok::radiusSmall, 1.0f);
  auto head = r.reduced(10.0f, 6.0f).removeFromTop(static_cast<float>(kHeadH));
  const float inner = head.getWidth() - static_cast<float>(vp_.getScrollBarThickness()) - 2.0f, gap = cols_ > 1 ? 16.0f : 0.0f;
  const float cw = (inner - gap) / static_cast<float>(cols_);
  const auto w = columns(cw);
  const auto names = headers();
  g.setFont(sbd::r2::labelFont(10.5f, true));
  for (int c = 0; c < cols_; ++c) {  // en-tête répété au-dessus de chaque colonne
    float x = head.getX() + static_cast<float>(c) * (cw + gap);
    g.setColour(tok::textDim);
    for (int k = 0; k < 6; ++k) {
      g.drawText(names[k], juce::Rectangle<float>(x + 6.0f, head.getY(), w[static_cast<size_t>(k)] - 8.0f, head.getHeight()), juce::Justification::centredLeft, false);
      x += w[static_cast<size_t>(k)];
    }
    g.setColour(tok::glassEdge);
    g.drawHorizontalLine(static_cast<int>(head.getBottom()) - 1, head.getX() + static_cast<float>(c) * (cw + gap), head.getX() + static_cast<float>(c) * (cw + gap) + cw);
  }
}

// ============================================================================ outil
NetworkTool::NetworkTool(UiContext& c, Kind kind)
    : ctx_(c),
      kind_(kind),
      viewTabs_(accentOf(kind)),
      stateTabs_(accentOf(kind)),
      avail_(u8("SHOW AVAILABLE"), accentOf(kind)),
      neural_(*this, kind == Kind::Fm ? "FM network, NEURAL view" : "CROSS network, NEURAL view"),
      card_(*this),
      table_(*this) {
  viewTabs_.setTabs({nomenclatureText("eng.view.neural", nomen::kTitle, "NEURAL"), nomenclatureText("eng.view.table", nomen::kTitle, "TABLE")});
  viewTabs_.setComponentID("eng.view");
  viewTabs_.setTitle("View: NEURAL or TABLE");
  viewTabs_.onChange = [this](int k) { setView(k); };
  stateTabs_.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
  stateTabs_.setComponentID("eng.view.state");
  stateTabs_.setTitle("Route state filter");
  stateTabs_.onChange = [this](int k) {
    stateFilter_ = k;
    rebuild();
  };
  avail_.setClickingTogglesState(true);
  avail_.setComponentID("action:eng.view.available");
  avail_.setTitle("Show available routes");
  avail_.onClick = [this] {
    showAvail_ = avail_.getToggleState();  // état ON / OFF montré par la touche bascule elle-même
    rebuild();
  };
  filter_.setTextToShowWhenEmpty(u8("Filter source / dest\xe2\x80\xa6"), tok::textMute);
  filter_.setTitle("Filter source / dest");
  filter_.onTextChange = [this] { rebuild(); };
  for (auto* l : {&counter_, &hint_}) {
    l->setFont(sbd::r2::labelFont(11.0f));
    l->setColour(juce::Label::textColourId, tok::textDim);
    l->setInterceptsMouseClicks(false, false);
  }
  counter_.setJustificationType(juce::Justification::centredRight);
  sbd::r2::HudMount m;
  m.domain = kind == Kind::Fm ? sbd::r2::Domain::Fm : sbd::r2::Domain::Cross;
  m.title = kind == Kind::Fm ? u8("FM NETWORK  \xc2\xb7  NEURAL") : u8("CROSS NETWORK  \xc2\xb7  NEURAL");
  m.source = "compiled routes (Topology) + depth parameters; inner trace = Effective (engine, when published)";
  m.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
  m.flat = true;
  neural_.setMount(m);
  for (auto* x : std::initializer_list<juce::Component*>{&viewTabs_, &stateTabs_, &avail_, &filter_, &counter_, &hint_, &neural_, &card_}) addAndMakeVisible(x);
  addChildComponent(table_);
  readData(data_);
  hasData_ = true;
  lastInspected_ = ctx_.inspected;
  setView(ctx_.netView[static_cast<size_t>(toolIndex())]);
}

NetworkTool::~NetworkTool() = default;

void NetworkTool::hostSelectLink(int linkIndex, bool keepNode) {
  const auto& sc = neural_.scene();
  if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
  const auto& l = sc.links[static_cast<size_t>(linkIndex)];
  if (l.slot < 0) focusNode(sc.nodes[static_cast<size_t>(l.from)].key);  // faisceau : sa source au focus (dépliage, NN-13)
  else selectSlot(l.slot, keepNode);
}

bool NetworkTool::hostLinkPresent(int linkIndex) const {
  const auto& sc = neural_.scene();
  return linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) && present(sc.links[static_cast<size_t>(linkIndex)].slot);
}

void NetworkTool::hostActivate(int linkIndex) {
  const auto& sc = neural_.scene();
  if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
  const int slot = sc.links[static_cast<size_t>(linkIndex)].slot;
  if (slot < 0) return;
  if (present(slot)) editDepth();
  else addRoute(slot);
}

void NetworkTool::hostRemove(int linkIndex) {
  const auto& sc = neural_.scene();
  if (linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size())) removeRoute(sc.links[static_cast<size_t>(linkIndex)].slot);
}

void NetworkTool::setView(int v) {
  view_ = juce::jlimit(0, 1, v);
  ctx_.netView[static_cast<size_t>(toolIndex())] = view_;  // état d'interface (NN-23) : aucune écriture d'état sonore (NN-20)
  viewTabs_.setCurrent(view_);
  neural_.setVisible(view_ == 0);
  card_.setVisible(view_ == 0);
  table_.setVisible(view_ == 1);
  avail_.setEnabled(view_ == 0);  // TABLE liste tous les emplacements autorisés
  hint_.setText(view_ == 0 ? hintNeural() : hintTable(), juce::dontSendNotification);
  resized();
  if (view_ == 1) table_.scrollToSlot(slot_);
}

bool NetworkTool::belongs(int slot) const {
  if (slot < 0 || slot >= kMaxRoutes) return false;
  return (routeSlotInfo(slot).kind == RouteKind::Internal) == (kind_ == Kind::Fm);
}

std::pair<int, int> NetworkTool::endKeys(int slot) const {
  const auto& i = routeSlotInfo(slot);
  if (kind_ == Kind::Fm) return {i.src, portNode(i.dst)};
  if (i.kind == RouteKind::CrossForward) return {120, i.dst};  // sortie de WT -> opérateur
  return {i.src, 100 + i.dst};                                  // opérateur ou BUS -> port de WT
}

juce::String NetworkTool::nodeTitle(int key) const {
  if (key == 120) return "WT OUT";
  if (key >= 100) return netPortHeader(key - 100);
  return nodeName(key);
}

std::vector<int> NetworkTool::slots() const {
  std::vector<int> v;
  for (int s = 0; s < kMaxRoutes; ++s)
    if (belongs(s)) v.push_back(s);
  return v;
}

bool NetworkTool::present(int slot) const { return routeId(slot) != 0; }

std::uint32_t NetworkTool::routeId(int slot) const {
  if (slot < 0 || slot >= kMaxRoutes) return 0;
  const auto& i = routeSlotInfo(slot);
  for (const auto& r : data_.routes)
    if (r.src == i.src && r.dst == i.dst) return r.id;
  return 0;
}

bool NetworkTool::delayed(int slot) const {
  const auto& i = routeSlotInfo(slot);
  for (const auto& r : data_.routes)
    if (r.src == i.src && r.dst == i.dst) return r.cls == CausalClass::Delayed;
  RouteTable t;  // classe annoncée avant l'ajout (même calcul que la transaction)
  std::uint32_t next = 1;
  for (const auto& r : data_.routes) next = std::max(next, r.id + 1);
  std::string err;
  t.assign(data_.routes, next, err);
  return t.classify(i.src, i.dst) == CausalClass::Delayed;
}

juce::String NetworkTool::classToken(int slot) const {
  const juce::String c = delayed(slot) ? "D (T2)" : "I";
  return present(slot) ? c : "ADD: " + c;
}

juce::String NetworkTool::statusToken(int slot) const {
  if (!present(slot)) return netPreviewText(delayed(slot));  // texte validé « OFF · ADD: D » (spec §2)
  if (data_.gain && (*data_.gain)[static_cast<size_t>(slot)] < 0.999f) return "FADE";
  if (std::fabs(data_.base[static_cast<size_t>(slot)]) < 0.005f) return u8("ON \xc2\xb7 0");
  return "ON";
}

juce::String NetworkTool::routeName(int slot) const {
  const auto& i = routeSlotInfo(slot);
  if (kind_ == Kind::Cross)
    return juce::String(nodeName(i.src)) + u8(" \xe2\x86\x92 ") + (i.kind == RouteKind::CrossReverse ? netPortHeader(i.dst) : juce::String(portName(i.dst)));
  const bool self = i.src == portNode(i.dst);
  return juce::String(nodeName(i.src)) + u8(" \xe2\x86\x92 ") + (self ? juce::String("FB") : juce::String(portName(i.dst)));
}

juce::String NetworkTool::linkText(int slot) const {
  const auto& spec = paramSpec(routeSlotInfo(slot).depthParam);
  const juce::String dot = u8(" \xc2\xb7 ");
  if (!present(slot)) return routeName(slot) + dot + statusToken(slot);
  const float v = data_.base[static_cast<size_t>(slot)];
  const juce::String val = spec.minValue < 0.0f ? (v < 0.0f ? u8("\xe2\x88\x92") : juce::String("+")) + juce::String(std::fabs(v), 2) : juce::String(v, 2);
  return routeName(slot) + dot + val + (spec.unit[0] != 0 ? " " + juce::String(spec.unit) : juce::String()) + dot + classToken(slot) + dot + "#" +
         juce::String(static_cast<int>(routeId(slot)));
}

bool NetworkTool::passesFilters(int slot) const {
  const auto& i = routeSlotInfo(slot);
  const juce::String f = filter_.getText().trim().toLowerCase();
  const juce::String names = kind_ == Kind::Fm ? juce::String(nodeName(i.src)) + " " + nodeName(portNode(i.dst)) : juce::String(nodeName(i.src)) + " " + portName(i.dst);  // même règle que la scène
  if (f.isNotEmpty() && !names.toLowerCase().contains(f)) return false;
  const bool p = present(slot);
  switch (stateFilter_) {
    case 1: return p;
    case 2: return !p;
    case 3: return p && delayed(slot);
    default: return true;
  }
}

void NetworkTool::readData(net::RouteData& d) const {
  d.routes = ctx_.proc.currentRoutes();
  for (int s = 0; s < kMaxRoutes; ++s) d.base[static_cast<size_t>(s)] = ctx_.proc.parameters().base(idx(routeSlotInfo(s).depthParam));
  d.effective.reset();
  d.gain.reset();
  // NN-06 : activité publiée seulement ; G-03a (mode OFF, groupe 1) : aucune activité, profondeurs configurées seules
  if (ctx_.watch.published() && DisplayPrefs::reactive()) {
    std::array<float, kMaxRoutes> e{}, gn{};
    for (int s = 0; s < kMaxRoutes; ++s) {
      e[static_cast<size_t>(s)] = ctx_.proc.telemetry().effectiveDepth[static_cast<size_t>(s)].load();
      gn[static_cast<size_t>(s)] = ctx_.proc.telemetry().edgeGain[static_cast<size_t>(s)].load();
    }
    d.effective = e;
    d.gain = gn;
  }
}

namespace {
std::vector<long long> signatureOf(const net::RouteData& d) {
  std::vector<long long> v;
  v.reserve(8 + d.routes.size() * 2 + kMaxRoutes * 3);
  v.push_back(static_cast<long long>(d.routes.size()));
  for (const auto& r : d.routes) {
    v.push_back((static_cast<long long>(r.src) << 16) | (static_cast<long long>(r.dst) << 4) | (r.cls == CausalClass::Delayed ? 1 : 0));
    v.push_back(static_cast<long long>(r.id));
  }
  v.push_back(d.effective ? 1 : 0);
  for (int s = 0; s < kMaxRoutes; ++s) {
    v.push_back(std::llround(d.base[static_cast<size_t>(s)] * 100.0f));
    if (d.effective) v.push_back(std::llround((*d.effective)[static_cast<size_t>(s)] * 100.0f));
    if (d.gain) v.push_back(std::llround((*d.gain)[static_cast<size_t>(s)] * 64.0f));
  }
  return v;
}
}  // namespace

void NetworkTool::tick() {
  if (pending_ && isShowing()) rebuild();
  // NN-19 : un paramètre de profondeur de ce réseau montré par l'Inspector depuis ailleurs sélectionne sa route
  if (ctx_.inspected != lastInspected_) {
    lastInspected_ = ctx_.inspected;
    for (int s : slots())
      if (routeSlotInfo(s).depthParam == ctx_.inspected) {
        if (s != slot_) {
          const auto [a, b] = endKeys(s);
          if (!(focusKey_ == a || focusKey_ == b)) focusKey_ = a;
          slot_ = s;
          rebuild();
          if (view_ == 1) table_.scrollToSlot(s);
        }
        break;
      }
  }
  net::RouteData d;
  readData(d);
  auto sig = signatureOf(d);
  if (sig != signature_) {  // animation : seulement quand les données lues changent (GS-03 : rien au repos)
    ++revision_;
    signature_ = std::move(sig);
    data_ = std::move(d);
    rebuild();
  }
}

void NetworkTool::rebuild() {
  pending_ = false;
  ++rebuilds_;
  net::ViewState v;
  v.focusKey = focusKey_;
  v.focusSlot = slot_;
  v.showAvailable = showAvail_;
  v.stateFilter = stateFilter_;
  v.filter = filter_.getText().trim();
  auto s = kind_ == Kind::Fm ? net::fmScene(neural_.sceneArea(), data_, v) : net::crossScene(neural_.sceneArea(), data_, v);
  s.hoverLink = -1;
  for (size_t k = 0; k < s.links.size(); ++k) {
    if (s.links[k].slot >= 0) s.links[k].text = linkText(s.links[k].slot);  // textes validés, mêmes noms que la TABLE et la carte
    if (hover_ >= 0 && s.links[k].slot == hover_) s.hoverLink = static_cast<int>(k);
  }
  neural_.setScene(std::move(s));
  card_.update();
  table_.update();
  int fm = 0, d2 = 0;
  for (int x : slots())
    if (present(x)) {
      ++fm;
      d2 += delayed(x) ? 1 : 0;
    }
  counter_.setText(juce::String(kind_ == Kind::Fm ? "FM " : "CROSS ") + juce::String(fm) + " / " + juce::String(static_cast<int>(slots().size())) + u8(" routes \xc2\xb7 ") +
                       juce::String(d2) + u8(" D (T2) \xc2\xb7 all networks ") + juce::String(static_cast<int>(data_.routes.size())) + " / " + juce::String(kMaxRoutes) +
                       (neural_.scene().bundled ? u8(" \xc2\xb7 bundled above 24") : juce::String()),
                   juce::dontSendNotification);
}

void NetworkTool::syncInspector() {
  if (slot_ >= 0 && ctx_.select) ctx_.select(routeSlotInfo(slot_).depthParam);
  lastInspected_ = ctx_.inspected;
}

void NetworkTool::selectSlot(int slot, bool keepNode) {
  if (!belongs(slot)) return;
  const auto [a, b] = endKeys(slot);
  if (!(keepNode && (focusKey_ == a || focusKey_ == b))) focusKey_ = a;
  slot_ = slot;
  syncInspector();
  rebuild();
  if (view_ == 1) table_.scrollToSlot(slot);
}

void NetworkTool::focusNode(int key) {
  focusKey_ = key;
  slot_ = -1;
  rebuild();
}

void NetworkTool::clearLink() {
  slot_ = -1;
  rebuild();
}

void NetworkTool::clearSelection() {
  slot_ = -1;
  focusKey_ = -1;
  rebuild();
}

void NetworkTool::setHover(int linkIndex) {
  const auto& sc = neural_.scene();
  const int slot = linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) ? sc.links[static_cast<size_t>(linkIndex)].slot : -1;
  if (slot == hover_) return;
  hover_ = slot;
  auto s = sc;  // seul le libellé change : aucun nœud, aucune liaison ne bouge
  s.hoverLink = slot >= 0 ? linkIndex : -1;
  neural_.setScene(std::move(s));
}

void NetworkTool::addRoute(int slot) {
  if (!belongs(slot) || present(slot)) return;
  const auto& i = routeSlotInfo(slot);
  ctx_.proc.applyTopology({RouteTable::Op::add(i.src, i.dst)});  // transaction validée (classe B-T2 calculée, Undo)
  readData(data_);
  signature_ = signatureOf(data_);
  slot_ = slot;
  const auto [a, b] = endKeys(slot);
  if (!(focusKey_ == a || focusKey_ == b)) focusKey_ = a;
  syncInspector();
  rebuild();
}

void NetworkTool::removeRoute(int slot) {
  const auto id = routeId(slot);
  if (!belongs(slot) || id == 0) return;
  ctx_.proc.applyTopology({RouteTable::Op::remove(id)});  // transaction validée (Undo) ; l'emplacement reste sélectionné
  readData(data_);
  signature_ = signatureOf(data_);
  slot_ = slot;
  rebuild();
}

void NetworkTool::editDepth() {
  if (slot_ < 0 || !present(slot_)) return;
  ContinuousControl* d = nullptr;
  if (view_ == 0) d = card_.depth();
  else if (auto* r = table_.rowFor(slot_)) d = &r->depth();
  if (d == nullptr) return;
  d->grabKeyboardFocus();
  d->beginNumericEntry();
}

int NetworkTool::layoutBar(juce::Rectangle<int>* area, bool apply) {
  const int width = area != nullptr ? area->getWidth() : 0;
  struct Item {
    juce::Component* c;
    int w;
  };
  std::vector<Item> items{{&viewTabs_, std::max(viewTabs_.preferredWidth(), viewTabs_.r1Width()) + 8}};
  if (extra_ != nullptr) items.push_back({extra_, extraW_});
  items.push_back({&stateTabs_, std::max(stateTabs_.preferredWidth(), stateTabs_.r1Width()) + 8});
  items.push_back({&avail_, std::max(190, avail_.r1Width())});
  items.push_back({&filter_, 200});
  constexpr int kRowH = 34, kGap = 10, kCounterW = 300;
  std::vector<std::vector<Item>> rows(1);
  int x = 0;
  for (const auto& it : items) {
    const int w = std::min(it.w, std::max(60, width));
    if (x > 0 && x + w > width) {
      rows.emplace_back();
      x = 0;
    }
    rows.back().push_back({it.c, w});
    x += w + kGap;
  }
  const bool counterInline = x + kCounterW <= width;
  const int n = static_cast<int>(rows.size()) + (counterInline ? 0 : 1);
  if (apply && area != nullptr) {
    auto bar = area->removeFromTop(n * kRowH);
    for (size_t r = 0; r < rows.size(); ++r) {
      auto row = bar.removeFromTop(kRowH);
      for (const auto& it : rows[r]) {
        it.c->setBounds(row.removeFromLeft(it.w).reduced(0, 3));
        row.removeFromLeft(kGap);
      }
      if (r + 1 == rows.size() && counterInline) counter_.setBounds(row.removeFromRight(std::min(kCounterW, row.getWidth())).reduced(4, 4));
    }
    if (!counterInline) counter_.setBounds(bar.removeFromTop(kRowH).reduced(4, 4));
  }
  return n * kRowH;
}

void NetworkTool::setBarExtra(juce::Component* c, int width) {
  extra_ = c;
  extraW_ = width;
  if (c != nullptr) addAndMakeVisible(c);
  resized();
}

int NetworkTool::minimumHeight(int width) const {
  juce::Rectangle<int> a(0, 0, width, 1000);
  const int bar = const_cast<NetworkTool*>(this)->layoutBar(&a, false);
  return bar + 6 + 260 + 4 + 22;
}

void NetworkTool::resized() {
  auto r = getLocalBounds();
  hint_.setBounds(r.removeFromBottom(22));
  r.removeFromBottom(4);
  layoutBar(&r, true);
  r.removeFromTop(6);
  table_.setBounds(r);
  auto n = r;
  card_.setBounds(n.removeFromRight(juce::jlimit(200, 300, n.getWidth() / 3)));
  n.removeFromRight(10);
  neural_.setBounds(n);
  // la scène suit la zone (positions fixes pour une taille donnée, NN-09) ; outil masqué : au prochain affichage
  if (isShowing()) rebuild();
  else pending_ = true;
}

}  // namespace sbd::ui
