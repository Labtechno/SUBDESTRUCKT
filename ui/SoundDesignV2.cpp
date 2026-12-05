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
#include <iterator>
#include <memory>
#include <vector>

#include "CurveEditors.h"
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
constexpr int kSecH = 14;                                             // intitulé de section
constexpr int kNavH = 24, kMarginX = 8, kMarginY = 4, kNavGap = 6;    // ligne des pages et marges de la vue
constexpr int kMinW = 1440, kMinH = 818;
constexpr int kFlowRowH = 124;                                        // rangée du SIGNAL FLOW (hauteur validée en G-02)
}  // namespace sg

using Group = std::vector<std::unique_ptr<juce::Component>>;

struct Item {
  ParamId id;
  const char* caption;  // UTF-8 ; nullptr = libellé du registre
};

// zone intérieure d'une plaque, plus serrée que Plate::content() (bandeau 22 px, marges 8 / 6)
juce::Rectangle<int> inner(const Plate& p) { return p.getLocalBounds().withTrimmedTop(tok::sectionHead + 4).reduced(8, 0).withTrimmedBottom(6); }

// Intitulé de section dans une plaque (petit texte, non interactif)
class SectionLabel : public juce::Component {
 public:
  explicit SectionLabel(juce::String t) : text_(std::move(t)) { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    g.setColour(tok::textDim);
    g.setFont(uiFont(tok::fontMicro, true));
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
    g.setColour(colour_);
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
      g.setColour(tok::carbon.brighter(0.08f));
      g.fillRoundedRectangle(r, 3.0f);
    }
    const float x = boxed_ ? 6.0f : 0.0f, y = boxed_ ? 5.0f : (r.getHeight() - 14.0f) / 2.0f;
    g.setColour(accent_);
    g.fillRect(x, y, 3.0f, boxed_ ? 12.0f : 14.0f);
    g.setColour(tok::text);
    g.setFont(uiFont(10.5f, true));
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
    g.setColour(tok::carbon.brighter(0.05f));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(tok::panelEdge);
    g.drawRoundedRectangle(r, 4.0f, 1.0f);
  }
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
        crossLeft_(juce::String::fromUTF8("CROSS  //  direct"), tok::cross),
        crossGrid_(juce::String::fromUTF8("FM \xe2\x86\x92 WT  //  which source modulates what"), tok::cross),
        envPlate_(nomenclatureText("sound.mod.env", nomen::kTitle, "ENVELOPES"), tok::mod),
        lfoPlate_("LFO", tok::mod),
        rndPlate_(nomenclatureText("sound.mod.rnd", nomen::kTitle, juce::String::fromUTF8("RANDOM \xc2\xb7 CHAOS \xc2\xb7 FOLLOW")), tok::mod),
        net_(c),
        zDisp_(c),
        crossReset_(nomenclatureText("sound.cross.reset", nomen::kOut, "Cross Reset"), tok::cross),
        excite_(nomenclatureText("sound.chain.excite", nomen::kOut, "Excitation"), tok::text),
        capture_(nomenclatureText("sound.chain.capture", nomen::kOut, "Capturer gels"), tok::warn) {
    nav_.setTabs({tabName(0), tabName(1), tabName(2), tabName(3)});  // titres validés de la nomenclature (CROSS : nouveau texte)
    nav_.setTitle("SOUND DESIGN pages");  // nom accessible (WS-S09, comme le sélecteur de colonnes de l'ancienne vue)
    // R2-P (étape 5) : une bulle d'aide par onglet (textes validés le 2026-12-05 à 1 h 08)
    nav_.setHelpRefs({"ui.sd.tab.engines", "ui.sd.tab.cross", "ui.sd.tab.process", "ui.sd.tab.modulation", "ui.sd.tab.matrix"});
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

  int numTabs() const override { return ctx_.matrixPage ? 5 : 4; }
  // MM-4 : MODULATION a un second contexte, options des LFO montrées (exploration des commandes, UI04-COV / AX-01)
  int numSubContexts(int tab) const override { return tab == 3 ? 2 : 1; }
  juce::String subContextName(int tab, int sub) const override { return tab == 3 && sub == 1 ? juce::String("OPTIONS") : juce::String(); }
  void showSubContext(int tab, int sub) override {
    if (tab != 3) return;
    for (int k = 0; k < 4; ++k) setLfoOptions(k, sub == 1);
  }
  juce::String tabName(int k) const override {
    switch (juce::jlimit(0, numTabs() - 1, k)) {
      case 0: return nomenclatureText("sound.tab.engines", nomen::kTitle, "ENGINES");
      case 1: return "CROSS";  // page nouvelle (R2-M), texte à valider (M-NOUVEAUX-TEXTES.csv)
      case 2: return nomenclatureText("sound.tab.process", nomen::kTitle, "PROCESS");
      case 3: return nomenclatureText("sound.tab.mod", nomen::kTitle, "MODULATION");
      default: return "MATRIX";  // R2-O (O-2), page nouvelle : texte à valider avant la mise en service
    }
  }
  void showTab(int k) override {
    syncTabs();
    const int t = juce::jlimit(0, numTabs() - 1, k);
    if (t != tab_) cancelGestures();  // ENV-11 : page masquée = geste refermé
    tab_ = t;
    nav_.setCurrent(tab_);
    for (int i = 0; i < 4; ++i) pages_[static_cast<size_t>(i)].setVisible(i == tab_);
    if (matrixPage_ != nullptr) matrixPage_->setVisible(tab_ == 4);
    resized();
    if (tab_ == 4 && matrixPage_ != nullptr) matrixPage_->refresh();
  }
  // R2-O (O-2) : onglets suivis de l'interrupteur de la page MATRIX (éteint : quatre onglets, comme avant le lot)
  void syncTabs() {
    if (navTabs_ == numTabs()) return;
    navTabs_ = numTabs();
    if (navTabs_ == 5 && matrixPage_ == nullptr) {  // R2-O (O-2) : page créée à l'allumage seulement (aucun coût éteinte)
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
    for (int k = 0; k < 4; ++k) {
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
        page = k;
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
    if (full(pw)) return kMinH;
    auto* self = const_cast<SoundDesignView2*>(this);  // mise en page de mesure (mêmes règles que resized)
    const juce::Rectangle<int> page(0, 0, pw, 1 << 20);  // coordonnées de la page, comme resized
    const int h = tab_ == 0 ? self->stackEngines(page)
                  : tab_ == 1 ? self->stackCross(page)
                  : tab_ == 2 ? self->stackProcess(page)
                  : tab_ == 3 ? self->stackModulation(page)
                  : matrixPage_ != nullptr    ? matrixPage_->stackedHeight(pw)  // R2-O (O-2) : tableau entier, puis réseau
                                              : self->stackModulation(page);
    return 2 * kMarginY + kNavH + kNavGap + h;
  }
  static constexpr int kFullPageW = 1424;  // largeur de page des maquettes (vue de 1440 px)
  static bool full(int pageW) { return pageW >= kFullPageW; }
  void cancelGestures() override {
    for (auto& e : envEd_) e->closeGesture();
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
        if (tab_ == 2 && ctx_.relayout) ctx_.relayout();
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
    if (tab_ == 4 && matrixPage_ != nullptr) matrixPage_->refresh();
    for (auto* g : grips_) g->syncVisible();  // R2-O (O-1c) : interrupteur du lot
    if (links_ != nullptr) links_->refresh();  // R2-O (O-1e)
    for (auto& m : modules_)                   // poignée Y2 : seulement pour un DESTRUCT en Y2
      if (m.grip != nullptr) {
        const bool v = ctx_.modRings && m.shownType == kDstY2;
        if (m.grip->isVisible() != v) m.grip->setVisible(v);
      }
    if (++ticks_ % 6 == 0) refreshState();  // cadence lente : état changé hors de l'hôte (préréglage, Undo, automation)
    if (tab_ == 0) {  // réseau (profondeurs effectives, mode OFF) et ordre Z : repeints seulement s'ils changent
      net_.refresh();
      zDisp_.refresh();
    }
    if (tab_ == 2) flow_.tick();
    if (tab_ == 3) {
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
      layoutEngines(pages_[0].getLocalBounds());
      layoutCross(pages_[1].getLocalBounds());
      layoutProcess(pages_[2].getLocalBounds());
      layoutModulation(pages_[3].getLocalBounds());
    } else {
      const juce::Rectangle<int> page(0, 0, r.getWidth(), 1 << 20);
      stackEngines(page);
      stackCross(page);
      stackProcess(page);
      stackModulation(page);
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
    std::vector<ModGrip*> grips;  // R2-O (O-1c) : poignées des sources de la section (aléatoires, chaos, suiveurs)
  };
  void buildEngines() {
    auto& pg = pages_[0];
    pg.addAndMakeVisible(wtPlate_);
    pg.addAndMakeVisible(fmPlate_);
    using P = ParamId;
    const auto sec = [this](const char* t, std::initializer_list<Item> items) {
      Section s;
      s.label = &own<SectionLabel>(wtPlate_, juce::String::fromUTF8(t));
      fill(wtPlate_, s.items, tok::wt, items);
      wtSecs_.push_back(std::move(s));
    };
    sec("Position and level", {{P::WtX, "X"}, {P::WtY, "Y"}, {P::WtZ, "Z"}, {P::WtLevel, "LVL"}});
    sec("Pitch and playback", {{P::WtCoarse, "COARSE"}, {P::WtFine, "FINE"}, {P::WtInterp, "INTERP"}, {P::WtRender, "RENDER"}});
    sec("Bounds and morphing", {{P::WtXBound, "X BOUND"}, {P::WtYBound, "Y BOUND"}, {P::WtXMorph, "X MORPH"}, {P::WtYMorph, "Y MORPH"}});
    sec("Phase and sync", {{P::WtPhaseMode, "PH MODE"}, {P::WtPhase, "PHASE"}, {P::WtSync, "SYNC"}, {P::WtSyncSrc, "SRC"}});
    sec("Character and Z", {{P::WtChar, "CHAR"}, {P::WtCharMode, "PROFILE"}, {P::WtZOrder, "ORDER"}, {P::WtZFund, "KEEP F0"}, {P::WtZGain, "GAIN CMP"}});
    sec("ZA transform", {{P::WtZAType, "TYPE"}, {P::WtZADepth, "DEPTH"}, {P::WtZACurve, "CURVE"}, {P::WtZAShape, "SHAPE"}});
    sec("ZB transform", {{P::WtZBType, "TYPE"}, {P::WtZBDepth, "DEPTH"}, {P::WtZBCurve, "CURVE"}, {P::WtZBShape, "SHAPE"}});
    for (const auto& id : FactoryBanks::ids()) bankIds_.push_back(id), bank_.addItem(FactoryBanks::displayName(id), static_cast<int>(bankIds_.size()));
    bank_.setTitle("Wavetable bank");
    bank_.setTooltip(juce::String::fromUTF8("Active bank (immutable; editing: Engineering \xe2\x80\xba Bank Laboratory)"));
    help::tag(bank_, "ui.sd.bank", help::Gest::BankList);  // R2-P : nom de la banque affiché, la bulle dit ce que c'est
    bank_.onChange = [this] {
      const int k = bank_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(bankIds_.size()) && bankIds_[static_cast<size_t>(k)] != ctx_.proc.currentBank()) ctx_.proc.setBank(bankIds_[static_cast<size_t>(k)]);
    };
    wtPlate_.addAndMakeVisible(bank_);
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
      opTag_[static_cast<size_t>(n)] = &own<RowTag>(fmPlate_, "OP" + juce::String(n + 1), tok::fm, true);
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
    matrixLabel_ = &own<SectionLabel>(fmPlate_, juce::String::fromUTF8("Matrix (source \xe2\x86\x92 destination)"));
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
    fmPlate_.addAndMakeVisible(zDisp_);
    fmPlate_.addAndMakeVisible(net_);
  }
  void layoutEngines(juce::Rectangle<int> r) {
    using namespace sg;
    // WAVETABLE : quatre colonnes au pas de 80 à 1440 (maquette), un peu plus aérées sur un grand écran
    const int wtPx = std::clamp(80 + (r.getWidth() - 1424) / 16, 80, 96);
    wtPlate_.setBounds(r.removeFromLeft(3 * wtPx + kCellW + 20));
    r.removeFromLeft(8);
    fmPlate_.setBounds(r);
    {
      auto c = inner(wtPlate_);
      bank_.setBounds(c.removeFromTop(24));
      c.removeFromTop(6);
      int nRows = 0;
      for (const auto& s : wtSecs_) nRows += rows(s.items, 4);
      const int secs = static_cast<int>(wtSecs_.size());
      const int py = std::clamp((c.getHeight() - secs * kSecH) / std::max(1, nRows), kCellH, 92);
      int y = c.getY();
      for (auto& s : wtSecs_) {
        s.label->setBounds(c.getX() + 2, y, c.getWidth() - 2, kSecH);
        y += kSecH;
        grid(s.items, c.getX() + 2, y, 4, wtPx, py);
        y += rows(s.items, 4) * py;
      }
    }
    {
      auto c = inner(fmPlate_);
      topo_.setBounds(c.getX(), c.getY(), std::min(420, c.getWidth()), 24);
      // 16 colonnes (4 opérateurs de 3, matrice de 4) : écarts répartis 1 (dans un groupe) / 3 (entre opérateurs) /
      // 4 (avant la matrice), comme la maquette à 1440
      const int slack = std::max(0, c.getWidth() - 16 * kCellW);
      const int u = slack / 24;
      const int gi = std::min(u, 18), gop = 3 * u, gm = slack - 11 * gi - 3 * gop >= 4 * u ? 4 * u : std::max(0, slack - 11 * gi - 3 * gop);
      const int opW = 3 * kCellW + 2 * gi, px = kCellW + gi;
      const int ty = c.getY() + 34, gy = ty + 30;
      for (int n = 0; n < 4; ++n) {
        const int x = c.getX() + n * (opW + gop);
        opTag_[static_cast<size_t>(n)]->setBounds(x, ty, opW, 22);
        grid(ops_[static_cast<size_t>(n)], x, gy, 3, px, 78);
      }
      const int mx = c.getX() + 4 * opW + 3 * gop + gm;
      matrixLabel_->setBounds(mx, ty, c.getRight() - mx, kSecH);
      grid(matrix_, mx, ty + kSecH + 6, 4, px, 78);
      const int cy = ty + kSecH + 6 + 4 * 78 + 4;
      commonLabel_->setBounds(mx, cy, c.getRight() - mx, kSecH);
      grid(fmCommon_, mx, cy + kSecH + 4, 4, px, 78);
      const int ny = gy + 6 * 78 + 6, nh = std::max(0, c.getBottom() - ny), zw = std::min(340, (4 * opW + 3 * gop) * 2 / 5);
      zDisp_.setBounds(c.getX(), ny, zw, nh);
      net_.setBounds(c.getX() + zw + 8, ny, 4 * opW + 3 * gop - zw - 8, nh);
    }
  }

  // ------------------------------------------------------------------ CROSS
  void buildCross() {
    auto& pg = pages_[1];
    pg.addAndMakeVisible(crossLeft_);
    pg.addAndMakeVisible(crossGrid_);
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
    for (int c = 0; c < 7; ++c) colHead_[static_cast<size_t>(c)] = &own<Caption>(crossGrid_, dstHead[c], 10.0f, true, tok::text, juce::Justification::centred);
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
    using namespace sg;
    const int lpx = 78;
    crossLeft_.setBounds(r.removeFromLeft(3 * lpx + kCellW + 20 + 20));
    r.removeFromLeft(8);
    crossGrid_.setBounds(r);
    {
      auto c = inner(crossLeft_);
      crossReset_.setBounds(c.removeFromTop(26));
      c.removeFromTop(10);
      int y = c.getY();
      for (auto& s : crossSecs_) {
        s.label->setBounds(c.getX() + 2, y, c.getWidth() - 2, kSecH);
        y += kSecH + 2;
        grid(s.items, c.getX(), y, 4, lpx, 82);
        y += rows(s.items, 4) * 82 + 6;
      }
    }
    layoutCrossGrid();
  }
  void layoutCrossGrid() {
    using namespace sg;
    {
      auto c = inner(crossGrid_);
      const int tagW = 76, cw = std::max(kCellW + 4, (c.getWidth() - tagW - 8) / 7);
      const int headH = 30, rh = std::clamp((c.getHeight() - headH - 96) / 5, kCellH + 12, 120);
      const int x0 = c.getX() + tagW + 8;
      for (int k = 0; k < 7; ++k) colHead_[static_cast<size_t>(k)]->setBounds(x0 + k * cw, c.getY(), kCellW, headH - 8);
      for (int rr = 0; rr < 5; ++rr) {
        const int y = c.getY() + headH + rr * rh;
        rowTag_[static_cast<size_t>(rr)]->setBounds(c.getX(), y, tagW, rh - 14);
        if (rr < 4) rowRule_[static_cast<size_t>(rr)]->setBounds(c.getX(), y + rh - 8, c.getWidth(), 3);
        for (int k = 0; k < 7; ++k) crossTable_[static_cast<size_t>(rr * 7 + k)]->setBounds(x0 + k * cw, y + (rh - 14 - kCellH) / 2, kCellW, kCellH);
      }
      const int fy = c.getY() + headH + 5 * rh + 4;
      freqMode_[0]->setBounds(x0 + cw, fy, kCellW, kCellH);
      freqNote_->setBounds(x0 + cw + kCellW + 16, fy + 24, 260, 26);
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
  static constexpr int kHeadH = 26, kBoxPad = 4, kModGap = 4;
  // OUTPUT SAFETY : boîte de module (étiquette + deux cellules) placée après GLOBAL CHAIN, dernier étage du moteur
  // (WS-S03 : « GLOBAL CHAIN après, puis OUTPUT SAFETY ») ; actions EXCITE et CAPTURE à côté
  static constexpr int kSideW = 2 * sg::kCellW + 4 + 16;              // 148 px
  static constexpr int kSafetyH = kHeadH + sg::kCellH + kBoxPad;       // 104 px
  void layoutSafety(juce::Rectangle<int> r) {
    using namespace sg;
    safetyBox_->setBounds(r);
    safetyTag_->setBounds(r.getX() + 8, r.getY() + 4, r.getWidth() - 16, 18);
    grid(safety_, r.getX() + 8, r.getY() + kHeadH, 2, kCellW + 4, kCellH);
  }
  void layoutProcess(juce::Rectangle<int> r) {
    using namespace sg;
    flow_.setBounds(r.removeFromTop(kFlowRowH));  // SIGNAL FLOW sur toute la largeur (maquette PROCESS n° 1)
    r.removeFromTop(8);
    // colonne de droite, après GLOBAL CHAIN : OUTPUT SAFETY à la hauteur des premiers modules, puis les actions
    auto side = r.removeFromRight(kSideW);
    r.removeFromRight(8);
    side.removeFromTop(tok::sectionHead + 4);
    layoutSafety(side.removeFromTop(kSafetyH));
    side.removeFromTop(16);
    excite_.setBounds(side.removeFromTop(36));
    side.removeFromTop(8);
    capture_.setBounds(side.removeFromTop(36));
    const int pw = (r.getWidth() - 16) / 3;
    for (int k = 0; k < 3; ++k) chains_[static_cast<size_t>(k)]->setBounds(r.getX() + k * (pw + 8), r.getY(), pw, r.getHeight());
    for (int ch = 0; ch < 3; ++ch) layoutChain(ch);
  }
  static int chainCols(int innerW) { return std::max(1, (innerW - 4) / sg::kCellW); }
  // hauteur d'une chaîne au pas de 78 pour une largeur intérieure donnée (pile)
  int chainHeight(int ch, int innerW) const {
    const int cols = chainCols(innerW);
    int h = 0;
    for (int k = 0; k < 3; ++k) h += kHeadH + rows(modules_[static_cast<size_t>(ch * 3 + k)].params, cols) * 78 + kBoxPad + (k < 2 ? kModGap : 0);
    return tok::sectionHead + 4 + h + 6;
  }
  void layoutChain(int ch) {
    using namespace sg;
    {
      auto c = inner(*chains_[static_cast<size_t>(ch)]);
      // sept colonnes jointives à 1440 (maquette : pas de 64), davantage sur un grand écran
      const int cols = std::max(1, (c.getWidth() - 4) / kCellW);
      const int px = cols > 1 ? std::min(kCellW + 12, (c.getWidth() - 4 - kCellW) / (cols - 1)) : kCellW;
      // pas vertical : 78 si la chaîne tient, resserré jusqu'à 74 (cellules jointives) sinon
      int nRows = 0, nMods = 0;
      for (const auto& m : modules_)
        if (m.chain == ch) nRows += rows(m.params, cols), ++nMods;
      const int fixed = nMods * (kHeadH + kBoxPad) + (nMods - 1) * kModGap;
      const int py = nRows > 0 ? std::clamp((c.getHeight() - fixed) / nRows, kCellH, 78) : 78;
      int y = c.getY();
      const bool post = post_[static_cast<size_t>(ch)];
      for (const int k : post ? std::array<int, 3>{1, 2, 0} : std::array<int, 3>{0, 1, 2}) {
        auto& m = modules_[static_cast<size_t>(ch * 3 + k)];
        const int h = kHeadH + rows(m.params, cols) * py + kBoxPad;
        m.box->setBounds(c.getX(), y, c.getWidth(), h);
        m.tag->setBounds(c.getX() + 8, y + 4, 100, 18);
        // place d'ARM réservée même sans ARM : le sélecteur de type ne bouge pas quand le type change (SD-TYPE-K)
        const int armW = NeuralCell::r1WidthFor("ARM", true);
        const int typeW = std::min(200, c.getWidth() - 108 - armW - 16);
        m.type->setBounds(c.getX() + 108, y + 1, typeW, 24);
        if (m.arm != nullptr) m.arm->setBounds(c.getRight() - armW - 6, y + 2, armW, 22);
        if (m.grip != nullptr) m.grip->setBounds(c.getX() + 108 + typeW + 8, y + 2, 58, 20);
        grid(m.params, c.getX() + 2, y + kHeadH, cols, px, py);
        y += h + kModGap;
      }
    }
  }

  // ------------------------------------------------------------------ MODULATION
  struct EnvRow {
    RowTag* tag = nullptr;
    Rule* rule = nullptr;
    ModGrip* grip = nullptr;  // R2-O (O-1c) : poignée de la source
    Group knobs, choices;
  };
  struct LfoRow {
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
      row.tag = &own<RowTag>(envPlate_, envNames[e], tok::mod, false);
      row.grip = &own<ModGrip>(envPlate_, ctx_, static_cast<ModSource>(static_cast<int>(ModSource::EnvAmp) + e));
      row.grip->setVisible(ctx_.modRings);
      grips_.push_back(row.grip);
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
      row.tag = &own<RowTag>(lfoPlate_, "LFO" + juce::String(k + 1), tok::mod, false);
      row.grip = &own<ModGrip>(lfoPlate_, ctx_, static_cast<ModSource>(static_cast<int>(ModSource::Lfo1) + k));
      row.grip->setVisible(ctx_.modRings);
      grips_.push_back(row.grip);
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
      s.label = &own<SectionLabel>(rndPlate_, juce::String::fromUTF8(t));
      fill(rndPlate_, s.items, tok::mod, items);
      for (const auto src : srcs) {
        s.grips.push_back(&own<ModGrip>(rndPlate_, ctx_, src, true));
        s.grips.back()->setVisible(ctx_.modRings);
        grips_.push_back(s.grips.back());
      }
      rndSecs_.push_back(std::move(s));
    };
    using MS = ModSource;
    rsec("Random", {{P::RndHoldRate, "S&H RATE"}, {P::RndSmoothRate, "SMOOTH"}}, {MS::RandomHold, MS::RandomSmooth});
    rsec("Chaos", {{P::ChaosRate, "RATE"}}, {MS::Chaos});
    rsec("Follower 1", {{P::Fol1Attack, "ATK"}, {P::Fol1Release, "REL"}}, {MS::Follower1});
    rsec("Follower 2", {{P::Fol2Attack, "ATK"}, {P::Fol2Release, "REL"}}, {MS::Follower2});
    rsec("Follower 3", {{P::Fol3Attack, "ATK"}, {P::Fol3Release, "REL"}}, {MS::Follower3});
  }
  void layoutModulation(juce::Rectangle<int> r) {
    rndPlate_.setBounds(r.removeFromBottom(144));
    r.removeFromBottom(8);
    lfoPlate_.setBounds(r.removeFromRight(420 + std::max(0, (r.getWidth() - 1424) / 4)));
    r.removeFromRight(8);
    envPlate_.setBounds(r);
    layoutEnvPlate();
    layoutLfoPlate();
    layoutRndPlate();
  }
  // enveloppes : une ligne par enveloppe (éditeur puis réglages) si la largeur le permet ; sinon l'éditeur sur toute la
  // largeur et les réglages en dessous, en flux
  static constexpr int kEnvLineW = 180 + 12 + 7 * sg::kCellW + 12 + 4 * (sg::kCellW + 2);  // 916
  static int envCellsPerLine(int innerW) { return std::max(1, (innerW + 2) / (sg::kCellW + 2)); }
  static int envRowHNarrow(int innerW) { return 22 + 88 + ((11 + envCellsPerLine(innerW) - 1) / envCellsPerLine(innerW)) * 78 + 10; }
  static int envPlateHeight(int innerW) { return tok::sectionHead + 4 + 5 * (innerW >= kEnvLineW ? 119 : envRowHNarrow(innerW)) + 6; }
  void layoutEnvPlate() {
    using namespace sg;
    auto c = inner(envPlate_);
    const bool line = c.getWidth() >= kEnvLineW;
    const int rh = line ? c.getHeight() / 5 : envRowHNarrow(c.getWidth());
    const int kp = kCellW, cp = kCellW + 2;  // pas des boutons et des sélecteurs
    const int edW = line ? std::clamp(c.getWidth() - 7 * kp - 4 * cp - 24, 180, 360) : c.getWidth();
    for (int e = 0; e < 5; ++e) {
      auto& row = env_[static_cast<size_t>(e)];
      const int y = c.getY() + e * rh;
      if (row.rule != nullptr) row.rule->setBounds(c.getX(), y - 3, c.getWidth(), 3);
      row.tag->setBounds(c.getX(), y + 2, 80, 18);
      row.grip->setBounds(c.getX() + 84, y + 1, 58, 20);
      if (line) {
        envEd_[static_cast<size_t>(e)]->setBounds(c.getX(), y + 22, edW, rh - 26);
        const int ky = y + 22 + (rh - 26 - kCellH) / 2;
        int x = c.getX() + edW + 12;
        for (auto& k : row.knobs) k->setBounds(x, ky, kCellW, kCellH), x += kp;
        x = c.getX() + edW + 12 + 7 * kp + 12;
        for (size_t k = 0; k < row.choices.size(); ++k) {
          const size_t slot = (e == 0 && k == 2) ? 3 : k;  // AMP n'a pas de LOOP : SYNC reste dans sa colonne
          row.choices[k]->setBounds(x + static_cast<int>(slot) * cp, ky, kCellW, kCellH);
        }
      } else {  // pile : éditeur sur la largeur, puis les onze réglages en flux
        envEd_[static_cast<size_t>(e)]->setBounds(c.getX(), y + 22, edW, 84);
        const int per = envCellsPerLine(c.getWidth());
        int i = 0;
        for (auto* g : {&row.knobs, &row.choices})
          for (auto& k : *g) {
            k->setBounds(c.getX() + (i % per) * cp, y + 22 + 88 + (i / per) * 78, kCellW, kCellH);
            ++i;
          }
      }
    }
  }
  void layoutLfoPlate() {
    using namespace sg;
    auto c = inner(lfoPlate_);
    if (links_ != nullptr) links_->setBounds(lfoPlate_.getWidth() - tok::pad - 120, tok::pad, 120, tok::sectionHead - 4);
    const int rh = c.getHeight() / 4;
    const int edW = std::clamp(c.getWidth() - 3 * 68 - 12, 160, 300);
    for (int k = 0; k < 4; ++k) {
      auto& row = lfo_[static_cast<size_t>(k)];
      const int y = c.getY() + k * rh;
      if (row.rule != nullptr) row.rule->setBounds(c.getX(), y - 3, c.getWidth(), 3);
      row.tag->setBounds(c.getX(), y + 2, 80, 18);
      row.grip->setBounds(c.getX() + 84, y + 1, 58, 20);
      // MM-4 : bouton OPTIONS sous l'aperçu (la ligne de titre n'a que ~45 px libres) ; hauteur 24 (cellule R1) : l'aperçu
      // perd 28 px de hauteur
      lfoEd_[static_cast<size_t>(k)]->setBounds(c.getX(), y + 22, edW, rh - 26 - 28);
      if (row.optBtn != nullptr) row.optBtn->setBounds(c.getX(), y + rh - 30, edW, 24);
      grid(row.knobs, c.getX() + edW + 12, y + 2, 3, 68, std::max(kCellH, (rh - 4) / 2));
      grid(row.opts, c.getX() + edW + 12, y + 2, 3, 68, std::max(kCellH, (rh - 4) / 2));  // MM-4 : mêmes places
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
    Flow f(c.getX() + 4, c.getY() + 4, c.getWidth() - 4, 26);
    for (auto& sct : rndSecs_) {
      const int w = std::max(static_cast<int>(sct.items.size()) * 68 - 4, 90);
      const auto b = f.place(w, kSecH + 10 + kCellH);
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
  int stackEngines(juce::Rectangle<int> r) {
    using namespace sg;
    const int W = r.getWidth(), x0 = r.getX();
    int y = r.getY();
    {  // WAVETABLE : sections côte à côte (quatre colonnes au pas de 80), banque en tête
      const int innerW = W - 16, secW = 3 * 80 + kCellW;
      Flow f(0, 0, innerW, 16);
      std::vector<juce::Rectangle<int>> pos;
      for (const auto& sct : wtSecs_) pos.push_back(f.place(secW, kSecH + rows(sct.items, 4) * 76));
      const int h = tok::sectionHead + 4 + 30 + f.bottom() + 6;
      wtPlate_.setBounds(x0, y, W, h);
      auto c = inner(wtPlate_);
      bank_.setBounds(c.getX(), c.getY(), std::min(c.getWidth(), 420), 24);
      for (size_t k = 0; k < wtSecs_.size(); ++k) {
        const auto p = pos[k].translated(c.getX(), c.getY() + 30);
        wtSecs_[k].label->setBounds(p.getX() + 2, p.getY(), p.getWidth() - 2, kSecH);
        grid(wtSecs_[k].items, p.getX() + 2, p.getY() + kSecH, 4, 80, 76);
      }
      y += h + 8;
    }
    {  // FM / PM : opérateurs et matrice en flux, puis ordre Z et réseau
      const int innerW = W - 16, px = kCellW + 2, opW = 2 * px + kCellW, matW = 3 * px + kCellW;
      const int opH = 30 + 6 * 78, matH = kSecH + 6 + 4 * 78 + 4 + kSecH + 4 + 78, zh = 220;
      Flow f(0, 0, innerW, 12);
      std::array<juce::Rectangle<int>, 4> opPos;
      for (auto& o : opPos) o = f.place(opW, opH);
      const auto matPos = f.place(matW, matH);
      const int zy = f.bottom() + 8;
      const int h = tok::sectionHead + 4 + 34 + zy + zh + 6;
      fmPlate_.setBounds(x0, y, W, h);
      auto c = inner(fmPlate_);
      topo_.setBounds(c.getX(), c.getY(), std::min(420, c.getWidth()), 24);
      const int oy = c.getY() + 34;
      for (size_t n = 0; n < 4; ++n) {
        const auto p = opPos[n].translated(c.getX(), oy);
        opTag_[n]->setBounds(p.getX(), p.getY(), opW, 22);
        grid(ops_[n], p.getX(), p.getY() + 30, 3, px, 78);
      }
      const auto mp = matPos.translated(c.getX(), oy);
      matrixLabel_->setBounds(mp.getX(), mp.getY(), mp.getWidth(), kSecH);
      grid(matrix_, mp.getX(), mp.getY() + kSecH + 6, 4, px, 78);
      const int cy = mp.getY() + kSecH + 6 + 4 * 78 + 4;
      commonLabel_->setBounds(mp.getX(), cy, mp.getWidth(), kSecH);
      grid(fmCommon_, mp.getX(), cy + kSecH + 4, 4, px, 78);
      const int zw = std::min(340, c.getWidth() * 2 / 5);
      zDisp_.setBounds(c.getX(), oy + zy, zw, zh);
      net_.setBounds(c.getX() + zw + 8, oy + zy, c.getWidth() - zw - 8, zh);
      y += h;
    }
    return y - r.getY();
  }
  int stackCross(juce::Rectangle<int> r) {
    using namespace sg;
    const int W = r.getWidth(), x0 = r.getX();
    int y = r.getY();
    const int lpx = 78, secW = 3 * lpx + kCellW;
    {  // direct, WT -> opérateurs, bus, CROSS AUDIO : sections côte à côte
      Flow f(0, 0, W - 16, 16);
      std::vector<juce::Rectangle<int>> pos;
      for (const auto& sct : crossSecs_) pos.push_back(f.place(secW, kSecH + 2 + rows(sct.items, 4) * 82));
      const int h = tok::sectionHead + 4 + 36 + f.bottom() + 6;
      crossLeft_.setBounds(x0, y, W, h);
      auto c = inner(crossLeft_);
      crossReset_.setBounds(c.getX(), c.getY(), std::min(c.getWidth(), 340), 26);
      for (size_t k = 0; k < crossSecs_.size(); ++k) {
        const auto p = pos[k].translated(c.getX(), c.getY() + 36);
        crossSecs_[k].label->setBounds(p.getX() + 2, p.getY(), p.getWidth() - 2, kSecH);
        grid(crossSecs_[k].items, p.getX(), p.getY() + kSecH + 2, 4, lpx, 82);
      }
      y += h + 8;
    }
    const int h = tok::sectionHead + 4 + 30 + 5 * 108 + 96 + 6;
    crossGrid_.setBounds(x0, y, W, h);
    layoutCrossGrid();
    y += h;
    return y - r.getY();
  }
  int stackProcess(juce::Rectangle<int> r) {
    using namespace sg;
    const int W = r.getWidth(), x0 = r.getX();
    int y = r.getY();
    flow_.setBounds(x0, y, W, kFlowRowH);
    y += kFlowRowH + 8;
    for (int ch = 0; ch < 3; ++ch) {
      const int h = chainHeight(ch, W - 16);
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
    const int W = r.getWidth(), x0 = r.getX();
    int y = r.getY();
    const int envH = envPlateHeight(W - 16);
    envPlate_.setBounds(x0, y, W, envH);
    layoutEnvPlate();
    y += envH + 8;
    const int lfoH = tok::sectionHead + 4 + 4 * 148 + 6;
    lfoPlate_.setBounds(x0, y, W, lfoH);
    layoutLfoPlate();
    y += lfoH + 8;
    const int rndH = tok::sectionHead + 4 + 4 + rndContentHeight(W - 20) + 6;
    rndPlate_.setBounds(x0, y, W, std::max(144, rndH));
    layoutRndPlate();
    y += std::max(144, rndH);
    return y - r.getY();
  }

  // ------------------------------------------------------------------ état
  TabStrip nav_;
  std::array<juce::Component, 4> pages_;
  int tab_ = 0;
  int navTabs_ = 4;                          // R2-O (O-2) : onglets montrés (cinq avec l'interrupteur de la page MATRIX)
  std::unique_ptr<MatrixPage> matrixPage_;   // R2-O (O-2) : page MATRIX (cinquième onglet)
  std::unique_ptr<LocatorFlash> flash_;      // R2-O (O-2d) : cadre de repérage
  std::vector<std::unique_ptr<juce::Component>> deco_;  // intitulés, filets, fonds (non interactifs)
  Plate wtPlate_, fmPlate_, crossLeft_, crossGrid_, envPlate_, lfoPlate_, rndPlate_;
  std::vector<Section> wtSecs_, crossSecs_, rndSecs_;
  std::vector<ModGrip*> grips_;  // R2-O (O-1c) : toutes les poignées de la vue (visibles avec l'interrupteur du lot)
  std::unique_ptr<ModLinksCounter> links_;  // R2-O (O-1e) : « Links n / 64 », en-tête de la plaque LFO
  juce::ComboBox bank_;
  ListOnlyComboBox topo_;  // R2-P : flèches sans effet (décision du 2026-12-05)
  std::vector<std::string> bankIds_;
  std::array<RowTag*, 4> opTag_{};
  std::array<Group, 4> ops_;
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
