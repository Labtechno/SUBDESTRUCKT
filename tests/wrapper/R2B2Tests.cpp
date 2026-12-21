// SUBDESTRUCKT — ARCH-UI-04-R2-B2 : tests de la fondation R1 (B2-02), exécutés par subdestruckt_wrapper_tests.
// Critères (enregistrés avant mesure, docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-TEST-PLAN.md §4) :
//  ID-UNIQ    registre des identifiants de composants (OD-01) : 782 identifiants param:<StableID> et registre généré
//             action: / state: / nav: (ajout seul) uniques, bien formés (ASCII, schéma ID-02), sans collision d'espèce
//  LBL-TABLE  table des alias d'affichage générée depuis la nomenclature R1 : 2 214 occurrences (dont 537 options de liste
//             indexées 0..n-1), chaque référence paramétrique désigne un StableID du registre. Validation : 324 P1 (LAB-A08)
//             jusqu'à B2-04 ; depuis la validation groupée B2-04 (DB2-03, addendum B2-04 §4, étape 2), les 2 214 occurrences
//             sont validées, dont 23 amendées (B2-04-AMENDMENTS.csv) ; les 18 options de type Z, en arrêt ciblé (Z-NAMES)
//             jusqu'à DB2-13 = A (2026-11-29), le sont aussi ; libellés non vides, sauf les trois unités validées
//             sans affichage (units.pos, units.lin, units.bip ; D-7, NAM-11)
#include <juce_core/juce_core.h>

#include <array>
#include <fstream>
#include <set>
#include <string>

#include "TestKit.h"
#include "core/Parameters.h"
#include "core/WtAssets.h"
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
    // Trois témoins indépendants, ordre compris. Un zéro après chaque champ.
    std::string prefix, suffix, navigation;
    int reg = 0;
    for (const char* r : ui::ids::registered()) {
      const juce::String id(r);
      bad += (ui::ids::isWellFormed(id) && !id.startsWith("param:")) ? 0 : 1;
      dup += all.insert(id.toStdString()).second ? 0 : 1;
      auto& bytes = reg < 74 ? prefix : reg < 143 ? suffix : navigation;
      bytes.append(r).push_back(0);
      ++reg;
    }
    const bool ok = params == 788 && kNumSoundParams == 735 && reg == 74 + 69 + 8
                    && sha256Hex(navigation.data(), navigation.size()) == "a85ec7b6c02300270538df23c60e5039bbf7290889782f656433814db7322f32"
                    && sha256Hex(prefix.data(), prefix.size()) == "f7ff1db2bee9f18632da0a2bafe34bf8e58aa10113ae504f919330f87e329cea"
                    && sha256Hex(suffix.data(), suffix.size()) == "d44f8a1ef72f40724a6a1e4024ce36e78305295a85ddd2d7463114bf1be63d96"
                    && !ui::ids::isRegistered("nav:space/tensor")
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
    std::string prefix, previous, suffix, wavetable, fm, cross, process, processA5, modulation;
    int modControls=0,modOptions=0;
    int processControls=0,processOptions=0;
    int crossControls=0,crossOptions=0;
    int fmControls = 0, fmOptions = 0;
    int wtOptions = 0, wtTitles = 0, wtControls = 0;
    int renamedLocations = 0, renamedNames = 0, renamedRows = 0;
    int beforeOptions = 0, t5Options = 0, t5Commands = 0, variants = 0, other = 0, invalid = 0;
    std::set<std::string> keys;
    for (const auto& e : ui::labels::table()) {
      ++n;
      // Tous les champs, dont la priorité, la famille, l'indice, le statut,
      // la légende de production et le numéro de variante de chaque entrée.
      const std::array<std::string, 10> fields{e.ref, std::to_string(e.occurrence),
               std::to_string(e.option), e.location, e.shortLabel, e.fullName, e.priority,
               e.validated ? "1" : "0", e.family, e.current};
      if (n <= 3187) {
        auto& bytes = n <= 2957 ? prefix : suffix;
        for (const auto& field : fields) bytes.append(field).push_back(0);
        if (n <= 2957) {
          // A1. Reconstituer le préfixe antérieur sans modifier les clés ni les alias courts.
          auto original = fields;
          constexpr const char* old[]{"ENV WT", "ENV FM", "ENV AUX1", "ENV AUX2"};
          for (size_t column : {3u, 5u}) {
            auto& text = original[column];
            for (int j = 0; j < 4; ++j) {
              const auto label = "ENV " + std::to_string(j + 1);
              const auto at = text.find(label);
              if (at != std::string::npos) text.replace(at, label.size(), old[j]);
            }
          }
          renamedLocations += original[3] != fields[3];
          renamedNames += original[5] != fields[5];
          renamedRows += original != fields;
          for (const auto& field : original) previous.append(field).push_back(0);
        }
      } else if (n == 3188) {
        const std::array<std::string, 10> expected{"tensor.enabled", "1", "-1", "TENSOR / TRANSPORT (T5b)",
                "TENSOR", "TENSOR On/Off", "P2", "1", "NEURAL CELL", "TENSOR"};
        if (n != 3188 || fields != expected) ++invalid;
      } else if(n>4098) {
        const int j=n-4099;
        const bool command=j<6, perf=j>=9;
        const int ch=command?j/2:j%3;
        const std::string group=ch==0?"wt":ch==1?"fm":"gl";
        const std::string key="flt."+group+(command?(j%2?".shift":".vowel"):".type");
        const std::string label=command?(j%2?"SHIFT":"VOWEL"):(perf?"F5 FORMANT":"Formant");
        const std::string full=command?std::string("FLT ")+(ch==0?"WT":ch==1?"FM":"GLOBAL")+(j%2?" Shift":" Vowel"):"F5 Formant";
        const std::array<std::string,10> expected{key,perf?"1":"6",command?"-1":"5",
          perf?"SOUND DESIGN / TRAITEMENTS":"SOUND DESIGN / PROCESS (U1 A5)",label,full,"P2","1",
          command?"NEXUS Micro":perf?"SYNAPTIC TRACK":"SYNAPTIC TRACK (U1)",perf?full:label};
        const auto* alias=ui::labels::validatedAlias(e.ref,e.family,e.option,e.current,false);
        if(j>=12 || fields!=expected || !stable.count(key) || !alias || label!=alias ||
           !keys.insert(ui::labels::detail::key(e.ref,e.family,e.option,e.current)).second) ++invalid;
      } else {
        const bool isFm = n > 3288, isCross = n > 3444, isProcess = n > 3498, isMod=n>3900;
        for (const auto& field : fields) (isMod ? modulation : isProcess ? process : isCross ? cross : isFm ? fm : wavetable).append(field).push_back(0);
        const auto key = ui::labels::detail::key(e.ref, e.family, e.option, e.current);
        const auto* label = ui::labels::validatedAlias(e.ref, e.family, e.option, e.current, false);
        if (!keys.insert(key).second || !label || std::string(label) != e.shortLabel || !e.validated) ++invalid;
        if (stable.count(e.ref)) {
          if (isMod) {
            if (std::string(e.location)!="SOUND DESIGN / MODULATION (U1 A6)") ++invalid;
            ++(e.option >= 0 ? modOptions : modControls);
          } else if (isProcess) {
            if (std::string(e.location)!="SOUND DESIGN / PROCESS (U1 A5)") ++invalid;
            ++(e.option >= 0 ? processOptions : processControls);
            auto original=fields;
            const juce::String key5(e.ref);
            const bool type=key5.endsWith(".type"), model=key5.endsWith(".modal");
            const bool fb=key5.endsWith(".d2.fb_mode");
            const bool filter=key5.startsWith("flt.");
            if(e.option<0) {
              if((filter && type) || model || fb)original[8]="WAVETABLE DETENT";
              if(model)original[4]=original[9]="MODAL";
            } else if(type || model || fb) {
              const juce::String full(e.fullName);
              const auto name=type ? (filter ? full.upToFirstOccurrenceOf(" ",false,false).toUpperCase() : full)
                                   : full.toUpperCase();
              original[4]=original[9]=name.toStdString();
            }
            for(const auto& part:original)processA5.append(part).push_back(0);
          } else if (isCross) {
            if (std::string(e.location).find("(U1 A4)") == std::string::npos) ++invalid;
            ++(e.option >= 0 ? crossOptions : crossControls);
          } else if (isFm) {
            if (std::string(e.location).find("(U1 A3)") == std::string::npos) ++invalid;
            ++(e.option >= 0 ? fmOptions : fmControls);
          } else if (e.option >= 0) ++wtOptions;
          else ++wtControls;
        } else if (std::string(e.family) == "Titre") ++wtTitles;
        else ++invalid;
      }
      if (n <= 2957) beforeOptions += e.option >= 0;
      else if (n <= 3188) {
        const std::string ref = e.ref;
        const auto key = ui::labels::detail::key(ref, e.family, e.option, e.current);
        const auto* label = ui::labels::validatedAlias(ref, e.family, e.option, e.current, false);
        if (!keys.insert(key).second || !label || std::string(label) != e.shortLabel ||
            !e.validated || (n <= 3187 && std::string(e.location).find("(T5)") == std::string::npos)) ++invalid;
        if (stable.count(ref)) {
          if (e.option >= 0) ++t5Options;
          else if (e.occurrence == 1) ++t5Commands;
          else ++variants;
        } else {
          ++other;
          if (ref != "space.tensor" && ref.rfind("t5.", 0) != 0) ++invalid;
        }
      }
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
                                     ref.rfind("units.", 0) == 0 || ref.rfind("t5.", 0) == 0 || ref == "space.tensor";
      unknownParam += (!looksParam && !nonParamNamespace && ref.find(':') == std::string::npos && ref.find("choice") == std::string::npos &&
                       ref.find('=') == std::string::npos && ref.find('/') == std::string::npos && ref.find('[') == std::string::npos)
                          ? 1
                          : 0;
    }
    const bool ok = n == 2214 + 2 + kAddsK + kAddsM + kAddsMM4 + kAddsT + 230 + 1 + 100 + 156 + 54 + 402 + 198 + 12 && addsR2C == 2 && addsR2K == kAddsK && addsR2M == kAddsM && addsMM4 == kAddsMM4 &&
                    addsR2T == kAddsT && validated == n && validatedP1 == 324 + 2 + kAddsKP1 + kAddsMP1 &&
                    validatedP2P3 == 1890 + kAddsKOther + kAddsMOther + kAddsMM4 + kAddsT + 230 + 1 + 100 + 156 + 54 + 402 + 198 + 12 && held == 0 && heldOther == 0 && empty == 0 &&
                    emptyUnits == 3 && paramRefs > 0 && beforeOptions == 537 && options == 641 + 63 + 106 + 14 + 296 + 159 + 6 &&
                    modControls==39 && modOptions==159 && sha256Hex(modulation.data(),modulation.size())=="089ed39b5abb472400d1cb16497ffe8b7d1697dd44d734c57db6671e878d169c" &&
                    processControls==106 && processOptions==296 && sha256Hex(process.data(),process.size())=="9345edfee6b28b56cab2cfb241cec46d61268ff1b6f40be345369fa9c1ffe0ee" &&
                    sha256Hex(processA5.data(),processA5.size())=="9ab734028f47d4a0bf9ecb62070e136b5d2f1e9a4287382af7b682b7df382a67" &&
                    crossControls==40 && crossOptions==14 && sha256Hex(cross.data(),cross.size())=="b010b916093acaaa55f54185f2369b9fc56c806083b710d9e3bec8a3d3c3372b" &&
                    fmOptions == 106 && fmControls == 50 && sha256Hex(fm.data(), fm.size()) == "64a46c123abc48ad9bd73a1aa876e1df15fe2d6a8dade692a630a8961292c5f8" &&
                    wtOptions == 63 && wtControls == 29 && wtTitles == 8 &&
                    sha256Hex(wavetable.data(), wavetable.size()) == "e908b21f85913a0f5e18a4522a7112c1feb9b15c06290bca2390bd5e4e8596f3" &&
                    t5Commands == 47 && variants == 6 && t5Options == 104 && other == 74 && invalid == 0 &&
                    renamedRows == 313 && renamedLocations == 265 && renamedNames == 131 &&
                    sha256Hex(prefix.data(), prefix.size()) == "aef60266b8784c69af4847d60c397da766ac19fc8b2808ba82f8a0b35e47e37f" &&
                    sha256Hex(previous.data(), previous.size()) == "ad4a1c55b6cdc0ac9aa98aa5488828ceaa4a911a5e31276eaf6a2abf7edbadfd" &&
                    sha256Hex(suffix.data(), suffix.size()) == "ef6476bc6e25890f6cc10d81c0bbd75a7b54a44b55bc7864eb3ae8aa264597d4";
    TK_CHECK(ok);
    tk::result("LBL-TABLE", ok, "table des libelles : %d occurrences (R1 2214 + ajouts R2-C %d + ajouts R2-K %d + ajouts R2-M %d + ajouts MM-4 %d + ajouts R2-T %d + T5 %d commandes, %d variantes, %d options, %d autres, U1 WT %d commandes, %d options, %d titres, FM %d commandes et %d options, CROSS 40 commandes et 14 options, %d invalides) dont %d options de liste, %d validees (P1 %d, P2/P3 %d, validation groupee B2-04), en arret cible %d "
               "(options de type Z ; autres %d), vides ou mal indexees %d, unites validees sans affichage %d, references parametriques %d, references non resolues (information) %d",
               n, addsR2C, addsR2K, addsR2M, addsMM4, addsR2T, t5Commands, variants, t5Options, other, wtControls, wtOptions, wtTitles, fmControls, fmOptions, invalid, options, validated, validatedP1, validatedP2P3, held, heldOther, empty, emptyUnits, paramRefs, unknownParam);
  }
}
