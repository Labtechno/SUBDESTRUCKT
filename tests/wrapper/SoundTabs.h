// SUBDESTRUCKT — tests : onglet du SOUND DESIGN trouvé par son nom (R2-M). L'ancien SOUND DESIGN a trois onglets
// (ENGINES, PROCESS, MODULATION), le nouveau quatre (ENGINES, CROSS, PROCESS, MODULATION) : les bancs qui visent une page
// par son nom marchent avec les deux vues.
// Remise en ordre, phase 3 (adaptation déclarée) : depuis la décision du propriétaire du 2026-12-07 (« Dans sound design ,
// je veux un onglet pour la wavetable et un onglet pour la fm »), les onglets sont WAVETABLE, FM, CROSS, PROCESS,
// MODULATION et MATRIX. Un banc qui visait une page par son ancien rang doit la viser par son nom.
#pragma once

#include "ui/MainEditor.h"

namespace sbd::testsupport {

// index de l'onglet du SOUND DESIGN dont le nom est `name` ; -1 s'il n'existe pas
inline int soundTab(sbd::ui::MainEditor& m, const juce::String& name) {
  for (int t = 0; t < m.numTabs(1); ++t) {
    const auto n = m.contextName(1, t, 0).fromFirstOccurrenceOf("/ ", false, false).upToFirstOccurrenceOf(" /", false, false).trim();
    if (n == name) return t;
  }
  return -1;
}

// onglet de l'ancien numérotage (0 ENGINES, 1 PROCESS, 2 MODULATION) traduit pour la vue montée
inline int soundTabOld(sbd::ui::MainEditor& m, int oldTab) {
  static const char* kOld[3] = {"ENGINES", "PROCESS", "MODULATION"};
  if (oldTab < 0 || oldTab > 2) return oldTab;
  const int t = soundTab(m, kOld[oldTab]);
  return t >= 0 ? t : oldTab;
}

}  // namespace sbd::testsupport
