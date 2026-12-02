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
struct GestJ : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0, open = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override {
    starting ? ++begins : ++ends;
    open += starting ? 1 : -1;
  }
};

juce::MouseEvent mouseJ(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged, int clicks = 1) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, clicks, dragged);
}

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

// ================================================================ RJ-LAY-01, RJ-LAY-02, RJ-LAY-03, RJ-MON-01
void testLayoutJ() {
  static const char* ids[3] = {"RJ-LAY-01", "RJ-LAY-02", "RJ-LAY-03"};  // RJ-MON-01 : testMonitorJ (R2-K, K-7)
  PerfJ t;
  if (!t.probeOk()) {
    if (t.ok()) {  // R2-K (K-7) : disposition de R2-J hors service (K-RETIRED-CRITERIA.csv)
      for (const char* id : ids) tk::info("RETIRE %s (R2-K) : disposition de la PERFORMANCE de R2-J, hors service ; voir K-RETIRED-CRITERIA.csv", id);
      return;
    }
    for (const char* id : ids) tk::result(id, false, "editeur ou vue PERFORMANCE indisponible");
    return;
  }
  auto* m = t.rig.m;
  t.addCarrierSelfLoop();  // FM FDBK présent
  t.rig.blocks(4, false);
  // ---- RJ-LAY-01
  int states = 0, outputExtra = 0, overlap = 0, outside = 0, scroll = 0, platesSeen = 0;
  // ---- RJ-LAY-02
  int knobs = 0, notS = 0, fmText = 0;
  std::string first1, first2;
  const auto note = [](std::string& first, const std::string& s) {
    if (first.empty()) first = s;
  };
  static const char* plateNames[7] = {"WT", "FM", "Core", "Monitor", "Macros", "Balance", "Output"};
  for (const auto sz : kSizesJ) {
    t.configure(sz.x, sz.y);
    const std::string cfg = szJ(sz);
    // aucune plaque ni afficheur des états autonomes dans la vue
    std::vector<juce::Component*> all;
    collectJ(*t.view, all);
    for (auto* c : all) {
      if (!c->isShowing()) continue;
      if (auto* h = dynamic_cast<HudDisplay*>(c); h != nullptr && h->variant() == sbd::r2::HudVariant::Autonomy) ++states, note(first1, cfg + " afficheur Autonomy");
      if (auto* pl = dynamic_cast<Plate*>(c); pl != nullptr && pl->title().containsIgnoreCase("AUTONOMOUS")) ++states, note(first1, cfg + " plaque " + pl->title().toStdString());
    }
    if (t.part("States") != nullptr || t.part("States display") != nullptr) ++states, note(first1, cfg + " partie States");
    // OUTPUT : la seule commande OUT GAIN
    auto* out = t.part("Output");
    auto* gain = t.part("OUT GAIN");
    if (out == nullptr || gain == nullptr || !gain->isShowing()) ++outputExtra, note(first1, cfg + " OUTPUT ou OUT GAIN absent");
    else
      for (auto* ch : out->getChildren())
        if (ch->isVisible() && ch != gain) ++outputExtra, note(first1, cfg + " OUTPUT contient autre chose que OUT GAIN");
    // plaques visibles : sans chevauchement, dans la vue
    std::vector<std::pair<std::string, juce::Rectangle<int>>> plates;
    for (const char* n : plateNames)
      if (auto* c = t.part(n); c != nullptr && c->isShowing()) plates.push_back({n, t.inView(*c)});
    platesSeen += static_cast<int>(plates.size());
    for (size_t a = 0; a < plates.size(); ++a) {
      if (!t.view->getLocalBounds().contains(plates[a].second) || plates[a].second.isEmpty()) ++outside, note(first1, cfg + " hors vue " + plates[a].first);
      for (size_t b = a + 1; b < plates.size(); ++b)
        if (plates[a].second.intersects(plates[b].second)) ++overlap, note(first1, cfg + " chevauchement " + plates[a].first + " / " + plates[b].first);
    }
    // aucun défilement
    auto& vp = m->viewport();
    const auto cv = m->logicalCanvas();
    if (vp.canScrollVertically() || vp.canScrollHorizontally() || t.view->getWidth() != cv.x || t.view->getHeight() != cv.y) ++scroll, note(first1, cfg + " defilement");
    // RJ-LAY-02
    for (const char* n : {"WT X", "WT Y", "WT Z", "FM INDEX", "FM FDBK"}) {
      auto* cc = dynamic_cast<ContinuousControl*>(t.part(n));
      ++knobs;
      const bool good = cc != nullptr && cc->isShowing() && cc->form() == Form::Rotary && cc->density() == Density::S && cc->getWidth() >= tok::nexusS.w &&
                        cc->getHeight() >= tok::nexusS.h;
      if (!good) ++notS, note(first2, cfg + " " + n);
    }
    if (auto* fm = t.part("FM"))
      for (auto* ch : fm->getChildren())
        if (auto* lab = dynamic_cast<juce::Label*>(ch); lab != nullptr && lab->isVisible() && lab->getText().isNotEmpty()) ++fmText, note(first2, cfg + " texte : " + lab->getText().toStdString());
  }
  {
    const bool ok = states == 0 && outputExtra == 0 && overlap == 0 && outside == 0 && scroll == 0 && platesSeen == 4 * 7;
    TK_CHECK(ok);
    tk::result("RJ-LAY-01", ok,
               "960 x 640, 1180 x 760, 1440 x 900, 1920 x 1200, Inspector ferme : plaque ou afficheur des etats autonomes %d ; OUTPUT autre que OUT GAIN %d ; %d plaques visibles (28 "
               "attendues), chevauchements %d, hors vue %d ; defilement %d%s%s",
               states, outputExtra, platesSeen, overlap, outside, scroll, first1.empty() ? "" : " ; premier : ", first1.c_str());
  }
  {
    const bool ok = knobs == 20 && notS == 0 && fmText == 0;
    TK_CHECK(ok);
    tk::result("RJ-LAY-02", ok, "WT X, WT Y, WT Z, FM INDEX, FM FDBK aux quatre tailles : %d commandes, hors NEXUS S %d ; texte sous FM INDEX avec une route %d%s%s", knobs, notS, fmText,
               first2.empty() ? "" : " ; premier : ", first2.c_str());
  }
  // ---- RJ-LAY-03 : zone du réseau, étiquettes
  {
    PerfJ n;  // patch initial, sans auto-boucle ajoutée
    int zoneW = 0, zoneH = 0, links = 0, unl = 0, cases = 0;
    std::string firstN;
    if (n.ok()) {
      n.configure(1440, 900);
      if (auto* nv = n.part("FM display")) zoneW = nv->getWidth(), zoneH = nv->getHeight();
      for (int topo = -1; topo < 10; ++topo) {  // -1 : patch initial ; 0 à 9 : topologies d'usine
        if (topo >= 0) n.rig.p->applyFmTopology(topo);
        n.rig.blocks(2, false);
        for (const auto sz : {kSizesJ[1], kSizesJ[2], kSizesJ[3]}) {
          n.configure(sz.x, sz.y);
          auto* nv = dynamic_cast<NetworkView*>(n.part("FM display"));
          ++cases;
          if (nv == nullptr || !nv->isShowing()) {
            ++unl;
            if (firstN.empty()) firstN = szJ(sz) + " reseau absent";
            continue;
          }
          nv->refresh();
          const auto& L = nv->layout();
          links += static_cast<int>(L.links.size());
          unl += L.unlabelled;
          if (L.unlabelled > 0) {
            tk::info("RJ-LAY-03 : %s, %s : %d liaisons, sans etiquette %d (zone %d x %d)", szJ(sz).c_str(), topo < 0 ? "patch initial" : ("topologie " + std::to_string(topo)).c_str(),
                     static_cast<int>(L.links.size()), L.unlabelled, nv->getWidth(), nv->getHeight());
            if (firstN.empty()) firstN = szJ(sz) + (topo < 0 ? " patch initial" : " topologie " + std::to_string(topo));
          }
        }
      }
    }
    const bool ok = n.ok() && zoneW >= 380 && zoneH >= 300 && cases == 33 && links > 0 && unl == 0;
    TK_CHECK(ok);
    tk::result("RJ-LAY-03", ok, "reseau FM de PERFORMANCE a 1440 x 900 : zone %d x %d px (au moins 380 x 300) ; patch initial et dix topologies d'usine a 1180 x 760, 1440 x 900 et 1920 x 1200 : %d cas, %d liaisons, sans etiquette %d%s%s",
               zoneW, zoneH, cases, links, unl, firstN.empty() ? "" : " ; premier : ", firstN.c_str());
  }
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

// ================================================================ RJ-XY-01 : afficheur XY de WAVETABLE pilotable
void testXyJ() {
  PerfJ t;
  auto* xy = t.ok() ? dynamic_cast<XYView*>((t.configure(1440, 900), t.part("WT display"))) : nullptr;
  if (xy == nullptr && t.ok() && t.probe == nullptr) {  // R2-K (K-7) : afficheur XY de R2-J remplacé par l'écran X-Y (RK-XY-01)
    tk::info("RETIRE RJ-XY-01 (R2-K) : afficheur XY de R2-J hors service, remplace par RK-XY-01 ; voir K-RETIRED-CRITERIA.csv");
    return;
  }
  if (xy == nullptr || !xy->pilot()) {
    tk::result("RJ-XY-01", false, "afficheur XY de WAVETABLE indisponible ou non pilotable");
    return;
  }
  GestJ gx, gy, gz;
  t.host(ParamId::WtX)->addListener(&gx);
  t.host(ParamId::WtY)->addListener(&gy);
  t.host(ParamId::WtZ)->addListener(&gz);
  const auto a = xy->plotBox();
  const auto zb = xy->zBox();
  const auto at = [&](float fx, float fy) { return juce::Point<float>(a.getX() + fx * a.getWidth(), a.getY() + fy * a.getHeight()); };
  // (a) glisser dans le plan : X et Y, un geste par paramètre
  const auto p0 = at(0.25f, 0.25f), p1 = at(0.75f, 0.60f);
  xy->mouseDown(mouseJ(*xy, p0, p0, false, false));
  const bool midOpen = gx.open == 1 && gy.open == 1 && gz.open == 0 && xy->inGesture();
  xy->mouseDrag(mouseJ(*xy, p1, p0, false, true));
  xy->mouseUp(mouseJ(*xy, p1, p0, false, true));
  const bool plane = midOpen && gx.begins == 1 && gx.ends == 1 && gy.begins == 1 && gy.ends == 1 && gz.begins == 0 && std::abs(t.base(ParamId::WtX) - 0.75f) < 0.01f &&
                     std::abs(t.base(ParamId::WtY) - 0.40f) < 0.01f && !xy->inGesture();
  // (b) glisser sur la jauge : Z seul
  const float z0 = t.base(ParamId::WtZ);
  const juce::Point<float> q0(zb.getCentreX(), a.getY() + 0.50f * a.getHeight()), q1(zb.getCentreX(), a.getY() + 0.30f * a.getHeight());
  xy->mouseDown(mouseJ(*xy, q0, q0, false, false));
  xy->mouseDrag(mouseJ(*xy, q1, q0, false, true));
  xy->mouseUp(mouseJ(*xy, q1, q0, false, true));
  const bool gauge = gz.begins == 1 && gz.ends == 1 && gx.begins == 1 && gy.begins == 1 && std::abs(t.base(ParamId::WtZ) - 0.70f) < 0.01f && std::abs(t.base(ParamId::WtZ) - z0) > 0.01f;
  // (c) Maj : dix fois plus fin (déplacement relatif)
  const float xs = t.base(ParamId::WtX), ys = t.base(ParamId::WtY);
  const auto s0 = at(0.50f, 0.50f), s1 = s0 + juce::Point<float>(0.20f * a.getWidth(), -0.20f * a.getHeight());
  xy->mouseDown(mouseJ(*xy, s0, s0, true, false));
  xy->mouseDrag(mouseJ(*xy, s1, s0, true, true));
  const float dxFine = t.base(ParamId::WtX) - xs, dyFine = t.base(ParamId::WtY) - ys;
  xy->mouseUp(mouseJ(*xy, s1, s0, true, true));
  const bool fine = std::abs(dxFine - 0.02f) < 0.002f && std::abs(dyFine - 0.02f) < 0.002f && gx.begins == 2 && gx.ends == 2 && gy.begins == 2 && gy.ends == 2;
  // (d) double-clic : valeurs par défaut (plan : X et Y ; jauge : Z)
  const auto def = [&](ParamId id) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(t.host(id));
    return hp != nullptr ? hp->convertFrom0to1(hp->getDefaultValue()) : -1.0f;
  };
  xy->mouseDoubleClick(mouseJ(*xy, s0, s0, false, false, 2));
  const bool dblPlane = std::abs(t.base(ParamId::WtX) - def(ParamId::WtX)) < 1e-5f && std::abs(t.base(ParamId::WtY) - def(ParamId::WtY)) < 1e-5f &&
                        std::abs(t.base(ParamId::WtZ) - 0.70f) < 0.01f;
  xy->mouseDoubleClick(mouseJ(*xy, q0, q0, false, false, 2));
  const bool dbl = dblPlane && std::abs(t.base(ParamId::WtZ) - def(ParamId::WtZ)) < 1e-5f && gx.open == 0 && gy.open == 0 && gz.open == 0;
  // (e) le changement de disposition attend la fin du geste
  t.configure(1440, 900);
  xy = dynamic_cast<XYView*>(t.part("WT display"));
  bool dispo = false;
  if (xy != nullptr && t.probe->perfLayout().disposition == PerfDisposition::Wide) {
    const auto b = xy->plotBox();
    const juce::Point<float> c0 = b.getCentre();
    xy->mouseDown(mouseJ(*xy, c0, c0, false, false));
    xy->mouseDrag(mouseJ(*xy, c0 + juce::Point<float>(10.0f, 10.0f), c0, false, true));
    t.rig.m->setInspectorOpen(true);
    t.ticks();
    const auto cv = t.rig.m->logicalCanvas();
    const auto want = computePerfLayout(cv.x, cv.y).disposition;
    const bool held = want != PerfDisposition::Wide && t.probe->perfLayout().disposition == PerfDisposition::Wide && t.probe->perfLayoutPending() && xy->inGesture();
    xy->mouseUp(mouseJ(*xy, c0 + juce::Point<float>(10.0f, 10.0f), c0, false, true));
    t.ticks(1);
    dispo = held && t.probe->perfLayout().disposition == want && !t.probe->perfLayoutPending() && gx.open == 0 && gy.open == 0;
  }
  // (f) aucun geste laissé ouvert au masquage de la vue
  t.configure(1440, 900);
  xy = dynamic_cast<XYView*>(t.part("WT display"));
  bool hide = false;
  if (xy != nullptr) {
    const juce::Point<float> c0 = xy->plotBox().getCentre();
    xy->mouseDown(mouseJ(*xy, c0, c0, false, false));
    const bool opened = gx.open == 1 && gy.open == 1;
    t.rig.m->showSpace(1);
    t.ticks(1);
    hide = opened && gx.open == 0 && gy.open == 0 && gz.open == 0;
    t.rig.m->showSpace(0);
    t.ticks(1);
  }
  // (g) ni à la fermeture de l'éditeur
  bool close = false;
  xy = dynamic_cast<XYView*>(t.part("WT display"));
  if (xy != nullptr) {
    const juce::Point<float> c0(xy->zBox().getCentreX(), xy->plotBox().getCentreY());
    xy->mouseDown(mouseJ(*xy, c0, c0, false, false));
    const bool opened = gz.open == 1;
    t.rig.p->editorBeingDeleted(t.rig.ed.get());
    t.rig.ed.reset();
    t.rig.m = nullptr;
    close = opened && gx.open == 0 && gy.open == 0 && gz.open == 0 && gx.begins == gx.ends && gy.begins == gy.ends && gz.begins == gz.ends;
  }
  t.host(ParamId::WtX)->removeListener(&gx);
  t.host(ParamId::WtY)->removeListener(&gy);
  t.host(ParamId::WtZ)->removeListener(&gz);
  {  // information (hors critère) : annulation d'un glisser dans le plan, comme pour un glisser de bouton
    PerfJ u;
    auto* v = u.ok() ? dynamic_cast<XYView*>((u.configure(1440, 900), u.part("WT display"))) : nullptr;
    if (v != nullptr) {
      const float x0 = u.base(ParamId::WtX), y0 = u.base(ParamId::WtY);
      const auto b = v->plotBox();
      const juce::Point<float> c0(b.getX() + 0.3f * b.getWidth(), b.getY() + 0.3f * b.getHeight()), c1(b.getX() + 0.8f * b.getWidth(), b.getY() + 0.7f * b.getHeight());
      v->mouseDown(mouseJ(*v, c0, c0, false, false));
      v->mouseDrag(mouseJ(*v, c1, c0, false, true));
      v->mouseUp(mouseJ(*v, c1, c0, false, true));
      const float x1 = u.base(ParamId::WtX), y1 = u.base(ParamId::WtY);
      int steps = 0;
      bool back = false;
      while (steps < 8 && !back && u.rig.p->undo()) {
        ++steps;
        back = std::abs(u.base(ParamId::WtX) - x0) < 1e-5f && std::abs(u.base(ParamId::WtY) - y0) < 1e-5f;
      }
      tk::info("RJ-XY-01 (information) : glisser dans le plan %.2f, %.2f -> %.2f, %.2f ; UNDO : valeurs de depart retrouvees %d, en %d pas", static_cast<double>(x0),
               static_cast<double>(y0), static_cast<double>(x1), static_cast<double>(y1), back ? 1 : 0, steps);
    }
  }
  const bool ok = plane && gauge && fine && dbl && dispo && hide && close;
  TK_CHECK(ok);
  tk::result("RJ-XY-01", ok,
             "afficheur XY de WAVETABLE, evenements souris : glisser dans le plan = WT X et WT Y, un geste hote chacun %d ; glisser sur la jauge = WT Z %d ; Maj dix fois plus fin %d "
             "(dx %.4f, dy %.4f pour 0.2 du plan) ; double-clic = valeurs par defaut %d ; disposition appliquee a la fin du geste %d ; aucun geste ouvert au masquage %d, a la "
             "fermeture de l'editeur %d ; gestes X %d / %d, Y %d / %d, Z %d / %d",
             plane ? 1 : 0, gauge ? 1 : 0, fine ? 1 : 0, static_cast<double>(dxFine), static_cast<double>(dyFine), dbl ? 1 : 0, dispo ? 1 : 0, hide ? 1 : 0, close ? 1 : 0, gx.begins,
             gx.ends, gy.begins, gy.ends, gz.begins, gz.ends);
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
    for (auto* c : all)
      if (auto* h = dynamic_cast<HudDisplay*>(c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic && m->isVisibleInEditor(h)) {
        const auto& rows = h->data().rows;
        const auto value = [&](const juce::String& key) -> const juce::String* {
          for (const auto& r : rows)
            if (r.key == key) return &r.value;
          return nullptr;
        };
        int found = 0;
        const juce::String keys[9] = {"Drone", armedKey, "Modules", "Authorization", "Transport", "Output", "ELP +24 dBFS", "Guard +30 dBFS", "Limiter"};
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
