#include "ui/day/DayStyle.h"
#include "MainEditor.h"
#include "ui/TensorView.h"
#include <cstring>
#include "PresetLibraryPanel.h"
#include "ui/DisplayPrefs.h"
#include "ui/EngineText.h"
#include "ui/r2/Labels.h"

#include <algorithm>
#include <map>

#include "BuildInfo.h"
#include "core/StateCodec.h"
#include "core/WtAssets.h"

namespace sbd::ui {

namespace {
bool visibleIn(const juce::Component* c, const juce::Component* root) {
  // la racine (éditeur) n'est visible qu'une fois placée par l'hôte : seule la chaîne de ses descendants compte
  for (; c != nullptr; c = c->getParentComponent()) {
    if (c == root) return true;
    if (!c->isVisible()) return false;
  }
  return false;
}
juce::String fmtV(ParamId id, float v) { return displayValue(id, v); }
}  // namespace

// ================================================================ Destination Inspector
struct InspectorPanel::Impl {
  // libellés validés du référentiel (inspector.*, B2-04 P2 / P3)
  explicit Impl(UiContext& c)
      : pin(nomenclatureText("inspector.pin", nomen::kOut, juce::String::fromUTF8("Épingler")), tok::mod),
        lock(nomenclatureText("inspector.lock", nomen::kOut, "Verrou Randomize"), tok::mod),
        reset(nomenclatureText("inspector.reset", nomen::kOut, juce::String::fromUTF8("Défaut")), tok::text),
        learn(nomenclatureText("inspector.learn", nomen::kOut, "MIDI Learn"), tok::mod),
        entry(nomenclatureText("inspector.entry", nomen::kOut, "Saisie"), tok::text),
        add(nomenclatureText("inspector.add", nomen::kOut, "+ Modulation"), tok::mod) {
    juce::ignoreUnused(c);
  }
  juce::Label title, info, mods, tech;
  juce::String tensorPlay;
  std::vector<std::unique_ptr<juce::Label>> modRows;  // bande basse : une ligne par lien de modulation (E-02c)
  juce::StringArray modLines;  // tech : rangs 6 à 8 (automation, MIDI, cadences, chemin, STABLE ID), en bas (E-02)
  int infoLines = 6, techLines = 4;
  ActionCell pin, lock, reset, learn, entry, add;
  juce::ComboBox src, rate;
  juce::Slider depth;
  juce::Component* alias = nullptr;
  // alias conservés (visibilité seule) : une sélection ne détruit jamais une commande existante
  std::map<int, std::unique_ptr<juce::Component>> aliases;
  std::vector<std::unique_ptr<ActionCell>> removes;
  std::vector<std::uint32_t> removeIds;
};

InspectorPanel::InspectorPanel(UiContext& c) : impl_(std::make_unique<Impl>(c)), ctx_(c) {
  auto& m = *impl_;
  m.pin.setButtonText(nomenclatureText("inspector.pin", nomen::kOut, juce::String::fromUTF8("Épingler")));
  m.reset.setButtonText(nomenclatureText("inspector.reset", nomen::kOut, juce::String::fromUTF8("Défaut")));
  m.title.setFont(uiFont(tok::fontHead, true));
  m.title.setColour(juce::Label::textColourId, tok::text);
  for (auto* l : {&m.info, &m.mods, &m.tech}) {
    l->setFont(numFont(10.5f));
    l->setColour(juce::Label::textColourId, tok::text);
    l->setJustificationType(juce::Justification::topLeft);
  }
  m.pin.setClickingTogglesState(true);
  m.pin.setTooltip(juce::String::fromUTF8("Pinned: selecting another control does not replace this context"));
  m.lock.setClickingTogglesState(true);
  m.lock.onClick = [this] {
    if (isTensorParam(id_)) return;
    if (impl_->lock.getToggleState()) ctx_.random.locks.insert(id_);
    else ctx_.random.locks.erase(id_);
  };
  m.reset.setTooltip(juce::String::fromUTF8("Resets the Base value to the registry default (host gesture, Undo)"));
  m.reset.onClick = [this] {
    if (auto* b = asBound(impl_->alias)) b->userSet(paramSpec(id_).defaultValue);
  };
  m.entry.onClick = [this] {
    if (auto* cc = dynamic_cast<ContinuousControl*>(impl_->alias)) cc->beginNumericEntry();
  };
  m.learn.onClick = [this] { if (!isTensorParam(id_)) ctx_.proc.setMidiLearnTarget(idx(id_)); };
  for (int s = 1; s < kNumModSources; ++s) m.src.addItem(modSourceLabel(static_cast<ModSource>(s)), s);
  m.src.setSelectedId(static_cast<int>(ModSource::Lfo1));
  m.src.setTitle("Modulation source");
  m.rate.addItem("Control", 1);
  m.rate.addItem("Audio", 2);
  m.rate.setSelectedId(1);
  m.rate.setTitle("Rate");
  m.depth.setSliderStyle(juce::Slider::LinearHorizontal);
  m.depth.setRange(-1.0, 1.0, 0.001);
  m.depth.setValue(0.25);
  m.depth.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 18);
  m.depth.setTitle("Depth");
  m.add.onClick = [this] {
    if (isTensorParam(id_)) return;
    ModRoute r;
    r.source = static_cast<ModSource>(impl_->src.getSelectedId());
    r.dest = id_;
    r.depth = static_cast<float>(impl_->depth.getValue());
    r.rate = impl_->rate.getSelectedId() == 2 ? ModRate::Audio : ModRate::Control;
    if (modLinkedId(ctx_.proc.currentMod(), r.source, r.dest) == 0) ctx_.proc.modAdd(r);  // O-1k (MO-DUP-01)
    refresh();
  };
  for (auto* x : std::initializer_list<juce::Component*>{&m.title, &m.info, &m.mods, &m.tech, &m.pin, &m.lock, &m.reset, &m.learn, &m.entry, &m.add, &m.src, &m.rate, &m.depth})
    addAndMakeVisible(*x);
  // R2-S (phase S-4) : bulles d'aide de l'INSPECTOR
  help::tag(m.pin, "ui.insp.pin", help::Gest::Switch, help::textCaption());
  help::tag(m.lock, "ui.insp.lock", help::Gest::Switch, help::textCaption());
  help::tag(m.reset, "ui.insp.default", help::Gest::Action, help::textCaption());
  help::tag(m.learn, "ui.insp.learn", help::Gest::Action, help::textCaption());
  help::tag(m.entry, "ui.insp.enter", help::Gest::Action, help::textCaption());
  help::tag(m.add, "ui.insp.add_mod", help::Gest::Action, help::textCaption());
  help::tag(m.src, "ui.insp.source", help::Gest::List, help::textCaption());
  help::tag(m.rate, "ui.eng.mod.rate", help::Gest::List, help::textCaption());
  help::tag(m.depth, "ui.insp.depth", help::Gest::Slider, {});
  setTitle("Destination Inspector");
  show(ParamId::WtX);
}

InspectorPanel::~InspectorPanel() = default;
bool InspectorPanel::pinned() const { return impl_->pin.getToggleState(); }

void InspectorPanel::show(ParamId id) {
  auto& m = *impl_;
  if (pinned() && m.alias) return;  // contexte épinglé : la sélection ne le remplace pas
  if (id == id_ && m.alias) return;
  id_ = id;
  ctx_.inspected = id;
  cancelTensorEdit();
  if (m.alias) m.alias->setVisible(false);
  auto& slot = m.aliases[idx(id)];
  if (!slot) {
    slot = isTensorParam(id) ? makeTensorControl(ctx_, id, true) : makeControl(ctx_, id, Density::S);
    addChildComponent(*slot);
  }
  m.alias = slot.get();
  m.alias->setVisible(true);
  m.lock.setEnabled(!isTensorParam(id));
  m.lock.setToggleState(!isTensorParam(id) && ctx_.random.locks.count(id) > 0, juce::dontSendNotification);
  const bool mod = paramModulatable(id);
  for (auto* c : std::initializer_list<juce::Component*>{&m.src, &m.rate, &m.depth, &m.add}) c->setEnabled(mod);
  m.learn.setEnabled(!isTensorParam(id) && MidiLearnMap::learnableParam(idx(id)));
  m.entry.setEnabled(dynamic_cast<ContinuousControl*>(m.alias) != nullptr);
  refresh();
  resized();
}

void InspectorPanel::cancelTensorEdit() {
  if (auto* alias = impl_->alias) cancelTensorGesture(*alias);
}
void InspectorPanel::setTensorPlay(const juce::String& value) {
  impl_->tensorPlay = ctx_.proc.tensorEnabled() ? value : juce::String{};
  if (id_ == ParamId::TensorPattern) refresh();
}

void InspectorPanel::refresh() {
  auto& m = *impl_;
  const auto& s = paramSpec(id_);
  m.title.setText(s.name, juce::dontSendNotification);
  const float base = ctx_.proc.parameters().base(idx(id_));
  juce::String t, t2;  // t : rangs 2 à 4 (sous la commande) ; t2 : rangs 6 à 8 (en bas), STABLE ID en dernier (WS-I01)
  // champs validés (inspector.stableid, inspector.range : RANGE · UNIT · DEFAULT, un champ par ligne ; B2-04) ; « path » :
  // complément M-1 ; NAM-11 : le domaine (pos, lin, bip) reste lisible dans le champ UNIT de l'Inspector
  juce::StringArray rud;
  rud.addTokens(nomenclatureText("inspector.range", nomen::kField, juce::String::fromUTF8("plage … / défaut …")), juce::String::fromUTF8("·"), "");
  rud.trim();
  const juce::String fRange = rud.size() == 3 ? rud[0] : juce::String("RANGE"), fUnit = rud.size() == 3 ? rud[1] : juce::String("UNIT"),
                     fDefault = rud.size() == 3 ? rud[2] : juce::String("DEFAULT");
  t << nomenclatureText("inspector.base", nomen::kField, "Base").paddedRight(' ', 11) << fmtV(id_, base);
  auto& tel = ctx_.proc.telemetry();
  // R2-S (étape 7, décision du propriétaire du 2026-12-05, 12 h 15, « Oui (Recommandé) ») : « NOW … (what the engine
  // plays) » au lieu de « EFFECTIVE … (engine, decimated sample) » ; cadences, chemin et StableID retirés de l'Inspector
  const juce::String effKey("NOW");
  if (id_ == ParamId::TensorPattern)
    t << "\n" << effKey.paddedRight(' ', 11)
      << (!ctx_.proc.tensorEnabled() ? juce::String::fromUTF8("—")
                                    : m.tensorPlay.isEmpty() ? juce::String(kTelNoData) : m.tensorPlay);
  else if (!ctx_.watch.published())  // B2-06 : aucun bloc publié, l'état « non modulé » serait une déduction sans donnée
    t << "\n" << effKey.paddedRight(' ', 11) << kTelNoData << " (" << kTelNoBlock << ")";
  else if (tel.modulated[static_cast<size_t>(idx(id_))].load())
    t << "\n" << effKey.paddedRight(' ', 11) << fmtV(id_, tel.effective[static_cast<size_t>(idx(id_))].load())
      << "  (what the engine plays)";
  else
    t << "\n" << effKey.paddedRight(' ', 11) << "= "
      << nomenclatureText("inspector.base", nomen::kField, "Base") << " (not modulated)";  // M-1 (MainEditor.cpp 129)
  if (id_ == ParamId::OutGain) {
    // R2-I (INC-10) : même crête tenue que la barre du haut
    if (ctx_.watch.live()) t << juce::String::fromUTF8("\nmeasure    peak hold ") << displayDbfs(ctx_.peakHold.value()) << " dBFS (output)";
    else t << juce::String::fromUTF8("\nmeasure    peak ") << kTelNoData << " (" << availReason(ctx_.watch.state()) << ")";
  }
  t << "\n" << fRange.paddedRight(' ', 11) << fmtV(id_, s.minValue) << " .. " << fmtV(id_, s.maxValue) << "\n" << fUnit.paddedRight(' ', 11)
    << (s.unit[0] ? juce::String(s.unit) : juce::String("-")) << "\n" << fDefault.paddedRight(' ', 11) << fmtV(id_, s.defaultValue);
  // rang 6 : automation et MIDI
  t2 << "automation " << (s.automatable ? "yes" : juce::String::fromUTF8("no (structural)"));
  if (isAutonomyArm(id_)) t2 << juce::String::fromUTF8("\nAUTONOMOUS ARMING: never modulatable; switching ARM from OFF to ON in the editor authorizes all armed modules and Drone");
  const auto ml = ctx_.proc.midiLearn();
  for (int cc = 0; cc < 128; ++cc)
    if (ml.ccToParam[static_cast<size_t>(cc)] == idx(id_)) t2 << "\nMIDI       CC" << cc;
  if (ctx_.proc.midiLearnTarget() == idx(id_)) t2 << juce::String::fromUTF8("\nMIDI       waiting for a CC…");
  m.tech.setText(t2, juce::dontSendNotification);
  // bande basse : rangs 6 à 8 repliés, donnés par l'infobulle et la description accessible du nom (E-02c)
  m.title.setTooltip(band_ ? t2 : juce::String());
  m.title.setDescription(band_ ? t2 : juce::String());
  {
    const int il = juce::StringArray::fromLines(t).size(), tl = juce::StringArray::fromLines(t2).size();
    if (il != m.infoLines || tl != m.techLines) {
      m.infoLines = il;
      m.techLines = tl;
      resized();
    }
  }
  m.info.setText(t, juce::dontSendNotification);
  // modulations globales de cette destination (retrait par route)
  const auto mm = ctx_.proc.currentMod();
  const auto st = modRouteStatus(mm);
  juce::String txt;
  juce::StringArray lines;  // bande basse : une ligne par lien
  std::vector<std::uint32_t> ids;
  for (size_t k = 0; k < mm.routes.size(); ++k) {
    const auto& r = mm.routes[k];
    if (r.dest != id_) continue;
    ids.push_back(r.id);
    txt << "#" << static_cast<int>(r.id) << " " << modSourceLabel(r.source) << "  " << juce::String(r.depth, 3) << "  " << modCurveName(r.curve) << (r.rate == ModRate::Audio ? "  audio" : "  control");
    if (r.via != ModSource::None) txt << "  via " << modSourceLabel(r.via);
    lines.add(txt.fromLastOccurrenceOf("#", true, false).upToFirstOccurrenceOf("\n", false, false) + juce::String::fromUTF8("  ·  ") + engineText(modInactiveText(st[k])));
    txt << "\n   " << engineText(modInactiveText(st[k])) << "\n";
  }
  if (!paramModulatable(id_)) txt = juce::String::fromUTF8("Structural / discrete parameter: never a continuous destination (C25).");
  else if (ids.empty()) txt = nomenclatureText("inspector.mods", nomen::kField, juce::String::fromUTF8("Aucune modulation globale."));
  m.mods.setText(txt, juce::dontSendNotification);
  if (lines != m.modLines) {
    m.modLines = lines;
    while (m.modRows.size() < static_cast<size_t>(lines.size())) {
      auto l = std::make_unique<juce::Label>();
      l->setFont(numFont(10.5f));
      l->setColour(juce::Label::textColourId, tok::text);
      l->setMinimumHorizontalScale(1.0f);
      addChildComponent(*l);
      m.modRows.push_back(std::move(l));
    }
    for (size_t k = 0; k < m.modRows.size(); ++k) {
      m.modRows[k]->setText(k < static_cast<size_t>(lines.size()) ? lines[static_cast<int>(k)] : juce::String(), juce::dontSendNotification);
      m.modRows[k]->setTooltip(m.modRows[k]->getText());
    }
  }
  if (ids != m.removeIds) {
    m.removeIds = ids;
    m.removes.clear();
    for (auto rid : ids) {
      auto b = std::make_unique<ActionCell>(juce::String::fromUTF8("REMOVE #") + juce::String(static_cast<int>(rid)), tok::alert);
      b->onClick = [this, rid] { ctx_.proc.modRemove(rid); };
      help::tag(*b, "ui.insp.remove", help::Gest::Action, help::textCaption());  // R2-S (phase S-4)
      addAndMakeVisible(*b);
      m.removes.push_back(std::move(b));
    }
    resized();
    if (band_ && onHeightChanged) onHeightChanged();
  }
}

void InspectorPanel::setBand(bool band) {
  if (band_ == band) return;
  band_ = band;
  refresh();  // l'infobulle du nom porte le bloc technique en bande
  resized();
  repaint();
}

int InspectorPanel::bandHeight() const { return kBandH + std::min(static_cast<int>(impl_->removes.size()), 4) * kBandRowH; }

void InspectorPanel::resized() {
  auto& m = *impl_;
  auto r = getLocalBounds().reduced(tok::pad);
  for (auto& l : m.modRows) l->setVisible(false);
  if (band_) {  // E-02c : bande basse — nom, PIN, LOCK | commande | BASE … DEFAULT | actions | modulation ; rangées des liens dessous
    auto all = getLocalBounds().reduced(tok::pad, 4);
    r = all.removeFromTop(kBandH - 8);
    auto c1 = r.removeFromLeft(130);
    m.title.setBounds(c1.removeFromTop(24));
    c1.removeFromTop(2);
    m.pin.setBounds(c1.removeFromTop(28).reduced(1));
    m.lock.setBounds(c1.removeFromTop(28).reduced(1));
    r.removeFromLeft(tok::gap);
    if (m.alias) {
      auto cell = isTensorParam(id_) ? juce::Rectangle<int>(0, 0, 152, 74) : preferredCell(id_, Density::S);
      const int w = std::min(std::max(cell.getWidth(), 96), 180);
      m.alias->setBounds(r.removeFromLeft(w).withSizeKeepingCentre(w, std::min(cell.getHeight(), r.getHeight())));
    }
    r.removeFromLeft(tok::gap);
    m.info.setBounds(r.removeFromLeft(280));
    r.removeFromLeft(tok::gap);
    auto c4 = r.removeFromLeft(104);
    m.reset.setBounds(c4.removeFromTop(29).reduced(1));
    m.entry.setBounds(c4.removeFromTop(29).reduced(1));
    m.learn.setBounds(c4.removeFromTop(29).reduced(1));
    r.removeFromLeft(tok::gap);
    auto c5 = r.removeFromLeft(std::min(r.getWidth(), 300));
    m.src.setBounds(c5.removeFromTop(28).reduced(0, 2));
    auto r2 = c5.removeFromTop(28);
    m.rate.setBounds(r2.removeFromLeft(90).reduced(0, 2));
    m.depth.setBounds(r2.reduced(4, 2));
    m.add.setBounds(c5.removeFromTop(30).reduced(0, 2));
    r.removeFromLeft(tok::gap);
    m.mods.setBounds(r);
    m.mods.setVisible(m.removes.empty() && r.getWidth() >= 110);  // « NO MODULATION » s'il y a la place ; sinon l'absence de rangée le dit
    m.tech.setVisible(false);
    for (size_t k = 0; k < m.removes.size(); ++k) {
      const bool show = k < 4;
      m.removes[k]->setVisible(show);
      if (k < m.modRows.size()) m.modRows[k]->setVisible(show);
      if (!show) continue;
      auto row = all.removeFromTop(kBandRowH);
      m.removes[k]->setBounds(row.removeFromRight(130).reduced(0, 1));
      row.removeFromRight(tok::gap);
      if (k < m.modRows.size()) m.modRows[k]->setBounds(row);
    }
    return;
  }
  m.mods.setVisible(true);
  m.tech.setVisible(true);
  m.title.setBounds(r.removeFromTop(24));
  auto row = r.removeFromTop(30);
  m.pin.setBounds(row.removeFromLeft(row.getWidth() / 2).reduced(1));
  m.lock.setBounds(row.reduced(1));
  r.removeFromTop(4);
  if (m.alias) {
    auto cell = isTensorParam(id_) ? juce::Rectangle<int>(0, 0, 152, 74) : preferredCell(id_, Density::S);
    m.alias->setBounds(r.removeFromTop(cell.getHeight()).withSizeKeepingCentre(std::min(r.getWidth(), std::max(cell.getWidth(), 120)), cell.getHeight()));
  }
  auto row2 = r.removeFromTop(30);
  const int w3 = row2.getWidth() / 3;
  m.reset.setBounds(row2.removeFromLeft(w3 + 4).reduced(1));  // E-04 : DEFAULT est le libellé le plus long (rendu R1)
  m.entry.setBounds(row2.removeFromLeft(w3 - 2).reduced(1));
  m.learn.setBounds(row2.reduced(1));
  r.removeFromTop(4);
  m.info.setBounds(r.removeFromTop(m.infoLines * 14 + 6));
  m.tech.setBounds(r.removeFromBottom(m.techLines * 14 + 6));  // rangs 6 à 8, en bas
  m.src.setBounds(r.removeFromTop(28).reduced(0, 2));
  auto r2 = r.removeFromTop(28);
  m.rate.setBounds(r2.removeFromLeft(90).reduced(0, 2));
  m.depth.setBounds(r2.reduced(4, 2));
  m.add.setBounds(r.removeFromTop(30).reduced(0, 2));
  r.removeFromTop(4);
  auto rem = r.removeFromBottom(std::min(static_cast<int>(m.removes.size()), 4) * 28);
  for (size_t k = 0; k < m.removes.size(); ++k) {
    if (k < 4) m.removes[k]->setBounds(rem.removeFromTop(28).reduced(0, 2));
    m.removes[k]->setVisible(k < 4);
  }
  m.mods.setBounds(r);
}

void InspectorPanel::paint(juce::Graphics& g) {
  g.setColour(day::active(*this) ? day::ceramic : tok::panel);
  g.fillRect(getLocalBounds());
  if (band_) {  // E-02c : bande basse, filet en haut
    g.setColour(tok::mod.withAlpha(0.6f));
    g.fillRect(0, 0, getWidth(), 2);
    g.setColour(tok::panelEdge);
    g.drawHorizontalLine(2, 0.0f, static_cast<float>(getWidth()));
    return;
  }
  g.setColour(tok::mod.withAlpha(0.6f));
  g.fillRect(0, 0, 2, getHeight());
  g.setColour(tok::panelEdge);
  g.drawVerticalLine(2, 0.0f, static_cast<float>(getHeight()));
}

// ================================================================ éditeur principal
namespace {
// R2-O (O-1c) : calque de dépôt, au-dessus de tout, transparent aux clics : pendant le glisser d'une source, marque chaque
// bouton modulable visible (cadre de la couleur de la source ; plein sous la souris) et le réglage non modulable survolé
// (voile gris et « not modulatable »)
class ModDropOverlay : public juce::Component {
 public:
  explicit ModDropOverlay(MainEditor& e) : ed_(e) { setInterceptsMouseClicks(false, false); }
  void paint(juce::Graphics& g) override {
    const auto src = ed_.modDragActive();
    if (src == ModSource::None) return;
    const auto col = modSourceColour(src);
    const auto* over = ed_.modDropOver();
    for (const auto& r : ed_.modDropMarks()) {
      const auto f = r.toFloat().expanded(3.0f);
      const bool hot = over != nullptr && ed_.getLocalArea(&const_cast<BoundControl*>(over)->asComponent(), const_cast<BoundControl*>(over)->asComponent().getLocalBounds()) == r;
      g.setColour(col.withAlpha(hot ? 0.24f : 0.10f));
      g.fillRoundedRectangle(f, 5.0f);
      g.setColour(col.withAlpha(hot ? 1.0f : 0.7f));
      g.drawRoundedRectangle(f, 5.0f, hot ? 1.6f : 1.0f);
    }
    if (auto* no = ed_.modDropRefused()) {
      const auto r = ed_.getLocalArea(&no->asComponent(), no->asComponent().getLocalBounds()).toFloat().expanded(3.0f);
      g.setColour(tok::textMute.withAlpha(0.55f));
      g.fillRoundedRectangle(r, 5.0f);
      g.setColour(tok::text);
      g.setFont(uiFont(tok::fontMicro + 0.5f, true));
      g.drawText("not modulatable", r.withY(r.getBottom() + 2.0f).withHeight(14.0f).expanded(30.0f, 0.0f), juce::Justification::centred, false);
    }
  }

 private:
  MainEditor& ed_;
};
}  // namespace

MainEditor::MainEditor(SubdestrucktProcessor& p)
    : juce::AudioProcessorEditor(p), proc_(p), ctx_{p, nullptr, RandomOptions{}, {}, {}, {}, {}, ParamId::WtX, {}}, drone_(ctx_, nomenclatureText("bar.drone", nomen::kOut, "Drone"), tok::warn) {
  setLookAndFeel(&look_);
  day::enable(*this);
  focusVis_ = std::make_unique<FocusVisibility>(*this);  // R2-O (O-1k, UI-FOCUS-01)
  DisplayPrefs::reload();  // G-03a : préférence REACTIVE / OFF de l'ordinateur relue à chaque ouverture d'éditeur
  help::Prefs::reload();   // R2-P : langue des bulles d'aide de l'ordinateur, relue de même
  ctx_.learnCc.fill(-1);
  // R2-O (O-1h) : modulation à la Serum en service (anneaux, poignées, glisser-déposer, clic droit, compteur), décision du
  // propriétaire du 2026-12-03 (« Oui, pour l'essai de demain (Recommandé) », réponse lue à 16 h 02)
  ctx_.modRings = true;
  ctx_.mod = proc_.currentMod();
  ctx_.tensorMask = proc_.telemetry().tensorBipolarMask.load(std::memory_order_relaxed);
  ++ctx_.modRevision;
  // R2-O (O-2) : page MATRIX (cinquième onglet du SOUND DESIGN) en service, décision du propriétaire du 2026-12-04
  // (« Mettre MATRIX en service (Recommandé) », réponse lue à 15 h 57) ; coût du réseau mesuré ensuite sur son Mac
  ctx_.matrixPage = true;
  // R2-O (O-3) : réseaux modifiables sur place (ENGINEERING › FM et CROSS NETWORK, réseau FM / CROSS de PERFORMANCE et
  // d'ENGINES) et mots simplifiés, décision du propriétaire du 2026-12-04 (« Oui, mettre en service (Recommandé) » et
  // « Oui, tout valider (Recommandé) » pour les textes, réponses lues à 18 h 38)
  ctx_.netEdit = true;
  // R2-P (étape 5) et R2-S (phase S-4) : bulles d'aide en service, décision du propriétaire du 2026-12-05 (« Oui, en service
  // (Recommandé) », réponse lue à 19 h 50, avec la validation des 71 textes d'ENGINEERING et de l'INSPECTOR)
  ctx_.helpBubbles = true;
  // R2-R (étape 6, INC-21) : nouvelle page BANK LAB en service, décision du propriétaire du 2026-12-05 (« Oui, pour
  // l'essai (Recommandé) », réponse lue à 8 h 54 ; textes validés le même jour à 8 h 54)
  // R2-S (étape 7) : nouvelle ENGINEERING en service (décision du 2026-12-05, réponse lue à 15 h 53)
  // Ménage du code (choix du propriétaire du 2026-12-05, réponse lue vers 18 h 00) : l'ancienne page BANK LAB, l'ancienne
  // ENGINEERING et les anciennes lignes de l'Inspector sont retirées du code (aucun interrupteur ne reste)
  ctx_.select = [this](ParamId id) { selectParam(id); };
  ctx_.reveal = [this](ParamId id) {  // R2-I (INC-01) : demande explicite, l'Inspector s'ouvre sur le paramètre
    selectParam(id);
    setInspectorOpen(true);
  };
  ctx_.resetPeakHold = [this] { resetPeakHold(); };
  peak_.onClick = [this] { resetPeakHold(); };  // R2-I (INC-10) : un clic sur la lecture remet le maintien à zéro
  ctx_.requestLearn = [this](ParamId id) { if (!isTensorParam(id)) proc_.setMidiLearnTarget(idx(id)); };
  ctx_.navigate = [this](int s, int t) { showSubTab(s, t); };
  ctx_.startModDrag = [this](ModSource s, juce::Component* from) {  // R2-O (O-1c) : poignée -> glisser de l'éditeur
    dragAsked_ = s;
    if (!isDragAndDropActive()) startDragging(modDragDescription(s), from);
  };
  ctx_.relayout = [this] {  // remise en page sans navigation : chaque espace garde sa position de défilement (WS-S01)
    juce::Point<int> pos[kSpaces];
    for (int i = 0; i < kSpaces; ++i) pos[i] = vps_[i].getViewPosition();
    layoutContent();
    for (int i = 0; i < kSpaces; ++i) vps_[i].setViewPosition(pos[i]);  // ramenée dans les bornes si le contenu a raccourci
  };
  spaces_.setTabs({nomenclatureText("space.performance", nomen::kTitle, "PERFORMANCE"), nomenclatureText("space.sound", nomen::kTitle, "SOUND DESIGN"),
                   nomenclatureText("space.engineering", nomen::kTitle, "ENGINEERING"), nomenclatureText("space.tensor", nomen::kTitle, "TENSOR")});
  spaces_.setSpaceBar();
  spaces_.getProperties().set("dayWorkflow", true);
  spaces_.onChange = [this](int k) { showSpace(k); };
  preset_.setFont(uiFont(tok::fontTitle, true));
  preset_.setColour(juce::Label::textColourId, tok::text);
  preset_.setTooltip(juce::String::fromUTF8("Current preset (* = modified)"));
  status_.setFont(uiFont(10.5f));
  status_.setColour(juce::Label::textColourId, tok::textDim);
  status_.setMinimumHorizontalScale(1.0f);  // jamais comprimé : coupé par des points de suspension, texte entier en infobulle
  peak_.setTitle(juce::String::fromUTF8(labels::fullName("bar.peak", nomen::kOut)));  // nom accessible : nom complet validé
  autoHud_.setTitle("Autonomy state");
  // ‹ et › : le glyphe est l'icône ; sans l'icône d'impulsion, la touche tient le gabarit R1 en 30 px
  prev_.setIcon(ActionCell::Icon::None);
  next_.setIcon(ActionCell::Icon::None);
  prev_.setTitle(juce::String::fromUTF8("Previous preset"));
  next_.setTitle("Next preset");
  prev_.onClick = [this] { stepPreset(-1); };
  next_.onClick = [this] { stepPreset(1); };
  open_.setTooltip(juce::String::fromUTF8("Bibliothèque de presets : recherche, collections, favoris et récents"));
  open_.setComponentID("bar.presets");
  save_.setTooltip(juce::String::fromUTF8("Save a preset (Engineering › Presets / State)"));
  open_.onClick = [this] { setPresetLibraryOpen(!presetLibraryOpen()); };
  save_.onClick = [this] { showSubContext(2, 5, 1); };  // WS-E03 : STATE › PRESETS / STATE, focus sur le champ de nom
  const auto history = [this](bool forward) {
    views_[3]->cancelGestures();
    inspector_->cancelTensorEdit();
    juce::Component::SafePointer<MainEditor> self(this);
    if (forward) proc_.redo();
    else proc_.undo();
    if (self && space_ == 3) views_[3]->refreshState();
  };
  undo_.onClick = [history] { history(false); };
  redo_.onClick = [history] { history(true); };
  panic_.setTooltip(juce::String::fromUTF8("PANIC: All Sound Off, disarms the Drone and revokes the authorization of autonomous states"));
  panic_.onClick = [this] { proc_.requestPanic(); };
  inspectorBtn_.setClickingTogglesState(true);
  inspectorBtn_.setToggleState(false, juce::dontSendNotification);  // R2-I (INC-01) : toujours fermé à l'ouverture
  inspectorBtn_.onClick = [this] { setInspectorOpen(inspectorBtn_.getToggleState()); };
  // bar.quality (validé : QUALITY) : libellé suivi de la valeur (nom de qualité inchangé)
  for (int q = 0; q < 3; ++q) quality_.addItem(nomenclatureText("bar.quality", nomen::kOut, "Quality Normal") + " " + qualityName(static_cast<Quality>(q)), q + 1);
  quality_.setSelectedId(static_cast<int>(proc_.quality()) + 1, juce::dontSendNotification);
  quality_.setTitle("Quality");
  quality_.setTooltip(juce::String::fromUTF8("Quality: instance/project preference (oversampling), distinct from Clean/Raw"));
  quality_.onChange = [this] { proc_.setQuality(static_cast<Quality>(quality_.getSelectedId() - 1)); };
  // bar.zoom (validé : « 100% ») : format appliqué aux quatre crans
  for (int z : {75, 100, 125, 150}) zoom_.addItem(z == 100 ? nomenclatureText("bar.zoom", nomen::kOut, "100 %") : juce::String(z) + "%", z);
  zoom_.setSelectedId(100, juce::dontSendNotification);
  zoom_.setTitle("Zoom");
  zoom_.onChange = [this] { setZoomPercent(zoom_.getSelectedId()); };
  // clic de l'utilisateur : intention explicite (autorisation sans confirmation, TA-07w)
  drone_.onUserToggle = [this](bool on) {
    proc_.setDrone(on);
    if (on) proc_.authorizeAutonomy();
  };
  drone_.setTooltip(juce::String::fromUTF8("Drone: holds the gate. Click = configuration + explicit authorization; Panic disarms"));
  drone_.setComponentID("action:bar.drone");  // identifiant R1 indépendant du texte visible (OD-01, ID-01)
  drone_.setTitle(juce::String::fromUTF8(labels::fullName("bar.drone", nomen::kOut)));  // nom accessible : nom complet validé
  authorize_.setComponentID("action:bar.authorize");
  authorize_.setTooltip(juce::String::fromUTF8("Autonomous states suspended (armings or captures restored by the project, duplication, a preset or Panic): "
                                               "click to authorize their activation in this instance"));
  authorize_.setTitle(juce::String::fromUTF8("Authorize autonomous states"));
  authorize_.onClick = [this] { proc_.authorizeAutonomy(); };
  authorize_.setIcon(ActionCell::Icon::Authorize);  // icône R1 (LAB-A02)
  for (auto* c : std::initializer_list<juce::Component*>{&prev_, &preset_, &next_, &open_, &save_, &undo_, &redo_, &spaces_, &status_, &peak_, &autoHud_, &quality_, &drone_,
                                                         &zoom_, &inspectorBtn_, &panic_})
    bar_.addAndMakeVisible(*c);
  bar_.addChildComponent(authorize_);
  // R2-P (étape 5) : bulles d'aide de la barre du haut (textes validés par le propriétaire le 2026-12-05 à 1 h 08), montrées
  // avec l'interrupteur ctx_.helpBubbles ; les données du moment (action d'UNDO, message, crête, autonomie) en ligne d'état
  {
    using help::Gest;
    using help::Lang;
    help::tag(prev_, "ui.bar.prev", Gest::Action, help::textCaption());
    help::tag(next_, "ui.bar.next", Gest::Action, help::textCaption());
    help::tag(preset_, "ui.bar.preset", Gest::None);
    help::tag(open_, "ui.bar.presets", Gest::Action, help::textCaption());
    help::tag(save_, "ui.bar.save", Gest::Action, help::textCaption());
    // nom de l'action : texte du moteur (français, sans accents) en français, sa traduction en anglais (EC-29 = A)
    const auto change = [](Lang l, const std::string& cause) {
      juce::StringArray a;
      if (!cause.empty()) a.add(help::line("state.change", l, l == Lang::Fr ? juce::String(cause) : engineText(cause)));
      return a;
    };
    help::tag(undo_, "ui.bar.undo", Gest::Action, help::textCaption(), [this, change](Lang l) { return change(l, proc_.undoLabel()); });
    help::tag(redo_, "ui.bar.redo", Gest::Action, help::textCaption(), [this, change](Lang l) { return change(l, proc_.redoLabel()); });
    help::tag(status_, "ui.bar.status", Gest::None, {}, [this](Lang) {  // texte entier du message affiché
      juce::StringArray a;
      if (status_.getText().trim().isNotEmpty()) a.add(status_.getText().trim());
      return a;
    });
    help::tag(peak_, "ui.bar.peak", Gest::Peak, nomenclatureText("bar.peak", nomen::kOut, "OUT"), [this](Lang l) {
      juce::StringArray a;
      if (!ctx_.watch.live()) a.add(help::line(ctx_.watch.state() == TelAvail::NotPublished ? "state.peak_no_block" : "state.peak_stopped", l));
      if (const auto elp = static_cast<int>(proc_.telemetry().elpHits.load()); elp > 0) a.add(help::line("state.elp", l, juce::String(elp)));
      return a;
    });
    help::tag(autoHud_, "ui.bar.autonomy", Gest::None, "AUTONOMY", [this](Lang l) {
      juce::StringArray a;
      if (autoFull_.isNotEmpty()) a.add(help::line("state.autonomy", l, autoFull_));
      return a;
    });
    help::tag(authorize_, "ui.bar.authorize", Gest::Action, help::textCaption());
    help::tag(quality_, "ui.bar.quality", Gest::List, nomenclatureText("bar.quality", nomen::kOut, "Quality Normal"));
    help::tag(zoom_, "ui.bar.zoom", Gest::List, help::textCaption());
    help::tag(drone_, "ui.bar.drone", Gest::Switch, nomenclatureText("bar.drone", nomen::kOut, "Drone"));
    help::tag(inspectorBtn_, "ui.bar.inspector", Gest::Switch, help::textCaption());
    help::tag(panic_, "ui.bar.panic", Gest::Action, help::textCaption());
    spaces_.setHelpRefs({"ui.bar.tab.performance", "ui.bar.tab.sound", "ui.bar.tab.engineering", "ui.bar.tab.tensor"});
  }
  // C-04 (GC-01) : les cellules, les onglets et les afficheurs de la barre gardent leur rendu en image tant qu'ils ne
  // changent pas (matière R1 : dégradés, biseaux, monture) ; la barre est présente dans chaque rendu de l'éditeur
  for (auto* c : std::initializer_list<juce::Component*>{&prev_, &next_, &open_, &save_, &undo_, &redo_, &spaces_, &peak_, &autoHud_, &drone_, &inspectorBtn_, &panic_, &authorize_})
    c->setBufferedToImage(true);
  addAndMakeVisible(bar_);
  views_[0] = makePerformanceView2(ctx_);  // R2-K (K-7) : nouvelle PERFORMANCE en service (maquette n° 8, décisions du 2026-12-02)
  views_[1] = makeSoundDesignView2(ctx_);  // R2-M (M-6) : nouveau SOUND DESIGN en service ; l'ancien reste compilé (useSoundDesignV1)
  views_[2] = makeEngineeringView(ctx_);
  views_[3] = makeTensorView(ctx_);
  inspector_ = std::make_unique<InspectorPanel>(ctx_);
  inspector_->onHeightChanged = [this] { resized(); };
  for (int k = 0; k < kSpaces; ++k) {
    vps_[k].setScrollBarsShown(true, k != 3);
    vps_[k].setScrollBarThickness(10);
    vps_[k].setViewedComponent(views_[k].get(), false);
    content_.addChildComponent(vps_[k]);
  }
  addAndMakeVisible(content_);
  addAndMakeVisible(*inspector_);
  juce::Component::SafePointer<MainEditor> safe(this);
  proc_.setStateListener([safe] {
    // Une commande ou un alias peut être suivi d'un tick avant le rappel
    // différé. Réconcilier la révision avant d'afficher NOW dans ce cas.
    if (juce::MessageManager::existsAndIsCurrentThread() && safe) safe->tensorRefresh_ = true;
    juce::MessageManager::callAsync([safe] {
      if (auto* e = safe.getComponent()) {
        e->tensorRefresh_ = false;
        for (auto& v : e->views_)
          if (v != e->views_[3] || (e->space_ == 3 && !e->hidden_ && !e->presetLibraryOpen())) v->refreshState();
        e->refreshControlAvailability();
      }
    });
  });
  setResizable(true, true);
  setResizeLimits(1440, 900, 2560, 1600);  // U1 A2, minimum validé le 18 décembre
  setSize(1440, 900);
  showSpace(0);
  refreshControlAvailability();
  startTimerHz(tok::refreshHz);
}

MainEditor::~MainEditor() {
  // R2-F (F-00, ROB-ASYNC) : JUCE ne ferme pas un menu dont la cible est détruite (cible tenue par une référence faible :
  // la comparaison de PopupMenu::windowIsStillValid reste vraie). Sans cela, un éditeur fermé par l'hôte pendant qu'un
  // menu est ouvert laissait le menu flottant à l'écran (sans danger : rappels gardés par SafePointer). Un seul pointeur,
  // un menu modal : un menu ouvert à cet instant appartient à cet éditeur.
  juce::PopupMenu::dismissAllActiveMenus();
  stopTimer();
  views_[3]->cancelGestures();
  inspector_->cancelTensorEdit();
  proc_.setStateListener(nullptr);
  for (auto& v : vps_) v.setViewedComponent(nullptr, false);
  setLookAndFeel(nullptr);
}

void MainEditor::selectParam(ParamId id) {
  if (inspector_) inspector_->show(id);
}

bool MainEditor::presetLibraryOpen() const {
  return presetLibrary_ != nullptr && presetLibrary_->isVisible();
}

void MainEditor::stepPreset(int direction) {
  const auto list = proc_.presets();
  if (list.empty()) return;
  const auto current = proc_.currentPresetIdentity();
  const auto found = std::find_if(list.begin(), list.end(), [&](const PresetInfo& p) { return presetIdentity(p) == current; });
  const int count = static_cast<int>(list.size());
  const int index = found == list.end() ? (direction < 0 ? 0 : -1) : static_cast<int>(std::distance(list.begin(), found));
  const int next = (index + (direction < 0 ? -1 : 1) + count) % count;
  proc_.loadPreset(list[static_cast<size_t>(next)]);
}

void MainEditor::setPresetLibraryOpen(bool open) {
  if (open == presetLibraryOpen()) return;
  if (open) {
    for (auto& view : views_) if (view) view->cancelGestures();
    static_cast<TensorView&>(*views_[3]).invalidateLive();
    inspector_->cancelTensorEdit();
    if (!presetLibrary_) {
      presetLibrary_ = std::make_unique<PresetLibraryPanel>(proc_);
      juce::Component::SafePointer<MainEditor> safe(this);
      presetLibrary_->onClose = [safe] { if (safe) safe->setPresetLibraryOpen(false); };
      addChildComponent(*presetLibrary_);
    }
    presetLibrary_->refreshLibrary();
    presetLibrary_->setVisible(true);
    presetLibrary_->toFront(false);
  } else {
    presetLibrary_->setVisible(false);
    views_[space_]->refreshState();
  }
  open_.setToggleState(open, juce::dontSendNotification);
  open_.getProperties().set("daySelectedAction", open);
  open_.repaint();
  layoutContent();
  if (open) presetLibrary_->focusSearch();
  else {
    timerCallback();
    if (open_.isShowing()) open_.grabKeyboardFocus();
  }
}

juce::Component* MainEditor::currentView() { return views_[space_].get(); }
void MainEditor::usePerformanceV2() {
  if (views_[0] != nullptr) views_[0]->cancelGestures();
  vps_[0].setViewedComponent(nullptr, false);
  views_[0] = makePerformanceView2(ctx_);
  vps_[0].setViewedComponent(views_[0].get(), false);
  refreshLayout();
}
void MainEditor::useSoundDesignV2() {
  if (views_[1] != nullptr) views_[1]->cancelGestures();
  vps_[1].setViewedComponent(nullptr, false);
  views_[1] = makeSoundDesignView2(ctx_);
  vps_[1].setViewedComponent(views_[1].get(), false);
  refreshLayout();
}
void MainEditor::useSoundDesignV1() {
  if (views_[1] != nullptr) views_[1]->cancelGestures();
  vps_[1].setViewedComponent(nullptr, false);
  views_[1] = makeSoundDesignView(ctx_);
  vps_[1].setViewedComponent(views_[1].get(), false);
  refreshLayout();
}
int MainEditor::numTabs(int s) const { return views_[juce::jlimit(0, kSpaces - 1, s)]->numTabs(); }
int MainEditor::numSubContexts(int s, int t) const { return views_[juce::jlimit(0, kSpaces - 1, s)]->numSubContexts(t); }
juce::String MainEditor::contextName(int s, int t, int sub) const {
  auto& v = *views_[juce::jlimit(0, kSpaces - 1, s)];
  juce::String n = (s == 0 ? "PERFORMANCE" : s == 1 ? "SOUND DESIGN" : s == 3 ? "TENSOR" : "ENGINEERING");
  n << " / " << v.tabName(t);
  const auto sc = v.subContextName(t, sub);
  if (sc.isNotEmpty()) n << " / " << sc;
  return n;
}

void MainEditor::showSpace(int k) {
  if (presetLibraryOpen()) setPresetLibraryOpen(false);
  const int next = juce::jlimit(0, kSpaces - 1, k);
  if (next != space_ && views_[space_] != nullptr) {
    views_[space_]->cancelGestures();  // CORE-11 : masquage = geste refermé
    if (space_ == 3) static_cast<TensorView&>(*views_[3]).invalidateLive();
    // C-07 (GC-01, mémoire) : les afficheurs de l'espace masqué rendent leur monture gardée en image
    std::function<void(juce::Component&)> release = [&release](juce::Component& c) {
      if (auto* o = dynamic_cast<sbd::r2::HudMountOwner*>(&c)) o->releaseMountCache();
      for (auto* ch : c.getChildren()) release(*ch);
    };
    release(*views_[space_]);
  }
  space_ = next;
  day::enable(bar_);
  preset_.setColour(juce::Label::textColourId, day::graphite);
  // Remise en ordre, phase 3 (MOUNT-REL) : avec le bandeau compacté (0fb430d, à partir de 1280 px), la police du nom du
  // préréglage est celle que pose la disposition de la barre ; un changement d'espace ne la remplace plus par une police
  // plus petite (l'écran changeait selon le chemin suivi). En dessous de 1280 px, rien ne change.
  if (!(day::active(*this) && getWidth() >= 1280)) preset_.setFont(day::painter().font(12.5f));
  status_.setColour(juce::Label::textColourId, day::graphite);
  for (auto* box : {&quality_, &zoom_}) box->setColour(juce::ComboBox::textColourId, day::graphite);
  for (auto* child : bar_.getChildren()) child->repaint();
  repaint();
  spaces_.setCurrent(space_);
  for (int i = 0; i < kSpaces; ++i) vps_[i].setVisible(i == space_);
  views_[space_]->refreshState();
  layoutContent();
}

void MainEditor::showSubTab(int s, int tab) {
  showSpace(s);
  views_[space_]->showTab(juce::jlimit(0, views_[space_]->numTabs() - 1, tab));
  layoutContent();
}

void MainEditor::showSubContext(int s, int tab, int sub) {
  showSubTab(s, tab);
  views_[space_]->showSubContext(tab, sub);
  layoutContent();
}

void MainEditor::refreshLayout() {
  views_[space_]->refreshState();
  layoutContent();
  timerCallback();
}

bool MainEditor::isVisibleInEditor(const juce::Component* c) const { return visibleIn(c, this); }

std::vector<BoundControl*> MainEditor::visibleControls() {
  std::vector<BoundControl*> v;
  for (auto* b : ctx_.registry)
    if (visibleIn(&b->asComponent(), this) && !b->asComponent().getBounds().isEmpty()) v.push_back(b);
  return v;
}

void MainEditor::setZoomPercent(int pct) {
  zoomF_ = juce::jlimit(75, 150, pct) / 100.0f;
  zoom_.setSelectedId(juce::jlimit(75, 150, pct), juce::dontSendNotification);
  layoutContent();
}

bool MainEditor::inspectorBand() const {
  const float logical = static_cast<float>(getWidth() - tok::inspectorW) / zoomF_;
  // PERFORMANCE (exception décidée par le propriétaire le 2026-11-30) : ancré tant que la vue garde sa largeur minimale
  // sans défilement (disposition COMPACT, 814 px logiques) ; les deux autres espaces : règle commune
  if (space_ == 0) return logical < static_cast<float>(kPerfThresholdsMirror.compactW);
  return !(logical >= 1080.0f && getWidth() >= 4 * tok::inspectorW);
}

void MainEditor::setInspectorOpen(bool open) {
  if (presetLibraryOpen()) setPresetLibraryOpen(false);
  if (!open) inspector_->cancelTensorEdit();
  inspectorOpen_ = open;
  inspectorBtn_.setToggleState(open, juce::dontSendNotification);
  resized();
}

void MainEditor::paint(juce::Graphics& g) {
  if (day::active(*this)) {
    g.setGradientFill({juce::Colour(0xffd9dfe3),0,0,juce::Colour(0xffcbd3d9),0,static_cast<float>(getHeight()),false});
    g.fillRect(getLocalBounds());
    if (getWidth() >= 1280) {
      g.setGradientFill({juce::Colour(0xfff0f2f3),0,0,juce::Colour(0xffd9dfe3),0,static_cast<float>(barH_),false});
      g.fillRect(0,0,getWidth(),barH_);
      g.setColour(day::graphite.withAlpha(0.18f));
      g.drawHorizontalLine(43,0,static_cast<float>(getWidth()));
      g.setColour(juce::Colours::white.withAlpha(0.75f));
      g.drawHorizontalLine(44,0,static_cast<float>(getWidth()));
    }
    g.setColour(day::graphite.withAlpha(0.22f));
    g.drawHorizontalLine(barH_-1,0,static_cast<float>(getWidth()));
    day::painter().value(g,preset_.getBounds().toFloat().reduced(0,3),{});
    if (!brandBox_.isEmpty()) {
      const bool large = brandBox_.getWidth() >= 220;
      const int insetY = brandBox_.getHeight() <= 18 ? 1 : (large ? 3 : 6);
      auto b = brandBox_.reduced(large ? 8 : 4, insetY).toFloat();
      if (large) {
        // The name is a primary landmark in the approved workflow mockups.
        // Render it as typography, not as a scaled bitmap of the mockup.
        g.setColour(day::graphite);
        g.setFont(day::painter().font(24.0f,day::Face::title,0.0f).boldened());
        g.drawFittedText("SUBDESTRUCKT", b.toNearestInt(), juce::Justification::centredLeft, 1, 0.9f);
      } else if (brandBox_.getWidth() < 182) {
        day::painter().text(g,b,"SUBDESTRUCKT",12,day::graphite,day::Face::title,juce::Justification::centred,0.f);
      } else {
        day::painter().text(g,b.removeFromTop(17),"SUBDESTRUCKT",13,day::graphite,day::Face::title,juce::Justification::centredLeft,0.08f);
        day::painter().text(g,b.removeFromTop(12),"SYMBIOTIC HYBRID SYNTHESIZER",8.5f,day::graphite,day::Face::label,juce::Justification::centredLeft);
      }
    }
    return;
  }
  g.fillAll(tok::chassis);
  // barre : titane noir usiné, filet inférieur
  g.setColour(tok::carbon);
  g.fillRect(0, 0, getWidth(), barH_);
  g.setColour(tok::panelEdge);
  g.drawHorizontalLine(barH_ - 1, 0.0f, static_cast<float>(getWidth()));
  g.setColour(tok::cross.withAlpha(0.55f));
  g.fillRect(0, barH_ - 1, 120, 1);
  if (!brandBox_.isEmpty()) {  // marque (maquette PT-06) : nom et signature, seulement si la rangée 1 a la place
    auto b = brandBox_.reduced(4, 6);
    g.setColour(tok::cross.brighter(0.35f));
    g.setFont(uiFont(13.0f, true));
    g.drawText("SUBDESTRUCKT", b.removeFromTop(17), juce::Justification::centredLeft, false);
    g.setColour(tok::textDim);
    g.setFont(uiFont(8.5f));
    g.drawText("SYMBIOTIC HYBRID SYNTHESIZER", b.removeFromTop(12), juce::Justification::centredLeft, false);
  }
}

void MainEditor::layoutBar() {
  if (day::active(*this) && getWidth() >= 1280) {
    // Keep the 44 px PEAK row readable, while returning vertical space to the
    // default 1440 x 900 editor. Navigation and utility controls share row two.
    barH_ = 76;
    bar_.setBounds(0, 0, getWidth(), barH_);
    constexpr int pad = 10, gap = 6;
    juce::Rectangle<int> top(pad, 0, getWidth() - 2 * pad, 44);
    juce::Rectangle<int> bottom(pad, 44, getWidth() - 2 * pad, 32);
    const auto key = [](juce::Rectangle<int> r) { return r.withSizeKeepingCentre(r.getWidth(), std::min(34, r.getHeight() - 2)); };
    panic_.setBounds(key(top.removeFromRight(100)));
    top.removeFromRight(gap);
    peak_.setBounds(top.removeFromRight(230));
    top.removeFromRight(10);
    brandBox_ = top.removeFromLeft(228);
    top.removeFromLeft(6);
    prev_.setBounds(key(top.removeFromLeft(28)));
    preset_.setBounds(key(top.removeFromLeft(getWidth() >= 1400 ? 202 : 164)));
    preset_.setFont(day::painter().font(15.0f, day::Face::label).boldened());
    next_.setBounds(key(top.removeFromLeft(28)));
    top.removeFromLeft(gap);
    for (auto* button : {&open_, &save_, &undo_, &redo_}) {
      button->setBounds(key(top.removeFromLeft(button == &open_ ? 88 : 78)));
      top.removeFromLeft(gap);
    }
    status_.setBounds(key(top).reduced(4, 0));
    status_.setVisible(top.getWidth() >= 80);

    inspectorBtn_.setBounds(key(bottom.removeFromRight(136)));
    bottom.removeFromRight(gap);
    zoom_.setBounds(key(bottom.removeFromRight(80)));
    bottom.removeFromRight(gap);
    if (authorize_.isVisible()) {
      authorize_.setBounds(key(bottom.removeFromRight(106)));
      bottom.removeFromRight(gap);
    }
    drone_.setBounds(key(bottom.removeFromRight(120)));
    bottom.removeFromRight(gap);
    quality_.setBounds(key(bottom.removeFromRight(144)));
    bottom.removeFromRight(10);
    const int fullWidth = std::max(236, HudDisplay::rowWidth("AUTONOMY", autoFull_));
    const int shortWidth = std::max(184, HudDisplay::rowWidth("AUTONOMY", autoShort_));
    autoFullShown_ = bottom.getWidth() >= fullWidth + std::max(432, spaces_.preferredWidth()) + gap;
    const int hudWidth = autoFullShown_ ? fullWidth : shortWidth;
    autoHud_.setVisible(true);
    autoHud_.setBounds(bottom.removeFromRight(hudWidth).withSizeKeepingCentre(hudWidth, 32));
    bottom.removeFromRight(gap);
    spaces_.setBounds(bottom);
    refreshAutonomyDisplay();
    std::vector<juce::Component*> order;
    for (auto* c : bar_.getChildren()) if (c->isVisible()) order.push_back(c);
    std::stable_sort(order.begin(), order.end(), [](const juce::Component* a, const juce::Component* b) {
      const bool firstA = a->getY() < 44, firstB = b->getY() < 44;
      return firstA != firstB ? firstA : a->getX() < b->getX();
    });
    int focus = 1;
    for (auto* c : order) c->setExplicitFocusOrder(focus++);
    repaint(0, 0, getWidth(), barH_);
    return;
  }
  preset_.setFont(uiFont(tok::fontTitle, true));
  // R2-C (C-04, décision du propriétaire du 2026-11-29) : deux rangées à toutes les largeurs, comme la maquette PT-06.
  //   rangée 1 (44 px) : [marque] ‹ préréglage › PRESETS SAVE… UNDO REDO, message d'état, [zoom], crête PEAK, PANIC
  //   rangée 2 (31 px) : espaces, état d'autonomie, QUALITY, DRONE, [AUTHORIZE], zoom, INSPECTOR
  // Chaque cellule a la largeur de son gabarit R1 ; la crête garde 44 px de haut (EC-25).
  barH_ = tok::barRowsH;
  bar_.setBounds(0, 0, getWidth(), barH_);
  const int pad = 6, gap = 4;
  juce::Rectangle<int> row1(pad, 3, getWidth() - 2 * pad, 44), row2(pad, 49, getWidth() - 2 * pad, 31);
  const auto key = [](juce::Rectangle<int> r) { return r.withSizeKeepingCentre(r.getWidth(), 34); };  // touches de la rangée 1 : 34 px, centrées
  const int wPrev = std::max(30, prev_.r1Width()), wNext = std::max(30, next_.r1Width()), wOpen = open_.r1Width(), wSave = save_.r1Width(),
            wUndo = std::max(50, undo_.r1Width()), wRedo = std::max(50, redo_.r1Width());  // WS-P13 : UNDO et REDO >= 50 px
  // DRONE : ses textes d'état (ARMED, ACTIVE) sont plus larges que la zone d'état de 30 px du gabarit (OFF, ON)
  const auto stateFont = sbd::r2::labelFont(9.5f, true);
  const int droneState = static_cast<int>(std::ceil(std::max(sbd::r2::draw::textWidth(stateFont, nomenclatureText("state.armed", nomen::kState, juce::String::fromUTF8("ARMÉ"))),
                                                                sbd::r2::draw::textWidth(stateFont, nomenclatureText("state.active", nomen::kState, "ACTIF")))));
  const int wInsp = inspectorBtn_.r1Width(), wDrone = drone_.r1Width() + std::max(0, droneState + 8 - 30), wAuth = authorize_.isVisible() ? authorize_.r1Width() : 0;
  // Réserver la navigation avant de répartir les états. La largeur minimum
  // ne dépend pas de la hauteur laissée par la disposition précédente.
  const int wSpaces = spaces_.r1Width() + 8;
  const int wQuality = 130, wZoom = 82;
  const int wAutoFull = HudDisplay::rowWidth("AUTONOMY", autoFull_), wAutoShort = HudDisplay::rowWidth("AUTONOMY", autoShort_);

  // ---- rangée 2 : place restante pour l'état d'autonomie ; si sa forme courte ne tient pas, le zoom passe en rangée 1
  int rest2 = row2.getWidth() - wSpaces - wInsp - wDrone - (wAuth > 0 ? wAuth + gap : 0) - wQuality - wZoom - 4 * gap;
  const bool zoomUp = rest2 < wAutoShort + gap;
  if (zoomUp) rest2 += wZoom + gap;
  const bool authUp = wAuth > 0 && rest2 < wAutoShort + gap;
  if (authUp) rest2 += wAuth + gap;
  const bool autoShown = rest2 >= wAutoShort + gap;
  autoFullShown_ = rest2 >= wAutoFull + gap;

  // ---- rangée 1, de la droite : PANIC, crête, [zoom]
  panic_.setBounds(row1.removeFromRight(getWidth() < 1080 ? std::max(68, panic_.r1Width() + 2) : 96).reduced(1, 2));
  row1.removeFromRight(gap);
  // EC-25 : les valeurs extrêmes de PEAK avec unité exigent la réserve de 204 px.
  // Resserrer les intervalles en amont, sans déplacer PEAK ou PANIC avec AUTHORIZE.
  const int groupGap = getWidth() < 1080 ? 2 : 6;
  peak_.setBounds(row1.removeFromRight(getWidth() < 1080 ? 204 : 230));
  row1.removeFromRight(groupGap);
  if (authUp) {
    authorize_.setBounds(key(row1.removeFromRight(wAuth)));
    row1.removeFromRight(std::min(groupGap, gap));
  }
  if (zoomUp) {
    zoom_.setBounds(key(row1.removeFromRight(wZoom)).reduced(2, 4));
    row1.removeFromRight(std::min(groupGap, gap));
  }
  // Déduire la navigation et les quatre actions avant de répartir les textes.
  // Si la place manque, la marque et le message partagent les 18 points
  // au-dessus des actions. Les touches conservent leurs largeurs R1 et 26 points de haut.
  const int actionWidth = wOpen + wSave + groupGap + wUndo + wRedo;
  const int free = row1.getWidth() - wPrev - wNext - groupGap - actionWidth;
  constexpr int minBrand = 98, minPreset = 75, minStatus = 96;
  const bool stacked = free < minBrand + minPreset + 8 + minStatus;
  const int wPreset = std::min(180, stacked ? free : free - minBrand - 8 - minStatus);
  if (!stacked) brandBox_ = row1.removeFromLeft(std::min(208, free - wPreset - 8 - minStatus));
  prev_.setBounds(key(row1.removeFromLeft(wPrev)));
  preset_.setBounds(key(row1.removeFromLeft(wPreset)));
  next_.setBounds(key(row1.removeFromLeft(wNext)));
  row1.removeFromLeft(groupGap);
  auto actions = row1.removeFromLeft(actionWidth);
  if (stacked) {
    auto line = actions.removeFromTop(18);
    brandBox_ = line.removeFromLeft(110);
    status_.setBounds(line.reduced(4, 0));
  } else {
    row1.removeFromLeft(8);
    status_.setBounds(key(row1).reduced(4, 0));
    actions = key(actions);
  }
  status_.setVisible(true);
  open_.setBounds(actions.removeFromLeft(wOpen));
  save_.setBounds(actions.removeFromLeft(wSave));
  actions.removeFromLeft(groupGap);
  undo_.setBounds(actions.removeFromLeft(wUndo));
  redo_.setBounds(actions.removeFromLeft(wRedo));

  // ---- rangée 2, de la droite : INSPECTOR, [zoom], [AUTHORIZE], DRONE, QUALITY ; à gauche : espaces ; entre les deux : autonomie
  inspectorBtn_.setBounds(row2.removeFromRight(wInsp));
  row2.removeFromRight(gap);
  if (!zoomUp) {
    zoom_.setBounds(row2.removeFromRight(wZoom).reduced(2, 4));
    row2.removeFromRight(gap);
  }
  if (wAuth > 0 && !authUp) {
    authorize_.setBounds(row2.removeFromRight(wAuth));
    row2.removeFromRight(gap);
  }
  drone_.setBounds(row2.removeFromRight(wDrone));
  row2.removeFromRight(gap);
  quality_.setBounds(row2.removeFromRight(wQuality).reduced(2, 4));
  row2.removeFromRight(gap);
  spaces_.setBounds(row2.removeFromLeft(std::min(row2.getWidth(), wSpaces)).reduced(0, 1));
  autoHud_.setVisible(autoShown);
  if (autoShown) autoHud_.setBounds(row2.removeFromRight(autoFullShown_ ? wAutoFull : wAutoShort));
  refreshAutonomyDisplay();
  // AX-02 (C-06) : ordre de tabulation = ordre visuel de la barre (rangée 1 de gauche à droite, puis rangée 2), avant les vues
  {
    std::vector<juce::Component*> order;
    for (auto* c : bar_.getChildren())
      if (c->isVisible()) order.push_back(c);
    std::stable_sort(order.begin(), order.end(), [](const juce::Component* a, const juce::Component* b) {
      const bool ra = a->getBottom() <= 47, rb = b->getBottom() <= 47;
      return ra != rb ? ra : a->getX() < b->getX();
    });
    int k = 1;
    for (auto* c : order) c->setExplicitFocusOrder(k++);
  }
  repaint(0, 0, getWidth(), barH_);  // marque
}

void MainEditor::layoutContent() {
  auto r = getLocalBounds().withTrimmedTop(barH_);
  const bool libraryOpen = presetLibraryOpen();
  if (presetLibrary_) presetLibrary_->setBounds(r);
  content_.setVisible(!libraryOpen);
  if (inspectorOpen_) {  // E-02c : ancré à droite si la vue garde 1 080 px logiques et si l'Inspector tient dans 25 % de la fenêtre ; sinon bande basse
    const bool band = inspectorBand();
    inspector_->setBand(band);
    inspector_->setBounds(band ? r.removeFromBottom(std::min(inspector_->bandHeight(), r.getHeight() / 2)) : r.removeFromRight(tok::inspectorW));
  }
  inspector_->setVisible(inspectorOpen_ && !libraryOpen);
  // zoom : le contenu est disposé à la taille logique puis mis à l'échelle ; défilement local si la taille logique est
  // inférieure au minimum de l'espace (aucun chevauchement, aucune commande inaccessible)
  const int lw = static_cast<int>(r.getWidth() / zoomF_), lh = static_cast<int>(r.getHeight() / zoomF_);
  content_.setBounds(0, 0, lw, lh);
  content_.setTransform(juce::AffineTransform::scale(zoomF_).translated(static_cast<float>(r.getX()), static_cast<float>(r.getY())));
  for (int i = 0; i < kSpaces; ++i) {
    vps_[i].setBounds(0, 0, lw, lh);
    const auto mn = views_[i]->minimumSize();
    const int sb = vps_[i].getScrollBarThickness();
    // E-04 : la hauteur minimale dépend de la largeur réellement donnée à la vue
    int w = std::max(mn.x, lw), h = std::max(views_[i]->minimumHeightFor(w), lh);
    if (w > lw) h = std::max(views_[i]->minimumHeightFor(w), lh - sb);
    if (h > lh) {
      w = std::max(mn.x, lw - sb);
      h = std::max(views_[i]->minimumHeightFor(w), h);
    }
    views_[i]->setBounds(0, 0, w, h);
  }
}

void MainEditor::resized() {
  layoutBar();
  layoutContent();
  if (dropOverlay_ != nullptr) dropOverlay_->setBounds(getLocalBounds());
}

// ================================================================ R2-O (O-1c) : glisser-déposer d'une source
bool MainEditor::modulatable(BoundControl* b) {
  return b != nullptr && dynamic_cast<ContinuousControl*>(&b->asComponent()) != nullptr && b->boundId() != ParamId::Count && paramModulatable(b->boundId());
}

BoundControl* MainEditor::controlAt(juce::Point<int> pos) {
  for (auto* b : ctx_.registry) {
    auto& c = b->asComponent();
    if (!c.isShowing() || !isVisibleInEditor(&c)) continue;
    if (getLocalArea(&c, c.getLocalBounds()).contains(pos)) {
      // The CROSS connection lever is a separate switch, never a depth-modulation drop target.
      if (auto* knob = dynamic_cast<ContinuousControl*>(&c); knob && knob->hasRouteLever() &&
          getLocalArea(knob, knob->routeLeverBox()).contains(pos)) return nullptr;
      return b;
    }
  }
  return nullptr;
}

std::vector<juce::Rectangle<int>> MainEditor::modDropMarks() {
  std::vector<juce::Rectangle<int>> v;
  if (dragSrc_ == ModSource::None) return v;
  for (auto* b : ctx_.registry) {
    auto& c = b->asComponent();
    if (modulatable(b) && c.isShowing() && isVisibleInEditor(&c)) v.push_back(getLocalArea(&c, c.getLocalBounds()));
  }
  return v;
}

void MainEditor::note(const juce::String& text) {
  note_ = text;
  noteUntil_ = juce::Time::getMillisecondCounter() + 4000;
  refreshBar();
}

bool MainEditor::isInterestedInDragSource(const SourceDetails& d) {
  ModSource s;
  return ctx_.modRings && modDragSource(d.description, s);
}

void MainEditor::itemDragMove(const SourceDetails& d) {
  auto* b = controlAt(d.localPosition.toInt());
  auto* over = modulatable(b) ? b : nullptr;
  auto* refused = (b != nullptr && !modulatable(b)) ? b : nullptr;
  if (over != dragOver_ || refused != dragRefused_) {
    dragOver_ = over;
    dragRefused_ = refused;
    if (dropOverlay_ != nullptr) dropOverlay_->repaint();
  }
}

void MainEditor::itemDragExit(const SourceDetails&) {
  dragOver_ = dragRefused_ = nullptr;
  if (dropOverlay_ != nullptr) dropOverlay_->repaint();
}

void MainEditor::itemDropped(const SourceDetails& d) {
  ModSource s;
  if (!modDragSource(d.description, s)) return;
  auto* b = controlAt(d.localPosition.toInt());
  dragOver_ = dragRefused_ = nullptr;
  if (dropOverlay_ != nullptr) dropOverlay_->repaint();
  if (b == nullptr) return;
  if (!modulatable(b)) {
    note("not modulatable");
    return;
  }
  ModRoute r;
  r.source = s;
  r.dest = b->boundId();
  r.depth = 0.25f;  // décision du propriétaire du 2026-12-03 : 25 % au dépôt
  if (modLinkedId(proc_.currentMod(), r.source, r.dest) != 0) {  // O-1k (MO-DUP-01) : l'existante est reprise
    note("already linked");
    return;
  }
  if (proc_.modAdd(r).ok) {
    ctx_.mod = proc_.currentMod();
    ++ctx_.modRevision;
    b->tick();
  }
  refreshBar();
}

void MainEditor::dragOperationStarted(const SourceDetails& d) {
  ModSource s;
  if (!modDragSource(d.description, s)) return;
  dragSrc_ = s;
  if (dropOverlay_ == nullptr) {
    dropOverlay_ = std::make_unique<ModDropOverlay>(*this);
    addAndMakeVisible(*dropOverlay_);
  }
  dropOverlay_->setBounds(getLocalBounds());
  dropOverlay_->toFront(false);
  dropOverlay_->repaint();
}

void MainEditor::dragOperationEnded(const SourceDetails&) {
  dragSrc_ = ModSource::None;
  dragOver_ = dragRefused_ = nullptr;
  if (dropOverlay_ != nullptr) dropOverlay_->repaint();
}

void MainEditor::refreshBar() {
  preset_.setText(juce::String(proc_.presetName()) + (proc_.dirty() ? " *" : ""), juce::dontSendNotification);
  undo_.setEnabled(proc_.canUndo());
  redo_.setEnabled(proc_.canRedo());
  undo_.setTooltip("Undo: " + engineText(proc_.undoLabel()));  // EC-29 = A : texte du moteur traduit
  redo_.setTooltip("Redo: " + engineText(proc_.redoLabel()));
  const bool drone = proc_.drone();
  drone_.setToggleState(drone, juce::dontSendNotification);
  drone_.setCellState(!drone ? CellState::Off : (proc_.autonomyAuthorized() ? CellState::Active : CellState::Armed));
  const bool susp = proc_.autonomySuspended();
  if (authorize_.isVisible() != susp) {
    authorize_.setVisible(susp);
    layoutBar();
  }
  if (quality_.getSelectedId() != static_cast<int>(proc_.quality()) + 1) quality_.setSelectedId(static_cast<int>(proc_.quality()) + 1, juce::dontSendNotification);
  auto& t = proc_.telemetry();
  const auto elp = t.elpHits.load();
  // B2-06 : crête du dernier bloc (mesure) ; sans bloc traité, état d'indisponibilité explicite (INT-10), jamais la
  // dernière valeur figée ; CD-05 : rouge seulement au-delà de 0 dBFS (le compteur ELP n'en décide pas, EC-32).
  // C-04 (EC-25) : afficheur Cybernetic HUD Numeric compact, nature MEAS
  {
    sbd::r2::DisplayData d;
    d.title = nomenclatureText("bar.peak", nomen::kOut, "OUT");
    d.measure = true;
    d.source = "final output";
    if (ctx_.watch.live()) {
      const float db = ctx_.peakHold.value();  // R2-I (INC-10) : crête tenue 1 s (lisible), même valeur partout
      d.value = displayDbfs(db);
      d.unit = nomenclatureText("units.peak", nomen::kUnit, "dBFS");
      d.alert = db > 0.0f;
      d.held = true;
    } else {
      d.value = kTelNoData;
      d.unavailable = kTelNoData;
    }
    peak_.setData(std::move(d));
  }
  // R2-I (INC-10) : la bulle dit ce qui est mesuré, sans plus : le moteur publie la crête du dernier bloc, l'interface la
  // lit 30 fois par seconde et tient la plus haute lecture 1 s (une crête tombée dans un bloc non lu n'est pas vue)
  peak_.setTooltip(juce::String::fromUTF8("Peak hold: highest reading of the last second. Each reading is the sample peak of the last audio block, final output (after output gain, "
                                          "limiter and PANIC ramp), taken 30 times per second. Click to reset. ") +
                   (ctx_.watch.live() ? juce::String("live.") : juce::String(kTelNoData) + ": " + availReason(ctx_.watch.state()) + ".") +
                   (elp > 0 ? " ELP " + juce::String(static_cast<int>(elp)) + juce::String::fromUTF8(": engagements of the extreme level protection (cumulative).") : juce::String()));
  // C-04 (rang 3) : état d'autonomie, mêmes données publiées que la plaque AUTONOMOUS STATES de PERFORMANCE
  {
    const auto pv = proc_.parameters().values();
    int armed = 0;
    for (int i = 0; i < kNumParams; ++i)
      if (isAutonomyArm(static_cast<ParamId>(i)) && pv.flag(static_cast<ParamId>(i))) ++armed;
    const bool auth = t.autonomyAuthorized.load();
    juce::String exec = auth ? nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autorisée"))
                             : (t.autonomyLatched.load() ? nomenclatureText("state.revoked", nomen::kState, juce::String::fromUTF8("révoquée (Panic)"))
                                                         : nomenclatureText("state.suspended", nomen::kState, "suspendue"));
    if (t.offline.load()) exec << juce::String::fromUTF8(" · ") << nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps réel (transport)"));
    const juce::String full = exec + juce::String::fromUTF8(" · ") + nomenclatureText("state.armed", nomen::kState, juce::String::fromUTF8("ARMÉ")) + " " + juce::String(armed);
    const bool active = armed > 0 || drone;
    const int led = !active ? 0 : (auth ? 2 : 1);
    const bool warn = active || !auth;
    const bool relayout = full != autoFull_ || exec != autoShort_;
    if (relayout || led != autoLed_ || warn != autoWarn_) {
      autoFull_ = full;
      autoShort_ = exec;
      autoLed_ = led;
      autoWarn_ = warn;
      if (relayout) layoutBar();  // la largeur de l'afficheur suit son texte
      else refreshAutonomyDisplay();
    }
    autoHud_.setTooltip(juce::String::fromUTF8("Autonomous execution, published by the engine: ") + full +
                        juce::String::fromUTF8(". ARMED = armed modules. Details: PERFORMANCE, AUTONOMOUS STATES."));
  }
  {  // message d'état ; le compteur ELP (cumulatif) le précède quand il n'est pas nul
    const bool noted = note_.isNotEmpty() && juce::Time::getMillisecondCounter() < noteUntil_;  // R2-O : message de l'interface
    const juce::String msg = (elp > 0 ? "ELP " + juce::String(static_cast<int>(elp)) + "   " : juce::String()) + (noted ? note_ : engineMessage(proc_.lastMessage()));
    status_.setText(msg, juce::dontSendNotification);
    status_.setColour(juce::Label::textColourId, elp > 0 ? tok::alert : (day::graphite));
    status_.setTooltip(msg);
  }
}

std::vector<CriticalMark> MainEditor::barCriticalMarks() const {
  // corps utilisés par les peintres R1 (constantes partagées avec eux) ; la barre n'est pas zoomée
  namespace r = sbd::r2;
  std::vector<CriticalMark> v;
  const auto add = [&v](const char* name, float px, const juce::Component& c) {
    if (c.isVisible()) v.push_back({name, px, px, false});
  };
  add("PANIC", r::kCellDangerLabelPx, panic_);
  add("PEAK title", r::kHudBarTitlePx, peak_);
  add("PEAK value", r::kHudBarValuePx, peak_);
  add("AUTONOMY key", r::kHudRowKeyPx, autoHud_);
  add("AUTONOMY value", r::kHudRowPrimaryValuePx, autoHud_);
  add("AUTHORIZE", r::kCellLabelPx, authorize_);
  add("DRONE", r::kCellLabelPx, drone_);
  add("DRONE state", r::kCellStatePx, drone_);
  return v;
}

// R2-I (INC-10) : valeur tenue commune aux lectures chiffrées de la crête. Sans mesure courante : rien n'est tenu.
void MainEditor::updatePeakHold() {
  if (!ctx_.watch.live()) {
    ctx_.peakHold.clear();
    return;
  }
  auto& t = proc_.telemetry();
  const auto toDb = [](float v) { return v > 1e-6f ? 20.0f * std::log10(v) : PeakHold::kFloorDb; };
  ctx_.peakHold.update(toDb(t.peakL.load()), toDb(t.peakR.load()), peakClock_ ? peakClock_() : juce::Time::getMillisecondCounter());
}

void MainEditor::resetPeakHold() {
  ctx_.peakHold.clear();
  updatePeakHold();  // la crête du dernier bloc devient la valeur tenue ; les lectures suivent au rafraîchissement
  refreshBar();
}

void MainEditor::refreshAutonomyDisplay() {
  sbd::r2::DisplayData a;
  a.title = "AUTONOMY";
  a.source = "engine telemetry";
  a.rows.push_back({"AUTONOMY", autoFullShown_ ? autoFull_ : autoShort_, 0, autoLed_, autoWarn_ ? tok::warn : juce::Colour()});
  autoHud_.setData(std::move(a));
}


void MainEditor::refreshControlAvailability() {
  // Analyse des formes préparées une seule fois par changement de banque, jamais dans paint() ni sur le fil audio.
  // Ni la présence d'une note, ni le volume/mix, ni la position courante ne déterminent la disponibilité d'un axe.
  const auto bankId = proc_.currentBank();
  if (bankId != wtAxisBank_) {
    if (const auto bank = resolveBank(bankId)) {
      const auto axes = wavetableAxisCapabilities(*bank);
      wtAxisX_ = axes.x;
      wtAxisY_ = axes.y;
      wtAxisBank_ = bankId;
    } else {
      wtAxisX_ = wtAxisY_ = true; // pas de faux OFF en cas de résolution transitoirement indisponible
    }
  }
  // Une profondeur de base nulle peut être relevée par une modulation. Garder un état structurel stable,
  // indépendant de la phase instantanée du LFO/enveloppe, sans confondre route désactivée et route utilisable.
  if (contextModRevision_ != ctx_.modRevision) {
    contextModRevision_ = ctx_.modRevision;
    contextPositiveMod_.fill(false);
    const auto status = modRouteStatus(ctx_.mod);
    constexpr std::array<ParamId, 5> gates{ParamId::WtZADepth, ParamId::WtZBDepth, ParamId::CrossMaster, ParamId::CrossFwd, ParamId::CrossRev};
    for (size_t i = 0; i < ctx_.mod.routes.size(); ++i) {
      const auto& r = ctx_.mod.routes[i];
      const auto gate = std::find(gates.begin(), gates.end(), r.dest);
      if (gate == gates.end() || status[i] != ModInactive::Active || r.depth == 0.f) continue;
      const auto course = modCourse(r, ctx_.tensorMask);
      if (std::max(course.lo*r.depth, course.hi*r.depth) > 0.f) contextPositiveMod_[static_cast<size_t>(gate-gates.begin())] = true;
    }
  }
  const auto& params = proc_.parameters();
  const bool za = params.base(idx(ParamId::WtZAType)) != 0.f;
  const bool zb = params.base(idx(ParamId::WtZBType)) != 0.f;
  const bool z = (za && (params.base(idx(ParamId::WtZADepth)) > 0.f || contextPositiveMod_[0])) ||
                 (zb && (params.base(idx(ParamId::WtZBDepth)) > 0.f || contextPositiveMod_[1]));
  for (auto* b : ctx_.registry) {
    const char* reason = nullptr;
    switch (b->boundId()) {
      case ParamId::WtX: reason = wtAxisX_ ? nullptr : "reason.wt_x_flat"; break;
      case ParamId::WtY: reason = wtAxisY_ ? nullptr : "reason.wt_y_flat"; break;
      case ParamId::WtZ: reason = z ? nullptr : (za || zb ? "reason.wt_z_depth_zero" : "reason.wt_z_off"); break;
      default: continue;
    }
    if (auto* knob = dynamic_cast<ContinuousControl*>(b))
      knob->setInactive(reason != nullptr, reason ? help::line(reason, help::Lang::En) : juce::String());
  }
  refreshCrossControls(z ? nullptr : (za || zb ? "reason.wt_z_depth_zero" : "reason.wt_z_off"));
}

void MainEditor::refreshCrossControls(const char* wtZReason) {
  const auto params = proc_.parameters().values();
  const int direction = params.choice(ParamId::CrossDir);
  const bool master = params[ParamId::CrossMaster] > 0.f || contextPositiveMod_[2];
  const bool forward = params[ParamId::CrossFwd] > 0.f || contextPositiveMod_[3];
  const bool reverse = params[ParamId::CrossRev] > 0.f || contextPositiveMod_[4];
  constexpr std::array<ParamId, 4> opEnable{ParamId::Op1Enable, ParamId::Op2Enable, ParamId::Op3Enable, ParamId::Op4Enable};
  const auto enabled = [&](int node) {
    return node < kNodeOP1 || node > kNodeOP4 || params[opEnable[static_cast<size_t>(node-kNodeOP1)]] >= .5f;
  };
  const bool anyOperator = enabled(kNodeOP1) || enabled(kNodeOP2) || enabled(kNodeOP3) || enabled(kNodeOP4);
  std::array<bool, kMaxRoutes> present{};
  std::array<bool, kMaxRoutes> routeOn{};
  for (const auto& route : proc_.currentRoutes()) {
    const int slot = routeSlot(route.src, route.dst);
    if (slot >= 0) {
      present[static_cast<size_t>(slot)] = true;
      routeOn[static_cast<size_t>(slot)] = route.enabled;
    }
  }
  std::array<const char*, kNumParams> reasons{};
  std::array<bool, kNumParams> managed{};
  std::array<const char*, kNumParams> leverReasons{};
  std::array<bool, kNumParams> leverOn{};
  const auto mark = [&](ParamId id, const char* reason) {
    managed[static_cast<size_t>(idx(id))] = true;
    reasons[static_cast<size_t>(idx(id))] = reason;
  };
  bool hasForward = false, hasReverse = false, hasBus = false;
  for (int slot = 0; slot < kMaxRoutes; ++slot) {
    const auto& route = routeSlotInfo(slot);
    if (route.kind == RouteKind::Internal) continue;
    // CROSS prend les signaux avant niveau/mute/mix : seul ENABLE coupe réellement un opérateur.
    const char* unavailable = nullptr;
    if (!enabled(route.src) || !enabled(portNode(route.dst)) || (route.src == kNodeBUS && !anyOperator))
      unavailable = "reason.cross_operator_off";
    else if (route.dst == kPortWtX && !wtAxisX_) unavailable = "reason.wt_x_flat";
    else if (route.dst == kPortWtY && !wtAxisY_) unavailable = "reason.wt_y_flat";
    else if (route.dst == kPortWtZ) unavailable = wtZReason;
    leverReasons[static_cast<size_t>(idx(route.depthParam))] = unavailable;
    leverOn[static_cast<size_t>(idx(route.depthParam))] = routeOn[static_cast<size_t>(slot)];
    const char* reason = !present[static_cast<size_t>(slot)] ? "reason.no_route" :
                        !routeOn[static_cast<size_t>(slot)] ? "reason.cross_route_off" : unavailable;
    if (!reason) {
      if (route.kind == RouteKind::CrossForward) hasForward = true;
      else { hasReverse = true; hasBus |= route.src == kNodeBUS; }
      if ((route.kind == RouteKind::CrossForward && direction == 2) ||
          (route.kind == RouteKind::CrossReverse && direction == 1)) reason = "reason.cross_direction";
      else if (!master) reason = "reason.cross_master_zero";
      else if (route.kind == RouteKind::CrossForward && !forward) reason = "reason.cross_forward_zero";
      else if (route.kind == RouteKind::CrossReverse && !reverse) reason = "reason.cross_reverse_zero";
    }
    // Sa propre profondeur nulle ne désactive jamais une liaison présente et utilisable.
    mark(route.depthParam, reason);
  }
  // Hiérarchie de remise en service : le Master reste utilisable même si les facteurs/profondeurs sont à zéro.
  const bool allowedRoute = (hasForward && direction != 2) || (hasReverse && direction != 1);
  mark(ParamId::CrossMaster, allowedRoute ? nullptr : (hasForward || hasReverse ? "reason.cross_direction" : "reason.cross_no_usable"));
  mark(ParamId::CrossFwd, direction == 2 ? "reason.cross_direction" : !hasForward ? "reason.cross_no_usable" : !master ? "reason.cross_master_zero" : nullptr);
  mark(ParamId::CrossRev, direction == 1 ? "reason.cross_direction" : !hasReverse ? "reason.cross_no_usable" : !master ? "reason.cross_master_zero" : nullptr);
  const char* busReason = !hasBus ? "reason.cross_no_bus_route" : direction == 1 ? "reason.cross_direction" :
                          !master ? "reason.cross_master_zero" : !reverse ? "reason.cross_reverse_zero" : nullptr;
  for (int op = 0; op < 4; ++op) {
    // En mode Normalized, TOUS les poids entrent dans le dénominateur, y compris ceux des opérateurs désactivés.
    const auto reason = !busReason && params.choice(ParamId::CrossBusMode) == 0 && !enabled(kNodeOP1+op)
                            ? "reason.cross_operator_off" : busReason;
    mark(static_cast<ParamId>(idx(ParamId::CrossBusW1)+op), reason);
  }
  // Le mélange audio est indépendant des facteurs du réseau CROSS. Même un crossfade tout à gauche/droite reste utile.
  mark(ParamId::CrossAudioAmount, params.choice(ParamId::CrossAudioMode) == 0 ? "reason.cross_audio_mix" : nullptr);
  for (auto* control : ctx_.registry) {
    const int id = idx(control->boundId());
    if (id < 0 || id >= kNumParams || !managed[static_cast<size_t>(id)]) continue;
    if (auto* knob = dynamic_cast<ContinuousControl*>(control)) {
      const auto reason = reasons[static_cast<size_t>(id)];
      knob->setInactive(reason != nullptr, reason && std::strcmp(reason, "reason.cross_route_off") == 0 ?
          (knob->hasRouteLever() ? juce::String("Connection OFF. Use the adjacent lever to enable it.") :
                                  juce::String("Connection OFF. Enable it in SOUND DESIGN > CROSS.")) :
          reason ? help::line(reason, help::Lang::En) : juce::String());
      const auto unavailable = leverReasons[static_cast<size_t>(id)];
      knob->updateRouteLever(leverOn[static_cast<size_t>(id)], unavailable == nullptr,
                            unavailable ? help::line(unavailable, help::Lang::En) : juce::String());
    }
  }
}

void MainEditor::timerCallback() {
  ctx_.watch.poll(proc_.telemetry());  // B2-06 : une lecture de disponibilité par tick, avant tout afficheur
  updatePeakHold();                    // R2-I (INC-10) : crête tenue, avant tout afficheur
  for (auto& v : views_)  // G-03a (TEL-04) : tâches non visuelles de chaque espace (captures), affiché ou non
    if (v != nullptr) v->background();
  // G-03a (TEL-04) : éditeur masqué = attaché à une fenêtre et non affiché (fenêtre réduite ou cachée) : aucune animation
  // ni aucun rafraîchissement visuel ; les montures gardées en image sont rendues une fois (mémoire) ; au retour, tout
  // est rafraîchi dès ce tick (disposition contextuelle et marqueurs 10 Hz compris). Un éditeur encore sans fenêtre
  // (avant que l'hôte ne l'attache) est rafraîchi comme avant (état transitoire, rien n'est dessiné)
  if (getPeer() != nullptr && !isShowing()) {
    if (!hidden_) {
      hidden_ = true;
      views_[3]->cancelGestures();
      static_cast<TensorView&>(*views_[3]).invalidateLive();
      inspector_->cancelTensorEdit();
      std::function<void(juce::Component&)> release = [&release](juce::Component& c) {
        if (auto* o = dynamic_cast<sbd::r2::HudMountOwner*>(&c); o != nullptr && o->holdsMountCache()) o->releaseMountCache();
        for (auto* ch : c.getChildren()) release(*ch);
      };
      release(*this);
    }
    return;
  }
  if (hidden_) {
    hidden_ = false;
    ticks_ = 0;
    if (views_[space_] != nullptr) views_[space_]->refreshState();
  }
  // R2-D (D-07, MOUNT-TAB) : une fois par seconde, les afficheurs non affichés de l'espace courant (onglet quitté, colonne
  // masquée) rendent leur monture gardée en image
  if (ticks_ % 30 == 29 && views_[space_] != nullptr) {
    std::function<void(juce::Component&)> release = [&release](juce::Component& c) {
      if (auto* o = dynamic_cast<sbd::r2::HudMountOwner*>(&c); o != nullptr && !c.isShowing() && o->holdsMountCache()) o->releaseMountCache();
      for (auto* ch : c.getChildren()) release(*ch);
    };
    release(*views_[space_]);
  }
  refreshBar();
  if (presetLibraryOpen()) {
    // Aucun dessin des moteurs masqués, ni parcours disque à la cadence de l'éditeur.
    presetLibrary_->refreshCurrentPreset();
    ++ticks_;
    return;
  }
  if (ticks_++ % 3 == 0) {  // marqueurs M/CC des commandes (10 Hz)
    std::array<std::uint8_t, kNumParams> mc{};
    auto mod = proc_.currentMod();
    if (!(mod == ctx_.mod)) {  // routes des NEXUS (B2-03.1) : révision de la configuration publiée
      ctx_.mod = mod;
      ++ctx_.modRevision;
    }
    for (const auto& r : mod.routes)
      if (r.dest != ParamId::Count) mc[static_cast<size_t>(idx(r.dest))] = static_cast<std::uint8_t>(std::min(255, mc[static_cast<size_t>(idx(r.dest))] + 1));
    std::array<std::int16_t, kNumParams> lc{};
    lc.fill(-1);
    const auto ml = proc_.midiLearn();
    for (int cc = 0; cc < 128; ++cc)
      if (ml.ccToParam[static_cast<size_t>(cc)] >= 0) lc[static_cast<size_t>(ml.ccToParam[static_cast<size_t>(cc)])] = static_cast<std::int16_t>(cc);
    if (mc != ctx_.modCount || lc != ctx_.learnCc) {
      ctx_.modCount = mc;
      ctx_.learnCc = lc;
      for (auto* b : ctx_.registry) b->asComponent().repaint();
    }
    if (inspectorOpen_ && inspector_->current() != ParamId::TensorPattern) inspector_->refresh();
  }
  const unsigned mask = proc_.telemetry().tensorBipolarMask.load(std::memory_order_relaxed);
  if (mask != ctx_.tensorMask) {
    ctx_.tensorMask = mask;
    contextModRevision_ = ~std::uint64_t(0);
  }
  if (space_ == 3 && tensorRefresh_) {
    tensorRefresh_ = false;
    views_[3]->refreshState();
  }
  views_[space_]->tick();
  if (inspectorOpen_ && inspector_->current() == ParamId::TensorPattern) {
    juce::String play;
    if (space_ == 3) {
      // Pas de seconde prise lorsque la vue a déjà lu la trame du tick.
      const auto& current = static_cast<TensorView&>(*views_[3]).readout().play;
      if (current != juce::String::fromUTF8("—")) play = current;
    } else if (proc_.tensorEnabled()) {
      TensorFrame f;
      if (proc_.telemetry().tensor.read(f, 0) && f.valid && f.authorized && validTensorMemory(f.play) &&
          f.generation == proc_.beginTensorEdit().revision())
        play = choiceLabel(ParamId::TensorPattern, f.play);
    }
    inspector_->setTensorPlay(play);
  }
  refreshControlAvailability();
  // télémétrie : seules les commandes visibles sont rafraîchies (aucune écriture DSP)
  const auto reg = ctx_.registry;
  for (auto* b : reg)
    if (visibleIn(&b->asComponent(), this)) b->tick();
}

}  // namespace sbd::ui
