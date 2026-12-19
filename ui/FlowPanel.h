// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03b) — SIGNAL FLOW de production (SOUND DESIGN › PROCESS), forme validée par le
// propriétaire en G-02. Monture OpticalDisplay (titre, prise, natures selon le mode) et peintre ui/r2/R2Flow. La
// structure (monture, blocs, textes, états, SRC) est gardée en image et redessinée au changement de structure, d'état,
// de mode ou de taille ; au jeu, seules les zones des éléments d'activité qui changent sont invalidées. Mode OFF
// (préférence de l'ordinateur) : aucune couche d'activité. Éditeur masqué : tick() n'est pas appelé (G-03a, TEL-04).
#pragma once
#include <cstdint>
#include <functional>
#include <vector>

#include "ui/Components.h"
#include "ui/FlowReader.h"
#include "ui/r2/R2Flow.h"
#include "ui/r2/R2Hud.h"

namespace sbd::ui {

class FlowPanel : public OpticalDisplay, public sbd::r2::HudMountOwner {
 public:
  FlowPanel(UiContext& ctx, juce::String title, juce::String tap);
  void setFullChain(std::function<void(int)> open);
  void tick();  // une lecture et une comparaison par rafraîchissement (onglet PROCESS affiché)
  void paint(juce::Graphics&) override;
  void resized() override;
  void releaseMountCache() override { cache_.release(); }
  bool holdsMountCache() const override { return cache_.holdsImage(); }
  // tests (RG-FLOW, RG-COST-P) : scène et données affichées, invalidations du dernier rafraîchissement
  const sbd::r2::flow::Scene& scene() const { return scene_; }
  const sbd::r2::flow::Data& data() const { return data_; }
  int fullRepaints() const { return full_; }
  int zoneRepaints() const { return zones_; }
  const std::vector<juce::Rectangle<int>>& lastZones() const { return lastZones_; }
  // R2-M (M-3, INC-15) : étages cliquables (FLT, DST1, DST2 des trois chaînes). Sans rappel (SOUND DESIGN en service),
  // un clic ne fait rien, comme avant. stage = chaîne x 3 + étage (0 FLT, 1 DST1, 2 DST2) ; chaînes 0 WT, 1 FM, 2 GLOBAL.
  std::function<void(int stage)> onStageClick;
  int stageAt(juce::Point<float> p) const;
  juce::Rectangle<float> stageBox(int stage) const;  // vide si l'étage n'est pas dessiné
  void mouseMove(const juce::MouseEvent&) override;
  void mouseDown(const juce::MouseEvent&) override;

 private:
  void rebuild(bool force);
  std::array<juce::TextButton,3> open_;
  struct StageButton final : juce::TextButton {
    void paintButton(juce::Graphics& g,bool,bool) override {
      if (hasKeyboardFocus(false)) {
        g.setColour(juce::Colours::white);
        g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(3),5,1.5f);
      }
    }
  };
  std::array<StageButton,9> type_;
  bool fullChain_=false;
  UiContext& ctx_;
  FlowReader reader_;
  sbd::r2::flow::Data data_;
  sbd::r2::flow::Scene scene_;
  sbd::r2::flow::Mode mode_ = sbd::r2::flow::Mode::Reactive;
  std::uint64_t staticSig_ = 0;
  juce::String staticKey_;
  sbd::r2::HudMountCache cache_;  // structure gardée en image (monture comprise)
  int full_ = 0, zones_ = 0;
  std::vector<juce::Rectangle<int>> lastZones_;
  bool built_ = false;
  bool workflow_ = false;
};

}  // namespace sbd::ui
