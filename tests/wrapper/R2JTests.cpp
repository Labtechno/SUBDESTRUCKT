// SUBDESTRUCKT — ARCH-UI-04-R2-J — nouvelle PERFORMANCE (étape 2 du plan d'action de la recette du 2026-12-01).
// Critères enregistrés avant mesure (docs/ARCH-UI-04-R2/J-PERFORMANCE/README.md, 2026-12-02, 8 h 19) :
//   RJ-LAY-01  aux quatre tailles : aucune plaque AUTONOMOUS STATES, OUTPUT = OUT GAIN seul, plaques sans chevauchement
//              et dans la vue, aucun défilement
//   RJ-LAY-02  WT X, WT Y, WT Z, FM INDEX, FM FDBK en NEXUS S à toutes les tailles ; aucun texte sous FM INDEX avec une route
//   RJ-LAY-03  réseau FM : zone d'au moins 380 x 300 px à 1440 x 900 ; à 1180 x 760 et au-delà, toutes les liaisons du
//              patch initial et des dix topologies d'usine étiquetées
//   RJ-MON-01  MONITOR : deux modes (SCOPE, SPECTRE), aucune vue XY ni réseau dedans, présent aux quatre tailles
//   RJ-XY-01   afficheur XY de WAVETABLE pilotable (événements souris réels)
//   RJ-MAC-01  un seul nom par macro
//   RJ-STATE-01 rien n'est perdu : AUTHORIZE dans la barre, états et compteurs dans ENGINEERING > DIAGNOSTICS
// R2-K (K-7, 2026-12-02) : RJ-LAY-01 à 03 et RJ-XY-01 retirés de la barrière et des sources (K-RETIRED-CRITERIA.csv).
// Captures de la proposition (rendu réel de l'éditeur de production) : captureR2J.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "TestKit.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/PerformanceLayout.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

struct RigJ {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  juce::AudioBuffer<float> buf{2, 256};
  explicit RigJ(int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, w, h);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    m->setBounds(0, 0, w, h);
    host.addAndMakeVisible(*m);
    m->refreshLayout();
    m->refreshNow();
  }
  ~RigJ() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  void size(int w, int h) {
    host.setBounds(0, 0, w, h);
    m->setBounds(0, 0, w, h);
    m->refreshLayout();
    m->refreshNow();
  }
  void blocks(int n, bool noteOn) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      if (noteOn && k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      p->processBlock(buf, midi);
    }
  }
};

void savePngJ(const juce::File& f, const juce::Image& img) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

// ---- aides des critères RJ-*

void collectJ(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectJ(*ch, out);
  }
}

struct PerfJ {
  RigJ rig;
  juce::Component* view = nullptr;
  PerfProbe* probe = nullptr;  // vue de R2-J seulement
  PerfParts* parts = nullptr;  // R2-K (K-7) : parties nommées, communes aux deux vues
  PerfJ() { bind(); }
  bool ok() const { return rig.m != nullptr && view != nullptr && parts != nullptr; }
  bool probeOk() const { return ok() && probe != nullptr; }
  void bind() {
    if (rig.m == nullptr) return;
    rig.m->showSpace(0);
    view = rig.m->currentView();
    probe = dynamic_cast<PerfProbe*>(view);
    parts = dynamic_cast<PerfParts*>(view);
  }
  void ticks(int n = 3) {
    for (int k = 0; k < n; ++k) rig.m->refreshNow();
  }
  void configure(int w, int h, bool inspector = false) {
    rig.host.setBounds(0, 0, w, h);
    rig.m->setBounds(0, 0, w, h);
    rig.m->setZoomPercent(100);
    rig.m->setInspectorOpen(inspector);
    rig.m->showSpace(0);
    rig.m->refreshLayout();
    ticks();
  }
  juce::Component* part(const char* name) const {
    for (const auto& q : parts->namedParts())
      if (std::string(q.name) == name) return q.comp;
    return nullptr;
  }
  juce::Rectangle<int> inView(juce::Component& c) const { return view->getLocalArea(&c, c.getLocalBounds()); }
  float base(ParamId id) const { return rig.p->parameters().base(idx(id)); }
  juce::AudioProcessorParameter* host(ParamId id) const { return rig.p->getParameters()[idx(id)]; }
  void addCarrierSelfLoop() {
    int carrier = -1;
    for (const auto& r : rig.p->currentRoutes())
      if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= kNodeOP1 && r.dst <= kNodeOP4 && r.src != r.dst && carrier < 0) carrier = r.dst;
    if (carrier >= 0) rig.p->applyTopology({RouteTable::Op::add(carrier, carrier)});
  }
};

const juce::Point<int> kSizesJ[4] = {{960, 640}, {1180, 760}, {1440, 900}, {1920, 1200}};

std::string szJ(juce::Point<int> s) { return std::to_string(s.x) + "x" + std::to_string(s.y); }

// ================================================================ RJ-LAY-01, RJ-LAY-02, RJ-LAY-03 : retirés de la barrière et des
// sources (R2-K, K-7, 2026-12-02) : ils jugeaient la disposition de la PERFORMANCE de R2-J, hors service. Raison et
// remplaçant de chacun : K-PERFORMANCE-2/K-RETIRED-CRITERIA.csv ; code de mesure : historique git (commit 6f76b55).
void testLayoutJ() {
  for (const char* id : {"RJ-LAY-01", "RJ-LAY-02", "RJ-LAY-03"})
    tk::info("RETIRE %s (R2-K) : disposition de la PERFORMANCE de R2-J, hors service ; voir K-RETIRED-CRITERIA.csv", id);
}

// ================================================================ RJ-MON-01 (séparé du test de disposition de R2-J au lot R2-K, K-7 : le MONITOR
// existe dans les deux vues ; la mesure lit les parties nommées communes)
void testMonitorJ() {
  PerfJ t;
  if (!t.ok()) {
    tk::result("RJ-MON-01", false, "editeur ou vue PERFORMANCE indisponible");
    return;
  }
  int monShown = 0, monForeign = 0, monModes = 0;
  std::string firstM;
  const auto note = [](std::string& first, const std::string& s) {
    if (first.empty()) first = s;
  };
  for (const auto sz : kSizesJ) {
    t.configure(sz.x, sz.y);
    const std::string cfg = szJ(sz);
    auto* mon = dynamic_cast<MonitorPanel*>(t.part("Monitor panel"));
    if (mon != nullptr && mon->isShowing() && mon->selector().isShowing() && !mon->getBounds().isEmpty()) ++monShown;
    else note(firstM, cfg + " MONITOR absent");
    if (mon != nullptr) {
      std::vector<juce::Component*> inside;
      collectJ(*mon, inside);
      for (auto* c : inside)
        if (dynamic_cast<XYView*>(c) != nullptr || dynamic_cast<NetworkView*>(c) != nullptr) ++monForeign, note(firstM, cfg + " vue XY ou reseau dans le MONITOR");
      // les deux modes s'affichent : SCOPE (indice 0), SPECTRE (indice 1)
      int shown = 0;
      for (int k = 0; k < ModeSelector::kModes; ++k) {
        mon->selector().setIndex(k);
        if (mon->selector().onChange) mon->selector().onChange(k);
        t.ticks(1);
        shown += mon->selector().index() == k && !mon->selector().segmentBox(k).isEmpty() ? 1 : 0;
      }
      mon->selector().setIndex(0);
      if (mon->selector().onChange) mon->selector().onChange(0);
      monModes += shown == 2 ? 1 : 0;
    }
  }
  {
    const bool ok = monShown == 4 && monForeign == 0 && monModes == 4 && ModeSelector::kModes == 2;
    TK_CHECK(ok);
    tk::result("RJ-MON-01", ok, "MONITOR : %d modes (SCOPE, SPECTRE) ; present %d / 4 tailles ; les deux modes s'affichent %d / 4 ; vue XY ou reseau dans le MONITOR %d%s%s",
               ModeSelector::kModes, monShown, monModes, monForeign, firstM.empty() ? "" : " ; premier : ", firstM.c_str());
  }
}

// ================================================================ RJ-XY-01 : retiré de la barrière et des sources (R2-K, K-7,
// 2026-12-02) : l'afficheur XY pilotable de R2-J est remplacé par l'écran X-Y (RK-XY-01). K-RETIRED-CRITERIA.csv ; code
// de mesure : historique git (commit 6f76b55).
void testXyJ() {
  tk::info("RETIRE RJ-XY-01 (R2-K) : afficheur XY de R2-J hors service, remplace par RK-XY-01 ; voir K-RETIRED-CRITERIA.csv");
}

// ================================================================ RJ-MAC-01 : un seul nom par macro
void testMacroJ() {
  PerfJ t;
  if (!t.ok()) {
    tk::result("RJ-MAC-01", false, "editeur ou vue PERFORMANCE indisponible");
    return;
  }
  t.configure(1440, 900);
  const auto nameLabels = [&] {
    std::vector<juce::Label*> v;
    for (const auto& q : t.parts->namedParts())
      if (std::string(q.name) == "macro name") v.push_back(dynamic_cast<juce::Label*>(q.comp));
    return v;
  };
  const auto second = [&] {  // second libellé « M1 » à « M4 » visible dans la plaque des macros
    int n = 0;
    std::vector<juce::Component*> all;
    if (auto* pl = t.part("Macros")) collectJ(*pl, all);
    for (auto* c : all) {
      if (!c->isShowing()) continue;
      for (int k = 1; k <= 4; ++k) {
        const juce::String mk = "M" + juce::String(k);
        if (auto* lab = dynamic_cast<juce::Label*>(c); lab != nullptr && lab->getText() == mk) ++n;
        if (auto* b = dynamic_cast<BoundControl*>(c); b != nullptr && b->labelShown() == mk) ++n;
      }
    }
    return n;
  };
  const char* parts[4] = {"M1", "M2", "M3", "M4"};
  auto labs = nameLabels();
  int shown = 0, editable = 0;
  const auto names0 = t.rig.p->macroNames();
  for (size_t k = 0; k < 4 && k < labs.size(); ++k) {
    auto* cc = dynamic_cast<BoundControl*>(t.part(parts[k]));
    auto* ctl = t.part(parts[k]);
    const bool good = labs[k] != nullptr && labs[k]->isShowing() && labs[k]->getText() == juce::String(names0[k]) && cc != nullptr && cc->labelShown() == juce::String(names0[k]) &&
                      ctl != nullptr && t.inView(*ctl).expanded(tok::gap / 2, 0).contains(t.inView(*labs[k]));
    shown += good ? 1 : 0;
    editable += labs[k] != nullptr && labs[k]->isEditableOnDoubleClick() && !labs[k]->isEditableOnSingleClick() ? 1 : 0;
  }
  const int second0 = second();
  // renommage : texte validé dans le champ ouvert par le double-clic
  bool renamed = false, saved = false, shownAfter = false;
  if (labs.size() == 4 && labs[1] != nullptr) {
    labs[1]->showEditor();
    if (auto* edr = labs[1]->getCurrentTextEditor()) edr->setText("Growl", false);
    labs[1]->hideEditor(false);
    renamed = t.rig.p->macroNames()[1] == "Growl";
    t.ticks(31);  // la vue relit l'état toutes les 15 cadences
    auto* cc = dynamic_cast<BoundControl*>(t.part("M2"));
    shownAfter = labs[1]->getText() == "Growl" && cc != nullptr && cc->labelShown() == "Growl";
    juce::MemoryBlock blob;
    t.rig.p->getStateInformation(blob);
    SubdestrucktProcessor other;
    other.prepareToPlay(48000.0, 256);
    other.setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
    const auto on = other.macroNames();
    saved = on[1] == "Growl" && on[0] == names0[0] && on[2] == names0[2] && on[3] == names0[3];
  }
  const bool ok = labs.size() == 4 && shown == 4 && editable == 4 && second0 == 0 && second() == 0 && renamed && shownAfter && saved;
  TK_CHECK(ok);
  tk::result("RJ-MAC-01", ok,
             "un seul nom par macro : nom affiche a la place du libelle de la commande %d / 4 ; renommable par double-clic %d / 4 ; second libelle M1 a M4 visible %d ; renommage "
             "(Macro 2 -> Growl) applique %d, affiche %d, relu d'un etat enregistre %d",
             shown, editable, second0, renamed ? 1 : 0, shownAfter ? 1 : 0, saved ? 1 : 0);
}

// ================================================================ RJ-STATE-01 : rien n'est perdu
void testStateJ() {
  PerfJ t;
  if (!t.ok()) {
    tk::result("RJ-STATE-01", false, "editeur ou vue PERFORMANCE indisponible");
    return;
  }
  auto* m = t.rig.m;
  const auto set = [&](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(t.host(id))) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  // projet restauré avec un armement et le Drone configuré : exécution suspendue
  set(ParamId::FltWtType, 1.0f);
  set(ParamId::FltWtArm, 1.0f);
  t.rig.p->setDroneRestore(true);
  t.rig.p->setDrone(true);
  {
    juce::MemoryBlock blob;
    t.rig.p->getStateInformation(blob);
    t.rig.p->setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
  }
  t.rig.blocks(4, false);
  const bool suspended = t.rig.p->autonomySuspended();
  int authShown = 0, diagOk = 0;
  std::string missing;
  const juce::String armedKey = nomenclatureText("perf.auth.armed", nomen::kOut, "Armements");
  for (const auto sz : kSizesJ) {
    t.configure(sz.x, sz.y);
    t.ticks(4);
    auto& ab = m->authorizeButton();
    authShown += ab.isVisible() && m->isVisibleInEditor(&ab) && m->getLocalBounds().contains(m->getLocalArea(&ab, ab.getLocalBounds())) && !ab.getBounds().isEmpty() ? 1 : 0;
    m->showSubContext(2, 8, 0);  // ENGINEERING > DIAGNOSTICS
    m->refreshLayout();
    t.ticks(2);
    std::vector<juce::Component*> all;
    collectJ(*m, all);
    bool good = false;
    // R2-S (reprise déclarée) : DIAGNOSTICS en cinq tables nommées ; lignes lues dans toutes les tables, mots validés
    std::vector<sbd::r2::DisplayData::Row> rowsAll;
    for (auto* c : all)
      if (auto* h = dynamic_cast<HudDisplay*>(c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic && m->isVisibleInEditor(h))
        for (const auto& r : h->data().rows) rowsAll.push_back(r);
    if (!rowsAll.empty()) {
      {
        const auto& rows = rowsAll;
        const auto value = [&](const juce::String& key) -> const juce::String* {
          for (const auto& r : rows)
            if (r.key == key) return &r.value;
          return nullptr;
        };
        int found = 0;
        const juce::String keys[9] = {"Drone", armedKey, "Modules", "Authorization", "Transport", "Output", sbd::s7::diagKey("ELP +24 dBFS"), sbd::s7::diagKey("Guard +30 dBFS"), "Limiter"};
        for (const auto& k : keys) {
          if (value(k) != nullptr && value(k)->isNotEmpty()) ++found;
          else if (missing.empty()) missing = szJ(sz) + " ligne " + k.toStdString();
        }
        const auto* arm = value(armedKey);
        const auto* mod = value("Modules");
        const auto* auth = value("Authorization");
        const auto* drone = value("Drone");
        // armement relevé (1 : FLT WT), exécution retirée avec sa source, Drone configuré et suspendu
        good = found == 9 && arm != nullptr && *arm == "1" && mod != nullptr && mod->contains("FLT WT") && auth != nullptr && auth->startsWith("withdrawn") && auth->contains("source") &&
               drone != nullptr && *drone == nomenclatureText("state.configured", nomen::kState, juce::String::fromUTF8("CONFIGUR\xc3\x89 \xc2\xb7 SUSPENDU"));
        if (!good && missing.empty()) missing = szJ(sz) + " valeurs : arm " + (arm ? arm->toStdString() : "?") + ", auth " + (auth ? auth->toStdString() : "?") + ", drone " + (drone ? drone->toStdString() : "?");
      }
    }
    diagOk += good ? 1 : 0;
  }
  const bool ok = suspended && authShown == 4 && diagOk == 4;
  TK_CHECK(ok);
  tk::result("RJ-STATE-01", ok,
             "execution autonome suspendue %d : AUTHORIZE visible dans la barre %d / 4 tailles ; ENGINEERING > DIAGNOSTICS donne Drone, armements, modules armes, autorisation et sa "
             "source, transport, sortie, ELP, guard, limiteur %d / 4 tailles%s%s",
             suspended ? 1 : 0, authShown, diagOk, missing.empty() ? "" : " ; premier manque : ", missing.c_str());
}

}  // namespace

void testR2JPerformance() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-J : nouvelle PERFORMANCE]\n");
  testLayoutJ();
  testMonitorJ();
  testXyJ();
  testMacroJ();
  testStateJ();
}

// captures de la proposition : PERFORMANCE aux tailles de référence, patch initial puis topologie FM dense, note tenue
void captureR2J(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  RigJ rig;
  if (rig.m == nullptr) return;
  for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1180, 760}, {960, 640}, {1920, 1200}}) {
    rig.size(sz.x, sz.y);
    rig.m->showSubTab(0, 0);
    rig.blocks(40, true);
    for (int k = 0; k < 4; ++k) {
      rig.blocks(4, false);
      rig.m->refreshNow();
    }
    savePngJ(out.getChildFile("r2j-performance-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
  }
  rig.size(1440, 900);
  rig.p->applyFmTopology(9);  // Hybrid Mesh
  for (int k = 0; k < 4; ++k) {
    rig.blocks(4, false);
    rig.m->refreshNow();
  }
  savePngJ(out.getChildFile("r2j-performance-hybrid-mesh-1440x900.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
}
