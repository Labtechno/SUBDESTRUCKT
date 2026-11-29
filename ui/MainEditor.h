// SUBDESTRUCKT — UI — éditeur principal ARCH-UI-04 « SYMBIOTIC INDUSTRIAL » : trois espaces sur un état unique
// (PERFORMANCE / SOUND DESIGN / ENGINEERING), barre globale adaptative (preset, état modifié, Ouvrir/Enregistrer,
// Undo/Redo, Quality, Drone, Autoriser, zoom, Inspector, PANIC toujours visible), Destination Inspector rétractable et
// épinglable, zoom 75–150 % avec défilement local. Changer d'espace, d'onglet, de zoom ou de taille ne modifie ni le
// DSP ni les valeurs Base. L'UI n'est jamais source de vérité DSP : elle édite via l'API de contrôle du processeur.
// Préférences de présentation (espace, zoom, Inspector) : propres à l'éditeur, jamais écrites dans l'état sonore.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <memory>

#include "Components.h"
#include "SymbioticLook.h"
#include "Views.h"
#include "plugin/PluginProcessor.h"

namespace sbd::ui {

class MainEditor : public juce::AudioProcessorEditor, private juce::Timer {
 public:
  explicit MainEditor(SubdestrucktProcessor& p);
  ~MainEditor() override;
  void paint(juce::Graphics&) override;
  void resized() override;
  void showSpace(int k);              // 0 Performance, 1 Sound Design, 2 Engineering
  void showSubTab(int space, int tab);
  void refreshNow() { timerCallback(); }
  void selectParam(ParamId id);

  // ---- navigation énumérable et réglages de présentation (tests UI04-*)
  int space() const { return space_; }
  int numTabs(int space) const;
  int numSubContexts(int space, int tab) const;
  void showSubContext(int space, int tab, int sub);
  juce::String contextName(int space, int tab, int sub) const;
  void setZoomPercent(int pct);
  int zoomPercent() const { return static_cast<int>(zoomF_ * 100.0f + 0.5f); }
  juce::Point<int> logicalCanvas() const { return {content_.getWidth(), content_.getHeight()}; }  // canvas logique (R2-C, PT-01)
  void setInspectorOpen(bool open);
  bool inspectorOpen() const { return inspectorOpen_; }
  UiContext& context() { return ctx_; }
  juce::Component& panicButton() { return panic_; }
  juce::Component& barComponent() { return bar_; }
  juce::Label& peakLabel() { return meter_; }  // crête de la barre (tests B2-06, couverture)
  juce::Component* currentView();
  juce::Viewport& viewport() { return vps_[space_]; }
  InspectorPanel& inspector() { return *inspector_; }
  int barHeight() const { return barH_; }
  // disposition contextuelle immédiate (algorithmes, sous-contextes) puis rafraîchissement complet
  void refreshLayout();
  // commandes liées actuellement visibles dans l'éditeur (inventaire de couverture)
  std::vector<BoundControl*> visibleControls();
  bool isVisibleInEditor(const juce::Component* c) const;

 private:
  void timerCallback() override;
  void refreshBar();
  void layoutBar();
  void layoutContent();
  SubdestrucktProcessor& proc_;
  SymbioticLook look_;
  UiContext ctx_;
  juce::TooltipWindow tooltips_{this, 700};
  // barre globale
  juce::Component bar_;
  ActionCell prev_{juce::String::fromUTF8("‹"), tok::text}, next_{juce::String::fromUTF8("›"), tok::text}, open_{nomenclatureText("bar.open", nomen::kOut, "Ouvrir"), tok::text},
      save_{nomenclatureText("bar.save", nomen::kOut, "Enregistrer"), tok::text}, undo_{nomenclatureText("bar.undo", nomen::kOut, "Undo"), tok::text},
      redo_{nomenclatureText("bar.redo", nomen::kOut, "Redo"), tok::text}, authorize_{nomenclatureText("bar.authorize", nomen::kOut, "Autoriser"), tok::warn}, inspectorBtn_{nomenclatureText("bar.inspector", nomen::kOut, "Inspector"), tok::mod},
      panic_{nomenclatureText("bar.panic", nomen::kOut, "PANIC"), tok::alert, true};
  juce::Label preset_, status_, meter_;
  TabStrip spaces_{tok::cross};
  juce::ComboBox quality_, zoom_;
  NeuralCell drone_;
  // contenu (mis à l'échelle par le zoom, défilement local si la taille logique est insuffisante)
  juce::Component content_;
  // un viewport par espace, vues attachées en permanence (visibilité seule) : aucun re-parentage, donc aucun
  // changement transitoire de LookAndFeel ni recréation de sous-composants lors de la navigation
  juce::Viewport vps_[3];
  std::unique_ptr<SpaceView> views_[3];
  std::unique_ptr<InspectorPanel> inspector_;
  int space_ = 0, barH_ = tok::barH;
  float zoomF_ = 1.0f;
  bool inspectorOpen_ = true;
  int presetIndex_ = 0, ticks_ = 0;
};

}  // namespace sbd::ui
