#include "ui/FmInteractionPanel.h"

#include <algorithm>
#include <cmath>

#include "ui/day/DayStyle.h"
#include "ui/r2/R2Style.h"

namespace sbd::ui {
namespace net = sbd::r2::net;
namespace {
juce::String u8(const char* s) { return juce::String::fromUTF8(s); }
juce::String routeName(int slot) {
  const auto& r = routeSlotInfo(slot);
  return juce::String(nodeName(r.src)) + u8(" → ") + nodeName(portNode(r.dst));
}
void label(juce::Label& l, const char* text, float size = 12.0f, bool bold = false) {
  l.setText(u8(text), juce::dontSendNotification);
  l.setFont(sbd::r2::labelFont(size, bold));
  l.setColour(juce::Label::textColourId, day::graphite);
  l.setBorderSize({});
  l.setInterceptsMouseClicks(false, false);
}
// Keep the familiar OP numbers; left-to-right makes the usual 4 -> 3 -> 2 -> 1 cascade readable.
void spreadOperators(net::Scene& s, float radius) {
  auto a = s.area.reduced(radius + 14.0f, 0.0f);
  for (auto& n : s.nodes) {
    const auto p = juce::Point<float>(a.getX() + (4 - n.key) * a.getWidth() / 3.0f, a.getCentreY());
    n.box = juce::Rectangle<float>(radius * 2.0f, radius * 2.0f).withCentre(p);
    n.in = n.out = p;
  }
}
juce::MouseEvent releaseEvent(juce::Component& c) {
  auto now = juce::Time::getCurrentTime();
  return {juce::Desktop::getInstance().getMainMouseSource(), {-100.0f, -100.0f}, {}, 0, 0, 0, 0, 0, &c, &c, now, {}, now, 1, false};
}
}  // namespace

class FmInteractionPanel::StructurePreview final : public juce::Component {
 public:
  void setStructure(int index) {
    RouteTable t;
    t.apply(fmTopologyOps(t, index));
    data_.routes = t.routes();
    data_.base.fill(3.0f);  // Schematic line weight, never shown as a parameter or sent to the engine.
    repaint();
  }
  void paint(juce::Graphics& g) override {
    g.setColour(day::smoke);
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 5.0f);
    if (bool(getProperties()["u1Fm"])) {
      const float x = getWidth() * .5f, h = float(getHeight());
      juce::Point<float> points[]{{}, {x,h-9}, {x-32,h*.5f+2}, {x+32,h*.5f+2}, {x,12}};
      g.setColour(day::titanium);
      g.setFont(day::painter().font(8,day::Face::label));
      g.drawText("PREVIEW",8,3,54,12,juce::Justification::centredLeft);
      g.setColour(day::orange);
      for (const auto& r : data_.routes) {
        const auto a=points[r.src], b=points[portNode(r.dst)];
        if (a==b) g.drawEllipse(a.x+2,a.y-10,11,11,1);
        else g.drawLine({a,b},1.2f);
      }
      for (int i=1;i<=4;++i) {
        const auto disc=juce::Rectangle<float>(10,10).withCentre(points[i]);
        g.setColour(day::graphite); g.fillEllipse(disc);
        g.setColour(day::orange); g.drawEllipse(disc,1);
      }
      return;
    }
    net::ViewState v;
    auto s = net::fmScene(getLocalBounds().toFloat().reduced(8.0f, 7.0f), data_, v);
    spreadOperators(s, 15.0f);
    s.plainLoop = true;
    net::paintScene(g, s);
  }
 private:
  net::RouteData data_;
};


void FmInteractionPanel::OpSelector::resized() {
  juce::ComboBox::resized();
  for(auto* c:getChildren()) c->setVisible(false);
  setInterceptsMouseClicks(true,false);
}
void FmInteractionPanel::OpSelector::mouseDown(const juce::MouseEvent& e) {
  start=-1;
  grabKeyboardFocus();
  if(e.mods.isPopupMenu()) showPopup();
  else if(e.mods.isLeftButtonDown()) start=getSelectedItemIndex();
}
void FmInteractionPanel::OpSelector::mouseDrag(const juce::MouseEvent& e) {
  if(start>=0) setSelectedItemIndex(std::clamp(start-juce::roundToInt(e.getDistanceFromDragStartY()/18.f),0,3),
                                    juce::sendNotificationSync);
}
bool FmInteractionPanel::OpSelector::keyPressed(const juce::KeyPress& k) {
  using K=juce::KeyPress;
  const auto code=k.getKeyCode();
  if(code==K::returnKey || code==K::spaceKey || (code==K::F10Key && k.getModifiers().isShiftDown())) {showPopup();return true;}
  int i=getSelectedItemIndex();
  if(code==K::homeKey) i=0;
  else if(code==K::endKey) i=3;
  else if(code==K::leftKey || code==K::upKey) --i;
  else if(code==K::rightKey || code==K::downKey) ++i;
  else return false;
  setSelectedItemIndex(std::clamp(i,0,3),juce::sendNotificationSync);
  return true;
}
void FmInteractionPanel::OpSelector::paint(juce::Graphics& g) {
  const float cy=getHeight()*.5f;
  const juce::Point<float> centre(20,cy);
  g.setGradientFill({juce::Colours::white,8,cy-12,day::titanium,32,cy+15,false});
  g.fillEllipse(4,cy-16,32,32);
  g.setColour(day::smoke);g.drawEllipse(4,cy-16,32,32,1);
  for(int j=0;j<4;++j) {
    const bool current=getSelectedItemIndex()==j;
    float y=cy+(j-1.5f)*15.f;
    if(current) {
      auto delta=juce::Point<float>(48,y)-centre;
      g.setColour(day::graphite);
      g.drawLine({centre,centre+delta*(15.f/delta.getDistanceFromOrigin())},2.5f);
    }
    g.setColour(current?day::orange:day::smoke);
    g.fillEllipse(43,y-2,4,4);
    g.setFont(day::painter().font(11.5f,current?day::Face::bold:day::Face::label));
    g.drawText(getItemText(j),51,int(y)-7,getWidth()-52,15,juce::Justification::centredLeft,false);
  }
  if(hasKeyboardFocus(true)) { g.setColour(day::graphite); g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),4,1); }
}

FmInteractionPanel::FmInteractionPanel(UiContext& c) : ctx_(c), neural_(*this, u8("Interactions entre les opérateurs FM")) {
  setComponentID("fm.interactions");
  setInterceptsMouseClicks(false,true);
  setFocusContainerType(FocusContainerType::keyboardFocusContainer);
  getProperties().set("dayWorkflow", true);
  sbd::r2::HudMount mount;
  mount.domain = sbd::r2::Domain::Fm;
  mount.title = "WHO TRANSFORMS WHOM?";
  mount.source = "FM";
  mount.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base};
  neural_.setMount(mount);
  neural_.setDescription(u8("Sélectionner une flèche pour régler son intensité. Relier deux opérateurs par glissement, ou avec les listes source et destination."));
  for (auto* p : {&editPlate_, &structurePlate_}) addAndMakeVisible(p);
  for (auto* p : std::initializer_list<juce::Component*>{&neural_, &source_, &destination_, &structures_, &connect_, &apply_,
        &sourceLabel_, &destinationLabel_, &status_, &hint_, &selection_, &structureHint_, &output_}) addAndMakeVisible(p);
  label(sourceLabel_, "SOURCE", 11, true); label(destinationLabel_, "TRANSFORMS", 11, true);
  label(selection_, "", 13, true); label(status_, "");
  label(hint_, "Choisir une flèche · Relier deux opérateurs par glissement", 11);
  label(structureHint_, "Aperçu uniquement · appliquer pour changer les liaisons", 11);
  label(output_, "", 11);
  for (int n = 1; n <= 4; ++n) {
    source_.addItem("OP" + juce::String(n), n);
    destination_.addItem("OP" + juce::String(n), n);
  }
  source_.setTitle(u8("Opérateur qui transforme"));
  destination_.setTitle(u8("Opérateur transformé"));
  help::tag(source_, "ui.u1.fm.source", help::Gest::Detent, help::textCaption());
  help::tag(destination_, "ui.u1.fm.destination", help::Gest::Detent, help::textCaption());
  source_.setComponentID("fm.interactions.source"); destination_.setComponentID("fm.interactions.destination");
  const auto choose = [this] {
    if (!updating_) selectSlot(routeSlot(source_.getSelectedId(), destination_.getSelectedId()));
  };
  source_.onChange = choose; destination_.onChange = choose;
  connect_.setComponentID("fm.interactions.connect");
  connect_.onClick = [this] { if (isPresent(slot_)) removeSelected(); else connectSelected(); };
  for (int i = 0; i < kNumFmTopologies; ++i) structures_.addItem(fmTopologyName(i), i + 1);
  structures_.setTitle(u8("Aperçu d’une structure FM")); structures_.setComponentID("fm.interactions.structure");
  help::tag(structures_, "ui.sd.fm.structure_preview", help::Gest::List, help::textCaption());
  structures_.onChange = [this] { if (!updating_) previewStructure(structures_.getSelectedId() - 1); };
  apply_.setButtonText("APPLY");
  apply_.setComponentID("fm.interactions.apply");
  apply_.setTooltip(u8("Remplace les connexions entre opérateurs. Les intensités et les réglages des opérateurs sont conservés. Annulable."));
  help::tag(apply_, "ui.sd.fm.structure_apply", help::Gest::Action, help::textCaption());
  apply_.onClick = [this] { applyStructure(structure_); };
  preview_ = std::make_unique<StructurePreview>();
  preview_->setTitle(u8("Aperçu de structure, sans modification du son"));
  help::tag(*preview_,"ui.u1.fm.preview",help::Gest::None);
  preview_->setInterceptsMouseClicks(true, false); addAndMakeVisible(*preview_);
  for (int s = 0; s < kMaxRoutes; ++s) if (validSlot(s)) makeDepth(s);
  previewStructure(0);
  slot_ = routeSlot(kNodeOP2, kNodeOP1);
  refresh(); updateSelection();
}

FmInteractionPanel::~FmInteractionPanel() { cancelGestures(); }
bool FmInteractionPanel::validSlot(int s) const { return s >= 0 && s < kMaxRoutes && routeSlotInfo(s).kind == RouteKind::Internal; }
bool FmInteractionPanel::isPresent(int s) const {
  if (!validSlot(s)) return false;
  const auto& info = routeSlotInfo(s);
  return std::any_of(data_.routes.begin(), data_.routes.end(), [&](const Route& r) { return r.src == info.src && r.dst == info.dst; });
}
ContinuousControl* FmInteractionPanel::depthControl() const { return validSlot(slot_) ? depths_[static_cast<size_t>(slot_)].get() : nullptr; }
juce::Component& FmInteractionPanel::previewComponent() { return *preview_; }
void FmInteractionPanel::makeDepth(int s) {
  auto& d = depths_[static_cast<size_t>(s)];
  d = std::make_unique<ContinuousControl>(ctx_, routeSlotInfo(s).depthParam, Form::Rotary, Density::Micro);
  d->getProperties().set("u1Moog",true);
  d->setCaption("INTENSITY"); d->setCritical(true); d->setVividArc(true);
  addChildComponent(*d);
}
void FmInteractionPanel::cancelGestures() {
  if (cancelling_) return;
  cancelling_ = true;
  auto e = releaseEvent(neural_);
  if (neural_.connecting()) neural_.mouseDrag(e);  // abandon connection outside every node before releasing
  neural_.mouseUp(e);
  for (int s = 0; s < kMaxRoutes; ++s) if (depths_[static_cast<size_t>(s)] && depths_[static_cast<size_t>(s)]->inGesture()) {
    const auto b = depths_[static_cast<size_t>(s)]->getBounds();
    const bool shown = depths_[static_cast<size_t>(s)]->isVisible();
    makeDepth(s); depths_[static_cast<size_t>(s)]->setBounds(b); depths_[static_cast<size_t>(s)]->setVisible(shown);
  }
  cancelling_ = false;
}
bool FmInteractionPanel::selectDepth(ParamId id) {
  for (int s = 0; s < kMaxRoutes; ++s) if (validSlot(s) && routeSlotInfo(s).depthParam == id) { selectSlot(s); return true; }
  return false;
}
void FmInteractionPanel::selectSlot(int s) {
  if (!validSlot(s)) return;
  if (slot_ != s) cancelGestures();
  slot_ = s;
  focus_ = -1;
  if (ctx_.select) ctx_.select(routeSlotInfo(s).depthParam);
  updateSelection(); rebuild();
}
void FmInteractionPanel::updateSelection() {
  updating_ = true;
  for (int s = 0; s < kMaxRoutes; ++s) if (depths_[static_cast<size_t>(s)]) depths_[static_cast<size_t>(s)]->setVisible(s == slot_);
  if (validSlot(slot_)) {
    const auto& info = routeSlotInfo(slot_);
    source_.setSelectedId(info.src, juce::dontSendNotification); destination_.setSelectedId(portNode(info.dst), juce::dontSendNotification);
    const bool present = isPresent(slot_);
    connect_.setButtonText(present ? "REMOVE" : "LINK");
    connect_.setTitle(connect_.getButtonText() + " " + routeName(slot_));
    help::tag(connect_, present ? "ui.eng.net.remove" : "ui.eng.net.connect", help::Gest::Action, help::textCaption());
    selection_.setText(routeName(slot_) + (info.src == portNode(info.dst) ? u8(" · feedback") : juce::String()), juce::dontSendNotification);
    status_.setText(!present ? u8("Not linked · intensity stored") : std::fabs(data_.base[static_cast<size_t>(slot_)]) < 0.00001f
                     ? u8("Linked · zero intensity") : noEffect[size_t(slot_)] ? juce::String() : u8("Linked · the source transforms the destination"), juce::dontSendNotification);
    if(getParentComponent()) getParentComponent()->repaint();
    depthControl()->setInactive(!present, help::line("reason.no_route", help::Lang::En));
  }
  updating_ = false;
  resized();
}
void FmInteractionPanel::refresh() {
  net::RouteData next;
  next.routes = ctx_.proc.currentRoutes();
  std::vector<long long> sig;
  for (const auto& r : next.routes) sig.insert(sig.end(), {r.id, r.src, r.dst, static_cast<int>(r.cls), r.enabled});
  for (int s = 0; s < kMaxRoutes; ++s) if (validSlot(s)) {
    next.base[static_cast<size_t>(s)] = ctx_.proc.parameters().base(idx(routeSlotInfo(s).depthParam));
    sig.push_back(noEffect[size_t(s)]);
    sig.push_back(std::llround(next.base[static_cast<size_t>(s)] * 10000.0f));
  }
  const bool changed = sig != signature_;
  data_ = std::move(next); signature_ = std::move(sig);
  if (changed) { updateSelection(); rebuild(); }
  if (auto* d = depthControl()) d->tick();
  syncOutput();
}
void FmInteractionPanel::syncOutput() {
  static constexpr ParamId level[] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
  static constexpr ParamId mute[] = {ParamId::Op1Mute, ParamId::Op2Mute, ParamId::Op3Mute, ParamId::Op4Mute};
  static constexpr ParamId enable[] = {ParamId::Op1Enable, ParamId::Op2Enable, ParamId::Op3Enable, ParamId::Op4Enable};
  juce::String text = u8("VERS LE MIX  ");
  for (int k = 3; k >= 0; --k) {
    const auto base = [&](ParamId p) { return ctx_.proc.parameters().base(idx(p)); };
    text += "OP" + juce::String(k + 1) + ": ";
    text += base(enable[k]) < 0.5f ? u8("éteint") : base(mute[k]) >= 0.5f ? u8("muet") : juce::String(base(level[k]), 2);
    if (k) text += u8("  ·  ");
  }
  if (text != output_.getText()) output_.setText(text, juce::dontSendNotification);
}
void FmInteractionPanel::rebuild() {
  if (neural_.getWidth() <= 0 || neural_.getHeight() <= 0) return;
  net::ViewState view; view.focusSlot = slot_; view.focusKey = focus_;
  auto s = net::fmScene(neural_.sceneArea(), data_, view);
  if(panel_.isEmpty()) spreadOperators(s,23.f);
  else {
    s.workflowNodes=true;
    const auto area=neural_.getLocalBounds().toFloat();
    for(auto& n:s.nodes) {
      auto px=n.key==2?150.f:n.key==3?area.getWidth()-150.f:area.getCentreX();
      auto py=area.getHeight()*(n.key==4?120.f:n.key==1?470.f:300.f)/612.f;
      n.in=n.out={px,py};
      n.box=juce::Rectangle<float>(112,64).withCentre(n.in);
      n.colour=day::orange;
    }
  }
  s.valueChips = true; s.plainLoop = true;
  for (size_t i = 0; i < s.links.size(); ++i) {
    auto& l = s.links[i];
    if(!panel_.isEmpty()) {
      l.colour=day::orange;
      l.inactive |= validSlot(l.slot) && noEffect[size_t(l.slot)];
    }
    l.text = routeName(l.slot) + (l.ghost ? u8(" · not linked") : u8(" · intensity ") + juce::String(data_.base[static_cast<size_t>(l.slot)], 2));
    if (!l.ghost) l.value = juce::String(data_.base[static_cast<size_t>(l.slot)], 2);
    if (l.slot == hover_) s.hoverLink = static_cast<int>(i);
  }
  net::placeValueChips(s); neural_.setScene(std::move(s));
}
void FmInteractionPanel::connectSelected() { if (validSlot(slot_)) hostConnect(slot_); }
void FmInteractionPanel::removeSelected() {
  if (!validSlot(slot_)) return;
  cancelGestures(); const auto info = routeSlotInfo(slot_);
  for (const auto& r : ctx_.proc.currentRoutes()) if (r.src == info.src && r.dst == info.dst) {
    ctx_.proc.applyTopology({RouteTable::Op::remove(r.id)}); break;
  }
  refresh();
}
void FmInteractionPanel::previewStructure(int index) {
  if (index < 0 || index >= kNumFmTopologies) return;
  structure_ = index; structures_.setSelectedId(index + 1, juce::dontSendNotification);
  preview_->setStructure(index);
  structureHint_.setText(u8("Aperçu uniquement · appliquer pour changer les liaisons"), juce::dontSendNotification);
}
bool FmInteractionPanel::applyStructure(int index) {
  if (index < 0 || index >= kNumFmTopologies) return false;
  cancelGestures();
  const auto result = ctx_.proc.applyFmTopology(index);
  if (!result.ok) { structureHint_.setText(u8("Structure non appliquée"), juce::dontSendNotification); return false; }
  previewStructure(index); refresh();
  int silent = 0;
  for (const auto& r : data_.routes) {
    const int s = routeSlot(r.src, r.dst);
    if (validSlot(s) && std::fabs(data_.base[static_cast<size_t>(s)]) < 0.00001f) ++silent;
  }
  structureHint_.setText(silent ? juce::String(silent) + u8(" liaison(s) à intensité nulle · choisir puis doser")
                               : u8("Structure appliquée · réglages des opérateurs conservés"), juce::dontSendNotification);
  return true;
}
int FmInteractionPanel::linkSlot(int i) const { const auto& s = neural_.scene(); return i >= 0 && i < static_cast<int>(s.links.size()) ? s.links[static_cast<size_t>(i)].slot : -1; }
void FmInteractionPanel::hostFocusNode(int key) {
  if (key < kNodeOP1 || key > kNodeOP4) return;
  // NeuralView has just started a possible connection drag: do not cancel that gesture here.
  focus_ = key;
  const int s = routeSlot(key, destination_.getSelectedId());
  if (validSlot(s)) slot_ = s;
  updateSelection(); rebuild();
}
void FmInteractionPanel::hostSelectLink(int i, bool) { selectSlot(linkSlot(i)); }
void FmInteractionPanel::hostClearLink() { focus_ = -1; hover_ = -1; rebuild(); }
void FmInteractionPanel::hostClearSelection() { hostClearLink(); }
void FmInteractionPanel::hostSetHover(int i) {
  const int s = linkSlot(i); if (hover_ == s) return; hover_ = s;
  auto scene = neural_.scene(); scene.hoverLink = i; neural_.setScene(std::move(scene));
}
bool FmInteractionPanel::hostLinkPresent(int i) const { return isPresent(linkSlot(i)); }
void FmInteractionPanel::hostActivate(int i) {
  const int s = linkSlot(i); if (!validSlot(s)) return; selectSlot(s);
  if (!isPresent(s)) connectSelected(); else if (auto* d = depthControl()) { d->grabKeyboardFocus(); d->beginNumericEntry(); }
}
void FmInteractionPanel::hostRemove(int i) { const int s = linkSlot(i); if (validSlot(s)) { selectSlot(s); removeSelected(); } }
int FmInteractionPanel::hostConnectSlot(int from, int to) const { const int s = routeSlot(from, to); return validSlot(s) ? s : -1; }
void FmInteractionPanel::hostConnect(int s) {
  if (!validSlot(s)) return;
  const auto info = routeSlotInfo(s); netConnect(ctx_.proc, info.src, info.dst); refresh(); selectSlot(s);
}
ParamId FmInteractionPanel::hostDepthParam(int s) const { return isPresent(s) ? routeSlotInfo(s).depthParam : ParamId::Count; }
void FmInteractionPanel::hostLinkMenu(int i) {
  const int s = linkSlot(i); if (!isPresent(s)) return; selectSlot(s);
  juce::PopupMenu menu; menu.addItem(1, u8("Saisir l’intensité…")); menu.addItem(2, "Retirer la connexion");
  juce::Component::SafePointer<FmInteractionPanel> safe(this);
  menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&neural_).withMousePosition(), [safe, s](int choice) {
    if (safe == nullptr || choice == 0) return;
    safe->selectSlot(s); if (choice == 2) safe->removeSelected(); else if (auto* d = safe->depthControl()) d->beginNumericEntry();
  });
}
void FmInteractionPanel::arrange(juce::Rectangle<int> left, juce::Rectangle<int> editor) {
  if(left==panel_ && card_==editor) return;
  panel_=left; card_=editor;
  for(auto* c:std::initializer_list<juce::Component*>{&structurePlate_,&editPlate_,&hint_,&output_,&structureHint_}) c->setVisible(false);
  preview_->getProperties().set("u1Fm",true);
  help::tag(structures_, "ui.u1.fm.preview", help::Gest::List, help::textCaption());
  resized();
}
void FmInteractionPanel::resized() {
  if(!panel_.isEmpty()) {
    const int x=panel_.getX()+36,y=panel_.getY()+52,w=panel_.getWidth()-72;
    structures_.setBounds(x,y,w-328,34);
    preview_->setBounds(x+w-318,y-5,150,44);
    apply_.setBounds(x+w-158,y,158,34);
    neural_.setBounds(x,y+52,w,panel_.getHeight()-122);
    const int a=card_.getX(),b=card_.getY();
    selection_.setBounds(a+140,b+4,card_.getWidth()-150,20);
    sourceLabel_.setBounds(a+12,b+30,110,18); destinationLabel_.setBounds(a+132,b+30,110,18);
    source_.setBounds(a+12,b+48,110,68); destination_.setBounds(a+132,b+48,110,68);
    connect_.setBounds(a+16,b+134,220,30);
    status_.setBounds(a+16,b+170,card_.getWidth()-198,36);
    for(auto& d:depths_) if(d) d->setBounds(card_.getRight()-166,b+25,152,176);
    rebuild(); return;
  }
  auto r = getLocalBounds();
  juce::Rectangle<int> graph, edit, structure;
  if (getWidth() > 720) {
    const int ew = juce::jlimit(230, 270, getWidth() / 4), sw = juce::jlimit(220, 280, getWidth() / 4);
    structure = r.removeFromRight(sw); r.removeFromRight(10); edit = r.removeFromRight(ew); r.removeFromRight(10); graph = r;
  } else {
    graph = r.removeFromTop(226); r.removeFromTop(10);
    edit = r.removeFromLeft((r.getWidth() - 10) / 2); r.removeFromLeft(10); structure = r;
  }
  hint_.setBounds(graph.removeFromBottom(20)); output_.setBounds(graph.removeFromBottom(22)); neural_.setBounds(graph);
  editPlate_.setBounds(edit); structurePlate_.setBounds(structure);
  auto e = edit.reduced(10).withTrimmedTop(28);
  selection_.setBounds(e.removeFromTop(22));
  auto heads = e.removeFromTop(17), choices = e.removeFromTop(30);
  const int half = (choices.getWidth() - 8) / 2;
  sourceLabel_.setBounds(heads.removeFromLeft(half)); heads.removeFromLeft(8); destinationLabel_.setBounds(heads);
  source_.setBounds(choices.removeFromLeft(half)); choices.removeFromLeft(8); destination_.setBounds(choices);
  e.removeFromTop(4); status_.setBounds(e.removeFromBottom(32));
  auto knob = e.removeFromLeft(std::min(106, e.getWidth() / 2));
  for (auto& d : depths_) if (d) d->setBounds(knob);
  connect_.setBounds(e.withSizeKeepingCentre(e.getWidth(), 34));
  auto p = structure.reduced(10).withTrimmedTop(28);
  structures_.setBounds(p.removeFromTop(30)); p.removeFromTop(5);
  structureHint_.setBounds(p.removeFromBottom(34)); p.removeFromBottom(4); apply_.setBounds(p.removeFromBottom(31)); p.removeFromBottom(5);
  preview_->setBounds(p); rebuild();
}

}  // namespace sbd::ui
