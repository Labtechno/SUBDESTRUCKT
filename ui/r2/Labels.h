// SUBDESTRUCKT — ARCH-UI-04-R2-B2 — table des alias d'affichage (nomenclature R1, LAB-A08 ; OD-18). Générée par
// tools/gen_ui_labels.py depuis docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv (ui/r2/Labels.inc, --check).
// Une entrée par occurrence. Seules les entrées « validées » peuvent être appliquées : lexique P1 (LAB-A08), puis les
// décisions de la validation groupée B2-04 (DB2-03, addendum B2-00-ADDENDUM-B2-04-APPLICATION.md §4). Les noms hôtes du
// registre ne changent pas (INV-02) : ce sont des alias d'affichage, jamais transmis à l'hôte.
#pragma once
#include <map>
#include <string>
#include <vector>

namespace sbd::ui::labels {

struct Entry {
  const char* ref;        // StableID ou référence hors registre (sans suffixe d'occurrence)
  int occurrence;         // rang d'occurrence de l'emplacement (1 pour la première)
  int option;             // indice d'option d'une liste (0..n-1), -1 pour le libellé d'une commande
  const char* location;   // emplacement (espace / plaque / contexte) tel que mesuré par PT-02
  const char* shortLabel; // sérigraphie courte proposée ou validée (UTF-8)
  const char* fullName;   // nom complet (Inspector, infobulle)
  const char* priority;   // P1, P2, P3
  bool validated;         // alias validé (P1, LAB-A08 ; puis validation groupée B2-04)
  const char* family;     // famille graphique de la nomenclature (NEXUS S, PLASMA V, NEURAL, SYNAPTIC TRACK, Titre...)
  const char* current;    // libellé de production actuel de l'occurrence (0.4.1, relevé R2-A)
};

inline const std::vector<Entry>& table() {
  static const std::vector<Entry> t{
#define SBD_UI_LABEL(ref, occ, opt, loc, lab, full, prio, val, fam, cur) Entry{ref, occ, opt, loc, lab, full, prio, val != 0, fam, cur},
#include "ui/r2/Labels.inc"
#undef SBD_UI_LABEL
  };
  return t;
}

namespace detail {
inline std::string key(const std::string& ref, const std::string& family, int option, const std::string& current) {
  return ref + '\x1f' + family + '\x1f' + std::to_string(option) + '\x1f' + current;
}
inline std::string keyRef(const std::string& ref, const std::string& family, int option) {
  return ref + '\x1f' + family + '\x1f' + std::to_string(option);
}
// Index en lecture seule, construit une fois (aucun état mutable après l'initialisation ; INT-21 vise les peintres).
struct Index {
  std::map<std::string, const Entry*> exact;  // (référence, famille, option, libellé actuel) -> entrée validée
  std::map<std::string, const Entry*> unique; // (référence, famille, option) -> entrée, si unique dans la table
  Index() {
    std::map<std::string, int> count;
    for (const auto& e : table()) ++count[keyRef(e.ref, e.family, e.option)];
    // deux passes : l'entrée canonique d'abord, puis les variantes d'emplacement, qui priment à clé égale (cas du Core :
    // « X · WT→FM », « Y · FM→WT », « Z · CROSS LVL » sont les libellés de l'occurrence, l'entrée canonique décrit le paramètre)
    for (int pass = 0; pass < 2; ++pass)
      for (const auto& e : table()) {
        if (!e.validated || (pass == 0) != (e.occurrence == 1)) continue;
        exact[key(e.ref, e.family, e.option, e.current)] = &e;
      }
    for (const auto& e : table())
      if (e.validated && count[keyRef(e.ref, e.family, e.option)] == 1) unique[keyRef(e.ref, e.family, e.option)] = &e;
  }
};
inline const Index& index() {
  static const Index ix;
  return ix;
}
}  // namespace detail

// Alias validé d'une occurrence (B2-04) : référence (StableID ou référence hors registre), famille graphique de la
// nomenclature, indice d'option (-1 : libellé de commande) et libellé de production actuel. Appariement exact sur le
// libellé actuel ; à défaut, entrée unique de la référence dans cette famille et pour cette option. Renvoie nullptr si
// l'occurrence n'est pas validée : le libellé actuel est alors conservé (aucune application silencieuse).
inline const char* validatedAlias(const std::string& ref, const std::string& family, int option, const std::string& current, bool uniqueFallback = true) {
  const auto& ix = detail::index();
  if (auto it = ix.exact.find(detail::key(ref, family, option, current)); it != ix.exact.end()) return it->second->shortLabel;
  if (!uniqueFallback) return nullptr;
  if (auto it = ix.unique.find(detail::keyRef(ref, family, option)); it != ix.unique.end()) return it->second->shortLabel;
  return nullptr;
}

// Nom complet validé (colonne « Nom complet (Inspector, infobulle) ») de l'entrée unique d'une référence hors registre dans
// sa famille ; "" si la référence n'a pas d'entrée validée unique. Sert de nom accessible ou d'infobulle quand le libellé
// R1 est plus court que le texte qu'il remplace.
inline const char* fullName(const std::string& ref, const std::string& family) {
  const auto& ix = detail::index();
  if (auto it = ix.unique.find(detail::keyRef(ref, family, -1)); it != ix.unique.end()) return it->second->fullName;
  return "";
}

// Texte affiché : alias validé, sinon le libellé actuel inchangé.
inline std::string display(const std::string& ref, const std::string& family, int option, const std::string& current, bool uniqueFallback = true) {
  const char* a = validatedAlias(ref, family, option, current, uniqueFallback);
  return a != nullptr ? std::string(a) : current;
}

}  // namespace sbd::ui::labels
