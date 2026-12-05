// R2-S (étape 7, ENGINEERING) : mots et disposition validés par le propriétaire le 2026-12-05 à 12 h 15, lus par les bancs
// existants. Chaque reprise suit un mot ou une disposition validés ; aucune exigence n'est abaissée (registre :
// docs/ARCH-UI-04-R2/S-ENGINEERING/S-REPRISES-DES-BANCS.csv). Depuis le ménage du code (décision du propriétaire du
// 2026-12-05), l'ancienne ENGINEERING n'existe plus : ces aides ne connaissent que la nouvelle.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <functional>
#include <utility>
#include <vector>

#include "ui/Components.h"

namespace sbd::s7 {

// clés des lignes de DIAGNOSTICS : ancien mot -> mot validé (S-NOUVEAUX-TEXTES.csv) ; les autres clés sont inchangées
inline juce::String diagKey(const juce::String& old) {
  static const std::pair<const char*, const char*> map[] = {{"Build", "Version"},
                                                            {"host / engine Fs", "Sample rate"},
                                                            {"T2 (D)", "Feedback delay"},
                                                            {"Network FM", "FM network drawing"},
                                                            {"Network CROSS", "CROSS network drawing"},
                                                            {"Network MOD", "MODULATION drawing"},
                                                            {"Network view", "Network drawing"},
                                                            {"Non-finite", "Invalid values reset"},
                                                            {"Guard +30 dBFS", "Output guard (+30 dBFS)"},
                                                            {"PM bound", "FM depth limit"},
                                                            {"ELP +24 dBFS", "Soft clip (+24 dBFS)"},
                                                            {"TA log", "Authorizations"},
                                                            {"Message", "Last message"}};
  for (const auto& [a, b] : map)
    if (old == a) return juce::String(b);
  return old;
}

// libellés de commandes renommées (mots validés ; mêmes commandes, même identifiant, même action : S-SAME-01)
inline juce::String opName(const juce::String& old) {
  if (old == "RESET") return "BACK TO START";
  if (old == "COMMIT") return "KEEP";
  if (old == "LEARN TARGET") return "LEARN";
  if (old == "CAPTURE") return "CAPTURE NOW";
  return old;
}

// tables de DIAGNOSTICS : ENGINE, SAFETY COUNTERS, STATE, PRESET DETAILS, SOUND FILES
inline int diagTables() { return 5; }

// afficheurs Diagnostic montrés sous root (dans l'ordre de l'arbre)
inline std::vector<sbd::ui::HudDisplay*> diagHuds(juce::Component& root) {
  std::vector<sbd::ui::HudDisplay*> out;
  std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
    if (auto* h = dynamic_cast<sbd::ui::HudDisplay*>(&c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic && c.isShowing()) out.push_back(h);
    for (auto* k : c.getChildren()) walk(*k);
  };
  walk(root);
  return out;
}

// lignes de toutes les tables de DIAGNOSTICS montrées sous root, dans l'ordre
inline std::vector<sbd::r2::DisplayData::Row> diagRows(juce::Component& root) {
  std::vector<sbd::r2::DisplayData::Row> rows;
  for (auto* h : diagHuds(root))
    for (const auto& r : h->data().rows) rows.push_back(r);
  return rows;
}

// ligne de coût de dessin d'une vue réseau dessinée : « 0.67 ms (mean 0.60, max 0.72) » (mot validé, une ligne par vue)
inline bool netDrawLine(const juce::String& v) { return v.contains(" ms (mean ") && v.contains(", max ") && v.endsWith(")"); }

// Inspector (décision du 2026-12-05, 12 h 15, « Oui (Recommandé) ») : ligne « NOW » au lieu de « EFFECTIVE » ; bloc
// technique réduit à automation et MIDI (cadences, chemin et StableID retirés de l'affichage, inchangés dans le moteur)
inline const char* effKey() { return "NOW"; }
// texte du bloc principal de l'Inspector (repérage) : ligne de la valeur effective
inline bool isInspectorInfo(const juce::String& text) { return text.contains("\nNOW "); }
// texte du bloc technique de l'Inspector (repérage) : celui qui commence par automation
inline bool isInspectorTech(const juce::String& text) { return text.startsWith("automation"); }
// lignes du bloc technique conformes : automation en premier, ni RATES, ni path, ni STABLE ID
inline bool inspectorTechOrder(const juce::String& text) {
  const auto lines = juce::StringArray::fromLines(text);
  const auto at = [&lines](const char* key) {
    for (int i = 0; i < lines.size(); ++i)
      if (lines[i].startsWithIgnoreCase(key)) return i;
    return -1;
  };
  return at("automation") == 0 && at("RATES") < 0 && at("path") < 0 && at("STABLE ID") < 0;
}

}  // namespace sbd::s7
