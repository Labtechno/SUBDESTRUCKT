// ARCH-UI-04-R2-F (F-03a) — FM NETWORK en production : vues NEURAL et TABLE, carte de focus, clavier, synchronisation,
// écritures, identités, colonnes, liaisons libres, libellés, estompage, coût de dessin. Protocole enregistré avant mesure :
// docs/ARCH-UI-04-R2/F-NEURAL-NETWORK/README.md (section F-03a).
//
//  FA-SWITCH  NN-20, NN-23   FA-POS  NN-09, NN-10   FA-KEYS  NN-15   FA-SYNC  NN-19   FA-WRITE  NN-17, NN-21
//  FA-ID      NN-18, NN-24   FA-COLS NN-22          FA-GHOST NN-27   FA-LABELS NN-14, NN-16   FA-FADE NN-12
//  FA-PAINT   NN-25 (réserve acceptée, relevé non jugé), GS-03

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

#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif

#include "TestKit.h"
#include "core/ModMatrix.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/NeuralViews.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Network.h"

#if !JUCE_MAC
namespace juce::detail {
bool dispatchNextMessageOnSystemQueue(bool returnIfNoPendingMessages);
}  // namespace juce::detail
#endif

using namespace sbd;
using namespace sbd::ui;

namespace {

namespace net = sbd::r2::net;

juce::String u8(const char* s) { return juce::String::fromUTF8(s); }

void pump(int ms) {
  const auto t0 = juce::Time::getMillisecondCounter();
  do {
#if JUCE_MAC
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.002, true);
#else
    if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
  } while (juce::Time::getMillisecondCounter() - t0 < static_cast<juce::uint32>(ms));
}

juce::MemoryBlock stateOf(SubdestrucktProcessor& p) {
  juce::MemoryBlock b;
  p.getStateInformation(b);
  return b;
}

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  Rig() {
    p->prepareToPlay(48000.0, 256);
    open();
  }
  void open(int w = 1440, int h = 900) {
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, w, h);
    m->setBounds(0, 0, w, h);
    host->addAndMakeVisible(*m);
    if (!host->isOnDesktop()) {
      host->setVisible(true);
      host->addToDesktop(0);
    }
    m->refreshNow();
  }
  void close() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    m = nullptr;
  }
  ~Rig() {
    close();
    host->removeFromDesktop();
  }
  void size(int w, int h, bool inspector = true) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->setInspectorOpen(inspector);
    m->refreshLayout();
    m->refreshNow();
  }
  NetworkTool* fm() {
    NetworkTool* t = nullptr;
    walk(*m, [&](juce::Component& c) {
      if (t == nullptr)
        if (auto* x = dynamic_cast<NetworkTool*>(&c)) t = x;
    });
    return t;
  }
  NetworkTool* openFm(int sub = -1) {
    m->showSubTab(2, 0);
    if (sub >= 0) m->showSubContext(2, 0, sub);
    m->refreshNow();
    return fm();
  }
  void blocks(int n, bool note = false) {
    juce::AudioBuffer<float> buf(2, 256);
    for (int b = 0; b < n; ++b) {
      juce::MidiBuffer midi;
      if (note && b == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      buf.clear();
      p->processBlock(buf, midi);
    }
  }
};

juce::MouseEvent mouse(juce::Component& c, juce::Point<float> pos, juce::Point<float> down, int clicks, bool dragged) {
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, down, now, clicks, dragged);
}
void click(juce::Component& c, juce::Point<float> pos) {
  c.mouseDown(mouse(c, pos, pos, 1, false));
  c.mouseUp(mouse(c, pos, pos, 1, false));
}
void doubleClick(juce::Component& c, juce::Point<float> pos) {
  c.mouseDown(mouse(c, pos, pos, 2, false));
  c.mouseUp(mouse(c, pos, pos, 2, false));
  c.mouseDoubleClick(mouse(c, pos, pos, 2, false));
}
bool key(juce::Component& c, int code, bool shift = false) { return c.keyPressed(juce::KeyPress(code, shift ? juce::ModifierKeys::shiftModifier : 0, 0)); }

struct Gestures : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override { (starting ? begins : ends) += 1; }
};

// glisser vertical complet sur une commande (un geste hôte attendu)
void drag(juce::Component& c, float dy, const std::function<void()>& during = {}) {
  const auto a = c.getLocalBounds().getCentre().toFloat();
  c.mouseDown(mouse(c, a, a, 1, false));
  c.mouseDrag(mouse(c, a + juce::Point<float>(0.0f, dy * 0.5f), a, 1, true));
  c.mouseDrag(mouse(c, a + juce::Point<float>(0.0f, dy), a, 1, true));
  if (during) during();
  c.mouseUp(mouse(c, a + juce::Point<float>(0.0f, dy), a, 1, true));
}

std::vector<juce::Point<float>> centres(NetworkTool& t) {
  std::vector<juce::Point<float>> v;
  for (const auto& n : t.neural().scene().nodes) v.push_back(n.box.getCentre());
  return v;
}
float moved(const std::vector<juce::Point<float>>& a, const std::vector<juce::Point<float>>& b) {
  if (a.size() != b.size()) return 1e9f;
  float m = 0.0f;
  for (size_t k = 0; k < a.size(); ++k) m = std::max(m, a[k].getDistanceFrom(b[k]));
  return m;
}
int linkIndex(const net::Scene& s, int slot) {
  for (size_t k = 0; k < s.links.size(); ++k)
    if (s.links[k].slot == slot) return static_cast<int>(k);
  return -1;
}
int slotOf(int src, int dst) { return routeSlot(src, dst); }

// S55p (même construction qu'en F-02) : 55 routes, profondeurs par le chemin hôte, motif déterministe
void buildS55p(Rig& rig) {
  std::vector<RouteTable::Op> ops;
  const auto cur = rig.p->currentRoutes();
  for (int s = 0; s < kMaxRoutes; ++s) {
    const auto& i = routeSlotInfo(s);
    bool present = false;
    for (const auto& r : cur) present = present || (r.src == i.src && r.dst == i.dst);
    if (!present) ops.push_back(RouteTable::Op::add(i.src, i.dst));
  }
  rig.p->applyTopology(ops);
  for (int s = 0; s < kMaxRoutes; ++s) {
    const auto& spec = paramSpec(routeSlotInfo(s).depthParam);
    float v;
    if (spec.minValue < 0.0f) v = (s % 2 == 0 ? 1.0f : -1.0f) * (0.15f + 0.12f * static_cast<float>(s % 6));
    else v = std::min(spec.maxValue, 0.4f + 0.45f * static_cast<float>(s % 8));
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(routeSlotInfo(s).depthParam)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  }
}

juce::String inspectorStable(MainEditor& m) {
  juce::String all;
  walk(m.inspector(), [&](juce::Component& c) {
    if (auto* l = dynamic_cast<juce::Label*>(&c)) all << l->getText() << "\n";
  });
  return all;
}

void savePng(const juce::File& f, const juce::Image& img) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

juce::String diagRow(MainEditor& m, const juce::String& keyName) {
  m.showSubTab(2, 8);
  m.refreshNow();
  juce::String out = "(absent)";
  walk(m, [&](juce::Component& c) {
    if (auto* h = dynamic_cast<HudDisplay*>(&c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic)
      for (const auto& r : h->data().rows)
        if (r.key == keyName) out = r.value;
  });
  return out;
}

}  // namespace

void testR2F03a() {
  const char* ids[] = {"FA-SWITCH", "FA-POS", "FA-KEYS", "FA-SYNC", "FA-WRITE", "FA-ID", "FA-COLS", "FA-GHOST", "FA-LABELS", "FA-FADE", "FA-PAINT"};
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool shots = outDir != juce::File() && outDir.isDirectory();
  const int op2op1 = slotOf(kNodeOP2, kNodeOP1);

  // ================================================================ FA-PAINT (a) : ligne de DIAGNOSTICS avant tout dessin
  juce::String diagBefore, diagAfter;
  int paintsAfterSnapshot = 0;
  // ================================================================ FA-SWITCH
  {
    Rig rig;
    if (rig.m == nullptr) {
      for (auto* id : ids) tk::result(id, false, "editeur indisponible");
      return;
    }
    diagBefore = diagRow(*rig.m, "Network view");
    auto* t = rig.openFm();
    bool ok = t != nullptr;
    juce::String why;
    if (ok) {
      const bool defNeural = t->view() == 0 && t->neural().isVisible() && !t->table().isVisible() && rig.m->numSubContexts(2, 0) == 2;
      const auto before = stateOf(*rig.p);
      const bool undoBefore = rig.p->canUndo();
      const auto labelBefore = rig.p->undoLabel();
      const bool dirtyBefore = rig.p->dirty();
      click(t->viewSwitch(), t->viewSwitch().tabBox(1).getCentre());
      const bool c1 = t->view() == 1 && t->table().isVisible() && !t->neural().isVisible();
      click(t->viewSwitch(), t->viewSwitch().tabBox(0).getCentre());
      const bool c0 = t->view() == 0;
      rig.m->showSubContext(2, 0, 1);
      const bool s1 = t->view() == 1;
      rig.m->showSubContext(2, 0, 0);
      const bool s0 = t->view() == 0;
      rig.m->refreshNow();
      const bool noWrite = stateOf(*rig.p) == before && rig.p->canUndo() == undoBefore && rig.p->undoLabel() == labelBefore && rig.p->dirty() == dirtyBefore;
      // mémoire par outil : TABLE, autre outil, autre espace, retour
      rig.m->showSubContext(2, 0, 1);
      rig.m->showSubTab(2, 1);
      rig.m->showSpace(0);
      rig.m->refreshNow();
      t = rig.openFm();
      const bool kept = t != nullptr && t->view() == 1 && rig.m->context().netView[0] == 1;
      // éditeur fermé puis rouvert : NEURAL (état d'interface non persisté)
      rig.close();
      rig.open();
      t = rig.openFm();
      const bool fresh = t != nullptr && t->view() == 0;
      ok = defNeural && c1 && c0 && s1 && s0 && noWrite && kept && fresh;
      why << "NEURAL par defaut " << (defNeural ? "oui" : "NON") << " ; bascules clic " << (c1 && c0 ? "ok" : "ECART") << ", sous-contextes " << (s1 && s0 ? "ok" : "ECART")
          << " ; etat sauve, Undo et marque modifie inchanges " << (noWrite ? "oui" : "NON") << " ; TABLE retrouve apres autre outil et autre espace " << (kept ? "oui" : "NON")
          << " ; NEURAL a la reouverture " << (fresh ? "oui" : "NON");
    }
    tk::result("FA-SWITCH", ok, "%s", why.toRawUTF8());
    // FA-PAINT (a) : un dessin de la vue, puis la ligne de DIAGNOSTICS
    if (auto* t2 = rig.openFm(0)) {
      const auto img = t2->neural().createComponentSnapshot(t2->neural().getLocalBounds(), true, 1.0f);
      juce::ignoreUnused(img);
      paintsAfterSnapshot = t2->neural().paintCount();
    }
    diagAfter = diagRow(*rig.m, "Network view");
  }

  Rig rig;
  rig.size(1440, 900, true);
  auto* t = rig.openFm(0);
  if (t == nullptr) {
    for (size_t k = 1; k < std::size(ids); ++k) tk::result(ids[k], false, "outil FM NETWORK introuvable");
    return;
  }
  auto& view = t->neural();

  // ================================================================ FA-POS (S0)
  {
    const auto ref = centres(*t);
    bool lozenge = ref.size() == 4;
    if (lozenge) {
      const auto &o1 = ref[0], &o2 = ref[1], &o3 = ref[2], &o4 = ref[3];
      lozenge = o1.y < o2.y && std::fabs(o2.y - o4.y) < 0.5f && o2.y < o3.y && o4.x < o1.x && std::fabs(o1.x - o3.x) < 0.5f && o1.x < o2.x;
    }
    float worst = 0.0f;
    juce::StringArray steps;
    auto check = [&](const char* what) {
      const float d = moved(ref, centres(*t));
      worst = std::max(worst, d);
      if (d > 0.0f) steps.add(what);
    };
    click(view, view.scene().nodes[1].box.getCentre());
    check("noeud");
    const int li = linkIndex(view.scene(), op2op1);
    if (li >= 0) click(view, net::linkPoint(view.scene(), li, 0.5f));
    check("liaison");
    const int ghost = slotOf(kNodeOP3, kNodeOP1);
    t->selectSlot(ghost);
    key(view, juce::KeyPress::returnKey);  // ajout
    check("ajout");
    key(view, juce::KeyPress::deleteKey);  // retrait
    check("retrait");
    rig.p->undo();
    rig.p->undo();
    rig.m->refreshNow();
    t->selectSlot(op2op1);
    if (auto* d = t->card().depth()) {
      drag(*d, -24.0f, [&] {
        rig.m->refreshNow();
        check("glisser ouvert");
      });
      rig.p->undo();
    } else {
      steps.add("carte sans commande");
      worst = 1e9f;
    }
    for (bool on : {true, false}) {
      t->availableKey().setToggleState(on, juce::dontSendNotification);
      t->availableKey().onClick();
      check("show available");
    }
    for (int k = 0; k < 4; ++k) {
      click(t->stateTabs(), t->stateTabs().tabBox(k).getCentre());
      check("filtre d'etat");
    }
    click(t->stateTabs(), t->stateTabs().tabBox(0).getCentre());  // retour a ALL
    t->filterField().setText("op2", true);
    pump(30);
    check("filtre texte");
    t->filterField().setText({}, true);
    pump(30);
    rig.m->showSubContext(2, 0, 1);
    rig.m->showSubContext(2, 0, 0);
    check("retour de TABLE");
    rig.m->refreshNow();
    tk::result("FA-POS", lozenge && worst == 0.0f && steps.isEmpty(),
               "losange OP1 haut, OP2 droite, OP3 bas, OP4 gauche : %s ; deplacement maximal %.2f px sur 16 operations (noeud, liaison, ajout, retrait, glisser ouvert, SHOW AVAILABLE, "
               "filtres d'etat et de texte, retour de TABLE)%s%s",
               lozenge ? "oui" : "NON", worst, steps.isEmpty() ? "" : " ; ecarts : ", steps.joinIntoString(", ").toRawUTF8());
  }
  t->clearSelection();

  // ================================================================ FA-KEYS (S0)
  {
    juce::StringArray bad;
    auto expect = [&](bool c, const char* what) {
      if (!c) bad.add(what);
    };
    key(view, juce::KeyPress::rightKey);
    expect(t->focusKey() == 2, "droite sans focus -> OP2");
    key(view, juce::KeyPress::upKey);
    expect(t->focusKey() == 1, "haut -> OP1");
    key(view, juce::KeyPress::leftKey);
    expect(t->focusKey() == 4, "gauche -> OP4");
    key(view, juce::KeyPress::downKey);
    expect(t->focusKey() == 3, "bas -> OP3");
    key(view, juce::KeyPress::upKey);
    expect(t->focusKey() == 1, "haut depuis OP3 -> OP1");
    // Tab : chaque liaison dessinee du noeud une fois avant de reboucler
    const auto order = net::nodeLinkOrder(view.scene(), view.scene().focusNode);
    std::set<int> seen;
    int first = -1;
    for (size_t k = 0; k < order.size(); ++k) {
      key(view, juce::KeyPress::tabKey);
      if (k == 0) first = t->selectedSlot();
      seen.insert(t->selectedSlot());
    }
    expect(order.size() == 7 && seen.size() == order.size(), "Tab : 7 liaisons de OP1, chacune une fois");
    key(view, juce::KeyPress::tabKey);
    expect(t->selectedSlot() == first, "Tab reboucle");
    // Entrée sur la liaison presente : saisie numerique
    for (int k = 0; k < 8 && t->selectedSlot() != op2op1; ++k) key(view, juce::KeyPress::tabKey);
    expect(t->selectedSlot() == op2op1, "Tab atteint OP2 -> OP1");
    key(view, juce::KeyPress::returnKey);
    juce::TextEditor* entry = nullptr;
    if (auto* d = t->card().depth())
      for (auto* ch : d->getChildren())
        if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) entry = te;
    expect(entry != nullptr, "Entree ouvre la saisie de la profondeur");
    if (entry != nullptr && entry->onEscapeKey) entry->onEscapeKey();
    pump(30);
    // Suppr : retrait par transaction validee, Undo le rend
    t->selectSlot(op2op1, true);
    key(view, juce::KeyPress::deleteKey);
    expect(!t->present(op2op1) && rig.p->canUndo(), "Suppr retire la route");
    rig.p->undo();
    rig.m->refreshNow();
    expect(t->present(op2op1), "Undo rend la route");
    // Entrée sur une liaison libre : ajout, classe annoncée = classe obtenue
    const int ghost = slotOf(kNodeOP3, kNodeOP1);
    t->selectSlot(ghost, true);
    const auto announced = t->classToken(ghost);
    key(view, juce::KeyPress::returnKey);
    expect(t->present(ghost) && announced == "ADD: " + t->classToken(ghost), "Entree sur fantome ajoute (classe annoncee)");
    rig.p->undo();
    rig.m->refreshNow();
    // Échap : liaison, noeud, puis rien ; Tab passe alors a la commande suivante
    t->selectSlot(op2op1);
    const bool e1 = key(view, juce::KeyPress::escapeKey) && t->selectedSlot() < 0 && t->focusKey() > 0;
    const bool e2 = key(view, juce::KeyPress::escapeKey) && t->focusKey() < 0;
    const bool e3 = !key(view, juce::KeyPress::escapeKey);
    expect(e1 && e2 && e3, "Echap : liaison, noeud, sortie");
    const bool tabOut = !key(view, juce::KeyPress::tabKey);
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    const auto it = std::find(all.begin(), all.end(), &view);
    const bool next = it != all.end() && it + 1 != all.end();
    expect(tabOut && next, "Tab quitte la vue");
    tk::result("FA-KEYS", bad.isEmpty(), "%d etapes : fleches (5), Tab (7 liaisons de OP1 puis rebouclage), Entree (saisie), Suppr (retrait, Undo), Entree sur fantome (ajout), Echap x3, Tab hors de la vue%s%s",
               17, bad.isEmpty() ? " ; toutes conformes" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  t->clearSelection();

  // ================================================================ FA-SYNC (S0)
  {
    juce::StringArray bad;
    const auto depthOf = [](int s) { return routeSlotInfo(s).depthParam; };
    const int li = linkIndex(view.scene(), op2op1);
    if (li >= 0) click(view, net::linkPoint(view.scene(), li, 0.5f));
    rig.m->refreshNow();
    if (!(t->selectedSlot() == op2op1 && rig.m->inspector().current() == depthOf(op2op1))) bad.add("NEURAL -> Inspector");
    rig.m->showSubContext(2, 0, 1);
    if (auto* r = t->table().rowFor(op2op1); r == nullptr || !r->selected()) bad.add("NEURAL -> TABLE");
    const int other = slotOf(kNodeOP1, kNodeOP4);
    if (auto* r = t->table().rowFor(other)) click(*r, {8.0f, 10.0f});
    rig.m->refreshNow();
    rig.m->showSubContext(2, 0, 0);
    if (!(t->selectedSlot() == other && view.scene().focusSlot == other && rig.m->inspector().current() == depthOf(other))) bad.add("TABLE -> NEURAL et Inspector");
    const int outside = slotOf(kNodeOP4, kNodeOP3);
    rig.m->selectParam(depthOf(outside));  // comme depuis SOUND DESIGN
    rig.m->refreshNow();
    const bool n3 = t->selectedSlot() == outside && view.scene().focusSlot == outside;
    rig.m->showSubContext(2, 0, 1);
    auto* r3 = t->table().rowFor(outside);
    if (!(n3 && r3 != nullptr && r3->selected())) bad.add("Inspector -> NEURAL et TABLE");
    rig.m->showSubContext(2, 0, 0);
    tk::result("FA-SYNC", bad.isEmpty(), "trois sens (NEURAL -> TABLE et Inspector ; TABLE -> NEURAL et Inspector ; Inspector -> NEURAL et TABLE)%s%s", bad.isEmpty() ? " : conformes" : " ; ecarts : ",
               bad.joinIntoString(", ").toRawUTF8());
  }
  t->clearSelection();

  // ================================================================ FA-WRITE (S0)
  {
    juce::StringArray bad;
    const auto A = stateOf(*rig.p);
    const int g = slotOf(kNodeOP1, kNodeOP2);
    // ajout : carte puis TABLE
    t->selectSlot(g);
    t->card().routeKey().onClick();
    const auto b1 = stateOf(*rig.p);
    const auto l1 = rig.p->undoLabel();
    rig.p->undo();
    rig.m->refreshNow();
    const bool backA = stateOf(*rig.p) == A;
    rig.m->showSubContext(2, 0, 1);
    if (auto* r = t->table().rowFor(g)) r->action().onClick();
    const auto b2 = stateOf(*rig.p);
    const auto l2 = rig.p->undoLabel();
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 0, 0);
    if (!(backA && b1 == b2 && l1 == l2 && b1 != A)) bad.add("ajout carte / TABLE");
    // retrait : carte, TABLE, Suppr
    std::vector<juce::MemoryBlock> rs;
    std::vector<std::string> rl;
    t->selectSlot(op2op1);
    t->card().routeKey().onClick();
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 0, 1);
    if (auto* r = t->table().rowFor(op2op1)) r->action().onClick();
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 0, 0);
    t->selectSlot(op2op1);
    key(view, juce::KeyPress::deleteKey);
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    if (!(rs[0] == rs[1] && rs[1] == rs[2] && rl[0] == rl[1] && rl[1] == rl[2] && rs[0] != A && stateOf(*rig.p) == A)) bad.add("retrait carte / TABLE / Suppr");
    // glisser de profondeur : carte puis TABLE (gestes hôte, entrées Undo)
    auto* hp = rig.p->getParameters()[idx(routeSlotInfo(op2op1).depthParam)];
    Gestures gc;
    hp->addListener(&gc);
    std::string dl[2];
    int beg[2] = {0, 0}, end[2] = {0, 0};
    bool oneEntry[2] = {false, false};
    for (int v = 0; v < 2; ++v) {
      gc.begins = gc.ends = 0;
      const auto before = stateOf(*rig.p);
      ContinuousControl* d = nullptr;
      if (v == 0) {
        rig.m->showSubContext(2, 0, 0);
        t->selectSlot(op2op1);
        d = t->card().depth();
      } else {
        rig.m->showSubContext(2, 0, 1);
        if (auto* r = t->table().rowFor(op2op1)) d = &r->depth();
      }
      if (d == nullptr) continue;
      drag(*d, -30.0f);
      beg[v] = gc.begins;
      end[v] = gc.ends;
      dl[v] = rig.p->undoLabel();
      const bool changed = stateOf(*rig.p) != before;
      rig.p->undo();
      oneEntry[v] = changed && stateOf(*rig.p) == before;
    }
    hp->removeListener(&gc);
    rig.m->showSubContext(2, 0, 0);
    if (!(beg[0] == 1 && end[0] == 1 && beg[1] == 1 && end[1] == 1 && dl[0] == dl[1] && oneEntry[0] && oneEntry[1])) bad.add("glisser carte / TABLE");
    tk::result("FA-WRITE", bad.isEmpty(),
               "ajout (carte, TABLE) : etats identiques %s, libelle Undo \"%s\" ; retrait (carte, TABLE, Suppr) : etats et libelles identiques ; glisser : carte %d begin / %d end, TABLE %d / %d, libelles "
               "\"%s\" / \"%s\", une entree Undo chacun %s%s%s",
               b1 == b2 ? "oui" : "NON", l1.c_str(), beg[0], end[0], beg[1], end[1], dl[0].c_str(), dl[1].c_str(), oneEntry[0] && oneEntry[1] ? "oui" : "NON",
               bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  t->clearSelection();

  // ================================================================ FA-ID et FA-COLS (S0 puis S55p)
  auto idCheck = [&](int& okSlots, juce::StringArray& bad) {
    okSlots = 0;
    for (int s : t->slots()) {
      rig.m->showSubContext(2, 0, 0);
      t->selectSlot(s);
      rig.m->refreshNow();
      const auto& spec = paramSpec(routeSlotInfo(s).depthParam);
      auto* row = t->table().rowFor(s);
      const juce::String cardId = t->card().row("ROUTE ID"), cardCls = t->card().row("CLASS").upToFirstOccurrenceOf("  ", false, false), cardStable = t->card().row("STABLE ID");
      bool ok = row != nullptr;
      if (ok) {
        const bool p = t->present(s);
        const juce::String expId = p ? "#" + juce::String(static_cast<int>(t->routeId(s))) : u8("\xe2\x80\x94");
        juce::String expCls;
        for (const auto& r : rig.p->currentRoutes())
          if (r.src == routeSlotInfo(s).src && r.dst == routeSlotInfo(s).dst) expCls = r.cls == CausalClass::Delayed ? "D (T2)" : "I";
        if (!p) expCls = "ADD: " + juce::String(t->delayed(s) ? "D (T2)" : "I");
        ok = row->idText() == expId && (p ? cardId.startsWith(expId + " ") : cardId.startsWith(u8("\xe2\x80\x94"))) && cardCls == row->classText() && row->classText() == expCls &&
             cardStable == juce::String(spec.stableId) && rig.m->inspector().current() == routeSlotInfo(s).depthParam && inspectorStable(*rig.m).contains(spec.stableId);
      }
      if (ok) ++okSlots;
      else if (bad.size() < 3) bad.add(t->routeName(s));
    }
  };
  auto colsCheck = [&](juce::StringArray& bad) {
    rig.m->showSubContext(2, 0, 1);
    rig.m->refreshNow();
    const auto h = RouteTableView::headers();
    if (!(h.size() == 6 && h[0] == u8("SOURCE \xe2\x86\x92 DEST") && h[1] == "DEPTH" && h[2] == "CLASS" && h[3] == "STATUS" && h[4] == "ID")) bad.add("en-tetes");
    const auto rows = t->table().rows();
    if (rows.size() != 16) bad.add("rangees " + juce::String(static_cast<int>(rows.size())));
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    int good = 0;
    for (auto* r : rows) {
      auto& d = r->depth();
      const auto pid = routeSlotInfo(r->slot()).depthParam;
      const bool bound = dynamic_cast<BoundControl*>(&d) != nullptr && dynamic_cast<BoundControl*>(&d)->boundId() == pid;
      const bool reach = d.getWantsKeyboardFocus() && std::find(all.begin(), all.end(), &d) != all.end();
      const float v0 = rig.p->parameters().base(idx(pid));
      const auto before = stateOf(*rig.p);
      key(d, juce::KeyPress::upKey);
      const bool arrows = std::fabs(rig.p->parameters().base(idx(pid)) - v0) > 1e-6f;
      key(d, juce::KeyPress::returnKey);
      juce::TextEditor* entry = nullptr;
      for (auto* ch : d.getChildren())
        if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) entry = te;
      if (entry != nullptr && entry->onEscapeKey) entry->onEscapeKey();
      pump(10);
      while (stateOf(*rig.p) != before && rig.p->canUndo()) rig.p->undo();
      if (bound && reach && arrows && entry != nullptr) ++good;
      else if (bad.size() < 4) bad.add(t->routeName(r->slot()));
    }
    rig.m->showSubContext(2, 0, 0);
    return good;
  };
  int idS0 = 0, idS55 = 0, colsS0 = 0;
  juce::StringArray idBad, colsBad;
  idCheck(idS0, idBad);
  colsS0 = colsCheck(colsBad);
  t->clearSelection();

  // ================================================================ FA-GHOST (S0)
  {
    juce::StringArray bad;
    t->availableKey().setToggleState(true, juce::dontSendNotification);
    t->availableKey().onClick();
    int drawnOn = 0, ghosts = 0;
    for (const auto& l : view.scene().links)
      if (l.ghost) {
        ++ghosts;
        drawnOn += net::linkDrawn(view.scene(), l) ? 1 : 0;
      }
    t->availableKey().setToggleState(false, juce::dontSendNotification);
    t->availableKey().onClick();
    t->focusNode(3);
    int drawnOff = 0, expectOff = 0;
    for (const auto& l : view.scene().links)
      if (l.ghost) {
        drawnOff += net::linkDrawn(view.scene(), l) ? 1 : 0;
        expectOff += (l.from == 2 || l.to == 2) ? 1 : 0;
      }
    t->clearSelection();
    if (!(ghosts == 15 && drawnOn == 15 && drawnOff == expectOff && expectOff > 0)) bad.add("affichage ON / OFF");
    int reached = 0, added = 0, classOk = 0;
    for (int s : t->slots()) {
      if (t->present(s)) continue;
      t->focusNode(routeSlotInfo(s).src);
      bool got = false;
      for (int k = 0; k < 8 && !got; ++k) {
        key(view, juce::KeyPress::tabKey);
        got = t->selectedSlot() == s;
      }
      if (!got) continue;
      ++reached;
      const auto announced = t->classToken(s);
      key(view, juce::KeyPress::returnKey);
      if (t->present(s)) {
        ++added;
        classOk += announced == "ADD: " + t->classToken(s) ? 1 : 0;
        rig.p->undo();
        rig.m->refreshNow();
      }
    }
    // double-clic sur une liaison libre
    const int dc = slotOf(kNodeOP4, kNodeOP2);
    t->availableKey().setToggleState(true, juce::dontSendNotification);
    t->availableKey().onClick();
    bool dcAdded = false;
    if (const int li = linkIndex(view.scene(), dc); li >= 0) {
      doubleClick(view, net::linkPoint(view.scene(), li, 0.5f));
      dcAdded = t->present(dc);
      if (dcAdded) rig.p->undo();
      rig.m->refreshNow();
    }
    t->availableKey().setToggleState(false, juce::dontSendNotification);
    t->availableKey().onClick();
    if (!(reached == 15 && added == 15 && classOk == 15 && dcAdded)) bad.add("atteinte et ajout");
    tk::result("FA-GHOST", bad.isEmpty(),
               "SHOW AVAILABLE ON : %d / %d liaisons libres dessinees ; OFF, focus OP3 : %d dessinees (attendu %d, celles de OP3) ; clavier : %d / 15 atteintes, %d ajoutees par Entree, classe annoncee = "
               "obtenue %d ; double-clic : %s%s%s",
               drawnOn, ghosts, drawnOff, expectOff, reached, added, classOk, dcAdded ? "ajoute" : "NON", bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  t->clearSelection();

  // ================================================================ FA-LABELS (S0, puis zoom 75 %)
  {
    juce::StringArray bad;
    t->clearSelection();
    t->setHover(-1);
    const int rest = net::labelChips(view.scene());
    const int li = linkIndex(view.scene(), op2op1);
    t->setHover(li);
    const int hover = net::labelChips(view.scene());
    t->setHover(-1);
    t->selectSlot(op2op1);
    const int focus = net::labelChips(view.scene());
    t->clearSelection();
    int overlaps = 0;
    const auto labels = net::nodeLabels(view.scene());
    for (size_t a = 0; a < labels.size(); ++a)
      for (size_t b = a + 1; b < labels.size(); ++b) overlaps += labels[a].box.intersects(labels[b].box) ? 1 : 0;
    rig.m->setZoomPercent(75);
    rig.m->refreshNow();
    float smallest = 1e9f;
    for (const auto& l : net::nodeLabels(view.scene())) smallest = std::min(smallest, l.size * 0.75f);
    rig.m->setZoomPercent(100);
    rig.m->refreshNow();
    const bool ok = rest == 0 && hover == 1 && focus == 1 && overlaps == 0 && smallest >= 9.0f;
    tk::result("FA-LABELS", ok, "pastilles de libelle de liaison : repos %d, survol %d, focus %d ; chevauchements des libelles de noeud %d ; plus petit libelle de noeud a 75 %% : %.1f px (plancher 9)", rest,
               hover, focus, overlaps, smallest);
  }

  // ================================================================ S55p : FA-ID, FA-FADE, FA-PAINT (b, c, d), captures
  buildS55p(rig);
  rig.blocks(190, true);
  rig.m->refreshNow();
  rig.m->refreshNow();
  idCheck(idS55, idBad);
  t->clearSelection();
  tk::result("FA-ID", idS0 == 16 && idS55 == 16,
             "identifiant de route, classe et StableID de profondeur identiques dans la carte, la rangee de TABLE et l'Inspector (rang 8) : S0 %d / 16, S55p %d / 16%s%s", idS0, idS55,
             idBad.isEmpty() ? "" : " ; ecarts : ", idBad.joinIntoString(", ").toRawUTF8());
  const int colsS55 = colsCheck(colsBad);
  tk::result("FA-COLS", colsS0 == 16 && colsS55 == 16 && colsBad.isEmpty(),
             "colonnes SOURCE -> DEST, DEPTH, CLASS, STATUS, ID ; 16 rangees ; profondeurs liees au bon parametre, dans l'ordre de tabulation, fleches et Entree : S0 %d / 16, S55p %d / 16 ; "
             "disposition %d colonne(s) a 1440 x 900%s%s",
             colsS0, colsS55, t->table().columnCount(), colsBad.isEmpty() ? "" : " ; ecarts : ", colsBad.joinIntoString(", ").toRawUTF8());
  {
    int good = 0, total = 0;
    for (int node = 1; node <= 4; ++node) {
      t->focusNode(node);
      const auto& sc = view.scene();
      for (size_t k = 0; k < sc.links.size(); ++k) {
        const auto& l = sc.links[k];
        if (l.ghost) continue;
        ++total;
        const bool touches = l.from == node - 1 || l.to == node - 1;
        const float a = net::linkOpacity(sc, static_cast<int>(k));
        good += (touches == l.touchesFocus && std::fabs(a - (touches ? 1.0f : 0.25f)) < 1e-6f) ? 1 : 0;
      }
    }
    t->clearSelection();
    tk::result("FA-FADE", total == 64 && good == total, "noeud au focus (OP1 a OP4, S55p) : opacite conforme pour %d liaisons sur %d (25 %% hors du noeud, 100 %% sinon)", good, total);
  }
  // FA-PAINT (b) : au repos (vue affichée, file de messages traitée), aucune reconstruction, demande de repeint ni dessin
  int restRebuilds = -1, restRequests = -1, restPaints = -1;
  {
    rig.m->refreshNow();
    pump(50);
    const int r0 = t->rebuilds(), q0 = view.repaintRequests(), p0 = view.paintCount();
    for (int k = 0; k < 60; ++k) {
      rig.m->refreshNow();
      pump(2);
    }
    restRebuilds = t->rebuilds() - r0;
    restRequests = view.repaintRequests() - q0;
    restPaints = view.paintCount() - p0;
  }
  // FA-PAINT (c) : lien de modulation sur une profondeur FM, blocs audio entre les ticks
  int changedTicks = 0, requestedOnChange = 0, requestedWithoutChange = 0, effMoves = 0;
  {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = routeSlotInfo(op2op1).depthParam;
    r.depth = 0.8f;
    const bool added = rig.p->modAdd(r).ok;
    rig.m->refreshNow();
    auto eff = [&] { return rig.p->telemetry().effectiveDepth[static_cast<size_t>(op2op1)].load(); };
    for (int k = 0; k < 30 && added; ++k) {
      const float e0 = eff();
      const int v0 = t->dataRevision(), q0 = view.repaintRequests();
      rig.blocks(6);
      rig.m->refreshNow();
      const bool changed = t->dataRevision() != v0;
      const bool requested = view.repaintRequests() > q0;
      effMoves += std::fabs(eff() - e0) >= 0.01f ? 1 : 0;
      changedTicks += changed ? 1 : 0;
      requestedOnChange += (changed && requested) ? 1 : 0;
      requestedWithoutChange += (!changed && requested) ? 1 : 0;
    }
  }
  // captures pour la validation du propriétaire (macOS) et relevé (d)
  if (shots) {
    auto shot = [&](const char* name) {
      rig.m->refreshNow();
      savePng(outDir.getChildFile(name), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    };
    t->clearSelection();
    shot("f03a-fm-neural-s55p-1440x900.png");
    t->selectSlot(op2op1);
    shot("f03a-fm-neural-focus-1440x900.png");
    t->clearSelection();
    rig.m->showSubContext(2, 0, 1);
    shot("f03a-fm-table-s55p-1440x900.png");
    rig.m->showSubContext(2, 0, 0);
    rig.size(960, 640, true);
    t = rig.openFm(0);
    shot("f03a-fm-neural-960x640.png");
    rig.m->setZoomPercent(75);
    shot("f03a-fm-neural-zoom75-960x640.png");
    rig.m->setZoomPercent(100);
    rig.size(1440, 900, true);
    t = rig.openFm(0);
  }
  // (d) coût de la vue de production, x1 et x2, avec et sans focus (relevé, non jugé)
  juce::String cost, csv = "etat,focus,echelle,mediane_ms,max_ms\n";
  auto measure = [&](const char* state) {
    for (const bool focus : {false, true}) {
      if (focus) t->selectSlot(op2op1);
      else t->clearSelection();
      for (const float scale : {1.0f, 2.0f}) {
        std::vector<double> ms;
        for (int k = 0; k < 15; ++k) {
          const auto t0 = juce::Time::getHighResolutionTicks();
          const auto img = t->neural().createComponentSnapshot(t->neural().getLocalBounds(), true, scale);
          ms.push_back(juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - t0) * 1000.0);
          juce::ignoreUnused(img);
        }
        std::sort(ms.begin(), ms.end());
        cost << state << (focus ? " focus" : "") << " x" << juce::String(static_cast<int>(scale)) << " " << juce::String(ms[ms.size() / 2], 2) << " ms ; ";
        csv << state << "," << (focus ? "oui" : "non") << "," << juce::String(static_cast<int>(scale)) << "," << juce::String(ms[ms.size() / 2], 3) << "," << juce::String(ms.back(), 3) << "\n";
      }
    }
    t->clearSelection();
  };
  measure("S55p");
  const auto diagLive = diagRow(*rig.m, "Network view");
  {
    // S0 (nouvel éditeur, même mesure) et capture S0 avec SHOW AVAILABLE
    Rig r0;
    r0.size(1440, 900, true);
    if (auto* t0 = r0.openFm(0)) {
      t0->availableKey().setToggleState(true, juce::dontSendNotification);
      t0->availableKey().onClick();
      if (shots) {
        r0.m->refreshNow();
        savePng(outDir.getChildFile("f03a-fm-neural-s0-available-1440x900.png"), r0.m->createComponentSnapshot(r0.m->getLocalBounds(), true, 1.0f));
      }
      for (const float scale : {1.0f, 2.0f}) {
        std::vector<double> ms;
        for (int k = 0; k < 15; ++k) {
          const auto a = juce::Time::getHighResolutionTicks();
          const auto img = t0->neural().createComponentSnapshot(t0->neural().getLocalBounds(), true, scale);
          ms.push_back(juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - a) * 1000.0);
          juce::ignoreUnused(img);
        }
        std::sort(ms.begin(), ms.end());
        cost << "S0 available x" << juce::String(static_cast<int>(scale)) << " " << juce::String(ms[ms.size() / 2], 2) << " ms ; ";
        csv << "S0 SHOW AVAILABLE,non," << juce::String(static_cast<int>(scale)) << "," << juce::String(ms[ms.size() / 2], 3) << "," << juce::String(ms.back(), 3) << "\n";
      }
    }
  }
  if (shots) outDir.getChildFile("f03a-cost.csv").replaceWithText(csv);
  const bool aOk = diagBefore.startsWith(u8("\xe2\x80\x94")) && diagAfter.contains("FM NEURAL: last ") && paintsAfterSnapshot > 0 && diagLive.contains("FM NEURAL");
  const bool bOk = restRebuilds == 0 && restRequests == 0 && restPaints == 0;
  const bool cOk = effMoves > 0 && changedTicks >= effMoves && requestedOnChange == changedTicks && requestedWithoutChange == 0;
  tk::result("FA-PAINT", aOk && bOk && cOk,
             "(a) DIAGNOSTICS avant dessin \"%s\", apres \"%s\" ; (b) 60 ticks au repos : %d reconstruction, %d demande de repeint, %d dessin ; (c) 30 ticks modules : effectif OP2 -> OP1 deplace "
             "dans %d, donnees changees dans %d, repeint demande dans %d, repeint sans changement %d ; (d) releve non juge (NN-25 en reserve) : %s",
             diagBefore.toRawUTF8(), diagAfter.toRawUTF8(), restRebuilds, restRequests, restPaints, effMoves, changedTicks, requestedOnChange, requestedWithoutChange, cost.toRawUTF8());
}
