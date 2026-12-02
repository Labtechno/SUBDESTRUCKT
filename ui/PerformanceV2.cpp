// SUBDESTRUCKT — UI — PERFORMANCE, deuxième passe (ARCH-UI-04-R2-K), composition validée par le propriétaire sur la
// maquette n° 8 le 2026-12-02. Vue PERFORMANCE en service depuis l'étape K-7 (MainEditor) ; l'ancienne vue de R2-J
// (PerformanceView.cpp) reste compilée, non montée, pour un retour arrière en une ligne jusqu'à l'essai en main.
//
// Étape K-2 (ossature) : disposition, boutons NEXUS Micro à arc de valeur vif, 72 commandes liées à des paramètres
// existants, trois sélecteurs de type de filtre. Les écrans du prisme, de l'onde FM et de la figure croisée sont des
// emplacements annoncés comme tels (étapes K-4 à K-6). Étape K-3 : écran X-Y (XyScope, ui/Monitors.h).
// Aucun paramètre nouveau, aucun accès au moteur.
#include <algorithm>

#include "Monitors.h"
#include "Views.h"
#include "ui/PerfScreens.h"
#include "ui/r2/R2Style.h"
#include "ui/r2/Labels.h"

namespace sbd::ui {

namespace {

namespace geo {
constexpr int kG = tok::gap, kP = tok::pad, kHead = tok::sectionHead;
constexpr int kCellW = tok::nexusMicro.w, kCellH = tok::nexusMicro.h;  // 64 x 74
constexpr int kPitchX = kCellW + kG, kPitchY = kCellH + kG;            // 72, 82
constexpr int kStripH = kHead + 2 * kP + kCellH;                       // 112
constexpr int kCenterW = 448, kSideMinW = 480;
constexpr int kRowLfoH = kHead + 2 * kP + 2 * kCellH + kG;             // 194 : deux rangées
constexpr int kRowToneH = kHead + 2 * kP + 3 * kCellH + 2 * kG;        // 276 : trois rangées
constexpr int kMonitorH = 141, kFilterBandH = 63;
constexpr int kMinW = 2 * kSideMinW + kCenterW + 4 * kG;               // 1440
constexpr int kMinH = 818;
}  // namespace geo

// Sélecteur compact d'un paramètre à choix, dans une cellule NEXUS Micro (64 x 74) : libellé, option courante, liste au
// clic. Composant NOUVEAU du lot (maquette n° 8 : « forme d'un LFO en petit sélecteur ») ; un geste hôte complet par choix.
class MicroChoice : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  MicroChoice(UiContext& c, ParamId id, juce::String caption, juce::Colour accent)
      : BoundControl(c), id_(id), caption_(nomenclatureCaption(id, "MICRO CHOICE", caption)), accent_(accent), link_(c.proc, id, [this] { repaint(); }) {
    const int n = std::max(1, choiceCount(id));
    for (int k = 0; k < n; ++k) options_.add(nomenclatureCaption(id, "SYNAPTIC TRACK", juce::String(choiceLabel(id, k)), k));
    const auto& s = paramSpec(id);
    setTitle(s.name);
    setHelpText(s.stableId);
    setTooltip(juce::String(s.name) + "\n" + s.stableId);
    setWantsKeyboardFocus(true);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
  }
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override { link_.complete(base); }
  float shownBase() const override { return link_.base(); }
  const char* labelFamily() const override { return "MICRO CHOICE"; }
  juce::String labelShown() const override { return caption_; }
  juce::StringArray optionsShown() const override { return options_; }
  int index() const { return juce::jlimit(0, options_.size() - 1, static_cast<int>(link_.base() + 0.5f)); }
  juce::Rectangle<float> box() const { return juce::Rectangle<float>(1.0f, 24.0f, static_cast<float>(getWidth()) - 2.0f, 26.0f); }
  juce::Rectangle<float> textBox() const { return box().reduced(2.0f, 1.0f); }
  bool textFits() const override {
    // option : une ligne, sinon deux lignes coupées à l'espace (règle du Design System pour les libellés, fittedText)
    const auto f = uiFont(9.5f, true);
    for (const auto& o : options_)
      if (!sbd::r2::draw::fitsText(f, o, textBox().getWidth(), true)) return false;
    return juce::GlyphArrangement::getStringWidth(uiFont(10.0f), caption_) <= static_cast<float>(getWidth()) - 2.0f;
  }
  void paint(juce::Graphics& g) override {
    g.setColour(tok::text);
    g.setFont(uiFont(10.0f));
    g.drawText(caption_, getLocalBounds().removeFromTop(16), juce::Justification::centred, false);
    const auto b = box();
    g.setColour(tok::carbon);
    g.fillRoundedRectangle(b, 3.0f);
    g.setColour(hasKeyboardFocus(false) ? tok::focus : accent_.withAlpha(0.85f));
    g.drawRoundedRectangle(b.reduced(0.5f), 3.0f, 1.2f);
    sbd::r2::draw::fittedText(g, options_[index()], textBox(), uiFont(9.5f, true), tok::text, juce::Justification::centred, true);
    juce::Path tri;  // repère de liste
    const float cx = static_cast<float>(getWidth()) * 0.5f, y = b.getBottom() + 8.0f;
    tri.addTriangle(cx - 4.0f, y, cx + 4.0f, y, cx, y + 5.0f);
    g.setColour(tok::textDim);
    g.fillPath(tri);
  }
  // liste des options : clic (gauche ou droit), Entrée, Espace, Maj + F10 (même fonction, AX-MENU)
  void openList() {
    if (ctx_.select) ctx_.select(id_);
    juce::PopupMenu m;
    for (int k = 0; k < options_.size(); ++k) m.addItem(k + 1, options_[k], true, k == index());
    juce::Component::SafePointer<MicroChoice> self(this);
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this), [self](int r) {
      if (self != nullptr && r > 0) self->link_.complete(static_cast<float>(r - 1));
    });
  }
  void mouseDown(const juce::MouseEvent&) override {
    grabKeyboardFocus();
    openList();
  }
  // clavier : mêmes touches que SYNAPTIC TRACK (AX-03)
  bool keyPressed(const juce::KeyPress& k) override {
    const int n = options_.size(), code = k.getKeyCode();
    if (code == juce::KeyPress::upKey || code == juce::KeyPress::leftKey) return link_.complete(static_cast<float>(std::max(0, index() - 1))), true;
    if (code == juce::KeyPress::downKey || code == juce::KeyPress::rightKey) return link_.complete(static_cast<float>(std::min(n - 1, index() + 1))), true;
    if (code == juce::KeyPress::homeKey) return link_.complete(0.0f), true;
    if (code == juce::KeyPress::endKey) return link_.complete(static_cast<float>(n - 1)), true;
    if (code == juce::KeyPress::returnKey || code == juce::KeyPress::spaceKey) return openList(), true;
    if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return openList(), true;
    if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return link_.complete(paramSpec(id_).defaultValue), true;
    return false;
  }
  // accessibilité : liste déroulante, valeur = option affichée (modifiable par son nom)
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    struct Value : juce::AccessibilityTextValueInterface {
      explicit Value(MicroChoice& c) : c_(c) {}
      bool isReadOnly() const override { return false; }
      juce::String getCurrentValueAsString() const override { return c_.options_[c_.index()]; }
      void setValueAsString(const juce::String& v) override {
        const int k = c_.options_.indexOf(v, true);
        if (k >= 0) c_.link_.complete(static_cast<float>(k));
      }
      MicroChoice& c_;
    };
    return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::comboBox, juce::AccessibilityActions().addAction(
                                                                                                        juce::AccessibilityActionType::press, [this] { openList(); }),
                                                        juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
  }
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  ParamId id_;
  juce::String caption_;
  juce::Colour accent_;
  juce::StringArray options_;
  ParamLink link_;
};

// Bande des sélecteurs de type de filtre
class Band : public juce::Component {
 public:
  void paint(juce::Graphics& g) override {
    const auto r = getLocalBounds().toFloat().reduced(1.0f);
    g.setGradientFill(juce::ColourGradient(tok::panel.brighter(0.04f), r.getX(), r.getY(), tok::panel.darker(0.12f), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle(r, tok::radius);
    g.setColour(tok::panelEdge);
    g.drawRoundedRectangle(r.reduced(0.5f), tok::radius, 1.0f);
  }
};

// Cellule d'une commande contextuelle absente (FM FDBK sans auto-boucle sur la porteuse) : libellé grisé et raison en
// infobulle, à la place d'un trou dans la grille
class GhostCell : public juce::Component, public juce::SettableTooltipClient {
 public:
  explicit GhostCell(juce::String label) : label_(std::move(label)) {}
  void paint(juce::Graphics& g) override {
    g.setColour(tok::textDim.withAlpha(0.7f));
    g.setFont(uiFont(10.0f));
    g.drawText(label_, getLocalBounds().removeFromTop(16), juce::Justification::centred, false);
    const auto c = getLocalBounds().toFloat().getCentre().translated(0.0f, -1.0f);
    const float dash[2] = {3.0f, 3.0f};
    juce::Path ring, dashed;
    ring.addEllipse(c.x - 15.0f, c.y - 15.0f, 30.0f, 30.0f);
    juce::PathStrokeType(1.0f).createDashedStroke(dashed, ring, dash, 2);
    g.fillPath(dashed);
    g.drawText(juce::String::fromUTF8("\xe2\x80\x94"), getLocalBounds().removeFromBottom(16), juce::Justification::centred, false);
  }

 private:
  juce::String label_;
};

struct Item {
  ParamId id;
  const char* caption;  // nullptr : libellé de la nomenclature (NEXUS Micro), sinon libellé posé
};

class PerformanceView2 : public SpaceView, public PerfParts {
 public:
  explicit PerformanceView2(UiContext& c)
      : SpaceView(c),
        prismPlate_("WAVETABLE  //  PRISM", tok::wt),
        wtPlate_(juce::String::fromUTF8("WAVETABLE  //  POSITION \xc2\xb7 TONE"), tok::wt),
        lfoPlate_(juce::String::fromUTF8("LFO  1 \xe2\x80\x93 4"), tok::mod),
        corePlate_("SYMBIOTIC CORE", tok::cross),
        monitorPlate_("MONITOR", tok::textDim),
        movePlate_(juce::String::fromUTF8("MOVEMENT  \xc2\xb7  GLOBAL DISTORTION 1"), tok::text),
        wavePlate_("FM  //  WAVE", tok::fm),
        fmPlate_(juce::String::fromUTF8("FM  //  NETWORK \xc2\xb7 TONE"), tok::fm),
        opPlate_(juce::String::fromUTF8("FM  //  OPERATORS  1 \xe2\x80\x93 4"), tok::fm),
        ampPlate_("AMP ENVELOPE", tok::text),
        gfPlate_("GLOBAL FILTER", tok::text),
        macroPlate_("MACROS", tok::mod),
        balPlate_("BALANCE", tok::cross),
        outPlate_("OUTPUT", tok::text),
        prism_(c.proc),
        wave_(c.proc),
        figure_(c.proc),
        xy_(c.proc),
        net_(c.proc),
        monitor_(c.proc) {
    for (auto* p : plates()) addAndMakeVisible(*p);
    addAndMakeVisible(filterBand_);
    fmPlate_.addChildComponent(fdbkGhost_);
    fdbkGhost_.setTooltip(juce::String::fromUTF8("FM FDBK: no self-loop on the carrier (Engineering \xe2\x80\xba FM Network)"));
    prismPlate_.addAndMakeVisible(prism_);
    wavePlate_.addAndMakeVisible(wave_);
    corePlate_.addAndMakeVisible(figure_);
    wtPlate_.addAndMakeVisible(xy_);
    fmPlate_.addAndMakeVisible(net_);
    monitorPlate_.addAndMakeVisible(monitor_);
    monitor_.setWatch(&c.watch);
    using P = ParamId;
    fill(wtPlate_, wt_, tok::wt,
         {{P::WtX, "X"}, {P::WtY, "Y"}, {P::WtZ, "WT Z"}, {P::WtLevel, "LEVEL"}, {P::WtCoarse, "COARSE"}, {P::WtFine, "FINE"}, {P::FltWtCutoff, "CUTOFF"}, {P::FltWtRes, "RES"},
          {P::WtChar, "WT CHAR"}, {P::DstWt1Type, "DST TYPE"}, {P::DstWt1Mix, "DST MIX"}, {P::DstWt1Out, "DST GAIN"}});
    fill(lfoPlate_, lfo_, tok::mod,
         {{P::Lfo1Rate, "L1 RATE"}, {P::Lfo1Shape, "L1 SHAPE"}, {P::Lfo1Phase, "L1 PHASE"}, {P::Lfo2Rate, "L2 RATE"}, {P::Lfo2Shape, "L2 SHAPE"}, {P::Lfo2Phase, "L2 PHASE"},
          {P::Lfo3Rate, "L3 RATE"}, {P::Lfo3Shape, "L3 SHAPE"}, {P::Lfo3Phase, "L3 PHASE"}, {P::Lfo4Rate, "L4 RATE"}, {P::Lfo4Shape, "L4 SHAPE"}, {P::Lfo4Phase, "L4 PHASE"}});
    fill(corePlate_, core_, tok::cross, {{P::CrossFwd, "WT>FM"}, {P::CrossRev, "FM>WT"}, {P::CrossMaster, "CROSS LVL"}});
    fill(movePlate_, move_, tok::text,
         {{P::RndHoldRate, "S&H RATE"}, {P::RndSmoothRate, "SMOOTH"}, {P::ChaosRate, "CHAOS"}, {P::DstGl1Type, "DST TYPE"}, {P::DstGl1Mix, "DST MIX"}, {P::DstGl1Out, "DST GAIN"}});
    // FM INDEX et FM FDBK sont contextuels (route interne principale) : créés par refreshState, aux deux premières cellules
    fill(fmPlate_, fm_, tok::fm,
         {{P::FltFmCutoff, "CUTOFF"}, {P::FltFmRes, "RES"}, {P::FmCharMaster, "FM CHAR"}, {P::FmFbMode, "FB RESET"}, {P::DstFm1Type, "DST TYPE"}, {P::DstFm1Mix, "DST MIX"},
          {P::DstFm1Out, "DST GAIN"}});
    fill(opPlate_, op_, tok::fm,
         {{P::Op1Ratio, "OP1 RATIO"}, {P::Op1Fine, "OP1 FINE"}, {P::Op1Level, "OP1 LVL"}, {P::Op2Ratio, "OP2 RATIO"}, {P::Op2Fine, "OP2 FINE"}, {P::Op2Level, "OP2 LVL"},
          {P::Op3Ratio, "OP3 RATIO"}, {P::Op3Fine, "OP3 FINE"}, {P::Op3Level, "OP3 LVL"}, {P::Op4Ratio, "OP4 RATIO"}, {P::Op4Fine, "OP4 FINE"}, {P::Op4Level, "OP4 LVL"}});
    fill(ampPlate_, amp_, tok::text,
         {{P::AmpDelay, "DELAY"}, {P::AmpAttack, "ATTACK"}, {P::AmpHold, "HOLD"}, {P::AmpDecay, "DECAY"}, {P::AmpSustain, "SUSTAIN"}, {P::AmpRelease, "RELEASE"}, {P::AmpCurve, "CURVE"}});
    fill(gfPlate_, gf_, tok::text, {{P::FltGlCutoff, "CUTOFF"}, {P::FltGlRes, "RES"}});
    fill(macroPlate_, macro_, tok::mod, {{P::Macro1, "Macro 1"}, {P::Macro2, "Macro 2"}, {P::Macro3, "Macro 3"}, {P::Macro4, "Macro 4"}});
    fill(balPlate_, bal_, tok::cross, {{P::PerfBalance, "BALANCE"}});
    fill(outPlate_, out_, tok::text, {{P::OutGain, "OUT GAIN"}});
    // types de filtre : sélecteurs à plat (SYNAPTIC TRACK, gabarit Micro de 140 px)
    {
      const std::pair<ParamId, const char*> f[3] = {{P::FltWtType, "WT FILTER TYPE"}, {P::FltFmType, "FM FILTER TYPE"}, {P::FltGlType, "GLOBAL FILTER TYPE"}};
      for (const auto& [id, cap] : f) {
        auto t = std::make_unique<SynapticTrack>(c, id);
        t->setCaption(cap);
        filterBand_.addAndMakeVisible(*t);
        filters_.push_back(std::move(t));
      }
    }
    for (int k = 0; k < 4; ++k) {  // un seul nom par macro (R2-J, INC-07) : nom posé sur la sérigraphie, double-clic pour renommer
      names_[k].setEditable(false, true);
      names_[k].setFont(uiFont(10.0f, true));
      names_[k].setJustificationType(juce::Justification::centred);
      names_[k].setColour(juce::Label::textColourId, tok::mod);
      names_[k].setColour(juce::Label::backgroundColourId, tok::carbon);
      names_[k].setTooltip(juce::String::fromUTF8("Macro name (double-click to rename; saved with the preset)"));
      names_[k].setTitle("Macro name " + juce::String(k + 1));
      names_[k].onTextChange = [this, k] { ctx_.proc.setMacroName(k, names_[k].getText().toStdString()); };
      macroPlate_.addAndMakeVisible(names_[k]);
    }
    // ordre de tabulation (AX-02) : colonne WAVETABLE, colonne centrale, colonne FM, puis le bandeau ; dans chaque plaque,
    // l'ordre de lecture (rangée par rangée, de gauche à droite)
    {
      int order = 1;
      for (juce::Component* pl : std::initializer_list<juce::Component*>{&prismPlate_, &wtPlate_, &lfoPlate_, &corePlate_, &monitorPlate_, &filterBand_, &movePlate_,
                                                                       &wavePlate_, &fmPlate_, &opPlate_, &ampPlate_, &gfPlate_, &macroPlate_, &balPlate_, &outPlate_})
        pl->setExplicitFocusOrder(order++);
    }
    // repères critiques (OD-06, INT-08) : mêmes commandes que dans la vue de R2-J
    for (const auto id : {ParamId::WtX, ParamId::WtY, ParamId::WtZ, ParamId::CrossMaster})
      if (auto* c = control(id)) c->setCritical(true);
    for (auto& m : macro_)
      if (auto* c = dynamic_cast<ContinuousControl*>(m.get())) c->setCritical(true);
    refreshState();
  }
  int numTabs() const override { return 1; }
  juce::String tabName(int) const override { return "PERFORMANCE"; }
  void showTab(int) override {}
  int currentTab() const override { return 0; }
  void cancelGestures() override {
    xy_.closeGesture();
    figure_.closeGesture();
  }
  juce::Point<int> minimumSize() const override { return {geo::kMinW, geo::kMinH}; }

  void refreshState() override {
    // commandes FM contextuelles : profondeur de la route interne principale vers une porteuse, et auto-boucle de celle-ci
    const auto routes = ctx_.proc.currentRoutes();
    const auto pv = ctx_.proc.parameters().values();
    static constexpr ParamId kLevel[4] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
    int best = -1;
    std::uint32_t bestId = 0;
    bool carrierFound = false;
    for (const auto& r : routes) {
      if (r.src < kNodeOP1 || r.src > kNodeOP4 || r.dst < kNodeOP1 || r.dst > kNodeOP4 || r.src == r.dst) continue;
      const bool carrier = pv[kLevel[r.dst - 1]] > 0.0f;
      if (best < 0 || (carrier && !carrierFound) || (carrier == carrierFound && r.id < bestId)) {
        best = routeSlot(r.src, r.dst);
        bestId = r.id;
        carrierFound = carrier;
      }
    }
    ParamId index = ParamId::Count, feedback = ParamId::Count;
    if (best >= 0) {
      index = routeSlotInfo(best).depthParam;
      const int dst = routeSlotInfo(best).dst;
      for (const auto& r : routes)
        if (r.src == dst && r.dst == dst) feedback = routeSlotInfo(routeSlot(dst, dst)).depthParam;
    }
    if (index != idxTarget_ || feedback != fbTarget_) {
      idxTarget_ = index;
      fbTarget_ = feedback;
      fmIndex_.reset();
      fmFb_.reset();
      if (index != ParamId::Count) fmIndex_ = knob(fmPlate_, index, nomenclatureText("perf.fm.index", nomen::kOut, "FM INDEX"));
      if (feedback != ParamId::Count) fmFb_ = knob(fmPlate_, feedback, nomenclatureText("perf.fm.feedback", nomen::kOut, "FM FEEDBACK"));
      fdbkGhost_.setVisible(fmFb_ == nullptr);
      resized();
    }
    typeKey_ = -1;  // la règle de disponibilité est réappliquée au prochain passage
    applyTypeRules();
    const auto names = ctx_.proc.macroNames();
    for (int k = 0; k < 4 && k < static_cast<int>(macro_.size()); ++k) {
      const juce::String nm(names[static_cast<size_t>(k)]);
      if (!names_[k].isBeingEdited()) names_[k].setText(nm, juce::dontSendNotification);
      if (auto* cc = dynamic_cast<ContinuousControl*>(macro_[static_cast<size_t>(k)].get()); cc != nullptr && cc->labelShown() != nm) cc->setCaption(nm);
    }
  }

  // RK-FLT-01 : CUTOFF, RES et les réglages de distorsion suivent la règle de disponibilité de SOUND DESIGN (un réglage que
  // le type choisi n'utilise pas est marqué inactif, avec la raison ; il n'est jamais masqué ici). Appliquée dès que l'un
  // des six types change (comparaison de six entiers à chaque rafraîchissement), sans attendre la mise à jour d'état.
  void applyTypeRules() {
    using P = ParamId;
    const auto pv = ctx_.proc.parameters().values();
    static constexpr struct {
      P type;
      bool filter;
      P params[2];
    } rules[6] = {{P::FltWtType, true, {P::FltWtCutoff, P::FltWtRes}},   {P::FltFmType, true, {P::FltFmCutoff, P::FltFmRes}},
                  {P::FltGlType, true, {P::FltGlCutoff, P::FltGlRes}},   {P::DstWt1Type, false, {P::DstWt1Mix, P::DstWt1Out}},
                  {P::DstFm1Type, false, {P::DstFm1Mix, P::DstFm1Out}}, {P::DstGl1Type, false, {P::DstGl1Mix, P::DstGl1Out}}};
    long key = 0;
    for (const auto& r : rules) key = key * 16 + pv.choice(r.type);
    if (key == typeKey_) return;
    typeKey_ = key;
    for (const auto& r : rules) {
      const int t = pv.choice(r.type);
      const auto used = r.filter ? filterParamsFor(r.type, t) : destructionParamsFor(r.type, t);
      for (P id : r.params)
        if (auto* cc = control(id)) {
          const bool on = std::find(used.begin(), used.end(), id) != used.end();
          cc->setInactive(!on, on ? juce::String() : juce::String::fromUTF8(t == 0 ? "type is OFF" : "not used by this type"));
        }
    }
  }

  void tick() override {
    applyTypeRules();
    monitor_.refresh();
    prism_.refresh();
    wave_.refresh();
    figure_.refresh();
    xy_.refresh();
    net_.refresh();
    if (++n_ % 15 == 0) refreshState();
  }

  void resized() override {
    using namespace geo;
    using R = juce::Rectangle<int>;
    const auto all = getLocalBounds().reduced(kG);
    if (all.getWidth() < 100 || all.getHeight() < 100) return;
    auto top = all;
    const R strip = top.removeFromBottom(kStripH);
    top.removeFromBottom(kG);
    const int extraW = std::max(0, top.getWidth() - (2 * kSideMinW + kCenterW + 2 * kG));
    const int sideW = kSideMinW + extraW / 3;  // largeur en plus : un tiers par colonne
    R left = top.removeFromLeft(sideW), right = top.removeFromRight(sideW);
    const R centre = top.reduced(kG, 0);
    // colonnes latérales : écran (hauteur restante), plaque à trois rangées, plaque à deux rangées
    const auto side = [&](R col, Plate& screenPlate, juce::Component& screen, Plate& tonePlate, Plate& lowPlate) {
      lowPlate.setBounds(col.removeFromBottom(kRowLfoH));
      col.removeFromBottom(kG);
      tonePlate.setBounds(col.removeFromBottom(kRowToneH));
      col.removeFromBottom(kG);
      screenPlate.setBounds(col);
      screen.setBounds(screenPlate.content());
    };
    side(left, prismPlate_, prism_, wtPlate_, lfoPlate_);
    side(right, wavePlate_, wave_, fmPlate_, opPlate_);
    // plaques « ton » : écran étroit à gauche, grille de 4 colonnes à droite
    {
      auto c = wtPlate_.content();
      const R g0 = c.removeFromRight(4 * kPitchX - kG);  // grille de 4 colonnes à droite, l'écran prend le reste
      xy_.setBounds(c.withTrimmedRight(12));
      grid(wt_, g0, 4, 0);
    }
    {
      auto c = fmPlate_.content();
      const R g0 = c.removeFromRight(3 * kPitchX - kG);  // grille de 3 colonnes, réseau élargi (décision du propriétaire, K-7)
      net_.setBounds(c.withTrimmedRight(12));
      // rangée 1 : FM INDEX, FM FDBK (contextuels), FM CHAR ; rangée 2 : CUTOFF, RES, FB RESET ; rangée 3 : distorsion FM 1
      if (fmIndex_) fmIndex_->setBounds(cell(g0, 0, 0));
      if (fmFb_) fmFb_->setBounds(cell(g0, 1, 0));
      fdbkGhost_.setBounds(cell(g0, 1, 0));
      // ordre de fm_ : CUTOFF, RES, FM CHAR, FB RESET, DST TYPE, DST MIX, DST GAIN
      const int at[7][2] = {{0, 1}, {1, 1}, {2, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}};
      for (size_t k = 0; k < fm_.size() && k < 7; ++k) fm_[k]->setBounds(cell(g0, at[k][0], at[k][1]));
    }
    grid(lfo_, centred(lfoPlate_.content(), 6 * kPitchX - kG + 16), 6, 16);
    grid(op_, centred(opPlate_.content(), 6 * kPitchX - kG + 16), 6, 16);
    // centre : Core (écran carré et trois boutons), MONITOR, types de filtre, mouvement et distorsion globale
    {
      auto col = centre;
      movePlate_.setBounds(col.removeFromBottom(kStripH));
      col.removeFromBottom(kG);
      filterBand_.setBounds(col.removeFromBottom(kFilterBandH));
      col.removeFromBottom(kG);
      // Core : écran carré borné par la largeur ; la hauteur en trop va au MONITOR (jamais de vide sous la figure)
      const int figMax = centre.getWidth() - 2 * kP - kCellW - 16;
      const int coreH = std::min(col.getHeight() - kG - kMonitorH, kHead + 2 * kP + figMax);
      corePlate_.setBounds(col.removeFromTop(coreH));
      col.removeFromTop(kG);
      monitorPlate_.setBounds(col);
      auto c = corePlate_.content();
      const int sideLen = std::min(c.getHeight(), c.getWidth() - kCellW - 16);
      const int gx = c.getX() + (c.getWidth() - (sideLen + 16 + kCellW)) / 2;
      figure_.setBounds(gx, c.getY(), sideLen, sideLen);
      const int ky = c.getY() + (sideLen - (3 * kPitchY - kG)) / 2;
      for (size_t k = 0; k < core_.size(); ++k) core_[k]->setBounds(gx + sideLen + 16, ky + static_cast<int>(k) * kPitchY, kCellW, kCellH);
      monitor_.setBounds(monitorPlate_.getLocalBounds());
      monitor_.setHeaderMode(true, 96);
      auto f = filterBand_.getLocalBounds().reduced(kP, 0);
      const int fw = (f.getWidth() - 2 * 6) / 3;
      for (size_t k = 0; k < filters_.size(); ++k)
        filters_[k]->setBounds(f.getX() + static_cast<int>(k) * (fw + 6), f.getY() + (f.getHeight() - tok::track1.h) / 2, fw, tok::track1.h);
      grid(move_, centred(movePlate_.content(), 6 * kPitchX - kG + 16), 6, 16);
    }
    // bandeau : plaques à largeur de leur contenu, le reste réparti
    {
      struct S {
        Plate* p;
        std::vector<std::unique_ptr<juce::Component>>* v;
      } groups[5] = {{&ampPlate_, &amp_}, {&gfPlate_, &gf_}, {&macroPlate_, &macro_}, {&balPlate_, &bal_}, {&outPlate_, &out_}};
      int need = 4 * kG;
      for (const auto& s : groups) need += static_cast<int>(s.v->size()) * kPitchX - kG + 2 * kP;
      const int extra = std::max(0, (strip.getWidth() - need) / 5);
      int x = strip.getX();
      for (const auto& s : groups) {
        const int n = static_cast<int>(s.v->size()), w = n * kPitchX - kG + 2 * kP + extra;
        s.p->setBounds(x, strip.getY(), w, strip.getHeight());
        grid(*s.v, centred(s.p->content(), n * kPitchX - kG), n, 0);
        x += w + kG;
      }
      for (int k = 0; k < 4 && k < static_cast<int>(macro_.size()); ++k) {
        const auto b = macro_[static_cast<size_t>(k)]->getBounds();
        names_[k].setBounds(b.getX() - kG / 2, b.getY(), b.getWidth() + kG, 14);
        names_[k].toFront(false);
      }
    }
  }

  ContinuousControl* control(ParamId id) {
    for (auto* c : controls())
      if (auto* cc = dynamic_cast<ContinuousControl*>(c); cc != nullptr && cc->boundId() == id) return cc;
    return nullptr;
  }
  // R2-K (K-7) : repères critiques (OD-06, INT-08), mêmes repères que la vue de R2-J : WT X, WT Y, WT Z, le niveau CROSS et
  // les quatre macros (corps critique de 12 px logiques), libellés d'axe de la figure croisée
  std::vector<CriticalMark> criticalMarks() override {
    std::vector<CriticalMark> v;
    const auto cc = [&v](const char* name, ContinuousControl* c) {
      if (c != nullptr && c->isShowing()) v.push_back({name, c->labelPxUsed(), c->labelPxRequested(), true});
    };
    cc("WT X", control(ParamId::WtX));
    cc("WT Y", control(ParamId::WtY));
    cc("WT Z", control(ParamId::WtZ));
    cc("CROSS LVL", control(ParamId::CrossMaster));
    static const char* kM[4] = {"M1", "M2", "M3", "M4"};
    for (int k = 0; k < 4 && k < static_cast<int>(macro_.size()); ++k) cc(kM[k], dynamic_cast<ContinuousControl*>(macro_[static_cast<size_t>(k)].get()));
    if (figure_.isShowing()) {
      v.push_back({"Core axis X", figure_.axisLabelPx(), sbd::r2::tok2::fontCritical, true});
      v.push_back({"Core axis Y", figure_.axisLabelPx(), sbd::r2::tok2::fontCritical, true});
    }
    return v;
  }
  // R2-K (K-7) : parties nommées, mêmes noms que la vue de R2-J pour ce qui existe encore
  std::vector<PerfPart> namedParts() override {
    std::vector<PerfPart> v = {{"WT", &wtPlate_},          {"FM", &fmPlate_},          {"Core", &corePlate_},       {"Monitor", &monitorPlate_},
                               {"Macros", &macroPlate_},   {"Balance", &balPlate_},    {"Output", &outPlate_},      {"Monitor panel", &monitor_},
                               {"FM display", &net_},      {"WT display", &xy_},       {"Prism", &prismPlate_},     {"FM wave", &wavePlate_},
                               {"LFO", &lfoPlate_},        {"Operators", &opPlate_},   {"Amp", &ampPlate_},         {"Global filter", &gfPlate_},
                               {"Movement", &movePlate_},  {"Prism display", &prism_}, {"FM wave display", &wave_}, {"Cross figure", &figure_}};
    static const char* kMacro[4] = {"M1", "M2", "M3", "M4"};
    for (int k = 0; k < 4 && k < static_cast<int>(macro_.size()); ++k) v.push_back({kMacro[k], macro_[static_cast<size_t>(k)].get()});
    for (auto& n : names_) v.push_back({"macro name", &n});
    if (!bal_.empty()) v.push_back({"BALANCE", bal_.front().get()});
    if (!out_.empty()) v.push_back({"OUT GAIN", out_.front().get()});
    if (auto* c = control(ParamId::WtX)) v.push_back({"WT X", c});
    if (auto* c = control(ParamId::WtY)) v.push_back({"WT Y", c});
    if (auto* c = control(ParamId::WtZ)) v.push_back({"WT Z", c});
    if (fmIndex_) v.push_back({"FM INDEX", fmIndex_.get()});
    if (fmFb_) v.push_back({"FM FDBK", fmFb_.get()});
    return v;
  }
  // sonde des tests et des captures du lot
  std::vector<juce::Component*> controls() {
    std::vector<juce::Component*> v;
    for (auto* g : {&wt_, &lfo_, &core_, &move_, &fm_, &op_, &amp_, &gf_, &macro_, &bal_, &out_})
      for (auto& c : *g) v.push_back(c.get());
    for (auto& f : filters_) v.push_back(f.get());
    if (fmIndex_) v.push_back(fmIndex_.get());
    if (fmFb_) v.push_back(fmFb_.get());
    return v;
  }

 private:
  using Group = std::vector<std::unique_ptr<juce::Component>>;
  std::vector<Plate*> plates() {
    return {&prismPlate_, &wtPlate_, &lfoPlate_, &corePlate_, &monitorPlate_, &movePlate_, &wavePlate_, &fmPlate_, &opPlate_,
            &ampPlate_,   &gfPlate_, &macroPlate_, &balPlate_, &outPlate_};
  }
  std::unique_ptr<juce::Component> knob(Plate& plate, ParamId id, const juce::String& caption) {
    auto k = std::make_unique<ContinuousControl>(ctx_, id, Form::Rotary, Density::Micro);
    k->setCaption(caption);
    k->setVividArc(true);
    k->setInactiveRedCap(true);
    plate.addAndMakeVisible(*k);
    return k;
  }
  void fill(Plate& plate, Group& g, juce::Colour accent, std::initializer_list<Item> items) {
    for (const auto& it : items) {
      if (paramSpec(it.id).type == ParamType::Choice) {
        auto c = std::make_unique<MicroChoice>(ctx_, it.id, it.caption, accent);
        plate.addAndMakeVisible(*c);
        g.push_back(std::move(c));
      } else {
        g.push_back(knob(plate, it.id, it.caption));
      }
    }
  }
  static juce::Rectangle<int> cell(juce::Rectangle<int> area, int col, int row, int groupGap = 0) {
    return {area.getX() + col * geo::kPitchX + (col / 3) * groupGap, area.getY() + row * geo::kPitchY, geo::kCellW, geo::kCellH};
  }
  static juce::Rectangle<int> centred(juce::Rectangle<int> area, int w) { return area.withSizeKeepingCentre(std::min(w, area.getWidth()), area.getHeight()); }
  static void grid(Group& g, juce::Rectangle<int> area, int cols, int groupGap) {
    for (size_t k = 0; k < g.size(); ++k) g[k]->setBounds(cell(area, static_cast<int>(k) % cols, static_cast<int>(k) / cols, groupGap));
  }

  Plate prismPlate_, wtPlate_, lfoPlate_, corePlate_, monitorPlate_, movePlate_, wavePlate_, fmPlate_, opPlate_, ampPlate_, gfPlate_, macroPlate_, balPlate_, outPlate_;
  Band filterBand_;
  GhostCell fdbkGhost_{"FM FDBK"};
  PrismScreen prism_;
  FmWaveScreen wave_;
  CrossFigure figure_;
  XyScope xy_;
  NetworkView net_;
  MonitorPanel monitor_;
  Group wt_, lfo_, core_, move_, fm_, op_, amp_, gf_, macro_, bal_, out_;
  std::vector<std::unique_ptr<SynapticTrack>> filters_;
  std::unique_ptr<juce::Component> fmIndex_, fmFb_;
  ParamId idxTarget_ = ParamId::Count, fbTarget_ = ParamId::Count;
  juce::Label names_[4];
  int n_ = 0;
  long typeKey_ = -1;
};

}  // namespace

std::unique_ptr<SpaceView> makePerformanceView2(UiContext& c) { return std::make_unique<PerformanceView2>(c); }

}  // namespace sbd::ui
