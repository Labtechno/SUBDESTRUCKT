// SUBDESTRUCKT — UI — éditeur principal ARCH-UI-04 « SYMBIOTIC INDUSTRIAL » : quatre espaces sur un état unique
// (PERFORMANCE / SOUND DESIGN / ENGINEERING), barre globale adaptative (preset, état modifié, Ouvrir/Enregistrer,
// Undo/Redo, Quality, Drone, Autoriser, zoom, Inspector, PANIC toujours visible), Destination Inspector rétractable et
// épinglable, zoom 75–150 % avec défilement local. Changer d'espace, d'onglet, de zoom ou de taille ne modifie ni le
// DSP ni les valeurs Base. L'UI n'est jamais source de vérité DSP : elle édite via l'API de contrôle du processeur.
// Préférences de présentation (espace, zoom, Inspector) : propres à l'éditeur, jamais écrites dans l'état sonore.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "FocusVisible.h"

#include <memory>

#include "Components.h"
#include "SymbioticLook.h"
#include "Views.h"
#include "plugin/PluginProcessor.h"

namespace sbd::ui {

class PresetLibraryPanel;

class MainEditor : public juce::AudioProcessorEditor, public juce::DragAndDropContainer, public juce::DragAndDropTarget, private juce::Timer {
 public:
  explicit MainEditor(SubdestrucktProcessor& p);
  ~MainEditor() override;
  void paint(juce::Graphics&) override;
  void resized() override;
  void showSpace(int k);              // 0 Performance, 1 Sound Design, 2 Engineering, 3 Tensor
  void showSubTab(int space, int tab);
  void refreshNow() { timerCallback(); }
  void selectParam(ParamId id);
  void setPresetLibraryOpen(bool open);
  bool presetLibraryOpen() const;
  PresetLibraryPanel* presetLibrary() const { return presetLibrary_.get(); }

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
  // R2-I (INC-10) : remise à zéro du maintien de crête (clic sur une lecture) ; horloge injectable pour les tests
  void resetPeakHold();
  void setPeakClock(std::function<unsigned()> clock) { peakClock_ = std::move(clock); }
  bool inspectorBand() const;  // E-02c : forme de l'Inspector pour la taille courante (règle commune, quatre espaces)
  bool inspectorOpen() const { return inspectorOpen_; }
  UiContext& context() { return ctx_; }
  juce::Component& panicButton() { return panic_; }
  std::vector<CriticalMark> barCriticalMarks() const;  // INT-08 : repères critiques visibles de la barre (non zoomée)
  juce::Component& barComponent() { return bar_; }
  HudDisplay& peakDisplay() { return peak_; }          // crête de la barre : Cybernetic HUD Numeric compact (C-04, EC-25)
  HudDisplay& autonomyDisplay() { return autoHud_; }  // état d'autonomie de la barre (C-04, rang 3)
  juce::Component& authorizeButton() { return authorize_; }
  juce::Label& statusLabel() { return status_; }
  juce::Rectangle<int> brandBox() const { return brandBox_; }  // marque (rangée 1), vide si la place manque
  juce::Component* currentView();
  // R2-K : remonte une nouvelle PERFORMANCE neuve (la vue en service depuis K-7). Sert aux captures et aux tests du lot ;
  // le plugin ne l'appelle pas.
  void usePerformanceV2();
  // R2-M : remplace le SOUND DESIGN par le nouveau (étapes M-1 à M-6). Sert aux captures et aux tests du lot ; le plugin
  // ne l'appelle pas.
  void useSoundDesignV2();
  // R2-M : remonte l'ancien SOUND DESIGN (comparaison RM-CTL-01 après la mise en service du nouveau) ; tests seulement
  void useSoundDesignV1();
  juce::Viewport& viewport() { return vps_[space_]; }
  InspectorPanel& inspector() { return *inspector_; }
  int barHeight() const { return barH_; }
  // disposition contextuelle immédiate (algorithmes, sous-contextes) puis rafraîchissement complet
  void refreshLayout();
  // commandes liées actuellement visibles dans l'éditeur (inventaire de couverture)
  std::vector<BoundControl*> visibleControls();
  bool isVisibleInEditor(const juce::Component* c) const;

  // ---- R2-O (O-1c) : glisser-déposer d'une source de modulation (l'éditeur est conteneur et cible ; interrupteur du lot)
  bool isInterestedInDragSource(const SourceDetails&) override;
  void itemDragEnter(const SourceDetails& d) override { itemDragMove(d); }
  void itemDragMove(const SourceDetails&) override;
  void itemDragExit(const SourceDetails&) override;
  void itemDropped(const SourceDetails&) override;
  void dragOperationStarted(const SourceDetails&) override;
  void dragOperationEnded(const SourceDetails&) override;
  ModSource modDragActive() const { return dragSrc_; }        // source en cours de glisser (None : aucune)
  ModSource lastModDragRequest() const { return dragAsked_; }  // dernière demande d'une poignée (tests)
  std::vector<juce::Rectangle<int>> modDropMarks();            // boutons modulables marqués (coordonnées de l'éditeur)
  BoundControl* modDropRefused() const { return dragRefused_; }  // réglage non modulable survolé (refus marqué)
  BoundControl* modDropOver() const { return dragOver_; }
  // message d'état de l'interface, affiché quelques secondes à la place du message du moteur
  void note(const juce::String& text);

 private:
  BoundControl* controlAt(juce::Point<int> editorPos);
  static bool modulatable(BoundControl* b);
  void timerCallback() override;
  void refreshBar();
  void stepPreset(int direction);
  void layoutBar();
  void refreshAutonomyDisplay();
  void refreshControlAvailability();
  void refreshCrossControls(const char* wtZReason);
  void updatePeakHold();
  void layoutContent();
  SubdestrucktProcessor& proc_;
  SymbioticLook look_;
  UiContext ctx_;
  std::string wtAxisBank_;
  bool wtAxisX_ = true, wtAxisY_ = true;
  std::uint64_t contextModRevision_ = ~std::uint64_t{0};
  std::array<bool, 5> contextPositiveMod_{}; // ZA/ZB depth, CROSS master/forward/reverse
  help::TooltipWindow tooltips_{this, ctx_, 700};  // R2-P : nouvelles bulles derrière l'interrupteur ctx_.helpBubbles
  // barre globale
  juce::Component bar_;
  ActionCell prev_{juce::String::fromUTF8("‹"), tok::text}, next_{juce::String::fromUTF8("›"), tok::text}, open_{nomenclatureText("bar.open", nomen::kOut, "Ouvrir"), tok::text},
      save_{nomenclatureText("bar.save", nomen::kOut, "Enregistrer"), tok::text}, undo_{nomenclatureText("bar.undo", nomen::kOut, "Undo"), tok::text},
      redo_{nomenclatureText("bar.redo", nomen::kOut, "Redo"), tok::text}, authorize_{nomenclatureText("bar.authorize", nomen::kOut, "Autoriser"), tok::warn}, inspectorBtn_{nomenclatureText("bar.inspector", nomen::kOut, "Inspector"), tok::mod},
      panic_{nomenclatureText("bar.panic", nomen::kOut, "PANIC"), tok::alert, true};
  juce::Label preset_, status_;
  // R2-C (C-04) : crête en afficheur HUD compact (MEAS) et état d'autonomie (une ligne d'état en lecture compacte)
  HudDisplay peak_{sbd::r2::HudVariant::Numeric, sbd::r2::Domain::Neutral}, autoHud_{sbd::r2::HudVariant::Autonomy, sbd::r2::Domain::Neutral};
  juce::String autoFull_, autoShort_;  // texte d'état complet (avec ARMED n) et court
  int autoLed_ = 0;
  bool autoWarn_ = false, autoFullShown_ = true;
  juce::Rectangle<int> brandBox_;
  TabStrip spaces_{tok::cross};
  juce::ComboBox quality_, zoom_;
  NeuralCell drone_;
  // contenu (mis à l'échelle par le zoom, défilement local si la taille logique est insuffisante)
  juce::Component content_;
  // un viewport par espace, vues attachées en permanence (visibilité seule) : aucun re-parentage, donc aucun
  // changement transitoire de LookAndFeel ni recréation de sous-composants lors de la navigation
  static constexpr int kSpaces = 4;
  juce::Viewport vps_[kSpaces];
  std::unique_ptr<SpaceView> views_[kSpaces];
  std::unique_ptr<InspectorPanel> inspector_;
  std::unique_ptr<PresetLibraryPanel> presetLibrary_;
  ModSource dragSrc_ = ModSource::None, dragAsked_ = ModSource::None;
  BoundControl* dragOver_ = nullptr;
  BoundControl* dragRefused_ = nullptr;
  std::unique_ptr<juce::Component> dropOverlay_;
  std::unique_ptr<FocusVisibility> focusVis_;  // R2-O (O-1k, UI-FOCUS-01) : cadre de sélection au clavier seulement
  juce::String note_;
  juce::uint32 noteUntil_ = 0;
  int space_ = 0, barH_ = tok::barRowsH;
  float zoomF_ = 1.0f;
  bool inspectorOpen_ = false;  // R2-I (INC-01, décision du 2026-12-01) : toujours fermé à l'ouverture, rien n'est mémorisé
  std::function<unsigned()> peakClock_;  // horloge du maintien de crête (tests : horloge injectée) ; vide : compteur système
  int ticks_ = 0;
  bool tensorRefresh_ = false;
  bool hidden_ = false;  // G-03a (TEL-04) : éditeur masqué au dernier rafraîchissement
};

}  // namespace sbd::ui
