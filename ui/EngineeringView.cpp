// SUBDESTRUCKT — UI — espace ENGINEERING (ARCH-UI-04) : FM Network, Cross Network (routes spécialisées, topologie
// causale B-T2 en lecture seule : création/retrait par transaction validée), matrice de modulation globale (64 liens,
// distincte des routes spécialisées), Bank Laboratory, Voice/Tuning, Presets/State, Randomize/Mutate/Evolve, MIDI Learn,
// Diagnostics, Captures/Assets. Aucune action autonome déclenchée par la navigation.
#include "BuildInfo.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)
#include "Views.h"
#include "ui/BankLab.h"  // R2-R : nouvelle page BANK LAB (interrupteur UiContext::bankLab)
#include "ui/DisplayPrefs.h"
#include "ui/EngineText.h"
#include "ui/NeuralViews.h"
#include "ui/r2/Labels.h"

#include <array>
#include <tuple>
#include <vector>

namespace sbd::ui {

namespace {

juce::Label& styled(juce::Label& l, float h = 10.5f, bool numeric = true, juce::Colour c = tok::text) {
  l.setFont(numeric ? numFont(h) : uiFont(h));
  l.setColour(juce::Label::textColourId, c);
  l.setJustificationType(juce::Justification::topLeft);
  return l;
}


// aperçu d'une route absente (eng.matrix.preview, validé : « OFF · ADD: D ») : classe causale si la route est ajoutée
juce::String previewText(bool delayed) {
  const auto l = nomenclatureText("eng.matrix.preview", nomen::kOut, "absente / ajout : D (T2)");
  return delayed ? l : l.upToLastOccurrenceOf(" ", true, false) + "I";
}

// R2-E (E-05, WS-E05) : message d'aide d'une liste vide. Texte accessible (Label), centré dans la zone de liste, masqué
// dès que la liste a un élément. Le cadre de la liste est peint par le parent (frameList).
inline void styleEmptyHint(juce::Label& l, const juce::String& text) {
  l.setText(text, juce::dontSendNotification);
  l.setFont(uiFont(tok::fontLabel + 1.0f, false));
  l.setColour(juce::Label::textColourId, tok::textDim);
  l.setJustificationType(juce::Justification::centred);
  l.setMinimumHorizontalScale(1.0f);
  l.setInterceptsMouseClicks(false, false);
  l.setComponentID("eng.empty");
}
inline void placeEmptyHint(juce::Label& l, juce::Rectangle<int> list) {
  const int lines = l.getText().retainCharacters("\n").length() + 1;
  const int w = std::min(list.getWidth() - 16, 560), h = std::min(list.getHeight() - 8, lines * 18 + 12);
  l.setBounds(list.withSizeKeepingCentre(std::max(0, w), std::max(0, h)));
}
// E-09 : contour seul ; le fond translucide de E-05 doublait le temps de rendu de MODULATION et MIDI LEARN (GS-01)
inline void frameList(juce::Graphics& g, juce::Rectangle<int> list) {
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(list.toFloat().reduced(0.5f), tok::radiusSmall, 1.0f);
}

// R2-S (étape 7, décisions du propriétaire du 2026-12-05, 12 h 15) : une rangée de 6 pages ; adresse d'outil (0 à 9,
// stable) -> page ; sections de SETUP (VOICE, TUNING, PRESETS, MIDI LEARN, CAPTURES) et de TOOLS (RANDOMIZE, DIAGNOSTICS)
constexpr int kPages = 6, kSections = 7;
constexpr int kPageOf[10] = {0, 1, 2, 3, 4, 4, 5, 4, 5, 4};
constexpr const char* kPageName[kPages] = {"FM NETWORK", "CROSS NETWORK", "MODULATION", "BANK LAB", "SETUP", "TOOLS"};
enum Section { SecVoice, SecTuning, SecPresets, SecMidi, SecCaptures, SecRandom, SecDiag };
constexpr const char* kSectionTitle[kSections] = {"VOICE", "TUNING", "PRESETS", "MIDI LEARN", "CAPTURES", "RANDOMIZE", "DIAGNOSTICS"};
constexpr const char* kSectionSub[kSections] = {"how notes are played",
                                                "reference pitch, scale and note offsets",
                                                "load, save, favorites",
                                                "control the plugin from your MIDI knobs",
                                                "the frozen sound, kept with the preset and the project",
                                                "new sounds from the current one",
                                                "what the plugin is doing, for checks and bug reports"};
// hauteur d'un afficheur de diagnostic de n rangées (en-tête et pied du peintre R1 : 70 px ; rangée : 18 px)
constexpr int hudRowsH(int n) { return 72 + 18 * n; }

// R2-E (E-03) : rangée de commandes à largeur fixe, repliée sur plusieurs lignes quand la largeur manque (aucun défilement
// horizontal, aucun recouvrement). Une largeur négative : l'élément prend le reste de sa ligne (au moins -largeur).
// Retire de `area` les lignes utilisées.
// Cœur commun : nombre de lignes et position de chaque élément (mêmes règles pour la mise en place et pour la mesure).
inline int flowLayout(int full, std::initializer_list<int> widths, int rowH, std::vector<juce::Rectangle<int>>* out) {
  int x = 0, y = 0;
  for (int second : widths) {
    const int want = second < 0 ? -second : second;
    int w = std::min(want, full);
    if (x > 0 && x + w > full) x = 0, y += rowH;
    if (second < 0) w = std::max(w, full - x);
    if (out != nullptr) out->push_back({x, y, w, rowH});
    x += w;
  }
  return y / rowH + 1;
}
inline int flowRows(int full, std::initializer_list<int> widths) { return flowLayout(full, widths, 32, nullptr); }
inline void flowRow(juce::Rectangle<int>& area, std::initializer_list<std::pair<juce::Component*, int>> items, int rowH = 32) {
  std::vector<juce::Rectangle<int>> boxes;
  int x = 0, y = 0;
  const int full = area.getWidth();
  for (const auto& it : items) {
    const int want = it.second < 0 ? -it.second : it.second;
    int w = std::min(want, full);
    if (x > 0 && x + w > full) x = 0, y += rowH;
    if (it.second < 0) w = std::max(w, full - x);
    if (it.first != nullptr) it.first->setBounds(juce::Rectangle<int>(area.getX() + x, area.getY() + y, w, rowH).reduced(2));
    x += w;
  }
  area.removeFromTop(y + rowH);
}

// en-tête de colonne R1 (eng.matrix.port, P1 : « › WT.FREQ » -> « WT FREQ ») : format appliqué à toute la rangée des ports
// (nom du port sans chevron, point -> espace), l'entrée du référentiel désignant l'en-tête de colonne
juce::String portHeader(int port) {
  const juce::String name(portName(port));
  if (name == "WT.FREQ") return nomenclatureText("eng.matrix.port", nomen::kOut, juce::String::fromUTF8("› WT.FREQ"));
  return name.replaceCharacter('.', ' ');
}

// ================================================================ matrice de modulation globale (64 liens)
// R2-F (F-03c, NN-15, NN-22) : profondeur d'un lien de modulation atteignable au clavier (flèches, Maj : fin ; Entrée :
// saisie ; Suppr : 0). Même chemin d'écriture que la souris (transaction de la matrice).
class KeySlider : public juce::Slider {
 public:
  KeySlider() { setWantsKeyboardFocus(true); }
  bool keyPressed(const juce::KeyPress& k) override {
    const int c = k.getKeyCode();
    const double step = k.getModifiers().isShiftDown() ? 0.001 : 0.01;
    if (c == juce::KeyPress::upKey || c == juce::KeyPress::rightKey) {
      setValue(juce::jlimit(getMinimum(), getMaximum(), getValue() + step), juce::sendNotificationSync);
      return true;
    }
    if (c == juce::KeyPress::downKey || c == juce::KeyPress::leftKey) {
      setValue(juce::jlimit(getMinimum(), getMaximum(), getValue() - step), juce::sendNotificationSync);
      return true;
    }
    if (c == juce::KeyPress::returnKey) {
      showTextBox();
      return true;
    }
    if (c == juce::KeyPress::deleteKey || c == juce::KeyPress::backspaceKey) {
      setValue(0.0, juce::sendNotificationSync);
      return true;
    }
    return juce::Slider::keyPressed(k);
  }
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }
  void paint(juce::Graphics& g) override {
    juce::Slider::paint(g);
    if (sbd::ui::focusShown(*this, true)) {
      g.setColour(tok::focus.withAlpha(0.8f));
      g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), tok::radiusSmall, 1.2f);
    }
  }
};

class ModRow : public juce::Component {
 public:
  ModRow(UiContext& c, std::uint32_t id)
      : ctx_(c), id_(id), remove_(nomenclatureText("eng.mod.remove", nomen::kOut, "Retirer"), tok::alert), sel_(nomenclatureText("eng.mod.curve", nomen::kOut, "Courbe"), tok::mod) {
    for (int s = 1; s < kNumModSources; ++s) src_.addItem(modSourceLabel(static_cast<ModSource>(s)), s);
    via_.addItem("(none)", 1);
    for (int s = 1; s < kNumModSources; ++s) via_.addItem(modSourceLabel(static_cast<ModSource>(s)), s + 1);
    for (int k = 0; k < static_cast<int>(ModCurve::Count); ++k) curve_.addItem(modCurveName(static_cast<ModCurve>(k)), k + 1);
    rate_.addItem("Control", 1);
    rate_.addItem("Audio", 2);
    depth_.setSliderStyle(juce::Slider::LinearHorizontal);
    depth_.setRange(-1.0, 1.0, 0.001);
    depth_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 18);
    depth_.setDoubleClickReturnValue(true, 0.0);
    depth_.setColour(juce::Slider::trackColourId, tok::mod);
    on_.setButtonText(nomenclatureText("eng.mod.active", nomen::kOut, "actif"));
    lock_.setButtonText("LOCK");  // R2-F (F-03c, NN-22) : protégé contre Randomize / Mutate (champ locked du lien)
    lock_.setTitle("Lock against Randomize / Mutate");
    lock_.onClick = [this] { push(); };
    src_.setTitle("Source");
    via_.setTitle("Via");
    curve_.setTitle("Curve");
    rate_.setTitle("Rate");
    depth_.setTitle("Depth");
    auto commit = [this] { push(); };
    src_.onChange = commit;
    via_.onChange = commit;
    curve_.onChange = commit;
    rate_.onChange = commit;
    on_.onClick = commit;
    depth_.onDragEnd = commit;
    depth_.onValueChange = [this] {
      if (!depth_.isMouseButtonDown() && !updating_) push();
    };
    dest_.onClick = [this] {  // « open in the Inspector » : R2-I (INC-01), l'Inspector fermé par défaut s'ouvre
      if (ctx_.reveal) ctx_.reveal(route_.dest);
      else if (ctx_.select) ctx_.select(route_.dest);
    };
    remove_.onClick = [this] { ctx_.proc.modRemove(id_); };
    sel_.onClick = [this] {
      if (onEditCurve) onEditCurve(id_);
    };
    for (auto* x : std::initializer_list<juce::Component*>{&src_, &dest_, &depth_, &curve_, &rate_, &via_, &on_, &lock_, &remove_, &sel_, &status_}) addAndMakeVisible(*x);
    styled(status_, 9.5f);
  }
  std::uint32_t id() const { return id_; }
  void set(const ModRoute& r, ModInactive st) {
    route_ = r;
    updating_ = true;
    src_.setSelectedId(static_cast<int>(r.source), juce::dontSendNotification);
    via_.setSelectedId(static_cast<int>(r.via) + 1, juce::dontSendNotification);
    curve_.setSelectedId(static_cast<int>(r.curve) + 1, juce::dontSendNotification);
    rate_.setSelectedId(r.rate == ModRate::Audio ? 2 : 1, juce::dontSendNotification);
    if (!depth_.isMouseButtonDown()) depth_.setValue(r.depth, juce::dontSendNotification);
    on_.setToggleState(r.enabled, juce::dontSendNotification);
    lock_.setToggleState(r.locked, juce::dontSendNotification);
    dest_.setButtonText(juce::String::fromUTF8("› ") + paramSpec(r.dest).name);
    dest_.setTooltip(juce::String(paramSpec(r.dest).stableId) + juce::String::fromUTF8(" — open in the Inspector"));
    status_.setText("#" + juce::String(static_cast<int>(r.id)) + "  " + engineText(modInactiveText(st)), juce::dontSendNotification);
    status_.setColour(juce::Label::textColourId, st == ModInactive::Active ? tok::textDim : tok::warn);
    updating_ = false;
  }
  std::function<void(std::uint32_t)> onEditCurve;
  void resized() override {
    auto r = getLocalBounds().reduced(2);
    if (getHeight() > 40) {  // R2-E (E-03) : deux lignes quand la largeur manque
      auto l1 = r.removeFromTop(r.getHeight() / 2);
      src_.setBounds(l1.removeFromLeft(118).reduced(1));
      remove_.setBounds(l1.removeFromRight(72).reduced(1));
      dest_.setBounds(l1.removeFromLeft(std::min(190, l1.getWidth() / 2)).reduced(1));
      depth_.setBounds(l1.reduced(1));
      curve_.setBounds(r.removeFromLeft(96).reduced(1));
      sel_.setBounds(r.removeFromLeft(62).reduced(1));
      rate_.setBounds(r.removeFromLeft(78).reduced(1));
      via_.setBounds(r.removeFromLeft(110).reduced(1));
      on_.setBounds(r.removeFromLeft(58).reduced(1));
      lock_.setBounds(r.removeFromLeft(62).reduced(1));
      status_.setBounds(r.reduced(4, 0));
      return;
    }
    src_.setBounds(r.removeFromLeft(118).reduced(1));
    dest_.setBounds(r.removeFromLeft(190).reduced(1));
    depth_.setBounds(r.removeFromLeft(170).reduced(1));
    curve_.setBounds(r.removeFromLeft(96).reduced(1));
    sel_.setBounds(r.removeFromLeft(62).reduced(1));
    rate_.setBounds(r.removeFromLeft(78).reduced(1));
    via_.setBounds(r.removeFromLeft(110).reduced(1));
    on_.setBounds(r.removeFromLeft(58).reduced(1));
    lock_.setBounds(r.removeFromLeft(62).reduced(1));
    remove_.setBounds(r.removeFromRight(72).reduced(1));
    status_.setBounds(r.reduced(4, 0));
  }
  void paint(juce::Graphics& g) override {
    g.setColour(tok::carbon.withAlpha(0.45f));
    g.fillRoundedRectangle(getLocalBounds().toFloat(), tok::radiusSmall);
    if (selected_) {  // R2-F (F-03c, NN-19) : lien sélectionné (même sélection que la vue NEURAL et l'Inspector)
      g.setColour(tok::mod.withAlpha(0.8f));
      g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), tok::radiusSmall, 1.4f);
    }
  }
  void mouseDown(const juce::MouseEvent&) override {
    if (onSelect) onSelect(id_);
  }
  void setSelected(bool s) {
    if (s == selected_) return;
    selected_ = s;
    repaint();
  }
  bool selected() const { return selected_; }
  std::function<void(std::uint32_t)> onSelect;
  KeySlider& depthSlider() { return depth_; }
  juce::ToggleButton& lockButton() { return lock_; }
  juce::ToggleButton& onButton() { return on_; }  // bascule « actif » du lien (F-03d, NN-27)
  ActionCell& removeKey() { return remove_; }
  juce::String statusText() const { return status_.getText(); }

 private:
  void push() {
    if (updating_) return;
    ModRoute r = route_;
    r.source = static_cast<ModSource>(src_.getSelectedId());
    r.via = static_cast<ModSource>(via_.getSelectedId() - 1);
    r.curve = static_cast<ModCurve>(curve_.getSelectedId() - 1);
    r.rate = rate_.getSelectedId() == 2 ? ModRate::Audio : ModRate::Control;
    r.depth = static_cast<float>(depth_.getValue());
    r.enabled = on_.getToggleState();
    r.locked = lock_.getToggleState();
    // Q-2 (MO-DUP-02) : une source déjà reliée à la même destination n'est pas reprise une deuxième fois
    if (r.source != route_.source) {
      const auto other = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest);
      if (other != 0 && other != route_.id) {
        updating_ = true;
        src_.setSelectedId(static_cast<int>(route_.source), juce::dontSendNotification);
        updating_ = false;
        return;
      }
    }
    if (!(r == route_)) ctx_.proc.modUpdate(r);
  }
  UiContext& ctx_;
  std::uint32_t id_;
  ModRoute route_;
  bool updating_ = false;
  juce::ComboBox src_, via_, curve_, rate_;
  juce::TextButton dest_;
  KeySlider depth_;
  juce::ToggleButton on_, lock_;
  ActionCell remove_, sel_;
  juce::Label status_;
  bool selected_ = false;
};

class ModMatrixPage : public juce::Component {
 public:
  explicit ModMatrixPage(UiContext& c)
      : ctx_(c), add_(nomenclatureText("eng.mod.add", nomen::kOut, "Ajouter"), tok::mod), fromInspector_(nomenclatureText("eng.mod.from", nomen::kOut, "= Inspector"), tok::mod),
        curveEd_("ROUTE CUSTOM CURVE", tok::mod, false) {
    for (int s = 1; s < kNumModSources; ++s) src_.addItem(modSourceLabel(static_cast<ModSource>(s)), s);
    src_.setSelectedId(static_cast<int>(ModSource::Lfo1));
    for (int i = 0; i < kNumParams; ++i)
      if (paramModulatable(static_cast<ParamId>(i))) dst_.addItem(juce::String(paramSpec(i).name) + "  (" + paramSpec(i).stableId + ")", i + 1);
    dst_.setSelectedId(idx(ParamId::WtX) + 1);
    rate_.addItem("Control", 1);
    rate_.addItem("Audio", 2);
    rate_.setSelectedId(1);
    depth_.setSliderStyle(juce::Slider::LinearHorizontal);
    depth_.setRange(-1.0, 1.0, 0.001);
    depth_.setValue(0.3);
    depth_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 18);
    filter_.setTextToShowWhenEmpty(nomenclatureText("eng.mod.filter", nomen::kOut, "filtrer (source ou destination)"), tok::textMute);
    filter_.onTextChange = [this] { rebuild(true); };
    fromInspector_.onClick = [this] { dst_.setSelectedId(idx(ctx_.inspected) + 1); };
    add_.onClick = [this] {
      ModRoute r;
      r.source = static_cast<ModSource>(src_.getSelectedId());
      r.dest = static_cast<ParamId>(dst_.getSelectedId() - 1);
      r.depth = static_cast<float>(depth_.getValue());
      r.rate = rate_.getSelectedId() == 2 ? ModRate::Audio : ModRate::Control;
      if (modLinkedId(ctx_.proc.currentMod(), r.source, r.dest) == 0) ctx_.proc.modAdd(r);  // O-1k (MO-DUP-01)
      rebuild(true);
    };
    curveEd_.onCommit = [this](int n, const float* x, const float* y) {
      const auto m = ctx_.proc.currentMod();
      for (auto r : m.routes)
        if (r.id == curveRoute_) {
          r.curve = ModCurve::Custom;
          r.numPoints = static_cast<std::uint8_t>(n);
          for (int i = 0; i < n; ++i) r.px[static_cast<size_t>(i)] = x[i], r.py[static_cast<size_t>(i)] = y[i];
          ctx_.proc.modUpdate(r);
        }
    };
    for (auto* x : std::initializer_list<juce::Component*>{&src_, &dst_, &fromInspector_, &rate_, &depth_, &add_, &filter_, &summary_, &vp_}) addAndMakeVisible(*x);
    styleEmptyHint(empty_, {});
    addChildComponent(empty_);
    addChildComponent(curveEd_);
    styled(summary_, 10.5f);
    vp_.setViewedComponent(&list_, false);
    vp_.setScrollBarsShown(true, false);
  }
  void rebuild(bool force) {
    const auto m = ctx_.proc.currentMod();
    const auto st = modRouteStatus(m);
    std::vector<std::uint32_t> ids;
    const auto f = filter_.getText().toLowerCase();
    for (size_t k = 0; k < m.routes.size(); ++k) {
      const auto& r = m.routes[k];
      const juce::String hay = (juce::String(modSourceLabel(r.source)) + " " + paramSpec(r.dest).name + " " + paramSpec(r.dest).stableId).toLowerCase();
      // R2-F (F-03c, NN-11) : filtre d'état de l'outil, même règle que la vue NEURAL
      if ((f.isEmpty() || hay.contains(f)) && (!extraFilter || extraFilter(r, k < st.size() ? st[k] : ModInactive::Active))) ids.push_back(r.id);
    }
    if (force || ids != ids_) {
      ids_ = ids;
      rows_.clear();
      for (auto id : ids) {
        rows_.push_back(std::make_unique<ModRow>(ctx_, id));
        rows_.back()->onEditCurve = [this](std::uint32_t rid) {
          curveRoute_ = rid;
          curveEd_.setVisible(true);
          resized();
        };
        rows_.back()->onSelect = [this](std::uint32_t rid) {
          if (onSelect) onSelect(rid);
        };
        rows_.back()->setSelected(rows_.back()->id() == selected_);
        list_.addAndMakeVisible(*rows_.back());
      }
      layoutRows();
    }
    int audio = 0;
    for (size_t k = 0; k < m.routes.size(); ++k) {
      if (m.routes[k].rate == ModRate::Audio && st[k] == ModInactive::Active) ++audio;
      for (auto& row : rows_)
        if (row->id() == m.routes[k].id) row->set(m.routes[k], st[k]);
      if (m.routes[k].id == curveRoute_) curveEd_.setPoints(m.routes[k].numPoints, m.routes[k].px.data(), m.routes[k].py.data());
    }
    {  // E-05 : liste vide -> message d'aide ; filtre sans résultat -> message du filtre
      const bool none = m.routes.empty(), filtered = !none && ids_.empty();
      const juce::String t = none ? juce::String::fromUTF8("NO MODULATION LINK YET\n1. Choose a source and a destination in the row above.\n2. Set the depth, then press + LINK.\n"
                                                           "A link can also be added from the Inspector (+ MOD).")
                                  : juce::String::fromUTF8("No link matches the filter.");
      if (empty_.getText() != t) {
        empty_.setText(t, juce::dontSendNotification);
        placeEmptyHint(empty_, vp_.getBounds());
      }
      empty_.setVisible(none || filtered);
    }
    summary_.setText(juce::String::fromUTF8("GLOBAL MATRIX  ") + juce::String(static_cast<int>(m.routes.size())) + juce::String::fromUTF8("/64 links (macros included)  ·  active audio-rate ") +
                         juce::String(audio) + juce::String::fromUTF8("/16  ·  specialised FM/CROSS routes: FM Network / Cross Network (separate)"),
                     juce::dontSendNotification);
  }
  // R2-F (F-03c, NN-22) : colonnes de la vue TABLE de la matrice (CLASS sans objet : aucune classe causale sur un lien)
  static juce::StringArray headers() { return {juce::String::fromUTF8("SOURCE \xe2\x86\x92 DEST"), "DEPTH", "CURVE", "RATE", "VIA", "STATUS", "LOCK"}; }
  std::function<void(std::uint32_t)> onSelect;
  std::function<bool(const ModRoute&, ModInactive)> extraFilter;
  void setSelected(std::uint32_t id) {
    selected_ = id;
    for (auto& r : rows_) {
      r->setSelected(r->id() == id);
      if (r->id() == id && vp_.isShowing()) {
        const int top = vp_.getViewPositionY(), h = vp_.getViewHeight();
        if (r->getY() < top || r->getBottom() > top + h) vp_.setViewPosition(0, r->getY());
      }
    }
  }
  ModRow* rowFor(std::uint32_t id) const {
    for (const auto& r : rows_)
      if (r->id() == id) return r.get();
    return nullptr;
  }
  const std::vector<std::unique_ptr<ModRow>>& rows() const { return rows_; }
  juce::TextEditor& filterField() { return filter_; }
  void focusAdd() { src_.grabKeyboardFocus(); }
  // sélecteur d'ajout existant (F-03d, NN-03) : source, destination modulable, touche d'ajout
  juce::ComboBox& sourceSelector() { return src_; }
  juce::ComboBox& destSelector() { return dst_; }
  ActionCell& addKey() { return add_; }
  void layoutRows() {
    const int w = std::max(560, vp_.getWidth() - 12);  // R2-E (E-03) : la liste suit la largeur (deux lignes par lien sous 1 000 px)
    const int h = w < 1000 ? 60 : 30;
    for (size_t k = 0; k < rows_.size(); ++k) rows_[k]->setBounds(0, static_cast<int>(k) * (h + 2), w, h);
    list_.setSize(w, std::max(40, static_cast<int>(rows_.size()) * (h + 2)));
  }
  void resized() override {
    auto r = getLocalBounds();
    flowRow(r, {{&src_, 150}, {&dst_, 300}, {&fromInspector_, 124}, {&rate_, 90}, {&depth_, 200}, {&add_, 90}, {&filter_, -150}}, 30);
    summary_.setBounds(r.removeFromTop(22));
    if (curveEd_.isVisible()) curveEd_.setBounds(r.removeFromBottom(150).removeFromLeft(420));
    head_ = r.removeFromTop(18);  // R2-F (F-03c) : en-têtes de colonnes
    vp_.setBounds(r.reduced(1));
    placeEmptyHint(empty_, vp_.getBounds());
    layoutRows();
  }
  void paint(juce::Graphics& g) override {
    frameList(g, vp_.getBounds().expanded(1));
    // en-têtes alignés sur les rangées d'une ligne ; liste en deux lignes : en-têtes à la suite
    g.setFont(uiFont(10.0f, true));
    g.setColour(tok::textDim);
    const auto h = headers();
    if (vp_.getWidth() - 12 >= 1000) {
      const int x0 = vp_.getX() + 3, xs[7] = {0, 308, 478, 636, 714, 940, 882};
      for (int k = 0; k < 7; ++k) g.drawText(h[k], x0 + xs[k], head_.getY(), 160, head_.getHeight(), juce::Justification::centredLeft, false);
    } else {
      g.drawText(h.joinIntoString(juce::String::fromUTF8("  \xc2\xb7  ")), head_.reduced(4, 0), juce::Justification::centredLeft, true);
    }
  }

 private:
  juce::Rectangle<int> head_;
  std::uint32_t selected_ = 0;
  UiContext& ctx_;
  juce::ComboBox src_, dst_, rate_;
  juce::Slider depth_;
  ActionCell add_, fromInspector_;
  juce::TextEditor filter_;
  juce::Label summary_, empty_;
  juce::Viewport vp_;
  juce::Component list_;
  std::vector<std::unique_ptr<ModRow>> rows_;
  std::vector<std::uint32_t> ids_;
  PointCurveEditor curveEd_;
  std::uint32_t curveRoute_ = 0;
};

// ================================================================ R2-F (F-03c) : MODULATION en vues NEURAL et TABLE
// Carte de focus d'un lien de la matrice : identité, état, profondeur au clavier, courbe, VIA, cadence, LOCK ; écritures par
// les transactions existantes de la matrice (modUpdate, modRemove), comme la liste (NN-17).
class MatrixCard : public juce::Component {
 public:
  explicit MatrixCard(UiContext& c)
      : ctx_(c), edit_(juce::String::fromUTF8("EDIT DEPTH (Enter)"), tok::mod), remove_(nomenclatureText("eng.mod.remove", nomen::kOut, "Retirer") + " (Delete)", tok::mod) {
    depth_.setSliderStyle(juce::Slider::LinearHorizontal);
    depth_.setRange(-1.0, 1.0, 0.001);
    depth_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 56, 18);
    depth_.setDoubleClickReturnValue(true, 0.0);
    depth_.setColour(juce::Slider::trackColourId, tok::mod);
    depth_.setTitle("Depth");
    depth_.onValueChange = [this] {
      if (!updating_ && !depth_.isMouseButtonDown()) push();
    };
    depth_.onDragEnd = [this] { push(); };
    lock_.setButtonText("LOCK");
    lock_.setTitle("Lock against Randomize / Mutate");
    lock_.onClick = [this] { push(); };
    edit_.setComponentID("action:eng.view.editdepth");
    remove_.setComponentID("action:eng.view.route");
    edit_.onClick = [this] { editDepth(); };
    remove_.onClick = [this] {
      if (id_ != 0) ctx_.proc.modRemove(id_);
      if (onRemoved) onRemoved();
    };
    for (auto* x : std::initializer_list<juce::Component*>{&depth_, &lock_, &edit_, &remove_}) addChildComponent(*x);
  }
  std::function<void()> onRemoved;
  void show(std::uint32_t id, const juce::String& nodeTitle) {
    id_ = 0;
    rows_.clear();
    const auto m = ctx_.proc.currentMod();
    const auto st = modRouteStatus(m);
    for (size_t k = 0; k < m.routes.size(); ++k)
      if (m.routes[k].id == id && id != 0) {
        id_ = id;
        route_ = m.routes[k];
        updating_ = true;
        if (!depth_.isMouseButtonDown()) depth_.setValue(route_.depth, juce::dontSendNotification);
        lock_.setToggleState(route_.locked, juce::dontSendNotification);
        updating_ = false;
        title_ = juce::String(modSourceLabel(route_.source)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + paramSpec(route_.dest).name;
        rows_ = {{"LINK ID", "#" + juce::String(static_cast<int>(id)) + "  (StableModRouteID)"},
                 {"STATUS", engineText(modInactiveText(k < st.size() ? st[k] : ModInactive::Active))},
                 {"DEPTH", {}},
                 {"CURVE", modCurveName(route_.curve)},
                 {"VIA", route_.via == ModSource::None ? juce::String("(none)") : juce::String(modSourceLabel(route_.via))},
                 {"RATE", route_.rate == ModRate::Audio ? "Audio" : "Control"},
                 {"LOCK", {}},
                 {"DEST ID", paramSpec(route_.dest).stableId}};
      }
    if (id_ == 0) {
      int links = static_cast<int>(m.routes.size()), inactive = 0;
      for (auto x : st) inactive += x != ModInactive::Active ? 1 : 0;
      title_ = nodeTitle.isEmpty() ? juce::String("NO SELECTION") : "NODE  " + nodeTitle;
      rows_ = {{"LINKS", juce::String(links) + " / 64, " + juce::String(inactive) + " inactive"},
               {"SELECT", juce::String::fromUTF8("click a source, a domain or a link, or arrows")},
               {"ADD", juce::String::fromUTF8("+ LINK: source and modulatable destination selector (TABLE)")}};
    }
    for (auto* x : std::initializer_list<juce::Component*>{&depth_, &lock_, &edit_, &remove_}) x->setVisible(id_ != 0);
    resized();
    repaint();
  }
  std::uint32_t linkId() const { return id_; }
  juce::String row(const juce::String& key) const {
    for (const auto& [k, v] : rows_)
      if (k == key) return v;
    return {};
  }
  const juce::String& title() const { return title_; }
  KeySlider& depth() { return depth_; }
  juce::ToggleButton& lock() { return lock_; }
  ActionCell& removeKey() { return remove_; }
  void editDepth() {
    if (id_ == 0) return;
    depth_.grabKeyboardFocus();
    depth_.showTextBox();
  }
  static sbd::r2::HudMount mount() {
    sbd::r2::HudMount m;
    m.domain = sbd::r2::Domain::Neutral;
    m.title = "FOCUS";
    m.source = "selection (view state, not saved)";
    m.natures = {sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
    m.flat = true;
    return m;
  }
  juce::Rectangle<float> content() const {
    juce::Image scratch(juce::Image::ARGB, 1, 1, true);
    juce::Graphics g(scratch);
    return sbd::r2::paintHudMount(g, getLocalBounds(), mount()).reduced(8.0f, 6.0f);
  }
  void resized() override {
    auto c = content();
    auto keys = c;
    for (auto* k : {&remove_, &edit_})
      if (k->isVisible()) k->setBounds(keys.removeFromBottom(30.0f).reduced(0.0f, 2.0f).toNearestInt());
    c.removeFromTop(28.0f);
    for (const auto& [k, v] : rows_) {
      auto r = c.removeFromTop(k == "DEPTH" ? 26.0f : 19.0f);
      if (k == "DEPTH") depth_.setBounds(r.withTrimmedLeft(86.0f).toNearestInt());
      if (k == "LOCK") lock_.setBounds(r.withTrimmedLeft(82.0f).withWidth(90.0f).toNearestInt());
    }
  }
  void paint(juce::Graphics& g) override {
    auto c = sbd::r2::paintHudMount(g, getLocalBounds(), mount()).reduced(8.0f, 6.0f);
    g.setColour(tok::text);
    g.setFont(sbd::r2::labelFont(13.0f, true));
    g.drawFittedText(title_, c.removeFromTop(22.0f).toNearestInt(), juce::Justification::centredLeft, 1, 1.0f);
    c.removeFromTop(6.0f);
    for (const auto& [k, v] : rows_) {
      auto r = c.removeFromTop(k == "DEPTH" ? 26.0f : 19.0f);
      g.setFont(sbd::r2::labelFont(10.5f, true));
      g.setColour(tok::textDim);
      g.drawText(k, r.removeFromLeft(86.0f), juce::Justification::centredLeft, false);
      g.setFont(sbd::r2::valueFont(11.0f));
      g.setColour(tok::text);
      g.drawFittedText(v, r.toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
    }
  }

 private:
  void push() {
    if (updating_ || id_ == 0) return;
    ModRoute r = route_;
    r.depth = static_cast<float>(depth_.getValue());
    r.locked = lock_.getToggleState();
    if (!(r == route_)) {
      ctx_.proc.modUpdate(r);
      route_ = r;
    }
  }
  UiContext& ctx_;
  std::uint32_t id_ = 0;
  ModRoute route_;
  bool updating_ = false;
  KeySlider depth_;
  juce::ToggleButton lock_;
  ActionCell edit_, remove_;
  juce::String title_;
  std::vector<std::pair<juce::String, juce::String>> rows_;
};

// Outil MODULATION : barre, vue NEURAL (peintre de F-02) et carte, ou vue TABLE (liste actuelle complétée).
class MatrixTool : public juce::Component, public NeuralHost, public MatrixToolApi {
 public:
  explicit MatrixTool(UiContext& c)
      : ctx_(c), viewTabs_(tok::mod), stateTabs_(tok::mod), link_(juce::String::fromUTF8("+ LINK"), tok::mod), neural_(*this, "Modulation matrix, NEURAL view"), card_(c), page_(c) {
    viewTabs_.setTabs({nomenclatureText("eng.view.neural", nomen::kTitle, "NEURAL"), nomenclatureText("eng.view.table", nomen::kTitle, "TABLE")});
    viewTabs_.setComponentID("eng.view");
    viewTabs_.setTitle("View: NEURAL or TABLE");
    viewTabs_.onChange = [this](int k) { setView(k); };
    stateTabs_.setTabs({"ALL", "ACTIVE", "INACTIVE", "MODULATED"});
    stateTabs_.setComponentID("eng.view.state");
    stateTabs_.setTitle("Link state filter");
    stateTabs_.onChange = [this](int k) {
      stateFilter_ = k;
      page_.rebuild(true);
      rebuild();
    };
    link_.setComponentID("action:eng.view.link");
    link_.setTitle("Add a link: source and modulatable destination selector");
    link_.onClick = [this] {
      setView(1);
      page_.focusAdd();
    };
    filter_.setTextToShowWhenEmpty(juce::String::fromUTF8("Filter source / dest\xe2\x80\xa6"), tok::textMute);
    filter_.setTitle("Filter source / dest");
    filter_.onTextChange = [this] {  // même filtre texte que la liste (NN-11), appliqué tout de suite aux deux vues
      if (syncing_) return;
      syncing_ = true;
      page_.filterField().setText(filter_.getText(), false);
      page_.rebuild(true);
      syncing_ = false;
      rebuild();
    };
    auto prev = page_.filterField().onTextChange;
    page_.filterField().onTextChange = [this, prev] {
      if (prev) prev();
      if (syncing_) return;
      syncing_ = true;
      filter_.setText(page_.filterField().getText(), false);
      syncing_ = false;
      rebuild();
    };
    page_.onSelect = [this](std::uint32_t id) { selectLink(id, false); };
    page_.extraFilter = [this](const ModRoute& r, ModInactive st) { return passes(r, st); };
    card_.onRemoved = [this] {
      id_ = 0;
      refresh(true);
    };
    for (auto* l : {&counter_, &hint_}) {
      l->setFont(sbd::r2::labelFont(11.0f));
      l->setColour(juce::Label::textColourId, tok::textDim);
      l->setInterceptsMouseClicks(false, false);
    }
    counter_.setJustificationType(juce::Justification::centredRight);
    sbd::r2::HudMount m;
    m.domain = sbd::r2::Domain::Mod;
    m.title = juce::String::fromUTF8("MODULATION  \xc2\xb7  NEURAL");
    m.source = ctx_.eng7 ? juce::String::fromUTF8("One matrix for the whole sound \xc2\xb7 a lit source is moving now")  // R2-S : mots validés
                         : juce::String("global matrix (StableModRouteID) ; node activity = published sources (engine)");
    m.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
    m.flat = true;
    neural_.setMount(m);
    for (auto* x : std::initializer_list<juce::Component*>{&viewTabs_, &stateTabs_, &link_, &filter_, &counter_, &hint_, &neural_, &card_}) addAndMakeVisible(x);
    addChildComponent(page_);
    lastInspected_ = ctx_.inspected;
    refresh(true);
    setView(ctx_.netView[2]);
  }
  ModMatrixPage& page() { return page_; }
  // ---- MatrixToolApi (tests, navigation)
  int view() const override { return view_; }
  std::uint32_t selectedLink() const override { return id_; }
  int focusKey() const override { return focusKey_; }
  int rebuilds() const override { return rebuilds_; }
  int dataRevision() const override { return revision_; }
  NeuralView& neuralView() override { return neural_; }
  NeuralHost& host() override { return *this; }
  juce::String cardTitle() const override { return card_.title(); }
  juce::String cardRow(const juce::String& key) const override { return card_.row(key); }
  juce::Slider* cardDepth() override { return card_.linkId() != 0 ? &card_.depth() : nullptr; }
  juce::Button* cardLock() override { return card_.linkId() != 0 ? &card_.lock() : nullptr; }
  juce::Button* cardRemove() override { return card_.linkId() != 0 ? &card_.removeKey() : nullptr; }
  std::vector<std::uint32_t> tableIds() const override {
    std::vector<std::uint32_t> v;
    for (const auto& r : page_.rows()) v.push_back(r->id());
    return v;
  }
  juce::StringArray tableHeaders() const override { return ModMatrixPage::headers(); }
  juce::Component* tableRow(std::uint32_t id) override { return page_.rowFor(id); }
  juce::Slider* rowDepth(std::uint32_t id) override { return page_.rowFor(id) != nullptr ? &page_.rowFor(id)->depthSlider() : nullptr; }
  juce::Button* rowLock(std::uint32_t id) override { return page_.rowFor(id) != nullptr ? &page_.rowFor(id)->lockButton() : nullptr; }
  juce::Button* rowRemove(std::uint32_t id) override { return page_.rowFor(id) != nullptr ? &page_.rowFor(id)->removeKey() : nullptr; }
  juce::String rowStatus(std::uint32_t id) const override { return page_.rowFor(id) != nullptr ? page_.rowFor(id)->statusText() : juce::String(); }
  juce::Button* rowOn(std::uint32_t id) override { return page_.rowFor(id) != nullptr ? &page_.rowFor(id)->onButton() : nullptr; }
  juce::ComboBox& addSourceSelector() override { return page_.sourceSelector(); }
  juce::ComboBox& addDestSelector() override { return page_.destSelector(); }
  juce::Button& addKey() override { return page_.addKey(); }
  bool rowSelected(std::uint32_t id) const override { return page_.rowFor(id) != nullptr && page_.rowFor(id)->selected(); }
  TabStrip& viewTabs() override { return viewTabs_; }
  TabStrip& stateFilterTabs() override { return stateTabs_; }
  juce::TextEditor& filterText() override { return filter_; }
  ActionCell& addLinkKey() override { return link_; }

  void setView(int v) override {
    view_ = juce::jlimit(0, 1, v);
    ctx_.netView[2] = view_;  // état d'interface (NN-23) : aucune écriture d'état sonore (NN-20)
    viewTabs_.setCurrent(view_);
    neural_.setVisible(view_ == 0);
    card_.setVisible(view_ == 0);
    link_.setVisible(view_ == 0);
    filter_.setVisible(view_ == 0);  // TABLE : champ de filtre de la liste (même texte)
    page_.setVisible(view_ == 1);
    hint_.setText(view_ == 0 ? (ctx_.eng7 ? juce::String::fromUTF8("Keyboard: arrows move between nodes \xc2\xb7 Tab: links of the node \xc2\xb7 Enter: depth \xc2\xb7 "
                                                                    "Delete: remove (Undo) \xc2\xb7 Esc: leave")  // R2-S : mots validés
                                          : juce::String::fromUTF8("Keyboard: arrows node to node \xc2\xb7 Tab links of the node \xc2\xb7 Enter edit depth \xc2\xb7 Delete remove (validated, Undo) \xc2\xb7 "
                                                                   "Esc leave \xc2\xb7 + LINK: selector in TABLE \xc2\xb7 the view choice is not saved in the preset"))
                             : juce::String::fromUTF8("Keyboard: Tab / Shift+Tab cells \xc2\xb7 arrows and Enter on DEPTH \xc2\xb7 LOCK protects the link from Randomize / Mutate \xc2\xb7 "
                                                      "the view choice is not saved in the preset"),
                  juce::dontSendNotification);
    if (view_ == 1) page_.rebuild(false);
    resized();
  }
  bool passes(const ModRoute& r, ModInactive st) const {
    switch (stateFilter_) {
      case 1: return st == ModInactive::Active;
      case 2: return st != ModInactive::Active;
      case 3: return st == ModInactive::Active && ctx_.watch.published() && ctx_.proc.telemetry().modulated[static_cast<size_t>(idx(r.dest))].load() != 0;
      default: return true;
    }
  }
  void tick() {
    if (pending_ && isShowing()) rebuild();
    // NN-19 : un paramètre montré par l'Inspector depuis ailleurs, cible d'un seul lien, sélectionne ce lien
    if (ctx_.inspected != lastInspected_) {
      lastInspected_ = ctx_.inspected;
      std::uint32_t only = 0;
      int n = 0;
      for (const auto& r : state_.routes)
        if (r.dest == ctx_.inspected) {
          only = r.id;
          ++n;
        }
      if (n == 1 && only != id_) {
        id_ = only;
        focusOnSource();
        page_.setSelected(id_);
        rebuild();
      }
    }
    refresh(false);
    if (view_ == 1) page_.rebuild(false);
  }
  // vue de 260 au moins, comme FM et CROSS : à 960 × 640 avec l'Inspector en bas, l'outil tient sans défilement
  // (300 faisait apparaître une barre de défilement et cachait à moitié la ligne d'aide du clavier, run 84)
  int minimumHeight(int width) const {
    juce::Rectangle<int> a(0, 0, width, 1000);
    return const_cast<MatrixTool*>(this)->layoutBar(&a, false) + 6 + 260 + 4 + 22;
  }
  void resized() override {
    auto r = getLocalBounds();
    hint_.setBounds(r.removeFromBottom(22));
    r.removeFromBottom(4);
    layoutBar(&r, true);
    r.removeFromTop(6);
    page_.setBounds(r);
    auto n = r;
    card_.setBounds(n.removeFromRight(juce::jlimit(200, 300, n.getWidth() / 3)));
    n.removeFromRight(10);
    neural_.setBounds(n);
    if (isShowing()) rebuild();  // outil masqué : reconstruction au prochain affichage (GC-01, GP-06)
    else pending_ = true;
  }

  // ---- hôte de la vue NEURAL
  UiContext& context() override { return ctx_; }
  int toolIndex() const override { return 2; }
  void hostFocusNode(int key) override {
    if (key >= 20000) {
      focusDomain_ = key - 20000;
      focusKey_ = -1;
    } else {
      focusKey_ = key;
      focusDomain_ = -1;
    }
    id_ = 0;
    page_.setSelected(0);
    rebuild();
  }
  void hostSelectLink(int linkIndex, bool keepNode) override {
    const auto& sc = neural_.scene();
    if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
    const auto& l = sc.links[static_cast<size_t>(linkIndex)];
    if (l.id == 0 || l.bundle > 1) {  // faisceau : sa source au focus (dépliage, NN-13)
      hostFocusNode(sc.nodes[static_cast<size_t>(l.from)].key);
      return;
    }
    selectLink(l.id, keepNode);
  }
  void hostClearLink() override {
    id_ = 0;
    page_.setSelected(0);
    rebuild();
  }
  void hostClearSelection() override {
    id_ = 0;
    focusKey_ = -1;
    focusDomain_ = -1;
    page_.setSelected(0);
    rebuild();
  }
  void hostSetHover(int linkIndex) override {
    const auto& sc = neural_.scene();
    const std::uint32_t id = linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) ? sc.links[static_cast<size_t>(linkIndex)].id : 0;
    if (id == hover_) return;
    hover_ = id;
    auto s = sc;
    s.hoverLink = id != 0 ? linkIndex : -1;
    neural_.setScene(std::move(s));
  }
  bool hostLinkPresent(int linkIndex) const override {
    const auto& sc = neural_.scene();
    return linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) && sc.links[static_cast<size_t>(linkIndex)].id != 0;
  }
  void hostActivate(int linkIndex) override {
    if (!hostLinkPresent(linkIndex)) return;
    selectLink(neural_.scene().links[static_cast<size_t>(linkIndex)].id, true);
    card_.editDepth();
  }
  void hostRemove(int linkIndex) override {
    if (!hostLinkPresent(linkIndex)) return;
    ctx_.proc.modRemove(neural_.scene().links[static_cast<size_t>(linkIndex)].id);  // transaction de la matrice (Undo)
    id_ = 0;
    page_.setSelected(0);
    refresh(true);
  }
  void selectLink(std::uint32_t id, bool keepNode) override {
    id_ = id;
    const ModRoute* r = find(id);
    if (r != nullptr) {
      const int src = static_cast<int>(r->source), dst = 10000 + idx(r->dest);
      if (!(keepNode && (focusKey_ == src || focusKey_ == dst))) focusOnSource();
      if (ctx_.select) ctx_.select(r->dest);  // NN-19 : destination dans l'Inspector
      lastInspected_ = ctx_.inspected;
    }
    page_.setSelected(id_);
    rebuild();
  }

 private:
  const ModRoute* find(std::uint32_t id) const {
    for (const auto& r : state_.routes)
      if (r.id == id) return &r;
    return nullptr;
  }
  // Effective publiée d'une destination modulée, normalisée comme l'anneau des commandes (paramètre hôte) ; -1 sinon
  float effectiveNorm(ParamId id) const {
    const auto i = static_cast<size_t>(idx(id));
    auto& t = ctx_.proc.telemetry();
    if (t.modulated[i].load(std::memory_order_relaxed) == 0) return -1.0f;
    const auto& ps = ctx_.proc.getParameters();
    auto* p = static_cast<int>(i) < ps.size() ? dynamic_cast<juce::RangedAudioParameter*>(ps[static_cast<int>(i)]) : nullptr;
    if (p == nullptr) return -1.0f;
    const float e = t.effective[i].load(std::memory_order_relaxed);
    return std::isfinite(e) ? juce::jlimit(0.0f, 1.0f, p->convertTo0to1(e)) : -1.0f;
  }
  void focusOnSource() {
    if (const auto* r = find(id_)) {
      focusKey_ = static_cast<int>(r->source);
      focusDomain_ = -1;
    }
  }
  // lecture du modèle ; signature quantifiée (repeint seulement si quelque chose change, GS-03)
  void refresh(bool force) {
    const auto m = ctx_.proc.currentMod();
    const auto st = modRouteStatus(m);
    std::vector<long long> sig;
    sig.reserve(16 + m.routes.size() * 8);
    for (size_t k = 0; k < m.routes.size(); ++k) {
      const auto& r = m.routes[k];
      sig.push_back(static_cast<long long>(r.id));
      sig.push_back(static_cast<long long>(r.source) * 100000 + idx(r.dest));
      sig.push_back(std::llround(r.depth * 1000.0f));
      sig.push_back((static_cast<long long>(r.curve) << 8) | (static_cast<long long>(r.rate) << 4) | (r.enabled ? 2 : 0) | (r.locked ? 1 : 0));
      sig.push_back(static_cast<long long>(r.via) * 10 + static_cast<long long>(r.polarity) * 2 + (r.invert ? 1 : 0));
      sig.push_back(static_cast<long long>(k < st.size() ? st[k] : ModInactive::Active));
    }
    const bool pub = ctx_.watch.published();
    const bool act = pub && DisplayPrefs::reactive();  // G-03a (mode OFF, groupe 1) : ni activité des sources ni anneaux
    sig.push_back(act ? 1 : 0);
    if (act) {
      for (int s = 0; s < kNumModSources; ++s) sig.push_back(std::llround(ctx_.proc.telemetry().sources[static_cast<size_t>(s)].load() * 100.0f));
      for (const auto& r : m.routes) {  // F-03d-0 (NN-02) : anneau Effective des destinations publiées modulées, au centième
        const float e = effectiveNorm(r.dest);
        sig.push_back(e < 0.0f ? -1 : std::llround(e * 100.0f));
      }
    }
    if (stateFilter_ == 3 && pub)
      for (const auto& r : m.routes) sig.push_back(ctx_.proc.telemetry().modulated[static_cast<size_t>(idx(r.dest))].load());
    if (!force && sig == signature_) return;
    ++revision_;
    signature_ = std::move(sig);
    state_ = m;
    status_ = st;
    if (id_ != 0 && find(id_) == nullptr) id_ = 0;  // lien retiré ailleurs
    rebuild();
  }
  void rebuild() {
    pending_ = false;
    ++rebuilds_;
    sbd::r2::net::MatrixData d;
    layout_.sync(state_);  // ordre stable sur la matrice complète (NN-10), quel que soit le filtre
    for (size_t k = 0; k < state_.routes.size(); ++k)
      if (passes(state_.routes[k], k < status_.size() ? status_[k] : ModInactive::Active)) {
        d.state.routes.push_back(state_.routes[k]);
        d.status.push_back(k < status_.size() ? status_[k] : ModInactive::Active);
      }
    if (ctx_.watch.published() && DisplayPrefs::reactive()) {  // G-03a (mode OFF, groupe 1)
      std::array<float, kNumModSources> v{};
      for (int s = 0; s < kNumModSources; ++s) v[static_cast<size_t>(s)] = ctx_.proc.telemetry().sources[static_cast<size_t>(s)].load();
      d.sources = v;
      for (const auto& r : state_.routes)  // F-03d-0 (NN-02) : destinations publiées modulées seulement
        if (const float e = effectiveNorm(r.dest); e >= 0.0f) d.destEffective[idx(r.dest)] = e;
    }
    sbd::r2::net::ViewState v;
    v.focusKey = focusKey_;
    v.focusDomain = focusDomain_;
    v.focusRoute = id_;
    v.filter = filter_.getText().trim();
    auto s = sbd::r2::net::matrixScene(neural_.sceneArea(), d, layout_, v);
    s.hoverLink = -1;
    for (size_t k = 0; k < s.links.size(); ++k)
      if (hover_ != 0 && s.links[k].id == hover_) s.hoverLink = static_cast<int>(k);
    neural_.setScene(std::move(s));
    juce::String nodeTitle;
    if (focusKey_ > 0 && focusKey_ < kNumModSources) nodeTitle = modSourceLabel(static_cast<ModSource>(focusKey_));
    if (focusDomain_ >= 0) nodeTitle = sbd::r2::net::MatrixLayout::domainName(focusDomain_);
    card_.show(id_, nodeTitle);
    int inactive = 0;
    for (auto x : status_) inactive += x != ModInactive::Active ? 1 : 0;
    counter_.setText(juce::String(static_cast<int>(state_.routes.size())) + juce::String::fromUTF8(" / 64 links \xc2\xb7 ") + juce::String(inactive) + " inactive" +
                         (neural_.scene().bundled ? juce::String::fromUTF8(" \xc2\xb7 bundled above 24") : juce::String()),
                     juce::dontSendNotification);
  }
  int layoutBar(juce::Rectangle<int>* area, bool apply) {
    const int width = area != nullptr ? area->getWidth() : 0;
    std::vector<std::pair<juce::Component*, int>> items{{&viewTabs_, std::max(viewTabs_.preferredWidth(), viewTabs_.r1Width()) + 8},
                                                        {&stateTabs_, std::max(stateTabs_.preferredWidth(), stateTabs_.r1Width()) + 8}};
    if (view_ == 0) {
      items.push_back({&link_, std::max(120, link_.r1Width())});
      items.push_back({&filter_, 200});
    }
    constexpr int kRowH = 34, kGap = 10, kCounterW = 300;
    std::vector<std::vector<std::pair<juce::Component*, int>>> rows(1);
    int x = 0;
    for (const auto& [c, w0] : items) {
      const int w = std::min(w0, std::max(60, width));
      if (x > 0 && x + w > width) {
        rows.emplace_back();
        x = 0;
      }
      rows.back().push_back({c, w});
      x += w + kGap;
    }
    const bool inl = x + kCounterW <= width;
    const int n = static_cast<int>(rows.size()) + (inl ? 0 : 1);
    if (apply && area != nullptr) {
      auto bar = area->removeFromTop(n * kRowH);
      for (size_t r = 0; r < rows.size(); ++r) {
        auto row = bar.removeFromTop(kRowH);
        for (const auto& [c, w] : rows[r]) {
          c->setBounds(row.removeFromLeft(w).reduced(0, 3));
          row.removeFromLeft(kGap);
        }
        if (r + 1 == rows.size() && inl) counter_.setBounds(row.removeFromRight(std::min(kCounterW, row.getWidth())).reduced(4, 4));
      }
      if (!inl) counter_.setBounds(bar.removeFromTop(kRowH).reduced(4, 4));
    }
    return n * kRowH;
  }

  UiContext& ctx_;
  TabStrip viewTabs_, stateTabs_;
  ActionCell link_;
  juce::TextEditor filter_;
  juce::Label counter_, hint_;
  NeuralView neural_;
  MatrixCard card_;
  ModMatrixPage page_;
  sbd::r2::net::MatrixLayout layout_;
  ModMatrixState state_;
  std::vector<ModInactive> status_;
  std::vector<long long> signature_;
  std::uint32_t id_ = 0, hover_ = 0;
  int view_ = 0, focusKey_ = -1, focusDomain_ = -1, stateFilter_ = 0, rebuilds_ = 0, revision_ = 0;
  bool syncing_ = false, pending_ = false;
  ParamId lastInspected_ = ParamId::Count;
};

// ================================================================ Bank Laboratory : éditeur de formes (ARCH-G4.1 §3)
class WaveEditor0 : public juce::Component {  // R2-R : ancien éditeur (page en service tant que l'interrupteur est éteint)
 public:
  static constexpr int kPoints = 64;
  explicit WaveEditor0(UiContext& c)
      : ctx_(c), apply_(nomenclatureText("eng.bank.apply", nomen::kOut, "Appliquer la forme"), tok::wt), revert_(nomenclatureText("eng.bank.revert", nomen::kOut, "Reprendre"), tok::text),
        gen_(nomenclatureText("eng.bank.generate", nomen::kOut, juce::String::fromUTF8("Générer")), tok::wt),
        saveLib_(nomenclatureText("eng.bank.save", nomen::kOut, "Enregistrer .sdwt"), tok::wt), loadLib_(nomenclatureText("eng.bank.load", nomen::kOut, "Charger"), tok::wt) {
    styled(info_, 10.5f, true, tok::textDim);
    // R2-E (E-06, EC-31) : le dessin se modifie aussi au clavier (même brouillon qu'à la souris, validé par APPLY SHAPE)
    setWantsKeyboardFocus(true);
    setTitle("Wave shape drawing");
    describeSelection();
    wave_.setSliderStyle(juce::Slider::LinearHorizontal);
    wave_.setTextBoxStyle(juce::Slider::TextBoxLeft, false, 48, 18);
    wave_.setTitle("Shape");
    wave_.onValueChange = [this] { loadWave(); };
    apply_.setTooltip(juce::String::fromUTF8("Replaces the selected shape in a copy of the bank (new bank, undoable)"));
    apply_.onClick = [this] {
      std::vector<std::pair<double, double>> pts;
      for (int i = 0; i < kPoints; ++i) pts.emplace_back(static_cast<double>(i) / kPoints, pts_[static_cast<size_t>(i)]);
      ctx_.proc.editCurrentWave(static_cast<int>(wave_.getValue()), drawnWave(pts));
    };
    revert_.onClick = [this] { loadWave(); };
    for (int k = 0; k < static_cast<int>(WtProcedure::Count); ++k) proc_.addItem(procedureName(static_cast<WtProcedure>(k)), k + 1);
    proc_.setSelectedId(1);
    grid_.addItem("16 x 1", 1);
    grid_.addItem("16 x 4", 2);
    grid_.addItem("64 x 16", 3);
    grid_.setSelectedId(2);
    for (auto* s : {&seed_, &amount_}) {
      s->setSliderStyle(juce::Slider::LinearHorizontal);
      s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 18);
    }
    seed_.setRange(0, 999, 1);
    seed_.setTitle("Seed");
    amount_.setRange(0.0, 1.0, 0.01);
    amount_.setValue(0.6);
    amount_.setTitle(juce::String::fromUTF8("Intensity"));
    gen_.onClick = [this] {
      const int g = grid_.getSelectedId();
      const int nx = g == 3 ? 64 : 16, ny = g == 1 ? 1 : (g == 2 ? 4 : 16);
      ctx_.proc.generateBank(static_cast<WtProcedure>(proc_.getSelectedId() - 1), nx, ny, static_cast<std::uint64_t>(seed_.getValue()), amount_.getValue());
    };
    name_.setTextToShowWhenEmpty("bank name", tok::textMute);
    saveLib_.onClick = [this] {
      ctx_.proc.saveBankToLibrary(name_.getText().toStdString());
      libCount_ = -1;
    };
    loadLib_.onClick = [this] {
      const int k = lib_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(libFiles_.size())) ctx_.proc.loadBankFromLibrary(libFiles_[static_cast<size_t>(k)].path);
    };
    for (auto* x : std::initializer_list<juce::Component*>{&info_, &wave_, &apply_, &revert_, &proc_, &grid_, &seed_, &amount_, &gen_, &name_, &saveLib_, &lib_, &loadLib_})
      addAndMakeVisible(*x);
    pts_.fill(0.0);
  }
  void refresh() {
    const auto id = ctx_.proc.currentBank();
    if (id != bankId_) {
      bankId_ = id;
      bank_ = resolveBank(id);
      const int n = bank_ ? bank_->numWaves() : 1;
      wave_.setRange(0, std::max(1, n - 1), 1);
      wave_.setValue(std::min(wave_.getValue(), static_cast<double>(n - 1)), juce::dontSendNotification);
      loadWave();
    }
    const auto files = ctx_.proc.bankLibrary();
    if (static_cast<int>(files.size()) != libCount_) {
      libCount_ = static_cast<int>(files.size());
      libFiles_ = files;
      lib_.clear(juce::dontSendNotification);
      for (size_t k = 0; k < files.size(); ++k)
        lib_.addItem(juce::String(files[k].name) + "  (" + juce::String(files[k].nx) + "x" + juce::String(files[k].ny) + ")", static_cast<int>(k) + 1);
      if (!files.empty()) lib_.setSelectedId(1, juce::dontSendNotification);
    }
    if (bank_)
      info_.setText(juce::String(bank_->name()) + "  " + juce::String(bank_->nx()) + " x " + juce::String(bank_->ny()) + "  |  " + juce::String(bankId_) +
                        juce::String::fromUTF8("  |  library: ") + juce::String(libCount_) + " file(s)",
                    juce::dontSendNotification);
  }
  void paint(juce::Graphics& g) override {
    const auto a = area_.toFloat();
    // DB2-12 option B (clause A-4, approuvée d'avance) : cadre 0.4.1 plat de l'éditeur de banque pleine page (ENG-3),
    // jusqu'à R2-E, à la place de la monture HUD R1 ; tracé et édition inchangés
    g.setColour(tok::glass);
    g.fillRoundedRectangle(a, tok::radius);
    g.setColour(tok::glassEdge);
    g.drawRoundedRectangle(a.reduced(0.5f), tok::radius, 1.0f);
    g.drawHorizontalLine(static_cast<int>(a.getCentreY()), a.getX(), a.getRight());
    if (!orig_.empty()) {
      juce::Path p;
      for (int i = 0; i < 256; ++i) {
        const float x = a.getX() + a.getWidth() * static_cast<float>(i) / 255.0f;
        const float y = a.getCentreY() - 0.45f * a.getHeight() * orig_[static_cast<size_t>(i * 8)];
        i == 0 ? p.startNewSubPath(x, y) : p.lineTo(x, y);
      }
      g.setColour(tok::textMute);
      g.strokePath(p, juce::PathStrokeType(1.0f));
    }
    juce::Path q;
    for (int i = 0; i <= kPoints; ++i) {
      const float x = a.getX() + a.getWidth() * static_cast<float>(i) / static_cast<float>(kPoints);
      const float y = a.getCentreY() - 0.45f * a.getHeight() * static_cast<float>(pts_[static_cast<size_t>(i % kPoints)]);
      i == 0 ? q.startNewSubPath(x, y) : q.lineTo(x, y);
    }
    g.setColour(tok::wt);
    g.strokePath(q, juce::PathStrokeType(2.0f));
    g.setColour(tok::textDim);
    g.setFont(uiFont(10.0f));
    g.drawText(juce::String::fromUTF8("draw with the mouse  (shape ") + juce::String(static_cast<int>(wave_.getValue())) + ")", a.reduced(8.0f).toNearestInt(), juce::Justification::topLeft);
    if (sbd::ui::focusShown(*this, false)) {  // E-06 : focus visible, point sélectionné, aide clavier
      g.setColour(tok::focus);
      g.drawRoundedRectangle(a.reduced(1.0f), tok::radius, 2.0f);
      const float x = a.getX() + a.getWidth() * (static_cast<float>(sel_) + 0.5f) / static_cast<float>(kPoints);
      const float y = a.getCentreY() - 0.45f * a.getHeight() * static_cast<float>(pts_[static_cast<size_t>(sel_)]);
      g.drawVerticalLine(static_cast<int>(x), a.getY() + 2.0f, a.getBottom() - 2.0f);
      g.fillEllipse(x - 4.0f, y - 4.0f, 8.0f, 8.0f);
      g.setColour(tok::textDim);
      g.drawText(juce::String::fromUTF8("keyboard: arrows select and change · Shift: larger step · Delete: zero"), a.reduced(8.0f).toNearestInt(), juce::Justification::bottomLeft);
    }
  }
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }
  int selectedPoint() const { return sel_; }
  bool keyPressed(const juce::KeyPress& key) override {
    if (dragging_) return false;  // jamais pendant un glisser à la souris
    const int code = key.getKeyCode();
    const auto s = static_cast<size_t>(sel_);
    if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) sel_ = juce::jlimit(0, kPoints - 1, sel_ + (code == juce::KeyPress::leftKey ? -1 : 1));
    else if (code == juce::KeyPress::homeKey) sel_ = 0;
    else if (code == juce::KeyPress::endKey) sel_ = kPoints - 1;
    else if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey)
      pts_[s] = juce::jlimit(-1.0, 1.0, std::round((pts_[s] + (key.getModifiers().isShiftDown() ? 0.10 : 0.01) * (code == juce::KeyPress::upKey ? 1.0 : -1.0)) * 100.0) / 100.0);
    else if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) pts_[s] = 0.0;
    else return false;
    describeSelection();
    repaint();
    return true;
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if (area_.toFloat().contains(e.position)) grabKeyboardFocus();
    last_ = -1;
    dragging_ = true;
    mouseDrag(e);
  }
  void mouseUp(const juce::MouseEvent&) override {
    dragging_ = false;
    describeSelection();
  }
  void mouseDrag(const juce::MouseEvent& e) override {
    const auto a = area_.toFloat();
    if (!a.contains(e.position) && last_ < 0) return;
    const int i = juce::jlimit(0, kPoints - 1, static_cast<int>((e.position.x - a.getX()) / a.getWidth() * kPoints));
    double v = juce::jlimit(-1.0, 1.0, static_cast<double>((a.getCentreY() - e.position.y) / (0.45f * a.getHeight())));
    if (e.mods.isShiftDown() && last_ >= 0) v = flatV_;  // R2-E (E-06) : Maj + glisser = ligne plate à la hauteur du premier clic (convention Serum)
    if (last_ < 0) flatV_ = v;
    if (last_ >= 0 && last_ != i) {
      const int s = last_ < i ? 1 : -1;
      for (int k = last_ + s; k != i; k += s) pts_[static_cast<size_t>(k)] = lastV_ + (v - lastV_) * (k - last_) / static_cast<double>(i - last_);
    }
    pts_[static_cast<size_t>(i)] = v;
    last_ = i;
    lastV_ = v;
    sel_ = i;
    repaint();
  }
  void resized() override {
    auto r = getLocalBounds();
    info_.setBounds(r.removeFromTop(18));
    flowRow(r, {{&wave_, 260}, {&apply_, 150}, {&revert_, 100}}, 30);
    // R2-E (E-03) : rangées du bas repliées quand la largeur manque (hauteur mesurée par une passe à blanc)
    const int w = r.getWidth();
    const int rows2 = 150 + 90 + 150 + 150 + 108 > w ? 2 : 1, rows3 = 180 + 140 + 220 + 90 > w ? 2 : 1;
    auto bottom = r.removeFromBottom(32 * (rows2 + rows3));
    flowRow(bottom, {{&proc_, 150}, {&grid_, 90}, {&seed_, 150}, {&amount_, 150}, {&gen_, 108}});
    flowRow(bottom, {{&name_, 180}, {&saveLib_, 140}, {&lib_, 220}, {&loadLib_, 90}});
    area_ = r.reduced(0, 4);
  }

 private:
  // point et valeur annoncés (lecteur d'écran) ; même texte lu par le test EC31-BANK
  void describeSelection() {
    setDescription("Point " + juce::String(sel_ + 1) + " of " + juce::String(kPoints) + ": value " + juce::String(pts_[static_cast<size_t>(sel_)], 2) +
                   ". Arrows: select and change. Shift: larger step. Delete: zero. APPLY SHAPE commits the drawing.");
  }
  void loadWave() {
    orig_.clear();
    if (bank_) {
      const int w = juce::jlimit(0, bank_->numWaves() - 1, static_cast<int>(wave_.getValue()));
      const auto& raw = bank_->raw();
      orig_.assign(raw.begin() + static_cast<std::ptrdiff_t>(w) * WtBank::kLength, raw.begin() + static_cast<std::ptrdiff_t>(w + 1) * WtBank::kLength);
      for (int i = 0; i < kPoints; ++i) pts_[static_cast<size_t>(i)] = orig_[static_cast<size_t>(i * (WtBank::kLength / kPoints))];
    }
    describeSelection();
    repaint();
  }
  UiContext& ctx_;
  juce::Label info_;
  juce::Slider wave_, seed_, amount_;
  ActionCell apply_, revert_, gen_, saveLib_, loadLib_;
  juce::ComboBox proc_, grid_, lib_;
  juce::TextEditor name_;
  std::array<double, kPoints> pts_{};
  std::vector<float> orig_;
  std::shared_ptr<const WtBank> bank_;
  std::string bankId_;
  std::vector<BankFileInfo> libFiles_;
  int libCount_ = -1, last_ = -1, sel_ = 0;
  bool dragging_ = false;
  double lastV_ = 0.0, flatV_ = 0.0;
  juce::Rectangle<int> area_;
};

// ================================================================ ENGINEERING
class EngineeringView : public SpaceView {
 public:
  explicit EngineeringView(UiContext& c)
      : SpaceView(c),
        groups_(tok::cross),
        tabs_(tok::cross),
        fmTool_(c, NetworkTool::Kind::Fm),
        crossTool_(c, NetworkTool::Kind::Cross),
        modTool_(c),
        waveEd_(c),
        voice_(c, Density::S),
        tune_(c, Density::S),
        import_(nomenclatureText("eng.bank.import", nomen::kOut, "Importer WAV..."), tok::wt),
        export_(nomenclatureText("eng.bank.export", nomen::kOut, "Exporter WAV..."), tok::wt),
        load_(nomenclatureText("eng.state.load", nomen::kOut, "Charger"), tok::text),
        fav_(nomenclatureText("eng.state.fav", nomen::kOut, "Favori"), tok::warn),
        save_(nomenclatureText("eng.state.save", nomen::kOut, "Enregistrer"), tok::text),
        restore_(c, nomenclatureText("eng.state.drone", nomen::kOut, juce::String::fromUTF8("Restaurer la configuration du Drone à l'ouverture du projet")), tok::warn),
        rnd_(nomenclatureText("eng.rnd.random", nomen::kOut, "RANDOMIZE"), tok::mod),
        mut_(nomenclatureText("eng.rnd.mutate", nomen::kOut, "MUTATE"), tok::mod),
        evoStart_(nomenclatureText("eng.rnd.start", nomen::kOut, "Evolve start"), tok::mod),
        evoStop_(nomenclatureText("eng.rnd.stop", nomen::kOut, "Stop"), tok::text),
        evoReset_(nomenclatureText("eng.rnd.reset", nomen::kOut, "Reset"), tok::text),
        evoCommit_(nomenclatureText("eng.rnd.commit", nomen::kOut, "Commit"), tok::mod),
        clearLocks_(nomenclatureText("eng.rnd.locks", nomen::kOut, "Lever les verrous"), tok::text),
        learnSel_(nomenclatureText("eng.learn.selected", nomen::kOut, juce::String::fromUTF8("Apprendre : paramètre de l'Inspector")), tok::mod),
        learnCancel_(nomenclatureText("eng.learn.cancel", nomen::kOut, "Annuler l'apprentissage"), tok::text),
        reactive_(c, nomenclatureText("eng.diag.reactive", nomen::kOut, "REACTIVE DISPLAY"), tok::mod),
        capNow_(nomenclatureText("eng.captures.now", nomen::kOut, "Capturer maintenant"), tok::warn) {
    // R2-E (E-03, WS-E01 à E03) : deux niveaux, groupe puis outil. L'identifiant d'outil 0 à 9 reste l'adresse stable.
    // R2-F (F-00b, EC-27) : libellés P1 validés du référentiel (eng.group.*, LAB-A08), plus écrits en dur
    groups_.setTabs({nomenclatureText("eng.group.network", nomen::kTitle, "NETWORK"), nomenclatureText("eng.group.modulation", nomen::kTitle, "MODULATION"),
                     nomenclatureText("eng.group.banklab", nomen::kTitle, "BANK LAB"), nomenclatureText("eng.group.state", nomen::kTitle, "STATE"),
                     nomenclatureText("eng.group.tools", nomen::kTitle, "TOOLS")});
    groups_.setComponentID("eng.groups");
    tabs_.setComponentID("eng.tools");
    voice_.setComponentID("eng.voice");  // R2-S : sections VOICE et TUNING de SETUP (repérage des bancs)
    tune_.setComponentID("eng.tune");
    groups_.onChange = [this](int g) {
      if (ctx_.eng7) openTool(lastPageTool_[static_cast<size_t>(juce::jlimit(0, 5, g))]);  // R2-S : une rangée, 6 pages
      else openTool(lastTool_[static_cast<size_t>(juce::jlimit(0, 4, g))]);
    };
    tabs_.onChange = [this](int k) {
      const auto& t = groupTools(kGroupOf[tab_]);
      openTool(t[static_cast<size_t>(juce::jlimit(0, static_cast<int>(t.size()) - 1, k))]);
    };
    addAndMakeVisible(groups_);
    addAndMakeVisible(tabs_);
    // réseaux
    for (int k = 0; k < kNumFmTopologies; ++k) topo_.addItem(fmTopologyName(k), k + 1);
    topo_.setTextWhenNothingSelected(nomenclatureText("eng.fm.topology", nomen::kOut, juce::String::fromUTF8("Topologie FM préréglée…")));
    topo_.setTitle(juce::String::fromUTF8("Preset FM topology"));
    topo_.onChange = [this] {
      if (topo_.getSelectedId() > 0) ctx_.proc.applyFmTopology(topo_.getSelectedId() - 1);
      topo_.setSelectedId(0, juce::dontSendNotification);
    };
    fmTool_.setBarExtra(&topo_, 230);  // R2-F (F-03a) : posée dans la barre de FM NETWORK (commande et textes inchangés)
    styled(netInfo_, 10.0f, false, tok::textDim);
    netInfo_.setText(juce::String::fromUTF8("Sticky B-T2 causal class (read-only): I = Immediate, D = Delayed (T2). Add/remove = committed transaction outside RT (Undo). "
                                            "A depth without a route is kept, with no effect."),
                     juce::dontSendNotification);
    // R2-F (F-03b) : la ligne B-T2 n'est plus affichée dans les outils réseau (la carte de focus porte la classe sticky) ;
    // son texte reste ici (inventaire M-1)
    // banques
    for (int cl : {256, 512, 1024, 2048, 4096}) cycle_.addItem("cycle " + juce::String(cl), cl);
    cycle_.setSelectedId(2048);
    cycle_.setTitle(juce::String::fromUTF8("Cycle length on import"));
    import_.onClick = [this] {
      chooser_ = std::make_unique<juce::FileChooser>("Import a WAV bank", juce::File(), "*.wav");
      chooser_->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this](const juce::FileChooser& fc) {
        if (fc.getResult() != juce::File()) ctx_.proc.importBankWav(fc.getResult().getFullPathName().toStdString(), cycle_.getSelectedId());
      });
    };
    export_.onClick = [this] {
      chooser_ = std::make_unique<juce::FileChooser>("Export the active bank", juce::File(), "*.wav");
      chooser_->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles, [this](const juce::FileChooser& fc) {
        if (fc.getResult() != juce::File()) ctx_.proc.exportBankWav(fc.getResult().withFileExtension("wav").getFullPathName().toStdString());
      });
    };
    styled(banks_, 10.5f);
    // voix / accordage
    if (ctx_.eng7) {  // R2-S : VOICE et TUNING sont deux sections de SETUP ; leurs titres sont ceux des sections
      voice_.panel.setGroups({{juce::String(), range(ParamId::VoiceMode, ParamId::BendDown)}});
      tune_.panel.setGroups({{juce::String(), {ParamId::TuneA4, ParamId::TuneScale}}, {"NOTE OFFSETS (cents)", range(ParamId::TunePc0, ParamId::TunePc11)}});
    } else {
      voice_.panel.setGroups({{"Voice", range(ParamId::VoiceMode, ParamId::BendDown)}, {"Tuning", {ParamId::TuneA4, ParamId::TuneScale}},
                              {juce::String::fromUTF8("Micro-tuning (pitch classes, ct)"), range(ParamId::TunePc0, ParamId::TunePc11)}});
    }
    // presets / état
    presets_.setTitle("Presets");
    load_.onClick = [this] {
      const auto list = ctx_.proc.presets();
      const int k = presets_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(list.size())) ctx_.proc.loadPreset(list[static_cast<size_t>(k)]);
    };
    fav_.onClick = [this] {
      const auto list = ctx_.proc.presets();
      const int k = presets_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(list.size())) ctx_.proc.setPresetFavorite(list[static_cast<size_t>(k)], !list[static_cast<size_t>(k)].favorite);
      refreshPresets();
    };
    saveName_.setTextToShowWhenEmpty("preset name", tok::textMute);
    saveTags_.setTextToShowWhenEmpty(nomenclatureText("eng.state.tags", nomen::kOut, juce::String::fromUTF8("tags (séparés par des virgules)")), tok::textMute);
    save_.onClick = [this] {
      std::vector<std::string> tags;
      juce::StringArray a;
      a.addTokens(saveTags_.getText(), ",", "");
      for (auto& s : a) tags.push_back(s.trim().toStdString());
      ctx_.proc.savePreset(saveName_.getText().toStdString(), tags);
      refreshPresets();
    };
    restore_.onUserToggle = [this](bool on) { ctx_.proc.setDroneRestore(on); };
    restore_.setTooltip(juce::String::fromUTF8("Instance preference: restores the Drone CONFIGURATION, never its execution (authorization required)"));
    styled(state_, 10.5f);
    // randomizer
    for (int p = 0; p < 4; ++p) profile_.addItem(randomProfileName(static_cast<RandomProfile>(p)), p + 1);
    profile_.setSelectedId(2);
    profile_.setTitle("Profile");
    intensity_.setSliderStyle(juce::Slider::LinearHorizontal);
    intensity_.setRange(0.0, 1.0, 0.01);
    intensity_.setValue(0.5);
    intensity_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 18);
    intensity_.setTitle(juce::String::fromUTF8("Intensity"));
    for (int f = 0; f < static_cast<int>(RandomFamily::Count); ++f) {
      fam_[f].setButtonText(randomFamilyName(static_cast<RandomFamily>(f)));
      fam_[f].setToggleState(ctx_.random.families[static_cast<size_t>(f)], juce::dontSendNotification);
    }
    rnd_.onClick = [this] { ctx_.proc.randomize(options()); };
    mut_.onClick = [this] { ctx_.proc.mutate(options()); };
    evoMode_.addItem("Anchored", 1);
    evoMode_.addItem("Drift", 2);
    evoMode_.setSelectedId(1);
    evoRate_.setSliderStyle(juce::Slider::LinearHorizontal);
    evoRate_.setRange(0.01, 2.0, 0.01);
    evoRate_.setValue(0.2);
    evoRate_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 18);
    evoRate_.setTitle("Evolve rate (Hz)");
    evoStart_.onClick = [this] {
      ctx_.proc.evolveStart(options(), evoMode_.getSelectedId() == 2 ? EvolveMode::Drift : EvolveMode::Anchored, static_cast<float>(evoRate_.getValue()));
    };
    evoStop_.onClick = [this] { ctx_.proc.evolveStop(); };
    evoReset_.onClick = [this] { ctx_.proc.evolveReset(); };
    evoCommit_.onClick = [this] { ctx_.proc.evolveCommit(); };
    clearLocks_.onClick = [this] { ctx_.random.locks.clear(); };
    styled(rndInfo_, 10.5f);
    // MIDI Learn
    learnSel_.onClick = [this] { ctx_.proc.setMidiLearnTarget(idx(ctx_.inspected)); };
    learnCancel_.onClick = [this] { ctx_.proc.setMidiLearnTarget(-1); };
    styled(learnInfo_, 10.5f);
    learnVp_.setViewedComponent(&learnList_, false);
    styleEmptyHint(learnEmpty_, juce::String::fromUTF8("NO MIDI ASSIGNMENT YET\n1. Select a control: it appears in the Inspector.\n2. Press LEARN TARGET, then move a knob or a fader on your "
                                                       "MIDI controller.\nThe assignment is listed here. Click it to remove it."));
    addChildComponent(learnEmpty_);
    // DB2-12 option B (clause A-4 : hausse mémoire attribuée aux grandes montures, run 17) : cadre 0.4.1 plat des panneaux
    // pleine page ENG-0 (réseau) et ENG-8 (diagnostics), jusqu'à R2-E ; ENG-3 : WaveEditor::paint
    diagHud_.setFlatMount(true);
    // diagnostics, captures
    styled(diag_, 10.5f);
    styled(caps_, 10.5f);
    capNow_.setIcon(ActionCell::Icon::Capture);  // icône R1 (LAB-A02)
    capNow_.setComponentID("action:eng.captures.now");  // identifiant R1 indépendant du texte visible (OD-01, ID-01)
    capNow_.setTitle(juce::String::fromUTF8(labels::fullName("eng.captures.now", nomen::kOut)));  // nom accessible : nom complet validé
    // G-03a (décision du propriétaire, G-02) : préférence REACTIVE / OFF de l'ordinateur, jamais dans le preset ni le projet
    reactive_.setComponentID("action:eng.diag.reactive");
    reactive_.setTitle(juce::String::fromUTF8("Reactive display (this computer)"));
    reactive_.setTooltip(juce::String::fromUTF8("Computer preference, never saved in a preset or a project. OFF: the signal flow, the networks and the "
                                                "Effective markers of the controls stop moving; meters, scope, spectrum, CPU and states stay live."));
    reactive_.onUserToggle = [](bool on) { DisplayPrefs::setReactive(on); };
    // R2-P (étape 5, INC-11 b ; cahier des charges §2) : langue des bulles d'aide, préférence de l'ordinateur (jamais dans le
    // preset ni le projet), aussi choisie par l'installateur ; montrée avec l'interrupteur des nouvelles bulles
    styled(helpLangTitle_, 10.0f, false, tok::textDim).setText("HELP LANGUAGE", juce::dontSendNotification);
    helpLangTitle_.setJustificationType(juce::Justification::centredRight);
    helpLang_.addItem(help::line("lang.en", help::Lang::En), 1);
    helpLang_.addItem(help::line("lang.fr", help::Lang::Fr), 2);
    helpLang_.setTitle("Help language");
    helpLang_.setComponentID("action:eng.diag.help_language");
    helpLang_.onChange = [this] { help::Prefs::setLanguage(helpLang_.getSelectedId() == 2 ? help::Lang::Fr : help::Lang::En); };
    restore_.setComponentID("action:eng.state.drone");
    restore_.setTitle(juce::String::fromUTF8(labels::fullName("eng.state.drone", nomen::kOut)));
    capNow_.onClick = [this] {
      for (int k = 0; k < 6; ++k) ctx_.proc.requestCapture(k);
      capPending_ = 20;
    };
    for (int k = 0; k < 6; ++k) {
      static const char* sn[6] = {"WT1", "WT2", "FM1", "FM2", "GL1", "GL2"};
      // eng.captures.clear (validé : « CLEAR WT1 », … GL2) : libellé suivi de l'emplacement
      const auto clear = nomenclatureText("eng.captures.clear", nomen::kOut, "Effacer WT1").upToLastOccurrenceOf(" ", false, false);
      capClear_[k] = std::make_unique<ActionCell>(clear + " " + sn[k], tok::text);
      capClear_[k]->onClick = [this, k] { ctx_.proc.clearCapture(k); };
    }
    if (ctx_.eng7) {  // R2-S (étape 7) : textes validés par le propriétaire le 2026-12-05 à 12 h 15 (S-NOUVEAUX-TEXTES.csv)
      learnSel_.setButtonText("LEARN");
      evoCommit_.setButtonText("KEEP");
      evoReset_.setButtonText("BACK TO START");
      for (auto* b : {&learnSel_, &evoCommit_, &evoReset_}) b->setTitle(b->getButtonText());  // nom accessible = texte montré
      capNow_.setButtonText("CAPTURE NOW");
      restore_.setCaption("RESTORE DRONE WITH THE PROJECT");
      styleEmptyHint(learnEmpty_, "No MIDI assignment yet.\n1. Select a control: it shows in the Inspector.\n2. Press LEARN, then move a knob or a fader on your MIDI controller.\n"
                                  "3. Click an assignment to remove it.");
      tuneHint_.setFont(uiFont(10.0f));
      tuneHint_.setColour(juce::Label::textColourId, tok::textDim);
      tuneHint_.setJustificationType(juce::Justification::centredRight);
      tuneHint_.setText("CUSTOM uses the note offsets below.", juce::dontSendNotification);
      for (int k = 0; k < kSections; ++k) {
        secTitle_[k].setFont(uiFont(11.5f, true));
        secTitle_[k].setColour(juce::Label::textColourId, tok::text);
        secTitle_[k].setText(kSectionTitle[k], juce::dontSendNotification);
        secSub_[k].setFont(uiFont(9.5f));
        secSub_[k].setColour(juce::Label::textColourId, tok::textDim);
        secSub_[k].setText(kSectionSub[k], juce::dontSendNotification);
        for (auto* l : {&secTitle_[k], &secSub_[k]}) {
          l->setJustificationType(juce::Justification::centredLeft);
          l->setInterceptsMouseClicks(false, false);
          l->setBorderSize({});
          addChildComponent(*l);
        }
      }
      for (auto* h : {&diagSafety_, &diagState_, &diagPreset_, &diagFiles_}) {
        h->setFlatMount(true);
        addChildComponent(*h);
      }
      addChildComponent(tune_);
      addChildComponent(tuneHint_);
    }
    std::vector<juce::Component*> all{&fmTool_, &netInfo_, &crossTool_, &modTool_, &waveEd_, &cycle_, &import_, &export_, &banks_, &voice_, &presets_, &load_, &fav_,
                                      &saveName_, &saveTags_, &save_, &restore_, &state_, &profile_, &intensity_, &rnd_, &mut_, &evoMode_, &evoRate_, &evoStart_, &evoStop_,
                                      &evoReset_, &evoCommit_, &clearLocks_, &rndInfo_, &learnSel_, &learnCancel_, &learnInfo_, &learnVp_, &diag_, &diagHud_, &reactive_, &caps_, &capNow_,
                                      &helpLangTitle_, &helpLang_};
    for (auto& f : fam_) all.push_back(&f);
    for (auto& cc : capClear_) all.push_back(cc.get());
    for (auto* x : all) addChildComponent(*x);
    if (ctx_.eng7) {  // R2-S (S-COST-01) : commandes de SETUP et de TOOLS gardées en image (comme BANK LAB) ; une commande
                      // qui change se redessine seule
      std::vector<juce::Component*> cached{&voice_, &tune_, &tuneHint_, &presets_, &load_, &fav_, &save_, &restore_, &state_, &learnSel_, &learnCancel_, &learnInfo_,
                                           &capNow_, &caps_, &profile_, &intensity_, &rnd_, &mut_, &clearLocks_, &evoMode_, &evoRate_, &evoStart_, &evoStop_, &evoReset_,
                                           &evoCommit_, &rndInfo_, &reactive_, &groups_, &learnEmpty_};
      for (auto& f : fam_) cached.push_back(&f);
      for (auto& cc : capClear_) cached.push_back(cc.get());
      for (int k = 0; k < kSections; ++k) cached.push_back(&secTitle_[k]), cached.push_back(&secSub_[k]);
      for (auto* x : cached) x->setBufferedToImage(true);
      for (auto* h : {&diagHud_, &diagSafety_, &diagState_, &diagPreset_, &diagFiles_}) h->setKeepImage(true);  // HUD-CTX : image tenue par l'afficheur
    }
    for (int g = 0; g < 5; ++g) {
      juce::StringArray names;
      for (int t : groupTools(g)) names.add(tabName(t));
      tabs_.setTabs(names);
      toolsWidth_ = std::max(toolsWidth_, tabs_.r1Width());
    }
    if (ctx_.eng7) {  // R2-S : une seule rangée de 6 pages (la rangée des outils n'est plus montrée)
      juce::StringArray pages;
      for (const char* n : kPageName) pages.add(n);
      groups_.setTabs(pages);
    }
    refreshPresets();
    showTab(0);
  }
  int numTabs() const override { return 10; }
  juce::String tabName(int k) const override {
    static const char* n[10] = {"FM NETWORK", "CROSS NETWORK", "MODULATION", "BANK LAB", "VOICE / TUNING", "PRESETS / STATE", "RANDOMIZE", "MIDI LEARN", "DIAGNOSTICS", "CAPTURES / ASSETS"};
    return n[juce::jlimit(0, 9, k)];
  }
  int currentTab() const override { return tab_; }
  // table fixe groupe -> outils (R2-WORKSPACE-SPEC §4.1) ; jamais modifiée à l'exécution (WS-E07)
  static constexpr int kGroupOf[10] = {0, 0, 1, 2, 3, 3, 4, 1, 4, 3};
  static const std::vector<int>& groupTools(int g) {
    static const std::vector<int> t[5] = {{0, 1}, {2, 7}, {3}, {4, 5, 9}, {6, 8}};
    return t[juce::jlimit(0, 4, g)];
  }
  // clic sur une rangée : passe par la navigation de l'éditeur (remise en page : le minimum dépend de l'outil)
  void openTool(int k) {
    if (ctx_.navigate) ctx_.navigate(2, k);
    else showTab(k);
  }
  // 620 : 640 px logiques moins la barre de défilement verticale de la fenêtre défilante
  juce::Point<int> minimumSize() const override { return {620, minimumHeightFor(std::max(620, getWidth()))}; }
  // R2-E (E-04) : hauteur nécessaire à l'outil ouvert pour la largeur donnée (mêmes règles de repli que resized)
  int minimumHeightFor(int width) const override {
    const int w = width - 2 * tok::gap;
    const int strips = ctx_.eng7 ? 1 : (groups_.r1Width() + tok::gap * 2 + toolsWidth_ <= w ? 1 : 2);  // R2-S : une rangée
    const int head = 2 * tok::gap + strips * tok::tabH + tok::gap;
    const bool narrow = w < 900;
    int body = 300 - head;
    if (tab_ == 0) body = std::max(body, fmTool_.minimumHeight(w));  // R2-F (F-03a) : barre, vue (260 au moins), aide clavier
    if (tab_ == 1) body = std::max(body, crossTool_.minimumHeight(w));  // R2-F (F-03b)
    if (tab_ == 2) body = std::max(body, modTool_.minimumHeight(w));    // R2-F (F-03c)
    if (tab_ == 3 && ctx_.bankLab) {  // R2-R : nouvelle page (hauteur mesurée par une passe à blanc de sa disposition)
      body = std::max(body, bankLab_ ? bankLab_->minimumHeight(w) : 720);
    } else if (tab_ == 3) {  // BANK LAB : rangée de banque, éditeur (info, rangée, zone de dessin 150, rangées du bas), liste des banques
      const int ew = narrow ? w - 4 : w * 58 / 100 - 4;
      body = 32 * flowRows(w, {130, 150, 150}) + 4 + 18 + 30 * flowRows(ew, {260, 150, 100}) + 150 + 32 * (flowRows(ew, {150, 90, 150, 150, 108}) + flowRows(ew, {180, 140, 220, 90})) +
             (narrow ? 60 : 0);
    } else if (ctx_.eng7 && kPageOf[tab_] == 4) {  // R2-S : SETUP (passe à blanc de sa disposition)
      body = std::max(body, const_cast<EngineeringView*>(this)->layoutSetup({0, 0, w, 0}, false));
    } else if (ctx_.eng7 && kPageOf[tab_] == 5) {  // R2-S : TOOLS
      body = std::max(body, const_cast<EngineeringView*>(this)->layoutTools({0, 0, w, 0}, false));
    } else if (tab_ == 5) {
      body = narrow ? 116 + 120 : 150;
    } else if (tab_ == 6) {
      const int per = std::max(1, w / 118), n = static_cast<int>(RandomFamily::Count);
      body = 32 * (flowRows(w, {160, 260, 130, 130, 150}) + (n + per - 1) / per + flowRows(w, {120, 220, 120, 80, 88, 100})) + 60;
    }
    return std::max(300, head + body);
  }
  // R2-F (F-03a, NN-20, NN-23) : NEURAL et TABLE sont les sous-contextes 0 et 1 de FM NETWORK (noms du référentiel)
  int numSubContexts(int tab) const override { return tab <= 2 ? 2 : 1; }
  juce::String subContextName(int tab, int sub) const override {
    if (tab > 2) return {};
    return sub == 0 ? nomenclatureText("eng.view.neural", nomen::kTitle, "NEURAL") : nomenclatureText("eng.view.table", nomen::kTitle, "TABLE");
  }
  void showSubContext(int tab, int sub) override {
    if (tab == 0) fmTool_.setView(sub);
    if (tab == 1) crossTool_.setView(sub);
    if (tab == 2) modTool_.setView(sub);
    if (tab == 5 && sub == 1) saveName_.grabKeyboardFocus();  // WS-E03 : SAVE… place le focus sur le champ de nom
  }
  NetworkTool& fmTool() { return fmTool_; }
  NetworkTool& crossTool() { return crossTool_; }
  MatrixTool& modTool() { return modTool_; }
  // R2-S : l'outil d'adresse `tool` est-il montré ? (sans l'interrupteur : l'outil ouvert ; avec : tous ceux de sa page)
  bool on(int tool) const { return ctx_.eng7 ? kPageOf[tool] == kPageOf[tab_] : tool == tab_; }
  void showTab(int k) override {
    tab_ = juce::jlimit(0, 9, k);
    const int g = kGroupOf[tab_];
    lastTool_[static_cast<size_t>(g)] = tab_;
    if (ctx_.eng7) {  // R2-S : une rangée de 6 pages ; une adresse d'outil ouvre sa page (SETUP et TOOLS en sections)
      lastPageTool_[static_cast<size_t>(kPageOf[tab_])] = tab_;
      groups_.setCurrent(kPageOf[tab_]);
      tabs_.setVisible(false);
    } else {
      juce::StringArray names;
      int local = 0;
      for (size_t i = 0; i < groupTools(g).size(); ++i) {
        names.add(tabName(groupTools(g)[i]));
        if (groupTools(g)[i] == tab_) local = static_cast<int>(i);
      }
      groups_.setCurrent(g);
      tabs_.setTabs(names);
      tabs_.setCurrent(local);
    }
    auto vis = [](std::initializer_list<juce::Component*> l, bool v) {
      for (auto* x : l) x->setVisible(v);
    };
    vis({&fmTool_}, tab_ == 0);
    vis({&crossTool_}, tab_ == 1);
    netInfo_.setVisible(false);
    vis({&modTool_}, tab_ == 2);
    vis({&waveEd_, &cycle_, &import_, &export_, &banks_}, tab_ == 3 && !ctx_.bankLab);
    if (tab_ == 3 && ctx_.bankLab && !bankLab_) {  // R2-R : créée au premier affichage (l'interrupteur se lit à l'ouverture)
      bankLab_ = std::make_unique<BankLabPage>(ctx_);
      addChildComponent(*bankLab_);
    }
    if (bankLab_) bankLab_->setVisible(tab_ == 3 && ctx_.bankLab);
    vis({&voice_}, on(4));
    vis({&tune_, &tuneHint_}, ctx_.eng7 && on(4));  // R2-S : section TUNING
    vis({&presets_, &load_, &fav_, &saveName_, &saveTags_, &save_, &restore_, &state_}, on(5));
    vis({&profile_, &intensity_, &rnd_, &mut_, &evoMode_, &evoRate_, &evoStart_, &evoStop_, &evoReset_, &evoCommit_, &clearLocks_, &rndInfo_}, on(6));
    for (auto& f : fam_) f.setVisible(on(6));
    vis({&learnSel_, &learnCancel_, &learnInfo_, &learnVp_}, on(7));
    learnEmpty_.setVisible(on(7) && learnCcs_.empty());
    vis({&diagHud_, &reactive_}, on(8));
    vis({&diagSafety_, &diagState_, &diagPreset_, &diagFiles_}, ctx_.eng7 && on(8));  // R2-S : colonnes de DIAGNOSTICS
    vis({&helpLangTitle_, &helpLang_}, on(8) && ctx_.helpBubbles);  // R2-P : avec l'interrupteur des nouvelles bulles
    diag_.setVisible(false);  // texte conservé hors écran (accessibilité) ; affichage : HUD Diagnostic
    vis({&caps_, &capNow_}, on(9));
    for (auto& cc : capClear_) cc->setVisible(on(9));
    for (int k = 0; k < kSections; ++k) {  // R2-S : titres des sections de la page ouverte
      const bool shown = ctx_.eng7 && kPageOf[tab_] == (k <= SecCaptures ? 4 : 5);
      secTitle_[k].setVisible(shown);
      secSub_[k].setVisible(shown);
    }
    if (on(5)) refreshPresets();
    if (tab_ == 2) modTool_.page().rebuild(false);  // navigation : aucune destruction de composant (reconstruction seulement si les routes changent)
    resized();
    // R2-S (essai dans Reason du 2026-12-05) : les plaques des sections sont peintes par la vue ; en changeant de page,
    // celles de l'ancienne page restaient à l'écran autour des commandes masquées (TOOLS puis SETUP) : vue repeinte
    if (ctx_.eng7 && kPageOf[tab_] != shownPage_) {
      shownPage_ = kPageOf[tab_];
      repaint();
    }
    tick();
  }
  void refreshState() override {
    if (on(5)) refreshPresets();
    tick();
  }
  void refreshPresets() {
    presets_.clear(juce::dontSendNotification);
    int k = 1;
    if (ctx_.eng7) {  // R2-S : « Init (0.1.0-b5)      factory » ; les étiquettes passent dans l'infobulle de la liste
      juce::StringArray tips;
      for (const auto& p : ctx_.proc.presets()) {
        juce::String n = p.name;
        if (p.factory) n << "      factory";
        if (p.favorite) n << "  *";
        presets_.addItem(n, k++);
        if (!p.tags.empty()) {
          juce::StringArray t;
          for (const auto& s : p.tags) t.add(s);
          tips.add(juce::String(p.name) + ": " + t.joinIntoString(", "));
        }
      }
      presets_.setTooltip(tips.isEmpty() ? juce::String() : juce::String::fromUTF8("Tags  \xe2\x80\x94  ") + tips.joinIntoString(juce::String::fromUTF8("  \xc2\xb7  ")));
      return;
    }
    for (const auto& p : ctx_.proc.presets()) {
      juce::String n = p.name;
      if (p.factory) n << juce::String::fromUTF8("  [factory]");
      if (p.favorite) n << juce::String::fromUTF8("  *");
      if (!p.tags.empty()) {
        juce::StringArray t;
        for (const auto& s : p.tags) t.add(s);
        n << "  #" << t.joinIntoString(" #");
      }
      presets_.addItem(n, k++);
    }
  }
  RandomOptions options() {
    RandomOptions o = ctx_.random;
    o.profile = static_cast<RandomProfile>(profile_.getSelectedId() - 1);
    o.intensity = static_cast<float>(intensity_.getValue());
    for (int f = 0; f < static_cast<int>(RandomFamily::Count); ++f) o.families[static_cast<size_t>(f)] = fam_[f].getToggleState();
    ctx_.random = o;
    return o;
  }
  // G-03a (TEL-04) : collecte des captures demandées, éditeur affiché ou masqué, quel que soit l'outil affiché
  void background() override {
    if (capPending_ > 0) {
      --capPending_;
      ctx_.proc.collectCaptures(0x3Fu);
    }
  }
  void tick() override {
    if (tab_ == 0) fmTool_.tick();
    if (tab_ == 1) crossTool_.tick();
    if (tab_ == 2) modTool_.tick();  // R2-F (F-03c) : vue NEURAL et liste
    if (tab_ == 3 && ctx_.bankLab && bankLab_) bankLab_->refresh();  // R2-R
    if (tab_ == 3 && !ctx_.bankLab) {
      juce::String t = juce::String::fromUTF8("BANKS (immutable, shared, copy-on-write)\n\n");
      const auto cur = ctx_.proc.currentBank();
      std::vector<std::string> all = FactoryBanks::ids();
      for (const auto& u : UserBanks::ids()) all.push_back(u);
      for (const auto& id : all) {
        auto b = resolveBank(id);
        t << (id == cur ? "> " : "  ") << juce::String(id).substring(0, 22).paddedRight(' ', 23) << juce::String(b->name()).substring(0, 16).paddedRight(' ', 17) << juce::String(b->nx())
          << "x" << juce::String(b->ny()) << "  " << juce::String(b->memoryBytes() / 1024) << " KiB" << (b->precise() ? juce::String::fromUTF8("  (double, ref. b5)") : juce::String()) << "\n";
      }
      t << juce::String::fromUTF8("\nImport: cycles of N samples, up to 64 x 16 shapes, SHA-256 identifier;\nthe bank is embedded in the project state and in presets.");
      banks_.setText(t, juce::dontSendNotification);
      waveEd_.refresh();
    }
    if (on(5) && ctx_.eng7) {  // R2-S : une ligne simple ; graine, compteurs, format et dossier sont dans DIAGNOSTICS
      juce::String t;
      t << ctx_.proc.presetName() << (ctx_.proc.dirty() ? ", modified" : "") << juce::String::fromUTF8("    \xc2\xb7    Undo: ")
        << (ctx_.proc.canUndo() ? engineText(ctx_.proc.undoLabel()) : juce::String::fromUTF8("\xe2\x80\x94")) << juce::String::fromUTF8("    \xc2\xb7    Redo: ")
        << (ctx_.proc.canRedo() ? engineText(ctx_.proc.redoLabel()) : juce::String::fromUTF8("\xe2\x80\x94"));  // texte du moteur traduit (EC-29)
      state_.setText(t, juce::dontSendNotification);
      restore_.setToggleState(ctx_.proc.droneRestore(), juce::dontSendNotification);
      restore_.setCellState(ctx_.proc.droneRestore() ? CellState::Active : CellState::Off);
    } else if (on(5)) {
      const auto s = ctx_.proc.snapshotState();
      juce::String t;
      t << "preset   " << ctx_.proc.presetName() << (ctx_.proc.dirty() ? juce::String::fromUTF8("  (modified)") : juce::String()) << "\n";
      t << juce::String::fromUTF8("seed     ") << juce::String::toHexString(static_cast<juce::int64>(s.seed)) << "\n";
      t << "Randomize/Mutate/Evolve counters  " << juce::String(static_cast<juce::int64>(s.streamCounters[0])) << " / " << juce::String(static_cast<juce::int64>(s.streamCounters[1])) << " / "
        << juce::String(static_cast<juce::int64>(s.streamCounters[2])) << "\n";
      t << "Undo  " << (ctx_.proc.canUndo() ? juce::String(ctx_.proc.undoLabel()) : juce::String("-")) << "\nRedo  " << (ctx_.proc.canRedo() ? juce::String(ctx_.proc.redoLabel()) : juce::String("-")) << "\n";
      t << juce::String::fromUTF8("folder  ") << ctx_.proc.presetDirectory() << "\n";
      t << juce::String::fromUTF8("State format: version 4 (unchanged); interface preferences (space, zoom, Inspector) are not saved in the sound state.");
      state_.setText(t, juce::dontSendNotification);
      restore_.setToggleState(ctx_.proc.droneRestore(), juce::dontSendNotification);
      restore_.setCellState(ctx_.proc.droneRestore() ? CellState::Active : CellState::Off);
    }
    if (on(6) && ctx_.eng7) {  // R2-S : phrase simple ; les réglages verrouillés sont nommés comme dans l'Inspector
      juce::String t;
      t << "Locked controls: " << static_cast<int>(ctx_.random.locks.size()) << "  (lock them in the Inspector)";
      juce::StringArray names;
      for (auto id : ctx_.random.locks)
        if (names.size() < 12) names.add(paramSpec(id).name);
      if (!names.isEmpty()) t << juce::String::fromUTF8("    \xc2\xb7    ") << names.joinIntoString(", ");
      t << "\nEvolve: " << (ctx_.proc.evolveRunning() ? "running" : "stopped");
      rndInfo_.setText(t, juce::dontSendNotification);
    } else if (on(6)) {
      juce::String t;
      t << "locks: " << static_cast<int>(ctx_.random.locks.size()) << juce::String::fromUTF8(" parameter(s) (Inspector › Randomize lock)");
      int n = 0;
      for (auto id : ctx_.random.locks)
        if (n++ < 12) t << "\n  " << paramSpec(id).stableId;
      t << "\nEvolve: " << (ctx_.proc.evolveRunning() ? juce::String::fromUTF8("RUNNING (temporary layer, Base unchanged)") : juce::String::fromUTF8("stopped"));
      rndInfo_.setText(t, juce::dontSendNotification);
    }
    if (on(7)) refreshLearn();
    if (on(8)) refreshDiag();
    if (on(9) && ctx_.eng7) {  // R2-S : captures en mots simples ; les banques sont dans DIAGNOSTICS › SOUND FILES
      static const char* sn[6] = {"WT1", "WT2", "FM1", "FM2", "GL1", "GL2"};
      const auto caps = ctx_.proc.captures();
      juce::String t;
      if (caps.empty()) t << "No capture yet.\n";
      for (const auto& c : caps)
        t << sn[juce::jlimit(0, 5, c.slot)] << juce::String::fromUTF8("    \xc2\xb7    ") << (c.kind == 0 ? "D2 audio" : "S2 spectrum") << juce::String::fromUTF8("    \xc2\xb7    ")
          << juce::String(c.sampleRate, 0) << " Hz\n";
      t << "A capture plays back only once its freeze is armed and authorized.";
      caps_.setText(t, juce::dontSendNotification);
      if (static_cast<int>(caps.size()) != capsShown_) {  // la hauteur de la section suit le nombre de captures
        capsShown_ = static_cast<int>(caps.size());
        resized();
      }
    } else if (on(9)) {
      static const char* sn[6] = {"WT1", "WT2", "FM1", "FM2", "GL1", "GL2"};
      juce::String t = juce::String::fromUTF8("R2 CAPTURES (creative content, saved with the preset and the project; applied only if the slot is armed AND authorized)\n\n");
      const auto caps = ctx_.proc.captures();
      if (caps.empty()) t << juce::String::fromUTF8("  no capture\n");
      for (const auto& c : caps)
        t << "  " << sn[juce::jlimit(0, 5, c.slot)] << "  " << (c.kind == 0 ? "D2 audio  " : "S2 spectrum") << "  " << juce::String(c.sampleRate, 0) << " Hz  " << c.frames
          << (c.kind == 0 ? " frames" : " bins") << "  " << juce::String(static_cast<int>(c.data.size() * sizeof(float) / 1024)) << " KiB\n";
      t << juce::String::fromUTF8("\nASSETS\n  active bank  ") << ctx_.proc.currentBank() << "\n  user banks  " << static_cast<int>(UserBanks::ids().size())
        << juce::String::fromUTF8("\n  .sdwt library  ") << static_cast<int>(ctx_.proc.bankLibrary().size()) << " file(s)";
      caps_.setText(t, juce::dontSendNotification);
    }
  }
  void refreshLearn() {
    const auto ml = ctx_.proc.midiLearn();
    std::vector<int> ccs;
    for (int cc = 0; cc < 128; ++cc)
      if (ml.ccToParam[static_cast<size_t>(cc)] >= 0) ccs.push_back(cc);
    if (ccs != learnCcs_) {
      learnCcs_ = ccs;
      learnRows_.clear();
      int y = 0;
      for (int cc : ccs) {
        const auto& spec = paramSpec(ml.ccToParam[static_cast<size_t>(cc)]);
        // R2-S : sans identifiant interne avec l'interrupteur
        auto row = std::make_unique<ActionCell>("CC" + juce::String(cc) + juce::String::fromUTF8("  ›  ") + spec.name +
                                                    (ctx_.eng7 ? juce::String::fromUTF8("   — remove") : "  (" + juce::String(spec.stableId) + juce::String::fromUTF8(")   — remove")),
                                                tok::mod);
        row->onClick = [this, cc] { ctx_.proc.clearMidiLearn(cc); };
        row->setBounds(0, y, 620, 28);
        y += 32;
        learnList_.addAndMakeVisible(*row);
        learnRows_.push_back(std::move(row));
      }
      learnList_.setSize(640, std::max(40, y));
      resized();
    }
    learnEmpty_.setVisible(on(7) && ccs.empty());
    const int tgt = ctx_.proc.midiLearnTarget();
    if (ctx_.eng7) {  // R2-S : la cible, l'attente d'un bouton MIDI, et où l'affectation est gardée
      juce::String t;
      t << "Target: " << paramSpec(ctx_.inspected).name << (MidiLearnMap::learnableParam(idx(ctx_.inspected)) ? "" : juce::String::fromUTF8("  — not learnable"));
      if (tgt >= 0) t << juce::String::fromUTF8("    \xc2\xb7    Move a knob on your MIDI controller\xe2\x80\xa6");
      t << "\nKept on this computer for all your projects, never in a preset.";
      learnInfo_.setText(t, juce::dontSendNotification);
      learnSel_.setEnabled(MidiLearnMap::learnableParam(idx(ctx_.inspected)));
      return;
    }
    juce::String t = juce::String::fromUTF8("MIDI Learn: GLOBAL per-user mapping, never stored in a preset; reserved CCs excluded; autonomous armings cannot be learned.\n");
    t << juce::String::fromUTF8("Inspector: ") << paramSpec(ctx_.inspected).name << " (" << paramSpec(ctx_.inspected).stableId << ")"
      << (MidiLearnMap::learnableParam(idx(ctx_.inspected)) ? "" : juce::String::fromUTF8("  — not learnable")) << "\n";
    t << "Learning: " << (tgt >= 0 ? juce::String::fromUTF8("waiting for a CC for ") + paramSpec(tgt).stableId : nomenclatureText("state.inactive", nomen::kState, "INACTIF")) << "\n"
      << static_cast<int>(ccs.size()) << juce::String::fromUTF8(" assignment(s)");
    learnInfo_.setText(t, juce::dontSendNotification);
    learnSel_.setEnabled(MidiLearnMap::learnableParam(idx(ctx_.inspected)));
  }
  void refreshDiag() {
    {  // G-03a : état affiché de l'interrupteur = préférence courante (changée ici ou par un autre éditeur du processus)
      const bool on = DisplayPrefs::reactive();
      reactive_.setToggleState(on, juce::dontSendNotification);
      reactive_.setCellState(on ? CellState::Active : CellState::Off);
    }
    {  // R2-P : langue affichée = préférence courante (changée ici, par l'installateur ou par un autre éditeur du processus)
      const int id = help::Prefs::language() == help::Lang::Fr ? 2 : 1;
      if (helpLang_.getSelectedId() != id) helpLang_.setSelectedId(id, juce::dontSendNotification);
    }
    auto& t = ctx_.proc.telemetry();
    const auto& st = ctx_.proc.engine().setup();
    // B2-06 (INT-10) : fréquences inconnues avant la préparation ; charge CPU = mesure du dernier bloc, indisponible
    // sans bloc traité (jamais la dernière valeur figée)
    const auto hz = [](double f) { return f > 0.0 ? juce::String(f, 0) + " Hz" : juce::String::fromUTF8("— (not prepared)"); };
    const juce::String cpuNa = juce::String(kTelNoData) + " (" + availReason(ctx_.watch.state()) + ")";
    const juce::String cpu = ctx_.watch.live() ? juce::String(100.0 * t.cpuLoad.load(), 1) + juce::String::fromUTF8(" % of block (last block, this machine)") : cpuNa;
    // R2-E (E-10, WS-E06, INV-11) : avant prepare(), K, T2 et la décimation sont les valeurs initiales de la télémétrie, pas
    // une configuration : marque « not prepared ». L'autorisation est celle du moteur (la même que la barre) ; la source
    // et le verrou Panic ne sont publiés qu'en fin de bloc audio : marque « no audio block processed » avant le premier.
    const bool prepared = t.hostRate.load() > 0.0;
    const juce::String notPrepared = juce::String::fromUTF8("— (not prepared)");
    const bool engineAuth = ctx_.proc.autonomyAuthorized();
    const juce::String kText = prepared ? juce::String(t.oversampling.load()) : notPrepared;
    const juce::String t2Text = !prepared ? notPrepared
                                          : juce::String(t.delaySamples.load(), 4) + juce::String::fromUTF8(" engine samples  ") +
                                                (t.delayInteger.load() ? juce::String("exact integer") : "Thiran1 a=" + juce::String(t.thiranCoefficient.load(), 6));
    const juce::String latText = juce::String(ctx_.proc.getLatencySamples()) + juce::String::fromUTF8(" samples (decimation ") +
                                 (prepared ? juce::String(st.decimatorLatency) : notPrepared);  // parenthèse fermante : à l'affichage
    juce::String d;
    d << "build " << SUBDESTRUCKT_BUILD_ID << "  commit " << juce::String(SUBDESTRUCKT_COMMIT).substring(0, 12) << "\n\n";
    d << juce::String::fromUTF8("host Fs        ") << hz(t.hostRate.load()) << "\nQuality        " << qualityName(ctx_.proc.quality())
      << "\nK              " << kText << "\nengine Fs      " << hz(t.engineRate.load()) << "\nT2 (D)         " << t2Text << juce::String::fromUTF8("\nhost latency   ") << latText
      << juce::String::fromUTF8(")\nCPU load       ");
    if (ctx_.watch.live()) d << juce::String(100.0 * t.cpuLoad.load(), 1) << " % of block (last block, this machine)\n\n";
    else d << cpuNa << "\n\n";
    d << juce::String::fromUTF8("display        ") << (DisplayPrefs::reactive() ? "REACTIVE" : "OFF") << " (computer preference)\n";
    d << juce::String::fromUTF8("network view   ") << netPaintText() << "\n\n";  // R2-F (NN-25, réserve acceptée)
    d << juce::String::fromUTF8("SAFETY\nnon-finite     ") << static_cast<int>(t.nonFiniteResets.load()) << "\nguard +30 dBFS " << static_cast<int>(t.outputClampHits.load()) << "\nPM bound       "
      << static_cast<int>(t.pmClampHits.load()) << "\nlimiter        " << static_cast<int>(t.limiterHits.load()) << "\nELP +24 dBFS   " << static_cast<int>(t.elpHits.load())
      << juce::String::fromUTF8("\ndropped events   ") << static_cast<int>(t.droppedEvents.load()) << "\nPanic          " << static_cast<int>(t.panics.load()) << "\n\nmessage: " << engineMessage(ctx_.proc.lastMessage());
    static const char* tn[] = {"never observed", "STOPPED", "PLAYING"};
    const int ts = juce::jlimit(0, 2, t.transportState.load());
    // états P1 du référentiel (state.authorized : « autorisée / accordée », state.render : « hors temps réel ») ; le reste
    // de la ligne suit M-1
    const juce::String granted = nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("accordée"));
    const juce::String render = t.offline.load() ? "  " + nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps réel (transport)")) : juce::String();
    // R2-J : état publié par le moteur dès qu'un bloc a été traité (même source que l'ancienne plaque AUTONOMOUS STATES de
    // PERFORMANCE, TEL-05) ; avant tout bloc : état du processeur
    const bool authShown = ctx_.watch.published() ? t.autonomyAuthorized.load() : engineAuth;
    const juce::String authText =
        (authShown ? granted : juce::String::fromUTF8("withdrawn")) +
        (ctx_.watch.published() ? " (source " + engineText(authSourceName(static_cast<AuthSource>(t.autonomySource.load()))) + ")" + (t.autonomyLatched.load() ? "  Panic latch" : "")
                                : juce::String(" (") + kTelNoBlock + ")");
    d << "\n\nAUTHORIZATION  " << authText << "\ntransport      " << juce::String::fromUTF8(tn[ts])
      << render << "\nauthorizations " << static_cast<int>(t.authGrants.load()) << juce::String::fromUTF8("  revocations ")
      << static_cast<int>(t.authRevocations.load()) << juce::String::fromUTF8("  generation ") << static_cast<int>(t.authGeneration.load()) << "  log dropped " << static_cast<int>(t.taDropped.load())
      << "\nfile log: " << juce::String(SubdestrucktProcessor::taFlagPath()) << juce::String::fromUTF8(" (present = active)");
    const auto ev = ctx_.proc.taRecentEvents();
    for (size_t i = ev.size() > 8 ? ev.size() - 8 : 0; i < ev.size(); ++i) d << "\n  " << engineText(ev[i]);
    diag_.setText(d, juce::dontSendNotification);  // texte conservé (accessibilité, copie) ; affichage : HUD Diagnostic
    if (ctx_.eng7) {  // R2-S (étape 7) : trois colonnes nommées et deux tableaux de détails, mots validés le 2026-12-05 à 12 h 15
      using Rows = std::vector<std::tuple<juce::String, juce::String, int, int, juce::Colour>>;
      auto hud = [](HudDisplay& target, const char* title, const char* source, const Rows& rows) {
        sbd::r2::DisplayData x;
        x.title = title;
        x.source = juce::String::fromUTF8(source);
        for (const auto& r : rows) x.rows.push_back({std::get<0>(r), std::get<1>(r), std::get<2>(r), std::get<3>(r), std::get<4>(r)});
        target.setData(std::move(x));
      };
      const auto counted = [](const char* k, int v) { return std::make_tuple(juce::String(k), juce::String(v), 0, v > 0 ? 2 : 0, v > 0 ? tok::alert : tok::textDim); };
      const auto plain = [](const juce::String& k, const juce::String& v, int level = 0) { return std::make_tuple(k, v, level, -1, juce::Colour()); };
      // essai dans Reason (D-S-2) : version au format de la maquette validée (commit court, 7 caractères) et séparateurs
      // « · » simples : la ligne tient dans ENGINE à sa largeur utile, Inspector ouvert à 1440 x 900
      Rows engine{plain("Version", diagVersionText(SUBDESTRUCKT_BUILD_ID, SUBDESTRUCKT_COMMIT)),
                  plain("Sample rate", hz(t.hostRate.load()) + juce::String::fromUTF8(" (host) \xc2\xb7 ") + hz(t.engineRate.load()) + " (engine)"),
                  plain("Quality", juce::String(qualityName(ctx_.proc.quality())) + (prepared ? juce::String::fromUTF8("  (\xc3\x97") + kText + ")" : juce::String())),
                  plain("Feedback delay", prepared ? juce::String(t.delaySamples.load(), 2) + " engine samples" : notPrepared),
                  plain("Host latency", juce::String(ctx_.proc.getLatencySamples()) + " samples"),
                  plain("CPU", ctx_.watch.live() ? juce::String(100.0 * t.cpuLoad.load(), 1) + " % of a block (this computer)" : cpuNa),
                  plain("Display", DisplayPrefs::reactive() ? juce::String("REACTIVE (computer preference)")
                                                            : juce::String::fromUTF8("OFF (computer preference): flow, networks and Effective markers stopped; measures live"))};
      {
        static const char* keys[3] = {"FM network drawing", "CROSS network drawing", "MODULATION drawing"};
        bool any = false;
        for (size_t k = 0; k < 3; ++k) {
          const auto& ns = ctx_.netPaint[k];
          if (ns.frames == 0) continue;
          any = true;
          engine.push_back(plain(keys[k], juce::String(ns.lastMs, 2) + " ms (mean " + juce::String(ns.sumMs / ns.frames, 2) + ", max " + juce::String(ns.maxMs, 2) + ")"));
        }
        if (!any) engine.push_back(plain("Network drawing", juce::String::fromUTF8("\xe2\x80\x94 (no network view drawn yet)")));
      }
      hud(diagHud_, "ENGINE", "engine telemetry (last block), instance configuration", engine);
      hud(diagSafety_, "SAFETY COUNTERS", "engine telemetry (cumulative counters)",
          {counted("Invalid values reset", static_cast<int>(t.nonFiniteResets.load())), counted("Output guard (+30 dBFS)", static_cast<int>(t.outputClampHits.load())),
           counted("FM depth limit", static_cast<int>(t.pmClampHits.load())), counted("Limiter", static_cast<int>(t.limiterHits.load())),
           counted("Soft clip (+24 dBFS)", static_cast<int>(t.elpHits.load())), counted("Dropped events", static_cast<int>(t.droppedEvents.load())),
           counted("Panic", static_cast<int>(t.panics.load()))});
      {
        static const struct {
          ParamId id;
          const char* name;
        } arms[9] = {{ParamId::FltWtArm, "FLT WT"},   {ParamId::FltFmArm, "FLT FM"},   {ParamId::FltGlArm, "FLT GL"},
                     {ParamId::DstWt1Arm, "DST WT1"}, {ParamId::DstWt2Arm, "DST WT2"}, {ParamId::DstFm1Arm, "DST FM1"},
                     {ParamId::DstFm2Arm, "DST FM2"}, {ParamId::DstGl1Arm, "DST GL1"}, {ParamId::DstGl2Arm, "DST GL2"}};
        const auto pvals = ctx_.proc.parameters().values();
        juce::String armed;
        int na = 0;
        for (const auto& a : arms)
          if (pvals.flag(a.id)) armed << (na++ ? ", " : "") << a.name;
        const bool drone = ctx_.proc.drone();
        const juce::String droneState = drone ? (authShown ? nomenclatureText("state.active", nomen::kState, "ACTIF")
                                                            : nomenclatureText("state.configured", nomen::kState, juce::String::fromUTF8("CONFIGURÉ · SUSPENDU")))
                                              : nomenclatureText("state.off", nomen::kState, "OFF");
        Rows state{std::make_tuple(juce::String("Drone"), droneState, 0, drone ? (authShown ? 2 : 1) : 0, tok::warn),
                   std::make_tuple(nomenclatureText("perf.auth.armed", nomen::kOut, "Armements"), juce::String(na), 0, na > 0 ? (authShown ? 2 : 1) : 0, tok::warn)};
        if (na > 0) state.push_back(plain("Modules", armed, 1));
        state.push_back(std::make_tuple(juce::String("Authorization"), authText, 0, authShown ? 2 : 0, tok::warn));
        state.push_back(plain("Transport", juce::String::fromUTF8(tn[ts]) + render));
        state.push_back(plain("Output", !ctx_.watch.live() ? juce::String(kTelNoData)
                                                            : (std::max(t.peakL.load(), t.peakR.load()) > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE"))));
        state.push_back(plain("Authorizations", juce::String(static_cast<int>(t.authGrants.load())) + juce::String::fromUTF8(" given \xc2\xb7 ") +
                                                    juce::String(static_cast<int>(t.authRevocations.load())) + " withdrawn"));
        {  // aucun message encore : tiret, comme les autres lignes sans valeur (essai dans Reason du 2026-12-05)
          const auto msg = engineMessage(ctx_.proc.lastMessage());
          state.push_back(plain("Last message", msg.isEmpty() ? juce::String::fromUTF8("\xe2\x80\x94") : msg));
        }
        hud(diagState_, "STATE", "engine telemetry (last block)", state);
      }
      {
        const auto st2 = ctx_.proc.snapshotState();
        hud(diagPreset_, "PRESET DETAILS", "sound state of this instance",
            {plain("Seed", juce::String::toHexString(static_cast<juce::int64>(st2.seed))),
             plain(juce::String::fromUTF8("Randomize \xc2\xb7 Mutate \xc2\xb7 Evolve"),
                   juce::String(static_cast<juce::int64>(st2.streamCounters[0])) + juce::String::fromUTF8(" \xc2\xb7 ") + juce::String(static_cast<juce::int64>(st2.streamCounters[1])) +
                       juce::String::fromUTF8(" \xc2\xb7 ") + juce::String(static_cast<juce::int64>(st2.streamCounters[2]))),
             plain("State format", "version 4"), plain("Preset folder", juce::String(ctx_.proc.presetDirectory()))});
        const auto b = resolveBank(ctx_.proc.currentBank());
        const bool factory = ctx_.proc.currentBank().rfind("factory:", 0) == 0;
        hud(diagFiles_, "SOUND FILES", "banks of this instance and library",
            {plain("Bank playing", b ? juce::String(b->name()) + (factory ? " (factory)" : "") : juce::String::fromUTF8("\xe2\x80\x94")),
             plain("Banks made in BANK LAB", juce::String(static_cast<int>(UserBanks::ids().size()))),
             plain("Banks saved in the library", juce::String(static_cast<int>(ctx_.proc.bankLibrary().size())))});
      }
      return;
    }
    sbd::r2::DisplayData h;
    h.title = "DIAGNOSTICS";
    h.source = juce::String::fromUTF8("engine telemetry (cumulative counters, last block), instance configuration");
    const auto row = [&h](const juce::String& k, const juce::String& v, int level = 0, int led = -1, juce::Colour c = {}) { h.rows.push_back({k, v, level, led, c}); };
    const auto counter = [&](const juce::String& k, int v) { row(k, juce::String(v), 0, v > 0 ? 2 : 0, v > 0 ? tok::alert : tok::textDim); };
    row("Build", juce::String(SUBDESTRUCKT_BUILD_ID) + "  commit " + juce::String(SUBDESTRUCKT_COMMIT).substring(0, 12));
    row(juce::String::fromUTF8("host / engine Fs"), hz(t.hostRate.load()) + " / " + hz(t.engineRate.load()) + "  (" + (prepared ? "K " + kText + ", " : juce::String()) +
                                                        qualityName(ctx_.proc.quality()) + ")");
    row("T2 (D)", t2Text);
    row(juce::String::fromUTF8("Host latency"), latText + ")");
    row("CPU", cpu);
    row("Display", DisplayPrefs::reactive() ? juce::String("REACTIVE (computer preference)")
                                            : juce::String::fromUTF8("OFF (computer preference): flow, networks and Effective markers stopped; measures live"));
    {  // R2-F (NN-25, réserve acceptée) : coût de dessin mesuré. R2-I (R-10) : une ligne principale par vue dessinée
       // (dernier, moyen, maximum) et une ligne secondaire (images, échelle, cible) ; la ligne unique était coupée
      static const char* keys[3] = {"Network FM", "Network CROSS", "Network MOD"};
      bool any = false;
      for (size_t k = 0; k < 3; ++k) {
        const auto& ns = ctx_.netPaint[k];
        if (ns.frames == 0) continue;
        any = true;
        row(keys[k], "last " + juce::String(ns.lastMs, 2) + juce::String::fromUTF8(" \xc2\xb7 mean ") + juce::String(ns.sumMs / ns.frames, 2) + juce::String::fromUTF8(" \xc2\xb7 max ") +
                         juce::String(ns.maxMs, 2) + " ms");
        row("draw", juce::String(ns.frames) + juce::String::fromUTF8(ns.frames == 1 ? " frame \xc2\xb7 scale x" : " frames \xc2\xb7 scale x") + juce::String(ns.scale, 1) +
                        juce::String::fromUTF8(" \xc2\xb7 target 2 ms"), 1);
      }
      if (!any) row(juce::String::fromUTF8("Network view"), netPaintText());
    }
    counter("Non-finite", static_cast<int>(t.nonFiniteResets.load()));
    counter("Guard +30 dBFS", static_cast<int>(t.outputClampHits.load()));
    counter("PM bound", static_cast<int>(t.pmClampHits.load()));
    counter("Limiter", static_cast<int>(t.limiterHits.load()));
    counter("ELP +24 dBFS", static_cast<int>(t.elpHits.load()));
    counter(juce::String::fromUTF8("Dropped events"), static_cast<int>(t.droppedEvents.load()));
    counter("Panic", static_cast<int>(t.panics.load()));
    {  // R2-J (INC-09) : états autonomes, auparavant dans la plaque AUTONOMOUS STATES de PERFORMANCE (mêmes données publiées)
      static const struct {
        ParamId id;
        const char* name;
      } arms[9] = {{ParamId::FltWtArm, "FLT WT"},   {ParamId::FltFmArm, "FLT FM"},   {ParamId::FltGlArm, "FLT GL"},
                   {ParamId::DstWt1Arm, "DST WT1"}, {ParamId::DstWt2Arm, "DST WT2"}, {ParamId::DstFm1Arm, "DST FM1"},
                   {ParamId::DstFm2Arm, "DST FM2"}, {ParamId::DstGl1Arm, "DST GL1"}, {ParamId::DstGl2Arm, "DST GL2"}};
      const auto pvals = ctx_.proc.parameters().values();
      juce::String armed;
      int na = 0;
      for (const auto& a : arms)
        if (pvals.flag(a.id)) armed << (na++ ? ", " : "") << a.name;
      const bool drone = ctx_.proc.drone();
      const juce::String droneState = drone ? (authShown ? nomenclatureText("state.active", nomen::kState, "ACTIF")
                                                          : nomenclatureText("state.configured", nomen::kState, juce::String::fromUTF8("CONFIGURÉ · SUSPENDU")))
                                            : nomenclatureText("state.off", nomen::kState, "OFF");
      row("Drone", droneState, 0, drone ? (authShown ? 2 : 1) : 0, tok::warn);
      row(nomenclatureText("perf.auth.armed", nomen::kOut, "Armements"), juce::String(na), 0, na > 0 ? (authShown ? 2 : 1) : 0, tok::warn);
      if (na > 0) row("Modules", armed, 1);
    }
    row("Authorization", authText, 0, authShown ? 2 : 0, tok::warn);
    row("Transport", juce::String::fromUTF8(tn[ts]) + render);
    // sortie : déduite de la seule crête mesurée du dernier bloc (TEL-05) ; sans bloc traité : indisponible
    row("Output", !ctx_.watch.live() ? juce::String(kTelNoData) : (std::max(t.peakL.load(), t.peakR.load()) > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE")));
    row("TA log", juce::String(static_cast<int>(t.authGrants.load())) + juce::String::fromUTF8(" authorizations, ") + juce::String(static_cast<int>(t.authRevocations.load())) +
                          juce::String::fromUTF8(" revocations, generation ") + juce::String(static_cast<int>(t.authGeneration.load())) + ", dropped " +
                          juce::String(static_cast<int>(t.taDropped.load())));
    row("Message", engineMessage(ctx_.proc.lastMessage()), 1);
    for (size_t i = ev.size() > 6 ? ev.size() - 6 : 0; i < ev.size(); ++i) row(juce::String::fromUTF8("event"), engineText(ev[i]), 1);
    diagHud_.setData(std::move(h));
  }
  // R2-F (F-03, NN-25 en réserve acceptée) : temps de dessin mesuré par les vues NEURAL de cette instance (cible 2 ms)
  juce::String netPaintText() const {
    static const char* names[3] = {"FM NEURAL", "CROSS NEURAL", "MODULATION NEURAL"};
    juce::StringArray parts;
    for (size_t k = 0; k < 3; ++k) {
      const auto& s = ctx_.netPaint[k];
      if (s.frames == 0) continue;
      parts.add(juce::String(names[k]) + ": last " + juce::String(s.lastMs, 2) + " ms, mean " + juce::String(s.sumMs / s.frames, 2) + " ms, max " + juce::String(s.maxMs, 2) +
                " ms, " + juce::String(s.frames) + " frames, scale x" + juce::String(s.scale, 1) + " (target 2 ms)");
    }
    return parts.isEmpty() ? juce::String::fromUTF8("\xe2\x80\x94 (no network view drawn yet)") : parts.joinIntoString("; ");
  }
  void paint(juce::Graphics& g) override {
    if (ctx_.eng7) {  // R2-S : plaques des sections de SETUP et de TOOLS (titres et sous-titres : libellés)
      static const juce::Colour accent[kSections] = {tok::wt, tok::wt, tok::mod, tok::mod, tok::warn, tok::cross, tok::mod};
      for (int k = 0; k < kSections; ++k) {
        if (!secTitle_[k].isVisible() || secPlate_[static_cast<size_t>(k)].isEmpty()) continue;
        const auto r = secPlate_[static_cast<size_t>(k)].toFloat();
        g.setColour(tok::panel);
        g.fillRoundedRectangle(r, tok::radius);
        g.setColour(tok::panelEdge);
        g.drawRoundedRectangle(r.reduced(0.5f), tok::radius, 1.0f);
        g.setColour(accent[k]);
        g.fillRect(r.getX() + 8.0f, r.getY() + 9.0f, 3.0f, 12.0f);
      }
    }
    if (on(7)) frameList(g, learnVp_.getBounds().expanded(1));  // E-05 : cadre de la liste des affectations
  }
  // R2-S : plaque d'une section (titre, sous-titre) ; renvoie la zone du contenu et descend `y`
  juce::Rectangle<int> placeSection(int sec, int x, int& y, int w, int innerH, bool apply) {
    const juce::Rectangle<int> plate(x, y, w, 30 + innerH + 10);
    if (apply) {
      secPlate_[static_cast<size_t>(sec)] = plate;
      const int tw = static_cast<int>(juce::GlyphArrangement::getStringWidth(uiFont(11.5f, true), kSectionTitle[sec])) + 6;
      secTitle_[sec].setBounds(x + 16, y + 6, tw, 18);
      secSub_[sec].setBounds(x + 16 + tw + 4, y + 6, std::max(0, w - tw - 40), 18);
    }
    y += plate.getHeight() + tok::gap;
    return {x + 14, plate.getY() + 30, w - 28, innerH};
  }
  // R2-S (maquette n° 1) : SETUP en deux colonnes (VOICE, TUNING | PRESETS, MIDI LEARN, CAPTURES), une seule sous 900 px ;
  // renvoie la hauteur nécessaire
  int layoutSetup(juce::Rectangle<int> r, bool apply) {
    const bool one = r.getWidth() < 900;
    const int colW = one ? r.getWidth() : (r.getWidth() - tok::gap) / 2, inW = colW - 28;
    int yL = r.getY(), yR = r.getY();
    int& y1 = yL;
    int& y2 = one ? yL : yR;
    const int x1 = r.getX(), x2 = one ? r.getX() : r.getX() + colW + tok::gap;
    // VOICE et TUNING : panneaux de réglages (hauteur : celle de leur disposition)
    auto a = placeSection(SecVoice, x1, y1, colW, voice_.panel.preferredHeight(std::max(60, inW - 10)) + 4, apply);
    if (apply) voice_.setBounds(a);
    a = placeSection(SecTuning, x1, y1, colW, 20 + tune_.panel.preferredHeight(std::max(60, inW - 10)) + 4, apply);
    if (apply) {  // « CUSTOM uses the note offsets below. » : première ligne de la section, le panneau dessous
      tuneHint_.setBounds(a.removeFromTop(20));
      tuneHint_.setJustificationType(juce::Justification::centredLeft);
      tune_.setBounds(a);
    }
    // PRESETS
    a = placeSection(SecPresets, x2, y2, colW, 32 + 32 + 8 + 32 + 24, apply);
    if (apply) {
      auto l1 = a.removeFromTop(32);
      presets_.setBounds(l1.removeFromLeft(l1.getWidth() - 204).reduced(2));
      load_.setBounds(l1.removeFromLeft(95).reduced(2));
      fav_.setBounds(l1.reduced(2));
      auto l2 = a.removeFromTop(32);
      save_.setBounds(l2.removeFromRight(110).reduced(2));
      saveName_.setBounds(l2.removeFromLeft(l2.getWidth() * 10 / 21).reduced(2));
      saveTags_.setBounds(l2.reduced(2));
      a.removeFromTop(8);
      restore_.setBounds(a.removeFromTop(32).withWidth(std::min(a.getWidth(), std::max(330, restore_.r1Width()))).reduced(2));
      state_.setBounds(a.removeFromTop(24).reduced(2, 2));
    }
    // MIDI LEARN
    a = placeSection(SecMidi, x2, y2, colW, 32 + 40 + 110, apply);
    if (apply) {
      flowRow(a, {{&learnSel_, 160}, {&learnCancel_, 120}});
      learnInfo_.setBounds(a.removeFromTop(40));
      learnVp_.setBounds(a.reduced(1));
      placeEmptyHint(learnEmpty_, learnVp_.getBounds());
      const int lw = std::max(200, std::min(640, a.getWidth() - learnVp_.getScrollBarThickness()));
      for (auto& row : learnRows_) row->setSize(lw - 20, 28);
      learnList_.setSize(lw, learnList_.getHeight());
    }
    // CAPTURES (une ligne par capture, plus la ligne d'armement)
    const int caps = std::max(1, static_cast<int>(ctx_.proc.captures().size()));
    std::array<int, 6> cw{};  // largeur R1 de chaque touche CLEAR (COV-R1 : libellé entier dans la face du gabarit)
    for (size_t k = 0; k < cw.size(); ++k) cw[k] = std::max(110, capClear_[k]->r1Width() + 4);
    const int clearRows = flowRows(inW, {cw[0], cw[1], cw[2], cw[3], cw[4], cw[5]});
    a = placeSection(SecCaptures, x2, y2, colW, 32 + 32 * clearRows + 15 * (caps + 1) + 10, apply);
    if (apply) {
      flowRow(a, {{&capNow_, 180}});
      flowRow(a, {{capClear_[0].get(), cw[0]}, {capClear_[1].get(), cw[1]}, {capClear_[2].get(), cw[2]}, {capClear_[3].get(), cw[3]}, {capClear_[4].get(), cw[4]},
                  {capClear_[5].get(), cw[5]}});
      caps_.setBounds(a.reduced(2, 2));
    }
    return std::max(yL, yR) - tok::gap - r.getY();
  }
  // R2-S (maquette n° 2) : TOOLS = RANDOMIZE puis DIAGNOSTICS (trois colonnes, puis les deux tableaux de détails ; une
  // colonne sous 900 px) ; renvoie la hauteur nécessaire
  int layoutTools(juce::Rectangle<int> r, bool apply) {
    int y = r.getY();
    const int x = r.getX(), w = r.getWidth(), inW = w - 28;
    const int per = std::max(1, inW / 118), n = static_cast<int>(RandomFamily::Count);
    const int famRows = (n + per - 1) / per;
    const int hr = 32 * flowRows(inW, {160, 260, 130, 130, 150}) + 32 * famRows + 32 * flowRows(inW, {130, 220, 110, 80, 140, 90}) + 36;
    auto a = placeSection(SecRandom, x, y, w, hr, apply);
    if (apply) {
      flowRow(a, {{&profile_, 160}, {&intensity_, 260}, {&rnd_, 130}, {&mut_, 130}, {&clearLocks_, 150}});
      for (int f = 0; f < n; ++f) fam_[f].setBounds(juce::Rectangle<int>(a.getX() + (f % per) * 118, a.getY() + (f / per) * 32, 118, 32).reduced(2));
      a.removeFromTop(32 * famRows);
      flowRow(a, {{&evoMode_, 130}, {&evoRate_, 220}, {&evoStart_, 110}, {&evoStop_, 80}, {&evoReset_, 140}, {&evoCommit_, 90}});
      rndInfo_.setBounds(a.removeFromTop(36).reduced(2, 2));
    }
    const bool one = inW < 860;
    const int top = one ? 32 : 0;  // étroit : l'interrupteur et la langue des bulles passent sur leur propre rangée
    // tables dans l'ordre de la maquette n° 2 (ENGINE, SAFETY COUNTERS, STATE, puis PRESET DETAILS, SOUND FILES), avec la
    // largeur utile de chacune (aucune clé ni valeur courante coupée, mesurée : rowsNaturalWidth) : une rangée prend
    // autant de tables que la largeur en tient, la place en plus est partagée en proportion. 1440 x 900 : trois colonnes
    // puis deux tables ; plus étroit : deux tables par rangée, puis une
    struct Table {
      HudDisplay* hud;
      int minW, h;
    };
    const std::array<Table, 5> tables{{{&diagHud_, 400, hudRowsH(10)}, {&diagSafety_, 280, hudRowsH(7)}, {&diagState_, 400, hudRowsH(9)},
                                       {&diagPreset_, 460, hudRowsH(4)}, {&diagFiles_, 300, hudRowsH(3)}}};
    std::vector<std::pair<size_t, size_t>> rowsOf;  // tables [début, fin) de chaque rangée
    for (size_t i = 0; i < tables.size();) {
      size_t j = i + 1;
      int sum = tables[i].minW;
      while (j < tables.size() && sum + tok::gap + tables[j].minW <= inW) sum += tok::gap + tables[j++].minW;
      rowsOf.emplace_back(i, j);
      i = j;
    }
    const auto rowH = [&](std::pair<size_t, size_t> rw) {
      int h = 0;
      for (size_t k = rw.first; k < rw.second; ++k) h = std::max(h, tables[k].h);
      return h;
    };
    int hd = top - tok::gap;
    for (const auto& rw : rowsOf) hd += rowH(rw) + tok::gap;
    a = placeSection(SecDiag, x, y, w, hd, apply);
    if (apply) {
      const auto& pl = secPlate_[SecDiag];
      auto bar = one ? a.removeFromTop(top) : juce::Rectangle<int>(pl.getX(), pl.getY() + 3, pl.getWidth() - 10, 24);
      helpLang_.setBounds(bar.removeFromRight(130).reduced(2, 1));
      helpLangTitle_.setBounds(bar.removeFromRight(110));
      reactive_.setBounds(bar.removeFromRight(std::min(bar.getWidth(), std::max(220, reactive_.r1Width()))).reduced(2, 0));
      if (!one) {  // le sous-titre s'arrête avant l'interrupteur
        auto& sub = secSub_[SecDiag];
        sub.setBounds(sub.getBounds().withRight(std::max(sub.getX(), reactive_.getX() - 8)));
      }
      diag_.setBounds(a);
      int yy = a.getY();
      for (const auto& rw : rowsOf) {
        int sum = 0;
        for (size_t k = rw.first; k < rw.second; ++k) sum += tables[k].minW;
        const int h = rowH(rw), free = a.getWidth() - static_cast<int>(rw.second - rw.first - 1) * tok::gap;
        int xx = a.getX();
        for (size_t k = rw.first; k < rw.second; ++k) {
          const int tw = k + 1 == rw.second ? a.getRight() - xx : tables[k].minW * free / sum;
          tables[k].hud->setBounds(xx, yy, tw, h);
          xx += tw + tok::gap;
        }
        yy += h + tok::gap;
      }
    }
    return y - tok::gap - r.getY();
  }
  void resized() override {
    auto r = getLocalBounds().reduced(tok::gap);
    if (ctx_.eng7) {  // R2-S : une seule rangée de 6 pages
      groups_.setBounds(r.removeFromTop(tok::tabH).removeFromLeft(std::min(groups_.r1Width(), r.getWidth())));
      tabs_.setBounds({});
    } else {  // groupes à gauche, outils du groupe à droite ; deux rangées quand la largeur manque (E-03)
      const int gw = groups_.r1Width(), tw = toolsWidth_;
      if (gw + tok::gap * 2 + tw <= r.getWidth()) {
        auto row = r.removeFromTop(tok::tabH);
        groups_.setBounds(row.removeFromLeft(gw));
        row.removeFromLeft(tok::gap * 2);
        tabs_.setBounds(row.removeFromLeft(std::min(tabs_.r1Width(), row.getWidth())));
      } else {
        groups_.setBounds(r.removeFromTop(tok::tabH).removeFromLeft(std::min(gw, r.getWidth())));
        tabs_.setBounds(r.removeFromTop(tok::tabH).removeFromLeft(std::min(tabs_.r1Width(), r.getWidth())));
      }
    }
    r.removeFromTop(tok::gap);
    const bool narrow = r.getWidth() < 900;
    fmTool_.setBounds(r);  // R2-F (F-03a) : FM NETWORK (barre, NEURAL ou TABLE, aide clavier)
    crossTool_.setBounds(r);  // R2-F (F-03b) : CROSS NETWORK (barre, NEURAL ou TABLE, aide clavier)
    modTool_.setBounds(r);  // R2-F (F-03c) : MODULATION (barre, NEURAL ou TABLE)
    if (bankLab_) bankLab_->setBounds(r);  // R2-R : nouvelle page BANK LAB
    {  // banques
      auto a = r;
      flowRow(a, {{&cycle_, 130}, {&import_, 150}, {&export_, 150}});
      if (narrow) {
        banks_.setBounds(a.removeFromBottom(60).reduced(8, 2));
        waveEd_.setBounds(a.reduced(2));
      } else {
        waveEd_.setBounds(a.removeFromLeft(a.getWidth() * 58 / 100).reduced(2));
        banks_.setBounds(a.reduced(8, 2));
      }
    }
    if (ctx_.eng7) {  // R2-S : SETUP et TOOLS en sections (les anciens outils sont des sections)
      layoutSetup(r, true);
      layoutTools(r, true);
      return;
    }
    voice_.setBounds(r);
    voice_.resized();
    {  // presets / état
      auto a = r;
      auto left = narrow ? a.removeFromTop(32 + 32 + 8 + 44) : a.removeFromLeft(std::min(560, a.getWidth() / 2));
      auto l1 = left.removeFromTop(32);
      presets_.setBounds(l1.removeFromLeft(l1.getWidth() - 204).reduced(2));
      load_.setBounds(l1.removeFromLeft(95).reduced(2));
      fav_.setBounds(l1.reduced(2));
      auto l2 = left.removeFromTop(32);
      save_.setBounds(l2.removeFromRight(110).reduced(2));  // E-04 : largeur du rendu R1 garantie, les champs se partagent le reste
      saveName_.setBounds(l2.removeFromLeft(l2.getWidth() * 10 / 21).reduced(2));
      saveTags_.setBounds(l2.reduced(2));
      left.removeFromTop(8);
      restore_.setBounds(left.removeFromTop(44).reduced(2));
      state_.setBounds(narrow ? a.reduced(2, 6) : a.reduced(10, 2));
    }
    {  // randomizer
      auto a = r;
      flowRow(a, {{&profile_, 160}, {&intensity_, 260}, {&rnd_, 130}, {&mut_, 130}, {&clearLocks_, 150}});
      {  // familles : repli par rangées entières
        const int per = std::max(1, a.getWidth() / 118), n = static_cast<int>(RandomFamily::Count);
        for (int f = 0; f < n; ++f) fam_[f].setBounds(juce::Rectangle<int>(a.getX() + (f % per) * 118, a.getY() + (f / per) * 32, 118, 32).reduced(2));
        a.removeFromTop(32 * ((n + per - 1) / per));
      }
      flowRow(a, {{&evoMode_, 120}, {&evoRate_, 220}, {&evoStart_, 120}, {&evoStop_, 80}, {&evoReset_, 88}, {&evoCommit_, 100}});
      rndInfo_.setBounds(a.removeFromTop(std::min(220, std::max(60, a.getHeight()))).reduced(2, 6));
    }
    {  // MIDI Learn
      auto a = r;
      flowRow(a, {{&learnSel_, 280}, {&learnCancel_, 200}});
      learnInfo_.setBounds(a.removeFromTop(70));
      learnVp_.setBounds(a.reduced(1));
      placeEmptyHint(learnEmpty_, learnVp_.getBounds());
      const int lw = std::max(200, std::min(640, a.getWidth() - learnVp_.getScrollBarThickness()));
      for (auto& row : learnRows_) row->setSize(lw - 20, 28);
      learnList_.setSize(lw, learnList_.getHeight());
    }
    {  // DIAGNOSTICS : interrupteur REACTIVE DISPLAY (G-03a) au-dessus du HUD
      auto a = r;
      auto top = a.removeFromTop(40);
      reactive_.setBounds(top.removeFromLeft(std::min(top.getWidth(), std::max(260, reactive_.r1Width()))).reduced(2));
      top.removeFromLeft(tok::gap);
      helpLangTitle_.setBounds(top.removeFromLeft(std::min(top.getWidth(), 110)));
      helpLang_.setBounds(top.removeFromLeft(std::min(top.getWidth(), 130)).reduced(2, 8));
      a.removeFromTop(tok::gap / 2);
      diag_.setBounds(a);
      diagHud_.setBounds(a);
    }
    {  // captures
      auto a = r;
      flowRow(a, {{&capNow_, 180}, {capClear_[0].get(), 114}, {capClear_[1].get(), 114}, {capClear_[2].get(), 114}, {capClear_[3].get(), 114}, {capClear_[4].get(), 114},
                  {capClear_[5].get(), 114}});
      caps_.setBounds(a.reduced(2, 6));
    }
  }

 private:
  TabStrip groups_, tabs_;
  std::array<int, 5> lastTool_{{0, 2, 3, 4, 6}};  // dernier outil ouvert par groupe (état d'interface, jamais persisté : INV-03)
  int toolsWidth_ = 0;                             // plus grande largeur R1 de la rangée d'outils, tous groupes (disposition stable)
  ListOnlyComboBox topo_;  // R2-P : flèches sans effet, comme TOPOLOGY… d'ENGINES (décision du 2026-12-05)
  juce::Label netInfo_;
  NetworkTool fmTool_;     // R2-F (F-03a) : remplace la grille de 16 cellules et le graphe (le moniteur de PERFORMANCE garde le sien)
  NetworkTool crossTool_;  // R2-F (F-03b) : remplace les deux grilles de cellules de CROSS
  MatrixTool modTool_;  // R2-F (F-03c) : vue NEURAL de la matrice et liste (TABLE)
  WaveEditor0 waveEd_;
  std::unique_ptr<BankLabPage> bankLab_;  // R2-R : nouvelle page (interrupteur UiContext::bankLab)
  juce::ComboBox cycle_;
  ScrollPanel voice_;
  ScrollPanel tune_;  // R2-S : section TUNING de SETUP (A4, gamme, décalages des notes) ; vide sans l'interrupteur
  ActionCell import_, export_;
  juce::Label banks_;
  juce::ComboBox presets_;
  ActionCell load_, fav_, save_;
  juce::TextEditor saveName_, saveTags_;
  NeuralCell restore_;
  juce::Label state_;
  juce::ComboBox profile_, evoMode_;
  juce::Slider intensity_, evoRate_;
  juce::ToggleButton fam_[static_cast<int>(RandomFamily::Count)];
  ActionCell rnd_, mut_, evoStart_, evoStop_, evoReset_, evoCommit_, clearLocks_;
  juce::Label rndInfo_;
  ActionCell learnSel_, learnCancel_;
  juce::Label learnInfo_, learnEmpty_;
  juce::Viewport learnVp_;
  juce::Component learnList_;
  std::vector<std::unique_ptr<ActionCell>> learnRows_;
  std::vector<int> learnCcs_;
  juce::Label diag_, caps_;
  HudDisplay diagHud_{sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral};
  NeuralCell reactive_;  // G-03a : préférence REACTIVE / OFF de l'ordinateur
  juce::Label helpLangTitle_;  // R2-P : « HELP LANGUAGE »
  juce::ComboBox helpLang_;    // R2-P : English / Français, préférence de l'ordinateur
  ActionCell capNow_;
  std::unique_ptr<ActionCell> capClear_[6];
  std::unique_ptr<juce::FileChooser> chooser_;
  int tab_ = 0, capPending_ = 0;
  // R2-S (étape 7) : sections de SETUP et de TOOLS (titre, sous-titre, plaque peinte), colonnes de DIAGNOSTICS
  juce::Label tuneHint_, secTitle_[kSections], secSub_[kSections];
  std::array<juce::Rectangle<int>, kSections> secPlate_{};
  HudDisplay diagSafety_{sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral};
  HudDisplay diagState_{sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral};
  HudDisplay diagPreset_{sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral};
  HudDisplay diagFiles_{sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral};
  int shownPage_ = -1;  // R2-S : page montrée au dernier showTab (repeint de la vue quand elle change)
  std::array<int, 6> lastPageTool_{{0, 1, 2, 3, 4, 6}};  // dernière adresse d'outil ouverte par page (jamais persistée)
  int capsShown_ = -1;                                   // nombre de captures affichées (la hauteur de CAPTURES en dépend)
};

}  // namespace

// R2-F (F-03b) : textes validés des routes pour les outils réseau (NeuralViews.cpp) ; littéraux inventoriés gardés ici
juce::String netRouteAddText() { return nomenclatureText("eng.matrix.add", nomen::kOut, "+ route"); }
juce::String netRouteRemoveText() { return nomenclatureText("eng.matrix.remove", nomen::kOut, juce::String::fromUTF8("− route")); }
juce::String netPreviewText(bool delayed) { return previewText(delayed); }
juce::String netPortHeader(int port) { return portHeader(port); }
juce::String netRouteTip(bool present) {
  return present ? juce::String::fromUTF8("Remove the route (committed transaction, Undo)") : juce::String::fromUTF8("Add the route (B-T2 causal class computed, Undo)");
}
juce::String netNoRouteText() { return juce::String::fromUTF8("no route: depth kept, no effect"); }

// R2-S : ligne Version de DIAGNOSTICS › ENGINE (format de la maquette n° 2 validée : commit court, 7 caractères)
juce::String diagVersionText(const juce::String& buildId, const juce::String& commit) {
  return buildId + juce::String::fromUTF8(" \xc2\xb7 commit ") + commit.substring(0, 7);
}

std::unique_ptr<SpaceView> makeEngineeringView(UiContext& c) { return std::make_unique<EngineeringView>(c); }

}  // namespace sbd::ui
