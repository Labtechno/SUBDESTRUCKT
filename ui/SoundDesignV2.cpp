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

#include "RouteLever.h"
#include "CurveEditors.h"
#include "ui/day/DayStyle.h"
#include "FlowPanel.h"
#include "FmInteractionPanel.h"
#include "ModEditors.h"
#include "FlowReader.h"
#include "Monitors.h"
#include "Views.h"
#include "core/RandomContext.h"
#include "core/Topology.h"
#include "core/WtAssets.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "ui/MatrixPage.h"
#include "ui/MicroChoice.h"
#include "ui/r2/Labels.h"
#include "ui/r2/R2Style.h"
#include "ui/ZOrderDisplay.h"
#include "ui/DisplayPrefs.h"
#include "ui/PerfScreens.h"
#include "ui/FocusVisible.h"
#include "dsp/ZSpectral.h"
#include "dsp/Fft.h"
#include <cstring>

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

#include "ui/u1/Displays.inc"
#include "ui/u1/Components.inc"
#include "ui/u1/Wavetable.inc"
#include "ui/u1/Fm.inc"
#include "ui/u1/Cross.inc"
#include "ui/u1/Process.inc"
#include "ui/u1/Modulation.inc"

class SoundDesignView2 : public SpaceView {
 public:
  explicit SoundDesignView2(UiContext& c)
      : SpaceView(c),
        nav_(tok::cross) {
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
  int numSubContexts(int tab) const override { return tab == 0 ? 3 : tab == 1 ? 18 : tab == 2 ? 37 : tab == 3 ? 10 : tab == 4 ? 15 : tab == 5 ? 2 : 1; }
  juce::String subContextName(int tab, int sub) const override {
    if (tab == 5) return sub == 1 ? "CURVE" : "OVER TIME";
    if (tab == 3) return process_.title(sub);
    if (tab == 2) return cross_.title(sub);
    if (tab == 0) return wavetable_.title(sub);
    if (tab == 1 && sub>=16) return fm_.title(sub-15);
    if (tab == 1) return "OP" + juce::String(sub / 4 + 1) + juce::String::fromUTF8(" → OP") + juce::String(sub % 4 + 1);
    return tab == 4 ? modulation_.title(sub) : juce::String();
  }
  void showSubContext(int tab, int sub) override {
    if (tab == 5 && matrixPage_) return matrixPage_->showEffect(sub);
    if (tab == 3) return process_.show(sub);
    if (tab == 2) return cross_.show(sub);
    if (tab == 0) return wavetable_.select(sub);
    if (tab == 1) {
      if (sub>=16) return fm_.select(sub-15);
      fm_.select(0);
      const int s = juce::jlimit(0, 15, sub);
      fm_.network.selectSlot(routeSlot(s / 4 + 1, s % 4 + 1));
      return;
    }
    if (tab == 4) modulation_.show(sub);
  }
  juce::String tabName(int k) const override {
    switch (juce::jlimit(0, numTabs() - 1, k)) {
      case 0:
        return nomenclatureText("sound.tab.wavetable", nomen::kTitle, "WAVETABLE");
      case 1:
        return nomenclatureText("sound.tab.fm", nomen::kTitle, "FM");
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
    if (t != 0) wavetable_.close();
    if (t != 2) cross_.close();
    if (t != 3) process_.close();
    if (t != 4) modulation_.close();
    if (t != 1) fm_.close();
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
    if (auto* c = const_cast<modpage::Page&>(modulation_).control(id)) {page=4;return c;}
    if (auto* c = process_.control(id)) { page = 3; return c; }
    if (auto* c = cross_.control(id)) { page = 2; return c; }
    if (auto* c = fm_.control(id)) { page = 1; return c; }
    if (auto* c = wavetable_.control(id)) { page = 0; return c; }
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
    for (int s = 0; s < kMaxRoutes; ++s)
      if (routeSlotInfo(s).kind == RouteKind::Internal && routeSlotInfo(s).depthParam == id)
        return juce::String::fromUTF8("FM › CONNEXION › ") + paramSpec(id).name;
    int k = -1;
    if (findControl(id, k) == nullptr) return {};
    return tabName(k) + juce::String::fromUTF8(" \xe2\x80\xba ") + paramSpec(id).name;
  }
  // R2-O (O-2d, MX-NAV-01) : ouvre la page de la commande, la fait défiler dans la vue et la signale ; faux si aucune
  // commande visible ne montre ce paramètre
  bool revealParam(ParamId id) {
    if (fm_.network.selectDepth(id)) fm_.select(0);  // toutes les connexions restent accessibles, même si leur commande est masquée
    int k = -1;
    if (findControl(id, k) == nullptr) return false;
    if (ctx_.navigate) ctx_.navigate(1, k);
    else showTab(k);
    if (k == 2) cross_.reveal(id);
    if (k == 3) process_.reveal(id);
    if (k == 4) modulation_.control(id,true);
    if (k == 1) fm_.select(fm_.pageFor(id));
    if (k == 0) wavetable_.select(wavetable_.pageFor(id));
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
      h = crosspage::Page::required(pw)-1;
    else if (tab_ == 3)
      h = processpage::Page::required(pw);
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
    wavetable_.finish();
    modulation_.finish();
    if(matrixPage_)matrixPage_->closeGestures();
    fm_.finish();
    cross_.finish();
    process_.finish();
  }

  void refreshState() override {
    const auto pv = ctx_.proc.parameters().values();
    wavetable_.syncBank();
    process_.refreshState();
    if (tab_ == 2) cross_.refresh();
    if (tab_ == 1) fm_.refresh();
    if (tab_ == 0) wavetable_.refresh();
  }
  // G-03a (TEL-04) : collecte des captures demandées, éditeur affiché ou masqué
  void background() override {
    wavetable_.background();
    fm_.background();
    cross_.background();
    process_.background();
  }
  void tick() override {
    syncTabs();                                // R2-O (O-2) : interrupteur de la page MATRIX
    if (tab_ == 5 && matrixPage_ != nullptr) matrixPage_->refresh();
    if (++ticks_ % 6 == 0) refreshState();  // cadence lente : état changé hors de l'hôte (préréglage, Undo, automation)
    if (tab_ == 0 || tab_ == 1) {           // réseau (profondeurs effectives, mode OFF) et ordre Z : repeints seulement s'ils changent
      if (tab_ == 1) fm_.refresh();
      if (tab_ == 0) wavetable_.refresh();
    }
    if (tab_ == 2) cross_.refresh();
    if (tab_ == 3) process_.refresh();
    else process_.refreshState();
    if(tab_==4)modulation_.refresh();
  }

  void resized() override {
    using namespace sg;
    auto r = getLocalBounds().reduced(kMarginX, kMarginY);
    nav_.setBounds(r.removeFromTop(kNavH));
    r.removeFromTop(kNavGap);
    for (auto& p : pages_) p.setBounds(r);
    pages_[0].setBounds(r.withTrimmedTop(0).withY(r.getY()-1).withHeight(r.getHeight()+1));
    pages_[4].setBounds(pages_[0].getBounds());
    pages_[1].setBounds(pages_[0].getBounds());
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
      layoutCross(page);
      layoutProcess(page);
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
    using P = ParamId;
    pages_[0].addAndMakeVisible(wavetable_);
    pages_[4].addAndMakeVisible(fm_);
  }
  int layoutWavetable(juce::Rectangle<int> r, bool apply) {
    const int minimum = wtpage::Page::required(r.getWidth());
    if (apply) wavetable_.setBounds(0, 0, r.getWidth(), std::max(minimum, pages_[0].getHeight()));
    return minimum-1;
  }
  int layoutFm(juce::Rectangle<int> r, bool apply) {
    const int minimum=fm_.required(r.getWidth());
    if (apply) fm_.setBounds(0,0,r.getWidth(),std::max(minimum,pages_[4].getHeight()));
    return minimum-1;
  }
  // ------------------------------------------------------------------ CROSS
  void buildCross() { pages_[1].addAndMakeVisible(cross_); }
  void layoutCross(juce::Rectangle<int> r) {
    cross_.setBounds(0,0,r.getWidth(),std::max(crosspage::Page::required(r.getWidth()),pages_[1].getHeight()));
  }
  // ------------------------------------------------------------------ PROCESS
  void buildProcess() { pages_[2].addAndMakeVisible(process_); }
  void layoutProcess(juce::Rectangle<int> r) {
    process_.setBounds(0,0,r.getWidth(),std::max(processpage::Page::required(r.getWidth()),pages_[2].getHeight()));
  }
  // ------------------------------------------------------------------ MODULATION
  void buildModulation(){
    for(int k=0;k<4;k++)modulation_.screens[k]->phaseSource=[this,k]{
      return ctx_.watch.published() ? ctx_.proc.telemetry().lfoPhase[static_cast<size_t>(k)].load(std::memory_order_relaxed) : -1.0;
    };
    pages_[3].addAndMakeVisible(modulation_);
  }
  static int modulationHeight(int w){return modpage::Page::required(w);}
  void layoutModulation(juce::Rectangle<int> r){
    modulation_.setBounds(0,0,r.getWidth(),std::max(modulationHeight(r.getWidth()),pages_[3].getHeight()));
  }

  // ------------------------------------------------------------------ état
  TabStrip nav_;
  std::array<juce::Component, 5> pages_;
  wtpage::Page wavetable_{ctx_};
  fmpage::Page fm_{ctx_};
  int tab_ = 0;
  int navTabs_ = 5;                          // R2-O (O-2) : onglets montrés (cinq avec l'interrupteur de la page MATRIX)
  std::unique_ptr<MatrixPage> matrixPage_;   // R2-O (O-2) : page MATRIX (cinquième onglet)
  std::unique_ptr<LocatorFlash> flash_;      // R2-O (O-2d) : cadre de repérage
  std::vector<std::unique_ptr<juce::Component>> deco_;  // intitulés, filets, fonds (non interactifs)
  crosspage::Page cross_{ctx_};
  modpage::Page modulation_{ctx_};
  processpage::Page process_{ctx_};
  int ticks_=0;
};

}  // namespace

std::unique_ptr<SpaceView> makeSoundDesignView2(UiContext& c) { return std::make_unique<SoundDesignView2>(c); }

}  // namespace sbd::ui
