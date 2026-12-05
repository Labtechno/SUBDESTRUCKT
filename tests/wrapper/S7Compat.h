// R2-S (étape 7, ENGINEERING) : reprises déclarées des bancs existants pour la nouvelle ENGINEERING (validée par le
// propriétaire le 2026-12-05 à 12 h 15). Chaque reprise suit un mot ou une disposition validés ; aucune exigence n'est
// abaissée (registre : docs/ARCH-UI-04-R2/S-ENGINEERING/S-REPRISES-DES-BANCS.csv).
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include <utility>
#include <vector>

#include "ui/Components.h"

namespace sbd::s7 {

// nouvelle ENGINEERING allumée dans les éditeurs construits ensuite (en service, ou simulation des bancs)
inline bool on() { return sbd::ui::eng7Enabled(); }

// clés des lignes de DIAGNOSTICS : ancien mot -> mot validé (S-NOUVEAUX-TEXTES.csv) ; interrupteur éteint : inchangé
inline juce::String diagKey(const juce::String& old) {
  if (!on()) return old;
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
  if (!on()) return old;
  if (old == "RESET") return "BACK TO START";
  if (old == "COMMIT") return "KEEP";
  if (old == "LEARN TARGET") return "LEARN";
  if (old == "CAPTURE") return "CAPTURE NOW";
  return old;
}

// tables de DIAGNOSTICS visibles : une avant R2-S ; cinq après (ENGINE, SAFETY COUNTERS, STATE, PRESET DETAILS, SOUND FILES)
inline int diagTables() { return on() ? 5 : 1; }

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

// valeur de la ligne de DIAGNOSTICS de clé (ancien mot), ou vide
inline juce::String diagValue(juce::Component& root, const juce::String& oldKey, bool* found = nullptr) {
  const auto k = diagKey(oldKey);
  for (const auto& r : diagRows(root))
    if (r.key == k) {
      if (found != nullptr) *found = true;
      return r.value;
    }
  if (found != nullptr) *found = false;
  return {};
}

// ligne de coût de dessin d'une vue réseau (dessinée au moins une fois) : « last … · mean … · max … ms » avant R2-S ;
// « 0.67 ms (mean 0.60, max 0.72) » après (mot validé, une ligne par vue dessinée)
inline bool netDrawLine(const juce::String& v) { return on() ? v.contains(" ms (mean ") && v.contains(", max ") && v.endsWith(")") : v.startsWith("last "); }

// Inspector (décision du 2026-12-05, 12 h 15, « Oui (Recommandé) ») : ligne « NOW » au lieu de « EFFECTIVE » ; bloc
// technique réduit à automation et MIDI (cadences, chemin et StableID retirés de l'affichage, inchangés dans le moteur)
inline const char* effKey() { return on() ? "NOW" : "EFFECTIVE"; }
// texte du bloc principal de l'Inspector (repérage) : ligne de la valeur effective
inline bool isInspectorInfo(const juce::String& text) { return on() ? text.contains("\nNOW ") : text.contains("EFFECTIVE"); }
// texte du bloc technique de l'Inspector (repérage) : avant R2-S, celui qui finit par STABLE ID ; après, celui qui commence
// par automation
inline bool isInspectorTech(const juce::String& text) { return on() ? text.startsWith("automation") : text.contains("STABLE ID"); }
// lignes du bloc technique conformes : automation en premier ; avant R2-S, puis RATES, path et STABLE ID en dernier ;
// après, aucune de ces trois lignes
inline bool inspectorTechOrder(const juce::String& text) {
  const auto lines = juce::StringArray::fromLines(text);
  const auto at = [&lines](const char* key) {
    for (int i = 0; i < lines.size(); ++i)
      if (lines[i].startsWithIgnoreCase(key)) return i;
    return -1;
  };
  const int au = at("automation"), ra = at("RATES"), pa = at("path"), sid = at("STABLE ID");
  if (on()) return au == 0 && ra < 0 && pa < 0 && sid < 0;
  return au == 0 && ra > au && pa == ra + 1 && sid == pa + 1 && sid == lines.size() - 1;
}

}  // namespace sbd::s7
