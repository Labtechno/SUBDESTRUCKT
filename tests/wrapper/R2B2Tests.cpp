// SUBDESTRUCKT — ARCH-UI-04-R2-B2 : tests de la fondation R1 (B2-02), exécutés par subdestruckt_wrapper_tests.
// Critères (enregistrés avant mesure, docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-TEST-PLAN.md §4) :
//  ID-UNIQ    registre des identifiants de composants (OD-01) : 781 identifiants param:<StableID> et registre généré
//             action: / state: / nav: (ajout seul) uniques, bien formés (ASCII, schéma ID-02), sans collision d'espèce
//  LBL-TABLE  table des alias d'affichage générée depuis la nomenclature R1 : 2 214 occurrences (dont 537 options de liste
//             indexées 0..n-1), chaque référence paramétrique désigne un StableID du registre. Validation : 324 P1 (LAB-A08)
//             jusqu'à B2-04 ; depuis la validation groupée B2-04 (DB2-03, addendum B2-04 §4, étape 2), les 2 214 occurrences
//             sont validées, dont 23 amendées (B2-04-AMENDMENTS.csv) ; les 18 options de type Z, en arrêt ciblé (Z-NAMES)
//             jusqu'à DB2-13 = A (2026-11-29), le sont aussi ; libellés non vides, sauf les trois unités validées
//             sans affichage (units.pos, units.lin, units.bip ; D-7, NAM-11)
#include <juce_core/juce_core.h>

#include <fstream>
#include <set>
#include <string>

#include "TestKit.h"
#include "core/Parameters.h"
#include "ui/r2/ComponentIds.h"
#include "ui/r2/Labels.h"

using namespace sbd;

void testR2B2Foundation() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-02 : fondation R1 (identifiants, libelles)]\n");
  // ID-UNIQ
  {
    std::set<std::string> all;
    std::ifstream fixture("tests/core/expected_param_ids.txt");
    std::vector<std::string> order;
    std::string line;
    while (std::getline(fixture, line))
      if (!line.empty() && line[0] != '#') order.push_back("param:" + line.substr(0, line.find_first_of(" \t\r")));
    int bad = 0, dup = 0, params = 0;
    for (int i = 0; i < kNumParams; ++i) {
      const auto id = ui::ids::param(static_cast<ParamId>(i));
      bad += ui::ids::isWellFormed(id) && order.size() == kNumParams && id.toStdString() == order[static_cast<size_t>(i)] ? 0 : 1;
      dup += all.insert(id.toStdString()).second ? 0 : 1;
      ++params;
    }
    int reg = 0;
    for (const char* r : ui::ids::registered()) {
      const juce::String id(r);
      bad += (ui::ids::isWellFormed(id) && !id.startsWith("param:")) ? 0 : 1;
      dup += all.insert(id.toStdString()).second ? 0 : 1;
      ++reg;
    }
    const bool ok = params == 781 && kNumSoundParams == 735 && reg == 74
                    && bad == 0 && dup == 0 && ui::ids::isRegistered("action:bar.panic") &&
                    ui::ids::isRegistered("action:bar.authorize") && ui::ids::isRegistered("action:bar.drone") &&
                    !ui::ids::isWellFormed("PANIC") && !ui::ids::isWellFormed("action:Bar.Panic");
    TK_CHECK(ok);
    tk::result("ID-UNIQ", ok, "identifiants : %d param + %d registre, mal formes ou hors ordre %d, doublons %d", params, reg, bad, dup);
  }
  // LBL-TABLE
  {
    std::set<std::string> stable;
    for (int i = 0; i < kNumParams; ++i) stable.insert(paramSpec(static_cast<ParamId>(i)).stableId);
    int n = 0, validated = 0, validatedP1 = 0, validatedP2P3 = 0, empty = 0, emptyUnits = 0, paramRefs = 0, unknownParam = 0, options = 0, held = 0, heldOther = 0;
    // R2-C : 2 occurrences ajoutées au référentiel R1 figé (C-PERFORMANCE/C-LABEL-ADDITIONS.csv : BALANCE et OUT GAIN en
    // NEXUS S, disposition COMPACT). Elles reprennent une référence et un libellé P1 déjà validés ; le générateur le vérifie.
    int addsR2C = 0, addsR2K = 0, addsR2M = 0, addsMM4 = 0, addsR2T = 0;
    // R2-K (K-7) : 66 occurrences de la nouvelle PERFORMANCE (K-PERFORMANCE-2/K-LABEL-ADDITIONS.csv : 9 P1, 57 P2), libellés
    // validés par le propriétaire le 2026-12-02 ; le générateur vérifie références, statut et unicité
    constexpr int kAddsK = 66, kAddsKP1 = 9, kAddsKOther = 57;
    constexpr int kAddsM = 630, kAddsMP1 = 89, kAddsMOther = 541;  // R2-M (M-6) : M-LABEL-ADDITIONS.csv, validé au basculement
    // MM-4 (adaptation déclarée) : 20 occurrences nouvelles, P2, validées par le propriétaire le 2026-12-04 à 11 h 27
    // (mm4/MM4-LABEL-ADDITIONS.csv : DELAY, RISE, SMOOTH, ONE SHOT des 4 LFO et les 4 boutons OPTIONS)
    constexpr int kAddsMM4 = 20;
    // R2-T (adaptation déclarée, T-REPRISES-DES-BANCS.csv) : 25 occurrences de la troisième PERFORMANCE, P2, validées par le
    // propriétaire le 2026-12-05 (T-PERFORMANCE-3/T-LABEL-ADDITIONS.csv : réglages du type choisi, FLT MIX, MOD TYPE, OP1 à
    // OP4 WAVE, CHAR MODE, FM VOLUME)
    constexpr int kAddsT = 25;
    for (const auto& e : ui::labels::table()) {
      ++n;
      addsR2C += std::string(e.location).find("(COMPACT)") != std::string::npos ? 1 : 0;
      addsR2K += std::string(e.location).find("(R2-K)") != std::string::npos ? 1 : 0;
      addsR2M += std::string(e.location).find("(R2-M)") != std::string::npos ? 1 : 0;
      addsMM4 += std::string(e.location).find("(MM-4)") != std::string::npos ? 1 : 0;
      addsR2T += std::string(e.location).find("(R2-T)") != std::string::npos ? 1 : 0;
      validated += e.validated ? 1 : 0;
      validatedP1 += (e.validated && std::string(e.priority) == "P1") ? 1 : 0;
      validatedP2P3 += (e.validated && std::string(e.priority) != "P1") ? 1 : 0;
      const std::string ref0(e.ref);
      if (!e.validated) {  // arrêt ciblé (B2-04-HOLDS.csv) : aucun depuis DB2-13 = A
        ++held;
        heldOther += ((ref0 == "wt.za.type" || ref0 == "wt.zb.type") && e.option >= 0) ? 0 : 1;
      }
      const bool unitWithoutDisplay = ref0 == "units.pos" || ref0 == "units.lin" || ref0 == "units.bip";
      const bool emptyLabel = juce::String::fromUTF8(e.shortLabel).isEmpty();
      emptyUnits += (emptyLabel && unitWithoutDisplay) ? 1 : 0;
      empty += ((emptyLabel && !unitWithoutDisplay) || e.occurrence < 1 || e.option < -1) ? 1 : 0;
      options += e.option >= 0 ? 1 : 0;
      const std::string ref(e.ref);
      const bool looksParam = stable.count(ref) > 0;
      paramRefs += looksParam ? 1 : 0;
      // une référence d'emplacement de paramètre (contenant un point et sans espace de nommage hors registre) doit exister
      const bool nonParamNamespace = ref.rfind("bar.", 0) == 0 || ref.rfind("perf.", 0) == 0 || ref.rfind("sound.", 0) == 0 ||
                                     ref.rfind("eng.", 0) == 0 || ref.rfind("inspector.", 0) == 0 || ref.rfind("state.", 0) == 0 ||
                                     ref.rfind("units.", 0) == 0;
      unknownParam += (!looksParam && !nonParamNamespace && ref.find(':') == std::string::npos && ref.find("choice") == std::string::npos &&
                       ref.find('=') == std::string::npos && ref.find('/') == std::string::npos && ref.find('[') == std::string::npos)
                          ? 1
                          : 0;
    }
    const bool ok = n == 2214 + 2 + kAddsK + kAddsM + kAddsMM4 + kAddsT && addsR2C == 2 && addsR2K == kAddsK && addsR2M == kAddsM && addsMM4 == kAddsMM4 &&
                    addsR2T == kAddsT && validated == n && validatedP1 == 324 + 2 + kAddsKP1 + kAddsMP1 &&
                    validatedP2P3 == 1890 + kAddsKOther + kAddsMOther + kAddsMM4 + kAddsT && held == 0 && heldOther == 0 && empty == 0 &&
                    emptyUnits == 3 && paramRefs > 0 && options == 537;
    TK_CHECK(ok);
    tk::result("LBL-TABLE", ok, "table des libelles : %d occurrences (R1 2214 + ajouts R2-C %d + ajouts R2-K %d + ajouts R2-M %d + ajouts MM-4 %d + ajouts R2-T %d) dont %d options de liste, %d validees (P1 %d, P2/P3 %d, validation groupee B2-04), en arret cible %d "
               "(options de type Z ; autres %d), vides ou mal indexees %d, unites validees sans affichage %d, references parametriques %d, references non resolues (information) %d",
               n, addsR2C, addsR2K, addsR2M, addsMM4, addsR2T, options, validated, validatedP1, validatedP2P3, held, heldOther, empty, emptyUnits, paramRefs, unknownParam);
  }
}
