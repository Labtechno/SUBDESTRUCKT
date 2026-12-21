// SUBDESTRUCKT — UI — PERFORMANCE, troisième version (R2-T) : maquette n° 1, version 4, validée par le propriétaire le
// 2026-12-05 à 22 h 13 ; cahier des charges docs/ARCH-UI-04-R2/T-PERFORMANCE-3/CAHIER-DES-CHARGES.md.
//
// Reprend la vue de R2-K (maquette n° 8, en service depuis K-7) : LFO 1-4, AMP ENVELOPE, réseau FM et MOVEMENT
// retirés (ils restent dans SOUND DESIGN) ; types de filtre dans leur cadre ; après chaque menu TYPE (trois filtres,
// trois distorsions), les réglages du type choisi ; FM VOLUME (réglage du moteur, T-1) ; cadre XY carré ; MONITOR
// agrandi au double-clic. L'ancienne vue de R2-J (PerformanceView.cpp) reste compilée, non montée.
#include <algorithm>

#include "Monitors.h"
#include "Views.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "ui/MicroChoice.h"
#include "ui/day/DayStyle.h"
#include "ui/PerfScreens.h"
#include "ui/r2/R2Painters.h"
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
constexpr int rowsH(int n) { return kHead + 2 * kP + n * kCellH + (n - 1) * kG; }  // plaque de n rangées
constexpr int kXy = 3 * kPitchY - kG;                                  // 238 : cadre XY carré sur trois rangées
constexpr int kMonitorH = 141;
constexpr int kMinW = 2 * kSideMinW + kCenterW + 4 * kG;               // 1440
constexpr int kMinH = 818;
}  // namespace geo

// Cellule d'une commande contextuelle absente (FM FDBK sans auto-boucle sur la porteuse) : libellé grisé et raison en
// infobulle, à la place d'un trou dans la grille
class GhostCell : public juce::Component, public juce::SettableTooltipClient {
 public:
  explicit GhostCell(juce::String label) : label_(std::move(label)) {}
  void paint(juce::Graphics& g) override {
    if (day::active(*this)) {
      day::painter().knob(g,getLocalBounds().toFloat(),label_,juce::String::fromUTF8("—"),0,day::orange,day::State::disabled);
      return;
    }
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
  const char* caption;
};

// Réglages du type choisi (cahier des charges §3) : décalage dans le bloc de l'emplacement et libellé (nomenclature de
// SOUND DESIGN, FLT MIX pour le MIX d'un filtre). OFF montre les réglages du premier type (F1, N1), inactifs.
struct CtxItem {
  int offset;
  const char* caption;
};
std::vector<CtxItem> typeItems(bool filter, int type) {
  if (filter) {
    using F = FltOff;
    const auto o = [](F f) { return static_cast<int>(f); };
    switch (type) {
      case 2: return {{o(F::CombFb), "FDBK"}, {o(F::CombDamp), "DAMP"}};
      case 3: return {{o(F::F3Mode), "MODE"}, {o(F::Drive), "DRIVE"}};
      case 4: return {{o(F::Decay), "DECAY"}, {o(F::Bright), "BRIGHT"}};
      default: return {{o(F::F1Mode), "MODE"}, {o(F::Mix), "FLT MIX"}};
    }
  }
  using D = DstOff;
  const auto o = [](D d) { return static_cast<int>(d); };
  switch (type) {
    case 2: return {{o(D::D1Bits), "BITS"}, {o(D::D1Rate), "RATE"}, {o(D::D1Jitter), "JITTER"}};
    case 3: return {{o(D::Y1Transient), "TRANS"}, {o(D::Y1Thresh), "THRESH"}, {o(D::Y1Ratio), "RATIO"}};
    case 4: return {{o(D::S1Mode), "MODE"}, {o(D::S1Freq), "FREQ"}, {o(D::S1Shift), "SHIFT"}};
    case 5: return {{o(D::N2Fb), "FDBK"}, {o(D::N2Delay), "DLY"}, {o(D::N2SelfOsc), "SELF OSC"}};
    case 6: return {{o(D::D2Size), "SIZE"}, {o(D::D2Speed), "SPEED"}, {o(D::D2Freeze), "FREEZE"}};
    case 7: return {{o(D::Y2Depth), "DEPTH"}, {o(D::Y2Sens), "SENS"}, {o(D::Y2Release), "REL"}};
    case 8: return {{o(D::S2Freeze), "FREEZE"}, {o(D::S2Blur), "BLUR"}, {o(D::S2Shift), "SHIFT"}};
    default: return {{o(D::N1Drive), "DRIVE"}, {o(D::N1Fold), "FOLD"}, {o(D::N1Sym), "SYM"}};
  }
}
int mappingKey(int type) { return type <= 1 ? 1 : type; }  // OFF et le premier type montrent les mêmes réglages

class PerformanceView2 : public SpaceView, public PerfParts {
 public:
  using Group = std::vector<std::unique_ptr<juce::Component>>;

  // Une chaîne locale (WAVETABLE, FM) ou globale : rangée du filtre (menu, CUTOFF, RES, deux réglages du type) et rangée
  // de la distorsion 1 (DST TYPE, DST MIX, DST GAIN, trois réglages du type)
  struct Chain {
    Plate* plate = nullptr;
    juce::Colour accent;
    ParamId fType = ParamId::Count, dType = ParamId::Count;
    std::unique_ptr<SynapticTrack> fMenu;
    Group fFixed, dFixed, fCtx, dCtx;
    int fKey = -1, dKey = -1;
    juce::Rectangle<int> fRow, dRow;  // rangées (fixées par resized)
    int pitch = geo::kPitchX;         // pas des colonnes : 72 px au moins, plus quand la plaque est plus large
  };

  explicit PerformanceView2(UiContext& c)
      : SpaceView(c),
        prismPlate_("WAVETABLE  //  PRISM", tok::wt),
        wtPlate_(juce::String::fromUTF8("WAVETABLE  //  POSITION \xc2\xb7 TONE"), tok::wt),
        macroPlate_("MACROS", tok::mod),
        corePlate_("SYMBIOTIC CORE", tok::cross),
        monitorPlate_("MONITOR", tok::textDim),
        glPlate_(juce::String::fromUTF8("GLOBAL  //  FILTER \xc2\xb7 DISTORTION 1"), tok::cross),
        mixPlate_("MIX", tok::cross),
        outPlate_("OUTPUT", tok::text),
        wavePlate_("FM  //  WAVE", tok::fm),
        fmPlate_("FM  //  TONE", tok::fm),
        opPlate_(juce::String::fromUTF8("FM  //  OPERATORS  1 \xe2\x80\x93 4"), tok::fm),
        prism_(c.proc),
        wave_(c.proc),
        figure_(c.proc),
        xy_(c.proc),
        monitor_(c.proc) {
    day::enable(*this);
    for (auto* p : plates()) addAndMakeVisible(*p);
    fmPlate_.addChildComponent(fdbkGhost_);
    fdbkGhost_.setTooltip(juce::String::fromUTF8("FM FDBK: no self-loop on the carrier (Engineering \xe2\x80\xba FM Network)"));
    prismPlate_.addAndMakeVisible(prism_);
    wavePlate_.addAndMakeVisible(wave_);
    corePlate_.addAndMakeVisible(figure_);
    wtPlate_.addAndMakeVisible(xy_);
    monitorPlate_.addAndMakeVisible(monitor_);
    monitor_.setWatch(&c.watch);
    monitor_.display().addMouseListener(this, true);  // R2-T : double-clic dans l'écran du MONITOR
    // R2-P (étape 5) : bulles d'aide des éléments sans paramètre (textes validés le 2026-12-04 à 23 h 42)
    help::tag(xy_, "ui.perf.xy", help::Gest::XyPad);
    help::tag(fdbkGhost_, "ui.perf.fdbk_ghost", help::Gest::None, "FM FDBK");
    // écrans (phase de code, textes validés le 2026-12-05 à 1 h 40)
    help::tag(prism_, "ui.perf.prism", help::Gest::Orbit3D, "PRISM");  // R2-T : vue 3D (texte et geste validés le 2026-12-05 à 23 h 00)
    help::tag(wave_, "ui.perf.fm_wave", help::Gest::Rotate, "FM WAVE");
    help::tag(figure_, "ui.perf.cross_figure", help::Gest::CrossPad, juce::String::fromUTF8("WT \xc3\x97 FM"));
    using P = ParamId;
    // WAVETABLE : trois colonnes à droite du cadre XY (rangées 1 à 3)
    fill(wtPlate_, wt_, tok::wt,
         {{P::WtX, "X"}, {P::WtY, "Y"}, {P::WtZ, "WT Z"}, {P::WtLevel, "LEVEL"}, {P::WtCoarse, "COARSE"}, {P::WtFine, "FINE"}, {P::WtSync, "SYNC"},
          {P::WtChar, "WT CHAR"}, {P::WtCharMode, "CHAR MODE"}});
    // chaînes : filtre et distorsion 1 de WAVETABLE, de FM et de GLOBAL
    setupChain(wtChain_, wtPlate_, tok::wt, P::FltWtType, "WT FILTER TYPE", P::FltWtCutoff, P::FltWtRes, P::DstWt1Type, P::DstWt1Mix, P::DstWt1Out);
    setupChain(fmChain_, fmPlate_, tok::fm, P::FltFmType, "FM FILTER TYPE", P::FltFmCutoff, P::FltFmRes, P::DstFm1Type, P::DstFm1Mix, P::DstFm1Out);
    setupChain(glChain_, glPlate_, tok::text, P::FltGlType, "GLOBAL FILTER TYPE", P::FltGlCutoff, P::FltGlRes, P::DstGl1Type, P::DstGl1Mix, P::DstGl1Out);
    fill(corePlate_, core_, tok::cross, {{P::CrossFwd, "WT>FM"}, {P::CrossRev, "FM>WT"}, {P::CrossMaster, "CROSS LVL"}});
    // FM // TONE, rangée 1 : FM VOLUME, (FM INDEX, FM FDBK contextuels), FB RESET, FM CHAR, (MOD TYPE contextuel)
    fill(fmPlate_, fm_, tok::fm, {{P::FmVolume, "FM VOLUME"}, {P::FmFbMode, "FB RESET"}, {P::FmCharMaster, "FM CHAR"}});
    fill(opPlate_, op_, tok::fm,
         {{P::Op1Ratio, "OP1 RATIO"}, {P::Op1Fine, "OP1 FINE"}, {P::Op1Level, "OP1 LVL"}, {P::Op2Ratio, "OP2 RATIO"}, {P::Op2Fine, "OP2 FINE"}, {P::Op2Level, "OP2 LVL"},
          {P::Op3Ratio, "OP3 RATIO"}, {P::Op3Fine, "OP3 FINE"}, {P::Op3Level, "OP3 LVL"}, {P::Op4Ratio, "OP4 RATIO"}, {P::Op4Fine, "OP4 FINE"}, {P::Op4Level, "OP4 LVL"}});
    fill(opPlate_, opWave_, tok::fm, {{P::Op1Wave, "OP1 WAVE"}, {P::Op2Wave, "OP2 WAVE"}, {P::Op3Wave, "OP3 WAVE"}, {P::Op4Wave, "OP4 WAVE"}});
    fill(macroPlate_, macro_, tok::mod, {{P::Macro1, "Macro 1"}, {P::Macro2, "Macro 2"}, {P::Macro3, "Macro 3"}, {P::Macro4, "Macro 4"}});
    fill(mixPlate_, mix_, tok::cross, {{P::PerfBalance, "BALANCE"}, {P::CrossAudioMode, "MODE"}, {P::CrossAudioAmount, "AMOUNT"}});
    fill(outPlate_, out_, tok::text, {{P::OutLimiter, "LIMITER"}, {P::OutGain, "OUT GAIN"}});
    for (int k = 0; k < 4; ++k) {  // un seul nom par macro (R2-J, INC-07) : nom posé sur la sérigraphie, double-clic pour renommer
      names_[k].setEditable(false, true);
      names_[k].setFont(day::painter().font(9.6f));
      names_[k].setJustificationType(juce::Justification::centred);
      names_[k].setColour(juce::Label::textColourId, day::graphite);
      names_[k].setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
      names_[k].setTooltip(juce::String::fromUTF8("Macro name (double-click to rename; saved with the preset)"));
      names_[k].setTitle("Macro name " + juce::String(k + 1));
      help::tag(names_[k], "ui.perf.macro_name", help::Gest::MacroName, help::textCaption());  // R2-P
      names_[k].onTextChange = [this, k] { ctx_.proc.setMacroName(k, names_[k].getText().toStdString()); };
      macroPlate_.addAndMakeVisible(names_[k]);
    }
    // R2-T : plus de poignées de macro dans PERFORMANCE (remontée n° 10) ; l'assignation se fait au clic droit d'un bouton
    // (Modulate by) ; les poignées de SOUND DESIGN ne changent pas
    // ordre de tabulation (AX-02) : colonne de gauche, colonne centrale, colonne de droite ; dans chaque plaque, l'ordre
    // de lecture (rangée par rangée, de gauche à droite)
    {
      int order = 1;
      for (juce::Component* pl : std::initializer_list<juce::Component*>{&prismPlate_, &wtPlate_, &macroPlate_, &corePlate_, &monitorPlate_, &glPlate_, &mixPlate_,
                                                                       &outPlate_, &wavePlate_, &fmPlate_, &opPlate_})
        pl->setExplicitFocusOrder(order++);
    }
    // repères critiques (OD-06, INT-08) : mêmes commandes que dans la vue de R2-J
    for (const auto id : {ParamId::WtX, ParamId::WtY, ParamId::WtZ, ParamId::CrossMaster})
      if (auto* cc = control(id)) cc->setCritical(true);
    for (auto& m : macro_)
      if (auto* cc = dynamic_cast<ContinuousControl*>(m.get())) cc->setCritical(true);
    refreshState();
  }
  ~PerformanceView2() override { monitor_.display().removeMouseListener(this); }
  int numTabs() const override { return 1; }
  juce::String tabName(int) const override { return "PERFORMANCE"; }
  void showTab(int) override {}
  int currentTab() const override { return 0; }
  void cancelGestures() override {
    xy_.closeGesture();
    figure_.closeGesture();
  }
  juce::Point<int> minimumSize() const override { return {geo::kMinW, geo::kMinH}; }

  // R2-T (cahier des charges §4.1) : double-clic dans l'écran du MONITOR, agrandi à la place de SYMBIOTIC CORE ; nouveau
  // double-clic, retour. Rien n'est enregistré ; l'état revient à « normal » à la réouverture de l'éditeur.
  void mouseDoubleClick(const juce::MouseEvent& e) override {
    auto& d = monitor_.display();
    if (e.eventComponent == &d || d.isParentOf(e.eventComponent)) setMonitorEnlarged(!monitorBig_);
  }
  void setMonitorEnlarged(bool on) {
    if (on == monitorBig_) return;
    monitorBig_ = on;
    resized();
  }
  bool monitorEnlarged() const { return monitorBig_; }

  void refreshState() override {
    // commandes FM contextuelles : profondeur de la route interne principale vers une porteuse, auto-boucle de celle-ci et
    // mode de modulation de cette porteuse (MOD TYPE)
    const auto routes = ctx_.proc.currentRoutes();
    const auto pv = ctx_.proc.parameters().values();
    static constexpr ParamId kLevel[4] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
    static constexpr ParamId kMode[4] = {ParamId::Op1Mode, ParamId::Op2Mode, ParamId::Op3Mode, ParamId::Op4Mode};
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
    int carrierOp = -1;
    if (best >= 0) {
      index = routeSlotInfo(best).depthParam;
      const int dst = routeSlotInfo(best).dst;
      carrierOp = dst - kNodeOP1;
      for (const auto& r : routes)
        if (r.src == dst && r.dst == dst) feedback = routeSlotInfo(routeSlot(dst, dst)).depthParam;
    }
    if (carrierOp < 0)  // sans route interne : premier opérateur entendu, sinon OP1
      for (int k = 0; k < 4 && carrierOp < 0; ++k)
        if (pv[kLevel[k]] > 0.0f) carrierOp = k;
    const ParamId mode = kMode[std::max(0, carrierOp)];
    if (index != idxTarget_ || feedback != fbTarget_ || mode != modeTarget_) {
      idxTarget_ = index;
      fbTarget_ = feedback;
      modeTarget_ = mode;
      fmIndex_.reset();
      fmFb_.reset();
      modType_.reset();
      if (index != ParamId::Count) fmIndex_ = knob(fmPlate_, index, nomenclatureText("perf.fm.index", nomen::kOut, "FM INDEX"));
      if (feedback != ParamId::Count) fmFb_ = knob(fmPlate_, feedback, nomenclatureText("perf.fm.feedback", nomen::kOut, "FM FEEDBACK"));
      modType_ = std::make_unique<MicroChoice>(ctx_, mode, "MOD TYPE", tok::fm);
      fmPlate_.addAndMakeVisible(*modType_);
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

  // Réglages du type choisi (R2-T, §3) et règle de disponibilité de SOUND DESIGN (RK-FLT-01) : un réglage que le type
  // choisi n'utilise pas est marqué inactif (capuchon rouge), jamais masqué. Appliquée dès que l'un des six types change
  // (comparaison de six entiers à chaque rafraîchissement).
  void applyTypeRules() {
    const auto pv = ctx_.proc.parameters().values();
    long key = 0;
    for (const auto* ch : {&wtChain_, &fmChain_, &glChain_}) key = (key * 16 + pv.choice(ch->fType)) * 16 + pv.choice(ch->dType);
    if (key == typeKey_) return;
    typeKey_ = key;
    bool moved = false;
    for (auto* ch : {&wtChain_, &fmChain_, &glChain_}) {
      const int ft = pv.choice(ch->fType), dt = pv.choice(ch->dType);
      if (mappingKey(ft) != ch->fKey) {
        ch->fKey = mappingKey(ft);
        rebuildCtx(*ch, true, ft);
        moved = true;
      }
      if (mappingKey(dt) != ch->dKey) {
        ch->dKey = mappingKey(dt);
        rebuildCtx(*ch, false, dt);
        moved = true;
      }
      const auto fUsed = filterParamsFor(ch->fType, ft);
      const auto dUsed = destructionParamsFor(ch->dType, dt);
      const auto mark = [](juce::Component* c, const std::vector<ParamId>& used, int t) {
        if (auto* cc = dynamic_cast<ContinuousControl*>(c)) {
          const bool on = std::find(used.begin(), used.end(), cc->boundId()) != used.end();
          cc->setInactive(!on, on ? juce::String() : juce::String::fromUTF8(t == 0 ? "type is OFF" : "not used by this type"));
        }
      };
      for (auto& c : ch->fFixed) mark(c.get(), fUsed, ft);
      for (auto& c : ch->fCtx) mark(c.get(), fUsed, ft);
      for (size_t k = 1; k < ch->dFixed.size(); ++k) mark(ch->dFixed[k].get(), dUsed, dt);  // DST TYPE (k = 0) reste actif
      for (auto& c : ch->dCtx) mark(c.get(), dUsed, dt);
    }
    if (moved) placeChains();
  }

  void tick() override {
    applyTypeRules();
    monitor_.refresh();
    prism_.refresh();
    wave_.refresh();
    figure_.refresh();
    xy_.refresh();
    if (++n_ % 15 == 0) refreshState();
  }

  void resized() override {
    using namespace geo;
    using R = juce::Rectangle<int>;
    const auto all = getLocalBounds().reduced(kG);
    if (all.getWidth() < 100 || all.getHeight() < 100) return;
    auto top = all;
    const int extraW = std::max(0, top.getWidth() - (2 * kSideMinW + kCenterW + 2 * kG));
    const int sideW = kSideMinW + extraW / 3;  // largeur en plus : un tiers par colonne
    R left = top.removeFromLeft(sideW), right = top.removeFromRight(sideW);
    const R centre = top.reduced(kG, 0);
    // gauche : PRISM (hauteur restante), WAVETABLE (cinq rangées), MACROS
    {
      auto col = left;
      macroPlate_.setBounds(col.removeFromBottom(kStripH));
      col.removeFromBottom(kG);
      wtPlate_.setBounds(col.removeFromBottom(rowsH(5)));
      col.removeFromBottom(kG);
      prismPlate_.setBounds(col);
      prism_.setBounds(prismPlate_.content());
    }
    // droite : CARRIER (hauteur restante), FM // TONE (trois rangées), OPERATORS (trois rangées)
    {
      auto col = right;
      opPlate_.setBounds(col.removeFromBottom(rowsH(3)));
      col.removeFromBottom(kG);
      fmPlate_.setBounds(col.removeFromBottom(rowsH(3)));
      col.removeFromBottom(kG);
      wavePlate_.setBounds(col);
      wave_.setBounds(wavePlate_.content());
    }
    // WAVETABLE : cadre XY carré sur trois rangées, trois colonnes à sa droite ; rangées 4 et 5 sur six colonnes. Les
    // colonnes s'écartent pour occuper toute la largeur de la plaque (aucune place vide, à toute taille)
    {
      const auto c = wtPlate_.content();
      const int p3 = spread(c.getWidth() - kXy - 12, 3);
      const int blockW = kXy + 12 + 2 * p3 + kCellW;
      const int x0 = c.getX() + std::max(0, (c.getWidth() - blockW) / 2);
      xy_.setBounds(x0, c.getY(), kXy, kXy);
      grid(wt_, R(x0 + kXy + 12, c.getY(), 2 * p3 + kCellW, kXy), 3, 0, p3);
      setRows(wtChain_, c, 3);
    }
    // FM // TONE : six colonnes, trois rangées
    {
      const auto c = fmPlate_.content();
      setRows(fmChain_, c, 1);
      const int p = fmChain_.pitch;
      const R r1 = fmChain_.fRow.translated(0, -kPitchY);
      if (!fm_.empty()) fm_[0]->setBounds(cell(r1, 0, 0, 0, p));  // FM VOLUME
      if (fmIndex_) fmIndex_->setBounds(cell(r1, 1, 0, 0, p));
      if (fmFb_) fmFb_->setBounds(cell(r1, 2, 0, 0, p));
      fdbkGhost_.setBounds(cell(r1, 2, 0, 0, p));
      if (fm_.size() > 2) {
        fm_[1]->setBounds(cell(r1, 3, 0, 0, p));  // FB RESET
        fm_[2]->setBounds(cell(r1, 4, 0, 0, p));  // FM CHAR
      }
      if (modType_) modType_->setBounds(cell(r1, 5, 0, 0, p));
    }
    // OPERATORS : rangées 1 et 2 (RATIO, FINE, LVL de deux opérateurs par rangée), rangée 3 : forme d'onde des quatre
    {
      const auto c = opPlate_.content();
      const int p = spread(c.getWidth() - 16, 6);
      const R a(c.getX() + (c.getWidth() - (5 * p + kCellW + 16)) / 2, c.getY(), 5 * p + kCellW + 16, c.getHeight());
      grid(op_, a, 6, 16, p);
      const int w = (a.getWidth() - 3 * kG) / 4;
      for (size_t k = 0; k < opWave_.size(); ++k) opWave_[k]->setBounds(a.getX() + static_cast<int>(k) * (w + kG), a.getY() + 2 * kPitchY, w, kCellH);
    }
    // centre : Core et MONITOR (hauteur restante), GLOBAL (deux rangées), MIX et OUTPUT (une rangée)
    {
      auto col = centre;
      R strip = col.removeFromBottom(kStripH);
      col.removeFromBottom(kG);
      glPlate_.setBounds(col.removeFromBottom(rowsH(2)));
      col.removeFromBottom(kG);
      {
        const int mixW = 3 * kPitchX - kG + 2 * kP, outW = 2 * kPitchX - kG + 2 * kP;
        const int extra = std::max(0, strip.getWidth() - (mixW + kG + outW));
        mixPlate_.setBounds(strip.removeFromLeft(mixW + extra / 2));
        strip.removeFromLeft(kG);
        outPlate_.setBounds(strip);
        grid(mix_, centred(mixPlate_.content(), 3 * kPitchX - kG), 3, 0);
        grid(out_, centred(outPlate_.content(), 2 * kPitchX - kG), 2, 0);
      }
      setRows(glChain_, glPlate_.content(), 0);
      // Core : écran carré borné par la largeur ; la hauteur en trop va au MONITOR (jamais de vide sous la figure)
      const int figMax = centre.getWidth() - 2 * kP - kCellW - 16;
      const int coreH = std::min(col.getHeight() - kG - kMonitorH, kHead + 2 * kP + figMax);
      const R coreR = col.removeFromTop(coreH);
      col.removeFromTop(kG);
      corePlate_.setBounds(coreR);
      auto c = corePlate_.content();
      const int sideLen = std::min(c.getHeight(), c.getWidth() - kCellW - 16);
      const int gx = c.getX() + (c.getWidth() - (sideLen + 16 + kCellW)) / 2;
      figure_.setBounds(gx, c.getY(), sideLen, sideLen);
      const int ky = c.getY() + (sideLen - (3 * kPitchY - kG)) / 2;
      for (size_t k = 0; k < core_.size(); ++k) core_[k]->setBounds(gx + sideLen + 16, ky + static_cast<int>(k) * kPitchY, kCellW, kCellH);
      // MONITOR : à sa place, ou agrandi à la place de SYMBIOTIC CORE (R2-T, §4.1)
      monitorPlate_.setBounds(monitorBig_ ? coreR.getUnion(col) : col);
      corePlate_.setVisible(!monitorBig_);
      monitor_.setBounds(monitorPlate_.getLocalBounds());
      monitor_.setHeaderMode(true, 96);
    }
    placeChains();
    // MACROS : plaque de la colonne de gauche, quatre boutons répartis ; le nom modifiable sur la sérigraphie
    {
      const auto c = macroPlate_.content();
      const int n = static_cast<int>(macro_.size());
      const int pitch = n > 1 ? std::min(110, (c.getWidth() - kCellW) / (n - 1)) : 0;
      const int x0 = c.getX() + (c.getWidth() - ((n - 1) * pitch + kCellW)) / 2;
      for (int k = 0; k < n; ++k) macro_[static_cast<size_t>(k)]->setBounds(x0 + k * pitch, c.getY(), kCellW, kCellH);
      for (int k = 0; k < 4 && k < n; ++k) {
        const auto b = macro_[static_cast<size_t>(k)]->getBounds();
        auto* mc = dynamic_cast<ContinuousControl*>(macro_[static_cast<size_t>(k)].get());
        const auto la = sbd::r2::nexusLabelArea({0, 0, b.getWidth(), b.getHeight()}, sbd::r2::NexusSize::Micro, false, mc != nullptr ? mc->labelPxUsed() : 0.0f, true);
        names_[k].setBounds(b.getX() - kG / 2, b.getY() + juce::roundToInt(la.getCentreY()) - 7, b.getWidth() + kG, 14);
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
  // parties nommées (tests et captures) : plaques de R2-T et éléments repris de R2-K
  std::vector<PerfPart> namedParts() override {
    std::vector<PerfPart> v = {{"WT", &wtPlate_},          {"FM", &fmPlate_},          {"Core", &corePlate_},         {"Monitor", &monitorPlate_},
                               {"Macros", &macroPlate_},   {"Mix", &mixPlate_},        {"Output", &outPlate_},        {"Global", &glPlate_},
                               {"Prism", &prismPlate_},    {"FM wave", &wavePlate_},   {"Operators", &opPlate_},      {"Monitor panel", &monitor_},
                               {"WT display", &xy_},       {"Prism display", &prism_}, {"FM wave display", &wave_},   {"Cross figure", &figure_}};
    static const char* kMacro[4] = {"M1", "M2", "M3", "M4"};
    for (int k = 0; k < 4 && k < static_cast<int>(macro_.size()); ++k) v.push_back({kMacro[k], macro_[static_cast<size_t>(k)].get()});
    for (auto& n : names_) v.push_back({"macro name", &n});
    if (!mix_.empty()) v.push_back({"BALANCE", mix_.front().get()});
    if (!out_.empty()) v.push_back({"OUT GAIN", out_.back().get()});
    if (auto* c = control(ParamId::WtX)) v.push_back({"WT X", c});
    if (auto* c = control(ParamId::WtY)) v.push_back({"WT Y", c});
    if (auto* c = control(ParamId::WtZ)) v.push_back({"WT Z", c});
    if (fmIndex_) v.push_back({"FM INDEX", fmIndex_.get()});
    if (fmFb_) v.push_back({"FM FDBK", fmFb_.get()});
    if (!fm_.empty()) v.push_back({"FM VOLUME", fm_.front().get()});
    if (modType_) v.push_back({"MOD TYPE", modType_.get()});
    return v;
  }
  // sonde des tests et des captures du lot : toutes les commandes liées, fixes et contextuelles
  std::vector<juce::Component*> controls() {
    std::vector<juce::Component*> v;
    for (auto* g : {&wt_, &core_, &fm_, &op_, &opWave_, &macro_, &mix_, &out_})
      for (auto& c : *g) v.push_back(c.get());
    for (auto* ch : {&wtChain_, &fmChain_, &glChain_}) {
      if (ch->fMenu) v.push_back(ch->fMenu.get());
      for (auto* g : {&ch->fFixed, &ch->fCtx, &ch->dFixed, &ch->dCtx})
        for (auto& c : *g) v.push_back(c.get());
    }
    if (fmIndex_) v.push_back(fmIndex_.get());
    if (fmFb_) v.push_back(fmFb_.get());
    if (modType_) v.push_back(modType_.get());
    return v;
  }

 private:
  std::vector<Plate*> plates() {
    return {&prismPlate_, &wtPlate_, &macroPlate_, &corePlate_, &monitorPlate_, &glPlate_, &mixPlate_, &outPlate_, &wavePlate_, &fmPlate_, &opPlate_};
  }
  std::unique_ptr<juce::Component> knob(Plate& plate, ParamId id, const juce::String& caption) {
    auto k = std::make_unique<ContinuousControl>(ctx_, id, Form::Rotary, Density::Micro);
    k->setCaption(caption);
    k->setVividArc(true);
    k->setInactiveRedCap(true);
    plate.addAndMakeVisible(*k);
    return k;
  }
  std::unique_ptr<juce::Component> make(Plate& plate, ParamId id, const juce::String& caption, juce::Colour accent) {
    const auto t = paramSpec(id).type;
    if (t == ParamType::Choice || t == ParamType::Bool) {
      auto c = std::make_unique<MicroChoice>(ctx_, id, caption, accent);
      plate.addAndMakeVisible(*c);
      return c;
    }
    return knob(plate, id, caption);
  }
  void fill(Plate& plate, Group& g, juce::Colour accent, std::initializer_list<Item> items) {
    for (const auto& it : items) g.push_back(make(plate, it.id, it.caption, accent));
  }
  void setupChain(Chain& ch, Plate& plate, juce::Colour accent, ParamId fType, const char* fCaption, ParamId cutoff, ParamId res, ParamId dType, ParamId dMix,
                  ParamId dOut) {
    ch.plate = &plate;
    ch.accent = accent;
    ch.fType = fType;
    ch.dType = dType;
    ch.fMenu = std::make_unique<SynapticTrack>(ctx_, fType);
    ch.fMenu->setCaption(fCaption);
    plate.addAndMakeVisible(*ch.fMenu);
    ch.fFixed.push_back(make(plate, cutoff, "CUTOFF", accent));
    ch.fFixed.push_back(make(plate, res, "RES", accent));
    ch.dFixed.push_back(make(plate, dType, "DST TYPE", accent));
    ch.dFixed.push_back(make(plate, dMix, "DST MIX", accent));
    ch.dFixed.push_back(make(plate, dOut, "DST GAIN", accent));
  }
  // cases des réglages du type choisi : recréées quand le type montre d'autres réglages (mêmes cases, autre réglage)
  void rebuildCtx(Chain& ch, bool filter, int type) {
    auto& g = filter ? ch.fCtx : ch.dCtx;
    g.clear();
    const ParamId base = filter ? ch.fType : ch.dType;
    // The Formant pair lives after TENSOR, outside this chain's FltOff block.
    if (filter && type == 5) {
      g.push_back(make(*ch.plate, vowelFor(base), "VOWEL", ch.accent));
      g.push_back(make(*ch.plate, shiftFor(base), "SHIFT", ch.accent));
      return;
    }
    for (const auto& it : typeItems(filter, type))
      g.push_back(make(*ch.plate, static_cast<ParamId>(idx(base) + it.offset), it.caption, ch.accent));
  }
  void placeChains() {
    using namespace geo;
    for (auto* ch : {&wtChain_, &fmChain_, &glChain_}) {
      if (ch->fRow.isEmpty()) continue;
      const int p = ch->pitch;
      // filtre : menu sur deux colonnes, CUTOFF, RES, deux réglages du type
      const auto mb = cell(ch->fRow, 0, 0, 0, p).withWidth(p + kCellW);
      ch->fMenu->setBounds(mb.withHeight(tok::track1.h));  // en haut de la rangée, comme les menus courts (ordre de lecture, AX-02)
      for (size_t k = 0; k < ch->fFixed.size(); ++k) ch->fFixed[k]->setBounds(cell(ch->fRow, 2 + static_cast<int>(k), 0, 0, p));
      for (size_t k = 0; k < ch->fCtx.size(); ++k) ch->fCtx[k]->setBounds(cell(ch->fRow, 4 + static_cast<int>(k), 0, 0, p));
      // distorsion 1 : DST TYPE, DST MIX, DST GAIN, trois réglages du type
      for (size_t k = 0; k < ch->dFixed.size(); ++k) ch->dFixed[k]->setBounds(cell(ch->dRow, static_cast<int>(k), 0, 0, p));
      for (size_t k = 0; k < ch->dCtx.size(); ++k) ch->dCtx[k]->setBounds(cell(ch->dRow, 3 + static_cast<int>(k), 0, 0, p));
    }
  }
  static juce::Rectangle<int> cell(juce::Rectangle<int> area, int col, int row, int groupGap = 0, int pitch = geo::kPitchX) {
    return {area.getX() + col * pitch + (col / 3) * groupGap, area.getY() + row * geo::kPitchY, geo::kCellW, geo::kCellH};
  }
  static juce::Rectangle<int> centred(juce::Rectangle<int> area, int w) { return area.withSizeKeepingCentre(std::min(w, area.getWidth()), area.getHeight()); }
  static void grid(Group& g, juce::Rectangle<int> area, int cols, int groupGap, int pitch = geo::kPitchX) {
    for (size_t k = 0; k < g.size(); ++k) g[k]->setBounds(cell(area, static_cast<int>(k) % cols, static_cast<int>(k) / cols, groupGap, pitch));
  }
  // pas de n colonnes de cases NEXUS Micro dans une largeur : 72 px au moins (la grille du produit), plus quand la place le
  // permet (les cases s'écartent, leur taille ne change pas), jamais au point qu'une case tienne dans un écart (127 px)
  static int spread(int width, int n) {
    return n > 1 ? std::clamp((width - geo::kCellW) / (n - 1), geo::kPitchX, 2 * geo::kCellW - 1) : geo::kPitchX;
  }
  // rangées du filtre et de la distorsion d'une chaîne, sur six colonnes étalées, à partir de la rangée firstRow du contenu
  static void setRows(Chain& ch, juce::Rectangle<int> c, int firstRow) {
    ch.pitch = spread(c.getWidth(), 6);
    const int w = 5 * ch.pitch + geo::kCellW;
    const int x = c.getX() + (c.getWidth() - w) / 2;
    ch.fRow = {x, c.getY() + firstRow * geo::kPitchY, w, geo::kCellH};
    ch.dRow = ch.fRow.translated(0, geo::kPitchY);
  }

  Plate prismPlate_, wtPlate_, macroPlate_, corePlate_, monitorPlate_, glPlate_, mixPlate_, outPlate_, wavePlate_, fmPlate_, opPlate_;
  GhostCell fdbkGhost_{"FM FDBK"};
  PrismScreen prism_;
  FmWaveScreen wave_;
  CrossFigure figure_;
  XyScope xy_;
  MonitorPanel monitor_;
  Group wt_, core_, fm_, op_, opWave_, macro_, mix_, out_;
  Chain wtChain_, fmChain_, glChain_;
  std::unique_ptr<juce::Component> fmIndex_, fmFb_, modType_;
  ParamId idxTarget_ = ParamId::Count, fbTarget_ = ParamId::Count, modeTarget_ = ParamId::Count;
  juce::Label names_[4];
  bool monitorBig_ = false;
  int n_ = 0;
  long typeKey_ = -1;
};

}  // namespace

std::unique_ptr<SpaceView> makePerformanceView2(UiContext& c) { return std::make_unique<PerformanceView2>(c); }

}  // namespace sbd::ui
