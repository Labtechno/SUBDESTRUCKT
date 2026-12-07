// SUBDESTRUCKT — UI — ordre effectif des transformations Z de la WT, tel que le moteur l'applique (jamais idéalisé) ;
// restriction inter-domaines non arbitrée signalée (Z-CONTRACT §3 ter). Déclaration partagée par l'ancien et le nouveau
// SOUND DESIGN (R2-M) ; définition et textes dans ui/SoundDesignView.cpp (nomenclature M-1 rattachée à ce fichier).
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>

#include "ui/Components.h"

namespace sbd::ui {

int zDomain(int type);  // 0 spectral, 1 phase, 3 forme ; -1 : aucun

class ZOrderDisplay : public OpticalDisplay {
 public:
  explicit ZOrderDisplay(UiContext& c);
  void refresh();
  const juce::String& pipeline() const { return text_; }
  const juce::String& note() const { return note_; }
  void paint(juce::Graphics& g) override;

 private:
  UiContext& ctx_;
  juce::String text_, note_;
  std::array<juce::String, 4> stageText_{};
  juce::String slotText_, orderText_;
};

}  // namespace sbd::ui
