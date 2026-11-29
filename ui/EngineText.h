// SUBDESTRUCKT — UI — textes du moteur et du processeur traduits côté interface (ARCH-UI-04-R2-B2-05, EC-29 = A).
//
// Le moteur (source/) et le processeur (plugin/) sont sous DSP FINAL LOCK : leurs messages restent en français ASCII.
// L'interface les traduit à l'affichage, fragment par fragment, d'après la table générée ui/r2/EngineText.inc
// (B2-05-ENGINE-TEXT.csv, critère ENG-TEXT). Les parties variables (nombres, StableID, chemins, noms) passent telles
// quelles. Un fragment qui commence ou finit par une lettre n'est remplacé qu'entre deux limites de mot.
#pragma once

#include <juce_core/juce_core.h>

#include <string>
#include <utility>
#include <vector>

namespace sbd::ui {

// traduction d'un texte du moteur (fragments connus remplacés, reste conservé)
juce::String engineText(const juce::String& s);
inline juce::String engineText(const std::string& s) { return engineText(juce::String(s)); }
inline juce::String engineText(const char* s) { return engineText(juce::String(s)); }
// message d'état (barre, diagnostics) : traduction, première lettre en capitale
juce::String engineMessage(const std::string& s);
// table (français, anglais), dans l'ordre de la table générée
const std::vector<std::pair<std::string, std::string>>& engineTextTable();

}  // namespace sbd::ui
