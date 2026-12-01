// SUBDESTRUCKT — UI — moniteurs (V1-UI-UX-DESIGN §5) : données réelles uniquement, mesure et dessin hors thread
// audio, cadence de l'éditeur (30 Hz), désactivés quand masqués.
//  - Scope / Spectre (EC-01) : point de prélèvement = SORTIE FINALE du plugin (après gain de sortie, limiteur et rampe
//    PANIC ; Engine.cpp), somme mono (L+R)/2, une valeur sur deux sans filtre (fs/2) ; spectre INDICATIVE (EC-02 :
//    FFT côté UI de la capture décimée, bande 20 Hz - fs/4, repliement possible). Cybernetic HUD R1 (B2-03.5).
//  - XY : grille de la banque active, positions Base et Effective (Z n'est pas une dimension : barre séparée).
//  - Réseau FM/CROSS : graphe compilé réel (nœuds, arêtes, classes I/D, profondeur Effective, gain de transition).
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <array>
#include <vector>

#include "plugin/PluginProcessor.h"
#include "ui/TelemetryWatch.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Painters.h"

namespace sbd::ui {

class ScopeView : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit ScopeView(SubdestrucktProcessor& p);
  void refresh();
  void paint(juce::Graphics&) override;
  void setSpectrum(bool s) {
    spectrum_ = s;
    repaint();
  }
  bool spectrum() const { return spectrum_; }
  sbd::r2::DisplayData hudData() const;  // données publiées affichées par le HUD (tests HUD-SRC)
  void setWatch(const TelemetryWatch* w) { watch_ = w; }  // B2-06 : disponibilité des mesures (nullptr : toujours courante)
  TelAvail avail() const { return watch_ != nullptr ? watch_->state() : TelAvail::Live; }

 private:
  SubdestrucktProcessor& proc_;
  const TelemetryWatch* watch_ = nullptr;
  TelAvail shownAvail_ = TelAvail::Live;
  std::vector<float> buf_ = std::vector<float>(2048, 0.0f);
  std::vector<float> mag_ = std::vector<float>(1024, -120.0f);
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  bool spectrum_ = false;
  std::uint32_t lastWrite_ = ~0u;  // index d'écriture lu au dernier rafraîchissement (repeint seulement sur données neuves)
};

class XYView : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit XYView(SubdestrucktProcessor& p) : proc_(p) {}
  void refresh();
  bool effectiveShown() const { return eff_; }  // G-03a (RG-OFF) : point Effective dessiné
  void paint(juce::Graphics&) override;
  juce::String sourceText() const;  // source affichée (B2-06, TEL-SRC)

 private:
  SubdestrucktProcessor& proc_;
  float bx_ = 0, by_ = 0, ex_ = 0, ey_ = 0, z_ = 0;
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  int nx_ = 1, ny_ = 1;
  bool fresh_ = false;  // au moins un rafraîchissement fait (premier rendu toujours invalidé)
  bool eff_ = true;     // G-03a : point Effective montré (REACTIVE) ; OFF : base seule
};

class NetworkView : public juce::Component, public sbd::r2::HudMountOwner {
 public:
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }

 public:
  explicit NetworkView(SubdestrucktProcessor& p) : proc_(p) {}
  void refresh();
  bool activityShown() const { return act_; }  // G-03a (RG-OFF) : profondeurs effectives et fondus dessinés
  void paint(juce::Graphics&) override;
  juce::String sourceText() const;  // source affichée (B2-06, TEL-SRC)
  // DB2-12 option B (clause A-4, approuvée d'avance) : cadre 0.4.1 plat pour le panneau pleine page de l'ENGINEERING
  // (ENG-0), jusqu'à R2-E ; le moniteur de la PERFORMANCE garde la monture R1
  void setFlatMount(bool f) {
    flat_ = f;
    repaint();
  }
  bool flatMount() const { return flat_; }

 private:
  SubdestrucktProcessor& proc_;
  std::vector<Route> routes_;
  sbd::r2::HudMountCache mount_;  // monture gardée en image (C-07, GC-01)
  std::array<float, kMaxRoutes> depth_{}, gain_{};
  bool flat_ = false;
  bool act_ = true;  // G-03a : profondeurs effectives et fondus (REACTIVE) ; OFF : profondeurs configurées
};

// Moniteur commutable Scope / Spectre / XY / Réseau.
// Sélecteur de mode (M21) : SYNAPTIC TRACK en segments (une sélection, pas une action) ; navigation sans écriture
class ModeSelector : public juce::Component {
 public:
  ModeSelector();
  std::function<void(int)> onChange;
  void setIndex(int k);
  int index() const { return index_; }
  bool listMode() const;    // R2-C : liste R1 quand les libellés ne tiennent pas, même en segments proportionnels
  bool fittedMode() const;  // R2-C : segments proportionnels au libellé
  juce::Rectangle<float> segmentBox(int k) const;
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseMove(const juce::MouseEvent&) override;
  void mouseExit(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  sbd::r2::TrackView view() const;
  int index_ = 0, hover_ = -1;
};

class MonitorPanel : public juce::Component {
 public:
  explicit MonitorPanel(SubdestrucktProcessor& p);
  void refresh();
  void resized() override;
  void paint(juce::Graphics&) override;
  ModeSelector& selector() { return modes_; }
  void setWatch(const TelemetryWatch* w) { scope_.setWatch(w); }

 private:
  void show(int k);
  ModeSelector modes_;
  ScopeView scope_;
  XYView xy_;
  NetworkView net_;
  int mode_ = 0;
};

}  // namespace sbd::ui
