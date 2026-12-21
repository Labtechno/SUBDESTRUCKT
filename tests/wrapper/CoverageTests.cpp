// SUBDESTRUCKT — ARCH-UI-04-R2-B2-04 : mesure CE-B2-09 de la couverture R1 réelle du Design System (subdestruckt_wrapper_tests).
// Critère COV-R1 (B2-ACCEPTANCE-CRITERIA.md ; B2-00-ADDENDUM-B2-04.md §4), enregistré avant mesure :
//   couverture R1 mesurée selon les six dimensions de CE-B2-09, par famille, espace, zone (barre, vue, Inspector), zoom et
//   configuration ; même balayage que NC-G, TRK-G et PLAS-G (12 configurations d'UI04-CLIP, tous les contextes) ;
//   PASS si : chaque famille est vue ; chaque occurrence qui garde le rendu 0.4.1 a un motif publié et un lot prévu ;
//   chaque dénominateur mesuré (occurrences visibles par famille) est égal à la valeur publiée dans
//   B2-04-COVERAGE-DENOMINATORS.csv, et tout écart avec la référence de B2-03 y porte une justification.
//   R2-C (C-03, enregistré avant mesure dans C-PERFORMANCE/README.md) : dénominateurs republiés dans
//   C-PERFORMANCE/C-COVERAGE-DENOMINATORS.csv ; tout écart avec la valeur publiée à la clôture de R2-B2 y est justifié.
//
// Six dimensions (addendum §4) : (1) famille intégrée dans le code ; (2) composant éligible au rendu R1 (un peintre R1 existe
// pour ce type de composant) ; (3) occurrence rendue en R1 ; (4) occurrence qui garde le rendu 0.4.1 ; (5) motif ; (6) lot.
// Lot prévu : règle de responsabilité de B2-04-PREPARATION.md §6 (barre et PERFORMANCE : R2-C ; SOUND DESIGN : R2-D ;
// ENGINEERING et Inspector : R2-E ; montures repliées par DB2-12 B : R2-E).
//
// Familles (classes de production) : NEXUS (ContinuousControl rotatif, toujours R1), PLASMA (ContinuousControl linéaire),
// NEURAL CELL, ActionCell (hors PANIC), PANIC, SYNAPTIC TRACK (SynapticTrack et sélecteur du moniteur), onglets (TabStrip),
// Cybernetic HUD (afficheurs et montures : HudDisplay, ScopeView, XYView, NetworkView, éditeurs d'enveloppe et de courbe,
// OpticalDisplay, éditeur de banque ; crête de la barre, texte 0.4.1 sans peintre R1, EC-25), VALUE FIELD (R2-C : cases de
// valeur du Core, ValueField).
//
// SBD_COV_BEFORE (définition de compilation) : mesure du code de B2-03 (`b5552a5`), sans les montures plates de DB2-12 B.
// Sorties (si SBD_B2_OUT désigne un dossier) : cov-r1-synthese.csv (comptes par famille, espace, zone, configuration, zoom,
// rendu et motif) et cov-r1-composants.csv (occurrences par composant).
#include <juce_gui_basics/juce_gui_basics.h>

#include <map>
#include <set>
#include <string>
#include <tuple>
#include <typeinfo>

#include "TestKit.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/NeuralViews.h"
#include "ui/Views.h"
#include "ui/TensorView.h"
#include "ui/MicroChoice.h"
#include "ui/r2/ComponentIds.h"

using namespace sbd;

namespace {

enum class Fam { Nexus, Plasma, NeuralCell, ActionCell, Panic, Synaptic, Tabs, Hud, Field, Count };
const char* famName(Fam f) {
  static const char* n[] = {"NEXUS", "PLASMA", "NEURAL CELL", "ActionCell", "PANIC", "SYNAPTIC TRACK", "Onglets", "Cybernetic HUD", "VALUE FIELD"};
  return n[static_cast<int>(f)];
}

struct Occ {
  Fam fam = Fam::Count;
  bool eligible = true, r1 = false;
  std::string why, key;
};

std::string idOrText(const juce::Component& c, const juce::String& text) {
  return c.getComponentID().isNotEmpty() ? c.getComponentID().toStdString() : text.toStdString();
}

std::string boundKey(const ui::BoundControl& b, const juce::Component& c, const juce::String& text) {
  const auto id = b.boundId();
  if (id != ParamId::Count) return paramSpec(id).stableId;
  return idOrText(c, text);
}

const char* hudVariantName(sbd::r2::HudVariant v) {
  static const char* n[] = {"Numeric", "Scope", "Spectrum", "Wavetable", "ModCurve", "Envelope", "Meter", "Autonomy", "Diagnostic"};
  return n[static_cast<int>(v)];
}

const std::string kFlat = "DB2-12 option B : cadre plat d\xc3\xa9" "finitif (d\xc3\xa9" "cision du propri\xc3\xa9" "taire du 2026-11-30, E-11)";

bool classify(ui::MainEditor& m, juce::Component* c, Occ& o) {
  o = {};
  if (auto* keys = dynamic_cast<ui::TensorKeys*>(c)) {
    o.fam = paramSpec(keys->boundId()).type == ParamType::Bool ? Fam::NeuralCell : Fam::Synaptic;
    o.key = paramSpec(keys->boundId()).stableId;
    o.r1 = true;
    return true;
  }
  if (auto* menu = dynamic_cast<ui::MicroChoice*>(c); menu && isTensorParam(menu->boundId())) {
    o.fam = Fam::Synaptic;
    o.key = paramSpec(menu->boundId()).stableId;
    o.r1 = true;
    return true;
  }
  if (dynamic_cast<ui::TensorTrackChoice*>(c) || dynamic_cast<ui::TensorButton*>(c) ||
      dynamic_cast<ui::TensorGrid*>(c) || dynamic_cast<ui::TensorCompose*>(c) ||
      dynamic_cast<ui::TensorCompose*>(c->getParentComponent())) {
    o.key = c->getComponentID().toStdString();
    if (!ui::ids::isRegistered(c->getComponentID())) return false;
    if (dynamic_cast<ui::TensorGrid*>(c) || dynamic_cast<ui::TensorCompose*>(c))
      o.fam = Fam::Hud;
    else if (dynamic_cast<ui::TensorTrackChoice*>(c) || o.key == "action:t5.compose.curve" ||
             o.key == "action:t5.compose.root" || o.key == "action:t5.compose.scale")
      o.fam = Fam::Synaptic;
    else if (o.key == "action:t5.compose.density" || o.key == "action:t5.compose.tie" ||
             o.key == "action:t5.compose.amount")
      o.fam = Fam::Nexus;
    else if (o.key == "action:t5.compose.range") o.fam = Fam::Field;
    else o.fam = Fam::ActionCell;
    o.r1 = true;
    return true;
  }
  if (c == &m.panicButton()) {
    auto* a = dynamic_cast<ui::ActionCell*>(c);
    o.fam = Fam::Panic;
    o.r1 = a != nullptr && a->r1();
    o.why = o.r1 ? "" : (a != nullptr ? a->r1BlockReason().toStdString() : "PANIC hors ActionCell");
    o.key = "bar.panic";
    return true;
  }
  if (auto* cc = dynamic_cast<ui::ContinuousControl*>(c)) {
    o.key = boundKey(*cc, *c, {});
    if (cc->form() == ui::Form::Rotary) {
      o.fam = Fam::Nexus;
      o.r1 = true;  // NEXUS : toujours R1 (B2-03.1)
    } else {
      o.fam = Fam::Plasma;
      o.r1 = cc->plasmaR1();
      if (!o.r1) o.why = cc->plasmaBlockReason().toStdString();
    }
    return true;
  }
  if (auto* vf = dynamic_cast<ui::ValueField*>(c)) {  // R2-C : case de valeur du Core (fenêtre de valeur NEXUS seule, peintre R1 paintField)
    o.fam = Fam::Field;
    o.key = boundKey(*vf, *c, {});
    o.r1 = true;
    return true;
  }
  if (auto* n = dynamic_cast<ui::NeuralCell*>(c)) {
    o.fam = Fam::NeuralCell;
    o.key = boundKey(*n, *c, n->getButtonText());
    o.r1 = n->r1();
    if (!o.r1) o.why = n->r1BlockReason().toStdString();
    return true;
  }
  if (auto* a = dynamic_cast<ui::ActionCell*>(c)) {
    o.fam = Fam::ActionCell;
    o.key = idOrText(*c, a->getButtonText());
    o.r1 = a->r1();
    if (!o.r1) o.why = a->r1BlockReason().toStdString();
    return true;
  }
  if (auto* t = dynamic_cast<ui::SynapticTrack*>(c)) {
    o.fam = Fam::Synaptic;
    o.key = boundKey(*t, *c, {});
    o.r1 = t->r1();
    if (!o.r1) o.why = t->r1BlockReason().toStdString();
    return true;
  }
  if (dynamic_cast<ui::ModeSelector*>(c) != nullptr) {  // sélecteur du moniteur (M21) : peintre SYNAPTIC en segments
    o.fam = Fam::Synaptic;
    o.key = "monitor.mode";
    o.r1 = true;
    return true;
  }
  if (auto* t = dynamic_cast<ui::TabStrip*>(c)) {
    o.fam = Fam::Tabs;
    o.key = "tabs:" + (t->count() > 0 ? t->name(0).toStdString() : std::string("?")) + "+" + std::to_string(t->count());
    o.r1 = t->r1();
    if (!o.r1) o.why = "gabarit d'onglets non tenu";
    return true;
  }
  // ---- Cybernetic HUD
  o.fam = Fam::Hud;
  if (auto* h = dynamic_cast<ui::HudDisplay*>(c)) {
    o.key = std::string("hud:") + hudVariantName(h->variant());
#ifndef SBD_COV_BEFORE
    o.r1 = !h->flatMount();
#else
    o.r1 = true;
#endif
    if (!o.r1) o.why = kFlat;
    return true;
  }
  if (auto* nv = dynamic_cast<ui::NetworkView*>(c)) {
    o.key = "hud:network";
#ifndef SBD_COV_BEFORE
    o.r1 = !nv->flatMount();
#else
    juce::ignoreUnused(nv);
    o.r1 = true;
#endif
    if (!o.r1) o.why = kFlat;
    return true;
  }
  // R2-F (F-03a à F-03c, règle de F-03-0) : vues NEURAL et cartes de focus des trois outils réseau, montures plates (DB2-12 B, définitif)
  const bool matrixCard = std::string(typeid(*c).name()).find("MatrixCard") != std::string::npos;  // classe locale d'EngineeringView.cpp (F-03c)
  if (dynamic_cast<ui::NeuralView*>(c) != nullptr || dynamic_cast<ui::RouteFocusCard*>(c) != nullptr || matrixCard) {
    o.key = dynamic_cast<ui::NeuralView*>(c) != nullptr ? "hud:neural" : "hud:focus-card";
#ifndef SBD_COV_BEFORE
    o.r1 = false;
    o.why = kFlat;
#else
    o.r1 = true;
#endif
    return true;
  }
  const auto mountR1 = [&o](const char* key) {  // afficheur ou monture R1 sans repli possible dans le code mesuré
    o.key = key;
    o.r1 = true;
    return true;
  };
  if (dynamic_cast<ui::ScopeView*>(c) != nullptr) return mountR1("hud:scope");
  if (dynamic_cast<ui::XYView*>(c) != nullptr) return mountR1("hud:xy");
  if (dynamic_cast<ui::EnvelopeEditor*>(c) != nullptr) return mountR1("hud:envelope-editor");
  if (dynamic_cast<ui::PointCurveEditor*>(c) != nullptr) return mountR1("hud:curve-editor");
  if (dynamic_cast<ui::OpticalDisplay*>(c) != nullptr) return mountR1("hud:optical");
  if (std::string(typeid(*c).name()).find("WaveEditor") != std::string::npos) {  // classe locale d'EngineeringView.cpp
    o.key = "hud:bank-editor";
#ifndef SBD_COV_BEFORE
    o.r1 = false;  // WaveEditor::paint : cadre 0.4.1 plat (DB2-12 B), état fixé par le code
    o.why = kFlat;
#else
    o.r1 = true;
#endif
    return true;
  }
  return false;
}

std::string lotFor(const Occ& o, const std::string& zone, int space) {
  if (o.why.rfind("DB2-12", 0) == 0) return "aucun (DB2-12 B, exception definitive)";
  if (zone == "barre") return "R2-C (barre)";
  if (zone == "Inspector") return "R2-E (Inspector)";
  if (space == 0) return "R2-C (PERFORMANCE)";
  if (space == 1) return "R2-D (SOUND DESIGN)";
  if (space == 3) return "T5 (TENSOR)";
  return "R2-E (ENGINEERING)";
}

void collectAll(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAll(*ch, out);
  }
}

std::vector<std::vector<std::string>> readSemicolonCsv(const std::string& path) {
  std::vector<std::vector<std::string>> rows;
  const juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(juce::String(path));
  if (!f.existsAsFile()) return rows;
  juce::StringArray lines;
  lines.addLines(f.loadFileAsString());
  for (const auto& l : lines) {
    if (l.trim().isEmpty()) continue;
    juce::StringArray cells;
    cells.addTokens(l, ";", "\"");
    std::vector<std::string> r;
    for (const auto& c : cells) r.push_back(c.unquoted().trim().toStdString());
    rows.push_back(r);
  }
  return rows;
}

}  // namespace

void testCoverageR1() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-04 : couverture R1 CE-B2-09 (COV-R1)]\n");
  SubdestrucktProcessor p;
  p.prepareToPlay(48000.0, 256);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
  auto* mp = dynamic_cast<ui::MainEditor*>(ed.get());
  if (mp == nullptr) {
    tk::result("COV-R1", false, "editeur principal indisponible");
    return;
  }
  auto& m = *mp;
  static const char* spaceNames[] = {"PERFORMANCE", "SOUND DESIGN", "ENGINEERING", "TENSOR"};
  // synthèse : famille, espace, zone, configuration, zoom, rendu, motif -> occurrences
  std::map<std::tuple<int, int, std::string, std::string, int, int, std::string>, int> synth;
  std::map<std::tuple<int, std::string, std::string>, std::pair<int, int>> perComponent;  // famille, zone, clé -> (vues, R1)
  const int nf = static_cast<int>(Fam::Count);
  std::vector<int> seen(nf, 0), eligible(nf, 0), r1(nf, 0);
  int noReason = 0, contexts = 0, configs = 0;
  std::vector<int> t5Seen(nf, 0), t5R1(nf, 0);
  int t5Contexts = 0, t5Bad = 0, menus = 0, targets = 0, switches = 0;
  std::set<std::string> parameterSet;
  std::map<std::string, int> lots;
  for (auto sz : {std::pair<int, int>{1440, 900}, {2560, 1600}, {1920, 1200}})
    for (int z : {75, 100, 125, 150}) {
      ++configs;
      m.setSize(sz.first, sz.second);
      m.setZoomPercent(z);
      m.setInspectorOpen(sz.first != 2560);  // J2 : état fermé de la deuxième configuration
      const std::string cfg = std::to_string(sz.first) + "x" + std::to_string(sz.second);
      for (int s = 0; s < 4; ++s)
        for (int t = 0; t < m.numTabs(s); ++t)
          for (int k = 0; k < m.numSubContexts(s, t); ++k) {
            m.showSubContext(s, t, k);
            m.refreshLayout();
            if (s == 3) ++t5Contexts;
            else ++contexts;
            std::set<std::string> expected;
            auto* view = dynamic_cast<ui::TensorView*>(m.viewport().getViewedComponent());
            if (s == 3) {
              if (!view || view->tracks().selected() != k) ++t5Bad;
              for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
                if (i >= idx(ParamId::TensorCurveAEnabled) && i <= idx(ParamId::TensorCurveDLevel) &&
                    (i - idx(ParamId::TensorCurveAEnabled)) / 6 != k) continue;
                expected.insert(paramSpec(static_cast<ParamId>(i)).stableId);
              }
              // COMPOSE démarre sur RANDOM. Trois réglages n'apparaissent qu'en
              // ALTER, deux touches de banque sont propres au format compact.
              for (const std::string id : ui::ids::registered()) {
                if (id.rfind("action:t5.", 0) != 0 && id.rfind("nav:t5/", 0) != 0) continue;
                if (id == "action:t5.compose.musical" || id == "action:t5.compose.free" || id == "action:t5.compose.amount") continue;
                if (id.rfind("nav:t5/bank/", 0) == 0 && view && view->getWidth() >= 1400) continue;
                expected.insert(id);
              }
            }
            std::vector<juce::Component*> all;
            collectAll(m, all);
            for (auto* c : all) {
              if (!m.isVisibleInEditor(c)) continue;
              Occ o;
              if (!classify(m, c, o)) continue;
              const std::string zone = m.barComponent().isParentOf(c) || c == &m.barComponent() ? "barre"
                                       : m.inspector().isParentOf(c)                              ? "Inspector"
                                                                                                  : "vue";
              const int f = static_cast<int>(o.fam);
              if (s != 3) {
                ++seen[f];
                eligible[f] += o.eligible ? 1 : 0;
                r1[f] += o.r1 ? 1 : 0;
              } else {
                ++t5Seen[f];
                t5R1[f] += o.r1;
                if (view && view->isParentOf(c)) {
                  if (!expected.erase(o.key) || c->getBounds().isEmpty() || !o.r1) ++t5Bad;
                  ++targets;
                  if (auto* bound = dynamic_cast<ui::BoundControl*>(c)) {
                    parameterSet.insert(o.key);
                    switches += bound->boundId() == ParamId::TensorEnabled;
                    if (c->getComponentID() != ui::ids::param(bound->boundId())) ++t5Bad;
                  }
                  menus += dynamic_cast<ui::MicroChoice*>(c) != nullptr;
                  if (auto* grid = dynamic_cast<ui::TensorGrid*>(c)) {
                    for (int i = 0; i < static_cast<int>(ui::TensorGrid::Zone::Policy); ++i) {
                      const auto box = grid->box(static_cast<ui::TensorGrid::Zone>(i));
                      if (box.isEmpty() || !grid->getLocalBounds().contains(box) || !expected.erase(ui::tensorGridId(i))) ++t5Bad;
                      ++targets;
                    }
                  }
                }
              }
              if (!o.r1 && o.why.empty()) ++noReason;
              if (!o.r1) ++lots[lotFor(o, zone, s)];
              ++synth[{f, s, zone, cfg, z, o.r1 ? 1 : 0, o.why}];
              auto& pc = perComponent[{f, zone, o.key}];
              ++pc.first;
              pc.second += o.r1 ? 1 : 0;
            }
            if (!expected.empty()) t5Bad += static_cast<int>(expected.size());
          }
    }
  // dénominateurs publiés (avant / après B2-04, justification de tout écart)
  // R2-C (C-03) : la composition miroir de PERFORMANCE déplace des occurrences entre familles ; les dénominateurs sont
  // republiés dans C-COVERAGE-DENOMINATORS.csv (avant = valeur publiée à la clôture de R2-B2, B2-04-COVERAGE-DENOMINATORS.csv)
  // R2-D (D-04) : republication (avant = valeur publiée à la clôture de R2-C) : colonnes masquées en SOLO
  // R2-E (E-02c) : republication (avant = valeur publiée à la clôture de R2-D) : Inspector en bande basse
  // R2-F (F-03a) : republication (avant = valeur publiée à la clôture de R2-E) : sous-contextes NEURAL et TABLE de FM NETWORK
  // R2-G (G-03a) : republication (avant = valeur publiée à la clôture de R2-F) : interrupteur REACTIVE DISPLAY de DIAGNOSTICS
  // R2-J : republication (avant = valeur publiée à la clôture de R2-G) : nouvelle composition de PERFORMANCE
  // R2-K (K-7) : republication (avant = valeur publiée à la clôture de R2-J) : nouvelle PERFORMANCE (maquette n° 8)
  // R2-M (M-6) : republication (avant = valeur publiée à la clôture de R2-K) : nouveau SOUND DESIGN en service
  // MM-4 : republication (avant = valeur publiée à la clôture de R2-M) : second contexte « options montrées » de MODULATION
  // R2-O (O-2) : republication (avant = valeur publiée par MM-4) : page MATRIX en service (décision du 2026-12-04, 15 h 57)
  // R2-R : republication (avant = valeur publiée par R2-O, O-2) : nouvelle page BANK LAB en service (2026-12-05, 8 h 54)
  // R2-S : republication (avant = valeur publiée par R2-R) : nouvelle ENGINEERING (SETUP, TOOLS, rangée unique), lue quand
  // elle est allumée (mise en service ou simulation des bancs)
  // R2-T : republication (avant = valeur publiée par R2-S) : troisième PERFORMANCE (réglages du type choisi, réseau retiré)
  // Remise en ordre, phase 3 : republication (avant = valeur publiée par R2-T) : intégration CYBERNETIC DAY des maquettes
  // validées le 2026-12-07 (six pages de SOUND DESIGN, 16 contextes de liaison de la page FM, MATRIX en cartes, ENGINEERING
  // en cinq pages) ; 432 contextes au lieu de 240
  const auto den = readSemicolonCsv("docs/REMISE-EN-ORDRE-COVERAGE-DENOMINATORS.csv");
  int denMismatch = 0, denUnjustified = 0, denRows = 0;
  std::string firstDen;
#ifndef SBD_COV_BEFORE
  for (int f = 0; f < nf; ++f) {
    bool found = false;
    for (size_t i = 1; i < den.size(); ++i) {
      const auto& r = den[i];
      if (r.size() < 3 || r[0] != famName(static_cast<Fam>(f))) continue;
      found = true;
      ++denRows;
      const int before = std::atoi(r[1].c_str()), after = std::atoi(r[2].c_str());
      if (after != seen[f]) {
        ++denMismatch;
        if (firstDen.empty()) firstDen = std::string(famName(static_cast<Fam>(f))) + " mesure " + std::to_string(seen[f]) + " publie " + std::to_string(after);
      }
      if (before != after && (r.size() < 4 || r[3].empty())) ++denUnjustified;
    }
    if (!found) {
      ++denMismatch;
      if (firstDen.empty()) firstDen = std::string(famName(static_cast<Fam>(f))) + " absent du fichier";
    }
  }
#endif
  bool allSeen = true;
  // R2-K (K-7) : une famille retirée du produit est publiée à 0 avec sa justification ; elle n'est plus exigée
  const auto publishedZero = [&](int f) {
    for (size_t i = 1; i < den.size(); ++i)
      if (den[i].size() >= 4 && den[i][0] == famName(static_cast<Fam>(f))) return std::atoi(den[i][2].c_str()) == 0 && !den[i][3].empty();
    return false;
  };
  for (int f = 0; f < nf; ++f) allSeen = allSeen && (seen[f] > 0 || publishedZero(f));
  const bool tensorOk = configs == 12 && contexts == 1188 && t5Contexts == 48 &&
                        menus == 6 * 48 && parameterSet.size() == 47 && parameterSet.count("tensor.enabled") && switches == 48 && t5Bad == 0 &&
                        t5Seen[static_cast<int>(Fam::Panic)] == 48;
  juce::String extra;
  for (int f = 0; f < nf; ++f)
    extra << famName(static_cast<Fam>(f)) << " " << t5R1[f] << "/" << t5Seen[f] << " ; ";
  tk::info("COV-R1 T5 : %d contextes, %d cibles dont %d listes compactes, %d parametres distincts, %d ecarts : %s",
           t5Contexts, targets, menus, int(parameterSet.size()), t5Bad, extra.toRawUTF8());
  const auto dir = juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {});
  if (dir.isNotEmpty()) {
    juce::StringArray rows{"famille;espace;zone;configuration;zoom;rendu;motif;lot;occurrences"};
    for (const auto& [k, n] : synth) {
      const auto& [f, s, zone, cfg, z, isR1, why] = k;
      Occ o;
      o.why = why;
      rows.add(juce::String(famName(static_cast<Fam>(f))) + ";" + spaceNames[s] + ";" + juce::String(zone) + ";" + juce::String(cfg) + ";" + juce::String(z) + ";" +
               (isR1 ? "R1" : "0.4.1") + ";" + juce::String::fromUTF8(why.c_str()) + ";" + (isR1 ? juce::String() : juce::String(lotFor(o, zone, s))) + ";" + juce::String(n));
    }
    juce::File(dir).getChildFile("cov-r1-synthese.csv").replaceWithText(rows.joinIntoString("\n") + "\n", false, false, "\n");
    juce::StringArray comp{"famille;zone;composant;occurrences;R1"};
    for (const auto& [k, v] : perComponent)
      comp.add(juce::String(famName(static_cast<Fam>(std::get<0>(k)))) + ";" + juce::String(std::get<1>(k)) + ";" + juce::String::fromUTF8(std::get<2>(k).c_str()) + ";" +
               juce::String(v.first) + ";" + juce::String(v.second));
    juce::File(dir).getChildFile("cov-r1-composants.csv").replaceWithText(comp.joinIntoString("\n") + "\n", false, false, "\n");
  }
  juce::String fams, lotText;
  for (int f = 0; f < nf; ++f)
    fams << famName(static_cast<Fam>(f)) << " " << r1[f] << "/" << seen[f] << (eligible[f] != seen[f] ? " (eligibles " + juce::String(eligible[f]) + ")" : juce::String()) << " ; ";
  for (const auto& [lot, n] : lots) lotText << juce::String::fromUTF8(lot.c_str()) << " x" << n << " ; ";
#ifdef SBD_COV_BEFORE
  const bool ok = tensorOk && allSeen && noReason == 0;
#else
  const bool ok = tensorOk && allSeen && noReason == 0 && denMismatch == 0 && denUnjustified == 0 && denRows == nf;
#endif
  TK_CHECK(ok);
  tk::result("COV-R1", ok,
             "CE-B2-09 : %d configurations, %d contextes ; R1 / visibles par famille : %snon R1 sans motif %d ; lots prevus : %sdenominateurs : %d familles publiees, "
             "ecarts mesure / publication %d%s%s, ecarts avant / apres sans justification %d",
             configs, contexts, fams.toRawUTF8(), noReason, lotText.toRawUTF8(), denRows, denMismatch, firstDen.empty() ? "" : " premier ", firstDen.c_str(),
             denUnjustified);
}
