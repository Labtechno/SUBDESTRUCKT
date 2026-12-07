// SUBDESTRUCKT — ARCH-UI-04-R2-M — nouveau SOUND DESIGN (maquettes n° 1 validées par le propriétaire le 2026-12-02 à
// 23 h 12 : « OK, on code ça » ; CROSS sur sa propre page). Quatre pages sans sous-onglets (INC-14) : ENGINES (WAVETABLE,
// FM / PM), CROSS, PROCESS (SIGNAL FLOW, trois chaînes), MODULATION (cinq enveloppes, quatre LFO, aléatoire et suiveurs).
// Toutes les commandes en NEXUS Micro et sélecteurs compacts (gabarit de R2-K). Vue construite À CÔTÉ du SOUND DESIGN en
// service (étape M-1) : MainEditor::useSoundDesignV2() ne sert qu'aux captures et aux tests du lot.
//
// Écart à la maquette PROCESS, déclaré au README du lot : OUTPUT SAFETY (LIMITER, CEILING) sort de la chaîne GLOBAL et
// passe dans une colonne étroite juste après elle (ordre du moteur gardé, WS-S03), avec EXCITE et CAPTURE (absents de la
// maquette) ; raison : le filtre F4 Modal porte 16 réglages (trois rangées), et une chaîne F4 + deux destructions de
// dix réglages remplit déjà la hauteur à 1440 x 900. Les chaînes passent de sept à six réglages par rangée à 1440 px
// (le pire cas reste à sept rangées).
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <array>
#include <functional>
#include <iterator>
#include <memory>
#include <vector>

#include "CurveEditors.h"
#include "ui/day/DayStyle.h"
#include "FlowPanel.h"
#include "ModEditors.h"
#include "Monitors.h"
#include "Views.h"
#include "core/Topology.h"
#include "core/WtAssets.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "ui/MatrixPage.h"
#include "ui/MicroChoice.h"
#include "ui/r2/Labels.h"
#include "ui/r2/R2Style.h"
#include "ui/ZOrderDisplay.h"

namespace sbd::ui {

std::vector<ParamId> filterParamsFor(ParamId typeParam, int type);
std::vector<ParamId> destructionParamsFor(ParamId typeParam, int type);

namespace {

namespace sg {
constexpr int kCellW = tok::nexusMicro.w, kCellH = tok::nexusMicro.h;  // 64 x 74
constexpr int kSecH = 20;
constexpr int kNavH = 36, kMarginX = 8, kMarginY = 4, kNavGap = 6;
constexpr int kMinW = 1440, kMinH = 818;
constexpr int kFlowRowH = 160;  // Deux chemins parallèles, puis CROSS AUDIO et GLOBAL, lisibles ensemble.
}  // namespace sg

using Group = std::vector<std::unique_ptr<juce::Component>>;

struct Item {
  ParamId id;
  const char* caption;  // UTF-8 ; nullptr = libellé du registre
};

// zone intérieure d'une plaque, plus serrée que Plate::content() (bandeau 22 px, marges 8 / 6)
juce::Rectangle<int> inner(const Plate& p) { return p.getLocalBounds().withTrimmedTop(40).reduced(12, 0).withTrimmedBottom(10); }

// Intitulé de section dans une plaque (petit texte, non interactif)
class SectionLabel : public juce::Component {
 public:
  explicit SectionLabel(juce::String t) : text_(std::move(t)) { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    g.setColour(day::active(*this) ? day::graphite : tok::textDim);
    g.setFont(uiFont(14.0f, true));
    g.drawText(juce::String::fromUTF8("\xe2\x80\x94 ") + text_, getLocalBounds(), juce::Justification::centredLeft, false);
  }
  const juce::String& text() const { return text_; }

 private:
  juce::String text_;
};

// Texte simple (en-tête de colonne, note)
class Caption : public juce::Component {
 public:
  Caption(juce::String t, float size, bool bold, juce::Colour c, juce::Justification j)
      : text_(std::move(t)), size_(size), bold_(bold), colour_(c), just_(j) {
    setInterceptsMouseClicks(false, false);
  }
  void paint(juce::Graphics& g) override {
    g.setColour(day::active(*this) ? day::graphite : colour_);
    g.setFont(uiFont(size_, bold_));
    g.drawText(text_, getLocalBounds(), just_, false);
  }

 private:
  juce::String text_;
  float size_;
  bool bold_;
  juce::Colour colour_;
  juce::Justification just_;
};

// Nom de rangée : filet d'accent et texte ; encadré (opérateurs, sources du CROSS) ou nu (enveloppes, LFO, modules)
class RowTag : public juce::Component {
 public:
  RowTag(juce::String t, juce::Colour accent, bool boxed) : text_(std::move(t)), accent_(accent), boxed_(boxed) { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    auto r = getLocalBounds().toFloat();
    if (boxed_) {
      g.setColour(day::active(*this) ? day::ceramic : tok::carbon.brighter(0.08f));
      g.fillRoundedRectangle(r, 3.0f);
    }
    const float x = boxed_ ? 6.0f : 0.0f, y = boxed_ ? 5.0f : (r.getHeight() - 14.0f) / 2.0f;
    g.setColour(accent_);
    g.fillRect(x, y, 3.0f, boxed_ ? 12.0f : 14.0f);
    g.setColour(day::active(*this) ? day::graphite : tok::text);
    g.setFont(uiFont(15.0f, true));
    g.drawText(text_, juce::Rectangle<float>(x + 8.0f, y - 3.0f, r.getWidth() - x - 8.0f, 18.0f), juce::Justification::centredLeft, false);
  }

 private:
  juce::String text_;
  juce::Colour accent_;
  bool boxed_;
};

// Filet horizontal entre deux rangées
class Rule : public juce::Component {
 public:
  Rule() { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    g.setColour(tok::panelEdge.withAlpha(0.7f));
    g.fillRect(0, getHeight() / 2, getWidth(), 1);
  }
};

// Fond d'un module de chaîne (PROCESS)
class ModuleBox : public juce::Component {
 public:
  ModuleBox() { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    const auto r = getLocalBounds().toFloat().reduced(0.5f);
    if (day::active(*this)) {
      g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff0f2f3), r.getX(), r.getY(), juce::Colour(0xffd5dce0), r.getRight(), r.getBottom(), false));
      g.fillRoundedRectangle(r, 8.0f);
      g.setColour(juce::Colours::white.withAlpha(0.85f));
      g.drawRoundedRectangle(r.reduced(1.0f), 7.0f, 1.0f);
      g.setColour(day::graphite.withAlpha(0.35f));
      g.drawRoundedRectangle(r, 8.0f, 1.0f);
      return;
    }
    g.setColour(tok::carbon.brighter(0.05f));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(tok::panelEdge);
    g.drawRoundedRectangle(r, 4.0f, 1.0f);
  }
};

// Subcards carry the workflow hierarchy; their surface deliberately stays quiet.
class WorkflowCard : public ModuleBox {
 public:
  explicit WorkflowCard(juce::String title) : title_(std::move(title)) {}
  void paint(juce::Graphics& g) override {
    ModuleBox::paint(g);
    auto head = getLocalBounds().reduced(12, 0).removeFromTop(34);
    g.setColour(day::graphite);
    g.setFont(uiFont(17.0f, true));
    g.drawText(title_, head, juce::Justification::centredLeft);
    g.setColour(day::graphite.withAlpha(0.25f));
    g.drawHorizontalLine(34, 8.0f, float(getWidth() - 8));
  }
 private:
  juce::String title_;
};

class WorkflowLinks : public juce::Component {
 public:
  explicit WorkflowLinks(std::function<void(juce::Graphics&)> draw) : draw_(std::move(draw)) { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override { draw_(g); }
 private:
  std::function<void(juce::Graphics&)> draw_;
};

// R2-O (O-2d) : cadre de repérage d'une commande montrée depuis la page MATRIX ; s'efface en 1,5 s (aucun repeint ensuite)
class LocatorFlash : public juce::Component, private juce::Timer {
 public:
  LocatorFlash() {
    setInterceptsMouseClicks(false, false);
    setComponentID("sd.locator");  // bancs (MX-NAV-01)
  }
  void show(juce::Rectangle<int> r) {
    setBounds(r);
    start_ = juce::Time::getMillisecondCounter();
    setVisible(true);
    toFront(false);
    startTimerHz(30);
    repaint();
  }
  float level() const {
    const auto t = static_cast<float>(juce::Time::getMillisecondCounter() - start_) / 1500.0f;
    return juce::jlimit(0.0f, 1.0f, 1.0f - t);
  }
  void paint(juce::Graphics& g) override {
    const float a = level();
    if (a <= 0.0f) return;
    g.setColour(tok::mod.withAlpha(0.9f * a));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.5f), 5.0f, 2.5f);
  }

 private:
  void timerCallback() override {
    if (level() <= 0.0f) {
      stopTimer();
      setVisible(false);
    }
    repaint();
  }
  juce::uint32 start_ = 0;
};

class SoundDesignView2 : public SpaceView {
 public:
  explicit SoundDesignView2(UiContext& c)
      : SpaceView(c),
        nav_(tok::cross),
        wtPlate_("WAVETABLE", tok::wt),
        fmPlate_("FM / PM", tok::fm),
        crossLeft_(juce::String::fromUTF8("WT → FM · DOSER LES DESTINATIONS"), tok::cross),
        crossGrid_(juce::String::fromUTF8("FM → WT · CHOISIR LA CIBLE"), tok::cross),
        envPlate_(juce::String::fromUTF8("ENVELOPPES — EVOLUTION DANS LE TEMPS"), tok::mod),
        lfoPlate_("MOUVEMENTS CYCLIQUES", tok::mod),
        rndPlate_(nomenclatureText("sound.mod.rnd", nomen::kTitle, juce::String::fromUTF8("RANDOM \xc2\xb7 CHAOS \xc2\xb7 FOLLOW")), tok::mod),
        net_(c),
        zDisp_(c),
        crossReset_(nomenclatureText("sound.cross.reset", nomen::kOut, "Cross Reset"), tok::cross),
        excite_(nomenclatureText("sound.chain.excite", nomen::kOut, "Excitation"), tok::text),
        capture_(nomenclatureText("sound.chain.capture", nomen::kOut, "Capturer gels"), tok::warn) {
    day::enable(*this);
    getProperties().set("dayWorkflow", true);
    nav_.setTabs({tabName(0), tabName(1), tabName(2), tabName(3), tabName(4)});  // titres validés de la nomenclature (CROSS : nouveau texte)
    nav_.setTitle("SOUND DESIGN pages");  // nom accessible (WS-S09, comme le sélecteur de colonnes de l'ancienne vue)
    // R2-P (étape 5) : une bulle d'aide par onglet (textes validés le 2026-12-05 à 1 h 08)
    nav_.setHelpRefs({"ui.sd.tab.wavetable", "ui.sd.tab.fm", "ui.sd.tab.cross", "ui.sd.tab.process", "ui.sd.tab.modulation", "ui.sd.tab.matrix"});
    nav_.onChange = [this](int k) {  // par l'éditeur : remise en page (en pile, la hauteur dépend de la page)
      if (ctx_.navigate) ctx_.navigate(1, k);
      else showTab(k);
    };
    addAndMakeVisible(nav_);
    for (auto& p : pages_) addChildComponent(p);
    buildEngines();
    buildCross();
    buildProcess();
    buildModulation();
    showTab(0);
    refreshState();
  }

  int numTabs() const override { return ctx_.matrixPage ? 6 : 5; }
  // MM-4 : MODULATION a un second contexte, options des LFO montrées (exploration des commandes, UI04-COV / AX-01)
  int numSubContexts(int tab) const override { return tab == 4 ? 2 : 1; }
  juce::String subContextName(int tab, int sub) const override { return tab == 4 && sub == 1 ? juce::String("OPTIONS") : juce::String(); }
  void showSubContext(int tab, int sub) override {
    if (tab != 4) return;
    for (int k = 0; k < 4; ++k) setLfoOptions(k, sub == 1);
  }
  juce::String tabName(int k) const override {
    switch (juce::jlimit(0, numTabs() - 1, k)) {
      case 0:
        return "WAVETABLE";
      case 1:
        return "FM";
      case 2:
        return "CROSS";
      case 3:
        return nomenclatureText("sound.tab.process", nomen::kTitle, "PROCESS");
      case 4:
        return nomenclatureText("sound.tab.mod", nomen::kTitle, "MODULATION");
      default: return "MATRIX";  // R2-O (O-2), page nouvelle : texte à valider avant la mise en service
    }
  }
  void showTab(int k) override {
    syncTabs();
    const int t = juce::jlimit(0, numTabs() - 1, k);
    if (t != tab_) cancelGestures();  // ENV-11 : page masquée = geste refermé
    tab_ = t;
    nav_.setCurrent(tab_);
    for (int i = 0; i < 5; ++i) pages_[static_cast<size_t>(i)].setVisible(pageTab(i) == tab_);
    if (matrixPage_ != nullptr) matrixPage_->setVisible(tab_ == 5);
    resized();
    if (tab_ == 5 && matrixPage_ != nullptr) matrixPage_->refresh();
  }
  // R2-O (O-2) : onglets suivis de l'interrupteur de la page MATRIX (éteint : quatre onglets, comme avant le lot)
  void syncTabs() {
    if (navTabs_ == numTabs()) return;
    navTabs_ = numTabs();
    if (navTabs_ == 6 && matrixPage_ == nullptr) {  // R2-O (O-2) : page créée à l'allumage seulement (aucun coût éteinte)
      matrixPage_ = std::make_unique<MatrixPage>(ctx_, [this](ParamId id) { return locateText(id); });
      matrixPage_->setReveal([this](ParamId id) { return revealParam(id); });  // O-2d : clic sur une destination
      addChildComponent(*matrixPage_);
      resized();
    }
    juce::StringArray t;
    for (int k = 0; k < navTabs_; ++k) t.add(tabName(k));
    nav_.setTabs(t);
    if (tab_ >= navTabs_) showTab(0);
    else nav_.setCurrent(tab_);
  }
  // R2-O (O-2) : commande visible d'une destination dans les quatre pages (page k), nullptr si aucune ; une commande
  // cachée (module d'un autre type, par exemple) ne compte pas (O-2d)
  juce::Component* findControl(ParamId id, int& page) const {
    for (int k = 0; k < 5; ++k) {
      juce::Component* hit = nullptr;
      std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
        if (hit != nullptr) return;
        if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && b->boundId() == id) hit = &c;
        for (auto* ch : c.getChildren())
          if (hit == nullptr && ch->isVisible()) walk(*ch);
      };
      for (auto* ch : pages_[static_cast<size_t>(k)].getChildren())
        if (hit == nullptr && ch->isVisible()) walk(*ch);
      if (hit != nullptr) {
        page = pageTab(k);
        return hit;
      }
    }
    return nullptr;
  }
  // R2-O (O-2) : nom lisible d'une destination avec la page où se trouve sa commande (« ENGINES › WT X ») ; sans
  // commande visible dans les pages : vide (la page MATRIX montre alors le nom hôte seul)
  juce::String locateText(ParamId id) const {
    int k = -1;
    if (findControl(id, k) == nullptr) return {};
    return tabName(k) + juce::String::fromUTF8(" \xe2\x80\xba ") + paramSpec(id).name;
  }
  // R2-O (O-2d, MX-NAV-01) : ouvre la page de la commande, la fait défiler dans la vue et la signale ; faux si aucune
  // commande visible ne montre ce paramètre
  bool revealParam(ParamId id) {
    int k = -1;
    if (findControl(id, k) == nullptr) return false;
    if (ctx_.navigate) ctx_.navigate(1, k);
    else showTab(k);
    auto* hit = findControl(id, k);  // après la navigation : mise en page à jour
    if (hit == nullptr) return false;
    if (auto* vp = findParentComponentOfClass<juce::Viewport>(); vp != nullptr && vp->getViewedComponent() != nullptr) {
      const auto r = vp->getViewedComponent()->getLocalArea(hit, hit->getLocalBounds());
      const int top = vp->getViewPositionY(), h = vp->getMaximumVisibleHeight();
      if (r.getY() < top || r.getBottom() > top + h) vp->setViewPosition(vp->getViewPositionX(), std::max(0, r.getCentreY() - h / 2));
    }
    if (flash_ == nullptr) {
      flash_ = std::make_unique<LocatorFlash>();
      addChildComponent(*flash_);
    }
    flash_->show(getLocalArea(hit, hit->getLocalBounds()).expanded(4));
    return true;
  }
  const juce::Component* locatorFlash() const { return flash_.get(); }  // bancs (MX-NAV-01)
  int currentTab() const override { return tab_; }
  // R2-D (décision du propriétaire du 2026-11-29, WS-S07 / WS-S08) : le SOUND DESIGN tient toujours en largeur ; sous la
  // largeur des maquettes (page de 1424 px, vue de 1440), les plaques s'empilent et la page défile en hauteur seulement.
  // 620 : 640 px logiques moins la barre de défilement verticale (même règle qu'ENGINEERING)
  juce::Point<int> minimumSize() const override { return {620, minimumHeightFor(std::max(620, getWidth()))}; }
  int minimumHeightFor(int width) const override {
    using namespace sg;
    const int pw = width - 2 * kMarginX;
    auto* self = const_cast<SoundDesignView2*>(this);
    const juce::Rectangle<int> page(0, 0, pw, 1 << 20);
    int h = 0;
    if (tab_ == 0)
      h = self->layoutWavetable(page, false);
    else if (tab_ == 1)
      h = self->layoutFm(page, false);
    else if (tab_ == 2)
      h = full(pw) ? 770 : self->stackCross(page);
    else if (tab_ == 3)
      h = full(pw) ? std::max(770, self->processHeight(pw)) : self->stackProcess(page);
    else if (tab_ == 4)
      h = self->modulationHeight(pw);
    else
      h = matrixPage_ != nullptr ? matrixPage_->stackedHeight(pw) : kMinH;
    return 2 * kMarginY + kNavH + kNavGap + h;
  }
  static int pageTab(int page) { return page == 4 ? 1 : page == 0 ? 0 : page + 1; }

  static constexpr int kFullPageW = 1180;  // viewport width after outer margins and scrollbar
  static bool full(int pageW) { return pageW >= kFullPageW; }
  void cancelGestures() override {
    for (auto& e : envEd_) e->closeGesture();
    if(matrixPage_)matrixPage_->closeGestures();
  }

  void refreshState() override {
    const auto pv = ctx_.proc.parameters().values();
    // banque active (les banques de l'utilisateur apparaissent à leur création)
    const auto cur = ctx_.proc.currentBank();
    for (const auto& u : UserBanks::ids())
      if (std::find(bankIds_.begin(), bankIds_.end(), u) == bankIds_.end()) {
        bankIds_.push_back(u);
        bank_.addItem(juce::String(resolveBank(u)->name()) + " [user]", static_cast<int>(bankIds_.size()));
      }
    for (size_t k = 0; k < bankIds_.size(); ++k)
      if (bankIds_[k] == cur) bank_.setSelectedId(static_cast<int>(k) + 1, juce::dontSendNotification);
    // modules de PROCESS : réglages du type actif, dans l'ordre réel de chaque chaîne (filtre avant ou après les
    // destructions) ; rien ne change dans une chaîne pendant un geste sur une de ses commandes (WS-S02) : différé au tick
    bool rebuilt = false;
    for (int ch = 0; ch < 3; ++ch) {
      if (chainInGesture(ch)) continue;
      const bool post = pv.choice(static_cast<ParamId>(idx(modules_[static_cast<size_t>(ch * 3)].typeId) + static_cast<int>(FltOff::Pos))) == 1;
      if (post != post_[static_cast<size_t>(ch)]) post_[static_cast<size_t>(ch)] = post, rebuilt = true;
      for (int k = 0; k < 3; ++k) {
        auto& m = modules_[static_cast<size_t>(ch * 3 + k)];
        const int t = pv.choice(m.typeId);
        if (t != m.shownType) buildModule(m, t), rebuilt = true;
      }
    }
    // LFO : courbes Custom
    const auto curves = ctx_.proc.lfoCurves();
    for (int k = 0; k < 4; ++k) {
      const auto& cv = curves[static_cast<size_t>(k)];
      lfoEd_[static_cast<size_t>(k)]->setCurve(cv);
    }
    net_.refresh();
    zDisp_.refresh();
    // texte du SIGNAL FLOW conservé pour l'accessibilité (même texte que le SOUND DESIGN en service)
    const juce::String text = juce::String::fromUTF8("( WT \xe2\x80\xba balance \xe2\x80\xba [WT chain] )  +  ( FM \xe2\x80\xba balance \xe2\x80\xba [FM chain] )  \xe2\x80\xba  Cross Audio (") +
                              juce::String(choiceLabel(ParamId::CrossAudioMode, pv.choice(ParamId::CrossAudioMode))) +
                              juce::String::fromUTF8(")  \xe2\x80\xba  [global chain]  \xe2\x80\xba  output\nWT/FM balance post-Amp before the chains  \xc2\xb7  latency reported to the host ") +
                              juce::String(ctx_.proc.getLatencySamples()) + juce::String::fromUTF8(" samples");
    if (text != flowText_) {
      flowText_ = text;
      flow_.setDescription(flowText_);
    }
    if (rebuilt) {
      if (full(pages_[2].getWidth())) layoutProcess(pages_[2].getLocalBounds());
      else {  // en pile, la hauteur de la page dépend des types : la vue est remise à sa nouvelle hauteur (RM-LAY-02)
        stackProcess({0, 0, pages_[2].getWidth(), 1 << 20});
        if (tab_ == 3 && ctx_.relayout) ctx_.relayout();
      }
    }
  }
  // G-03a (TEL-04) : collecte des captures demandées, éditeur affiché ou masqué
  void background() override {
    if (capturePending_ > 0) {
      --capturePending_;
      ctx_.proc.collectCaptures(0x3Fu);
      const int n = static_cast<int>(ctx_.proc.captures().size());
      const auto label = nomenclatureText("sound.chain.capture", nomen::kOut, "Capturer gels");
      capture_.setButtonText(n > 0 ? label + " (" + juce::String(n) + ")" : label);
    }
  }
  void tick() override {
    syncTabs();                                // R2-O (O-2) : interrupteur de la page MATRIX
    if (tab_ == 5 && matrixPage_ != nullptr) matrixPage_->refresh();
    for (auto* g : grips_) g->syncVisible();  // R2-O (O-1c) : interrupteur du lot
    if (links_ != nullptr) links_->refresh();  // R2-O (O-1e)
    for (auto& m : modules_)                   // poignée Y2 : seulement pour un DESTRUCT en Y2
      if (m.grip != nullptr) {
        const bool v = ctx_.modRings && m.shownType == kDstY2;
        if (m.grip->isVisible() != v) m.grip->setVisible(v);
      }
    if (++ticks_ % 6 == 0) refreshState();  // cadence lente : état changé hors de l'hôte (préréglage, Undo, automation)
    if (tab_ == 0 || tab_ == 1) {           // réseau (profondeurs effectives, mode OFF) et ordre Z : repeints seulement s'ils changent
      net_.refresh();
      zDisp_.refresh();
    }
    if (tab_ == 3) flow_.tick();
    if (tab_ == 4) {
      for (auto& l : lfoEd_) l->tick();  // repère de phase (repeint seulement s'il bouge)
      for (auto& e : envEd_)
        if (e != nullptr) e->tick();  // Q-7 (ENV-EFF-01) : enveloppe jouée (repeinte seulement si elle change)
    }
    const auto pv = ctx_.proc.parameters().values();
    bool stale = false;
    for (int ch = 0; ch < 3 && !stale; ++ch) {
      if (chainInGesture(ch)) continue;
      stale = (pv.choice(static_cast<ParamId>(idx(modules_[static_cast<size_t>(ch * 3)].typeId) + static_cast<int>(FltOff::Pos))) == 1) != post_[static_cast<size_t>(ch)];
      for (int k = 0; k < 3 && !stale; ++k) stale = pv.choice(modules_[static_cast<size_t>(ch * 3 + k)].typeId) != modules_[static_cast<size_t>(ch * 3 + k)].shownType;
    }
    if (stale) refreshState();
  }

  void resized() override {
    using namespace sg;
    auto r = getLocalBounds().reduced(kMarginX, kMarginY);
    nav_.setBounds(r.removeFromTop(kNavH));
    r.removeFromTop(kNavGap);
    for (auto& p : pages_) p.setBounds(r);
    if (matrixPage_ != nullptr) matrixPage_->setBounds(full(r.getWidth()) ? r : r.withHeight(matrixPage_->stackedHeight(r.getWidth())));
    if (full(r.getWidth())) {
      layoutWavetable(pages_[0].getLocalBounds(), true);
      layoutFm(pages_[4].getLocalBounds(), true);
      layoutCross(pages_[1].getLocalBounds());
      layoutProcess(pages_[2].getLocalBounds());
      layoutModulation(pages_[3].getLocalBounds());
    } else {
      const juce::Rectangle<int> page(0, 0, r.getWidth(), 1 << 20);
      layoutWavetable(page, true);
      layoutFm(page, true);
      stackCross(page);
      stackProcess(page);
      layoutModulation(page.withHeight(modulationHeight(page.getWidth())));
    }
  }

 private:
  // ------------------------------------------------------------------ fabrique des commandes
  std::unique_ptr<juce::Component> make(juce::Component& parent, ParamId id, const juce::String& caption, juce::Colour accent) {
    const auto t = paramSpec(id).type;
    std::unique_ptr<juce::Component> c;
    if (t == ParamType::Choice || t == ParamType::Bool) {
      c = std::make_unique<MicroChoice>(ctx_, id, caption.isNotEmpty() ? caption : juce::String(shortLabel(id)), accent);
    } else {
      auto k = std::make_unique<ContinuousControl>(ctx_, id, Form::Rotary, Density::Micro);
      if (caption.isNotEmpty()) k->setCaption(caption);
      k->setVividArc(true);
      k->setInactiveRedCap(true);
      c = std::move(k);
    }
    parent.addAndMakeVisible(*c);
    return c;
  }
  void fill(juce::Component& parent, Group& g, juce::Colour accent, std::initializer_list<Item> items) {
    for (const auto& it : items) g.push_back(make(parent, it.id, it.caption != nullptr ? juce::String::fromUTF8(it.caption) : juce::String(), accent));
  }
  static void grid(Group& g, int x, int y, int cols, int px, int py) {
    for (size_t k = 0; k < g.size(); ++k) {
      const int i = static_cast<int>(k);
      g[k]->setBounds(x + (i % cols) * px, y + (i / cols) * py, sg::kCellW, sg::kCellH);
    }
  }
  static int rows(const Group& g, int cols) { return static_cast<int>((g.size() + static_cast<size_t>(cols) - 1) / static_cast<size_t>(cols)); }
  template <typename T, typename... A>
  T& own(juce::Component& parent, A&&... a) {
    auto p = std::make_unique<T>(std::forward<A>(a)...);
    auto& ref = *p;
    parent.addAndMakeVisible(ref);
    deco_.push_back(std::move(p));
    return ref;
  }

  // ------------------------------------------------------------------ ENGINES
  struct Section {
    SectionLabel* label = nullptr;
    Group items;
    int column = 0;
    std::vector<ModGrip*> grips;  // R2-O (O-1c) : poignées des sources de la section (aléatoires, chaos, suiveurs)
  };
  void buildEngines() {
    auto& pg = pages_[0];
    pg.addAndMakeVisible(wtPlate_);
    pages_[4].addAndMakeVisible(fmPlate_);
    const char* wtTitles[] = {"CHOISIR & PARCOURIR", "TRANSFORMER", "ACCORDER & DOSER"};
    for (int k = 0; k < 3; ++k) {
      wtColumns_[k] = std::make_unique<Plate>(wtTitles[k], tok::wt);
      wtPlate_.addAndMakeVisible(*wtColumns_[k]);
    }
    wtLinks_[0] = &own<WorkflowLinks>(*wtColumns_[0], [this](juce::Graphics& g) {
      if (wtSecs_.empty()) return;
      g.setColour(day::graphite.withAlpha(0.5f));
      for (int k = 0; k < 2; ++k) {
        const auto control = wtSecs_[0].items[k]->getBounds();
        g.drawLine(float(control.getCentreX()), float(control.getBottom()), float(control.getCentreX()), float(wtCards_[k]->getY()), 1.5f);
      }
    });
    wtLinks_[1] = &own<WorkflowLinks>(*wtColumns_[1], [this](juce::Graphics& g) {
      if (wtSecs_.size() < 4) return;
      const auto z = wtSecs_[3].items[0]->getBounds();
      const float y = float(wtCards_[3]->getY() - 6), x = float(z.getCentreX());
      g.setColour(day::cyan.darker(0.2f));
      g.drawLine(x, float(z.getBottom()), x, y, 2.0f);
      for (int k = 3; k < 5; ++k) {
        const float target = float(wtCards_[k]->getBounds().getCentreX());
        g.drawLine(x, y, target, y, 2.0f);
        g.drawLine(target, y, target, float(wtCards_[k]->getY()), 2.0f);
      }
    });
    const char* cardNames[] = {"AXE X", "AXE Y", "LECTURE", "ZA", "ZB", "ACCORD & DEPART", "CARACTERE", "NIVEAU DANS LE MIX"};
    for (int k = 0; k < 8; ++k) wtCards_[k] = &own<WorkflowCard>(*wtColumns_[k < 3 ? 0 : k < 5 ? 1 : 2], cardNames[k]);
    using P = ParamId;
    const auto sec = [this](int col, const char* t, std::initializer_list<Item> items) {
      Section s;
      s.column = col;
      s.label = &own<SectionLabel>(*wtColumns_[col], juce::String::fromUTF8(t));
      fill(*wtColumns_[col], s.items, tok::wt, items);
      wtSecs_.push_back(std::move(s));
    };
    sec(0, "Position", {{P::WtX, "X"}, {P::WtY, "Y"}});
    sec(0, "Bounds and morphing", {{P::WtXBound, "X BOUND"}, {P::WtYBound, "Y BOUND"}, {P::WtXMorph, "X MORPH"}, {P::WtYMorph, "Y MORPH"}});
    sec(0, "Playback", {{P::WtInterp, "INTERP"}, {P::WtRender, "RENDER"}});
    sec(1, "Z shared", {{P::WtZ, "Z"}});
    sec(1, "ZA transform", {{P::WtZAType, "TYPE"}, {P::WtZADepth, "DEPTH"}, {P::WtZACurve, "CURVE"}, {P::WtZAShape, "SHAPE"}});
    sec(1, "ZB transform", {{P::WtZBType, "TYPE"}, {P::WtZBDepth, "DEPTH"}, {P::WtZBCurve, "CURVE"}, {P::WtZBShape, "SHAPE"}});
    sec(1, "Preservation / order", {{P::WtZOrder, "ORDER"}, {P::WtZFund, "KEEP F0"}, {P::WtZGain, "GAIN CMP"}});
    sec(2, "Pitch", {{P::WtCoarse, "COARSE"}, {P::WtFine, "FINE"}});
    sec(2, "Phase and sync", {{P::WtPhaseMode, "PH MODE"}, {P::WtPhase, "PHASE"}, {P::WtSync, "SYNC"}, {P::WtSyncSrc, "SRC"}});
    sec(2, "Character", {{P::WtChar, "CHAR"}, {P::WtCharMode, "PROFILE"}});
    sec(2, "Output", {{P::WtLevel, "LVL"}});
    for (const auto& id : FactoryBanks::ids()) bankIds_.push_back(id), bank_.addItem(FactoryBanks::displayName(id), static_cast<int>(bankIds_.size()));
    bank_.setTitle("Wavetable bank");
    bank_.setTooltip(juce::String::fromUTF8("Active bank (immutable; editing: Engineering \xe2\x80\xba Bank Laboratory)"));
    help::tag(bank_, "ui.sd.bank", help::Gest::BankList);  // R2-P : nom de la banque affiché, la bulle dit ce que c'est
    bank_.onChange = [this] {
      const int k = bank_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(bankIds_.size()) && bankIds_[static_cast<size_t>(k)] != ctx_.proc.currentBank()) ctx_.proc.setBank(bankIds_[static_cast<size_t>(k)]);
    };
    wtColumns_[0]->addAndMakeVisible(bank_);
    // FM : quatre opérateurs (18 réglages chacun), matrice source -> destination, réglages communs, réseau (lecture)
    // LEVEL et RATIO de chaque opérateur sont en tête de table ; les 16 autres suivent TUNE, bloc par opérateur
    const auto opParam = [](int op, ParamId p1) {
      static constexpr ParamId kLevel[4] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
      static constexpr ParamId kRatio[4] = {ParamId::Op1Ratio, ParamId::Op2Ratio, ParamId::Op3Ratio, ParamId::Op4Ratio};
      static constexpr ParamId kTune[4] = {ParamId::Op1Tune, ParamId::Op2Tune, ParamId::Op3Tune, ParamId::Op4Tune};
      if (p1 == ParamId::Op1Level) return kLevel[op];
      if (p1 == ParamId::Op1Ratio) return kRatio[op];
      return static_cast<ParamId>(idx(kTune[op]) + idx(p1) - idx(ParamId::Op1Tune));
    };
    for (int n = 0; n < 4; ++n) {
      opCards_[n] = &own<ModuleBox>(fmPlate_);
      opTag_[static_cast<size_t>(n)] = &own<RowTag>(fmPlate_, "OP" + juce::String(n + 1), tok::fm, true);
      const char* labels[] = {"ACCORD", "SOURCE", "INTERACTIONS", "DEPART", "VERS LE MIX"};
      for (int g = 0; g < 5; ++g) opSections_[n][g] = &own<SectionLabel>(fmPlate_, labels[g]);
      const std::pair<ParamId, const char*> items[18] = {
          {P::Op1Level, "LVL"}, {P::Op1Ratio, "RATIO"}, {P::Op1Tune, "TUNING"}, {P::Op1Coarse, "COARSE"}, {P::Op1Fine, "FINE"}, {P::Op1Fixed, "FIXED"},
          {P::Op1Offset, "OFFSET"}, {P::Op1Wave, "WAVE"}, {P::Op1Char, "CHAR"}, {P::Op1WtX, "WT X"}, {P::Op1WtY, "WT Y"}, {P::Op1Pan, "PAN"},
          {P::Op1Mode, "MOD"}, {P::Op1Ac, "COUPL."}, {P::Op1PhaseMode, "PH MODE"}, {P::Op1Sync, "SYNC"}, {P::Op1Mute, "MUTE"}, {P::Op1Enable, "ENABLE"}};
      for (const auto& [p, cap] : items) ops_[static_cast<size_t>(n)].push_back(make(fmPlate_, opParam(n, p), cap, tok::fm));
    }
    for (int src = 1; src <= 4; ++src)
      for (int dst = 1; dst <= 4; ++dst) {
        const int s = routeSlot(kNodeOP1 + src - 1, kNodeOP1 + dst - 1);
        if (s >= 0) matrix_.push_back(make(fmPlate_, routeSlotInfo(s).depthParam, juce::String(src) + juce::String::fromUTF8("\xe2\x86\x92") + juce::String(dst), tok::fm));
      }
    for (int k = 0; k < 4; ++k) {
      fmColHeads_[k] = &own<Caption>(fmPlate_, "OP" + juce::String(k + 1), 13.0f, true, tok::text, juce::Justification::centred);
      fmRowHeads_[k] = &own<Caption>(fmPlate_, "OP" + juce::String(k + 1), 13.0f, true, tok::text, juce::Justification::centred);
    }
    matrixLabel_ = &own<SectionLabel>(fmPlate_, juce::String::fromUTF8("MATRIX — SOURCE → DESTINATION"));
    commonLabel_ = &own<SectionLabel>(fmPlate_, "Common");
    fill(fmPlate_, fmCommon_, tok::fm, {{P::FmCharMaster, "CHAR M"}, {P::FmFbMode, "FB RESET"}});
    for (int k = 0; k < kNumFmTopologies; ++k) topo_.addItem(fmTopologyName(k), k + 1);
    topo_.setTextWhenNothingSelected(nomenclatureText("eng.fm.topology", nomen::kOut, juce::String::fromUTF8("Topologie FM pr\xc3\xa9r\xc3\xa9gl\xc3\xa9" "e\xe2\x80\xa6")));
    topo_.setTitle(juce::String::fromUTF8("Preset FM topology"));
    topo_.setTooltip(juce::String::fromUTF8("Applies a preset FM topology (committed transaction, undoable)"));
    help::tag(topo_, "ui.sd.topology", help::Gest::TopologyList, topo_.getTextWhenNothingSelected());  // R2-P
    topo_.onChange = [this] {
      if (topo_.getSelectedId() > 0) ctx_.proc.applyFmTopology(topo_.getSelectedId() - 1);
      topo_.setSelectedId(0, juce::dontSendNotification);
    };
    fmPlate_.addAndMakeVisible(topo_);
    // place libre sous les opérateurs : ordre effectif des transformations Z de la WT (repris du SOUND DESIGN en service,
    // aucune autre place à 1440 x 900) et réseau FM / CROSS en lecture (en attendant le réseau modifiable, étape 4)
    wtColumns_[1]->addAndMakeVisible(zDisp_);
    fmPlate_.addAndMakeVisible(net_);
  }
  int layoutWavetable(juce::Rectangle<int> r, bool apply) {
    const bool wide = r.getWidth() >= 1050;
    const int total = wide ? 770 : 3 * 790 + 16;
    if (!apply) return total;
    const int h = wide && r.getHeight() < 2000 ? std::max(total, std::min(r.getHeight(), 1000)) : 790;
    wtPlate_.setBounds(r.withHeight(wide ? h : total));
    const int side = (r.getWidth() - 16) * 30 / 100;
    const int middle = r.getWidth() - 16 - 2 * side;
    for (auto& sec : wtSecs_) sec.label->setVisible(false);
    auto place = [](juce::Component& c, juce::Rectangle<int> cell, int w, int hh) {
      c.setBounds(cell.withSizeKeepingCentre(std::min(w, cell.getWidth()), hh));
    };
    for (int c = 0; c < 3; ++c) {
      auto& panel = *wtColumns_[c];
      const int x = c == 0 ? 0 : c == 1 ? side + 8 : side + middle + 16;
      panel.setBounds(wide ? x : 0, wide ? 0 : c * 798, wide ? (c == 1 ? middle : side) : r.getWidth(), h);
      if (c < 2) wtLinks_[c]->setBounds(panel.getLocalBounds());
      auto a = inner(panel);
      if (c == 0) {
        bank_.setBounds(a.removeFromTop(42).reduced(6, 0));
        a.removeFromTop(12);
        auto positions = a.removeFromTop(226);
        const int half = positions.getWidth() / 2;
        place(*wtSecs_[0].items[0], positions.removeFromLeft(half), 158, 204);
        place(*wtSecs_[0].items[1], positions, 158, 204);
        const int axisW = (a.getWidth() - 12) / 2;
        auto axes = a.removeFromTop(192);
        for (int axis = 0; axis < 2; ++axis) {
          auto card = axes.withX(axes.getX() + axis * (axisW + 12)).withWidth(axisW);
          wtCards_[axis]->setBounds(card);
          card = card.reduced(12, 0).withTrimmedTop(44);
          wtSecs_[1].items[axis]->setBounds(card.removeFromTop(66));
          card.removeFromTop(8);
          wtSecs_[1].items[axis + 2]->setBounds(card.removeFromTop(66));
        }
        a.removeFromTop(16);
        wtCards_[2]->setBounds(a);
        auto playback = a.reduced(14, 0).withTrimmedTop(42);
        for (auto& control : wtSecs_[2].items) control->setBounds(playback.removeFromTop(64));
      } else if (c == 1) {
        place(*wtSecs_[3].items[0], a.removeFromTop(176), 152, 150);
        a.removeFromTop(6);
        auto transforms = a.removeFromTop(284);
        const int tw = (transforms.getWidth() - 12) / 2;
        for (int t = 0; t < 2; ++t) {
          auto card = transforms.withX(transforms.getX() + t * (tw + 12)).withWidth(tw);
          wtCards_[3 + t]->setBounds(card);
          card = card.reduced(12, 0).withTrimmedTop(38);
          for (auto& control : wtSecs_[4 + t].items) control->setBounds(card.removeFromTop(60));
        }
        a.removeFromTop(10);
        auto order = a.removeFromTop(66);
        const int ow = order.getWidth() / 3;
        for (auto& control : wtSecs_[6].items) control->setBounds(order.removeFromLeft(ow).reduced(5, 0));
        a.removeFromTop(10);
        zDisp_.setBounds(a);
      } else {
        auto pitch = a.removeFromTop(350);
        wtCards_[5]->setBounds(pitch);
        pitch = pitch.reduced(14, 0).withTrimmedTop(44);
        auto tune = pitch.removeFromTop(136);
        const int half = tune.getWidth() / 2;
        place(*wtSecs_[7].items[0], tune.removeFromLeft(half), 130, 130);
        place(*wtSecs_[7].items[1], tune, 130, 130);
        pitch.removeFromTop(8);
        const int pw = (pitch.getWidth() - 12) / 2;
        for (int i = 0; i < 4; ++i) wtSecs_[8].items[i]->setBounds(pitch.getX() + (i % 2) * (pw + 12), pitch.getY() + (i / 2) * 72, pw, 66);
        a.removeFromTop(14);
        auto character = a.removeFromTop(150);
        wtCards_[6]->setBounds(character);
        character = character.reduced(14, 0).withTrimmedTop(42);
        auto profile = character.removeFromLeft(character.getWidth() / 2);
        wtSecs_[9].items[1]->setBounds(profile.withHeight(66));
        place(*wtSecs_[9].items[0], character, 116, 100);
        a.removeFromTop(14);
        wtCards_[7]->setBounds(a);
        place(*wtSecs_[10].items[0], a.withTrimmedTop(36), 136, 150);
      }
    }
    return total;
  }
  int layoutFm(juce::Rectangle<int> r, bool apply) {
    const int n = r.getWidth() >= 1050 ? 4 : 2;
    const bool wide = r.getWidth() >= 950;
    const int topH = wide ? 246 : 500;
    // At the default 1440 x 900 window, remove space between sections rather
    // than reducing the controls. Larger windows keep the relaxed card height.
    const int opH = n == 4 ? (apply ? std::clamp(r.getHeight() - topH - 12, 512, 532) : 512) : 532;
    const int total = 12 + topH + ((4 + n - 1) / n) * opH;
    if (!apply) return total;
    fmPlate_.setBounds(r.withHeight(total));
    auto area = fmPlate_.getLocalBounds().reduced(8, 0);
    const int mw = wide ? area.getWidth() * 32 / 100 : 420, commonW = 142;
    const int nx = area.getX(), ny = area.getY();
    const int mx = wide ? area.getRight() - mw : nx;
    const int my = wide ? ny : ny + 254;
    net_.setBounds(nx, ny, wide ? area.getWidth() - mw - commonW - 24 : area.getWidth(), 246);
    topo_.setBounds(net_.getRight() - 230, ny + 8, 216, 28);
    topo_.toFront(false);
    matrixLabel_->setBounds(mx, my + 4, mw, 24);
    const int step = (mw - 42) / 4;
    for (int k = 0; k < 4; ++k) {
      fmColHeads_[k]->setBounds(mx + 42 + k * step, my + 30, step, 22);
      fmRowHeads_[k]->setBounds(mx, my + 54 + k * 48, 40, 46);
      for (int d = 0; d < 4; ++d) matrix_[k * 4 + d]->setBounds(mx + 42 + d * step, my + 54 + k * 48, step - 3, 46);
    }
    const int cx = wide ? mx - commonW - 10 : mx + mw + 24;
    commonLabel_->setBounds(cx, my + 4, commonW, 24);
    fmCommon_[0]->setBounds(cx + 10, my + 36, commonW - 20, 118);
    fmCommon_[1]->setBounds(cx + 4, my + 170, commonW - 8, 62);
    const int opY = ny + topH + 10, opW = (area.getWidth() - (n - 1) * 8) / n;
    const int sectionH = opH < 532 ? 20 : 22, rowStep = opH < 532 ? 60 : 62;
    const std::array<std::vector<int>, 5> order{{{2, 1, 5, 3, 4, 6}, {7, 9, 10}, {12, 13, 8}, {14, 15, 17}, {0, 11, 16}}};
    for (int op = 0; op < 4; ++op) {
      const int x = nx + (op % n) * (opW + 8);
      int y = opY + (op / n) * opH;
      opCards_[op]->setBounds(x, y, opW, opH - 4);
      opTag_[op]->setBounds(x + 4, y + 4, opW - 8, 26);
      y += 34;
      for (int group = 0; group < 5; ++group) {
        opSections_[op][group]->setBounds(x + 12, y, opW - 24, sectionH);
        y += sectionH;
        int j = 0;
        for (int index : order[group]) {
          const int cell = (opW - 24) / 3;
          ops_[op][index]->setBounds(x + 12 + (j % 3) * cell, y + (j / 3) * rowStep, cell - 5, 58);
          ++j;
        }
        y += ((j + 2) / 3) * rowStep;
      }
    }
    return total;
  }
  int processHeight(int width) const {
    const int cw = (width - kSideW - 24) / 3 - 24;
    int h = 0;
    for (int ch = 0; ch < 3; ++ch) h = std::max(h, chainHeight(ch, cw));
    return sg::kFlowRowH + 8 + h;
  }
  // ------------------------------------------------------------------ CROSS
  void buildCross() {
    auto& pg = pages_[1];
    pg.addAndMakeVisible(crossLeft_);
    pg.addAndMakeVisible(crossGrid_);
    crossBusCard_ = &own<WorkflowCard>(crossLeft_, "COMPOSER LE BUS DES OPERATEURS");
    crossDirections_ = &own<Caption>(crossMaster_, juce::String::fromUTF8("WT   ⇄   FM"), 28.0f, true, tok::cross, juce::Justification::centred);
    crossAudioIn_ = &own<Caption>(crossAudio_, juce::String::fromUTF8("CHAINE WT + CHAINE FM  →"), 16.0f, true, tok::text, juce::Justification::centred);
    crossAudioOut_ = &own<Caption>(crossAudio_, juce::String::fromUTF8("→  CHAINE GLOBALE"), 16.0f, true, tok::text, juce::Justification::centred);
    using P = ParamId;
    crossReset_.setTooltip(juce::String::fromUTF8("Cross Reset: phases kept, CROSS history cleared (momentary action)"));
    help::tag(crossReset_, "ui.sd.cross_reset", help::Gest::Action, help::textCaption());  // R2-P
    crossReset_.onClick = [this] { ctx_.proc.requestCrossReset(); };
    crossLeft_.addAndMakeVisible(crossReset_);
    const auto sec = [this](const char* t, std::initializer_list<Item> items) {
      Section s;
      // CROSS AUDIO : titre validé de la nomenclature ; les autres intitulés sont nouveaux (M-NOUVEAUX-TEXTES.csv)
      const auto text = std::string(t) == "CROSS AUDIO" ? nomenclatureText("sound.cross.section.audio", nomen::kTitle, "CROSS AUDIO") : juce::String::fromUTF8(t);
      s.label = &own<SectionLabel>(crossLeft_, text);
      fill(crossLeft_, s.items, tok::cross, items);
      crossSecs_.push_back(std::move(s));
    };
    sec("Direct", {{P::CrossMaster, "CROSS LVL"}, {P::CrossFwd, "WT\xe2\x86\x92" "FM"}, {P::CrossRev, "FM\xe2\x86\x92WT"}, {P::CrossDir, "DIR"}});
    sec("WT \xe2\x86\x92 FM operators", {{P::DepthWtOp1, "WT\xe2\x86\x92OP1"}, {P::DepthWtOp2, "WT\xe2\x86\x92OP2"}, {P::DepthWtOp3, "WT\xe2\x86\x92OP3"}, {P::DepthWtOp4, "WT\xe2\x86\x92OP4"}});
    sec("Operator bus to WT", {{P::CrossBusW1, "OP1 W"}, {P::CrossBusW2, "OP2 W"}, {P::CrossBusW3, "OP3 W"}, {P::CrossBusW4, "OP4 W"}, {P::CrossBusMode, "BUS MODE"}});
    sec("CROSS AUDIO", {{P::CrossAudioMode, "MODE"}, {P::CrossAudioAmount, "AMOUNT"}, {P::CrossAmDir, "AM DIR"}});
    pg.addAndMakeVisible(crossMaster_);
    pg.addAndMakeVisible(crossAudio_);
    crossMaster_.addAndMakeVisible(*crossSecs_[0].items[0]);
    crossMaster_.addAndMakeVisible(*crossSecs_[0].items[3]);
    crossMaster_.addAndMakeVisible(crossReset_);
    crossGrid_.addAndMakeVisible(*crossSecs_[0].items[2]);
    for (auto& c : crossSecs_[3].items) crossAudio_.addAndMakeVisible(*c);
    crossSecs_[0].label->setVisible(false);
    crossSecs_[3].label->setVisible(false);
    // tableau : rangée = source (OP1 à OP4, BUS), colonne = destination
    const ParamId table[5][7] = {
        {P::DepthOp1Wt, P::DepthOp1WtFreq, P::DepthOp1WtX, P::DepthOp1WtY, P::DepthOp1WtZ, P::DepthOp1WtLevel, P::DepthOp1WtChar},
        {P::DepthOp2Wt, P::DepthOp2WtFreq, P::DepthOp2WtX, P::DepthOp2WtY, P::DepthOp2WtZ, P::DepthOp2WtLevel, P::DepthOp2WtChar},
        {P::DepthOp3Wt, P::DepthOp3WtFreq, P::DepthOp3WtX, P::DepthOp3WtY, P::DepthOp3WtZ, P::DepthOp3WtLevel, P::DepthOp3WtChar},
        {P::DepthOp4Wt, P::DepthOp4WtFreq, P::DepthOp4WtX, P::DepthOp4WtY, P::DepthOp4WtZ, P::DepthOp4WtLevel, P::DepthOp4WtChar},
        {P::DepthBusWt, P::DepthBusWtFreq, P::DepthBusWtX, P::DepthBusWtY, P::DepthBusWtZ, P::DepthBusWtLevel, P::DepthBusWtChar}};
    static const char* src[5] = {"OP1", "OP2", "OP3", "OP4", "BUS"};
    static const char* dstHead[7] = {"WT (audio)", "FREQ", "X", "Y", "Z", "LEVEL", "CHAR"};
    static const char* dst[7] = {"WT", "FREQ", "X", "Y", "Z", "LEVEL", "CHAR"};
    for (int c = 0; c < 7; ++c) colHead_[static_cast<size_t>(c)] = &own<Caption>(crossGrid_, dstHead[c], 14.0f, true, tok::text, juce::Justification::centred);
    for (int r = 0; r < 5; ++r) {
      rowTag_[static_cast<size_t>(r)] = &own<RowTag>(crossGrid_, src[r], r < 4 ? tok::fm : tok::cross, true);
      if (r < 4) rowRule_[static_cast<size_t>(r)] = &own<Rule>(crossGrid_);
      for (int c = 0; c < 7; ++c)
        crossTable_.push_back(make(crossGrid_, table[r][c], juce::String(src[r]) + juce::String::fromUTF8("\xe2\x86\x92") + dst[c], tok::cross));
    }
    fill(crossGrid_, freqMode_, tok::cross, {{P::CrossWtFreqMode, "FREQ MODE"}});
    freqNote_ = &own<Caption>(crossGrid_, juce::String::fromUTF8("applies to the FREQ column"), tok::fontMicro, false, tok::textDim, juce::Justification::centredLeft);
  }
  void layoutCross(juce::Rectangle<int> r) {
    crossBusCard_->setVisible(true);
    crossDirections_->setVisible(true);
    crossAudioIn_->setVisible(true);
    crossAudioOut_->setVisible(true);
    crossMaster_.setBounds(r.removeFromTop(122));
    r.removeFromTop(8);
    auto master = inner(crossMaster_);
    crossSecs_[0].items[0]->setBounds(master.getX() + 20, master.getY(), 160, 66);
    crossSecs_[0].items[3]->setBounds(master.getX() + 220, master.getY(), 160, 66);
    crossDirections_->setBounds(master.getCentreX() - 160, master.getY(), 320, 66);
    crossReset_.setBounds(master.getRight() - 220, master.getY() + 16, 200, 36);
    crossAudio_.setBounds(r.removeFromBottom(122));
    r.removeFromBottom(8);
    auto audio = inner(crossAudio_);
    const int aw = audio.getWidth();
    crossAudioIn_->setBounds(audio.getX(), audio.getY(), aw * 28 / 100, 66);
    for (int k = 0; k < 3; ++k) crossSecs_[3].items[k]->setBounds(audio.getX() + aw * (30 + k * 15) / 100, audio.getY(), aw * 13 / 100, 66);
    crossAudioOut_->setBounds(audio.getX() + aw * 77 / 100, audio.getY(), aw * 23 / 100, 66);
    crossLeft_.setBounds(r.removeFromLeft(r.getWidth() * 34 / 100));
    r.removeFromLeft(8);
    crossGrid_.setBounds(r);
    auto c = inner(crossLeft_);
    crossSecs_[1].label->setVisible(false);
    crossSecs_[2].label->setVisible(false);
    const int sendH = c.getHeight() / 2;
    auto send = c.removeFromTop(sendH);
    crossSecs_[0].items[1]->setBounds(send.getX(), send.getY() + 30, 112, 150);
    auto dest = send.withTrimmedLeft(126);
    const int dw = (dest.getWidth() - 10) / 2;
    for (int k = 0; k < 4; ++k) crossSecs_[1].items[k]->setBounds(dest.getX() + (k % 2) * (dw + 10), dest.getY() + 14 + (k / 2) * 100, dw, 92);
    c.removeFromTop(8);
    crossBusCard_->setBounds(c);
    auto bus = c.reduced(10, 0).withTrimmedTop(42);
    const int bw = bus.getWidth() / 4;
    for (int k = 0; k < 4; ++k) crossSecs_[2].items[k]->setBounds(bus.getX() + k * bw, bus.getY(), bw - 4, 94);
    crossSecs_[2].items[4]->setBounds(bus.getX(), bus.getY() + 104, std::min(200, bus.getWidth()), 60);
    layoutCrossGrid();
  }
  void layoutCrossGrid() {
    using namespace sg;
    {
      auto c = inner(crossGrid_);
      crossSecs_[0].items[2]->setBounds(c.getRight() - 210, c.getY(), 196, 58);
      c.removeFromTop(64);
      const int tagW = 56, cw = std::max(64, (c.getWidth() - tagW - 8) / 7);
      const int headH = 26, rh = std::max(56, (c.getHeight() - headH - 66) / 5);
      const int x0 = c.getX() + tagW + 8;
      for (int k = 0; k < 7; ++k) colHead_[static_cast<size_t>(k)]->setBounds(x0 + k * cw, c.getY(), cw, headH);
      for (int rr = 0; rr < 5; ++rr) {
        const int y = c.getY() + headH + rr * rh;
        rowTag_[static_cast<size_t>(rr)]->setBounds(c.getX(), y + 6, tagW, rh - 12);
        if (rr < 4) rowRule_[static_cast<size_t>(rr)]->setBounds(c.getX(), y + rh - 2, c.getWidth(), 2);
        for (int k = 0; k < 7; ++k) crossTable_[static_cast<size_t>(rr * 7 + k)]->setBounds(x0 + k * cw, y + 2, cw - 4, std::min(60, rh - 4));
      }
      const int fy = c.getY() + headH + 5 * rh + 4;
      freqMode_[0]->setBounds(x0 + cw, fy, 140, 58);
      freqNote_->setBounds(x0 + cw + 156, fy + 20, std::max(0, c.getRight() - x0 - cw - 156), 26);
    }
  }

  // ------------------------------------------------------------------ PROCESS
  struct Module {
    ParamId typeId = ParamId::Count;
    ModuleBox* box = nullptr;
    RowTag* tag = nullptr;
    std::unique_ptr<SynapticTrack> type;
    std::unique_ptr<NeuralCell> arm;  // état autonome (ARM) du type actif, dans l'en-tête du module (maquette)
    Group params;
    int shownType = -1;
    int chain = 0;
    Plate* host = nullptr;
    ModGrip* grip = nullptr;  // R2-O (O-1c) : poignée de la source Y2 du module (DESTRUCT en Y2, interrupteur du lot)
  };
  static constexpr int kDstY2 = 7;  // DstType::Y2 (liste Off, N1, D1, Y1, S1, N2, D2, Y2, S2)
  void buildProcess() {
    auto& pg = pages_[2];
    pg.addAndMakeVisible(flow_);
    // INC-15 : un clic sur FLT, DST1 ou DST2 du SIGNAL FLOW ouvre la liste du type de ce module, sous le bloc cliqué ; le
    // choix passe par le sélecteur du module (même commande). Étages numérotés dans l'ordre de modules_.
    flow_.onStageClick = [this](int st) {
      if (st < 0 || st >= static_cast<int>(modules_.size())) return;
      const auto area = flow_.localAreaToGlobal(flow_.stageBox(st).getSmallestIntegerContainer());
      modules_[static_cast<size_t>(st)].type->openList(area);
    };
    flow_.setHelpText(juce::String::fromUTF8("Click FLT, DST1 or DST2 to choose the module type"));
    help::tag(flow_, "ui.sd.flow", help::Gest::Flow, "SIGNAL FLOW");  // R2-P : SIGNAL FLOW reçoit sa bulle (décision du 2026-12-05)
    excite_.setTooltip(juce::String::fromUTF8("Manual excitation of the F4 filters (momentary action)"));
    excite_.onClick = [this] { ctx_.proc.requestManualExcite(); };
    help::tag(excite_, "ui.sd.excite", help::Gest::Action, help::textCaption());  // R2-P
    capture_.setTooltip(juce::String::fromUTF8("Captures the Glitch D2 content and the Freeze S2 spectrum of active slots (saved with preset/project)"));
    capture_.setIcon(ActionCell::Icon::Capture);
    capture_.setComponentID("action:sound.chain.capture");
    help::tag(capture_, "ui.sd.capture", help::Gest::Action, help::textCaption());  // R2-P
    capture_.setTitle(juce::String::fromUTF8(labels::fullName("sound.chain.capture", nomen::kOut)));
    capture_.onClick = [this] {
      for (int k = 0; k < 6; ++k) ctx_.proc.requestCapture(k);
      capturePending_ = 20;  // collecte aux rafraîchissements suivants (un bloc audio est requis)
    };
    pg.addAndMakeVisible(excite_);
    pg.addAndMakeVisible(capture_);
    // OUTPUT SAFETY : après GLOBAL CHAIN, dans la colonne de droite (écart déclaré, voir l'en-tête du fichier)
    safetyBox_ = &own<ModuleBox>(pg);
    safetyTag_ = &own<RowTag>(pg, nomenclatureText("sound.chain.output", nomen::kTitle, "OUTPUT SAFETY"), tok::text, false);
    fill(pg, safety_, tok::text, {{ParamId::OutLimiter, "LIMITER"}, {ParamId::OutCeiling, "CEILING"}});
    auto& outputCard = own<WorkflowCard>(pg, "SORTIE & ACTIONS");
    outputCard.setComponentID("process.output.card");
    outputCard.toBack();
    auto& orderCard = own<WorkflowCard>(pg, "ORDRE DES MODULES");
    orderCard.setComponentID("process.order.card");
    const auto note = [this, &pg](const char* id, const juce::String& text) {
      auto& label = own<juce::Label>(pg);
      label.setComponentID(id);
      label.setText(text, juce::dontSendNotification);
      label.setFont(uiFont(13.0f));
      label.setColour(juce::Label::textColourId, day::graphite);
      label.setJustificationType(juce::Justification::centred);
      label.setInterceptsMouseClicks(false, false);
    };
    note("process.excite.note", juce::String::fromUTF8("Impulsion pour les filtres\nen excitation manuelle"));
    note("process.capture.note", juce::String::fromUTF8("Capture des modules\nD2 / S2 actifs"));
    note("process.order.note", juce::String::fromUTF8("PRE : FILTER → D1 → D2\n\nPOST : D1 → D2 → FILTER"));
    const juce::String titles[3] = {nomenclatureText("sound.chain.wt", nomen::kTitle, "WT CHAIN"), nomenclatureText("sound.chain.fm", nomen::kTitle, "FM CHAIN"),
                                    nomenclatureText("sound.chain.gl", nomen::kTitle, "GLOBAL CHAIN")};
    static const char* notes[3] = {"before Cross Audio", "before Cross Audio", "after Cross Audio"};
    static const juce::Colour* acc[3] = {&tok::wt, &tok::fm, &tok::text};
    for (int k = 0; k < 3; ++k) {
      chains_[static_cast<size_t>(k)] = std::make_unique<Plate>(titles[k], *acc[k]);
      chains_[static_cast<size_t>(k)]->setTitle2(titles[k], juce::String::fromUTF8(notes[k]));
      pg.addAndMakeVisible(*chains_[static_cast<size_t>(k)]);
    }
    using P = ParamId;
    const std::tuple<int, ParamId, const char*> mods[9] = {{0, P::FltWtType, "FILTER"}, {0, P::DstWt1Type, "DESTRUCT 1"}, {0, P::DstWt2Type, "DESTRUCT 2"},
                                                           {1, P::FltFmType, "FILTER"}, {1, P::DstFm1Type, "DESTRUCT 1"}, {1, P::DstFm2Type, "DESTRUCT 2"},
                                                           {2, P::FltGlType, "FILTER"}, {2, P::DstGl1Type, "DESTRUCT 1"}, {2, P::DstGl2Type, "DESTRUCT 2"}};
    for (const auto& [ch, id, name] : mods) {
      Module m;
      m.chain = ch;
      m.typeId = id;
      m.host = chains_[static_cast<size_t>(ch)].get();
      m.box = &own<ModuleBox>(*m.host);
      m.tag = &own<RowTag>(*m.host, std::string(name) == "FILTER" ? nomenclatureText("sound.chain.filter", nomen::kTitle, "FILTER") : juce::String(name), *acc[ch], false);
      m.type = std::make_unique<SynapticTrack>(ctx_, id);
      m.host->addAndMakeVisible(*m.type);
      if (std::string(name) != "FILTER") {  // Y2 : sources Y2 WT1 à Y2 GL2, deux par chaîne
        const int slot = std::string(name) == "DESTRUCT 1" ? 0 : 1;
        m.grip = &own<ModGrip>(*m.host, ctx_, static_cast<ModSource>(static_cast<int>(ModSource::Y2Wt1) + ch * 2 + slot));
        m.grip->setVisible(false);
      }
      auto& arrow = own<Caption>(*m.host, juce::String::fromUTF8("↓"), 22.0f, true, tok::text, juce::Justification::centred);
      arrow.setComponentID("process.arrow." + juce::String(static_cast<int>(modules_.size())));
      auto& through = own<Caption>(*m.host, "Signal traversant", 13.0f, false, tok::textDim, juce::Justification::centred);
      through.setComponentID("process.through." + juce::String(static_cast<int>(modules_.size())));
      modules_.push_back(std::move(m));
    }
  }
  static bool isArm(ParamId id) { return juce::String(paramSpec(id).stableId).endsWith(".arm"); }
  bool chainInGesture(int ch) const {
    for (int k = 0; k < 3; ++k)
      for (const auto& c : modules_[static_cast<size_t>(ch * 3 + k)].params)
        if (auto* cc = dynamic_cast<ContinuousControl*>(c.get()); cc != nullptr && cc->inGesture()) return true;
    return false;
  }
  // sérigraphie courte des réglages d'un module (maquette PROCESS n° 1), par position dans le bloc du module
  static juce::String moduleCaption(ParamId typeParam, ParamId id, bool filter) {
    static const char* kFlt[] = {"TYPE", "POS", "STEREO", "MODE", "CUTOFF", "RES", "KEY", "DRIVE", "BIAS", "CHAR", "MODE", "FB", "DAMP",
                                 "DETUNE", "SPREAD", "MODAL", "MODES", "DECAY", "DAMP", "BRIGHT", "INHARM", "FREEZE", "EXC", "EXC LVL", "MIX",
                                 "OUT", "ARM"};
    static const char* kDst[] = {"TYPE", "MIX", "OUT", "ARM", "DRIVE", "FOLD", "BIAS", "SYM", "STAGES", "TONE", "BITS", "RATE", "JITTER", "MODE",
                                 "HOLD", "THRESH", "RATIO", "ATTACK", "RELEASE", "KNEE", "GATE", "TRANS.", "MAKEUP", "MODE", "FREQ", "SHIFT",
                                 "CARRIER", "PHASE", "STEREO", "FB", "DELAY", "DAMP", "BIAS", "RES", "SELF OSC", "SIZE", "SPEED", "REPEAT", "POS",
                                 "FB", "XFADE", "FREEZE", "ATTACK", "RELEASE", "SENS", "CURVE", "DEPTH", "HOLD", "DETECT", "FFT", "FREEZE",
                                 "DECAY", "BLUR", "TILT", "DRIFT", "SHIFT"};
    static_assert(std::size(kFlt) == static_cast<size_t>(FltOff::Count), "filter captions");
    static_assert(std::size(kDst) == static_cast<size_t>(DstOff::Count), "destruction captions");
    const int off = idx(id) - idx(typeParam);
    if (filter && off >= 0 && off < static_cast<int>(FltOff::Count)) return kFlt[off];
    if (!filter && off >= 0 && off < static_cast<int>(DstOff::Count)) return kDst[off];
    return "FB MODE";  // D2 : mode de Feedback, ajouté hors du bloc
  }
  void buildModule(Module& m, int type) {
    m.params.clear();
    m.arm.reset();
    m.shownType = type;
    const bool filter = m.typeId == ParamId::FltWtType || m.typeId == ParamId::FltFmType || m.typeId == ParamId::FltGlType;
    const auto ids = filter ? filterParamsFor(m.typeId, type) : destructionParamsFor(m.typeId, type);
    const auto accent = m.chain == 0 ? tok::wt : m.chain == 1 ? tok::fm : tok::mod;
    for (const auto id : ids) {
      if (id == m.typeId) continue;
      if (isArm(id)) {
        m.arm = std::make_unique<NeuralCell>(ctx_, id);
        m.arm->setCaption("ARM");
        m.host->addAndMakeVisible(*m.arm);
        continue;
      }
      m.params.push_back(make(*m.host, id, moduleCaption(m.typeId, id, filter), accent));
    }
  }
  static constexpr int kHeadH = 36, kBoxPad = 8, kModGap = 16;
  // OUTPUT SAFETY : boîte de module (étiquette + deux cellules) placée après GLOBAL CHAIN, dernier étage du moteur
  // (WS-S03 : « GLOBAL CHAIN après, puis OUTPUT SAFETY ») ; actions EXCITE et CAPTURE à côté
  static constexpr int kSideW = 200;
  static constexpr int kSafetyH = 128;
  static int moduleHeadHeight(const Module& m) { return kHeadH + (m.shownType == kDstY2 ? 24 : 0); }
  void layoutSafety(juce::Rectangle<int> r) {
    using namespace sg;
    safetyBox_->setBounds(r);
    safetyTag_->setBounds(r.getX() + 10, r.getY() + 6, r.getWidth() - 20, 24);
    const int cellW = (r.getWidth() - 20) / 2;
    for (size_t k = 0; k < safety_.size(); ++k)
      safety_[k]->setBounds(r.getX() + 10 + int(k) * cellW, r.getY() + 40, cellW - 4, 76);
  }
  void layoutProcess(juce::Rectangle<int> r) {
    using namespace sg;
    for (const char* id : {"process.output.card", "process.order.card", "process.excite.note", "process.capture.note", "process.order.note"})
      if (auto* component = pages_[2].findChildWithID(id)) component->setVisible(true);
    flow_.setBounds(r.removeFromTop(kFlowRowH));  // SIGNAL FLOW sur toute la largeur (maquette PROCESS n° 1)
    r.removeFromTop(8);
    // colonne de droite, après GLOBAL CHAIN : OUTPUT SAFETY à la hauteur des premiers modules, puis les actions
    auto side = r.removeFromRight(kSideW);
    r.removeFromRight(8);
    if (auto* card = pages_[2].findChildWithID("process.output.card")) card->setBounds(side);
    const bool compactSide = side.getHeight() < 644;
    side = side.reduced(8, 0).withTrimmedTop(44).withTrimmedBottom(8);
    layoutSafety(side.removeFromTop(kSafetyH));
    side.removeFromTop(compactSide ? 12 : 18);
    excite_.setBounds(side.removeFromTop(compactSide ? 32 : 36).reduced(5, 0));
    if (auto* note = pages_[2].findChildWithID("process.excite.note")) note->setBounds(side.removeFromTop(compactSide ? 36 : 48));
    side.removeFromTop(compactSide ? 8 : 12);
    capture_.setBounds(side.removeFromTop(compactSide ? 32 : 36).reduced(5, 0));
    if (auto* note = pages_[2].findChildWithID("process.capture.note")) note->setBounds(side.removeFromTop(compactSide ? 36 : 48));
    side.removeFromTop(compactSide ? 12 : 16);
    if (auto* card = pages_[2].findChildWithID("process.order.card")) card->setBounds(side.removeFromTop(compactSide ? 120 : 150));
    if (auto* note = pages_[2].findChildWithID("process.order.note")) {
      if (auto* card = pages_[2].findChildWithID("process.order.card")) note->setBounds(card->getBounds().reduced(8, 0).withTrimmedTop(42).withTrimmedBottom(10));
    }
    const int pw = (r.getWidth() - 16) / 3;
    for (int k = 0; k < 3; ++k) chains_[static_cast<size_t>(k)]->setBounds(r.getX() + k * (pw + 8), r.getY(), pw, r.getHeight());
    for (int ch = 0; ch < 3; ++ch) layoutChain(ch);
  }
  static int chainCols(int innerW) { return std::max(1, (innerW - 12) / 82); }
  // Hauteur réelle des cartes : les états riches restent accessibles par défilement.
  int chainHeight(int ch, int innerW) const {
    const int cols = chainCols(innerW);
    int h = 0;
    for (int k = 0; k < 3; ++k) {
      const auto& m = modules_[static_cast<size_t>(ch * 3 + k)];
      h += moduleHeadHeight(m) + (m.params.empty() ? 42 : rows(m.params, cols) * 58) + kBoxPad + (k < 2 ? kModGap : 0);
    }
    return 50 + h;
  }
  void layoutChain(int ch) {
    using namespace sg;
    {
      auto c = inner(*chains_[static_cast<size_t>(ch)]);
      // Quatre commandes par rangée au format cible ; largeur et nombre s'adaptent en pile.
      const int cols = chainCols(c.getWidth());
      const int px = (c.getWidth() - 12) / cols;
      // Commandes compactes lisibles, sans réduire la hauteur sous leur minimum.
      int nRows = 0, nMods = 0, offHeight = 0, heads = 0;
      for (const auto& m : modules_)
        if (m.chain == ch) {
          nRows += rows(m.params, cols);
          ++nMods;
          heads += moduleHeadHeight(m);
          if (m.params.empty()) offHeight += 42;
        }
      const int fixed = heads + nMods * kBoxPad + (nMods - 1) * kModGap + offHeight;
      const int py = nRows > 0 ? std::clamp((c.getHeight() - fixed) / nRows, 58, 68) : 58;
      int y = c.getY();
      const bool post = post_[static_cast<size_t>(ch)];
      for (const int k : post ? std::array<int, 3>{1, 2, 0} : std::array<int, 3>{0, 1, 2}) {
        auto& m = modules_[static_cast<size_t>(ch * 3 + k)];
        const int headH = moduleHeadHeight(m);
        const int h = headH + (m.params.empty() ? 42 : rows(m.params, cols) * py) + kBoxPad;
        m.box->setBounds(c.getX(), y, c.getWidth(), h);
        m.tag->setBounds(c.getX() + 8, y + 7, 112, 22);
        // place d'ARM réservée même sans ARM : le sélecteur de type ne bouge pas quand le type change (SD-TYPE-K)
        const int armW = NeuralCell::r1WidthFor("ARM", true);
        const int typeW = std::max(70, std::min(200, c.getWidth() - 128 - armW - 16));
        m.type->setBounds(c.getX() + 124, y + 5, typeW, 26);
        if (m.arm != nullptr) m.arm->setBounds(c.getRight() - armW - 6, y + 6, armW, 24);
        if (m.grip != nullptr) m.grip->setBounds(c.getRight() - 62, y + kHeadH + 2, 56, 20);
        for (size_t j = 0; j < m.params.size(); ++j)
          m.params[j]->setBounds(c.getX() + 6 + int(j % cols) * px, y + headH + int(j / cols) * py, px - 4, py - 2);
        if (auto* through = m.host->findChildWithID("process.through." + juce::String(ch * 3 + k))) {
          through->setVisible(m.params.empty());
          through->setBounds(c.getX() + 8, y + headH, c.getWidth() - 16, 40);
        }
        if (auto* arrow = m.host->findChildWithID("process.arrow." + juce::String(ch * 3 + k))) {
          const bool last = post ? k == 0 : k == 2;
          arrow->setVisible(!last);
          arrow->setBounds(c.getCentreX() - 20, y + h, 40, kModGap);
        }
        y += h + kModGap;
      }
    }
  }

  // ------------------------------------------------------------------ MODULATION
  struct EnvRow {
    ModuleBox* box = nullptr;
    RowTag* tag = nullptr;
    Rule* rule = nullptr;
    ModGrip* grip = nullptr;  // R2-O (O-1c) : poignée de la source
    Group knobs, choices;
  };
  struct LfoRow {
    ModuleBox* box = nullptr;
    RowTag* tag = nullptr;
    Rule* rule = nullptr;
    ModGrip* grip = nullptr;
    Group knobs;
    Group opts;                  // MM-4 : DELAY, RISE, SMOOTH, ONE SHOT (aux places des réglages, derrière OPTIONS)
    ActionCell* optBtn = nullptr;
    bool showOpts = false;       // état de l'éditeur seulement (ni preset ni projet)
  };
  // MM-4 (décision du propriétaire du 2026-12-04) : un clic sur OPTIONS remplace les 6 réglages du LFO par ses 4 options
  void setLfoOptions(int k, bool on) {
    auto& row = lfo_[static_cast<size_t>(k)];
    row.showOpts = on;
    for (auto& c : row.knobs) c->setVisible(!on);
    for (auto& c : row.opts) c->setVisible(on);
    if (row.optBtn != nullptr) row.optBtn->setToggleState(on, juce::dontSendNotification);
    layoutLfoPlate();
  }
  bool lfoOptionsShown(int k) const { return lfo_[static_cast<size_t>(juce::jlimit(0, 3, k))].showOpts; }
  void buildModulation() {
    auto& pg = pages_[3];
    for (auto* p : {&envPlate_, &lfoPlate_, &rndPlate_}) pg.addAndMakeVisible(*p);
    links_ = std::make_unique<ModLinksCounter>(ctx_);
    lfoPlate_.addChildComponent(*links_);
    using P = ParamId;
    static const char* envNames[5] = {"AMP", "WT", "FM", "AUX1", "AUX2"};
    for (int e = 0; e < 5; ++e) {
      auto& row = env_[static_cast<size_t>(e)];
      row.box = &own<ModuleBox>(envPlate_);
      row.tag = &own<RowTag>(envPlate_, envNames[e], tok::mod, false);

      if (e > 0) row.rule = &own<Rule>(envPlate_);
      envEd_[static_cast<size_t>(e)] = std::make_unique<TimeEnvelopeEditor>(ctx_);
      envEd_[static_cast<size_t>(e)]->setEnvelope(e);
      {  // R2-P : bulle de l'écran (ses poignées de courbure ont la leur)
        static const char* envRef[5] = {"ui.sd.env_screen.amp", "ui.sd.env_screen.wt", "ui.sd.env_screen.fm", "ui.sd.env_screen.aux1", "ui.sd.env_screen.aux2"};
        help::tag(*envEd_[static_cast<size_t>(e)], envRef[e], help::Gest::EnvScreen);
      }
      envPlate_.addAndMakeVisible(*envEd_[static_cast<size_t>(e)]);
      const auto ps = EnvelopeEditor::paramsOf(e);  // delay, attack, hold, decay, sustain, release
      static const char* caps[6] = {"DLY", "ATK", "HOLD", "DEC", "SUS", "REL"};
      for (size_t k = 0; k < ps.size() && k < 6; ++k) row.knobs.push_back(make(envPlate_, ps[k], caps[k], tok::mod));
      if (e == 0) {
        row.knobs.push_back(make(envPlate_, P::AmpVelocity, "VEL", tok::mod));
        fill(envPlate_, row.choices, tok::mod, {{P::AmpCurve, "CURVE"}, {P::AmpTrigger, "TRIG"}, {P::AmpSync, "SYNC"}});
      } else {
        // bloc principal de 8 (DELAY à LOOP) par enveloppe ; TRIGGER et SYNC ajoutés plus tard, par paires
        const auto at = [e](ParamId wt) { return static_cast<ParamId>(idx(wt) + (idx(ParamId::EnvFmDelay) - idx(ParamId::EnvWtDelay)) * (e - 1)); };
        const auto at2 = [e](ParamId wt) { return static_cast<ParamId>(idx(wt) + (idx(ParamId::EnvFmTrigger) - idx(ParamId::EnvWtTrigger)) * (e - 1)); };
        fill(envPlate_, row.choices, tok::mod, {{at(P::EnvWtCurve), "CURVE"}, {at2(P::EnvWtTrigger), "TRIG"}, {at(P::EnvWtLoop), "LOOP"}, {at2(P::EnvWtSync), "SYNC"}});
      }
    }
    for (int k = 0; k < 4; ++k) {
      auto& row = lfo_[static_cast<size_t>(k)];
      row.box = &own<ModuleBox>(lfoPlate_);
      row.tag = &own<RowTag>(lfoPlate_, "LFO" + juce::String(k + 1), tok::mod, false);

      if (k > 0) row.rule = &own<Rule>(lfoPlate_);
      lfoEd_[static_cast<size_t>(k)] = std::make_unique<LfoScreen>(ctx_, k);
      help::tag(*lfoEd_[static_cast<size_t>(k)], "ui.sd.lfo_screen." + juce::String(k + 1), help::Gest::LfoScreen);  // R2-P
      // RM-LFO-01 (M-7) : repère sur la phase de lecture publiée par le moteur (T-10, fin de bloc) ; c'est un état du
      // moteur (règle B2-06) : aucun repère tant qu'aucun bloc n'est publié, puis la dernière phase publiée
      lfoEd_[static_cast<size_t>(k)]->phaseSource = [this, k] {
        return ctx_.watch.published() ? ctx_.proc.telemetry().lfoPhase[static_cast<size_t>(k)].load(std::memory_order_relaxed) : -1.0;
      };
      lfoPlate_.addAndMakeVisible(*lfoEd_[static_cast<size_t>(k)]);
      const auto L = [k](ParamId p1) { return static_cast<ParamId>(idx(p1) + (idx(ParamId::Lfo2Shape) - idx(ParamId::Lfo1Shape)) * k); };
      fill(lfoPlate_, row.knobs, tok::mod,
           {{L(P::Lfo1Shape), "SHAPE"}, {L(P::Lfo1Rate), "RATE"}, {L(P::Lfo1Sync), "SYNC"}, {L(P::Lfo1Phase), "PHASE"}, {L(P::Lfo1Div), "DIV"}, {L(P::Lfo1Retrig), "RETRIG"}});
      // MM-4 : options du LFO, cachées tant qu'OPTIONS n'est pas allumé
      const auto LO = [k](ParamId p1) { return static_cast<ParamId>(idx(p1) + 4 * k); };
      fill(lfoPlate_, row.opts, tok::mod, {{LO(P::Lfo1Delay), "DELAY"}, {LO(P::Lfo1Rise), "RISE"}, {LO(P::Lfo1Smooth), "SMOOTH"}, {LO(P::Lfo1OneShot), "ONE SHOT"}});
      for (auto& c : row.opts) c->setVisible(false);
      // libellé et nom complet validés le 2026-12-04 (MM4-LABEL-ADDITIONS.csv)
      const std::string optRef = "sound.mod.lfo" + std::to_string(k + 1) + ".options";
      row.optBtn = &own<ActionCell>(lfoPlate_, nomenclatureText(optRef.c_str(), nomen::kOut, "OPTIONS"), tok::mod);
      row.optBtn->setClickingTogglesState(true);
      row.optBtn->setComponentID(juce::String("action:") + optRef);
      row.optBtn->setTitle(juce::String::fromUTF8(labels::fullName(optRef.c_str(), nomen::kOut)));
      row.optBtn->setTooltip("LFO" + juce::String(k + 1) + juce::String::fromUTF8(": show DELAY, RISE, SMOOTH and ONE SHOT in place of the main controls; click again to return."));
      row.optBtn->onClick = [this, k] { setLfoOptions(k, lfo_[static_cast<size_t>(k)].optBtn->getToggleState()); };
      help::tag(*row.optBtn, "ui.sd.lfo_options." + juce::String(k + 1), help::Gest::Switch, help::textCaption());  // R2-P
    }
    const auto rsec = [this](const char* t, std::initializer_list<Item> items, std::initializer_list<ModSource> srcs) {
      Section s;
      auto& card = own<ModuleBox>(rndPlate_);
      card.setComponentID("mod.source.card." + juce::String(static_cast<int>(rndSecs_.size())));
      s.label = &own<SectionLabel>(rndPlate_, juce::String::fromUTF8(t));
      fill(rndPlate_, s.items, tok::mod, items);
      (void)srcs;
      rndSecs_.push_back(std::move(s));
    };
    using MS = ModSource;
    rsec("Random", {{P::RndHoldRate, "S&H RATE"}, {P::RndSmoothRate, "SMOOTH"}}, {MS::RandomHold, MS::RandomSmooth});
    rsec("Chaos", {{P::ChaosRate, "RATE"}}, {MS::Chaos});
    rsec("Follower 1 / WT", {{P::Fol1Attack, "ATK"}, {P::Fol1Release, "REL"}}, {MS::Follower1});
    rsec("Follower 2 / FM", {{P::Fol2Attack, "ATK"}, {P::Fol2Release, "REL"}}, {MS::Follower2});
    rsec("Follower 3 / GLOBAL", {{P::Fol3Attack, "ATK"}, {P::Fol3Release, "REL"}}, {MS::Follower3});
  }
  static int envRowHeight(int width) { return width >= 720 ? 114 : 22 + 110 + 2 * 78 + 8; }
  static int envPlateHeight(int width) { return 50 + 5 * envRowHeight(width); }
  int modulationHeight(int width) const {
    if (width >= 1280) return envPlateHeight(width * 60 / 100 - 16) + 152;
    return envPlateHeight(width - 16) + 680 + std::max(144, 36 + rndContentHeight(width - 20)) + 16;
  }
  void layoutModulation(juce::Rectangle<int> r) {
    if (r.getWidth() >= 1280) {
      auto bottom = r.removeFromBottom(144);
      rndPlate_.setBounds(bottom);
      r.removeFromBottom(8);
      envPlate_.setBounds(r.removeFromLeft(r.getWidth() * 60 / 100));
      r.removeFromLeft(8);
      lfoPlate_.setBounds(r);
    } else {
      envPlate_.setBounds(r.removeFromTop(envPlateHeight(r.getWidth() - 16)));
      r.removeFromTop(8);
      lfoPlate_.setBounds(r.removeFromTop(680));
      r.removeFromTop(8);
      rndPlate_.setBounds(r.removeFromTop(std::max(144, 36 + rndContentHeight(r.getWidth() - 20))));
    }
    layoutEnvPlate();
    layoutLfoPlate();
    layoutRndPlate();
  }
  void layoutEnvPlate() {
    auto c = inner(envPlate_);
    const int rh = c.getWidth() >= 720 ? std::max(114, c.getHeight() / 5) : envRowHeight(c.getWidth());
    for (int e = 0; e < 5; ++e) {
      auto& row = env_[e];
      const int y = c.getY() + e * rh;
      row.box->setBounds(c.getX(), y, c.getWidth(), rh - 5);
      if (row.rule) row.rule->setVisible(false);
      if (c.getWidth() >= 720) {
        const int controlsW = 7 * 60;
        const int ew = c.getWidth() - controlsW - 84;
        const int x = c.getRight() - controlsW - 8;
        row.tag->setBounds(c.getX() + 8, y + 9, 60, 22);
        envEd_[e]->setBounds(c.getX() + 68, y + 8, ew, rh - 22);
        const int knobH = rh < 118 ? 66 : 70;
        for (size_t k = 0; k < row.knobs.size(); ++k) row.knobs[k]->setBounds(x + int(k) * 60, y + 4, 58, knobH);
        const int choiceW = controlsW / static_cast<int>(row.choices.size());
        for (size_t k = 0; k < row.choices.size(); ++k) row.choices[k]->setBounds(x + int(k) * choiceW, y + 4 + knobH, choiceW - 5, 38);
      } else {
        row.tag->setBounds(c.getX() + 8, y + 4, 80, 20);
        envEd_[e]->setBounds(c.getX() + 8, y + 28, c.getWidth() - 16, 104);
        const int knobW = (c.getWidth() - 16) / 7;
        for (size_t k = 0; k < row.knobs.size(); ++k) row.knobs[k]->setBounds(c.getX() + 8 + int(k) * knobW, y + 136, knobW - 4, 70);
        const int choiceW = (c.getWidth() - 16) / 4;
        for (size_t k = 0; k < row.choices.size(); ++k) row.choices[k]->setBounds(c.getX() + 8 + int(k) * choiceW, y + 210, choiceW - 5, 58);
      }
    }
  }
  void layoutLfoPlate() {
    auto c = inner(lfoPlate_);
    const int cw = (c.getWidth() - 10) / 2, rh = c.getHeight() / 2;
    if (links_) links_->setBounds(lfoPlate_.getWidth() - 132, 4, 120, 18);
    for (int k = 0; k < 4; ++k) {
      auto& row = lfo_[k];
      const int x = c.getX() + (k % 2) * (cw + 10), y = c.getY() + (k / 2) * rh;
      row.box->setBounds(x, y, cw, rh - 8);
      if (row.rule) row.rule->setVisible(false);
      row.tag->setBounds(x + 10, y + 5, 72, 24);
      row.optBtn->setBounds(x + cw - 108, y + 4, 100, 26);
      const int eh = std::max(80, rh - 186);
      lfoEd_[k]->setBounds(x + 8, y + 36, cw - 16, eh);
      const int cellW = (cw - 16) / 3;
      for (size_t j = 0; j < row.knobs.size(); ++j)
        row.knobs[j]->setBounds(x + 8 + int(j % 3) * cellW, y + 42 + eh + int(j / 3) * 66, cellW - 4, 64);
      const int optionW = (cw - 16) / 2;
      for (size_t j = 0; j < row.opts.size(); ++j)
        row.opts[j]->setBounds(x + 8 + int(j % 2) * optionW, y + 42 + eh + int(j / 2) * 66, optionW - 5, 64);
    }
  }
  // aléatoire et suiveurs : groupes en flux (une rangée à 1440, plusieurs sur une page étroite)
  int rndContentHeight(int innerW) const {
    Flow f(0, 0, innerW, 26);
    for (const auto& sct : rndSecs_) f.place(std::max(static_cast<int>(sct.items.size()) * 68 - 4, 90), sg::kSecH + 10 + sg::kCellH);
    return f.bottom();
  }
  void layoutRndPlate() {
    using namespace sg;
    auto c = inner(rndPlate_);
    if (c.getWidth() >= 1200) {
      const int cardW = (c.getWidth() - 4 * 8) / 5;
      for (size_t n = 0; n < rndSecs_.size(); ++n) {
        auto& sct = rndSecs_[n];
        const int x = c.getX() + int(n) * (cardW + 8);
        if (auto* box = rndPlate_.findChildWithID("mod.source.card." + juce::String(int(n)))) box->setBounds(x, c.getY(), cardW, c.getHeight());
        sct.label->setBounds(x + 10, c.getY() + 5, cardW - 20, 24);
        const int itemW = (cardW - 20) / static_cast<int>(sct.items.size());
        for (size_t k = 0; k < sct.items.size(); ++k)
          sct.items[k]->setBounds(x + 10 + int(k) * itemW, c.getY() + 32, itemW - 5, 66);
      }
      return;
    }
    Flow f(c.getX() + 4, c.getY() + 4, c.getWidth() - 4, 26);
    for (size_t n = 0; n < rndSecs_.size(); ++n) {
      auto& sct = rndSecs_[n];
      const int w = std::max(static_cast<int>(sct.items.size()) * 68 - 4, 90);
      const auto b = f.place(w, kSecH + 10 + kCellH);
      if (auto* box = rndPlate_.findChildWithID("mod.source.card." + juce::String(int(n)))) box->setBounds(b.expanded(3));
      sct.label->setBounds(b.getX(), b.getY(), w, kSecH);
      grid(sct.items, b.getX(), b.getY() + kSecH + 6, static_cast<int>(sct.items.size()), 68, kCellH);
      for (size_t k = 0; k < sct.grips.size(); ++k)  // à droite de l'intitulé, dans sa rangée
        sct.grips[k]->setBounds(b.getRight() - static_cast<int>(sct.grips.size() - k) * 20, b.getY() - 1, 18, 16);
    }
  }

  // ------------------------------------------------------------------ pile : page plus étroite que les maquettes
  // (Inspector ancré, petite fenêtre, zoom) : plaques empilées sur toute la largeur, défilement en hauteur seulement
  struct Flow {
    int x0, w, gap, x, y, rowH = 0;
    Flow(int x0_, int y0, int w_, int gap_) : x0(x0_), w(w_), gap(gap_), x(x0_), y(y0) {}
    juce::Rectangle<int> place(int bw, int bh) {
      if (x > x0 && x + bw > x0 + w) x = x0, y += rowH + gap, rowH = 0;
      const juce::Rectangle<int> r(x, y, bw, bh);
      x += bw + gap;
      rowH = std::max(rowH, bh);
      return r;
    }
    int bottom() const { return y + rowH; }
  };
  int stackCross(juce::Rectangle<int> r) {
    crossBusCard_->setVisible(false);
    crossDirections_->setVisible(false);
    crossAudioIn_->setVisible(false);
    crossAudioOut_->setVisible(false);
    crossSecs_[1].label->setVisible(true);
    crossSecs_[2].label->setVisible(true);
    const int top = r.getY();
    crossMaster_.setBounds(r.getX(), top, r.getWidth(), 122);
    auto m = inner(crossMaster_);
    crossSecs_[0].items[0]->setBounds(m.getX(), m.getY(), 80, 78);
    crossSecs_[0].items[3]->setBounds(m.getX() + 100, m.getY(), 100, 78);
    crossReset_.setBounds(m.getRight() - 180, m.getY() + 22, 174, 32);
    crossLeft_.setBounds(r.getX(), top + 130, r.getWidth(), 400);
    auto c = inner(crossLeft_);
    crossSecs_[0].items[1]->setBounds(c.getX(), c.getY(), 90, 78);
    c.removeFromTop(88);
    for (int k : {1, 2}) {
      auto& sec = crossSecs_[k];
      sec.label->setBounds(c.removeFromTop(22));
      grid(sec.items, c.getX(), c.getY(), 5, 100, 82);
      c.removeFromTop(100);
    }
    crossGrid_.setBounds(r.getX(), top + 538, r.getWidth(), 780);
    layoutCrossGrid();
    crossAudio_.setBounds(r.getX(), top + 1326, r.getWidth(), 122);
    auto a = inner(crossAudio_);
    grid(crossSecs_[3].items, a.getX(), a.getY(), 3, 120, 78);
    return 1448;
  }
  int stackProcess(juce::Rectangle<int> r) {
    using namespace sg;
    for (const char* id : {"process.output.card", "process.order.card", "process.excite.note", "process.capture.note", "process.order.note"})
      if (auto* component = pages_[2].findChildWithID(id)) component->setVisible(false);
    const int W = r.getWidth(), x0 = r.getX();
    int y = r.getY();
    flow_.setBounds(x0, y, W, kFlowRowH);
    y += kFlowRowH + 8;
    for (int ch = 0; ch < 3; ++ch) {
      const int h = chainHeight(ch, W - 24);
      chains_[static_cast<size_t>(ch)]->setBounds(x0, y, W, h);
      layoutChain(ch);
      y += h + 8;
    }
    // après GLOBAL CHAIN (ordre du moteur) : OUTPUT SAFETY, actions à côté
    layoutSafety({x0, y, kSideW, kSafetyH});
    excite_.setBounds(x0 + kSideW + 8, y + 8, kSideW, 36);
    capture_.setBounds(x0 + kSideW + 8, y + 52, kSideW, 36);
    y += kSafetyH;
    return y - r.getY();
  }
  int stackModulation(juce::Rectangle<int> r) {
    const int h = modulationHeight(r.getWidth());
    layoutModulation(r.withHeight(h));
    return h;
  }

  // ------------------------------------------------------------------ état
  TabStrip nav_;
  std::array<juce::Component, 5> pages_;
  std::array<std::unique_ptr<Plate>, 3> wtColumns_;
  std::array<WorkflowCard*, 8> wtCards_{};
  std::array<WorkflowLinks*, 2> wtLinks_{};
  std::array<ModuleBox*, 4> opCards_{};
  std::array<Caption*, 4> fmColHeads_{}, fmRowHeads_{};
  int tab_ = 0;
  int navTabs_ = 5;                          // R2-O (O-2) : onglets montrés (cinq avec l'interrupteur de la page MATRIX)
  std::unique_ptr<MatrixPage> matrixPage_;   // R2-O (O-2) : page MATRIX (cinquième onglet)
  std::unique_ptr<LocatorFlash> flash_;      // R2-O (O-2d) : cadre de repérage
  std::vector<std::unique_ptr<juce::Component>> deco_;  // intitulés, filets, fonds (non interactifs)
  Plate crossMaster_{"MODULATION CROISEE", tok::cross}, crossAudio_{juce::String::fromUTF8("CROSS AUDIO · APRES LES CHAINES WT ET FM"), tok::cross};
  WorkflowCard* crossBusCard_ = nullptr;
  Caption *crossDirections_ = nullptr, *crossAudioIn_ = nullptr, *crossAudioOut_ = nullptr;
  Plate wtPlate_, fmPlate_, crossLeft_, crossGrid_, envPlate_, lfoPlate_, rndPlate_;
  std::vector<Section> wtSecs_, crossSecs_, rndSecs_;
  std::vector<ModGrip*> grips_;  // R2-O (O-1c) : toutes les poignées de la vue (visibles avec l'interrupteur du lot)
  std::unique_ptr<ModLinksCounter> links_;  // R2-O (O-1e) : « Links n / 64 », en-tête de la plaque LFO
  juce::ComboBox bank_;
  ListOnlyComboBox topo_;  // R2-P : flèches sans effet (décision du 2026-12-05)
  std::vector<std::string> bankIds_;
  std::array<RowTag*, 4> opTag_{};
  std::array<Group, 4> ops_;
  std::array<std::array<SectionLabel*, 5>, 4> opSections_{};
  Group matrix_, fmCommon_, crossTable_, freqMode_, safety_;
  SectionLabel *matrixLabel_ = nullptr, *commonLabel_ = nullptr;
  std::array<Caption*, 7> colHead_{};
  std::array<RowTag*, 5> rowTag_{};
  std::array<Rule*, 4> rowRule_{};
  Caption* freqNote_ = nullptr;
  NetworkView net_;
  ZOrderDisplay zDisp_;
  ActionCell crossReset_, excite_, capture_;
  FlowPanel flow_{ctx_, nomenclatureText("sound.flow", nomen::kTitle, "FLUX DU SIGNAL"), juce::String::fromUTF8("actual engine order")};
  juce::String flowText_;
  ModuleBox* safetyBox_ = nullptr;
  RowTag* safetyTag_ = nullptr;
  std::array<std::unique_ptr<Plate>, 3> chains_;
  std::vector<Module> modules_;
  std::array<bool, 3> post_{};  // filtre de chaque chaîne après les destructions (ordre réel du moteur)
  int capturePending_ = 0, ticks_ = 0;
  std::array<EnvRow, 5> env_;
  std::array<std::unique_ptr<TimeEnvelopeEditor>, 5> envEd_;
  std::array<LfoRow, 4> lfo_;
  std::array<std::unique_ptr<LfoScreen>, 4> lfoEd_;
};

}  // namespace

std::unique_ptr<SpaceView> makeSoundDesignView2(UiContext& c) { return std::make_unique<SoundDesignView2>(c); }

}  // namespace sbd::ui
