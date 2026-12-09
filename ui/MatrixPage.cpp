// R2-O (O-2a) : page MATRIX du SOUND DESIGN, tableau en lecture et réseau (voir MatrixPage.h).
#include "ui/MatrixPage.h"
#include "ui/CurveEditors.h"
#include "ui/MechanicalComboBox.h"
#include "ui/day/DayStyle.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <vector>

#include "ui/DesignTokens.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/R2Network.h"

namespace sbd::ui {

namespace {

constexpr int kHeadH = 26;   // ligne du compteur
constexpr int kColH = 20;    // en-têtes de colonnes
constexpr int kRowH = 32;    // rangée d'une liaison
constexpr int kSideBySideW = 1100;  // même seuil que les pages du SOUND DESIGN (page des maquettes) : côte à côte, sinon en pile
constexpr int kNetStackH = 520;     // hauteur du réseau en pile

// quantité signée en pourcentage, vrai signe moins (règle des valeurs signées du produit, comme le menu d'O-1d)
juce::String signedPercent(float v) {
  const int pct = juce::roundToInt(v * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}

juce::String dash() { return juce::String::fromUTF8("\xe2\x80\x94"); }

}  // namespace

// O-2b : identifiants des menus des cellules
constexpr int kMenuSource = 100;    // + source
constexpr int kMenuDest = 1000;     // + indice du paramètre
constexpr int kMenuCurve = 300;     // + courbe
constexpr int kMenuVia = 400;       // + source (400 : None)
constexpr int kMenuViaPart = 480;   // + 1..4 : 25, 50, 75, 100 %
constexpr int kMenuSmooth = 600;    // + 0..4 : 0, 5, 20, 50, 200 ms
constexpr int kMoreAudio = 610, kMoreLock = 611, kMoreRemove = 612, kEditCurve = 613, kInspectorDest = 614;
constexpr float kSmoothMs[5] = {0.0f, 5.0f, 20.0f, 50.0f, 200.0f};

struct MatrixPage::Impl {
  struct Row {
    ModRoute r;
    std::array<juce::String, kColumns> cells;
  };

  // ---- tableau des rangées (dessiné ; un clic choisit une rangée)
  class Table : public juce::Component {
   public:
    explicit Table(Impl& o) : o_(o) {
      setTitle("Modulation links");
      setWantsKeyboardFocus(true);
    }
    ~Table() override { closeChoice(); closeGesture(); }
    void paint(juce::Graphics& g) override { o_.paintRows(g, getLocalBounds()); }
    // O-2b : clic sur une cellule = son réglage ; quantité = glisser horizontal dans le geste de la matrice
    void mouseDown(const juce::MouseEvent& e) override {
      closeChoice();
      grabKeyboardFocus();
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row < 0) return;
      o_.focusRow = row;
      o_.focusCol = std::max(0, col);
      if (row == static_cast<int>(o_.rows.size())) {  // « + Add link »
        o_.showMenu(row, 1);
        return;
      }
      o_.page.selectLink(o_.rows[static_cast<size_t>(row)].r.id);
      if (e.getNumberOfClicks() > 1) return;  // double-clic : saisie (mouseDoubleClick)
      switch (col) {
        case 0: o_.page.toggleOn(row); break;
        case 1: o_.showMenu(row, 1); break;
        case 2: beginGesture(row, e); break;
        case 3:
          if (e.x >= o_.cellRect(row, 3).getRight() - 18) o_.showMenu(row, 3);  // « ▾ » : liste des destinations
          else o_.page.revealRow(row);                                          // le nom : sa page (O-2d)
          break;
        case 4: o_.page.toggleMode(row); break;
        case 5:
          if (o_.cards && e.x >= o_.cellRect(row, 5).getRight() - 54) o_.chosen(row, 5, kEditCurve);
          else o_.showMenu(row, 5);
          break;
        case 6: o_.showMenu(row, 6); break;
        case 7: o_.showMenu(row, 7); break;
        default: break;
      }
      repaint();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
      if (dragRow_ < 0) return;
      // même règle que l'anneau (O-1j) : le déplacement jusqu'à cet événement compte au rythme d'avant
      const double fine = dragFine_ ? tok::fineFactor : 1.0;
      const float raw = juce::jlimit(-1.0f, 1.0f, dragStartDepth_ + static_cast<float>((e.position.x - dragStart_.x) * perPx_ * fine));
      if (e.mods.isShiftDown() != dragFine_) {
        dragFine_ = e.mods.isShiftDown();
        dragStart_ = e.position;
        dragStartDepth_ = raw;
      }
      if (raw == dragDepth_) return;
      dragDepth_ = raw;
      auto r = o_.rows[static_cast<size_t>(dragRow_)].r;
      r.depth = raw;
      o_.ctx.proc.modUpdateLive(r);
      o_.rows[static_cast<size_t>(dragRow_)].r.depth = raw;  // aperçu de la rangée pendant le geste
      o_.rows[static_cast<size_t>(dragRow_)].cells[2] = signedPercent(raw);
      repaint();
    }
    void mouseUp(const juce::MouseEvent&) override { closeGesture(); }
    void mouseDoubleClick(const juce::MouseEvent& e) override {
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row >= 0 && row < static_cast<int>(o_.rows.size()) && col == 2) beginEntry(row);
    }
    bool keyPressed(const juce::KeyPress& k) override {
      const int n = static_cast<int>(o_.rows.size());
      auto& fr = o_.focusRow;
      auto& fc = o_.focusCol;
      const int code = k.getKeyCode();
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey || code == juce::KeyPress::tabKey || code == juce::KeyPress::leftKey ||
          code == juce::KeyPress::rightKey)
        sbd::ui::focusNoteKeyboard();  // O-1k (UI-FOCUS-01) : navigation au clavier dans le tableau, cadre montré
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey) {
        fr = juce::jlimit(0, n, fr + (code == juce::KeyPress::upKey ? -1 : 1));
        if (fr < n) o_.page.selectLink(o_.rows[static_cast<size_t>(fr)].r.id);
        repaint();
        return true;
      }
      if (code == juce::KeyPress::tabKey) {
        fc = (fc + (k.getModifiers().isShiftDown() ? 7 : 1)) % 8;
        repaint();
        return true;
      }
      if (fr < 0 || fr > n) return false;
      if (code == juce::KeyPress::returnKey) {
        if (fr == n) o_.showMenu(fr, 1);
        else if (fc == 0) o_.page.toggleOn(fr);
        else if (fc == 2) beginEntry(fr);
        else if (fc == 4) o_.page.toggleMode(fr);
        else o_.showMenu(fr, fc == 3 || fc == 5 || fc == 6 || fc == 7 ? fc : 1);
        return true;
      }
      if (fr == n) return false;
      if (code == juce::KeyPress::spaceKey) return o_.page.toggleOn(fr), true;
      if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return o_.chosen(fr, 7, kMoreRemove), true;
      if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) {  // quantité : un pas, une transaction
        auto r = o_.rows[static_cast<size_t>(fr)].r;
        const float step = static_cast<float>((k.getModifiers().isShiftDown() ? tok::fineFactor : 1.0) * 0.01);
        r.depth = juce::jlimit(-1.0f, 1.0f, r.depth + (code == juce::KeyPress::rightKey ? step : -step));
        o_.apply(r);
        return true;
      }
      return false;
    }
    void focusLost(FocusChangeType) override { repaint(); }
    bool inGesture() const { return dragRow_ >= 0; }
    void closeGesture() {
      if (dragRow_ < 0) return;
      dragRow_ = -1;
      o_.ctx.proc.modGestureEnd();  // une seule transaction si la quantité a changé
      o_.changed();
    }
    void closeEntry() {
      if (entry_ == nullptr) return;
      auto e = std::move(entry_);
      removeChildComponent(e.get());
    }
    MechanicalComboBox* inlineSelector() const { return choice_.get(); }
    void closeChoice() {
      if (!choice_) return;
      auto old = std::move(choice_);
      old->onDismiss = nullptr;
      old->onChange = nullptr;
      old->onChoiceCommitted = nullptr;
      removeChildComponent(old.get());
      repaint();
    }
    void openChoice(int row, int column) {
      closeEntry(); closeChoice(); closeGesture();
      if (row < 0 || row > int(o_.rows.size())) return;
      auto menu = o_.page.cellMenu(row, column);
      choice_ = std::make_unique<MechanicalComboBox>();
      auto* selector = choice_.get();
      selector->setComponentID("matrix.inline.choice");
      selector->getProperties().set("selectorOpaque", true);
      selector->getProperties().set("selectorDeferredCommit", true);
      selector->setTitle(column == 1 ? "Modulation source" : column == 3 ? "Modulation destination" : column == 5 ? "Modulation curve" : "Modulation via");
      int selectedId = 0;
      for (juce::PopupMenu::MenuItemIterator item(menu, true); item.next();) {
        const auto& option = item.getItem();
        if (option.itemID <= 0 || option.isSeparator || option.subMenu || option.itemID == kEditCurve) continue;
        selector->addItem(option.text, option.itemID);
        selector->setItemEnabled(option.itemID, option.isEnabled);
        if (option.isTicked && selectedId == 0) selectedId = option.itemID;
      }
      if (!selector->getNumItems()) { closeChoice(); return; }
      selector->setSelectedId(selectedId, juce::dontSendNotification);
      addAndMakeVisible(*selector);
      selector->setBounds(o_.cellRect(row, column).reduced(1));
      const auto id = o_.page.rowId(row);
      const bool adding = row == int(o_.rows.size());
      juce::Component::SafePointer<MatrixPage> safe(&o_.page);
      juce::Component::SafePointer<MechanicalComboBox> control(selector);
      selector->onDismiss = [safe, control] {
        if (safe != nullptr && control != nullptr && safe->d_->table.inlineSelector() == control.getComponent())
          safe->d_->table.closeChoice();
      };
      selector->onChoiceCommitted = [safe, control, id, adding, column](int result) {
        if (safe == nullptr || control == nullptr || safe->d_->table.inlineSelector() != control.getComponent()) return;
        safe->d_->table.closeChoice();
        const int actualRow = adding ? safe->rowCount() : safe->d_->rowOf(id);
        if (actualRow >= 0) safe->cellMenuChosen(actualRow, column, result);
      };
      selector->grabKeyboardFocus();
    }
    void resized() override { closeChoice(); }
    void visibilityChanged() override { if (!isShowing()) closeChoice(); }

   private:
    void beginGesture(int row, const juce::MouseEvent& e) {
      const auto bar = o_.amountBar(row);
      perPx_ = 2.0 / std::max(20.0, static_cast<double>(bar.getWidth()));  // barre entière = -100 % à +100 %
      dragRow_ = row;
      dragStart_ = e.position;
      dragFine_ = e.mods.isShiftDown();
      dragStartDepth_ = dragDepth_ = o_.rows[static_cast<size_t>(row)].r.depth;
      o_.ctx.proc.modGestureBegin();
    }
    void beginEntry(int row) {
      closeEntry();
      entry_ = std::make_unique<juce::TextEditor>();
      auto* ed = entry_.get();
      addAndMakeVisible(*ed);
      ed->setBounds(o_.cellRect(row, 2).reduced(2, 4));
      ed->setFont(uiFont(tok::fontLabel));
      ed->setText(juce::String(juce::roundToInt(o_.rows[static_cast<size_t>(row)].r.depth * 100.0f)), false);
      ed->selectAll();
      const auto id = o_.rows[static_cast<size_t>(row)].r.id;
      ed->onReturnKey = [this, id] {
        const auto t = entry_ != nullptr ? entry_->getText() : juce::String();
        closeEntry();
        if (const int r = o_.rowOf(id); r >= 0) o_.page.setAmountText(r, t);
      };
      ed->onEscapeKey = [this] { closeEntry(); };
      ed->onFocusLost = [this] { closeEntry(); };
      ed->grabKeyboardFocus();
    }
    Impl& o_;
    int dragRow_ = -1;
    juce::Point<float> dragStart_;
    bool dragFine_ = false;
    float dragStartDepth_ = 0.0f, dragDepth_ = 0.0f;
    double perPx_ = 0.01;
    std::unique_ptr<juce::TextEditor> entry_;
    std::unique_ptr<MechanicalComboBox> choice_;
  };

  Impl(MatrixPage& p, UiContext& c, std::function<juce::String(ParamId)> loc)
      : page(p), ctx(c), locate(std::move(loc)), tablePlate("LIAISONS", tok::mod), netPlate("NETWORK", tok::mod), table(*this), counter(c), neural(p, "Modulation links, network") {
    sbd::r2::HudMount m;  // monture plate (grammaire des afficheurs : titre et source) ; textes à valider (O-2e)
    m.domain = sbd::r2::Domain::Mod;
    m.title = juce::String::fromUTF8("MODULATION  \xc2\xb7  NEURAL");  // titre existant de la vue d'ENGINEERING
    m.source = "matrix of this instance, sources on the left, controls on the right";
    m.flat = true;
    neural.setMount(m);
    viewport.setViewedComponent(&table, false);
    viewport.setScrollBarsShown(true, false);
    for (auto* c2 : std::initializer_list<juce::Component*>{&tablePlate, &netPlate, &viewport, &counter, &neural}) p.addAndMakeVisible(c2);
    for (auto* c2 :
         std::initializer_list<juce::Component*>{&cardsButton, &tableButton, &search, &addButton, &advancedPlate, &advancedToggle, &curveEditor,
                                                 &rate, &smooth, &lock, &remove, &selectionLabel, &rateLabel, &smoothLabel, &stateLabel, &curveMode, &curveLabel})
      p.addAndMakeVisible(c2);
    cardsButton.onClick = [this] {
      table.closeGesture();
      cards = true;
      page.resized();
    };
    tableButton.onClick = [this] {
      table.closeGesture();
      cards = false;
      page.resized();
    };
    p.addChildComponent(filterMode); // model for the four direct filter controls
    const char* filterNames[] = {"ALL", "ACTIVE", "INACTIVE", "MODULATED"};
    for (int i = 0; i < 4; ++i) {
      auto& button = filterButtons[size_t(i)];
      button.setButtonText(filterNames[i]);
      button.setTitle(juce::String("Show ") + filterNames[i] + " links");
      p.addAndMakeVisible(button);
      button.onClick = [this, i] { filterMode.setSelectedId(i + 1); };
    }
    filterMode.addItemList({"ALL", "ACTIVE", "INACTIVE", "MODULATED"}, 1);
    filterMode.setSelectedId(1);
    filterMode.onChange = [this] {
      table.closeGesture();
      rebuildRows();
      page.resized();
      rebuildScene();
    };
    search.setTextToShowWhenEmpty("Filter source / dest...", tok::textMute);
    search.onTextChange = [this] {
      table.closeGesture();
      rebuildRows();
      page.resized();
      rebuildScene();
    };
    for (auto* c2 : std::initializer_list<juce::Component*>{&newSource, &newDest, &newRate, &newDepth, &fromInspector, &createRoute}) p.addChildComponent(*c2);
    for (int k = 1; k < kNumModSources; ++k) newSource.addItem(modSourceLabel(static_cast<ModSource>(k)), k);
    newSource.setSelectedId(int(ModSource::Lfo1));
    newSource.setTitle("New link source");
    for (int k = 0; k < kNumParams; ++k)
      if (paramModulatable(static_cast<ParamId>(k))) newDest.addItem(paramSpec(k).name, k + 1);
    newDest.setSelectedId(idx(ParamId::WtX) + 1);
    newDest.setTitle("New link destination");
    newRate.addItemList({"Control", "Audio"}, 1);
    newRate.setSelectedId(1);
    newRate.setTitle("New link rate");
    newDepth.setRange(-100, 100, 0.1);
    newDepth.setValue(25);
    newDepth.setTextValueSuffix(" %");
    newDepth.setTitle("New link amount");
    newDepth.setSliderStyle(juce::Slider::LinearHorizontal);
    newDepth.setTextBoxStyle(juce::Slider::TextBoxRight, false, 64, 24);
    fromInspector.onClick = [this] {
      if (paramModulatable(ctx.inspected)) newDest.setSelectedId(idx(ctx.inspected) + 1);
    };
    createRoute.onClick = [this] {
      ModRoute r;
      r.source = static_cast<ModSource>(newSource.getSelectedId());
      r.dest = static_cast<ParamId>(newDest.getSelectedId() - 1);
      r.depth = float(newDepth.getValue() / 100.0);
      r.rate = newRate.getSelectedId() == 2 ? ModRate::Audio : ModRate::Control;
      if (auto id = modLinkedId(ctx.proc.currentMod(), r.source, r.dest); id != 0) {
        page.selectLink(id);
        return;
      }
      if (auto tx = ctx.proc.modAdd(r); tx.ok) {
        changed();
        page.selectLink(tx.id);
        newOpen = false;
        page.resized();
      }
    };
    addButton.onClick = [this] {
      newOpen = !newOpen;
      page.resized();
    };
    advancedToggle.onClick = [this] {
      advancedOpen = !advancedOpen;
      syncAdvanced();
      page.resized();
    };
    rate.addItemList({"Control", "Audio"}, 1);
    rate.setTitle("Modulation rate");
    rate.onChange = [this] {
      if (auto* r = find(selected); r && !syncing) {
        auto copy = *r;
        copy.rate = rate.getSelectedId() == 2 ? ModRate::Audio : ModRate::Control;
        apply(copy);
      }
    };
    for (int k = 0; k < 5; ++k) smooth.addItem(juce::String(int(kSmoothMs[k])) + " ms", k + 1);
    smooth.setTitle("Modulation smoothing");
    smooth.onChange = [this] {
      if (auto* r = find(selected); r && !syncing && smooth.getSelectedId() > 0) {
        auto copy = *r;
        copy.smoothMs = kSmoothMs[smooth.getSelectedId() - 1];
        apply(copy);
      }
    };
    lock.onClick = [this] {
      if (auto* r = find(selected)) {
        auto copy = *r;
        copy.locked = lock.getToggleState();
        apply(copy);
      }
    };
    remove.onClick = [this] {
      if (selected && ctx.proc.modRemove(selected).ok) changed();
    };
    curveEditor.onCommit = [this](int n, const float* x, const float* y) {
      if (auto* r = find(selected)) {
        auto copy = *r;
        copy.curve = ModCurve::Custom;
        copy.numPoints = uint8_t(n);
        for (int k = 0; k < n; ++k) {
          copy.px[k] = x[k];
          copy.py[k] = y[k];
        }
        apply(copy);
      }
    };
    for (int i = 0; i < int(ModCurve::Count); ++i) curveMode.addItem(modCurveName(ModCurve(i)), i + 1);
    curveMode.onChange = [this] {
      if (auto* r = find(selected); r && !syncing && curveMode.getSelectedId() > 0) {
        auto copy = *r;
        copy.curve = ModCurve(curveMode.getSelectedId() - 1);
        apply(copy);
      }
    };
    curveEditor.setPlain(true);
    curveLabel.setText("CURVE", juce::dontSendNotification);
    for (auto* label : {&selectionLabel, &rateLabel, &smoothLabel, &stateLabel, &curveLabel}) {
      label->setFont(uiFont(label == &selectionLabel ? 16.0f : 13.0f, true));
      label->setColour(juce::Label::textColourId, day::graphite);
    }
    rateLabel.setText("RATE", juce::dontSendNotification);
    smoothLabel.setText("SMOOTH", juce::dontSendNotification);
    syncAdvanced();
  }

  MatrixPage& page;
  UiContext& ctx;
  std::function<juce::String(ParamId)> locate;
  Plate tablePlate, netPlate;
  Table table;
  bool cards = true, advancedOpen = false, syncing = false, newOpen = false;
  MechanicalComboBox newSource, newDest, newRate;
  juce::Slider newDepth;
  juce::TextButton fromInspector{"= Inspector"}, createRoute{"CREATE LINK"};
  juce::TextButton cardsButton{"CARTES"}, tableButton{"TABLE"}, addButton{"+ Add link"}, advancedToggle{"EDITER"}, remove{"REMOVE"};
  MechanicalComboBox filterMode, rate, smooth, curveMode;
  std::array<juce::TextButton, 4> filterButtons;
  juce::TextEditor search;
  juce::ToggleButton lock{"LOCK (Randomize / Mutate)"};
  juce::Label selectionLabel, rateLabel, smoothLabel, stateLabel, curveLabel;
  Plate advancedPlate{"EDITION AVANCEE", tok::mod};
  PointCurveEditor curveEditor{"COURBE DE TRANSFERT", tok::mod, false};
  void syncAdvanced() {
    syncing = true;
    const auto* r = find(selected);
    selectionLabel.setText(
        r ? "#" + juce::String(r->id) + "  " + modSourceLabel(r->source) + juce::String::fromUTF8(" → ") + paramSpec(r->dest).name : "Choisir une liaison",
        juce::dontSendNotification);
    for (auto* c : std::initializer_list<juce::Component*>{&curveEditor, &rate, &smooth, &lock, &remove, &curveMode}) c->setEnabled(r != nullptr);
    if (r) {
      curveMode.setSelectedId(int(r->curve) + 1, juce::dontSendNotification);
      rate.setSelectedId(r->rate == ModRate::Audio ? 2 : 1, juce::dontSendNotification);
      int si = 0;
      for (int k = 0; k < 5; ++k)
        if (std::abs(r->smoothMs - kSmoothMs[k]) < 0.01f) si = k + 1;
      smooth.setSelectedId(si, juce::dontSendNotification);
      if (!si) smooth.setText(juce::String(r->smoothMs, 1) + " ms", juce::dontSendNotification);
      lock.setToggleState(r->locked, juce::dontSendNotification);
      if (!curveEditor.isMouseButtonDown()) {
        if (r->curve == ModCurve::Custom)
          curveEditor.setPoints(r->numPoints, r->px.data(), r->py.data());
        else {
          std::array<float, 8> x{}, y{};
          for (int k = 0; k < 8; ++k) {
            x[k] = float(k) / 7;
            y[k] = modCurveValue(r->curve, r->numPoints, r->px.data(), r->py.data(), x[k]);
          }
          curveEditor.setPoints(8, x.data(), y.data());
        }
      }
      const auto status = modRouteStatus(state);
      for (size_t k = 0; k < state.routes.size(); ++k)
        if (state.routes[k].id == r->id) stateLabel.setText(modInactiveText(status[k]), juce::dontSendNotification);
    } else
      stateLabel.setText({}, juce::dontSendNotification);
    advancedToggle.setButtonText(advancedOpen ? "REPLIER" : "EDITER");
    syncing = false;
  }
  bool accepts(const ModRoute& r, ModInactive st) const {
    const auto q = search.getText().trim();
    if (q.isNotEmpty() && !(juce::String(modSourceLabel(r.source)) + " " + destinationText(r.dest)).containsIgnoreCase(q)) return false;
    const int mode = filterMode.getSelectedId();
    return mode <= 1 || (mode == 2 && st == ModInactive::Active) || (mode == 3 && st != ModInactive::Active) ||
           (mode == 4 && st == ModInactive::Active && ctx.watch.published() && ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() != 0);
  }
  int cardColumns() const { return table.getWidth() >= 690 ? 2 : 1; }
  juce::Rectangle<int> rowRect(int row) const {
    if (!cards) return {0, row * lay.rowH, table.getWidth(), lay.rowH};
    const int n = cardColumns(), w = table.getWidth() / n;
    if (row == int(rows.size())) return {0, ((row + n - 1) / n) * 196, table.getWidth(), kRowH};
    return {row % n * w, row / n * 196, w, 196};
  }

  juce::Viewport viewport;
  ModLinksCounter counter;
  NeuralView neural;
  sbd::r2::net::MatrixLayout layout;
  ModMatrixState state;
  std::vector<Row> rows;
  std::uint64_t revision = ~std::uint64_t(0);
  ParamId lastInspected = ParamId::Count;
  std::vector<int> activitySignature;
  float effectiveNorm(ParamId id) const {
    const auto i = size_t(idx(id));
    auto& t = ctx.proc.telemetry();
    if (!t.modulated[i].load(std::memory_order_relaxed)) return -1;
    auto* p = dynamic_cast<juce::RangedAudioParameter*>(ctx.proc.getParameters()[int(i)]);
    const float e = t.effective[i].load(std::memory_order_relaxed);
    return p && std::isfinite(e) ? juce::jlimit(0.0f, 1.0f, p->convertTo0to1(e)) : -1;
  }
  std::vector<int> readActivity() const {
    const bool published = ctx.watch.published(), reactive = published && DisplayPrefs::reactive();
    std::vector<int> sig{int(published), int(reactive)};
    sig.reserve(2 + kNumModSources + 2 * state.routes.size());
    const auto quant = [](float v) { return std::isfinite(v) ? int(std::lround(juce::jlimit(-100.0f, 100.0f, v) * 100.0f)) : 0; };
    if (reactive)
      for (int k = 0; k < kNumModSources; ++k) sig.push_back(quant(ctx.proc.telemetry().sources[size_t(k)].load()));
    for (const auto& r : state.routes) {
      if (filterMode.getSelectedId() == 4) sig.push_back(published ? ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() : 0);
      if (reactive) sig.push_back(quant(effectiveNorm(r.dest)));
    }
    return sig;
  }
  std::uint32_t selected = 0, hover = 0;
  int focusKey = -1, focusDomain = -1;
  juce::Rectangle<int> header;  // en-têtes de colonnes, coordonnées de la page

  const ModRoute* find(std::uint32_t id) const {
    for (const auto& r : state.routes)
      if (r.id == id) return &r;
    return nullptr;
  }

  juce::String destinationText(ParamId id) const {
    const auto t = locate ? locate(id) : juce::String();
    return t.isNotEmpty() ? t : juce::String(paramSpec(id).name);
  }

  // ---- géométrie des cellules (coordonnées du composant des rangées)
  juce::Rectangle<int> cellRect(int row, int column) const {
    if (cards) {
      auto b = rowRect(row).reduced(8);
      const int x = b.getX(), y = b.getY(), w = b.getWidth();
      if (row == int(rows.size())) return rowRect(row);
      switch (column) {
        case 0:
          return {x + 48, y, 68, 24};
        case 7:
          return {b.getRight() - 32, y, 32, 24};
        case 1:
          return {x, y + 44, (w - 28) / 2, 28};
        case 3:
          return {x + (w + 28) / 2, y + 44, (w - 28) / 2, 28};
        case 2:
          return {x, y + 88, w, 28};
        default:
          return {x + (column == 4 ? 0 : column == 5 ? 1 : 2) * (w / 3), y + 142, w / 3 - 4, 28};
      }
    }
    const auto c = columns(rowRect(row));
    return c[static_cast<size_t>(juce::jlimit(0, 7, column))];
  }
  juce::Rectangle<int> amountBar(int row) const {
    auto b = cellRect(row, 2).reduced(4, 0);
    b.removeFromRight(50);
    return b.withSizeKeepingCentre(std::max(10, b.getWidth() - 6), 6);
  }
  std::pair<int, int> cellAt(juce::Point<int> p) const {
    const int n = static_cast<int>(rows.size());
    if (p.y < 0 || p.y >= rowsHeight()) return {-1, -1};
    int row = n;
    for (int k = 0; k < n; ++k)
      if (rowRect(k).contains(p)) {
        row = k;
        break;
      }

    for (int c = 0; c < 8; ++c)
      if (cellRect(row, c).contains(p)) return {row, c};
    return {row, -1};
  }
  int rowOf(std::uint32_t id) const {
    for (size_t k = 0; k < rows.size(); ++k)
      if (rows[k].r.id == id) return static_cast<int>(k);
    return -1;
  }

  // ---- transactions : chaque réglage passe par la matrice du processeur (une transaction Undo), puis la page relit
  void changed() {
    ctx.mod = ctx.proc.currentMod();
    ++ctx.modRevision;
    page.refresh();
  }
  void apply(const ModRoute& r) {
    if (ctx.proc.modUpdate(r).ok) changed();
  }
  void showMenu(int row, int column) {
    if (column == 1 || column == 3 || column == 5 || column == 6) { table.openChoice(row, column); return; }
    juce::Component::SafePointer<MatrixPage> safe(&page);
    const auto id = page.rowId(row);
    const bool adding = row == int(rows.size());
    juce::PopupMenu actions;
    if (column == 7 && row >= 0 && row < int(rows.size())) {
      const auto& route = rows[static_cast<size_t>(row)].r;
      actions.addItem(kEditCurve, "Editer courbe / lissage...");
      actions.addItem(kMoreAudio, "Audio rate", true, route.rate == ModRate::Audio);
      actions.addItem(kMoreLock, "Lock (Randomize)", true, route.locked);
      actions.addSeparator();
      actions.addItem(kMoreRemove, "Remove");
    }
    actions.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&table), [safe, id, adding, column](int res) {
      if (safe != nullptr && res != 0) {
        const int row = adding ? safe->rowCount() : safe->d_->rowOf(id);
        if (row >= 0) safe->cellMenuChosen(row, column, res);
      }
    });
  }
  void chosen(int row, int column, int res) { page.cellMenuChosen(row, column, res); }
  ModSource pendingSource = ModSource::None;  // « + Add link » : source choisie, destination à choisir
  std::function<bool(ParamId)> reveal;        // O-2d : page de la commande d'une destination
  std::uint32_t noteId = 0;                   // O-2d : rangée qui dit « not shown on a page », jusqu'à noteUntil
  juce::uint32 noteUntil = 0;
  bool noteShown() const { return noteId != 0 && juce::Time::getMillisecondCounter() < noteUntil; }
  int focusRow = 0, focusCol = 1;

  void rebuildRows() {
    table.closeChoice();
    rows.clear();
    const auto status = modRouteStatus(state);
    for (size_t routeIndex = 0; routeIndex < state.routes.size(); ++routeIndex) {
      const auto& r = state.routes[routeIndex];
      if (!accepts(r, status[routeIndex])) continue;
      Row row;
      row.r = r;
      row.cells[0] = r.enabled ? "on" : "off";
      row.cells[1] = modSourceLabel(r.source);
      row.cells[2] = signedPercent(r.depth);
      row.cells[3] = destinationText(r.dest);
      const auto sp = modSpan(r);
      row.cells[4] = sp == ModSpan::Bipolar ? juce::String("Bipolar") : (sp == ModSpan::Unipolar ? juce::String("Unipolar") : dash());
      row.cells[5] = modCurveName(r.curve);
      row.cells[6] = r.via == ModSource::None ? dash() : juce::String(modSourceLabel(r.via)) + juce::String::fromUTF8(" \xc2\xb7 ") + signedPercent(r.viaAmount).trimCharactersAtStart("+");
      rows.push_back(std::move(row));
    }
    if (selected != 0 && find(selected) == nullptr) selected = 0;  // liaison retirée ailleurs
    const Lay before = lay;
    relayoutTable(viewport.getMaximumVisibleWidth());
    if ((lay.two != before.two || lay.colH != before.colH) && page.getWidth() > 0) page.resized();  // en-têtes : autre hauteur
    // en pile, la hauteur de la page suit les rangées : remise en page du parent (même règle que PROCESS)
    if (page.getWidth() > 0 && !MatrixPage::sideBySide(page.getWidth()) && page.stackedHeight(page.getWidth()) != page.getHeight() && ctx.relayout) ctx.relayout();
    syncAdvanced();
    table.repaint();
  }

  void rebuildScene() {
    sbd::r2::net::MatrixData data;
    data.state = state;
    data.status = modRouteStatus(state);
    if (ctx.watch.published()) {
      for (const auto& r : state.routes)
        if (ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() != 0) data.modulatedDest.push_back(r.dest);
      if (DisplayPrefs::reactive()) {
        std::array<float, kNumModSources> sources{};
        for (int k = 0; k < kNumModSources; ++k) sources[size_t(k)] = ctx.proc.telemetry().sources[size_t(k)].load();
        data.sources = sources;
        for (const auto& r : state.routes)
          if (float e = effectiveNorm(r.dest); e >= 0) data.destEffective[idx(r.dest)] = e;
      }
    }
    layout.sync(state);
    sbd::r2::net::ViewState v;
    v.focusKey = focusKey;
    v.focusDomain = focusDomain;
    v.focusRoute = selected;
    v.filter = search.getText();
    v.stateFilter = std::max(0, filterMode.getSelectedId() - 1);
    v.bundleAbove = kMaxModRoutes;  // Every route remains visible; density is handled by zoom.
    v.domainCards = true;
    int slots = 0;
    for (const auto& group : layout.order()) slots += int(group.size());
    const float required = float(sbd::r2::net::MatrixLayout::kDomains) * 48.0f + float(slots) * 24.0f + 64.0f;
    const float physicalHeight = neural.sceneArea().getHeight() * neural.zoom();
    if (physicalHeight > 0) neural.setZoom(std::min(neural.zoom(), physicalHeight / required));
    v.plainWords = true;  // O-2e (MX-NET-01) : mots du tableau, libellé hors des nœuds
    auto s = sbd::r2::net::matrixScene(neural.sceneArea(), data, layout, v);
    s.hoverLink = -1;
    for (size_t k = 0; k < s.links.size(); ++k)
      if (hover != 0 && s.links[k].id == hover) s.hoverLink = static_cast<int>(k);
    neural.setScene(std::move(s));
  }

  // O-2e (MX-LAY-01) : largeurs calculées sur le contenu des rangées (auparavant fixes : VIA coupait « Random Smooth ·
  // 100 % » à toutes les tailles) ; la quantité cède jusqu'à 104 px, puis, si une ligne ne suffit pas, chaque rangée passe
  // sur deux lignes : marche, source, quantité, mode, courbe, « … » en haut ; destination et via en bas
  struct Lay {
    std::array<int, 8> w{36, 122, 150, 0, 76, 58, 116, 22};
    bool two = false;
    int rowH = kRowH, colH = kColH;
  };
  Lay lay;
  Lay computeLayout(int width) const {
    Lay L;
    const auto f = cellFont();
    const auto hf = headerFont();
    const auto sw = [](const juce::Font& ft, const juce::String& t) { return juce::GlyphArrangement::getStringWidthInt(ft, t); };
    int S = std::max(96, sw(hf, "SOURCE") + 8), D = std::max({140, sw(hf, "DESTINATION") + 8, sw(f, "not shown on a page") + 28}),
        V = std::max(60, sw(hf, "VIA") + 8);
    for (const auto& row : rows) {
      S = std::max(S, sw(f, row.cells[1]) + 38);  // pastille, marges et « ▾ »
      D = std::max(D, sw(f, row.cells[3]) + 28);  // marges et « ▾ »
      V = std::max(V, sw(f, row.cells[6]) + 8);
    }
    const int M = std::max({76, sw(f, "Unipolar") + 8, sw(f, "Bipolar") + 8, sw(hf, "MODE") + 8});
    constexpr int kOn = 36, kCurve = 58, kMore = 22, kAmt = 150, kAmtMin = 104;
    const int fixed = kOn + M + kCurve + kMore;
    const int A = width - fixed - S - D - V;
    if (A >= kAmtMin) {  // une ligne : la destination prend le reste
      L.w = {kOn, S, std::min(A, kAmt), 0, M, kCurve, V, kMore};
      L.w[3] = width - (kOn + S + L.w[2] + M + kCurve + V + kMore);
      return L;
    }
    L.two = true;
    L.rowH = 52;
    L.colH = 34;
    L.w = {kOn, S, std::max(kAmtMin, width - fixed - S), 0, M, kCurve, V, kMore};
    L.w[3] = std::max(60, width - kOn - V);
    return L;
  }
  int rowsHeight() const {
    return cards ? ((int(rows.size()) + cardColumns() - 1) / cardColumns()) * 196 + kRowH : int(rows.size()) * lay.rowH + kRowH;
  }  // rangées et « + Add link »
  void relayoutTable(int width) {
    lay = computeLayout(width);
    table.setSize(std::max(1, width), rowsHeight());
  }

  std::array<juce::Rectangle<int>, 8> columns(juce::Rectangle<int> row) const {
    std::array<juce::Rectangle<int>, 8> c;
    if (!lay.two) {
      for (size_t k = 0; k < c.size(); ++k) c[k] = row.removeFromLeft(lay.w[k]);
      return c;
    }
    auto top = row.removeFromTop(row.getHeight() / 2);
    for (size_t k : {size_t(0), size_t(1), size_t(2), size_t(4), size_t(5), size_t(7)}) c[k] = top.removeFromLeft(lay.w[k]);
    row.removeFromLeft(lay.w[0]);
    c[6] = row.removeFromRight(lay.w[6]);
    c[3] = row;
    return c;
  }

  static juce::Font cellFont() { return uiFont(tok::fontLabel); }
  static juce::Font headerFont() { return uiFont(tok::fontMicro + 0.5f, true); }
  static constexpr const char* kHeaderNames[8] = {"ON", "SOURCE", "AMOUNT", "DESTINATION", "MODE", "CURVE", "VIA", ""};
  juce::String addLinkText() const {
    return pendingSource == ModSource::None ? juce::String("+  Add link")
                                            : juce::String("+  ") + modSourceLabel(pendingSource) + juce::String::fromUTF8(" \xe2\x86\x92 \xe2\x80\xa6");
  }

  void paintHeader(juce::Graphics& g) const {
    if (cards || header.isEmpty()) return;
    const auto c = columns(header);
    g.setFont(headerFont());
    g.setColour(day::graphite);
    for (size_t k = 0; k < c.size(); ++k) g.drawText(kHeaderNames[k], c[k].reduced(4, 0), juce::Justification::centredLeft, false);
    g.setColour(tok::panelEdge);
    g.fillRect(header.getX(), header.getBottom() - 1, header.getWidth(), 1);
  }

  void paintCards(juce::Graphics& g) const {
    for (int i = 0; i < int(rows.size()); ++i) {
      const auto& row = rows[i];
      const auto b = rowRect(i).reduced(3).toFloat();
      g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff3f5f6), b.getX(), b.getY(), juce::Colour(0xffdce2e5), b.getX(), b.getBottom(), false));
      g.fillRoundedRectangle(b, 8.0f);
      g.setColour(juce::Colours::white.withAlpha(0.9f));
      g.drawRoundedRectangle(b.reduced(1.0f), 8.0f, 1.0f);
      g.setColour(day::graphite.withAlpha(0.35f));
      g.drawRoundedRectangle(b, 8.0f, 1.0f);
      day::painter().text(g, b.withTrimmedLeft(12).withTrimmedTop(4).withSize(40, 26),
                          juce::String(i + 1).paddedLeft('0', 2), 19, day::graphite, day::Face::title,
                          juce::Justification::centredLeft);
      if (row.r.id == selected) {
        g.setColour(tok::mod);
        g.drawRoundedRectangle(b.reduced(1), 5, 2);
      }
      if (focusKey > 0 && int(row.r.source) == focusKey) {
        g.setColour(tok::mod);
        g.fillRect(b.withWidth(3));
      }
      for (int c : {0, 1, 3, 4, 6, 7}) {
        const auto box = cellRect(i, c).toFloat();
        const auto text = c == 7 ? juce::String("...") : c == 0 ? (row.r.enabled ? "ON" : "OFF") : row.cells[c];
        day::painter().key(g, box, text, day::State::rest, c == 0 ? day::modulation : juce::Colour());
      }
      for (int c : {1, 2, 3, 4, 5, 6})
        day::painter().text(g, cellRect(i, c).toFloat().translated(0, -17).withHeight(16), kHeaderNames[c], 12.0f, day::graphite, day::Face::label,
                            juce::Justification::centredLeft);
      day::painter().text(g, juce::Rectangle<float>(b.getCentreX() - 14, float(cellRect(i, 1).getY()), 28, 28),
                          juce::String::fromUTF8("→"), 23, day::graphite, day::Face::label);
      const auto bar = amountBar(i).toFloat();
      g.setColour(day::smoke);
      g.fillRoundedRectangle(bar, 3);
      const float mid = bar.getCentreX(), len = bar.getWidth() * 0.5f * row.r.depth;
      g.setColour(tok::mod);
      g.fillRoundedRectangle({std::min(mid, mid + len), bar.getY(), std::abs(len), bar.getHeight()}, 3);
      g.setColour(day::graphite);
      g.drawVerticalLine(int(mid), bar.getY() - 3, bar.getBottom() + 3);
      g.setColour(juce::Colour(0xffedf3f7));
      g.fillEllipse(mid + len - 7, bar.getCentreY() - 7, 14, 14);
      g.setColour(tok::mod);
      g.drawEllipse(mid + len - 7, bar.getCentreY() - 7, 14, 14, 2);
      day::painter().value(g, cellRect(i, 2).removeFromRight(58).toFloat(), row.cells[2]);
      auto cb = cellRect(i, 5).toFloat();
      day::painter().key(g, cb.removeFromRight(52), "EDIT", day::State::rest, tok::mod);
      cb.removeFromRight(4);
      g.setColour(day::smoke);
      g.fillRoundedRectangle(cb, 3);
      auto plot = cb.reduced(5);
      juce::Path path;
      for (int k = 0; k <= 32; ++k) {
        float x = float(k) / 32, y = modCurveValue(row.r.curve, row.r.numPoints, row.r.px.data(), row.r.py.data(), x);
        auto pt = juce::Point<float>(plot.getX() + x * plot.getWidth(), plot.getBottom() - y * plot.getHeight());
        if (k == 0)
          path.startNewSubPath(pt);
        else
          path.lineTo(pt);
      }
      g.setColour(tok::text);
      g.strokePath(path, juce::PathStrokeType(1.3f));
    }
    day::painter().text(g, rowRect(int(rows.size())).toFloat(), addLinkText(), 11, day::graphite);
    if (sbd::ui::focusShown(table, true) && focusRow >= 0 && focusRow <= int(rows.size())) {
      g.setColour(day::graphite);
      g.drawRect(cellRect(focusRow, focusCol).reduced(1), 1);
    }
  }
  void paintRows(juce::Graphics& g, juce::Rectangle<int> area) const {
    if (cards) {
      paintCards(g);
      return;
    }
    for (size_t i = 0; i < rows.size(); ++i) {
      const auto& row = rows[i];
      const auto& r = row.r;
      const juce::Rectangle<int> rr(area.getX(), static_cast<int>(i) * lay.rowH, area.getWidth(), lay.rowH);
      if (r.id == selected) {
        g.setColour(tok::mod.withAlpha(0.13f));
        g.fillRect(rr);
        g.setColour(tok::mod);
        g.fillRect(rr.withWidth(3));
      } else if (focusKey > 0 && static_cast<int>(r.source) == focusKey) {  // O-2c : source choisie dans le réseau
        g.setColour(tok::mod.withAlpha(0.07f));
        g.fillRect(rr);
        g.setColour(tok::mod.withAlpha(0.6f));
        g.fillRect(rr.withWidth(2));
      }
      const auto c = columns(rr);
      const auto col = modSourceColour(r.source);
      {  // marche : interrupteur
        auto b = c[0].withSizeKeepingCentre(22, 12).toFloat();
        g.setColour(r.enabled ? tok::mod.withAlpha(0.35f) : tok::track);
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(r.enabled ? day::graphite : day::graphite.withAlpha(0.65f));
        g.fillEllipse((r.enabled ? b.removeFromRight(12.0f) : b.removeFromLeft(12.0f)).reduced(2.0f));
      }
      g.setFont(cellFont());
      {  // source : pastille de la famille, nom
        auto b = c[1].reduced(4, 0);
        g.setColour(col);
        g.fillEllipse(b.removeFromLeft(9).withSizeKeepingCentre(9, 9).toFloat());
        b.removeFromLeft(7);
        g.setColour(day::graphite.withAlpha(0.65f));  // « ▾ » : liste des sources (O-2b)
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(14), juce::Justification::centred, false);
        g.setColour(day::graphite);
        g.drawText(row.cells[1], b, juce::Justification::centredLeft, true);
      }
      {  // quantité : barre centrée sur zéro et valeur signée
        auto b = c[2].reduced(4, 0);
        const auto val = b.removeFromRight(50);
        const auto bar = b.withSizeKeepingCentre(std::max(10, b.getWidth() - 6), 6).toFloat();
        g.setColour(tok::track);
        g.fillRoundedRectangle(bar, 3.0f);
        const float mid = bar.getCentreX(), w = bar.getWidth() * 0.5f * juce::jlimit(-1.0f, 1.0f, r.depth);
        g.setColour(col);
        g.fillRoundedRectangle(juce::Rectangle<float>(std::min(mid, mid + w), bar.getY(), std::abs(w), bar.getHeight()), 3.0f);
        g.setColour(day::graphite.withAlpha(0.65f));
        g.fillRect(juce::Rectangle<float>(mid - 0.5f, bar.getY() - 3.0f, 1.0f, bar.getHeight() + 6.0f));
        g.setColour(day::graphite);
        g.drawText(row.cells[2], val, juce::Justification::centredRight, true);
      }
      {  // destination : nom (O-2d : clic = sa page), « ▾ » à droite = liste des destinations (O-2b)
        auto b = c[3].reduced(8, 0);
        g.setColour(day::graphite.withAlpha(0.65f));
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(12), juce::Justification::centred, false);
        const bool note = noteShown() && r.id == noteId;  // O-2d : aucune commande visible ne la montre
        g.setColour(note ? tok::warn : day::graphite);
        g.drawText(note ? juce::String("not shown on a page") : row.cells[3], b, juce::Justification::centredLeft, true);
      }
      g.setColour(day::graphite);
      g.drawText(row.cells[4], c[4].reduced(4, 0), juce::Justification::centredLeft, true);
      {  // courbe : vignette de la courbe du moteur
        const auto b = c[5].withSizeKeepingCentre(44, 22);
        g.setColour(tok::glass);
        g.fillRoundedRectangle(b.toFloat(), 2.0f);
        g.setColour(tok::glassEdge);
        g.drawRoundedRectangle(b.toFloat().reduced(0.5f), 2.0f, 1.0f);
        const auto in = b.toFloat().reduced(4.0f, 3.0f);
        juce::Path p;
        for (int k = 0; k <= 32; ++k) {
          const float x = static_cast<float>(k) / 32.0f;
          const float y = modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), x);
          const juce::Point<float> pt(in.getX() + x * in.getWidth(), in.getBottom() - juce::jlimit(0.0f, 1.0f, y) * in.getHeight());
          if (k == 0) p.startNewSubPath(pt);
          else p.lineTo(pt);
        }
        g.setColour(col);
        g.strokePath(p, juce::PathStrokeType(1.3f));
      }
      g.setColour(r.via == ModSource::None ? day::graphite.withAlpha(0.65f) : day::graphite);
      g.drawText(row.cells[6], c[6].reduced(4, 0), juce::Justification::centredLeft, true);
      g.setColour(day::graphite.withAlpha(0.65f));
      g.setFont(uiFont(tok::fontTitle, true));
      g.drawText(juce::String::fromUTF8("\xe2\x80\xa6"), c[7], juce::Justification::centred, false);  // réglages sous « … » (O-2b)
      g.setColour(tok::panelEdge.withAlpha(0.6f));
      g.fillRect(rr.getX(), rr.getBottom() - 1, rr.getWidth(), 1);
    }
    // O-2b : « + Add link » (source, puis destination ; ajout à 25 %, comme le dépôt d'O-1)
    const juce::Rectangle<int> add(area.getX(), static_cast<int>(rows.size()) * lay.rowH, area.getWidth(), kRowH);
    g.setFont(uiFont(tok::fontLabel, true));
    g.setColour(tok::mod);
    g.drawText(addLinkText(), add.withTrimmedLeft(10), juce::Justification::centredLeft, true);
    // cellule courante du clavier (focus)
    if (sbd::ui::focusShown(table, true) && focusRow >= 0 && focusRow <= static_cast<int>(rows.size())) {
      g.setColour(tok::focus);
      const auto f = focusRow == static_cast<int>(rows.size()) ? add : cellRect(focusRow, focusCol);
      g.drawRect(f.reduced(1), 1);
    }
  }
};

MatrixPage::MatrixPage(UiContext& ctx, std::function<juce::String(ParamId)> locate) : ctx_(ctx) {
  d_ = std::make_unique<Impl>(*this, ctx, std::move(locate));
  setTitle("MATRIX");
}

MatrixPage::~MatrixPage() { closeGestures(); }
void MatrixPage::closeGestures() { d_->table.closeChoice(); d_->table.closeGesture(); d_->table.closeEntry(); }

bool MatrixPage::sideBySide(int width) { return width >= kSideBySideW; }

// Full-size MATRIX uses its own viewport for routes. Keep this minimum below the
// available 1440 x 900 canvas after the compact header and SOUND DESIGN tabs;
// otherwise the parent adds an unnecessary second scrollbar.
int MatrixPage::stackedHeight(int width) const { return sideBySide(width) ? 770 : 1480; }

void MatrixPage::refresh() {
  auto& o = *d_;
  o.counter.refresh();
  if (o.table.inGesture()) return;
  if (o.noteId != 0 && !o.noteShown()) {  // O-2d : fin de la note de rangée
    o.noteId = 0;
    o.table.repaint();
  }
  const bool changed = ctx_.modRevision != o.revision;
  if (changed) {
    o.revision = ctx_.modRevision;
    o.state = ctx_.mod;
  }
  bool selectionChanged = false;
  if (o.lastInspected != ctx_.inspected) {
    o.lastInspected = ctx_.inspected;
    std::uint32_t only = 0;
    int count = 0;
    for (const auto& r : o.state.routes)
      if (r.dest == ctx_.inspected) {
        only = r.id;
        ++count;
      }
    if (count == 1 && only != o.selected) {
      o.selected = only;
      o.focusKey = -1;
      o.focusDomain = -1;
      selectionChanged = true;
    }
  }
  auto sig = o.readActivity();
  const bool activeChanged = sig != o.activitySignature;
  if (!changed && !selectionChanged && !activeChanged) return;
  o.activitySignature = std::move(sig);
  if (changed || (activeChanged && o.filterMode.getSelectedId() == 4)) o.rebuildRows();
  if (selectionChanged) {
    o.syncAdvanced();
    o.table.repaint();
  }
  o.rebuildScene();
}

void MatrixPage::resized() {
  auto& o = *d_;
  auto r = getLocalBounds();
  auto bar = r.removeFromTop(44);
  const bool wideBar = r.getWidth() >= 900;
  o.cardsButton.setBounds(bar.removeFromLeft(wideBar ? 104 : 70).reduced(3));
  o.tableButton.setBounds(bar.removeFromLeft(wideBar ? 100 : 66).reduced(3));
  bar.removeFromLeft(wideBar ? 18 : 4);
  for (int i = 0; i < 4; ++i) {
    o.filterButtons[size_t(i)].setBounds(bar.removeFromLeft(wideBar ? (i == 3 ? 126 : 100) : (i == 3 ? 90 : 68)).reduced(2, 5));
    o.filterButtons[size_t(i)].setToggleState(o.filterMode.getSelectedId() == i + 1, juce::dontSendNotification);
  }
  bar.removeFromLeft(wideBar ? 18 : 4);
  o.search.setBounds(bar.reduced(4));
  o.cardsButton.setToggleState(o.cards, juce::dontSendNotification);
  o.tableButton.setToggleState(!o.cards, juce::dontSendNotification);
  r.removeFromTop(6);
  juce::Rectangle<int> left, right;
  if (sideBySide(r.getWidth())) {
    left = r.removeFromLeft(r.getWidth() * 60 / 100);
    r.removeFromLeft(8);
    right = r;
  } else {
    left = r.removeFromTop(850);
    r.removeFromTop(8);
    right = r;
  }
  o.tablePlate.setBounds(left);
  o.netPlate.setBounds(right);
  auto tc = o.tablePlate.content() + left.getPosition();
  auto top = tc.removeFromTop(30);
  o.addButton.setBounds(top.removeFromRight(130));
  o.counter.setBounds(top.removeFromLeft(140));
  o.advancedToggle.setBounds(top.removeFromRight(96));
  for (auto* c : std::initializer_list<juce::Component*>{&o.newSource, &o.newDest, &o.newRate, &o.newDepth, &o.fromInspector, &o.createRoute})
    c->setVisible(o.newOpen);
  if (o.newOpen) {
    auto line = tc.removeFromTop(36);
    o.newSource.setBounds(line.removeFromLeft(line.getWidth() / 3).reduced(3));
    o.newDest.setBounds(line.reduced(3));
    line = tc.removeFromTop(36);
    o.newRate.setBounds(line.removeFromLeft(100).reduced(3));
    o.fromInspector.setBounds(line.removeFromRight(110).reduced(3));
    o.newDepth.setBounds(line.reduced(3));
    o.createRoute.setBounds(tc.removeFromTop(34).withWidth(150).reduced(3));
    tc.removeFromTop(8);
  }
  const int advancedHeight = o.cards && sideBySide(getWidth()) && !o.newOpen ? std::max(290, tc.getHeight() - 2 * 196 - 8) : 290;
  auto ar = tc.removeFromBottom(o.advancedOpen ? advancedHeight : 0);
  if (o.advancedOpen) tc.removeFromBottom(8);
  o.advancedPlate.setBounds(ar);
  for (auto* c : std::initializer_list<juce::Component*>{&o.advancedPlate, &o.curveEditor, &o.rate, &o.smooth, &o.lock, &o.remove, &o.selectionLabel,
                                                         &o.rateLabel, &o.smoothLabel, &o.stateLabel, &o.curveLabel, &o.curveMode})
    c->setVisible(o.advancedOpen);
  if (o.advancedOpen) {
    auto in = ar.reduced(12).withTrimmedTop(26);
    auto curve = in.removeFromLeft(in.getWidth() * 61 / 100);
    in.removeFromLeft(14);
    auto curveTop = curve.removeFromTop(30);
    o.curveLabel.setBounds(curveTop.removeFromLeft(66));
    o.curveMode.setBounds(curveTop.removeFromLeft(150));
    // Leave space around the editable plot for its axes. Hit coordinates stay inside PointCurveEditor.
    o.curveEditor.setBounds(curve.withTrimmedLeft(30).withTrimmedBottom(24));
    o.selectionLabel.setBounds(in.removeFromTop(38));
    auto names = in.removeFromTop(22), values = in.removeFromTop(32);
    const int half = in.getWidth() / 2;
    o.rateLabel.setBounds(names.removeFromLeft(half));
    o.smoothLabel.setBounds(names);
    o.rate.setBounds(values.removeFromLeft(half).withTrimmedRight(6));
    o.smooth.setBounds(values);
    in.removeFromTop(12);
    o.lock.setBounds(in.removeFromTop(32));
    o.stateLabel.setBounds(in.removeFromTop(30));
    o.remove.setBounds(in.removeFromBottom(32).withWidth(118));
  }
  o.lay = o.computeLayout(tc.getWidth() - o.viewport.getScrollBarThickness());
  o.header = o.cards ? juce::Rectangle<int>() : tc.removeFromTop(o.lay.colH);
  o.viewport.setBounds(tc);
  o.relayoutTable(o.viewport.getMaximumVisibleWidth());
  auto nb = o.netPlate.content() + right.getPosition();
  if (o.neural.getBounds() != nb) o.neural.setZoom(1.0f);
  o.neural.setBounds(nb);
  o.rebuildScene();
  repaint();
}

void MatrixPage::paintOverChildren(juce::Graphics& g) {
  auto& o = *d_;
  o.paintHeader(g);
  if (!o.advancedOpen) return;
  const auto plot = o.curveEditor.plotArea() + o.curveEditor.getPosition().toFloat();
  g.setColour(day::graphite);
  g.setFont(uiFont(11.0f));
  g.drawText("1.0", juce::Rectangle<float>(plot.getX() - 32, plot.getY() - 7, 26, 16), juce::Justification::centredRight);
  g.drawText("0.0", juce::Rectangle<float>(plot.getX() - 32, plot.getBottom() - 8, 26, 16), juce::Justification::centredRight);
  g.drawText("0.0", juce::Rectangle<float>(plot.getX() - 7, plot.getBottom() + 8, 26, 16), juce::Justification::centredLeft);
  g.drawText("1.0", juce::Rectangle<float>(plot.getRight() - 20, plot.getBottom() + 8, 26, 16), juce::Justification::centredRight);
  g.setFont(uiFont(12.0f, true));
  g.drawText("INPUT", juce::Rectangle<float>(plot.getCentreX() - 35, plot.getBottom() + 8, 70, 16), juce::Justification::centred);
  juce::Graphics::ScopedSaveState saved(g);
  g.addTransform(juce::AffineTransform::rotation(-juce::MathConstants<float>::halfPi, plot.getX() - 18, plot.getCentreY()));
  g.drawText("OUTPUT", juce::Rectangle<float>(plot.getX() - 53, plot.getCentreY() - 8, 70, 16), juce::Justification::centred);
}

int MatrixPage::rowCount() const { return static_cast<int>(d_->rows.size()); }

std::uint32_t MatrixPage::rowId(int row) const { return row >= 0 && row < rowCount() ? d_->rows[static_cast<size_t>(row)].r.id : 0; }

juce::String MatrixPage::cell(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return {};
  return d_->rows[static_cast<size_t>(row)].cells[static_cast<size_t>(column)];
}

bool MatrixPage::cellFits(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return false;
  if (column == 0 || column == 5) return true;  // interrupteur et vignette : aucun texte dessiné
  const auto c = d_->columns({0, 0, d_->table.getWidth(), d_->lay.rowH});
  int room = c[static_cast<size_t>(column)].getWidth() - (column == 3 ? 16 + 12 : 8);  // destination : marges et « ▾ »
  if (column == 1) room -= 16 + 14;  // pastille de la source et « ▾ »
  if (column == 2) room = 50;   // valeur à droite de la barre
  const auto f = Impl::cellFont();
  return juce::GlyphArrangement::getStringWidthInt(f, cell(row, column)) <= room;
}

bool MatrixPage::headerFits(int column) const {
  if (column < 0 || column >= 8 || d_->header.isEmpty()) return false;
  const auto c = d_->columns(d_->header);
  return juce::GlyphArrangement::getStringWidthInt(Impl::headerFont(), Impl::kHeaderNames[column]) <= c[static_cast<size_t>(column)].getWidth() - 8;
}

bool MatrixPage::addLinkFits() const {
  return juce::GlyphArrangement::getStringWidthInt(uiFont(tok::fontLabel, true), d_->addLinkText()) <= d_->table.getWidth() - 10;
}

juce::Rectangle<int> MatrixPage::rowBounds(int row) const {
  if (row < 0 || row >= rowCount()) return {};
  return getLocalArea(&d_->table, d_->rowRect(row));
}

juce::Rectangle<int> MatrixPage::tableBounds() const { return d_->tablePlate.content() + d_->tablePlate.getPosition(); }

juce::Rectangle<int> MatrixPage::networkBounds() const { return d_->neural.getBounds(); }

std::uint32_t MatrixPage::selectedLink() const { return d_->selected; }

void MatrixPage::selectLink(std::uint32_t id) {
  auto& o = *d_;
  if (id != 0 && o.find(id) == nullptr) return;
  o.selected = id;
  if (const auto* r = o.find(id); r && ctx_.select) {
    ctx_.select(r->dest);
    o.lastInspected = r->dest;
  }
  o.focusKey = -1;
  o.focusDomain = -1;
  if (const int row = o.rowOf(id); row >= 0) {  // O-2c : la rangée choisie est amenée dans la vue
    o.focusRow = row;
    const int y0 = o.rowRect(row).getY(), y1 = o.rowRect(row).getBottom(), top = o.viewport.getViewPositionY(), h = o.viewport.getMaximumVisibleHeight();
    if (y0 < top) o.viewport.setViewPosition(0, y0);
    else if (y1 > top + h) o.viewport.setViewPosition(0, y1 - h);
  }
  o.syncAdvanced();
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::setReveal(std::function<bool(ParamId)> reveal) { d_->reveal = std::move(reveal); }

bool MatrixPage::revealRow(int row) {
  auto& o = *d_;
  if (row < 0 || row >= rowCount()) return false;
  const auto& r = o.rows[static_cast<size_t>(row)].r;
  if (o.reveal && o.reveal(r.dest)) return true;
  o.noteId = r.id;  // rien ne bouge ; la rangée le dit pendant 3 s
  o.noteUntil = juce::Time::getMillisecondCounter() + 3000;
  o.table.repaint();
  return false;
}

juce::String MatrixPage::rowNote(int row) const {
  if (row < 0 || row >= rowCount() || !d_->noteShown() || d_->rows[static_cast<size_t>(row)].r.id != d_->noteId) return {};
  return "not shown on a page";
}

bool MatrixPage::rowMarked(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  return d_->focusKey > 0 && static_cast<int>(d_->rows[static_cast<size_t>(row)].r.source) == d_->focusKey;
}

bool MatrixPage::rowVisible(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  const int y0 = row * d_->lay.rowH, top = d_->viewport.getViewPositionY();
  return y0 >= top && y0 + d_->lay.rowH <= top + d_->viewport.getMaximumVisibleHeight();
}

NeuralView& MatrixPage::network() { return d_->neural; }

// ---- réglages (O-2b, MX-EDIT-01)
juce::PopupMenu MatrixPage::cellMenu(int row, int column) {
  auto& o = *d_;
  juce::PopupMenu m;
  const bool add = row == rowCount();
  if (row < 0 || row > rowCount()) return m;
  const ModRoute* r = add ? nullptr : &o.rows[static_cast<size_t>(row)].r;
  const auto sourcesMenu = [](int base, ModSource current, bool none) {
    juce::PopupMenu sm;
    if (none) sm.addItem(base, "None", true, current == ModSource::None);
    static const struct {
      const char* family;
      ModSource first, last;
    } fam[] = {{"MIDI", ModSource::Velocity, ModSource::Sustain},       {"ENV", ModSource::EnvAmp, ModSource::EnvAux2},
               {"LFO", ModSource::Lfo1, ModSource::Lfo4},               {"RANDOM / CHAOS", ModSource::RandomHold, ModSource::Chaos},
               {"MACRO", ModSource::Macro1, ModSource::Macro4},         {"FOLLOWER", ModSource::Follower1, ModSource::Follower3},
               {"Y2", ModSource::Y2Wt1, ModSource::Y2Gl2}};
    for (const auto& f : fam) {
      sm.addSectionHeader(f.family);
      for (int s = static_cast<int>(f.first); s <= static_cast<int>(f.last); ++s)
        sm.addItem(base + s, modSourceLabel(static_cast<ModSource>(s)), true, current == static_cast<ModSource>(s));
    }
    return sm;
  };
  switch (column) {
    case 1:
      if (add && o.pendingSource != ModSource::None) return cellMenu(row, 3);  // source déjà choisie : la destination
      return sourcesMenu(kMenuSource, r != nullptr ? r->source : ModSource::None, false);
    case 3: {  // destinations modulables, rangées par page (commande dans le SOUND DESIGN), puis les autres
      std::map<juce::String, juce::PopupMenu> pages;
      std::vector<juce::String> order;
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (!paramModulatable(id)) continue;
        const auto where = o.locate ? o.locate(id) : juce::String();
        const auto page = where.isNotEmpty() ? where.upToFirstOccurrenceOf(juce::String::fromUTF8(" \xe2\x80\xba "), false, false) : juce::String("OTHER");
        if (pages.find(page) == pages.end()) order.push_back(page);
        pages[page].addItem(kMenuDest + i, paramSpec(id).name, true, r != nullptr && r->dest == id);
      }
      for (const auto& pg : order) m.addSubMenu(pg, pages[pg]);
      return m;
    }
    case 5:
      if (r == nullptr) return m;
      m.addItem(kEditCurve, "Edit custom curve...");
      m.addSeparator();
      for (int c = 0; c < static_cast<int>(ModCurve::Count); ++c) m.addItem(kMenuCurve + c, modCurveName(static_cast<ModCurve>(c)), true, r->curve == static_cast<ModCurve>(c));
      return m;
    case 6:
      if (r == nullptr) return m;
      m = sourcesMenu(kMenuVia, r->via, true);
      m.addSeparator();
      for (int k = 1; k <= 4; ++k) m.addItem(kMenuViaPart + k, juce::String(k * 25) + " %", r->via != ModSource::None, std::abs(r->viaAmount - static_cast<float>(k) * 0.25f) < 1e-4f);
      return m;
    case 7:
      if (r == nullptr) return m;
      {
        juce::PopupMenu sm;
        for (int k = 0; k < 5; ++k) sm.addItem(kMenuSmooth + k, juce::String(juce::roundToInt(kSmoothMs[k])) + " ms", true, std::abs(r->smoothMs - kSmoothMs[k]) < 1e-3f);
        m.addSubMenu("Smooth", sm);
      }
      m.addItem(kEditCurve, "Edit custom curve...");
      m.addItem(kMoreAudio, "Audio rate", true, r->rate == ModRate::Audio);
      m.addItem(kMoreLock, "Lock (Randomize)", true, r->locked);
      m.addSeparator();
      m.addItem(kMoreRemove, "Remove");
      return m;
    default: return m;
  }
}

void MatrixPage::cellMenuChosen(int row, int column, int res) {
  auto& o = *d_;
  if (res == 0 || row < 0 || row > rowCount()) return;
  if (row == rowCount()) {  // « + Add link »
    if (res >= kMenuSource && res < kMenuSource + kNumModSources && o.pendingSource == ModSource::None) {
      o.pendingSource = static_cast<ModSource>(res - kMenuSource);
      o.table.repaint();
      if (isShowing()) o.showMenu(row, 3);  // à la souris : la liste des destinations suit
      return;
    }
    if (res >= kMenuDest && res < kMenuDest + kNumParams && o.pendingSource != ModSource::None) {
      ModRoute r;
      r.source = o.pendingSource;
      r.dest = static_cast<ParamId>(res - kMenuDest);
      r.depth = 0.25f;  // décision du propriétaire pour O-1 : 25 % au dépôt
      o.pendingSource = ModSource::None;
      if (const auto id = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest); id != 0) {  // O-1k (MO-DUP-01)
        selectLink(id);  // l'existante est reprise
        o.table.repaint();
        return;
      }
      const auto tx = ctx_.proc.modAdd(r);
      if (tx.ok) {
        o.changed();
        selectLink(tx.id);
      } else {
        o.table.repaint();
      }
    }
    return;
  }
  auto r = o.rows[static_cast<size_t>(row)].r;
  if (res == kEditCurve) {
    selectLink(r.id);
    o.advancedOpen = true;
    o.syncAdvanced();
    resized();
    return;
  }
  if (column == 7 && res == kMoreRemove) {
    if (ctx_.proc.modRemove(r.id).ok) o.changed();
    return;
  }
  if (res >= kMenuSource && res < kMenuSource + kNumModSources) {  // le mode de la liaison est gardé
    const bool bip = modSpan(r) == ModSpan::Bipolar;
    r.source = static_cast<ModSource>(res - kMenuSource);
    r = modWithSpan(r, bip);
  } else if (res >= kMenuDest && res < kMenuDest + kNumParams) {
    r.dest = static_cast<ParamId>(res - kMenuDest);
  } else if (res >= kMenuCurve && res < kMenuCurve + static_cast<int>(ModCurve::Count)) {
    r.curve = static_cast<ModCurve>(res - kMenuCurve);
  } else if (res >= kMenuVia && res < kMenuVia + kNumModSources) {
    r.via = static_cast<ModSource>(res - kMenuVia);
  } else if (res > kMenuViaPart && res <= kMenuViaPart + 4) {
    r.viaAmount = static_cast<float>(res - kMenuViaPart) * 0.25f;
  } else if (res >= kMenuSmooth && res < kMenuSmooth + 5) {
    r.smoothMs = kSmoothMs[res - kMenuSmooth];
  } else if (res == kMoreAudio) {
    r.rate = r.rate == ModRate::Audio ? ModRate::Control : ModRate::Audio;
  } else if (res == kMoreLock) {
    r.locked = !r.locked;
  } else {
    return;
  }
  // Q-2 (MO-DUP-02) : vers un couple source -> destination déjà relié, pas de doublon ; l'existante est reprise
  if (const auto& was = o.rows[static_cast<size_t>(row)].r; r.source != was.source || r.dest != was.dest) {
    const auto other = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest);
    if (other != 0 && other != was.id) {
      selectLink(other);
      o.table.repaint();
      return;
    }
  }
  if (!(r == o.rows[static_cast<size_t>(row)].r)) o.apply(r);  // un choix déjà en place : aucune transaction
}

void MatrixPage::toggleOn(int row) {
  if (row < 0 || row >= rowCount()) return;
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.enabled = !r.enabled;
  d_->apply(r);
}

void MatrixPage::toggleMode(int row) {
  if (row < 0 || row >= rowCount()) return;
  const auto& r = d_->rows[static_cast<size_t>(row)].r;
  d_->apply(modWithSpan(r, modSpan(r) != ModSpan::Bipolar));
}

void MatrixPage::setAmountText(int row, const juce::String& text) {
  if (row < 0 || row >= rowCount()) return;
  const auto t = text.retainCharacters("0123456789.,-+").replaceCharacter(',', '.') + (text.containsChar(juce::juce_wchar(0x2212)) ? "" : "");
  if (t.isEmpty()) return;
  double v = t.getDoubleValue();
  if (text.containsChar(juce::juce_wchar(0x2212))) v = -std::abs(v);  // vrai signe moins accepté
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.depth = juce::jlimit(-1.0f, 1.0f, static_cast<float>(v / 100.0));
  if (r.depth != d_->rows[static_cast<size_t>(row)].r.depth) d_->apply(r);
}

juce::Component& MatrixPage::tableComponent() { return d_->table; }
juce::Rectangle<int> MatrixPage::headerBounds() const { return d_->header; }

bool MatrixPage::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  using help::Gest;
  static const char* refs[8] = {"ui.mx.on", "ui.mx.source", "ui.mx.amount", "ui.mx.dest", "ui.mx.mode", "ui.mx.curve", "ui.mx.via", "ui.mx.more"};
  static const Gest gests[8] = {Gest::MxOn, Gest::MxList, Gest::MxAmount, Gest::MxDest, Gest::MxMode, Gest::MxList, Gest::MxList, Gest::MxList};
  if (d_->header.contains(local)) {
    out.ref = "ui.mx.table";
    out.gest = Gest::MxHeaders;
    return true;
  }
  const auto& t = d_->table;
  if (!t.isVisible()) return false;
  const auto p = t.getLocalPoint(this, local);
  if (!t.getLocalBounds().contains(p)) return false;
  const auto [row, col] = d_->cellAt(p);
  if (row < 0) return false;
  if (row == rowCount()) {  // dernière ligne : « + Add link »
    out.ref = "ui.mx.add";
    out.gest = Gest::MxAdd;
    out.caption = "+ Add link";
    return true;
  }
  if (col < 0 || col > 7) return false;
  out.ref = refs[col];
  out.gest = gests[col];
  out.caption = col == 7 ? juce::String::fromUTF8("\xe2\x80\xa6") : juce::String(Impl::kHeaderNames[col]);
  return true;
}

juce::Rectangle<int> MatrixPage::cellBounds(int row, int column) const { return d_->cellRect(row, column); }

int MatrixPage::focusRow() const { return d_->focusRow; }

int MatrixPage::focusColumn() const { return d_->focusCol; }
MechanicalComboBox* MatrixPage::inlineSelector() const { return d_->table.inlineSelector(); }

// ---- hôte de la vue NEURAL (mêmes règles que l'outil MODULATION d'ENGINEERING)
void MatrixPage::hostFocusNode(int key) {
  auto& o = *d_;
  if (key >= 20000) {
    o.focusDomain = key - 20000;
    o.focusKey = -1;
  } else {
    o.focusKey = key;
    o.focusDomain = -1;
  }
  o.selected = 0;
  o.syncAdvanced();
  o.table.repaint();  // O-2c : rangées de la source marquées
  o.rebuildScene();
}

void MatrixPage::hostSelectLink(int linkIndex, bool keepNode) {
  const auto& sc = d_->neural.scene();
  if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
  const auto& l = sc.links[static_cast<size_t>(linkIndex)];
  if (l.id == 0 || l.bundle > 1) {  // faisceau : sa source au focus (dépliage, NN-13)
    hostFocusNode(sc.nodes[static_cast<size_t>(l.from)].key);
    return;
  }
  const int focusKey = d_->focusKey, focusDomain = d_->focusDomain;
  const auto siblings = sbd::r2::net::nodeLinkOrder(sc, sc.focusNode);
  const bool retainFocus = keepNode && std::find(siblings.begin(), siblings.end(), linkIndex) != siblings.end();
  selectLink(l.id);
  if (retainFocus) {
    d_->focusKey = focusKey;
    d_->focusDomain = focusDomain;
    d_->table.repaint();
    d_->rebuildScene();
  }
}

void MatrixPage::hostClearLink() { selectLink(0); }

void MatrixPage::hostClearSelection() {
  auto& o = *d_;
  o.selected = 0;
  o.focusKey = -1;
  o.focusDomain = -1;
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::hostSetHover(int linkIndex) {
  auto& o = *d_;
  const auto& sc = o.neural.scene();
  const std::uint32_t id = linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) ? sc.links[static_cast<size_t>(linkIndex)].id : 0;
  if (id == o.hover) return;
  o.hover = id;
  auto s = sc;
  s.hoverLink = id != 0 ? linkIndex : -1;
  o.neural.setScene(std::move(s));
}

bool MatrixPage::hostLinkPresent(int linkIndex) const {
  const auto& sc = d_->neural.scene();
  return linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) && sc.links[static_cast<size_t>(linkIndex)].id != 0;
}

void MatrixPage::hostActivate(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  selectLink(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);
}

void MatrixPage::hostRemove(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  ctx_.proc.modRemove(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);  // transaction de la matrice (Undo)
  selectLink(0);
}

}  // namespace sbd::ui
