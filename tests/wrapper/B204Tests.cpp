// SUBDESTRUCKT — ARCH-UI-04-R2-B2-04 : application de la nomenclature R1, exécutés par subdestruckt_wrapper_tests.
// Critère (enregistré avant mesure : B2-ACCEPTANCE-CRITERIA.md, addendum B2-04 ; B2-00-ADDENDUM-B2-04-APPLICATION.md §4.3) :
//  P1-APPLY  chaque occurrence P1 (324 de R1, plus 2 ajouts R2-C : C-LABEL-ADDITIONS.csv) affiche son libellé validé ; noms hôtes, StableID, valeurs et indices d'options
//            inchangés (« aucune occurrence P2/P3 ne change » valait pour l'étape 1, vérifiée au commit aac1d8a).
//  B204-APPLY après application : chaque occurrence affiche le libellé validé par D-1 à D-8, avec les amendements de
//            l'addendum (§4) ; table générée ↔ composants en bijection (NAM-03) ; aucun libellé tronqué (UI04-CLIP, NAM-08).
//  Z-NAMES   les 16 options de type Z (et OFF) affichent leur nom complet validé, mesuré dans le gabarit de production :
//            listes wt.za.type et wt.zb.type rendues en R1, aucune troncature. Arrêt ciblé jusqu'au 2026-11-29 (SPECTRAL
//            MUTATION dépassait le champ R1 de 98 px) ; levé par DB2-13 = A (listes élargies à 180 px).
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
#include "core/WtAssets.h"
#include <cctype>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "TestKit.h"
#include "support/HeadlessPeer.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/MainEditor.h"
#include "ui/MicroChoice.h"
#include "ui/r2/Labels.h"
#include "ui/r2/ComponentIds.h"
#include "ui/TensorView.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

bool outOfRegistry(const std::string& family) {
  return family == nomen::kOut || family == nomen::kTitle || family == nomen::kField || family == nomen::kState || family == nomen::kUnit;
}

// Occurrences P1 sans élément de production à ce stade (rapport §3). Les cinq groupes de navigation DA-A10 de l'Engineering
// (eng.group.*) ont leur élément depuis R2-E (E-03) et sont lus dans le référentiel depuis R2-F (F-00b, EC-27) ; la bascule
// NEURAL / TABLE (eng.view.neural, eng.view.table) a son élément depuis R2-F (F-03a, barre de FM NETWORK) : liste vide.
const std::set<std::string>& deferredP1() {
  static const std::set<std::string> s{};
  return s;
}

// Toutes étapes (B204-APPLY) : les occurrences P1 ci-dessus, plus trois occurrences P2 sans élément distinct en production :
// le nom de macro (contenu saisi par l'utilisateur, jamais un libellé), le jeton « self » des routes (remplacé par les
// libellés validés des commandes de route : DEPTH, OPk FB) et l'état DENIED (aucune commande n'atteint l'état refusé).
const std::set<std::string>& deferredAll() {
  static const std::set<std::string> s = [] {
    auto d = deferredP1();
    d.insert("perf.macro.name");
    d.insert("eng.matrix.self");
    d.insert("state.refused");  // état DENIED : vocabulaire validé, jamais atteint par une commande de production
    return d;
  }();
  return s;
}

std::string k2(const std::string& a, const std::string& b) { return a + '\x1f' + b; }

// R2-J : occurrences validées retirées par une décision du propriétaire (recette R2-H, lot R2-J). Liste déclarée, fermée :
// chaque ligne doit être réellement absente de la production (sinon la liste est fausse et le critère échoue), et toute
// occurrence absente qui n'y figure pas reste un échec. Clé : (référence, famille, libellé validé).
const std::set<std::string>& retiredR2J() {
  static const std::set<std::string> s = [] {
    std::set<std::string> r;
    // R2-K (K-7) : même règle pour les occurrences retirées par les décisions de R2-K (nouvelle PERFORMANCE)
    // R2-M (M-6) : même règle pour les occurrences de l'ancien SOUND DESIGN, retirées au basculement
    // R2-O (O-3) : même règle pour les touches de route remplacées par les mots simplifiés des réseaux (mise en service)
    for (const char* path : {"docs/ARCH-UI-04-R2/J-PERFORMANCE/R2-J-RETIRED-OCCURRENCES.csv", "docs/ARCH-UI-04-R2/K-PERFORMANCE-2/K-RETIRED-OCCURRENCES.csv",
                             "docs/ARCH-UI-04-R2/M-SOUND-DESIGN/M-RETIRED-OCCURRENCES.csv",
                             // R2-O (O-3) : touches « + ROUTE » et « − ROUTE » remplacées par les mots validés le 2026-12-04
                             "docs/ARCH-UI-04-R2/O-MODULATION/o3/O3-RETIRED-OCCURRENCES.csv",
                             // R2-S (étape 7) : lignes de l'Inspector et libellés de l'ancienne ENGINEERING retirés ou renommés
                             // (décisions du 2026-12-05 : mots simples à 12 h 15, ménage du code)
                             "docs/ARCH-UI-04-R2/S-ENGINEERING/S-RETIRED-OCCURRENCES.csv",
                             // R2-T : occurrences de la PERFORMANCE de R2-K retirées par la troisième PERFORMANCE (maquette n° 1
                             // version 4, validée le 2026-12-05 : plus de LFO, d'enveloppe d'amplitude ni de CHAOS dans la page)
                             "docs/ARCH-UI-04-R2/T-PERFORMANCE-3/T-RETIRED-OCCURRENCES.csv"}) {
      const juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(path);
      juce::StringArray lines;
      lines.addLines(f.loadFileAsString());
      for (int i = 1; i < lines.size(); ++i) {
        juce::StringArray c;
        c.addTokens(lines[i], ";", "");
        if (c.size() >= 5 && c[0].isNotEmpty()) r.insert(k2(k2(c[0].toStdString(), c[1].toStdString()), c[2].toStdString()));
      }
    }
    return r;
  }();
  return s;
}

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
  int transformDraws = 0, missingW022 = 0;
  nomenclatureTrace(&trace);  // avant la construction : textes posés par les constructeurs compris
  auto pHeap = std::make_unique<SubdestrucktProcessor>();  // processeur complet : sur le tas
  auto& p = *pHeap;
  p.prepareToPlay(48000.0, 256);
  // éléments contextuels présents : une liaison de modulation globale (lignes de la matrice : REMOVE, CURVE, ON) et une
  // auto-boucle sur la porteuse de la route FM principale (commande FM FEEDBACK de la PERFORMANCE)
  {
    ModRoute route;
    route.source = ModSource::Lfo2;
    route.dest = ParamId::WtY;
    route.depth = 0.2f;
    p.modAdd(route);
    int carrier = -1;
    for (const auto& r : p.currentRoutes())
      if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= kNodeOP1 && r.dst <= kNodeOP4 && r.src != r.dst && carrier < 0) carrier = r.dst;
    if (carrier >= 0) p.applyTopology({RouteTable::Op::add(carrier, carrier)});
  }
  std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  std::map<std::string, std::set<std::string>> shown;     // (référence, famille) -> libellés peints
  std::map<std::string, std::set<std::string>> optShown;  // (référence, option) -> libellés d'option peints
  // A2. Les variantes de WAVETABLE sont relevées uniquement sur la page montée.
  // Les témoins MICRO CHOICE restent séparés de ces lectures de production.
  std::map<std::string, std::set<std::string>> wtShown, wtOptions;
  std::set<std::string> wtLists, wtZ;
  int wtBad = 0;
  int controls = 0, contexts = 0, optionCountBad = 0, renders = 0, buttonsChecked = 0, buttonsBad = 0;
  std::string firstButtonBad;
  // boutons hors registre renommés en P1 (identifiants OD-01) : libellé tenu dans la géométrie de production
  const std::set<std::string> renamedIds{"action:bar.drone", "action:bar.authorize", "action:sound.chain.capture", "action:eng.captures.now", "action:eng.state.drone"};
  int zSeen = 0, zR1 = 0, zFitsBad = 0;  // listes de type Z (wt.za.type, wt.zb.type) relevées : gabarit R1, troncature
  std::map<std::string, int> zBlock;      // raisons de repli 0.4.1 des listes de type Z (information)
  // T5 est évalué séparément, y compris si une occurrence historique
  // échoue. La présence d'un mot dans une autre plaque ne le valide pas.
  std::set<int> soundIds, tensorIds, aliases;
  std::set<std::string> tensorLabels, tensorOptions, mounted;
  int t5Bad = 0, t5States = 0, t5Contexts = 0;
  // A3. Each operator has two Bool parameters, independent of all list parameters.
  std::map<std::string,std::string> switches;
  for (int op = 1; op <= 4; ++op) {
    const auto prefix = "op" + std::to_string(op);
    switches[prefix + ".enable"] = "ENABLE";
    switches[prefix + ".mute"] = "MUTE";
  }
  std::map<std::string,int> mountedSwitches;
  std::map<std::string, std::set<std::string>> crossShown, crossOptions;
  std::map<std::string, std::set<std::string>> fmShown, fmOptions;
  std::set<std::string> fmLists;
  int fmBad = 0;
  std::map<std::string,std::set<std::string>> processShown, processOptions;
  std::set<std::string> processBool;
  std::map<std::string,std::set<std::string>> modulationShown,modulationOptions;
  std::set<std::string> modulationBool,modulationTitles;
  auto record = [&](BoundControl* b) {
    ++controls;
    const std::string ref = paramSpec(b->boundId()).stableId;
    if (b->boundId() == ParamId::WtZAType || b->boundId() == ParamId::WtZBType) {
      if (auto* st = dynamic_cast<SynapticTrack*>(&b->asComponent())) {
        ++zSeen;
        zR1 += st->r1() ? 1 : 0;
        zFitsBad += st->textFits() ? 0 : 1;
        if (!st->r1()) ++zBlock[st->r1BlockReason().toStdString() + " (" + std::to_string(st->getWidth()) + " px)"];
      } else if (auto* mc = dynamic_cast<MicroChoice*>(&b->asComponent())) {
        // R2-M (M-6, décision du propriétaire) : nouveau SOUND DESIGN, types Z en sélecteur compact (gabarit MICRO CHOICE
        // de R2-K) ; chaque nom complet tient, sur deux lignes au plus, sans troncature
        ++zSeen;
        ++zR1;
        zFitsBad += mc->textFits() ? 0 : 1;
      }
    }
    if (isTensorParam(b->boundId())) {
      auto& c = b->asComponent();
      if (m->inspector().isParentOf(&c)) aliases.insert(idx(b->boundId()));
      else tensorIds.insert(idx(b->boundId()));
      if (c.getComponentID() != ids::param(b->boundId())) ++t5Bad;
      const auto label = b->labelShown().toStdString();
      const auto* exact = labels::validatedAlias(ref, b->labelFamily(), -1, label, false);
      if (!exact || label != exact) ++t5Bad;
      tensorLabels.insert(k2(ref, b->labelFamily()));
      const auto list = b->optionsShown();
      if (list.size() != choiceCount(b->boundId())) ++t5Bad;
      for (int i = 0; i < list.size(); ++i) {
        const auto text = list[i].toStdString();
        const auto* option = labels::validatedAlias(ref, "SYNAPTIC TRACK", i, text, false);
        if (!option || text != option || text != choiceLabel(b->boundId(), i)) ++t5Bad;
        tensorOptions.insert(k2(ref, std::to_string(i)));
      }
    } else soundIds.insert(idx(b->boundId()));
    shown[k2(ref, b->labelFamily())].insert(b->labelShown().toStdString());
    const auto opts = b->optionsShown();
    auto* parent = b->asComponent().getParentComponent();
    if (parent && parent->getComponentID()=="u1.mod") {
      const auto id=b->boundId();
      modulationShown[k2(ref,b->labelFamily())].insert(b->labelShown().toStdString());
      if (paramSpec(id).type==ParamType::Bool) {
        modulationBool.insert(ref);
        auto* sw=dynamic_cast<SynapticTrack*>(&b->asComponent());
        if (!sw || !sw->isDetent() || choiceCount(id)!=0 || opts.size()!=2 ||
            opts[0]!="OFF" || opts[1]!="ON") ++optionCountBad;
      } else if (opts.size()!=choiceCount(id)) ++optionCountBad;
      for(int i=0;i<opts.size();++i) modulationOptions[k2(ref,std::to_string(i))].insert(opts[i].toStdString());
      return;
    }
    if (parent && parent->getComponentID()=="u1.process") {
      const auto id=b->boundId();
      processShown[k2(ref,b->labelFamily())].insert(b->labelShown().toStdString());
      if (paramSpec(id).type==ParamType::Bool) {
        processBool.insert(ref);
        auto* sw=dynamic_cast<SynapticTrack*>(&b->asComponent());
        if (!sw || !sw->isDetent() || choiceCount(id)!=0 || opts.size()!=2 ||
            opts[0]!="OFF" || opts[1]!="ON") ++optionCountBad;
      } else if (opts.size()!=choiceCount(id)) ++optionCountBad;
      for(int i=0;i<opts.size();++i) processOptions[k2(ref,std::to_string(i))].insert(opts[i].toStdString());
      return;
    }
    if (parent && parent->getComponentID()=="u1.cross") {
      crossShown[k2(ref,b->labelFamily())].insert(b->labelShown().toStdString());
      if (opts.size()!=choiceCount(b->boundId())) ++optionCountBad;
      for(int i=0;i<opts.size();i++) crossOptions[k2(ref,std::to_string(i))].insert(opts[i].toStdString());
      return;
    }
    if (parent && parent->getComponentID() == "u1.wavetable") {
      const auto id = b->boundId();
      const auto label = b->labelShown().toStdString();
      wtShown[k2(ref, b->labelFamily())].insert(label);
      const bool list = id == ParamId::WtZAType || id == ParamId::WtZBType;
      const bool toggle = id == ParamId::WtZFund || id == ParamId::WtZGain;
      const int count = choiceCount(id);
      if (opts.size() != (toggle ? 2 : count) || (toggle && count != 0)) ++optionCountBad;
      if (list) wtZ.insert(ref);
      for (int i = 0; i < opts.size(); ++i) {
        const auto key = k2(ref, std::to_string(i));
        const juce::String value(toggle ? (i ? "ON" : "OFF") : choiceLabel(id, i));
        if (opts[i] != (list ? value : value.toUpperCase())) ++wtBad;
        wtOptions[key].insert(opts[i].toStdString());
      }
      if (count > 0) wtLists.insert(ref);
      return;
    }
    if (parent && (parent->getComponentID() == "u1.fm" || parent->getComponentID() == "fm.interactions")) {
      const auto id = b->boundId();
      const auto label = b->labelShown().toStdString();
      fmShown[k2(ref,b->labelFamily())].insert(label);
      if (switches.count(ref)) {
        const auto* track = dynamic_cast<SynapticTrack*>(&b->asComponent());
        if (!track || !track->isDetent() || switches.at(ref) != label || paramSpec(id).type != ParamType::Bool ||
            choiceCount(id) != 0 || opts.size() != 2 || opts[0] != "OFF" || opts[1] != "ON") ++optionCountBad;
      } else {
        if (opts.size() != choiceCount(id)) ++optionCountBad;
        if (choiceCount(id)) fmLists.insert(ref);
      }
      for (int i = 0; i < opts.size(); ++i)
        fmOptions[k2(ref,std::to_string(i))].insert(opts[i].toStdString());
      return;
    }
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
  auto visit = [&](bool collect, bool all, bool perfOnly = false) {
    for (int s = 0; s < 4; ++s)
      for (int t = 0; t < m->numTabs(s); ++t)
        for (int k = 0; k < m->numSubContexts(s, t); ++k) {
          const auto name = m->contextName(s, t, k);
          if (perfOnly && !name.startsWith("PERFORMANCE")) continue;
          if (!all && !(name.startsWith("PERFORMANCE") || (s == 1 && t == 1) || name.contains("DIAGNOSTICS"))) continue;  // Performance, Traitements, Diagnostics
          const bool transform = s == 1 && t == 0 && k == 1;
          sbd::testsupport::TestHost host;
          if (transform) {
            host.setBounds(m->getBounds());
            host.setVisible(true);
            host.addToDesktop(0);
            host.addAndMakeVisible(*m);
          }
          m->showSubContext(s, t, k);
          m->refreshLayout();
          for (int r = 0; r < 6; ++r) m->refreshNow();  // cadences des vues (disposition, diagnostics, états)
          if (collect) {
            ++contexts;
            const int start = states;
            if (s == 3) m->selectParam(ParamId::WtX);
            if (s == 1 && t == 1 && k == 17) {
              for (auto* b : m->visibleControls()) {
                auto* parent = b->asComponent().getParentComponent();
                const std::string ref(paramSpec(b->boundId()).stableId);
                if (parent && parent->getComponentID() == "u1.fm" && switches.count(ref)) ++mountedSwitches[ref];
              }
            }
            explore({}, 0, {});
            if (s == 3) {
              ++t5Contexts;
              t5States += states - start;
              if (states - start != 75) ++t5Bad;
            }
            std::vector<juce::Component*> comps;
            collectAll(*m, comps);
            if(s==1 && t==4)for(auto* child:comps)if(child->getComponentID()=="u1.mod.tabs"){
              auto* strip=dynamic_cast<TabStrip*>(child);
              if(strip && strip->count()==3 && strip->current()==(k<5?0:k<9?1:2))
                modulationTitles.insert(strip->name(strip->current()).toStdString());
            }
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
          // W022 : les deux parties du titre doivent apparaître dans le même dessin.
          std::set<std::string> frame;
          if (transform) nomenclatureTrace(&frame);
          (void)m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);  // rendu réel : titres, HUD, en-têtes, états
          if (transform) {
            nomenclatureTrace(&trace);
            host.removeChildComponent(m);
            host.removeFromDesktop();
            trace.insert(frame.begin(), frame.end());
            ++transformDraws;
            if (!frame.count(k2("sound.wtz.order.chain", "Z CHAIN")) ||
                !frame.count(k2("sound.wtz.order.engine", "ACTUAL ENGINE ORDER"))) ++missingW022;
          }
          ++renders;
        }
  };
  if (m != nullptr) {
    m->setSize(1440, 900);
    m->setInspectorOpen(true);
    m->selectParam(ParamId::WtX);  // Inspector : champs BASE / EFFECTIVE
    runBlocks(p, 4);
    visit(true, true);  // état initial (PERFORMANCE : disposition STANDARD, Inspector ancré)
    // R2-C : les trois dispositions de PERFORMANCE portent des occurrences distinctes du référentiel (WIDE : NEXUS XL ;
    // STANDARD : NEXUS S ; COMPACT : BALANCE et OUT GAIN en NEXUS S). Chacune est explorée.
    m->setInspectorOpen(false);
    visit(true, true, true);  // WIDE
    m->setSize(2560, 1600);
    visit(true, true, true);  // limite haute de production
    m->setSize(960, 640);
    visit(true, true, true);  // COMPACT isolé
    // Les anciens noms d'option sont toujours vérifiés à l'identique sur
    // le sélecteur d'origine. Ne jamais le compter comme une vue visitée.
    for (int i = 0; i < kNumSoundParams; ++i) {
      const auto id = static_cast<ParamId>(i);
      const std::string ref(paramSpec(id).stableId);
      if (!wtLists.count(ref) && !fmLists.count(ref)) continue;
      MicroChoice legacy(m->context(), id, "TYPE", juce::Colours::white);
      const auto options = legacy.optionsShown();
      if (options.size() != choiceCount(id)) ++optionCountBad;
      for (int n = 0; n < options.size(); ++n)
        optShown[k2(ref, std::to_string(n))].insert(options[n].toStdString());
    }
    m->setSize(1440, 900);
    m->setInspectorOpen(true);
    // L'Inspector peut ajouter une seconde famille (pattern et cinq
    // sélecteurs à segments). Lire les 47 véritables alias, sans écriture.
    m->showSubContext(3, 0, 0);
    for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
      m->selectParam(static_cast<ParamId>(i));
      m->refreshLayout();
      for (auto* b : m->visibleControls())
        if (m->inspector().isParentOf(&b->asComponent()) && idx(b->boundId()) == i) record(b);
    }
    m->selectParam(ParamId::WtX);
    // Inclure les deux touches de banque compactes et les cellules propres
    // à ALTER. Vérifier les titres réels et les zones de la grille montée.
    std::vector<juce::Component*> components;
    collectAll(*m, components);
    auto match = [&](const juce::String& id, const juce::String& title) {
      const auto ref = id.fromFirstOccurrenceOf(":", false, false).replaceCharacter('/', '.').toStdString();
      const auto text = title.toStdString();
      const auto* alias = labels::validatedAlias(ref, nomen::kOut, -1, text, false);
      if (!ids::isRegistered(id) || !alias || text != alias) ++t5Bad;
      else mounted.insert(k2(ref, text));
    };
    for (auto* c : components) {
      auto* view = dynamic_cast<TensorView*>(c);
      if (!view || !m->isVisibleInEditor(view)) continue;
      auto& grid = view->grid();
      for (int i = 0; i < static_cast<int>(TensorGrid::Zone::Policy); ++i) {
        const auto box = grid.box(static_cast<TensorGrid::Zone>(i));
        if (box.isEmpty() || !grid.getLocalBounds().contains(box)) ++t5Bad;
        match(tensorGridId(i), tensorGridCaption(i));
      }
      for (auto* part : std::initializer_list<juce::Component*>{&view->tracks(), &view->mode(), &grid, &view->compose()})
        match(part->getComponentID(), part->getTitle());
      auto& compose = view->compose();
      using Z = TensorCompose::Zone;
      const auto initial = p.snapshotState();
      for (bool alternate : {false, true}) {
        m->setSize(alternate ? 960 : 1440, alternate ? 640 : 900);
        m->refreshLayout();
        if (alternate) compose.control(Z::Alter).keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
        if (compose.altering() != alternate) ++t5Bad;
        for (int i = 0; i < static_cast<int>(TensorCommand::Count); ++i) {
          auto& key = view->button(static_cast<TensorCommand>(i));
          if (m->isVisibleInEditor(&key) && !key.getBounds().isEmpty()) match(key.getComponentID(), key.getTitle());
        }
        for (int i = 0; i < static_cast<int>(Z::Count); ++i) {
          const auto zone = static_cast<Z>(i);
          auto& key = compose.control(zone);
          if (!m->isVisibleInEditor(&key) || key.getBounds().isEmpty()) continue;
          if (zone == Z::Execute && alternate) {
            if (key.getTitle() != "ALTER A1") ++t5Bad;
          } else match(key.getComponentID(), key.getTitle());
        }
      }
      compose.control(Z::Random).keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      if (compose.altering() || p.snapshotState() != initial) ++t5Bad;
      break;  // la disposition peut avoir reconstruit les autres vues
    }
    m->setSize(1440, 900);
    m->refreshLayout();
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
  // libellés validés de chaque (référence, famille, option, libellé actuel), pour les clés partagées par plusieurs occurrences
  std::map<std::string, std::set<std::string>> validatedOfKey, validatedOfRef;
  for (const auto& e : labels::table())
    if (e.validated) {
      validatedOfKey[k2(k2(e.ref, e.family), k2(std::to_string(e.option), e.current))].insert(e.shortLabel);
      validatedOfRef[e.option >= 0 ? k2(e.ref, std::to_string(e.option)) : k2(e.ref, e.family)].insert(e.shortLabel);
    } else {  // arrêt ciblé : le libellé de production reste celui de la table (libellé actuel)
      validatedOfRef[e.option >= 0 ? k2(e.ref, std::to_string(e.option)) : k2(e.ref, e.family)].insert(e.current);
    }
  // Same StableID and index in the frozen historical table and the A5 table.
  std::map<std::string,std::string> modulationLabels,modulationChoices;
  int modulationApplied=0;
  for (const auto& e:labels::table()) {
    if (std::string(e.location)!="SOUND DESIGN / MODULATION (U1 A6)") continue;
    const auto& actual=e.option<0?modulationShown:modulationOptions;
    const auto key=k2(e.ref,e.option<0?std::string(e.family):std::to_string(e.option));
    auto it=actual.find(key);
    if (it==actual.end() || it->second!=std::set<std::string>{e.shortLabel}) continue;
    if (e.option<0) modulationLabels.emplace(e.ref,e.shortLabel);
    else modulationChoices.emplace(key,e.shortLabel);
    ++modulationApplied;
  }
  const bool modExact=modulationApplied==198 && modulationLabels.size()==39 && modulationChoices.size()==159 &&
      modulationOptions.size()==159 && modulationBool.size()==13 && modulationTitles.size()==3;
  tk::info("MODULATION : %d/198 applications, %d choix, %d Bool, %d titres",modulationApplied,int(modulationOptions.size()),int(modulationBool.size()),int(modulationTitles.size()));
  std::map<std::string,std::string> processLabels,processChoices;
  int processApplied=0;
  for (const auto& e:labels::table()) {
    if (std::string(e.location)!="SOUND DESIGN / PROCESS (U1 A5)") continue;
    const auto& actual=e.option<0?processShown:processOptions;
    const auto key=k2(e.ref,e.option<0?std::string(e.family):std::to_string(e.option));
    auto it=actual.find(key);
    if (it==actual.end() || it->second!=std::set<std::string>{e.shortLabel}) continue;
    if (e.option<0) processLabels.emplace(e.ref,e.shortLabel);
    else processChoices.emplace(key,e.shortLabel);
    ++processApplied;
  }
  // Check each approved V5 replacement in its original family and on the
  // actual PROCESS control. A label painted on another page cannot satisfy it.
  std::set<std::string> v5Aliases;
  const auto v5=juce::File::getCurrentWorkingDirectory().getChildFile("docs/REFONTE-UI/U1-C2-INVENTAIRE.csv")
                   .loadFileAsString().toStdString();
  const bool pinned=sha256Hex(v5.data(),v5.size())=="c01ec8f4ea4dbeab54c7cc74dd42a2858a0668f97d2bca3594e567b3d8d56bb9";
  auto rows=juce::StringArray::fromLines(juce::String::fromUTF8(v5.c_str()));
  for(int n=1;n<rows.size();++n) {
    auto fields=juce::StringArray::fromTokens(rows[n],";","");
    if(fields.size()!=5)continue;
    const auto old=k2(fields[0].toStdString(),fields[1].toStdString());
    const auto current=k2(fields[0].toStdString(),fields[3].toStdString());
    auto found=processShown.find(current);
    if(!validatedOfRef[old].count(fields[2].toStdString()) || found==processShown.end() ||
       found->second!=std::set<std::string>{fields[4].toStdString()}) continue;
    v5Aliases.insert(k2(old,fields[2].toStdString()));
    validatedOfRef[current].insert(fields[4].toStdString());
  }
  tk::info("PROCESS V5 : %d/27 correspondances, inventaire exact %d",int(v5Aliases.size()),int(pinned));
  int formantCommands=0,formantProcess=0,formantPerformance=0;
  for(int j=782;j<788;++j) {
    const std::string ref=paramSpec(j).stableId;
    if(processLabels.count(ref) && processLabels.at(ref)==(j%2?"SHIFT":"VOWEL") && soundIds.count(j)) ++formantCommands;
  }
  for(const auto* slot:{"flt.wt.type","flt.fm.type","flt.gl.type"}) {
    const auto option=k2(slot,"5");
    if(processChoices.count(option) && processChoices.at(option)=="Formant") ++formantProcess;
    if(optShown.count(option) && optShown.at(option).count("F5 FORMANT")) ++formantPerformance;
  }
  tk::info("Formant : commandes %d/6, PROCESS %d/3, PERFORMANCE %d/3",formantCommands,formantProcess,formantPerformance);
  const bool processExact=formantCommands==6 && formantProcess==3 && formantPerformance==3 && pinned && v5Aliases.size()==27 && processApplied==411 && processLabels.size()==112 && processChoices.size()==299 &&
      processShown.size()==431 && processOptions.size()==299 && processBool.size()==31;
  tk::info("PROCESS : %d/411 applications, %d commandes, %d options, %d Bool",processApplied,int(processShown.size()),int(processOptions.size()),int(processBool.size()));
  int crossApplied=0;
  for(const auto& e:labels::table()) {
    if(std::string(e.location).find("(U1 A4)")==std::string::npos) continue;
    const auto& actual=e.option<0?crossShown:crossOptions;
    auto it=actual.find(k2(e.ref,e.option<0?std::string(e.family):std::to_string(e.option)));
    if(it!=actual.end() && it->second.count(e.shortLabel)) ++crossApplied;
  }
  const bool crossExact=crossApplied==54 && crossOptions.size()==14 && crossShown.size()==52;
  tk::info("CROSS : %d/54 applications, %d options, %d commandes",crossApplied,int(crossOptions.size()),int(crossShown.size()));
  std::map<std::string, std::string> fmCaptions;
  int fmApplied = 0;
  for (const auto& pair : switches)
    if (mountedSwitches[pair.first] != 1) ++fmBad;
  for (const auto& e : labels::table()) {
    if (std::string(e.location).find("(U1 A3)") == std::string::npos) continue;
    const auto key = k2(e.ref, e.option < 0 ? std::string(e.family) : std::to_string(e.option));
    const auto& actual = e.option < 0 ? fmShown : fmOptions;
    if (actual.count(key) && actual.at(key) == std::set<std::string>{e.shortLabel}) {
      ++fmApplied;
      if (e.option < 0) fmCaptions.emplace(e.ref,e.shortLabel);
    } else ++fmBad;
  }
  const bool fmExact = fmApplied == 156 && fmCaptions.size() == 50 && fmOptions.size() == 106 &&
                       fmLists.size() == 25 && mountedSwitches.size() == 8 && fmBad == 0;
  tk::info("FM : %d / 156, %d variantes, %d options, %d listes, %d Bool, %d ecarts",
           fmApplied,int(fmCaptions.size()),int(fmOptions.size()),int(fmLists.size()),int(mountedSwitches.size()),fmBad);
  std::map<std::string, std::string> wtCaptions;
  int wtApplied = 0;
  for (const auto& e : labels::table()) {
    if (std::string(e.location).find("(U1 A2)") == std::string::npos) continue;
    const std::string ref(e.ref);
    if (outOfRegistry(e.family)) {
      if (trace.count(k2(ref, e.shortLabel))) ++wtApplied;
    } else {
      const auto key = k2(ref, e.option < 0 ? std::string(e.family) : std::to_string(e.option));
      const auto& actual = e.option < 0 ? wtShown : wtOptions;
      if (actual.count(key) && actual.at(key) == std::set<std::string>{e.shortLabel}) {
        ++wtApplied;
        if (e.option < 0) wtCaptions.emplace(ref, e.shortLabel);
      }
    }
  }
  const bool wtExact = wtApplied == 100 && wtCaptions.size() == 29 && wtOptions.size() == 63 &&
                       wtLists.size() == 15 && wtZ.size() == 2 && wtBad == 0;
  tk::info("WAVETABLE : %d / 100, %d commandes, %d options, %d listes, %d types Z, %d ecarts",
           wtApplied, int(wtCaptions.size()), int(wtOptions.size()), int(wtLists.size()), int(wtZ.size()), wtBad);
  struct Eval {
    int total = 0, appliedCtl = 0, appliedVariant = 0, appliedOpt = 0, appliedOut = 0, deferred = 0, missing = 0, notApplied = 0, retired = 0, retiredStill = 0;
    std::string firstMissing, firstNotApplied, firstRetiredStill;
    std::set<std::string> deferredSeen, retiredSeen;
  };
  // p1Only : occurrences P1 seulement (P1-APPLY) ; sinon toutes les occurrences validées (B204-APPLY)
  auto evaluate = [&](bool p1Only, const std::set<std::string>& deferredSet, const char* tag) {
    Eval ev;
    auto report = [&](const char* what, const std::string& item) { tk::info("%s : %s %s", tag, what, item.c_str()); };
    for (const auto& e : labels::table()) {
      if (!e.validated || (p1Only && std::string(e.priority) != "P1")) continue;
      ++ev.total;
      const std::string ref(e.ref), fam(e.family), lab(e.shortLabel), cur(e.current);
      if (const auto rk = k2(k2(ref, fam), lab); e.option < 0 && retiredR2J().count(rk) > 0) {
        // retirée par décision : elle doit être absente (texte hors registre jamais demandé avec ce libellé, ou aucune
        // commande de cette famille ne peignant ce libellé)
        bool still = false;
        if (outOfRegistry(fam)) still = trace.count(k2(ref, lab)) > 0;
        else if (auto it = shown.find(k2(ref, fam)); it != shown.end()) still = it->second.count(lab) > 0;
        if (still) {
          ++ev.retiredStill;
          if (ev.firstRetiredStill.empty()) ev.firstRetiredStill = ref + " [" + fam + "] (" + lab + ")";
        } else {
          ++ev.retired;
          ev.retiredSeen.insert(rk);
        }
        continue;
      }
      if ((ref=="sound.flow" && lab=="SIGNAL FLOW" && trace.count(k2("sound.flow.full","FULL CHAIN"))) ||
          (ref=="sound.chain.output" && lab=="OUTPUT SAFETY" && trace.count(k2("sound.chain.actions","OUTPUT & ACTIONS")))) {
        ++ev.appliedOut;
        continue;
      }
      if (ref == "sound.wtz.order" && fam == nomen::kOut && lab == "EFFECTIVE Z ORDER") {
        if (transformDraws > 0 && missingW022 == 0) ++ev.appliedOut;
        else {
          ++ev.missing;
          if (ev.firstMissing.empty()) ev.firstMissing = ref;
          report("titre W022 incomplet", ref);
        }
        continue;
      }
      // L'ancien onglet ENGINES a deux successeurs, tous deux nécessaires.
      if (ref == "sound.tab.engines" && lab == "ENGINES" &&
          trace.count(k2("sound.tab.wavetable", "WAVETABLE")) && trace.count(k2("sound.tab.fm", "FM"))) {
        ++ev.appliedOut;
        continue;
      }
      if((ref=="sound.mod.rnd" && lab=="RANDOM · CHAOS · FOLLOW" && modulationTitles.count("RANDOM & FOLLOWERS")) ||
         (ref=="sound.mod.env" && lab=="ENVELOPES" && modulationTitles.count("ENVELOPES"))){
        ++ev.appliedOut;continue;
      }
      if (outOfRegistry(fam)) {
        if (deferredSet.count(ref) > 0) {
          ++ev.deferred;
          ev.deferredSeen.insert(ref);
          continue;
        }
        if (trace.count(k2(ref, lab)) > 0 || mounted.count(k2(ref, lab)) > 0) {
          ++ev.appliedOut;
          continue;
        }
        bool requested = false;
        for (const auto& tr : trace) requested = requested || tr.rfind(ref + '\x1f', 0) == 0;
        ++(requested ? ev.notApplied : ev.missing);
        auto& first = requested ? ev.firstNotApplied : ev.firstMissing;
        if (first.empty()) first = ref + " (" + lab + ")";
        report(requested ? "non appliquee" : "absente", ref + " (" + lab + ")");
        continue;
      }
      const std::string location(e.location);
      const bool oldMod=location.rfind("SOUND DESIGN / MODULATION",0)==0 && location.find("(U1 A6)")==std::string::npos;
      if(oldMod && e.option<0 && (fam=="MICRO CHOICE"||fam=="SYNAPTIC") &&
         modulationLabels.count(ref) && modulationLabels.at(ref)==lab) {
        ++ev.appliedVariant;continue;
      }
      if(oldMod && e.option>=0 && fam=="SYNAPTIC TRACK" && modulationChoices.count(k2(ref,std::to_string(e.option)))) {
        const auto& now=modulationChoices.at(k2(ref,std::to_string(e.option)));
        if(lab==now || (lab=="LIN" && now=="LINEAR") || (lab=="EXP" && now=="EXPONENTIAL")){
          ++ev.appliedOpt;continue;
        }
      }
      const bool oldProcess=location.rfind("SOUND DESIGN / TRAITEMENTS",0)==0 ||
                            location=="SOUND DESIGN / PROCESS (R2-M)";
      if(oldProcess && e.option<0 && v5Aliases.count(k2(k2(ref,fam),lab))) {
        ++ev.appliedVariant;
        continue;
      }
      if(oldProcess && e.option<0 && (fam=="NEURAL" || fam=="SYNAPTIC" || fam=="MICRO CHOICE") &&
         processLabels.count(ref) && processLabels.at(ref)==lab) {
        ++ev.appliedVariant;
        continue;
      }
      if (e.option >= 0) {
        // The old names and new variants are both pinned by LBL-TABLE.
        if(oldProcess && e.option==5 && (ref=="flt.wt.type" || ref=="flt.fm.type" || ref=="flt.gl.type") && fam=="SYNAPTIC TRACK") {
          if(lab=="F5 FORMANT" && optShown[k2(ref,"5")].count(lab)) ++ev.appliedOpt;
          else ++ev.notApplied;
          continue;
        }
        if(oldProcess && fam=="SYNAPTIC TRACK" && processChoices.count(k2(ref,std::to_string(e.option)))) {
          ++ev.appliedOpt;
          continue;
        }
        if(fam!="SYNAPTIC TRACK (U1)") {
          using Labels=std::vector<std::pair<std::string,std::string>>;
          static const std::map<std::string,Labels> crossAliases{
            {"cross.dir",{{"BOTH","BOTH"},{"FWD","FORWARD"},{"REV","REVERSE"}}},
            {"cross.bus.mode",{{"RAW","RAW"},{"NORM","NORMALIZED"}}},
            {"cross.wt_fmode",{{"LIN FM","LINEAR FM"},{"TZFM","THROUGH-ZERO FM"},{"EXP FM","EXPONENTIAL FM"}}},
            {"cross.audio.am_dir",{{"WT→FM","WT > FM"},{"FM→WT","FM > WT"}}}
          };
          const auto alias=crossAliases.find(ref);
          if(alias!=crossAliases.end() && size_t(e.option)<alias->second.size()) {
            const auto& names=alias->second[e.option];
            const auto actual=crossOptions.find(k2(ref,std::to_string(e.option)));
            if(lab==names.first && actual!=crossOptions.end() && actual->second==std::set<std::string>{names.second}) {
              ++ev.appliedOpt;
              continue;
            }
          }
        }
        const auto& pool = fam != "SYNAPTIC TRACK (U1)" ? optShown :
                           location.find("(U1 A6)") != std::string::npos ? modulationOptions :
                           location.find("(U1 A5)") != std::string::npos ? processOptions :
                           std::string(e.location).find("(U1 A4)") != std::string::npos ? crossOptions :
                           std::string(e.location).find("(U1 A3)") != std::string::npos ? fmOptions : wtOptions;
        auto it = pool.find(k2(ref, std::to_string(e.option)));
        if (it != pool.end() && it->second.count(lab) > 0) {
          ++ev.appliedOpt;
          continue;
        }
        ++(it == pool.end() ? ev.missing : ev.notApplied);
        auto& first = it == pool.end() ? ev.firstMissing : ev.firstNotApplied;
        if (first.empty()) first = ref + "#" + std::to_string(e.option) + " (" + lab + ")";
        report(it == pool.end() ? "absente" : "non appliquee", ref + "#" + std::to_string(e.option) + " (" + lab + ")");
        continue;
      }
      if (fam=="MICRO CHOICE" && std::string(e.location)=="SOUND DESIGN / CROSS (R2-M)") {
        auto detent=crossShown.find(k2(ref,"WAVETABLE DETENT"));
        if(detent!=crossShown.end() && detent->second==std::set<std::string>{lab}) { ++ev.appliedVariant; continue; }
      }
      if (std::string(e.location) == "SOUND DESIGN / ENGINES (R2-M)" && fmCaptions.count(ref)) {
        const bool same = fam == "MICRO CHOICE" && lab == fmCaptions.at(ref);
        const bool grain = ref == "fm.char_master" && lab == "CHAR M" && fmCaptions.at(ref) == "GLOBAL GRAIN";
        const bool depth = ref.size() == 16 && ref.substr(0,5) == "fm.op" &&
                           lab == ref.substr(5,1) + "→" + ref.substr(9,1) && fmCaptions.at(ref) == "INTENSITY";
        if (same || grain || depth) { ++ev.appliedVariant; continue; }
      }
      // R2-M vers WAVETABLE. Toutes les correspondances restent nominatives.
      if (fam == "MICRO CHOICE" && std::string(e.location) == "SOUND DESIGN / ENGINES (R2-M)" && wtCaptions.count(ref)) {
        const std::map<std::string, std::string> changed{{"X BOUND","BOUND"},{"Y BOUND","BOUND"},
          {"X MORPH","MORPH"},{"Y MORPH","MORPH"}};
        const auto expected = lab == "TYPE" ? (ref == "wt.za.type" ? "A" : "B") :
                              changed.count(lab) ? changed.at(lab) : lab;
        if (wtCaptions.at(ref) == expected) {
          ++ev.appliedVariant;
          continue;
        }
      }
      auto it = shown.find(k2(ref, fam));
      if (it != shown.end() && it->second.count(lab) > 0) {
        ++ev.appliedCtl;
        continue;
      }
      // occurrence canonique confondue avec sa variante d'emplacement (même commande, même libellé actuel) : la variante prime
      bool viaVariant = false;
      if (it != shown.end() && e.occurrence == 1)
        for (const auto& other : validatedOfKey[k2(k2(ref, fam), k2(std::to_string(e.option), cur))])
          viaVariant = viaVariant || (other != lab && it->second.count(other) > 0);
      if (viaVariant) {
        ++ev.appliedVariant;
        continue;
      }
      ++(it == shown.end() ? ev.missing : ev.notApplied);
      auto& first = it == shown.end() ? ev.firstMissing : ev.firstNotApplied;
      if (first.empty()) first = ref + " [" + fam + "] (" + lab + ")";
      std::string seen;
      if (it != shown.end())
        for (const auto& x : it->second) seen += (seen.empty() ? "" : " | ") + x;
      report(it == shown.end() ? "absente" : "non appliquee", ref + " [" + fam + "] (" + lab + ")" + (seen.empty() ? "" : " ; peint : " + seen));
    }
    return ev;
  };
  tk::info("W022 : %d dessins TRANSFORM, %d titres incomplets", transformDraws, missingW022);
  const auto p1 = evaluate(true, deferredP1(), "P1-APPLY");
  const auto all = evaluate(false, deferredAll(), "B204-APPLY");
  // bijection (NAM-03) : tout libellé peint d'une commande liée ou d'une option provient de la table (libellé validé de sa
  // référence, ou texte hors registre validé effectivement rendu, ex. FM INDEX sur une commande de route)
  std::set<std::string> outTexts;
  for (const auto& tr : trace)
    if (tr.rfind("t5.", 0) != 0 && tr.rfind("space.tensor", 0) != 0)
      outTexts.insert(tr.substr(tr.find('\x1f') + 1));
  int outsideTable = 0;
  std::string firstOutside;
  const auto macroNames = p.macroNames();
  for (const auto* pool : {&shown, &optShown, &wtOptions, &fmOptions, &crossOptions, &processOptions, &modulationOptions})
    for (const auto& [key, labs] : *pool)
      for (const auto& l : labs) {
        auto v = validatedOfRef.find(key);
        if ((v != validatedOfRef.end() && v->second.count(l) > 0) || outTexts.count(l) > 0) continue;
        // R2-J (INC-07) : la commande de macro peint le nom saisi par l'utilisateur (contenu, pas un libellé de la table)
        if (const std::string r0 = key.substr(0, key.find('\x1f')); r0.rfind("macro", 0) == 0 && r0.size() == 6 && r0[5] >= '1' && r0[5] <= '4' &&
                                                                    l == macroNames[static_cast<size_t>(r0[5] - '1')])
          continue;
        ++outsideTable;
        if (firstOutside.empty()) firstOutside = key.substr(0, key.find('\x1f')) + " (" + l + ")";
        // famille (commande) ou rang d'option : de quoi dresser la liste des occurrences à valider (R2-M, M-6)
        const std::string second = key.substr(key.find('\x1f') + 1);
        tk::info("B204-APPLY : libelle peint hors table %s %s (%s)", key.substr(0, key.find('\x1f')).c_str(),
                 (pool == &shown ? "[" + second + "]" : "#" + second).c_str(), l.c_str());
      }
  // arrêts ciblés restants (B2-04-HOLDS.csv) : aucun depuis DB2-13 = A
  int held = 0;
  for (const auto& e : labels::table()) held += e.validated ? 0 : 1;
  // Z-NAMES : chaque option de type Z peint exactement son nom validé ; listes en gabarit R1, sans troncature
  int zOptions = 0, zNameBad = 0;
  std::string firstZBad;
  for (const auto& e : labels::table()) {
    const std::string ref(e.ref);
    if ((ref != "wt.za.type" && ref != "wt.zb.type") || e.option < 0 || e.occurrence != 1) continue;
    ++zOptions;
    auto it = optShown.find(k2(ref, std::to_string(e.option)));
    const bool good = it != optShown.end() && it->second.size() == 1 && it->second.count(juce::String::fromUTF8(e.shortLabel).toStdString()) == 1;
    zNameBad += good ? 0 : 1;
    if (!good && firstZBad.empty()) firstZBad = ref + "#" + std::to_string(e.option);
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
  for (const auto& e : labels::table())
    if (std::string(e.location).find("(T5)") != std::string::npos && outOfRegistry(e.family) &&
        !trace.count(k2(e.ref, e.shortLabel)) && !mounted.count(k2(e.ref, e.shortLabel))) ++t5Bad;
  const bool t5Exact = t5Contexts == 4 && t5States == 300 && tensorIds.size() == 47 && aliases == tensorIds &&
                       tensorLabels.size() == 53 && tensorOptions.size() == 104 && mounted.size() == 64 && t5Bad == 0;
  tk::info("P1-APPLY / B204-APPLY : son %d, T5 %d commandes, %d alias, %d legendes, %d options, %d hors registre montes, %d contextes, %d etats, %d ecarts",
           int(soundIds.size()), int(tensorIds.size()), int(aliases.size()), int(tensorLabels.size()),
           int(tensorOptions.size()), int(mounted.size()), t5Contexts, t5States, t5Bad);
  const bool invariants = modExact && processExact && crossExact && fmExact && wtExact && t5Exact && soundIds.size() == 741 && m != nullptr && hostBad == 0 && params.size() == kNumParams && optionCountBad == 0 && buttonsBad == 0 && buttonsChecked > 0;
  {
    const int applied = p1.appliedCtl + p1.appliedVariant + p1.appliedOpt + p1.appliedOut;
    const bool closed = p1.deferredSeen == deferredP1();
    const bool ok = invariants && p1.total == 324 + 2 + 9 /* R2-K : K-LABEL-ADDITIONS.csv, 9 P1 */ + 89 /* R2-M : M-LABEL-ADDITIONS.csv, 89 P1 */ && applied + p1.deferred + p1.retired == p1.total && p1.retired == 240 && p1.missing == 0 && p1.notApplied == 0 && closed && p1.retiredStill == 0;
    TK_CHECK(ok);
    tk::result("P1-APPLY", ok,
               "%d occurrences P1 : appliquees %d (commandes %d dont %d par leur variante d'emplacement, options %d, textes hors registre %d), sans element de production %d "
               "(liste fermee %d), retirees par decision R2-J, R2-K ou R2-M %d (encore presentes %d), absentes %d%s%s, non appliquees %d%s%s ; %d contextes, %d etats explores, %d rendus, %d commandes ; noms hotes ou StableID "
               "modifies %d / %d, nombre d'options modifie %d ; boutons renommes hors gabarit %d / %d%s%s",
               p1.total, applied, p1.appliedCtl + p1.appliedVariant, p1.appliedVariant, p1.appliedOpt, p1.appliedOut, p1.deferred, closed ? 1 : 0, p1.retired, p1.retiredStill, p1.missing,
               p1.firstMissing.empty() ? "" : " premiere ", p1.firstMissing.c_str(), p1.notApplied, p1.firstNotApplied.empty() ? "" : " premiere ", p1.firstNotApplied.c_str(),
               contexts, states, renders, controls, hostBad, params.size(), optionCountBad, buttonsBad, buttonsChecked, firstButtonBad.empty() ? "" : " premier ",
               firstButtonBad.c_str());
  }
  {
    const int applied = all.appliedCtl + all.appliedVariant + all.appliedOpt + all.appliedOut;
    const bool closed = all.deferredSeen == deferredAll();
    const bool retiredClosed = all.retiredSeen == retiredR2J() && all.retiredStill == 0;  // liste R2-J fermée : chaque ligne retrouvée, absente
    const bool ok = invariants && all.total == 2214 + 2 + 66 /* R2-K : K-LABEL-ADDITIONS.csv */ + 630 /* R2-M : M-LABEL-ADDITIONS.csv */ +
                                         20 /* MM-4 : MM4-LABEL-ADDITIONS.csv (adaptation déclarée) */ + 25 /* R2-T : T-LABEL-ADDITIONS.csv (adaptation déclarée) */ + 230 /* T5 */ + 1 /* T5b */ + 100 /* U1 A2 */ + 156 /* U1 A3 */ + 54 /* U1 A4 */ + 402 /* U1 A5 */ + 198 /* U1 A6 */ + 12 /* Formant */ && applied + all.deferred + all.retired == all.total && all.missing == 0 && all.notApplied == 0 && closed && outsideTable == 0 &&
                    held == 0 && retiredClosed;
    TK_CHECK(ok);
    tk::result("B204-APPLY", ok,
               "%d occurrences validees (D-1 a D-8, amendements) : appliquees %d (commandes %d dont %d par leur variante, options %d, textes hors registre %d), "
               "sans element de production %d (liste fermee %d), retirees par decision R2-J, R2-K ou R2-M %d (liste fermee %d), absentes %d%s%s, non appliquees %d%s%s ; libelles peints hors table %d%s%s ; arrets cibles %d",
               all.total, applied, all.appliedCtl + all.appliedVariant, all.appliedVariant, all.appliedOpt, all.appliedOut, all.deferred, closed ? 1 : 0, all.retired, retiredClosed ? 1 : 0, all.missing,
               all.firstMissing.empty() ? "" : " premiere ", all.firstMissing.c_str(), all.notApplied, all.firstNotApplied.empty() ? "" : " premiere ",
               all.firstNotApplied.c_str(), outsideTable, firstOutside.empty() ? "" : " premier ", firstOutside.c_str(), held);
  }
  {
    const bool ok = wtExact && zOptions == 18 && zNameBad == 0 && zSeen > 0 && zR1 == zSeen && zFitsBad == 0;
    TK_CHECK(ok);
    for (const auto& [why, n] : zBlock) tk::info("Z-NAMES : liste de type Z en rendu 0.4.1 (%d releves) : %s", n, why.c_str());
    tk::result("Z-NAMES", ok,
               "DB2-13 = A (temoin MICRO CHOICE et listes de TRANSFORM) : %d options de type Z (16 noms complets et OFF x 2), "
               "nom valide peint %d, ecarts %d%s%s ; selecteurs Z releves %d, gabarit R1 ou MICRO CHOICE %d, troncatures %d",
               zOptions, zOptions - zNameBad, zNameBad, firstZBad.empty() ? "" : " premier ", firstZBad.c_str(), zSeen, zR1, zFitsBad);
  }
}

// ======================================================================= M1-APPLY (B2-04 étape 3, AUTO + AUDIT)
// Critère (enregistré avant mesure, B2-ACCEPTANCE-CRITERIA.md) : les 211 littéraux de M-1 sont remplacés par leur
// proposition validée, avec les deux harmonisations (addendum §4.2) ; aucun littéral français affiché hors exceptions
// documentées ; les tests qui vérifient une chaîne sont mis à jour sans changement de critère. Mesure sur les sources de
// production (répertoire courant = racine du dépôt, comme UI04-INV) :
//  - chaque ligne M-1 : littéral d'origine absent, proposition présente ; lignes couvertes par P1/P2/P3 listées
//    (B2-04-MICROCOPY-COVERED.csv : le libellé validé du référentiel prime) ;
//  - complément d'inventaire (B2-04-MICROCOPY-COMPLEMENT.csv, à confirmer) : même contrôle ;
//  - harmonisations : « every 2nd sample », « Dropped events » ; aucune forme écartée ;
//  - audit : littéraux de ui/ (hors commentaires, hors clés de recherche de nomenclatureText et constantes de famille)
//    contenant une lettre française ou un mot français courant ; exception documentée : DiagnosticEditor (hors produit).
namespace {

std::vector<std::vector<std::string>> readCsv(const std::string& path) {
  std::vector<std::vector<std::string>> rows;
  juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(juce::String(path));
  if (!f.existsAsFile()) return rows;
  const std::string s = f.loadFileAsString().toStdString();
  std::vector<std::string> row;
  std::string field;
  bool quoted = false;
  for (size_t i = 0; i < s.size(); ++i) {
    const char c = s[i];
    if (quoted) {
      if (c == '"' && i + 1 < s.size() && s[i + 1] == '"') field += '"', ++i;
      else if (c == '"') quoted = false;
      else field += c;
    } else if (c == '"') quoted = true;
    else if (c == ',') row.push_back(field), field.clear();
    else if (c == '\n' || c == '\r') {
      if (c == '\r' && i + 1 < s.size() && s[i + 1] == '\n') ++i;
      row.push_back(field), field.clear();
      rows.push_back(row), row.clear();
    } else field += c;
  }
  if (!field.empty() || !row.empty()) row.push_back(field), rows.push_back(row);
  if (!rows.empty() && !rows[0].empty() && rows[0][0].rfind("\xef\xbb\xbf", 0) == 0) rows[0][0] = rows[0][0].substr(3);  // BOM
  return rows;
}

std::string sourceOf(const std::string& file) {
  juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(juce::String(file));
  return f.existsAsFile() ? f.loadFileAsString().toStdString() : std::string();
}

std::string harmonized(std::string p) {  // addendum B2-04 §4.2
  const std::pair<std::string, std::string> h[] = {{"every second sample", "every 2nd sample"}, {"1 of 2 samples", "every 2nd sample"},
                                                    {"Lost events", "Dropped events"}, {"\\nlost events      ", "\\ndropped events   "}};
  for (const auto& [a, b] : h)
    for (size_t k = p.find(a); k != std::string::npos; k = p.find(a, k + b.size())) p.replace(k, a.size(), b);
  return p;
}

bool frenchLiteral(const std::string& s) {
  // lettres françaises (hors symboles employés en anglais : → ‹ › · … “ ” − ± ≤ ≠ — – ○ ● × °)
  static const char* letters[] = {"\xc3\xa0", "\xc3\xa2", "\xc3\xa7", "\xc3\xa8", "\xc3\xa9", "\xc3\xaa", "\xc3\xab", "\xc3\xae", "\xc3\xaf", "\xc3\xb4",
                                  "\xc3\xb9", "\xc3\xbb", "\xc3\xbc", "\xc5\x93", "\xc3\x80", "\xc3\x87", "\xc3\x88", "\xc3\x89", "\xc3\x8a", "\xc3\x94",
                                  "\xc2\xab", "\xc2\xbb"};
  for (const char* l : letters)
    if (s.find(l) != std::string::npos) return true;
  static const std::set<std::string> words{"de", "du", "des", "la", "le", "les", "et", "une", "sans", "avec", "pour", "par", "sur", "dans", "aucun",
                                           "aucune", "jamais", "valeur", "valeurs", "moteur", "moteurs", "banque", "forme", "courbe", "lecture",
                                           "hauteur", "cellule", "piste", "largeur", "suivant", "absente", "oui", "commun", "matrice", "niveau",
                                           "enveloppe", "sortie", "verrou", "verrous", "graine", "trames", "profil", "voix", "temps", "axe",
                                           "moniteur", "garde", "borne", "limiteur", "journal", "perdus", "liens", "usine", "accordage", "chemin",
                                           "neuve", "ajoutee", "ajoutée", "retiree", "retirée", "mesure",
                                           // élargissement après contre-vérification lexicale (fréquences fr / en) : « inactif » et « entier exact »
                                           // avaient échappé à la liste initiale
                                           "entier", "inactif", "actif", "refus", "hors", "registre", "titre", "retirer", "ajouter", "filtrer", "ou",
                                           "appliquer", "reprendre", "enregistrer", "favori", "restaurer", "projet", "apprendre", "annuler",
                                           "apprentissage", "capturer", "maintenant", "effacer", "topologie", "virgules", "saisie", "plage", "globale",
                                           "ouvrir", "autoriser", "reseau", "rendu", "statique", "provisoire", "suspendu", "suspendue", "armements",
                                           "ordre", "effectif", "filtre", "suiveurs", "chaine", "caractere", "aleatoire", "defaut", "epingler",
                                           "separes", "revoquee", "autorisee", "accordee", "parametre", "echantillon", "echantillons", "donnee",
                                           "donnees", "fermer", "supprimer", "charger", "sauvegarder", "sauvegarde", "nouveau", "nouvelle",
                                           "precedent", "precedente", "suivante", "fichier", "dossier", "erreur", "attente", "desactivee", "activee",
                                           "liaison", "liaisons", "aucunes", "seulement", "toujours", "entre", "apres", "avant",
                                           // B2-05 (ENG-TEXT) : mots des messages du moteur, en ASCII sans accent ; les homographes
                                           // anglais (long, plus, fin, charge, grand, court, source, rate, point, capture…) sont exclus
                                           "etat", "etats", "refuse", "refusee", "migre", "conservee", "ignores", "rearmer", "manuellement",
                                           "sauvegarde", "sauvegardee", "appliquee", "ajoutee", "modifiee", "retiree", "inconnue", "inconnu",
                                           "enregistree", "exportee", "supprimee", "apprenable", "automatisable", "armement", "autonome",
                                           "autonomes", "suspendus", "jusqu", "cette", "reste", "aussi", "neuve", "explicite", "enregistrement",
                                           "reel", "arret", "debut", "autorisation", "autorises", "bloquee", "perimee", "commande",
                                           "modulable", "supporte", "atteint", "suiveur", "amont", "matrice", "connexions", "identifiant",
                                           "duplique", "dupliquee", "invalide", "finie", "entiere", "integree", "echantillon", "integrite",
                                           "verifiee", "emplacement", "trop", "vide", "tete", "ecrit", "recente", "futurs", "contenu", "ligne",
                                           "noeud", "classe", "causale", "profondeur", "polarite", "drapeaux", "qualite", "incomplet",
                                           "incoherente", "manquant", "paire", "autorisee", "boucle", "graphe", "cyclique", "ajout", "deja",
                                           "presente", "canaux", "fini", "introuvable", "volumineux", "ecriture", "interrompue", "longueur",
                                           "limites", "edition", "pris", "usine", "persistant", "taille", "donnees", "bornes", "geste",
                                           "topologie", "chargement", "banque", "courbe", "retrait", "lecture", "rendu", "hors", "temps"};
  std::string tok;
  for (size_t i = 0; i <= s.size(); ++i) {
    char c = i < s.size() ? s[i] : ' ';
    if (c == '\\' && i + 1 < s.size()) {  // séquence d'échappement (\n, \t...) : séparateur
      c = ' ';
      ++i;
    }
    if (std::isalpha(static_cast<unsigned char>(c))) tok += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    else {
      if (!tok.empty() && words.count(tok) > 0) return true;
      tok.clear();
    }
  }
  return false;
}

// clé de recherche de nomenclatureText (libellé actuel du référentiel, jamais affiché) ou constante de famille
bool lookupKeyBefore(std::string pre) {
  while (!pre.empty() && pre.back() == ' ') pre.pop_back();
  const std::string utf = "juce::String::fromUTF8(";
  if (pre.size() >= utf.size() && pre.compare(pre.size() - utf.size(), utf.size(), utf) == 0) pre.resize(pre.size() - utf.size());
  while (!pre.empty() && pre.back() == ' ') pre.pop_back();
  if (pre.empty()) return false;
  if (pre.back() == '=') {  // inline constexpr const char* kField = "Champ"
    const auto k = pre.rfind(" k");
    return k != std::string::npos && pre.find("constexpr") != std::string::npos;
  }
  if (pre.back() != ',') return false;
  pre.pop_back();
  const auto k = pre.rfind("nomen::k");
  return k != std::string::npos && pre.find("nomenclatureText(") != std::string::npos && k > pre.find("nomenclatureText(");
}

// occurrences d'un littéral hors clés de recherche de nomenclatureText (affichables)
int displayedOccurrences(const std::string& content, const std::string& literal) {
  int n = 0;
  for (size_t k = content.find(literal); k != std::string::npos; k = content.find(literal, k + literal.size())) {
    const size_t lineStart = content.rfind('\n', k);
    n += lookupKeyBefore(content.substr(lineStart == std::string::npos ? 0 : lineStart + 1, k - (lineStart == std::string::npos ? 0 : lineStart + 1))) ? 0 : 1;
  }
  return n;
}

}  // namespace

// audit partagé avec B2-05 (ENG-TEXT, MICRO-COLON)
bool b2FrenchLiteral(const std::string& s) { return frenchLiteral(s); }
bool b2LookupKeyBefore(const std::string& pre) { return lookupKeyBefore(pre); }

void testB204Microcopy() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-04 : microcopie M-1]\n");
  const std::string dir = "docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/";
  const auto m1 = readCsv(dir + "B2-04-MICROCOPY.csv");
  const auto covered = readCsv(dir + "B2-04-MICROCOPY-COVERED.csv");
  const auto complement = readCsv(dir + "B2-04-MICROCOPY-COMPLEMENT.csv");
  std::set<std::string> coveredKeys;
  for (size_t i = 1; i < covered.size(); ++i)
    if (covered[i].size() >= 2) coveredKeys.insert(covered[i][0] + '\x1f' + covered[i][1]);
  std::map<std::string, std::string> src;
  auto text = [&](const std::string& f) -> const std::string& {
    if (src.count(f) == 0) src[f] = sourceOf(f);
    return src[f];
  };
  // B2-06 : proposition M-1 remplacée par une correction de contenu enregistrée (écart, à confirmer par le propriétaire)
  std::map<std::string, std::string> superseded;
  {
    const auto sup = readCsv("docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-M1-SUPERSEDED.csv");
    for (size_t i = 1; i < sup.size(); ++i)
      if (sup[i].size() >= 3) superseded[sup[i][0] + '\x1f' + sup[i][1]] = sup[i][2];
  }
  // R2-J : texte validé retiré de son fichier par une décision du propriétaire (recette R2-H), ou déplacé dans un autre
  // fichier. Liste déclarée et fermée : « déplacé » exige le littéral dans le nouveau fichier ; chaque ligne doit servir.
  std::map<std::string, std::string> retiredJ;  // (fichier, texte validé) -> nouveau fichier ("" : retiré)
  std::set<std::string> retiredUsed;
  int retiredRows = 0, retiredBad = 0, retiredM1 = 0;
  // ménage du code (2026-12-05, choix du propriétaire « Ménage du code ») : même règle pour les textes de l'ancienne
  // ENGINEERING (ancien outil BANK LAB compris) et de l'ancien Inspector, retirés du code avec eux
  for (const char* path : {"docs/ARCH-UI-04-R2/J-PERFORMANCE/R2-J-M1-RETIRED.csv", "docs/ARCH-UI-04-R2/S-ENGINEERING/S-M1-RETIRED.csv"}) {
    const auto ret = readCsv(path);
    for (size_t i = 1; i < ret.size(); ++i)
      if (ret[i].size() >= 6) retiredJ[ret[i][0] + '\x1f' + ret[i][1]] = ret[i][4];
  }
  const auto retired = [&](const std::string& file, const std::string& validated) {
    const auto it = retiredJ.find(file + '\x1f' + validated);
    if (it == retiredJ.end()) return false;
    retiredUsed.insert(it->first);
    ++retiredRows;
    if (!it->second.empty() && text(it->second).find('"' + validated + '"') == std::string::npos) {
      ++retiredBad;
      tk::info("M1-APPLY : texte declare deplace mais absent de %s : %s", it->second.c_str(), validated.c_str());
    }
    return true;
  };
  int rowsM1 = 0, applied = 0, identical = 0, coveredRows = 0, residual = 0, missingProposal = 0, supersededRows = 0;
  std::string firstResidual, firstMissing;
  for (size_t i = 1; i < m1.size(); ++i) {
    const auto& r = m1[i];
    if (r.size() < 6 || r[5] == "R\xc3\xa9" "f\xc3\xa9rentiel") continue;  // groupe « Référentiel » : libellés P1 / P2 / P3
    ++rowsM1;
    const std::string& file = r[0];
    const std::string cur = '"' + r[3] + '"', prop = '"' + harmonized(r[4]) + '"';
    const auto& s = text(file);
    if (coveredKeys.count(file + '\x1f' + r[3]) > 0) {
      ++coveredRows;
      continue;
    }
    if (r[3] == harmonized(r[4])) {
      ++identical;
      continue;
    }
    const bool curGone = displayedOccurrences(s, cur) == 0, propHere = s.find(prop) != std::string::npos;
    if (!curGone) {
      ++residual;
      if (firstResidual.empty()) firstResidual = file + " : " + r[3];
      tk::info("M1-APPLY : litteral M-1 restant %s : %s", file.c_str(), r[3].c_str());
    } else if (!propHere && superseded.count(file + '\x1f' + harmonized(r[4])) > 0 && s.find('"' + superseded[file + '\x1f' + harmonized(r[4])] + '"') != std::string::npos) {
      ++supersededRows;
      tk::info("M1-APPLY : proposition remplacee (B2-06) %s : %s", file.c_str(), harmonized(r[4]).c_str());
    } else if (!propHere && retired(file, harmonized(r[4]))) {
      ++retiredM1;
      tk::info("M1-APPLY : proposition retiree ou deplacee (R2-J) %s : %s", file.c_str(), harmonized(r[4]).c_str());
    } else if (!propHere) {
      ++missingProposal;
      if (firstMissing.empty()) firstMissing = file + " : " + harmonized(r[4]);
      tk::info("M1-APPLY : proposition absente %s : %s", file.c_str(), harmonized(r[4]).c_str());
    } else ++applied;
  }
  int compRows = 0, compApplied = 0, compBad = 0;
  for (size_t i = 1; i < complement.size(); ++i) {
    const auto& r = complement[i];
    if (r.size() < 3) continue;
    ++compRows;
    const auto& s = text(r[0]);
    bool ok = displayedOccurrences(s, '"' + r[1] + '"') == 0 && s.find('"' + r[2] + '"') != std::string::npos;
    if (!ok && displayedOccurrences(s, '"' + r[1] + '"') == 0 && retired(r[0], r[2])) ok = true;  // R2-J : retiré ou déplacé, déclaré
    ++(ok ? compApplied : compBad);
    if (!ok) tk::info("M1-APPLY : complement non applique %s : %s", r[0].c_str(), r[1].c_str());
  }
  // harmonisations : aucune forme écartée dans les sources de l'interface ; audit des littéraux français
  int rejectedForms = 0, frenchLeft = 0, scanned = 0;
  std::string firstFrench;
  juce::Array<juce::File> files;
  for (const char* d : {"ui", "ui/r2"})
    for (const char* pat : {"*.cpp", "*.h"}) files.addArray(juce::File::getCurrentWorkingDirectory().getChildFile(d).findChildFiles(juce::File::findFiles, false, pat));
  for (const auto& f : files) {
    const auto name = f.getFileName();
    if (name.startsWith("DiagnosticEditor")) continue;  // éditeur de diagnostic hors produit (jamais créé par le plugin)
    const std::string content = f.loadFileAsString().toStdString();
    for (const char* bad : {"every second sample", "1 of 2 samples", "Lost events", "lost events"}) rejectedForms += content.find(bad) != std::string::npos ? 1 : 0;
    std::istringstream in(content);
    std::string line;
    int ln = 0;
    bool block = false;
    while (std::getline(in, line)) {
      ++ln;
      std::string code;
      bool q = false;
      for (size_t i = 0; i < line.size(); ++i) {  // retire les commentaires hors littéraux
        if (block) {
          if (line.compare(i, 2, "*/") == 0) block = false, ++i;
          continue;
        }
        if (line[i] == '"' && (i == 0 || line[i - 1] != '\\')) q = !q;
        if (!q && line.compare(i, 2, "//") == 0) break;
        if (!q && line.compare(i, 2, "/*") == 0) {
          block = true;
          ++i;
          continue;
        }
        code += line[i];
      }
      for (size_t a = code.find('"'); a != std::string::npos;) {
        size_t b = a + 1;
        while (b < code.size() && !(code[b] == '"' && code[b - 1] != '\\')) ++b;
        if (b >= code.size()) break;
        const std::string lit = code.substr(a + 1, b - a - 1);
        ++scanned;
        if (lit.size() >= 2 && !lookupKeyBefore(code.substr(0, a)) && frenchLiteral(lit)) {
          ++frenchLeft;
          if (firstFrench.empty()) firstFrench = name.toStdString() + ":" + std::to_string(ln) + " " + lit;
          tk::info("M1-APPLY : litteral francais %s:%d %s", name.toRawUTF8(), ln, lit.c_str());
        }
        a = code.find('"', b + 1);
      }
    }
  }
  const bool retiredClosed = retiredUsed.size() == retiredJ.size() && retiredBad == 0;  // chaque ligne déclarée sert, tout texte déplacé est retrouvé
  const bool ok = rowsM1 == 211 && residual == 0 && missingProposal == 0 && applied + identical + coveredRows + supersededRows + retiredM1 == rowsM1 && compBad == 0 && compRows > 0 &&
                  rejectedForms == 0 && frenchLeft == 0 && scanned > 0 && retiredClosed;
  TK_CHECK(ok);
  tk::result("M1-APPLY", ok,
             "%d lignes M-1 : appliquees %d, identiques %d, couvertes par P1/P2/P3 %d, remplacees par une correction B2-06 %d, retirees ou deplacees par decision R2-J ou menage R2-S %d (liste de %d lignes, fermee %d, deplacements introuvables %d), litteraux restants %d%s%s, propositions absentes %d%s%s ; complement "
             "d'inventaire %d / %d applique (a confirmer) ; formes ecartees presentes %d ; audit : %d litteraux, francais affiches restants %d%s%s",
             rowsM1, applied, identical, coveredRows, supersededRows, retiredM1, static_cast<int>(retiredJ.size()), retiredClosed ? 1 : 0, retiredBad, residual, firstResidual.empty() ? "" : " premier ", firstResidual.c_str(), missingProposal,
             firstMissing.empty() ? "" : " premiere ", firstMissing.c_str(), compApplied, compRows, rejectedForms, scanned, frenchLeft,
             firstFrench.empty() ? "" : " premier ", firstFrench.c_str());
}
