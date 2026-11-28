// SUBDESTRUCKT — ARCH-UI-04-R2-B2-04 : application de la nomenclature R1, exécutés par subdestruckt_wrapper_tests.
// Critère (enregistré avant mesure : B2-ACCEPTANCE-CRITERIA.md, addendum B2-04 ; B2-00-ADDENDUM-B2-04-APPLICATION.md §4.3) :
//  P1-APPLY  chaque occurrence P1 (324) affiche son libellé validé ; aucune occurrence P2/P3 ne change à cette étape ; noms
//            hôtes, StableID, valeurs et indices d'options inchangés.
// Mesure, sur l'éditeur réel :
//  - commandes liées : tous les contextes de l'éditeur (espaces, onglets, sous-contextes) ; libellé et libellés d'option tels
//    qu'ils sont peints, comparés à la table générée (référence, famille graphique, option) ;
//  - textes hors registre (barre, titres, champs, états, unités) : trace de nomenclatureText pendant la construction,
//    le rafraîchissement et le rendu réel de chaque contexte, sur les états du moteur qui les affichent (repos, Drone
//    configuré, autorisation, armement, Panic, rendu hors temps réel) ; texte rendu = libellé validé ;
//  - occurrences P1 sans élément de production : liste fermée documentée (B2-04-P1-APPLICATION-REPORT.md §3) ; toute autre
//    absence est un échec ;
//  - aucune proposition P2/P3 affichée (fuite) ; noms hôtes des 703 paramètres et nombre d'options inchangés ; les boutons
//    hors registre renommés tiennent leur libellé (gabarit R1 ou rendu 0.4.1 sans troncature).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/MainEditor.h"
#include "ui/r2/Labels.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

bool outOfRegistry(const std::string& family) {
  return family == nomen::kOut || family == nomen::kTitle || family == nomen::kField || family == nomen::kState || family == nomen::kUnit;
}

// Occurrences P1 sans élément de production à ce stade (rapport §3) : groupes de navigation DA-A10 de l'Engineering et
// bascule de vue NEURAL / TABLE des réseaux (refonte R2-E).
const std::set<std::string>& deferredP1() {
  static const std::set<std::string> s{"eng.group.network", "eng.group.modulation", "eng.group.banklab", "eng.group.state",
                                       "eng.group.tools",   "eng.view.neural",      "eng.view.table"};
  return s;
}

std::string k2(const std::string& a, const std::string& b) { return a + '\x1f' + b; }

void collectAll(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAll(*ch, out);
  }
}

void setParam(SubdestrucktProcessor& p, ParamId id, float value) {
  if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(value));
}

void runBlocks(SubdestrucktProcessor& p, int n) {
  juce::AudioBuffer<float> buf(2, 256);
  juce::MidiBuffer midi;
  for (int i = 0; i < n; ++i) {
    buf.clear();
    p.processBlock(buf, midi);
  }
}

}  // namespace

void testB204Application() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-04 : application de la nomenclature R1]\n");
  std::set<std::string> trace;
  nomenclatureTrace(&trace);  // avant la construction : textes posés par les constructeurs compris
  auto pHeap = std::make_unique<SubdestrucktProcessor>();  // processeur complet : sur le tas
  auto& p = *pHeap;
  p.prepareToPlay(48000.0, 256);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  std::map<std::string, std::set<std::string>> shown;     // (référence, famille) -> libellés peints
  std::map<std::string, std::set<std::string>> optShown;  // (référence, option) -> libellés d'option peints
  int controls = 0, contexts = 0, optionCountBad = 0, renders = 0, buttonsChecked = 0, buttonsBad = 0;
  std::string firstButtonBad;
  // boutons hors registre renommés en P1 (identifiants OD-01) : libellé tenu dans la géométrie de production
  const std::set<std::string> renamedIds{"action:bar.drone", "action:bar.authorize", "action:sound.chain.capture", "action:eng.captures.now", "action:eng.state.drone"};
  auto record = [&](BoundControl* b) {
    ++controls;
    const std::string ref = paramSpec(b->boundId()).stableId;
    shown[k2(ref, b->labelFamily())].insert(b->labelShown().toStdString());
    const auto opts = b->optionsShown();
    if (!opts.isEmpty()) {
      optionCountBad += opts.size() != choiceCount(b->boundId()) ? 1 : 0;
      for (int o = 0; o < opts.size(); ++o) optShown[k2(ref, std::to_string(o))].insert(opts[o].toStdString());
    }
  };
  auto visibleControl = [&](ParamId id) -> BoundControl* {
    for (auto* b : m->visibleControls())
      if (b->boundId() == id) return b;
    return nullptr;
  };
  // exploration des états contextuels (algorithmes, modes, types : commandes discrètes visibles et celles qu'elles révèlent,
  // profondeur 3, comme UI04-COV), valeurs rétablies après chaque branche
  int states = 0;
  std::function<void(std::vector<ParamId>, int, const std::set<int>&)> explore = [&](std::vector<ParamId> used, int depth, const std::set<int>& parentVisible) {
    ++states;
    std::set<int> vis;
    for (auto* b : m->visibleControls()) {
      record(b);
      vis.insert(idx(b->boundId()));
    }
    if (depth >= 3) return;
    std::vector<ParamId> drv;
    for (int id : vis) {
      const auto pid = static_cast<ParamId>(id);
      const auto ty = paramSpec(pid).type;
      if (!(ty == ParamType::Choice || ty == ParamType::Bool) || (depth > 0 && parentVisible.count(id) > 0)) continue;
      if (std::find(used.begin(), used.end(), pid) == used.end()) drv.push_back(pid);
    }
    for (auto d : drv) {
      const float orig = p.parameters().values()[d];
      const int n = paramSpec(d).type == ParamType::Bool ? 2 : choiceCount(d);
      for (int v = 0; v < n; ++v) {
        if (std::abs(static_cast<float>(v) - orig) < 0.5f) continue;
        auto* b = visibleControl(d);
        if (b == nullptr) break;
        b->userSet(static_cast<float>(v));
        m->refreshLayout();
        auto u = used;
        u.push_back(d);
        explore(u, depth + 1, vis);
      }
      if (auto* b = visibleControl(d)) b->userSet(orig);
      m->refreshLayout();
    }
  };
  // collect : relevé des commandes (exploration) et des boutons ; all : tous les contextes (sinon Performance, Traitements,
  // Diagnostics)
  auto visit = [&](bool collect, bool all) {
    for (int s = 0; s < 3; ++s)
      for (int t = 0; t < m->numTabs(s); ++t)
        for (int k = 0; k < m->numSubContexts(s, t); ++k) {
          const auto name = m->contextName(s, t, k);
          if (!all && !(name.startsWith("PERFORMANCE") || name.contains("TRAITEMENTS") || name.contains("DIAGNOSTICS"))) continue;
          m->showSubContext(s, t, k);
          m->refreshLayout();
          for (int r = 0; r < 6; ++r) m->refreshNow();  // cadences des vues (disposition, diagnostics, états)
          if (collect) {
            ++contexts;
            explore({}, 0, {});
            std::vector<juce::Component*> comps;
            collectAll(*m, comps);
            for (auto* c : comps)
              if (auto* b = dynamic_cast<juce::Button*>(c); b != nullptr && renamedIds.count(c->getComponentID().toStdString()) > 0 && m->isVisibleInEditor(b) &&
                                                             !b->getBounds().isEmpty()) {
                ++buttonsChecked;
                bool fits = true;
                if (auto* ac = dynamic_cast<ActionCell*>(b)) fits = ac->textFits();
                else if (auto* nc = dynamic_cast<NeuralCell*>(b)) fits = nc->textFits();
                if (!fits) {
                  ++buttonsBad;
                  if (firstButtonBad.empty()) firstButtonBad = b->getButtonText().toStdString() + " @ " + name.toStdString();
                }
              }
          }
          (void)m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);  // rendu réel : titres, HUD, en-têtes, états
          ++renders;
        }
  };
  if (m != nullptr) {
    m->setSize(1440, 900);
    m->setInspectorOpen(true);
    m->selectParam(ParamId::WtX);  // Inspector : champs BASE / EFFECTIVE
    runBlocks(p, 4);
    visit(true, true);  // état initial
    // projet restauré avec un armement (filtre WT F1 armé) et le Drone configuré : exécution suspendue (ARMED, SUSPENDED,
    // Drone CONFIGURÉ · SUSPENDU)
    setParam(p, ParamId::FltWtType, 1.0f);
    setParam(p, ParamId::FltWtArm, 1.0f);
    p.setDroneRestore(true);
    p.setDrone(true);
    {
      juce::MemoryBlock blob;
      p.getStateInformation(blob);
      p.setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
    }
    runBlocks(p, 4);
    visit(false, true);
    // autorisation explicite : Drone et armement actifs, exécution autorisée
    p.authorizeAutonomy();
    runBlocks(p, 4);
    visit(false, true);
    // Panic : révocation verrouillée
    p.requestPanic();
    runBlocks(p, 4);
    visit(false, false);
    // rendu hors temps réel (transport) : autorisation temporaire de rendu
    p.setNonRealtime(true);
    runBlocks(p, 4);
    visit(false, false);
    p.setNonRealtime(false);
  }
  nomenclatureTrace(nullptr);

  // ---- confrontation à la table générée
  int p1 = 0, appliedCtl = 0, appliedVariant = 0, appliedOpt = 0, appliedOut = 0, deferred = 0, missing = 0, notApplied = 0, leaks = 0;
  std::string firstMissing, firstNotApplied, firstLeak;
  auto report = [](const char* what, const std::string& item) { tk::info("P1-APPLY : %s %s", what, item.c_str()); };
  // libellés validés de chaque (référence, famille, option, libellé actuel), pour les clés partagées par plusieurs occurrences
  std::map<std::string, std::set<std::string>> validatedOfKey;
  for (const auto& e : labels::table())
    if (e.validated) validatedOfKey[k2(k2(e.ref, e.family), k2(std::to_string(e.option), e.current))].insert(e.shortLabel);
  std::set<std::string> deferredSeen;
  for (const auto& e : labels::table()) {
    if (!e.validated) continue;
    ++p1;
    const std::string ref(e.ref), fam(e.family), lab(e.shortLabel), cur(e.current);
    if (outOfRegistry(fam)) {
      if (deferredP1().count(ref) > 0) {
        ++deferred;
        deferredSeen.insert(ref);
        continue;
      }
      if (trace.count(k2(ref, lab)) > 0) {
        ++appliedOut;
        continue;
      }
      bool requested = false;
      for (const auto& tr : trace) requested = requested || tr.rfind(ref + '\x1f', 0) == 0;
      ++(requested ? notApplied : missing);
      auto& first = requested ? firstNotApplied : firstMissing;
      if (first.empty()) first = ref + " (" + lab + ")";
      report(requested ? "non appliquee" : "absente", ref + " (" + lab + ")");
      continue;
    }
    if (e.option >= 0) {
      auto it = optShown.find(k2(ref, std::to_string(e.option)));
      if (it != optShown.end() && it->second.count(lab) > 0) {
        ++appliedOpt;
        continue;
      }
      ++(it == optShown.end() ? missing : notApplied);
      auto& first = it == optShown.end() ? firstMissing : firstNotApplied;
      if (first.empty()) first = ref + "#" + std::to_string(e.option) + " (" + lab + ")";
      report(it == optShown.end() ? "absente" : "non appliquee", ref + "#" + std::to_string(e.option) + " (" + lab + ")");
      continue;
    }
    auto it = shown.find(k2(ref, fam));
    if (it != shown.end() && it->second.count(lab) > 0) {
      ++appliedCtl;
      continue;
    }
    // occurrence canonique confondue avec sa variante d'emplacement (même commande, même libellé actuel) : la variante prime
    bool viaVariant = false;
    if (it != shown.end() && e.occurrence == 1)
      for (const auto& other : validatedOfKey[k2(k2(ref, fam), k2(std::to_string(e.option), cur))])
        viaVariant = viaVariant || (other != lab && it->second.count(other) > 0);
    if (viaVariant) {
      ++appliedVariant;
      continue;
    }
    ++(it == shown.end() ? missing : notApplied);
    auto& first = it == shown.end() ? firstMissing : firstNotApplied;
    if (first.empty()) first = ref + " [" + fam + "] (" + lab + ")";
    std::string seen;
    if (it != shown.end())
      for (const auto& x : it->second) seen += (seen.empty() ? "" : " | ") + x;
    report(it == shown.end() ? "absente" : "non appliquee", ref + " [" + fam + "] (" + lab + ")" + (seen.empty() ? "" : " ; peint : " + seen));
  }
  // fuite : un libellé peint égal à une proposition non validée de la même référence, sans être un libellé validé ni le
  // libellé actuel de cette occurrence
  for (const auto& e : labels::table()) {
    if (e.validated || outOfRegistry(e.family)) continue;
    const std::string lab(e.shortLabel), cur(e.current);
    if (lab == cur) continue;
    const auto& pool = e.option >= 0 ? optShown : shown;
    auto it = pool.find(e.option >= 0 ? k2(e.ref, std::to_string(e.option)) : k2(e.ref, e.family));
    if (it == pool.end() || it->second.count(lab) == 0) continue;
    bool isValidated = false;
    for (const auto& v : labels::table())
      isValidated = isValidated || (v.validated && std::string(v.ref) == e.ref && std::string(v.family) == e.family && v.option == e.option && lab == v.shortLabel);
    bool isCurrent = false;
    for (const auto& v : labels::table())
      isCurrent = isCurrent || (std::string(v.ref) == e.ref && std::string(v.family) == e.family && v.option == e.option && lab == v.current);
    if (!isValidated && !isCurrent) {
      ++leaks;
      if (firstLeak.empty()) firstLeak = std::string(e.ref) + " (" + lab + ")";
    }
  }
  // noms hôtes et StableID inchangés (le libellé est un alias d'affichage)
  int hostBad = 0;
  const auto& params = p.getParameters();
  for (int i = 0; i < kNumParams && i < params.size(); ++i) {
    const auto& s = paramSpec(static_cast<ParamId>(i));
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(params[i]);
    hostBad += (hp == nullptr || hp->getName(1024) != juce::String(s.name) || hp->getParameterID() != juce::String(s.stableId)) ? 1 : 0;
  }
  if (ed) p.editorBeingDeleted(ed.get());
  ed.reset();
  const int applied = appliedCtl + appliedVariant + appliedOpt + appliedOut;
  const bool deferredClosed = deferredSeen == deferredP1();
  const bool ok = m != nullptr && p1 == 324 && applied + deferred == p1 && missing == 0 && notApplied == 0 && leaks == 0 && deferredClosed && optionCountBad == 0 &&
                  hostBad == 0 && params.size() == kNumParams && buttonsBad == 0 && buttonsChecked > 0;
  TK_CHECK(ok);
  tk::result("P1-APPLY", ok,
             "%d occurrences P1 : appliquees %d (commandes %d dont %d par leur variante d'emplacement, options %d, textes hors registre %d), sans element de production %d "
             "(liste fermee %d), absentes %d%s%s, non appliquees %d%s%s ; propositions P2/P3 affichees %d%s%s ; %d contextes, %d etats explores, %d rendus, %d commandes ; noms hotes ou StableID "
             "modifies %d / %d, nombre d'options modifie %d ; boutons renommes hors gabarit %d / %d%s%s",
             p1, applied, appliedCtl + appliedVariant, appliedVariant, appliedOpt, appliedOut, deferred, deferredClosed ? 1 : 0, missing, firstMissing.empty() ? "" : " premiere ",
             firstMissing.c_str(), notApplied, firstNotApplied.empty() ? "" : " premiere ", firstNotApplied.c_str(), leaks, firstLeak.empty() ? "" : " premiere ", firstLeak.c_str(),
             contexts, states, renders, controls, hostBad, params.size(), optionCountBad, buttonsBad, buttonsChecked, firstButtonBad.empty() ? "" : " premier ", firstButtonBad.c_str());
}
