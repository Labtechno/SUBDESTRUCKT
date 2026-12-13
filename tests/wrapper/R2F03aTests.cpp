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
#include "S7Compat.h"
#include "core/ModMatrix.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/EngineText.h"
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

// Saisie dans le filtre texte d'un outil : JUCE notifie onTextChange en différé (message de commande, file de messages).
// Après la saisie, on poste un message témoin et on traite la file jusqu'à lui (au plus 10 s) : la file étant traitée dans
// l'ordre, la notification de la saisie l'a été avant. On vérifie ensuite que l'outil a reconstruit sa scène. Un délai
// fixe de 30 ms (avant 9d608e1), puis une attente arrêtée à la première reconstruction (9d608e1, qui pouvait venir d'un
// autre message en file) laissaient des notifications arriver plus tard, dans la fenêtre de repos de FC-PAINT (déclaré,
// F-03c). Rend faux si la saisie n'a pas été traitée.
template <typename Tool>
bool typeFilter(Tool& tool, juce::TextEditor& field, const juce::String& text) {
  const int r0 = tool.rebuilds();
  field.setText(text, true);
  auto reached = std::make_shared<bool>(false);
  juce::MessageManager::callAsync([reached] { *reached = true; });
  const auto t0 = juce::Time::getMillisecondCounter();
  while (!*reached) {
    if (juce::Time::getMillisecondCounter() - t0 > 10000u) return false;
    pump(2);
  }
  return tool.rebuilds() > r0;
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
  void blocks(int n, bool note = false, int size = 256) {
    juce::AudioBuffer<float> buf(2, size);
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

// clic d'une bascule, synchrone (Button::triggerClick passe par la file de messages : minutage propre à chaque plateforme)
void toggleClick(juce::Button& b) {
  b.setToggleState(!b.getToggleState(), juce::dontSendNotification);
  if (b.onClick) b.onClick();
}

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

void savePng(const juce::File& f, const juce::Image& img) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

juce::String diagRow(MainEditor& m, const juce::String& keyName) {
  m.showSubTab(2, 8);
  m.refreshNow();
  juce::String out = "(absent)";
  const auto key = sbd::s7::diagKey(keyName);  // R2-S (reprise déclarée) : mots validés, lignes lues dans toutes les tables
  walk(m, [&](juce::Component& c) {
    if (auto* h = dynamic_cast<HudDisplay*>(&c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic)
      for (const auto& r : h->data().rows)
        if (r.key == key) out = r.value;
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
    diagAfter = diagRow(*rig.m, "Network FM");  // R2-I (R-10) : une ligne par vue dessinée (auparavant « Network view »)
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
    if (!typeFilter(*t, t->filterField(), "op2")) steps.add("filtre texte non traite");
    check("filtre texte");
    if (!typeFilter(*t, t->filterField(), {})) steps.add("filtre texte vide non traite");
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
    // O-3 (mots simplifiés validés le 2026-12-04) : l'emplacement libre annonce directement son type (« direct », « loop ↺ »)
    expect(t->present(ghost) && announced == (t->plainWords() ? t->classToken(ghost) : "ADD: " + t->classToken(ghost)), "Entree sur fantome ajoute (classe annoncee)");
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
      if (ok && t->plainWords()) {
        // O-3 (adaptation déclarée, mots simplifiés validés le 2026-12-04 : « plus de numéros ») : aucun identifiant de route ni
        // StableID dans la carte et la liste ; type et état identiques dans la carte et la rangée, type = classe du moteur
        // (annoncée pour un emplacement libre) ; l'Inspector montre toujours la profondeur et son StableID
        bool delayedNow = t->delayed(s);
        for (const auto& r : rig.p->currentRoutes())
          if (r.src == routeSlotInfo(s).src && r.dst == routeSlotInfo(s).dst) delayedNow = r.cls == CausalClass::Delayed;
        const juce::String expType = delayedNow ? u8("loop \xe2\x86\xba") : juce::String("direct");
        ok = row->idText().isEmpty() && cardId.isEmpty() && cardStable.isEmpty() && t->card().row("TYPE").startsWith(row->classText()) && row->classText() == expType &&
             t->card().row("STATE") == row->statusText() && rig.m->inspector().current() == routeSlotInfo(s).depthParam;
      } else if (ok) {
        const bool p = t->present(s);
        const juce::String expId = p ? "#" + juce::String(static_cast<int>(t->routeId(s))) : u8("\xe2\x80\x94");
        juce::String expCls;
        for (const auto& r : rig.p->currentRoutes())
          if (r.src == routeSlotInfo(s).src && r.dst == routeSlotInfo(s).dst) expCls = r.cls == CausalClass::Delayed ? "D (T2)" : "I";
        if (!p) expCls = "ADD: " + juce::String(t->delayed(s) ? "D (T2)" : "I");
        ok = row->idText() == expId && (p ? cardId.startsWith(expId + " ") : cardId.startsWith(u8("\xe2\x80\x94"))) && cardCls == row->classText() && row->classText() == expCls &&
             cardStable == juce::String(spec.stableId) && rig.m->inspector().current() == routeSlotInfo(s).depthParam;
      }
      if (ok) ++okSlots;
      else if (bad.size() < 3) bad.add(t->routeName(s));
    }
  };
  int lockedRows = 0, lockedBad = 0;  // rangees dont la profondeur est un potard OFF (decision du 2026-12-08), S0 et S55p
  auto colsCheck = [&](juce::StringArray& bad) {
    rig.m->showSubContext(2, 0, 1);
    rig.m->refreshNow();
    const auto h = RouteTableView::headers(t->plainWords());  // O-3 : en-têtes montrés par la production (mots simplifiés validés)
    if (t->plainWords() ? !(h.size() == 6 && h[0] == "CONNECTION" && h[1] == "DEPTH" && h[2] == "TYPE" && h[3] == "STATE" && h[4].isEmpty())
                        : !(h.size() == 6 && h[0] == u8("SOURCE \xe2\x86\x92 DEST") && h[1] == "DEPTH" && h[2] == "CLASS" && h[3] == "STATUS" && h[4] == "ID"))
      bad.add("en-tetes");
    const auto rows = t->table().rows();
    if (rows.size() != 16) bad.add("rangees " + juce::String(static_cast<int>(rows.size())));
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    int good = 0;
    for (auto* r : rows) {
      auto& d = r->depth();
      const auto pid = routeSlotInfo(r->slot()).depthParam;
      const bool bound = dynamic_cast<BoundControl*>(&d) != nullptr && dynamic_cast<BoundControl*>(&d)->boundId() == pid;
      const bool reach = d.getWantsKeyboardFocus() && std::find(all.begin(), all.end(), &d) != all.end();
      // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off
      // doivent etre dans cette position avec impossibilite de tourner le potard ») : la profondeur d'une liaison absente
      // est un potard OFF ; fleches et Entree ne doivent ni changer sa valeur ni ouvrir de saisie. Critere complet sinon.
      const bool locked = !d.isValueEditable();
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
      const bool untouched = stateOf(*rig.p) == before;
      while (stateOf(*rig.p) != before && rig.p->canUndo()) rig.p->undo();
      if (locked) {
        ++lockedRows;
        if (bound && reach && !arrows && entry == nullptr && untouched) ++good;
        else {
          ++lockedBad;
          if (bad.size() < 4) bad.add(t->routeName(r->slot()) + " (OFF)");
        }
      } else if (bound && reach && arrows && entry != nullptr) {
        ++good;
      } else if (bad.size() < 4) {
        bad.add(t->routeName(r->slot()));
      }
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
        classOk += announced == (t->plainWords() ? t->classToken(s) : "ADD: " + t->classToken(s)) ? 1 : 0;  // O-3 : type annoncé = type obtenu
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
  tk::result("FA-COLS", colsS0 == 16 && colsS55 == 16 && lockedBad == 0 && colsBad.isEmpty(),
             "colonnes SOURCE -> DEST, DEPTH, CLASS, STATUS, ID ; 16 rangees ; profondeurs liees au bon parametre, dans l'ordre de tabulation, fleches et Entree : S0 %d / 16, S55p %d / 16 "
             "(dont potards OFF verrouilles %d, modifies ou ouverts %d) ; disposition %d colonne(s) a 1440 x 900%s%s",
             colsS0, colsS55, lockedRows, lockedBad, t->table().columnCount(), colsBad.isEmpty() ? "" : " ; ecarts : ", colsBad.joinIntoString(", ").toRawUTF8());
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
  const auto diagLive = diagRow(*rig.m, "Network FM");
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
  const bool aOk = diagBefore.startsWith(u8("\xe2\x80\x94")) && sbd::s7::netDrawLine(diagAfter) && paintsAfterSnapshot > 0 && sbd::s7::netDrawLine(diagLive);
  const bool bOk = restRebuilds == 0 && restRequests == 0 && restPaints == 0;
  const bool cOk = effMoves > 0 && changedTicks >= effMoves && requestedOnChange == changedTicks && requestedWithoutChange == 0;
  tk::result("FA-PAINT", aOk && bOk && cOk,
             "(a) DIAGNOSTICS avant dessin \"%s\", apres \"%s\" ; (b) 60 ticks au repos : %d reconstruction, %d demande de repeint, %d dessin ; (c) 30 ticks modules : effectif OP2 -> OP1 deplace "
             "dans %d, donnees changees dans %d, repeint demande dans %d, repeint sans changement %d ; (d) releve non juge (NN-25 en reserve) : %s",
             diagBefore.toRawUTF8(), diagAfter.toRawUTF8(), restRebuilds, restRequests, restPaints, effMoves, changedTicks, requestedOnChange, requestedWithoutChange, cost.toRawUTF8());
}

// ============================================================================================ F-03b : CROSS NETWORK
namespace {

NetworkTool* crossTool(Rig& rig, int sub = -1) {
  rig.m->showSubTab(2, 1);
  if (sub >= 0) rig.m->showSubContext(2, 1, sub);
  rig.m->refreshNow();
  NetworkTool* t = nullptr;
  walk(*rig.m, [&](juce::Component& c) {
    if (auto* x = dynamic_cast<NetworkTool*>(&c); x != nullptr && x->kind() == NetworkTool::Kind::Cross) t = x;
  });
  return t;
}
int crossSlot(int src, int dst) {
  for (int s = 0; s < kMaxRoutes; ++s) {
    const auto& i = routeSlotInfo(s);
    if (i.kind != RouteKind::Internal && i.src == src && i.dst == dst) return s;
  }
  return -1;
}
int nodeIndex(const net::Scene& s, int key) {
  for (size_t k = 0; k < s.nodes.size(); ++k)
    if (s.nodes[k].key == key) return static_cast<int>(k);
  return -1;
}
std::vector<juce::Point<float>> firstCentres(NetworkTool& t, size_t n) {
  auto v = centres(t);
  if (v.size() > n) v.resize(n);
  return v;
}

}  // namespace

void testR2F03b() {
  const char* ids[] = {"FB-SWITCH", "FB-POS", "FB-KEYS", "FB-SYNC", "FB-WRITE", "FB-ID", "FB-COLS", "FB-GHOST", "FB-LABELS", "FB-FADE", "FB-BUNDLE", "FB-STATES", "FB-PAINT"};
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool shots = outDir != juce::File() && outDir.isDirectory();
  const int fwd = crossSlot(kNodeWT, kNodeOP1);   // présente en S0 (WT -> OP1)
  const int bip = crossSlot(kNodeOP2, kPortWtX);  // libre en S0, port bipolaire X
  juce::String diagCross;
  // ================================================================ FB-SWITCH
  {
    Rig rig;
    if (rig.m == nullptr) {
      for (auto* id : ids) tk::result(id, false, "editeur indisponible");
      return;
    }
    auto* t = crossTool(rig);
    juce::String why;
    bool ok = t != nullptr;
    if (ok) {
      const bool def = t->view() == 0 && t->neural().isVisible() && rig.m->numSubContexts(2, 1) == 2;
      const auto before = stateOf(*rig.p);
      const bool undoB = rig.p->canUndo(), dirtyB = rig.p->dirty();
      click(t->viewSwitch(), t->viewSwitch().tabBox(1).getCentre());
      const bool c1 = t->view() == 1 && t->table().isVisible();
      click(t->viewSwitch(), t->viewSwitch().tabBox(0).getCentre());
      rig.m->showSubContext(2, 1, 1);
      rig.m->showSubContext(2, 1, 0);
      const bool noWrite = stateOf(*rig.p) == before && rig.p->canUndo() == undoB && rig.p->dirty() == dirtyB;
      rig.m->showSubContext(2, 0, 1);  // FM en TABLE : CROSS reste en NEURAL
      t = crossTool(rig);
      const bool indep1 = t != nullptr && t->view() == 0 && rig.m->context().netView[0] == 1;
      rig.m->showSubContext(2, 1, 1);  // CROSS en TABLE : FM reste en TABLE
      rig.m->showSpace(0);
      t = crossTool(rig);
      const bool indep2 = t != nullptr && t->view() == 1 && rig.m->context().netView[0] == 1 && rig.m->context().netView[1] == 1;
      rig.close();
      rig.open();
      t = crossTool(rig);
      const bool fresh = t != nullptr && t->view() == 0;
      ok = def && c1 && noWrite && indep1 && indep2 && fresh;
      why << "NEURAL par defaut " << (def ? "oui" : "NON") << " ; bascules " << (c1 ? "ok" : "ECART") << " ; aucune ecriture " << (noWrite ? "oui" : "NON") << " ; memoires FM et CROSS independantes "
          << (indep1 && indep2 ? "oui" : "NON") << " ; NEURAL a la reouverture " << (fresh ? "oui" : "NON");
      if (t != nullptr) {
        rig.m->showSubContext(2, 1, 0);
        const auto img = t->neural().createComponentSnapshot(t->neural().getLocalBounds(), true, 1.0f);
        juce::ignoreUnused(img);
        diagCross = diagRow(*rig.m, "Network CROSS");  // R2-I (R-10)
      }
    }
    tk::result("FB-SWITCH", ok, "%s", why.toRawUTF8());
  }

  Rig rig;
  rig.size(1440, 900, true);
  auto* t = crossTool(rig, 0);
  if (t == nullptr) {
    for (size_t k = 1; k < std::size(ids); ++k) tk::result(ids[k], false, "outil CROSS NETWORK introuvable");
    return;
  }
  auto& view = t->neural();
  // ================================================================ FB-POS (S0, puis faisceaux en S55p plus bas)
  bool order = false;
  float worstPos = 0.0f;
  juce::StringArray posBad;
  {
    const auto& sc = view.scene();
    order = sc.nodes.size() >= 13;
    for (int k = 1; k < 8 && order; ++k) order = std::fabs(sc.nodes[static_cast<size_t>(k)].box.getCentreX() - sc.nodes[0].box.getCentreX()) < 0.5f && sc.nodes[static_cast<size_t>(k)].box.getCentreY() > sc.nodes[static_cast<size_t>(k - 1)].box.getCentreY();
    for (int k = 9; k < 13 && order; ++k) order = std::fabs(sc.nodes[static_cast<size_t>(k)].box.getCentreX() - sc.nodes[8].box.getCentreX()) < 0.5f && sc.nodes[static_cast<size_t>(k)].box.getCentreY() > sc.nodes[static_cast<size_t>(k - 1)].box.getCentreY();
    order = order && sc.nodes[0].box.getCentreX() < sc.nodes[8].box.getCentreX();
    const auto ref = firstCentres(*t, 13);
    auto check = [&](const char* what) {
      const float d = moved(ref, firstCentres(*t, 13));
      worstPos = std::max(worstPos, d);
      if (d > 0.0f) posBad.add(what);
    };
    click(view, sc.nodes[9].box.getCentre());
    check("noeud");
    if (const int li = linkIndex(view.scene(), fwd); li >= 0) click(view, net::linkPoint(view.scene(), li, 0.5f));
    check("liaison");
    t->selectSlot(bip);
    key(view, juce::KeyPress::returnKey);
    check("ajout");
    key(view, juce::KeyPress::deleteKey);
    check("retrait");
    rig.p->undo();
    rig.p->undo();
    rig.m->refreshNow();
    t->selectSlot(fwd);
    if (auto* d = t->card().depth()) {
      drag(*d, -24.0f, [&] {
        rig.m->refreshNow();
        check("glisser ouvert");
      });
      rig.p->undo();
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
    click(t->stateTabs(), t->stateTabs().tabBox(0).getCentre());
    if (!typeFilter(*t, t->filterField(), "op2")) posBad.add("filtre texte non traite");
    check("filtre texte");
    if (!typeFilter(*t, t->filterField(), {})) posBad.add("filtre texte vide non traite");
    rig.m->showSubContext(2, 1, 1);
    rig.m->showSubContext(2, 1, 0);
    check("retour de TABLE");
    t->clearSelection();
  }
  // ================================================================ FB-KEYS (S0)
  {
    juce::StringArray bad;
    auto expect = [&](bool c, const char* w) {
      if (!c) bad.add(w);
    };
    key(view, juce::KeyPress::rightKey);
    expect(t->focusKey() == kNodeOP1, "droite sans focus -> OP1 (colonne de droite)");
    key(view, juce::KeyPress::downKey);
    expect(t->focusKey() == kNodeOP2, "bas -> OP2");
    key(view, juce::KeyPress::leftKey);
    expect(t->focusKey() >= 100, "gauche -> port de WT");
    const int port = t->focusKey();
    key(view, juce::KeyPress::upKey);
    expect(t->focusKey() >= 100 && t->focusKey() != port, "haut -> port precedent");
    key(view, juce::KeyPress::rightKey);
    expect(t->focusKey() >= 1 && t->focusKey() <= 5, "droite -> colonne OP");
    t->focusNode(kNodeOP1);
    const auto order1 = net::nodeLinkOrder(view.scene(), view.scene().focusNode);
    std::set<int> seen;
    int first = -1;
    for (size_t k = 0; k < order1.size(); ++k) {
      key(view, juce::KeyPress::tabKey);
      if (k == 0) first = t->selectedSlot();
      seen.insert(t->selectedSlot());
    }
    expect(order1.size() == 8 && seen.size() == 8, "Tab : 8 liaisons d'OP1");
    key(view, juce::KeyPress::tabKey);
    expect(t->selectedSlot() == first, "Tab reboucle");
    for (int k = 0; k < 9 && t->selectedSlot() != fwd; ++k) key(view, juce::KeyPress::tabKey);
    key(view, juce::KeyPress::returnKey);
    juce::TextEditor* entry = nullptr;
    if (auto* d = t->card().depth())
      for (auto* ch : d->getChildren())
        if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) entry = te;
    expect(entry != nullptr, "Entree ouvre la saisie");
    if (entry != nullptr && entry->onEscapeKey) entry->onEscapeKey();
    pump(30);
    t->selectSlot(fwd, true);
    key(view, juce::KeyPress::deleteKey);
    expect(!t->present(fwd), "Suppr retire");
    rig.p->undo();
    rig.m->refreshNow();
    expect(t->present(fwd), "Undo rend la route");
    const int ghost = crossSlot(kNodeOP1, kPortWtX);
    t->selectSlot(ghost, true);
    const auto announced = t->classToken(ghost);
    key(view, juce::KeyPress::returnKey);
    expect(t->present(ghost) && announced == (t->plainWords() ? t->classToken(ghost) : "ADD: " + t->classToken(ghost)), "Entree sur fantome ajoute");  // O-3
    rig.p->undo();
    rig.m->refreshNow();
    t->selectSlot(fwd);
    const bool e1 = key(view, juce::KeyPress::escapeKey) && t->selectedSlot() < 0;
    const bool e2 = key(view, juce::KeyPress::escapeKey) && t->focusKey() < 0;
    const bool e3 = !key(view, juce::KeyPress::escapeKey);
    expect(e1 && e2 && e3, "Echap x3");
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    const auto it = std::find(all.begin(), all.end(), &view);
    expect(!key(view, juce::KeyPress::tabKey) && it != all.end() && it + 1 != all.end(), "Tab quitte la vue");
    tk::result("FB-KEYS", bad.isEmpty(), "fleches (5), Tab (8 liaisons d'OP1 puis rebouclage), Entree, Suppr et Undo, Entree sur fantome, Echap x3, Tab hors de la vue%s%s",
               bad.isEmpty() ? " : conformes" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
    t->clearSelection();
  }
  // ================================================================ FB-SYNC (S0)
  {
    juce::StringArray bad;
    const auto depthOf = [](int s) { return routeSlotInfo(s).depthParam; };
    if (const int li = linkIndex(view.scene(), fwd); li >= 0) click(view, net::linkPoint(view.scene(), li, 0.5f));
    rig.m->refreshNow();
    if (!(t->selectedSlot() == fwd && rig.m->inspector().current() == depthOf(fwd))) bad.add("NEURAL -> Inspector");
    rig.m->showSubContext(2, 1, 1);
    if (auto* r = t->table().rowFor(fwd); r == nullptr || !r->selected()) bad.add("NEURAL -> TABLE");
    const int other = crossSlot(kNodeBUS, kPortWtZ);
    if (auto* r = t->table().rowFor(other)) click(*r, {8.0f, 10.0f});
    rig.m->refreshNow();
    rig.m->showSubContext(2, 1, 0);
    if (!(t->selectedSlot() == other && view.scene().focusSlot == other && rig.m->inspector().current() == depthOf(other))) bad.add("TABLE -> NEURAL et Inspector");
    const int outside = crossSlot(kNodeOP4, kPortWtFreq);
    rig.m->selectParam(depthOf(outside));
    rig.m->refreshNow();
    const bool n3 = t->selectedSlot() == outside && view.scene().focusSlot == outside;
    rig.m->showSubContext(2, 1, 1);
    auto* r3 = t->table().rowFor(outside);
    if (!(n3 && r3 != nullptr && r3->selected())) bad.add("Inspector -> NEURAL et TABLE");
    rig.m->showSubContext(2, 1, 0);
    tk::result("FB-SYNC", bad.isEmpty(), "trois sens%s%s", bad.isEmpty() ? " : conformes" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
    t->clearSelection();
  }
  // ================================================================ FB-WRITE (S0, route vers un port bipolaire)
  {
    juce::StringArray bad;
    const auto A = stateOf(*rig.p);
    t->selectSlot(bip);
    t->card().routeKey().onClick();
    const auto b1 = stateOf(*rig.p);
    const auto l1 = rig.p->undoLabel();
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 1, 1);
    if (auto* r = t->table().rowFor(bip)) r->action().onClick();
    const auto b2 = stateOf(*rig.p);
    const auto l2 = rig.p->undoLabel();
    if (!(b1 == b2 && l1 == l2 && b1 != A)) bad.add("ajout carte / TABLE");
    // route presente vers X : retrait (carte, TABLE, Suppr) et glisser
    rig.m->refreshNow();
    const auto B = stateOf(*rig.p);
    std::vector<juce::MemoryBlock> rs;
    std::vector<std::string> rl;
    rig.m->showSubContext(2, 1, 0);
    t->selectSlot(bip);
    t->card().routeKey().onClick();
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 1, 1);
    if (auto* r = t->table().rowFor(bip)) r->action().onClick();
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    rig.m->showSubContext(2, 1, 0);
    t->selectSlot(bip);
    key(view, juce::KeyPress::deleteKey);
    rs.push_back(stateOf(*rig.p));
    rl.push_back(rig.p->undoLabel());
    rig.p->undo();
    rig.m->refreshNow();
    if (!(rs[0] == rs[1] && rs[1] == rs[2] && rl[0] == rl[1] && rl[1] == rl[2] && stateOf(*rig.p) == B)) bad.add("retrait");
    auto* hp = rig.p->getParameters()[idx(routeSlotInfo(bip).depthParam)];
    Gestures gc;
    hp->addListener(&gc);
    int beg[2] = {0, 0}, end[2] = {0, 0};
    std::string dl[2];
    bool one[2] = {false, false};
    for (int v = 0; v < 2; ++v) {
      gc.begins = gc.ends = 0;
      const auto before = stateOf(*rig.p);
      ContinuousControl* d = nullptr;
      if (v == 0) {
        rig.m->showSubContext(2, 1, 0);
        t->selectSlot(bip);
        d = t->card().depth();
      } else {
        rig.m->showSubContext(2, 1, 1);
        if (auto* r = t->table().rowFor(bip)) d = &r->depth();
      }
      if (d == nullptr) continue;
      drag(*d, -30.0f);
      beg[v] = gc.begins;
      end[v] = gc.ends;
      dl[v] = rig.p->undoLabel();
      const bool changed = stateOf(*rig.p) != before;
      rig.p->undo();
      one[v] = changed && stateOf(*rig.p) == before;
    }
    hp->removeListener(&gc);
    rig.p->undo();  // retire la route ajoutee
    rig.m->refreshNow();
    rig.m->showSubContext(2, 1, 0);
    if (!(beg[0] == 1 && end[0] == 1 && beg[1] == 1 && end[1] == 1 && dl[0] == dl[1] && one[0] && one[1])) bad.add("glisser");
    if (stateOf(*rig.p) != A) bad.add("etat S0 non retrouve");
    tk::result("FB-WRITE", bad.isEmpty(), "OP2 -> WT X : ajout carte / TABLE identiques (\"%s\") ; retrait carte / TABLE / Suppr identiques ; glisser carte %d/%d, TABLE %d/%d, \"%s\" / \"%s\"%s%s", l1.c_str(),
               beg[0], end[0], beg[1], end[1], dl[0].c_str(), dl[1].c_str(), bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
    t->clearSelection();
  }
  // ================================================================ FB-ID, FB-COLS (S0)
  auto idCheck = [&](int& okSlots, juce::StringArray& bad) {
    okSlots = 0;
    for (int s : t->slots()) {
      rig.m->showSubContext(2, 1, 0);
      t->selectSlot(s);
      rig.m->refreshNow();
      const auto& spec = paramSpec(routeSlotInfo(s).depthParam);
      auto* row = t->table().rowFor(s);
      const juce::String cardId = t->card().row("ROUTE ID"), cardCls = t->card().row("CLASS").upToFirstOccurrenceOf("  ", false, false);
      bool ok = row != nullptr;
      if (ok && t->plainWords()) {  // O-3 (adaptation déclarée, même règle que FA-ID)
        bool delayedNow = t->delayed(s);
        for (const auto& r : rig.p->currentRoutes())
          if (r.src == routeSlotInfo(s).src && r.dst == routeSlotInfo(s).dst) delayedNow = r.cls == CausalClass::Delayed;
        const juce::String expType = delayedNow ? u8("loop \xe2\x86\xba") : juce::String("direct");
        ok = row->idText().isEmpty() && cardId.isEmpty() && t->card().row("STABLE ID").isEmpty() && t->card().row("TYPE").startsWith(row->classText()) &&
             row->classText() == expType && t->card().row("STATE") == row->statusText() && rig.m->inspector().current() == routeSlotInfo(s).depthParam;
      } else if (ok) {
        const bool p = t->present(s);
        const juce::String expId = p ? "#" + juce::String(static_cast<int>(t->routeId(s))) : u8("\xe2\x80\x94");
        ok = row->idText() == expId && (p ? cardId.startsWith(expId + " ") : cardId.startsWith(u8("\xe2\x80\x94"))) && cardCls == row->classText() && row->classText() == t->classToken(s) &&
             t->card().row("STABLE ID") == juce::String(spec.stableId) && rig.m->inspector().current() == routeSlotInfo(s).depthParam;
      }
      if (ok) ++okSlots;
      else if (bad.size() < 3) bad.add(t->routeName(s));
    }
  };
  int lockedRows = 0, lockedBad = 0;  // rangees dont la profondeur est un potard OFF (decision du 2026-12-08), S0 et S55p
  auto colsCheck = [&](juce::StringArray& bad) {
    rig.m->showSubContext(2, 1, 1);
    rig.m->refreshNow();
    const auto rows = t->table().rows();
    if (rows.size() != 39) bad.add("rangees " + juce::String(static_cast<int>(rows.size())));
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    int good = 0;
    for (auto* r : rows) {
      auto& d = r->depth();
      const auto pid = routeSlotInfo(r->slot()).depthParam;
      const bool bound = dynamic_cast<BoundControl*>(&d) != nullptr && dynamic_cast<BoundControl*>(&d)->boundId() == pid;
      const bool reach = d.getWantsKeyboardFocus() && std::find(all.begin(), all.end(), &d) != all.end();
      // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off
      // doivent etre dans cette position avec impossibilite de tourner le potard » ; regles OFF de CROSS du meme jour) :
      // une profondeur OFF (liaison absente, axe X / Y indisponible...) ne doit ni changer de valeur aux fleches ni ouvrir
      // de saisie a Entree. Critere complet pour les autres rangees.
      const bool locked = !d.isValueEditable();
      const float v0 = rig.p->parameters().base(idx(pid));
      const auto before = stateOf(*rig.p);
      key(d, juce::KeyPress::upKey);
      const bool arrows = std::fabs(rig.p->parameters().base(idx(pid)) - v0) > 1e-6f;
      key(d, juce::KeyPress::returnKey);
      juce::TextEditor* entry = nullptr;
      for (auto* ch : d.getChildren())
        if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) entry = te;
      if (entry != nullptr && entry->onEscapeKey) entry->onEscapeKey();
      pump(5);
      const bool untouched = stateOf(*rig.p) == before;
      while (stateOf(*rig.p) != before && rig.p->canUndo()) rig.p->undo();
      if (locked) {
        ++lockedRows;
        if (bound && reach && !arrows && entry == nullptr && untouched) ++good;
        else {
          ++lockedBad;
          if (bad.size() < 4) bad.add(t->routeName(r->slot()) + " (OFF)");
        }
      } else if (bound && reach && arrows && entry != nullptr) {
        ++good;
      } else if (bad.size() < 4) {
        bad.add(t->routeName(r->slot()));
      }
    }
    rig.m->showSubContext(2, 1, 0);
    return good;
  };
  int idS0 = 0, idS55 = 0;
  juce::StringArray idBad, colsBad;
  idCheck(idS0, idBad);
  const int colsS0 = colsCheck(colsBad);
  t->clearSelection();
  // ================================================================ FB-GHOST (S0)
  {
    juce::StringArray bad;
    t->availableKey().setToggleState(true, juce::dontSendNotification);
    t->availableKey().onClick();
    int drawnOn = 0, ghosts = 0, links = 0;
    for (const auto& l : view.scene().links) {
      ++links;
      if (l.ghost) {
        ++ghosts;
        drawnOn += net::linkDrawn(view.scene(), l) ? 1 : 0;
      }
    }
    t->availableKey().setToggleState(false, juce::dontSendNotification);
    t->availableKey().onClick();
    t->focusNode(kNodeOP3);
    int drawnOff = 0, expectOff = 0;
    const int op3 = nodeIndex(view.scene(), kNodeOP3);
    for (const auto& l : view.scene().links)
      if (l.ghost) {
        drawnOff += net::linkDrawn(view.scene(), l) ? 1 : 0;
        expectOff += (l.from == op3 || l.to == op3) ? 1 : 0;
      }
    t->clearSelection();
    if (!(ghosts == 37 && drawnOn == 37 && links == 39 && drawnOff == expectOff && expectOff == 8)) bad.add("affichage");
    int reached = 0, added = 0, classOk = 0;
    for (int s : t->slots()) {
      if (t->present(s)) continue;
      t->focusNode(t->endKeys(s).first);
      bool got = false;
      for (int k = 0; k < 10 && !got; ++k) {
        key(view, juce::KeyPress::tabKey);
        got = t->selectedSlot() == s;
      }
      if (!got) continue;
      ++reached;
      const auto announced = t->classToken(s);
      key(view, juce::KeyPress::returnKey);
      if (t->present(s)) {
        ++added;
        classOk += announced == (t->plainWords() ? t->classToken(s) : "ADD: " + t->classToken(s)) ? 1 : 0;  // O-3 : type annoncé = type obtenu
        rig.p->undo();
        rig.m->refreshNow();
      }
    }
    t->availableKey().setToggleState(true, juce::dontSendNotification);
    t->availableKey().onClick();
    bool dc = false;
    if (const int li = linkIndex(view.scene(), bip); li >= 0) {
      doubleClick(view, net::linkPoint(view.scene(), li, 0.5f));
      dc = t->present(bip);
      if (dc) rig.p->undo();
      rig.m->refreshNow();
    }
    t->availableKey().setToggleState(false, juce::dontSendNotification);
    t->availableKey().onClick();
    if (!(reached == 37 && added == 37 && classOk == 37 && dc)) bad.add("atteinte et ajout");
    tk::result("FB-GHOST", bad.isEmpty(), "ON : %d / %d libres dessinees (%d liaisons en tout, aucune hors des 39 paires) ; OFF, focus OP3 : %d (attendu %d) ; clavier : %d / 37 atteintes, %d ajoutees, classe = %d ; double-clic %s%s%s",
               drawnOn, ghosts, links, drawnOff, expectOff, reached, added, classOk, dc ? "ajoute" : "NON", bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
    t->clearSelection();
  }
  // ================================================================ FB-LABELS (S0)
  {
    t->clearSelection();
    t->setHover(-1);
    const int rest = net::labelChips(view.scene());
    t->setHover(linkIndex(view.scene(), fwd));
    const int hover = net::labelChips(view.scene());
    t->setHover(-1);
    t->selectSlot(fwd);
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
    tk::result("FB-LABELS", rest == 0 && hover == 1 && focus == 1 && overlaps == 0 && smallest >= 9.0f, "pastilles : repos %d, survol %d, focus %d ; chevauchements %d ; plus petit libelle a 75 %% : %.1f px", rest,
               hover, focus, overlaps, smallest);
  }
  // ================================================================ FB-STATES (S0 et transitions), avant S55p
  {
    juce::StringArray bad;
    std::map<std::string, std::tuple<bool, bool, bool, bool, bool, int, int>> looks;  // pointille, tirets, creuse, chevron, D, largeur x10, opacite x100
    auto lookOfSlot = [&](int slot) {
      const int li = linkIndex(view.scene(), slot);
      if (li < 0) return net::LinkLook{};
      return net::linkLook(view.scene().links[static_cast<size_t>(li)]);
    };
    auto note = [&](const char* name, const net::LinkLook& k) {
      looks[name] = {k.dotted, k.longDash, k.hollowArrow, k.chevron, k.badgeD, static_cast<int>(std::lround(k.width * 10.0f)), static_cast<int>(std::lround(k.alpha * 100.0f))};
    };
    t->availableKey().setToggleState(true, juce::dontSendNotification);
    t->availableKey().onClick();
    const auto kFree = lookOfSlot(bip);
    note("libre", kFree);
    if (!(kFree.dotted && kFree.chevron && (t->plainWords() ? t->statusToken(bip) == "free" : t->statusToken(bip).startsWith("OFF")))) bad.add("libre");  // O-3
    t->addRoute(bip);  // present, profondeur 0 par defaut ?
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(routeSlotInfo(bip).depthParam)]);
    auto setDepth = [&](float v) {
      if (hp != nullptr) hp->setValueNotifyingHost(hp->convertTo0to1(v));
      rig.m->refreshNow();
    };
    rig.blocks(40);
    setDepth(0.0f);
    const auto kZero = lookOfSlot(bip);
    note("active a 0", kZero);
    if (!(!kZero.dotted && !kZero.longDash && kZero.width <= 1.0f && std::fabs(kZero.alpha - 0.30f) < 0.02f && t->statusToken(bip) == (t->plainWords() ? u8("on \xc2\xb7 depth 0") : u8("ON \xc2\xb7 0")))) bad.add("active a 0");
    setDepth(0.6f);
    const auto kPos = lookOfSlot(bip);
    note("positive", kPos);
    if (!(!kPos.dotted && !kPos.longDash && !kPos.hollowArrow && kPos.width > 1.0f && t->statusToken(bip) == (t->plainWords() ? "on" : "ON"))) bad.add("positive");
    setDepth(-0.6f);
    const auto kNeg = lookOfSlot(bip);
    note("negative", kNeg);
    if (!(kNeg.longDash && kNeg.hollowArrow && t->linkText(bip).contains(u8("\xe2\x88\x92")))) bad.add("negative");
    const auto kDel = lookOfSlot(crossSlot(kNodeOP1, kPortWtPhase));  // S0 : OP1 -> WT (D)
    note("retard", kDel);
    if (!(kDel.badgeD && t->classToken(crossSlot(kNodeOP1, kPortWtPhase)) == (t->plainWords() ? u8("loop \xe2\x86\xba") : juce::String("D (T2)")))) bad.add("retard");
    // transition : retrait puis un bloc, fondu d'arete en cours
    float gainSeen = 1.0f, fadeBase = 0.92f;
    juce::String fadeText;
    net::LinkLook kFade;
    {
      const int s = crossSlot(kNodeOP3, kPortWtY);  // libre : ajout, puis fondu d'entrée bloc par bloc
      t->addRoute(s);
      gainSeen = -1.0f;
      // fondu de 128 échantillons hôte (contrat causal) : blocs de 32 échantillons pour l'observer en cours
      for (int k = 0; k < 8 && !(gainSeen > 0.0f && gainSeen < 0.999f); ++k) {
        rig.blocks(1, false, 32);
        rig.m->refreshNow();
        if (t->data().gain) gainSeen = (*t->data().gain)[static_cast<size_t>(s)];
      }
      kFade = lookOfSlot(s);
      fadeText = t->statusToken(s);
      if (const int li = linkIndex(view.scene(), s); li >= 0) fadeBase = view.scene().links[static_cast<size_t>(li)].amount <= 0.0f ? 0.30f : 0.92f;
      note("transition", kFade);
    }
    const bool fadeOk = gainSeen > 0.0f && gainSeen < 0.999f && fadeText == (t->plainWords() ? "fading" : "FADE") && std::fabs(kFade.alpha - fadeBase * gainSeen) < 0.03f;
    if (!fadeOk) bad.add("transition");
    std::set<std::tuple<bool, bool, bool, bool, bool, int, int>> distinct;
    for (const auto& [k, v] : looks) distinct.insert(v);
    if (distinct.size() != looks.size()) bad.add("styles non distincts");
    t->availableKey().setToggleState(false, juce::dontSendNotification);
    t->availableKey().onClick();
    tk::result("FB-STATES", bad.isEmpty(), "6 etats relus par la regle du peintre (libre, active a 0, positive, negative sur X, retard, transition : fondu %.2f, statut \"%s\") ; styles distincts %d / %d ; "
               "inexistante : 39 liaisons au plus (FB-GHOST)%s%s",
               gainSeen, fadeText.toRawUTF8(), static_cast<int>(distinct.size()), static_cast<int>(looks.size()), bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ S55p : FB-ID, FB-COLS, FB-BUNDLE, FB-FADE, FB-POS (faisceaux), FB-PAINT
  buildS55p(rig);
  rig.blocks(190, true);
  rig.m->refreshNow();
  rig.m->refreshNow();
  t = crossTool(rig, 0);
  idCheck(idS55, idBad);
  t->clearSelection();
  tk::result("FB-ID", idS0 == 39 && idS55 == 39, "carte, TABLE et Inspector : S0 %d / 39, S55p %d / 39%s%s", idS0, idS55, idBad.isEmpty() ? "" : " ; ecarts : ", idBad.joinIntoString(", ").toRawUTF8());
  const int colsS55 = colsCheck(colsBad);
  tk::result("FB-COLS", colsS0 == 39 && colsS55 == 39 && lockedBad == 0 && colsBad.isEmpty(),
             "39 rangees ; profondeurs liees, dans l'ordre de tabulation, fleches et Entree : S0 %d / 39, S55p %d / 39 (dont potards OFF verrouilles %d, modifies ou ouverts %d) ; %d colonne(s)%s%s",
             colsS0, colsS55, lockedRows, lockedBad, t->table().columnCount(), colsBad.isEmpty() ? "" : " ; ecarts : ", colsBad.joinIntoString(", ").toRawUTF8());
  {
    juce::StringArray bad;
    const auto& sc = view.scene();
    int members = 0, bundles = 0;
    for (const auto& l : sc.links) {
      if (l.ghost) continue;
      if (l.bundle > 1) {
        ++bundles;
        members += l.bundle;
      } else {
        members += 1;
      }
    }
    if (!(sc.visibleLinks == 39 && sc.bundled && bundles > 0 && members == 39)) bad.add("S55p regroupe");
    int unfoldOk = 0;
    const auto ref = firstCentres(*t, 13);
    float worst = 0.0f;
    for (int k = 0; k < 13; ++k) {
      t->focusNode(view.scene().nodes[static_cast<size_t>(k)].key);
      int own = 0, expect = 0;
      for (const auto& l : view.scene().links)
        if ((l.from == k || l.to == k) && !l.ghost) own += l.slot >= 0 ? 1 : 0;
      for (int s : t->slots()) {
        const auto [a, b] = t->endKeys(s);
        expect += (t->present(s) && (a == view.scene().nodes[static_cast<size_t>(k)].key || b == view.scene().nodes[static_cast<size_t>(k)].key)) ? 1 : 0;
      }
      unfoldOk += own == expect ? 1 : 0;
      worst = std::max(worst, moved(ref, firstCentres(*t, 13)));
    }
    key(view, juce::KeyPress::escapeKey);
    key(view, juce::KeyPress::escapeKey);
    worst = std::max(worst, moved(ref, firstCentres(*t, 13)));
    worstPos = std::max(worstPos, worst);
    if (worst > 0.0f) posBad.add("depliage / repliage");
    if (unfoldOk != 13) bad.add("depliage au focus");
    Rig s0r;
    auto* t0 = crossTool(s0r, 0);
    const bool s0Plain = t0 != nullptr && !t0->neural().scene().bundled;
    if (!s0Plain) bad.add("S0 regroupe");
    tk::result("FB-BUNDLE", bad.isEmpty(), "S0 sans faisceau %s ; S55p : %d visibles, %d faisceaux, membres + isolees = %d ; focus : liaisons du noeud depliees pour %d / 13 noeuds%s%s", s0Plain ? "oui" : "NON",
               view.scene().visibleLinks, bundles, members, unfoldOk, bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  tk::result("FB-POS", order && worstPos == 0.0f && posBad.isEmpty(), "ports PHASE ... CHAR puis OUT de haut en bas, colonne WT a gauche de OP1 ... BUS : %s ; deplacement maximal %.2f px (S0 : 16 operations ; S55p : depliage et repliage des faisceaux)%s%s",
             order ? "oui" : "NON", worstPos, posBad.isEmpty() ? "" : " ; ecarts : ", posBad.joinIntoString(", ").toRawUTF8());
  {
    int good = 0, total = 0;
    for (int k = 0; k < 13; ++k) {
      t->focusNode(view.scene().nodes[static_cast<size_t>(k)].key);
      const auto& sc = view.scene();
      for (size_t i = 0; i < sc.links.size(); ++i) {
        const auto& l = sc.links[i];
        if (!net::linkDrawn(sc, l)) continue;
        ++total;
        const bool touches = l.from == k || l.to == k;
        good += std::fabs(net::linkOpacity(sc, static_cast<int>(i)) - (touches ? 1.0f : 0.25f)) < 1e-6f ? 1 : 0;
      }
    }
    t->clearSelection();
    tk::result("FB-FADE", total > 0 && good == total, "13 noeuds au focus (S55p, faisceaux compris) : opacite conforme pour %d liaisons dessinees sur %d", good, total);
  }
  // FB-PAINT
  int restR = -1, restQ = -1, restP = -1, changed = 0, req = 0, reqNo = 0, moves = 0;
  {
    rig.m->refreshNow();
    pump(50);
    const int r0 = t->rebuilds(), q0 = view.repaintRequests(), p0 = view.paintCount();
    for (int k = 0; k < 60; ++k) {
      rig.m->refreshNow();
      pump(2);
    }
    restR = t->rebuilds() - r0;
    restQ = view.repaintRequests() - q0;
    restP = view.paintCount() - p0;
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = routeSlotInfo(fwd).depthParam;
    r.depth = 0.8f;
    const bool added = rig.p->modAdd(r).ok;
    rig.m->refreshNow();
    auto eff = [&] { return rig.p->telemetry().effectiveDepth[static_cast<size_t>(fwd)].load(); };
    for (int k = 0; k < 30 && added; ++k) {
      const float e0 = eff();
      const int v0 = t->dataRevision(), q1 = view.repaintRequests();
      rig.blocks(6);
      rig.m->refreshNow();
      const bool ch = t->dataRevision() != v0, rq = view.repaintRequests() > q1;
      moves += std::fabs(eff() - e0) >= 0.01f ? 1 : 0;
      changed += ch ? 1 : 0;
      req += (ch && rq) ? 1 : 0;
      reqNo += (!ch && rq) ? 1 : 0;
    }
  }
  if (shots) {
    auto shot = [&](const char* name) {
      rig.m->refreshNow();
      savePng(outDir.getChildFile(name), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    };
    t->clearSelection();
    shot("f03b-cross-neural-s55p-1440x900.png");
    t->selectSlot(crossSlot(kNodeOP2, kPortWtX));
    shot("f03b-cross-neural-focus-1440x900.png");
    t->clearSelection();
    rig.m->showSubContext(2, 1, 1);
    shot("f03b-cross-table-s55p-1440x900.png");
    rig.m->showSubContext(2, 1, 0);
    rig.size(960, 640, true);
    t = crossTool(rig, 0);
    shot("f03b-cross-neural-960x640.png");
    rig.m->setZoomPercent(75);
    shot("f03b-cross-neural-zoom75-960x640.png");
    rig.m->setZoomPercent(100);
    rig.size(1440, 900, true);
    t = crossTool(rig, 0);
    Rig r0;
    r0.size(1440, 900, true);
    if (auto* c0 = crossTool(r0, 0)) {
      c0->availableKey().setToggleState(true, juce::dontSendNotification);
      c0->availableKey().onClick();
      r0.m->refreshNow();
      savePng(outDir.getChildFile("f03b-cross-neural-s0-available-1440x900.png"), r0.m->createComponentSnapshot(r0.m->getLocalBounds(), true, 1.0f));
    }
  }
  juce::String cost, csv = "etat,focus,echelle,mediane_ms,max_ms\n";
  for (const bool focus : {false, true}) {
    if (focus) t->selectSlot(crossSlot(kNodeOP2, kPortWtX));
    else t->clearSelection();
    for (const float scale : {1.0f, 2.0f}) {
      std::vector<double> ms;
      for (int k = 0; k < 15; ++k) {
        const auto a = juce::Time::getHighResolutionTicks();
        const auto img = t->neural().createComponentSnapshot(t->neural().getLocalBounds(), true, scale);
        ms.push_back(juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - a) * 1000.0);
        juce::ignoreUnused(img);
      }
      std::sort(ms.begin(), ms.end());
      cost << "S55p" << (focus ? " focus" : " regroupe") << " x" << juce::String(static_cast<int>(scale)) << " " << juce::String(ms[ms.size() / 2], 2) << " ms ; ";
      csv << "S55p," << (focus ? "oui" : "non") << "," << juce::String(static_cast<int>(scale)) << "," << juce::String(ms[ms.size() / 2], 3) << "," << juce::String(ms.back(), 3) << "\n";
    }
  }
  t->clearSelection();
  if (shots) outDir.getChildFile("f03b-cost.csv").replaceWithText(csv);
  const bool aOk = sbd::s7::netDrawLine(diagCross);
  tk::result("FB-PAINT", aOk && restR == 0 && restQ == 0 && restP == 0 && moves > 0 && changed >= moves && req == changed && reqNo == 0,
             "(a) DIAGNOSTICS \"%s\" ; (b) repos : %d reconstruction, %d demande, %d dessin ; (c) effectif WT -> OP1 deplace dans %d ticks, donnees changees %d, repeint demande %d, sans changement %d ; "
             "(d) releve non juge : %s",
             diagCross.toRawUTF8(), restR, restQ, restP, moves, changed, req, reqNo, cost.toRawUTF8());
}

// ============================================================================================ F-03c : MODULATION
namespace {

MatrixToolApi* matrixTool(Rig& rig, int sub = -1) {
  rig.m->showSubTab(2, 2);
  if (sub >= 0) rig.m->showSubContext(2, 2, sub);
  rig.m->refreshNow();
  MatrixToolApi* t = nullptr;
  walk(*rig.m, [&](juce::Component& c) {
    if (t == nullptr)
      if (auto* x = dynamic_cast<MatrixToolApi*>(&c)) t = x;
  });
  return t;
}
// S64 (même construction qu'en F-01 et F-02) : 64 liens vers 64 destinations distinctes
void buildS64(Rig& rig) {
  std::vector<ParamId> modDest;
  // S64 est défini sur le registre d'origine (703 paramètres, F-01 / F-02) : les paramètres ajoutés ensuite (MM-3, MM-4)
  // n'y entrent pas, sinon la répartition des 64 destinations change et le scénario perd ses faisceaux (déclaré, 2026-12-04)
  for (int i = 0; i < std::min(kNumParams, 703); ++i)
    if (paramModulatable(static_cast<ParamId>(i))) modDest.push_back(static_cast<ParamId>(i));
  std::set<int> used;
  int added = 0, audioAsked = 0;
  const int need = kMaxModRoutes - static_cast<int>(rig.p->currentMod().routes.size());
  const int nd = static_cast<int>(modDest.size());
  for (int n = 0; n < need && nd > 0; ++n) {
    const int start = static_cast<int>((static_cast<long long>(n) * nd) / need);
    for (int off = 0; off < nd; ++off) {
      const ParamId dest = modDest[static_cast<size_t>((start + off) % nd)];
      if (used.count(idx(dest)) != 0) continue;
      ModRoute r;
      r.source = static_cast<ModSource>(1 + (added % (kNumModSources - 1)));
      r.dest = dest;
      r.depth = (added % 2 == 0 ? 1.0f : -1.0f) * (0.2f + 0.15f * static_cast<float>(added % 5));
      r.curve = static_cast<ModCurve>(added % 6);
      if (audioAsked < kMaxAudioRateRoutes && (paramSpec(dest).rates & kRateAudio) != 0) r.rate = ModRate::Audio;
      if (!rig.p->modAdd(r).ok) continue;
      used.insert(idx(dest));
      if (r.rate == ModRate::Audio) ++audioAsked;
      ++added;
      break;
    }
  }
}
std::map<int, juce::Point<float>> centresByKey(const net::Scene& s) {
  std::map<int, juce::Point<float>> m;
  for (const auto& n : s.nodes)
    if (n.key >= 0) m[n.key] = n.box.getCentre();
  return m;
}
float movedKeys(const std::map<int, juce::Point<float>>& a, const std::map<int, juce::Point<float>>& b) {
  float w = 0.0f;
  for (const auto& [k, p] : a)
    if (auto it = b.find(k); it != b.end()) w = std::max(w, p.getDistanceFrom(it->second));
  return w;
}
int linkIndexById(const net::Scene& s, std::uint32_t id) {
  for (size_t k = 0; k < s.links.size(); ++k)
    if (s.links[k].id == id) return static_cast<int>(k);
  return -1;
}

}  // namespace

void testR2F03c() {
  const char* ids[] = {"FC-SWITCH", "FC-POS", "FC-KEYS", "FC-SYNC", "FC-WRITE", "FC-ID", "FC-COLS", "FC-FILTER", "FC-BUNDLE", "FC-LABELS", "FC-FADE", "FC-PAINT"};
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool shots = outDir != juce::File() && outDir.isDirectory();
  juce::String diagMod;
  // ================================================================ FC-SWITCH (S0)
  {
    Rig rig;
    if (rig.m == nullptr) {
      for (auto* id : ids) tk::result(id, false, "editeur indisponible");
      return;
    }
    auto* t = matrixTool(rig);
    bool ok = t != nullptr;
    juce::String why;
    if (ok) {
      const bool def = t->view() == 0 && t->neuralView().isVisible() && rig.m->numSubContexts(2, 2) == 2;
      const auto before = stateOf(*rig.p);
      const bool undoB = rig.p->canUndo(), dirtyB = rig.p->dirty();
      click(t->viewTabs(), t->viewTabs().tabBox(1).getCentre());
      const bool c1 = t->view() == 1;
      click(t->viewTabs(), t->viewTabs().tabBox(0).getCentre());
      rig.m->showSubContext(2, 2, 1);
      rig.m->showSubContext(2, 2, 0);
      const bool noWrite = stateOf(*rig.p) == before && rig.p->canUndo() == undoB && rig.p->dirty() == dirtyB;
      rig.m->showSubContext(2, 0, 1);
      rig.m->showSubContext(2, 1, 1);
      t = matrixTool(rig);
      const bool indep = t != nullptr && t->view() == 0 && rig.m->context().netView[0] == 1 && rig.m->context().netView[1] == 1;
      rig.m->showSubContext(2, 2, 1);
      rig.m->showSpace(0);
      t = matrixTool(rig);
      const bool kept = t != nullptr && t->view() == 1;
      rig.close();
      rig.open();
      t = matrixTool(rig);
      const bool fresh = t != nullptr && t->view() == 0;
      ok = def && c1 && noWrite && indep && kept && fresh;
      why << "NEURAL par defaut " << (def ? "oui" : "NON") << " ; bascules " << (c1 ? "ok" : "ECART") << " ; aucune ecriture " << (noWrite ? "oui" : "NON") << " ; memoires des trois outils independantes "
          << (indep ? "oui" : "NON") << " ; TABLE retrouve " << (kept ? "oui" : "NON") << " ; NEURAL a la reouverture " << (fresh ? "oui" : "NON");
      if (t != nullptr) {
        const auto img = t->neuralView().createComponentSnapshot(t->neuralView().getLocalBounds(), true, 1.0f);
        juce::ignoreUnused(img);
        diagMod = diagRow(*rig.m, "Network MOD");  // R2-I (R-10)
        if (shots) {
          t = matrixTool(rig, 0);
          rig.m->refreshNow();
          savePng(outDir.getChildFile("f03c-mod-neural-s0-1440x900.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
        }
      }
    }
    tk::result("FC-SWITCH", ok, "%s", why.toRawUTF8());
  }

  Rig rig;
  rig.size(1440, 900, true);
  buildS64(rig);
  rig.blocks(190, true);
  rig.m->refreshNow();
  rig.m->refreshNow();
  auto* t = matrixTool(rig, 0);
  if (t == nullptr || rig.p->currentMod().routes.size() != 64) {
    for (size_t k = 1; k < std::size(ids); ++k) tk::result(ids[k], false, "outil MODULATION introuvable ou S64 incomplet");
    return;
  }
  auto& view = t->neuralView();
  auto& host = t->host();
  const auto routes = rig.p->currentMod().routes;
  const std::uint32_t idA = routes.front().id;
  const int srcA = static_cast<int>(routes.front().source);
  // ================================================================ FC-BUNDLE, FC-LABELS, FC-FADE (S64)
  {
    juce::StringArray bad;
    const auto& sc = view.scene();
    int members = 0, bundles = 0;
    for (const auto& l : sc.links) {
      if (l.bundle > 1) {
        ++bundles;
        members += l.bundle;
      } else if (l.id != 0) {
        ++members;
      }
    }
    if (!(sc.visibleLinks == 64 && sc.bundled && bundles > 0 && members == 64)) bad.add("regroupement");
    host.hostFocusNode(srcA);
    int own = 0, expect = 0;
    for (const auto& l : view.scene().links) own += (l.id != 0 && l.bundle == 1 && static_cast<int>(view.scene().nodes[static_cast<size_t>(l.from)].key) == srcA) ? 1 : 0;
    for (const auto& r : routes) expect += static_cast<int>(r.source) == srcA ? 1 : 0;
    if (own != expect) bad.add("tiroir de la source");
    const int dom = net::MatrixLayout::domainOf(routes.front().dest);
    host.hostFocusNode(20000 + dom);
    int ownD = 0, expectD = 0;
    for (const auto& l : view.scene().links) ownD += (l.id != 0 && l.bundle == 1) ? 1 : 0;
    for (const auto& r : routes) expectD += net::MatrixLayout::domainOf(r.dest) == dom ? 1 : 0;
    if (ownD < expectD) bad.add("tiroir du domaine");
    host.hostClearSelection();
    tk::result("FC-BUNDLE", bad.isEmpty(), "S64 : %d visibles, %d faisceaux, membres + isoles = %d ; tiroir de la source %d / %d liens ; tiroir du domaine %d / %d%s%s", sc.visibleLinks, bundles, members,
               own, expect, ownD, expectD, bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  {
    host.hostClearSelection();
    host.hostSetHover(-1);
    const int rest = net::labelChips(view.scene());
    host.hostFocusNode(srcA);
    host.hostSetHover(linkIndexById(view.scene(), idA));
    const int hover = net::labelChips(view.scene());
    host.hostSetHover(-1);
    t->selectLink(idA, false);
    const int focus = net::labelChips(view.scene());
    host.hostClearSelection();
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
    tk::result("FC-LABELS", rest == 0 && hover == 1 && focus == 1 && overlaps == 0 && smallest >= 9.0f, "pastilles : repos %d, survol %d, focus %d ; chevauchements %d ; plus petit libelle a 75 %% : %.1f px", rest,
               hover, focus, overlaps, smallest);
  }
  {
    int good = 0, total = 0, sources = 0;
    std::set<int> srcs;
    for (const auto& r : routes) srcs.insert(static_cast<int>(r.source));
    for (int s : srcs) {
      host.hostFocusNode(s);
      const auto& sc = view.scene();
      if (sc.focusNode < 0) continue;
      ++sources;
      for (size_t i = 0; i < sc.links.size(); ++i) {
        if (!net::linkDrawn(sc, sc.links[i])) continue;
        ++total;
        const bool touches = sc.links[i].from == sc.focusNode || sc.links[i].to == sc.focusNode;
        good += std::fabs(net::linkOpacity(sc, static_cast<int>(i)) - (touches ? 1.0f : 0.25f)) < 1e-6f ? 1 : 0;
      }
    }
    host.hostClearSelection();
    tk::result("FC-FADE", total > 0 && good == total, "%d sources au focus (S64) : opacite conforme pour %d liens et faisceaux dessines sur %d", sources, good, total);
  }
  // ================================================================ FC-POS (S64)
  {
    juce::StringArray bad;
    const auto& sc0 = view.scene();
    bool order = true;
    float srcX = -1.0f, domX = -1.0f;
    for (const auto& n : sc0.nodes) {
      if (n.shape == net::Node::Shape::Source || n.shape == net::Node::Shape::Family) srcX = std::max(srcX, n.box.getRight());
      if (n.shape == net::Node::Shape::Domain) domX = domX < 0.0f ? n.box.getX() : std::min(domX, n.box.getX());
    }
    order = srcX > 0.0f && domX > srcX;
    float worst = 0.0f;
    auto refRest = centresByKey(view.scene());
    // nouveau lien vers une destination encore sans lien, dans le domaine WT, tiroir du domaine ouvert
    host.hostFocusNode(20000 + 0);
    auto refDrawer = centresByKey(view.scene());
    ParamId fresh = ParamId::Count;
    std::set<int> usedDest;
    for (const auto& r : routes) usedDest.insert(idx(r.dest));
    rig.p->modRemove(routes.back().id);  // place pour un lien de plus (64 au plus)
    rig.m->refreshNow();
    for (int i = 0; i < kNumParams && fresh == ParamId::Count; ++i)
      if (paramModulatable(static_cast<ParamId>(i)) && usedDest.count(i) == 0 && net::MatrixLayout::domainOf(static_cast<ParamId>(i)) == 0) fresh = static_cast<ParamId>(i);
    ModRoute nr;
    nr.source = ModSource::Lfo2;
    nr.dest = fresh;
    nr.depth = 0.5f;
    const bool addOk = fresh != ParamId::Count && rig.p->modAdd(nr).ok;
    rig.m->refreshNow();
    host.hostFocusNode(20000 + 0);
    const auto afterAdd = centresByKey(view.scene());
    worst = std::max(worst, movedKeys(refDrawer, afterAdd));
    tk::info("FC-POS : apres ajout (tiroir WT) %.2f px", movedKeys(refDrawer, afterAdd));
    bool lastInDomain = false;
    if (addOk) {
      const auto it = afterAdd.find(10000 + idx(fresh));
      if (it != afterAdd.end()) {
        lastInDomain = true;
        for (const auto& [k, p] : afterAdd)
          if (k >= 10000 && k < 20000 && k != 10000 + idx(fresh) && refDrawer.count(k) != 0 && p.y > it->second.y) lastInDomain = false;
      }
    }
    if (!lastInDomain) bad.add("nouvelle destination en fin de domaine");
    rig.p->undo();  // retrait du lien ajoute
    rig.m->refreshNow();
    host.hostFocusNode(20000 + 0);
    worst = std::max(worst, movedKeys(refDrawer, centresByKey(view.scene())));
    tk::info("FC-POS : apres retrait (tiroir WT) %.2f px", movedKeys(refDrawer, centresByKey(view.scene())));
    rig.p->undo();  // le 64e lien revient
    rig.m->refreshNow();
    host.hostClearSelection();
    worst = std::max(worst, movedKeys(refRest, centresByKey(view.scene())));
    tk::info("FC-POS : S64 retrouve, sans focus %.2f px", movedKeys(refRest, centresByKey(view.scene())));
    // glisser de profondeur (carte), filtres
    t->selectLink(idA, false);
    const auto refSel = centresByKey(view.scene());  // même focus : seul le geste peut déplacer
    if (auto* d = t->cardDepth()) {
      drag(*d, -20.0f, [&] {
        rig.m->refreshNow();
        worst = std::max(worst, movedKeys(refSel, centresByKey(view.scene())));
        tk::info("FC-POS : glisser ouvert %.2f px", movedKeys(refSel, centresByKey(view.scene())));
      });
      rig.p->undo();
    }
    host.hostClearSelection();
    for (int k = 0; k < 4; ++k) {
      click(t->stateFilterTabs(), t->stateFilterTabs().tabBox(k).getCentre());
      worst = std::max(worst, movedKeys(refRest, centresByKey(view.scene())));
      tk::info("FC-POS : filtre d'etat %d %.2f px", k, movedKeys(refRest, centresByKey(view.scene())));
    }
    click(t->stateFilterTabs(), t->stateFilterTabs().tabBox(0).getCentre());
    if (!typeFilter(*t, t->filterText(), "lfo")) bad.add("filtre texte non traite");
    worst = std::max(worst, movedKeys(refRest, centresByKey(view.scene())));
    tk::info("FC-POS : filtre texte %.2f px", movedKeys(refRest, centresByKey(view.scene())));
    if (!typeFilter(*t, t->filterText(), {})) bad.add("filtre texte vide non traite");
    if (worst > 0.0f) bad.add("deplacement");
    tk::result("FC-POS", order && bad.isEmpty(), "sources par famille a gauche des domaines : %s ; deplacement maximal des noeuds existants %.2f px (ajout et retrait d'un lien, tiroir, glisser, filtres) ; destination nouvelle en fin de domaine : %s%s%s",
               order ? "oui" : "NON", worst, lastInDomain ? "oui" : "NON", bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ FC-KEYS (S64)
  {
    juce::StringArray bad;
    auto expect = [&](bool c, const char* w) {
      if (!c) bad.add(w);
    };
    host.hostClearSelection();
    key(view, juce::KeyPress::leftKey);
    expect(t->focusKey() > 0, "gauche sans focus -> une source");
    const int s0 = t->focusKey();
    key(view, juce::KeyPress::downKey);
    expect(t->focusKey() > 0 && t->focusKey() != s0, "bas -> source suivante");
    host.hostFocusNode(srcA);
    const auto order = net::nodeLinkOrder(view.scene(), view.scene().focusNode);
    std::set<std::uint32_t> seen;
    for (size_t k = 0; k < order.size(); ++k) {
      key(view, juce::KeyPress::tabKey);
      seen.insert(t->selectedLink());
    }
    expect(!order.empty() && seen.size() == order.size(), "Tab : liens de la source, chacun une fois");
    for (size_t k = 0; k < order.size() + 1 && t->selectedLink() != idA; ++k) key(view, juce::KeyPress::tabKey);
    key(view, juce::KeyPress::returnKey);
    bool entry = false;
    if (auto* d = t->cardDepth())
      walk(*d, [&](juce::Component& c) { entry = entry || (dynamic_cast<juce::TextEditor*>(&c) != nullptr && c.isVisible()); });
    expect(entry, "Entree ouvre la saisie");
    if (auto* d = t->cardDepth()) d->hideTextBox(true);
    t->selectLink(idA, true);
    key(view, juce::KeyPress::deleteKey);
    bool gone = true;
    for (const auto& r : rig.p->currentMod().routes) gone = gone && r.id != idA;
    expect(gone, "Suppr retire le lien");
    rig.p->undo();
    rig.m->refreshNow();
    bool back = false;
    for (const auto& r : rig.p->currentMod().routes) back = back || r.id == idA;
    expect(back, "Undo rend le lien");
    t->selectLink(idA, false);
    const bool e1 = key(view, juce::KeyPress::escapeKey) && t->selectedLink() == 0;
    const bool e2 = key(view, juce::KeyPress::escapeKey) && t->focusKey() < 0;
    const bool e3 = !key(view, juce::KeyPress::escapeKey);
    expect(e1 && e2 && e3, "Echap x3");
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    const auto it = std::find(all.begin(), all.end(), &view);
    expect(!key(view, juce::KeyPress::tabKey) && it != all.end() && it + 1 != all.end(), "Tab quitte la vue");
    tk::result("FC-KEYS", bad.isEmpty(), "fleches, Tab (%d liens de la source), Entree, Suppr et Undo, Echap x3, Tab hors de la vue%s%s", static_cast<int>(order.size()), bad.isEmpty() ? " : conformes" : " ; ecarts : ",
               bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ FC-SYNC (S64)
  {
    juce::StringArray bad;
    host.hostFocusNode(srcA);
    if (const int li = linkIndexById(view.scene(), idA); li >= 0) click(view, net::linkPoint(view.scene(), li, 0.5f));
    rig.m->refreshNow();
    if (!(t->selectedLink() == idA && rig.m->inspector().current() == routes.front().dest)) bad.add("NEURAL -> Inspector");
    rig.m->showSubContext(2, 2, 1);
    if (!t->rowSelected(idA)) bad.add("NEURAL -> TABLE");
    const std::uint32_t idB = routes[10].id;
    if (auto* r = t->tableRow(idB)) click(*r, {4.0f, 4.0f});
    rig.m->refreshNow();
    rig.m->showSubContext(2, 2, 0);
    if (!(t->selectedLink() == idB && view.scene().focusLink == idB && rig.m->inspector().current() == routes[10].dest)) bad.add("TABLE -> NEURAL et Inspector");
    const std::uint32_t idC = routes[20].id;
    rig.m->selectParam(routes[20].dest);
    rig.m->refreshNow();
    const bool n3 = t->selectedLink() == idC;
    rig.m->showSubContext(2, 2, 1);
    if (!(n3 && t->rowSelected(idC))) bad.add("Inspector -> NEURAL et TABLE");
    rig.m->showSubContext(2, 2, 0);
    host.hostClearSelection();
    tk::result("FC-SYNC", bad.isEmpty(), "trois sens%s%s", bad.isEmpty() ? " : conformes" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ FC-WRITE, FC-ID, FC-COLS (S64)
  {
    juce::StringArray bad;
    const auto A = stateOf(*rig.p);
    auto viaCard = [&](const std::function<void()>& act) {
      rig.m->showSubContext(2, 2, 0);
      t->selectLink(idA, false);
      act();
      const auto s = stateOf(*rig.p);
      const auto l = rig.p->undoLabel();
      rig.p->undo();
      rig.m->refreshNow();
      return std::make_pair(s, l);
    };
    auto viaTable = [&](const std::function<void()>& act) {
      rig.m->showSubContext(2, 2, 1);
      rig.m->refreshNow();
      act();
      const auto s = stateOf(*rig.p);
      const auto l = rig.p->undoLabel();
      rig.p->undo();
      rig.m->refreshNow();
      return std::make_pair(s, l);
    };
    const auto d1 = viaCard([&] {
      if (auto* d = t->cardDepth()) key(*d, juce::KeyPress::upKey);
    });
    const auto d2 = viaTable([&] {
      if (auto* d = t->rowDepth(idA)) key(*d, juce::KeyPress::upKey);
    });
    if (!(d1.first == d2.first && d1.second == d2.second && d1.first != A)) bad.add("profondeur au clavier");
    const auto k1 = viaCard([&] {
      if (auto* b = t->cardLock()) toggleClick(*b);
    });
    const auto k2 = viaTable([&] {
      if (auto* b = t->rowLock(idA)) toggleClick(*b);
    });
    if (!(k1.first == k2.first && k1.second == k2.second && k1.first != A)) bad.add("LOCK");
    const auto r1 = viaCard([&] {
      if (auto* b = t->cardRemove()) b->onClick();
    });
    const auto r2 = viaTable([&] {
      if (auto* b = t->rowRemove(idA)) b->onClick();
    });
    const auto r3 = viaCard([&] { key(view, juce::KeyPress::deleteKey); });
    if (!(r1.first == r2.first && r2.first == r3.first && r1.second == r2.second && r2.second == r3.second && r1.first != A)) bad.add("retrait");
    if (stateOf(*rig.p) != A) bad.add("etat non retrouve");
    tk::result("FC-WRITE", bad.isEmpty(), "profondeur au clavier (carte / TABLE) \"%s\" / \"%s\" ; LOCK \"%s\" / \"%s\" ; retrait (carte, TABLE, Suppr) \"%s\"%s%s", d1.second.c_str(), d2.second.c_str(),
               k1.second.c_str(), k2.second.c_str(), r1.second.c_str(), bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  {
    int ok = 0;
    juce::StringArray bad;
    for (const auto& r : rig.p->currentMod().routes) {
      rig.m->showSubContext(2, 2, 0);
      t->selectLink(r.id, false);
      rig.m->refreshNow();
      const juce::String exp = "#" + juce::String(static_cast<int>(r.id));
      const bool good = t->cardRow("LINK ID").startsWith(exp + " ") && t->rowStatus(r.id).startsWith(exp + " ") && rig.m->inspector().current() == r.dest && t->cardRow("DEST ID") == juce::String(paramSpec(r.dest).stableId);
      ok += good ? 1 : 0;
      if (!good && bad.size() < 3) bad.add(exp);
    }
    host.hostClearSelection();
    tk::result("FC-ID", ok == 64, "identite #n du lien (carte, rangee de TABLE) et StableID de la destination (carte, Inspector) : %d / 64%s%s", ok, bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  {
    juce::StringArray bad;
    rig.m->showSubContext(2, 2, 1);
    rig.m->refreshNow();
    const auto h = t->tableHeaders();
    if (!(h.size() == 7 && h[0] == u8("SOURCE \xe2\x86\x92 DEST") && h[1] == "DEPTH" && h[2] == "CURVE" && h[3] == "RATE" && h[4] == "VIA" && h[5] == "STATUS" && h[6] == "LOCK")) bad.add("en-tetes");
    auto all = juce::KeyboardFocusTraverser().getAllComponents(rig.m);
    int good = 0;
    for (const auto id : t->tableIds()) {
      auto* d = t->rowDepth(id);
      auto* l = t->rowLock(id);
      if (d == nullptr || l == nullptr) continue;
      const auto before = stateOf(*rig.p);
      const bool reach = d->getWantsKeyboardFocus() && std::find(all.begin(), all.end(), d) != all.end() && std::find(all.begin(), all.end(), l) != all.end();
      key(*d, juce::KeyPress::upKey);
      const bool depthEdit = stateOf(*rig.p) != before;
      rig.p->undo();
      rig.m->refreshNow();
      bool lockedRead = false;
      for (const auto& r : rig.p->currentMod().routes)
        if (r.id == id) lockedRead = r.locked == l->getToggleState();
      toggleClick(*l);
      bool lockedWritten = false;
      for (const auto& r : rig.p->currentMod().routes)
        if (r.id == id) lockedWritten = r.locked;
      rig.p->undo();
      rig.m->refreshNow();
      if (reach && depthEdit && lockedRead && lockedWritten && stateOf(*rig.p) == before) ++good;
      else if (bad.size() < 3) bad.add("#" + juce::String(static_cast<int>(id)));
    }
    rig.m->showSubContext(2, 2, 0);
    tk::result("FC-COLS", good == 64 && bad.isEmpty(), "colonnes SOURCE -> DEST, DEPTH, CURVE, RATE, VIA, STATUS, LOCK ; rangees avec LOCK lu et ecrit et profondeur au clavier : %d / 64%s%s", good,
               bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ FC-FILTER (S64)
  {
    juce::StringArray bad;
    const auto before = stateOf(*rig.p);
    const auto mm = rig.p->currentMod();
    const auto st = modRouteStatus(mm);
    for (int f = 0; f < 4; ++f) {
      rig.m->showSubContext(2, 2, 0);
      click(t->stateFilterTabs(), t->stateFilterTabs().tabBox(f).getCentre());
      rig.m->refreshNow();
      host.hostFocusNode(srcA);  // tiroir : liens de la source visibles
      std::set<std::uint32_t> expect;
      for (size_t k = 0; k < mm.routes.size(); ++k) {
        const bool act = st[k] == ModInactive::Active;
        const bool mod = act && rig.m->context().watch.published() && rig.p->telemetry().modulated[static_cast<size_t>(idx(mm.routes[k].dest))].load() != 0;
        if (f == 0 || (f == 1 && act) || (f == 2 && !act) || (f == 3 && mod)) expect.insert(mm.routes[k].id);
      }
      rig.m->showSubContext(2, 2, 1);
      rig.m->refreshNow();
      const auto tv = t->tableIds();
      const std::set<std::uint32_t> table(tv.begin(), tv.end());
      rig.m->showSubContext(2, 2, 0);
      int visible = view.scene().visibleLinks;
      if (!(table == expect && visible == static_cast<int>(expect.size()))) bad.add(juce::String(f));
    }
    click(t->stateFilterTabs(), t->stateFilterTabs().tabBox(0).getCentre());
    t->filterText().setText("lfo", false);
    t->filterText().onTextChange();
    rig.m->showSubContext(2, 2, 1);
    rig.m->refreshNow();
    const auto tv = t->tableIds();
    rig.m->showSubContext(2, 2, 0);
    if (!(static_cast<int>(tv.size()) == view.scene().visibleLinks && !tv.empty())) bad.add("texte");
    t->filterText().setText({}, false);
    t->filterText().onTextChange();
    host.hostClearSelection();
    if (stateOf(*rig.p) != before) bad.add("ecriture");
    tk::result("FC-FILTER", bad.isEmpty(), "ALL / ACTIVE / INACTIVE / MODULATED et texte : memes ensembles en NEURAL et en TABLE, conformes a la definition ; aucune ecriture%s%s", bad.isEmpty() ? "" : " ; ecarts : ",
               bad.joinIntoString(", ").toRawUTF8());
  }
  // ================================================================ FC-PAINT (S64) et captures
  int restR = -1, restQ = -1, restP = -1, changed = 0, req = 0, reqNo = 0;
  {
    host.hostClearSelection();
    rig.m->refreshNow();
    pump(50);
    const int r0 = t->rebuilds(), q0 = view.repaintRequests(), p0 = view.paintCount();
    for (int k = 0; k < 60; ++k) {
      rig.m->refreshNow();
      pump(2);
    }
    restR = t->rebuilds() - r0;
    restQ = view.repaintRequests() - q0;
    restP = view.paintCount() - p0;
    for (int k = 0; k < 30; ++k) {
      const int v0 = t->dataRevision(), q1 = view.repaintRequests();
      rig.blocks(6);
      rig.m->refreshNow();
      const bool ch = t->dataRevision() != v0, rq = view.repaintRequests() > q1;
      changed += ch ? 1 : 0;
      req += (ch && rq) ? 1 : 0;
      reqNo += (!ch && rq) ? 1 : 0;
    }
  }
  if (shots) {
    auto shot = [&](const char* name) {
      rig.m->refreshNow();
      savePng(outDir.getChildFile(name), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    };
    host.hostClearSelection();
    shot("f03c-mod-neural-s64-1440x900.png");
    host.hostFocusNode(srcA);
    t->selectLink(idA, true);
    shot("f03c-mod-neural-focus-1440x900.png");
    host.hostClearSelection();
    rig.m->showSubContext(2, 2, 1);
    shot("f03c-mod-table-s64-1440x900.png");
    rig.m->showSubContext(2, 2, 0);
    rig.size(960, 640, true);
    t = matrixTool(rig, 0);
    shot("f03c-mod-neural-960x640.png");
    rig.m->setZoomPercent(75);
    shot("f03c-mod-neural-zoom75-960x640.png");
    rig.m->setZoomPercent(100);
    rig.size(1440, 900, true);
    t = matrixTool(rig, 0);
  }
  juce::String cost, csv = "etat,focus,echelle,mediane_ms,max_ms\n";
  for (const bool focus : {false, true}) {
    if (focus) {
      t->host().hostFocusNode(srcA);
      t->selectLink(idA, true);
    } else {
      t->host().hostClearSelection();
    }
    for (const float scale : {1.0f, 2.0f}) {
      std::vector<double> ms;
      for (int k = 0; k < 15; ++k) {
        const auto a = juce::Time::getHighResolutionTicks();
        const auto img = t->neuralView().createComponentSnapshot(t->neuralView().getLocalBounds(), true, scale);
        ms.push_back(juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - a) * 1000.0);
        juce::ignoreUnused(img);
      }
      std::sort(ms.begin(), ms.end());
      cost << "S64" << (focus ? " tiroir" : " regroupe") << " x" << juce::String(static_cast<int>(scale)) << " " << juce::String(ms[ms.size() / 2], 2) << " ms ; ";
      csv << "S64," << (focus ? "oui" : "non") << "," << juce::String(static_cast<int>(scale)) << "," << juce::String(ms[ms.size() / 2], 3) << "," << juce::String(ms.back(), 3) << "\n";
    }
  }
  t->host().hostClearSelection();
  if (shots) outDir.getChildFile("f03c-cost.csv").replaceWithText(csv);
  tk::result("FC-PAINT", sbd::s7::netDrawLine(diagMod) && restR == 0 && restQ == 0 && restP == 0 && changed > 0 && req == changed && reqNo == 0,
             "(a) DIAGNOSTICS \"%s\" ; (b) repos : %d reconstruction, %d demande, %d dessin ; (c) sources publiees en mouvement : donnees changees %d ticks sur 30, repeint demande %d, sans changement %d ; (d) releve non juge : %s",
             diagMod.toRawUTF8(), restR, restQ, restP, changed, req, reqNo, cost.toRawUTF8());
}

// ============================================================================================ F-03d : recette d'ensemble
//  FD-ACT        NN-02, NN-06, GS-03 : activité publiée de la matrice (F-03d-0)
//  FD-STATES-FM  NN-01, INV-12 : états des liaisons FM (règle du peintre, texte de TABLE)
//  FD-STATES-MOD NN-01, INV-12 : états des liens de la matrice (polarités, INV, raison)
//  FD-FILTER     NN-11 : filtres d'état et de texte de FM et CROSS (mêmes ensembles, aucune écriture)
//  FD-REACH-MOD  NN-27 : liens inactifs de la matrice atteignables et réactivables
//  FD-CREATE-MOD NN-03, INV-05 : la vue NEURAL de la matrice ne crée rien ; sélecteur d'ajout = destinations modulables
namespace {

// traite la file jusqu'à un message témoin posté maintenant (file traitée dans l'ordre) : ce qui est posté avant l'est aussi
bool flushQueue(int maxMs = 10000) {
  auto reached = std::make_shared<bool>(false);
  juce::MessageManager::callAsync([reached] { *reached = true; });
  const auto t0 = juce::Time::getMillisecondCounter();
  while (!*reached) {
    if (juce::Time::getMillisecondCounter() - t0 > static_cast<juce::uint32>(maxMs)) return false;
    pump(2);
  }
  return true;
}

// style lu par la fonction du peintre : pointillé, tirets, pointe creuse, chevron, D, largeur x10, opacité x100, origine, INV
using Look = std::tuple<bool, bool, bool, bool, bool, int, int, int, bool>;
Look lookKey(const net::LinkLook& k) {
  return {k.dotted, k.longDash, k.hollowArrow, k.chevron, k.badgeD, static_cast<int>(std::lround(k.width * 10.0f)), static_cast<int>(std::lround(k.alpha * 100.0f)), k.origin, k.inv};
}

float publishedSource(SubdestrucktProcessor& p, int src) { return juce::jlimit(0.0f, 1.0f, std::fabs(p.telemetry().sources[static_cast<size_t>(src)].load())); }

// Effective publiée normalisée comme l'anneau des commandes ; -1 si la destination n'est pas publiée modulée
float publishedEffective(SubdestrucktProcessor& p, int id) {
  const auto i = static_cast<size_t>(id);
  if (p.telemetry().modulated[i].load() == 0) return -1.0f;
  auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[id]);
  return hp != nullptr ? juce::jlimit(0.0f, 1.0f, hp->convertTo0to1(p.telemetry().effective[i].load())) : -1.0f;
}

std::vector<ParamId> modulatableDests() {
  std::vector<ParamId> v;
  for (int i = 0; i < kNumParams; ++i)
    if (paramModulatable(static_cast<ParamId>(i))) v.push_back(static_cast<ParamId>(i));
  return v;
}

std::uint32_t addLink(Rig& rig, ModSource src, ParamId dst, float depth, ModPolarity pol = ModPolarity::Centered, bool inv = false, bool enabled = true, ModRate rate = ModRate::Control) {
  ModRoute r;
  r.source = src;
  r.dest = dst;
  r.depth = depth;
  r.polarity = pol;
  r.invert = inv;
  r.enabled = enabled;
  r.rate = rate;
  if (!rig.p->modAdd(r).ok) return 0;
  return rig.p->currentMod().routes.back().id;
}

}  // namespace

void testR2F03d() {
  const char* ids[] = {"FD-ACT", "FD-STATES-FM", "FD-STATES-MOD", "FD-FILTER", "FD-REACH-MOD", "FD-CREATE-MOD"};
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool shots = outDir != juce::File() && outDir.isDirectory();
  const auto shot = [&](Rig& rig, const char* name) {
    if (!shots) return;
    rig.m->refreshNow();
    savePng(outDir.getChildFile(name), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
  };
  const int lfo1 = static_cast<int>(ModSource::Lfo1);

  // ================================================================ FD-ACT (matrice, S64)
  {
    Rig rig;
    if (rig.m == nullptr) {
      for (auto* id : ids) tk::result(id, false, "editeur indisponible");
      return;
    }
    rig.size(1440, 900, true);
    buildS64(rig);
    auto* t = matrixTool(rig, 0);
    if (t == nullptr || rig.p->currentMod().routes.size() != 64) {
      tk::result("FD-ACT", false, "outil MODULATION introuvable ou S64 incomplet");
    } else {
      juce::StringArray bad;
      auto& view = t->neuralView();
      auto& host = t->host();
      const auto countAct = [](const net::Scene& sc) {
        int n = 0;
        for (const auto& x : sc.nodes) n += (x.activity || x.ring) ? 1 : 0;
        return n;
      };
      // (a) aucun bloc audio traité : rien de publié, rien de dessiné
      rig.m->refreshNow();
      int a0 = countAct(view.scene());
      host.hostFocusNode(lfo1);
      a0 += countAct(view.scene());
      host.hostClearSelection();
      if (a0 != 0) bad.add("(a) activite sans donnee publiee");
      // (b) S64 joué : note tenue, LFO libres ; 30 relevés de 6 blocs
      rig.blocks(190, true);
      rig.m->refreshNow();
      rig.m->refreshNow();
      std::set<int> lfoVals;
      int srcRead = 0, srcBad = 0;
      for (int k = 0; k < 30; ++k) {
        rig.blocks(6);
        rig.m->refreshNow();
        for (const auto& n : view.scene().nodes) {
          if (n.shape != net::Node::Shape::Source) continue;
          const auto lk = net::nodeLook(n);
          const float want = publishedSource(*rig.p, n.key);
          ++srcRead;
          if (!(n.activity && std::fabs(lk.bar - want) <= 0.01f && std::fabs(lk.halo - want) <= 0.01f)) ++srcBad;
          if (n.key == lfo1 && n.activity) lfoVals.insert(static_cast<int>(std::lround(*n.activity * 100.0f)));
        }
      }
      if (srcRead == 0 || srcBad > 0) bad.add("(b) activite des sources");
      if (lfoVals.size() < 2) bad.add("(b) LFO1 immobile");
      if (shots) shot(rig, "f03d-mod-activity-s64-1440x900.png");
      // (c) mêmes valeurs publiées, autres profondeurs : mêmes activités
      bool sameAct = false;
      {
        net::MatrixData d1;
        d1.state = rig.p->currentMod();
        d1.status = modRouteStatus(d1.state);
        std::array<float, kNumModSources> v{};
        for (int s = 0; s < kNumModSources; ++s) v[static_cast<size_t>(s)] = rig.p->telemetry().sources[static_cast<size_t>(s)].load();
        d1.sources = v;
        auto d2 = d1;
        for (auto& r : d2.state.routes) r.depth = juce::jlimit(-1.0f, 1.0f, 0.1f - 0.5f * r.depth);
        net::MatrixLayout l1, l2;
        const net::ViewState vs;
        const auto s1 = net::matrixScene(view.sceneArea(), d1, l1, vs), s2 = net::matrixScene(view.sceneArea(), d2, l2, vs);
        sameAct = s1.nodes.size() == s2.nodes.size();
        int withAct = 0;
        for (size_t k = 0; sameAct && k < s1.nodes.size(); ++k) {
          sameAct = s1.nodes[k].activity == s2.nodes[k].activity;
          withAct += s1.nodes[k].activity ? 1 : 0;
        }
        sameAct = sameAct && withAct > 0;
      }
      if (!sameAct) bad.add("(c) activite dependante de la profondeur");
      // (d) anneau Effective : LFO1 au focus, tiroir de ses destinations
      int ringRead = 0, ringBad = 0, ringShown = 0;
      host.hostFocusNode(lfo1);
      rig.m->refreshNow();
      for (const auto& n : view.scene().nodes) {
        if (n.shape != net::Node::Shape::Destination) continue;
        ++ringRead;
        const float want = publishedEffective(*rig.p, n.key - 10000);
        const auto lk = net::nodeLook(n);
        if (want < 0.0f ? lk.ring >= 0.0f : !(lk.ring >= 0.0f && std::fabs(lk.ring - want) <= 0.01f)) ++ringBad;
        ringShown += lk.ring >= 0.0f ? 1 : 0;
      }
      if (ringRead == 0 || ringShown == 0 || ringBad > 0) bad.add("(d) anneau Effective");
      if (shots) {
        for (const auto& r : rig.p->currentMod().routes)
          if (static_cast<int>(r.source) == lfo1) {
            t->selectLink(r.id, true);
            break;
          }
        shot(rig, "f03d-mod-activity-focus-1440x900.png");
      }
      // (d) familles repliées (960 x 640) : maximum de leurs sources
      int fams = 0, famBad = 0;
      host.hostClearSelection();
      rig.size(960, 640, true);
      t = matrixTool(rig, 0);
      rig.m->refreshNow();
      for (const auto& n : t->neuralView().scene().nodes) {
        if (n.shape != net::Node::Shape::Family) continue;
        ++fams;
        float mx = 0.0f;
        for (int s = 1; s < kNumModSources; ++s)
          if (net::sourceFamily(static_cast<ModSource>(s)) == n.group) mx = std::max(mx, publishedSource(*rig.p, s));
        const auto lk = net::nodeLook(n);
        if (!(lk.bar >= 0.0f && std::fabs(lk.bar - mx) <= 0.01f)) ++famBad;
      }
      if (fams == 0 || famBad > 0) bad.add("(d) familles repliees");
      if (shots) shot(rig, "f03d-mod-activity-960x640.png");
      rig.size(1440, 900, true);
      t = matrixTool(rig, 0);
      // (e) repos : 60 rafraîchissements sans bloc audio, file traitée avant
      t->host().hostClearSelection();
      rig.m->refreshNow();
      flushQueue();
      const int r0 = t->rebuilds();
      for (int k = 0; k < 60; ++k) {
        rig.m->refreshNow();
        pump(2);
      }
      const int restR = t->rebuilds() - r0;
      if (restR != 0) bad.add("(e) reconstruction au repos");
      // (f) valeurs du peintre = données de la scène
      bool same = true;
      for (const auto& n : t->neuralView().scene().nodes) {
        const auto lk = net::nodeLook(n);
        const bool srcLike = n.shape == net::Node::Shape::Source || n.shape == net::Node::Shape::Family;
        const float wantBar = srcLike && n.activity ? *n.activity : -1.0f;
        const float wantRing = n.shape == net::Node::Shape::Destination && n.ring ? *n.ring : -1.0f;
        same = same && lk.bar == wantBar && lk.halo == wantBar && lk.ring == wantRing;
      }
      if (!same) bad.add("(f) peintre");
      tk::result("FD-ACT", bad.isEmpty(),
                 "(a) sans donnee publiee : %d noeud actif ; (b) %d lectures de sources, %d ecarts, LFO1 %d valeurs distinctes ; (c) profondeurs changees : activites %s ; (d) anneaux : %d "
                 "destinations, %d montres, %d ecarts ; familles repliees %d, %d ecarts ; (e) repos : %d reconstruction ; (f) %s%s%s",
                 a0, srcRead, srcBad, static_cast<int>(lfoVals.size()), sameAct ? "identiques" : "DIFFERENTES", ringRead, ringShown, ringBad, fams, famBad, restR, same ? "identiques" : "ECART",
                 bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
    }
  }

  // ================================================================ FD-STATES-FM (S0)
  {
    Rig rig;
    rig.size(1440, 900, true);
    auto* t = rig.openFm(0);
    juce::StringArray bad;
    std::map<std::string, Look> looks;
    float gainSeen = -1.0f;
    juce::String fadeText;
    if (t == nullptr) {
      bad.add("outil FM introuvable");
    } else {
      auto& view = t->neural();
      auto lookOf = [&](int slot) {
        const int li = linkIndex(view.scene(), slot);
        return li < 0 ? net::LinkLook{} : net::linkLook(view.scene().links[static_cast<size_t>(li)]);
      };
      t->availableKey().setToggleState(true, juce::dontSendNotification);
      t->availableKey().onClick();
      const int g = slotOf(kNodeOP3, kNodeOP1);
      const auto kFree = lookOf(g);
      looks["libre"] = lookKey(kFree);
      if (!(kFree.dotted && kFree.chevron && (t->plainWords() ? t->statusToken(g) == "free" : t->statusToken(g).startsWith("OFF")))) bad.add("libre");  // O-3
      t->addRoute(g);
      rig.blocks(40);
      rig.m->refreshNow();
      auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(routeSlotInfo(g).depthParam)]);
      auto setDepth = [&](float v) {
        if (hp != nullptr) hp->setValueNotifyingHost(hp->convertTo0to1(v));
        rig.m->refreshNow();
      };
      setDepth(0.0f);
      const auto kZero = lookOf(g);
      looks["active a 0"] = lookKey(kZero);
      if (!(!kZero.dotted && !kZero.longDash && kZero.width <= 1.0f && std::fabs(kZero.alpha - 0.30f) < 0.02f && t->statusToken(g) == (t->plainWords() ? u8("on \xc2\xb7 depth 0") : u8("ON \xc2\xb7 0")))) bad.add("active a 0");
      setDepth(2.0f);
      const auto kPos = lookOf(g);
      looks["positive"] = lookKey(kPos);
      if (!(!kPos.dotted && !kPos.longDash && !kPos.hollowArrow && kPos.width > 1.0f && t->statusToken(g) == (t->plainWords() ? "on" : "ON"))) bad.add("positive");
      int dslot = -1;
      for (int s : t->slots())
        if (dslot < 0 && !t->present(s) && t->delayed(s)) dslot = s;
      if (dslot < 0) {
        bad.add("aucun emplacement retarde");
      } else {
        t->addRoute(dslot);
        rig.blocks(40);
        rig.m->refreshNow();
        const auto kDel = lookOf(dslot);
        looks["retard"] = lookKey(kDel);
        if (!(kDel.badgeD && t->classToken(dslot) == (t->plainWords() ? u8("loop \xe2\x86\xba") : juce::String("D (T2)")))) bad.add("retard");
      }
      int fslot = -1;
      for (int s : t->slots())
        if (fslot < 0 && !t->present(s) && s != dslot) fslot = s;
      net::LinkLook kFade;
      float fadeBase = 0.92f;
      if (fslot >= 0) {
        t->addRoute(fslot);
        for (int k = 0; k < 8 && !(gainSeen > 0.0f && gainSeen < 0.999f); ++k) {
          rig.blocks(1, false, 32);  // fondu de 128 échantillons hôte : blocs de 32 pour l'observer en cours
          rig.m->refreshNow();
          if (t->data().gain) gainSeen = (*t->data().gain)[static_cast<size_t>(fslot)];
        }
        kFade = lookOf(fslot);
        fadeText = t->statusToken(fslot);
        if (const int li = linkIndex(view.scene(), fslot); li >= 0) fadeBase = view.scene().links[static_cast<size_t>(li)].amount <= 0.0f ? 0.30f : 0.92f;
        looks["transition"] = lookKey(kFade);
      }
      if (!(gainSeen > 0.0f && gainSeen < 0.999f && fadeText == (t->plainWords() ? "fading" : "FADE") && std::fabs(kFade.alpha - fadeBase * gainSeen) < 0.03f)) bad.add("transition");
      std::set<Look> distinct;
      for (const auto& [k, v] : looks) distinct.insert(v);
      if (distinct.size() != looks.size() || looks.size() != 5) bad.add("styles non distincts");
      t->availableKey().setToggleState(false, juce::dontSendNotification);
      t->availableKey().onClick();
    }
    tk::result("FD-STATES-FM", bad.isEmpty(), "5 etats relus par la regle du peintre (libre, active a 0, positive, retard D (T2), transition : fondu %.2f, statut \"%s\") ; styles distincts %d ; "
               "sans objet : negative (0 a 8 rad), inexistante (16 emplacements autorises)%s%s",
               gainSeen, fadeText.toRawUTF8(), static_cast<int>(looks.size()), bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }

  // ================================================================ FD-STATES-MOD (patch d'essai)
  {
    Rig rig;
    rig.size(1440, 900, true);
    juce::StringArray bad;
    std::map<std::string, Look> looks;
    const auto md = modulatableDests();
    juce::String reasonCard, reasonRow;
    if (md.size() < 4) {
      bad.add("destinations modulables insuffisantes");
    } else {
      const auto idPos = addLink(rig, ModSource::Lfo1, md[0], 0.6f, ModPolarity::Centered, false);
      const auto idNeg = addLink(rig, ModSource::Lfo2, md[1], -0.6f, ModPolarity::Free, true);
      const auto idZero = addLink(rig, ModSource::EnvAux1, md[2], 0.0f, ModPolarity::Centered, false);
      const auto idOff = addLink(rig, ModSource::ModWheel, md[3], 0.5f, ModPolarity::Centered, false, false);
      auto* t = matrixTool(rig, 0);
      if (t == nullptr || idPos == 0 || idNeg == 0 || idZero == 0 || idOff == 0) {
        bad.add("patch d'essai ou outil introuvable");
      } else {
        rig.m->refreshNow();
        auto& view = t->neuralView();
        auto linkOf = [&](std::uint32_t id) -> const net::Link* {
          const int li = linkIndexById(view.scene(), id);
          return li < 0 ? nullptr : &view.scene().links[static_cast<size_t>(li)];
        };
        auto check = [&](const char* name, std::uint32_t id, const std::function<bool(const net::Link&, const net::LinkLook&)>& ok) {
          const auto* l = linkOf(id);
          if (l == nullptr) {
            bad.add(juce::String(name) + " absent");
            return;
          }
          const auto k = net::linkLook(*l);
          looks[name] = lookKey(k);
          if (!ok(*l, k)) bad.add(name);
        };
        check("positive", idPos, [&](const net::Link&, const net::LinkLook& k) {
          auto* d = t->rowDepth(idPos);
          return !k.dotted && !k.longDash && !k.hollowArrow && k.width > 1.0f && k.origin == 1 && !k.inv && d != nullptr && d->getValue() > 0.0;
        });
        check("negative Free INV", idNeg, [&](const net::Link&, const net::LinkLook& k) {
          auto* d = t->rowDepth(idNeg);
          const juce::String txt = d != nullptr ? d->getTextFromValue(d->getValue()) : juce::String();
          return k.longDash && k.hollowArrow && k.origin == 2 && k.inv && (txt.contains("-") || txt.contains(u8("\xe2\x88\x92")));
        });
        check("active a 0", idZero, [&](const net::Link&, const net::LinkLook& k) { return !k.dotted && k.width <= 1.0f && std::fabs(k.alpha - 0.30f) < 0.02f && k.origin == 1; });
        const juce::String reason = engineText(modInactiveText(ModInactive::Disabled));
        reasonRow = t->rowStatus(idOff);
        t->selectLink(idOff, false);
        rig.m->refreshNow();
        reasonCard = t->cardRow("STATUS");
        check("inactive", idOff, [&](const net::Link& l, const net::LinkLook& k) { return l.inactive && k.dotted && !k.chevron && reasonRow.contains(reason) && reasonCard.contains(reason); });
        t->host().hostClearSelection();
        if (shots) shot(rig, "f03d-mod-states-1440x900.png");
      }
      std::set<Look> distinct;
      for (const auto& [k, v] : looks) distinct.insert(v);
      if (distinct.size() != looks.size() || looks.size() != 4) bad.add("styles non distincts");
    }
    tk::result("FD-STATES-MOD", bad.isEmpty(), "positive (trait plein, losange plein), negative (tirets longs, pointe creuse, losange creux, INV, signe en TABLE), active a 0 (trait fin a 30 %%), inactive "
               "(pointille, raison \"%s\" en STATUS, \"%s\" dans la carte) ; styles distincts %d%s%s",
               reasonRow.toRawUTF8(), reasonCard.toRawUTF8(), static_cast<int>(looks.size()), bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }

  // ================================================================ FD-FILTER (FM et CROSS, S55p moins quelques routes)
  {
    Rig rig;
    rig.size(1440, 900, true);
    buildS55p(rig);
    rig.blocks(60, true);
    juce::StringArray bad, sizes;
    for (int nw = 0; nw < 2; ++nw) {
      const char* name = nw == 0 ? "FM" : "CROSS";
      NetworkTool* t = nw == 0 ? rig.openFm(0) : crossTool(rig, 0);
      if (t == nullptr) {
        bad.add(juce::String(name) + " introuvable");
        continue;
      }
      int freed = 0;
      for (int s : t->slots())
        if (freed < 4 && t->present(s) && s % 3 == 0) {
          t->removeRoute(s);
          ++freed;
        }
      rig.blocks(40);
      rig.m->refreshNow();
      const auto before = stateOf(*rig.p);
      const bool undoB = rig.p->canUndo(), dirtyB = rig.p->dirty();
      const auto labelB = rig.p->undoLabel();
      auto expected = [&](int f, const juce::String& text) {
        std::set<int> v;
        for (int s : t->slots()) {
          const bool p = t->present(s);
          bool ok = f == 0 || (f == 1 && p) || (f == 2 && !p) || (f == 3 && p && t->delayed(s));
          if (text.isNotEmpty() && !t->routeName(s).toLowerCase().contains(text)) ok = false;
          if (ok) v.insert(s);
        }
        return v;
      };
      auto compare = [&](const juce::String& what, const std::set<int>& e) {
        rig.m->showSubContext(2, nw, 0);
        rig.m->refreshNow();
        std::set<int> a, b;
        // liaisons individuelles, puis celles des faisceaux, dépliées au focus de chaque nœud (NN-13)
        auto collect = [&] {
          for (const auto& l : t->neural().scene().links)
            if (l.bundle == 1 && l.slot >= 0) a.insert(l.slot);
        };
        t->clearSelection();
        const int visible = t->neural().scene().visibleLinks;
        collect();
        std::vector<int> keys;
        for (const auto& n : t->neural().scene().nodes)
          if (n.key >= 0) keys.push_back(n.key);
        for (int k : keys) {
          t->focusNode(k);
          collect();
        }
        t->clearSelection();
        const int present = static_cast<int>(std::count_if(e.begin(), e.end(), [&](int x) { return t->present(x); }));
        if (visible != present) bad.add(juce::String(name) + " " + what + " (liaisons visibles)");
        rig.m->showSubContext(2, nw, 1);
        rig.m->refreshNow();
        for (auto* r : t->table().rows())
          if (r->isVisible()) b.insert(r->slot());
        rig.m->showSubContext(2, nw, 0);
        sizes.add(juce::String(name) + " " + what + " " + juce::String(static_cast<int>(e.size())));
        if (!(a == e && b == e)) bad.add(juce::String(name) + " " + what);
        if (e.empty() || e.size() == t->slots().size()) {
          if (what != "ALL") bad.add(juce::String(name) + " " + what + " (ensemble vide ou complet)");
        }
      };
      const char* fn[] = {"ALL", "ACTIVE", "INACTIVE", "D (T2)"};
      for (int f = 0; f < 4; ++f) {
        click(t->stateTabs(), t->stateTabs().tabBox(f).getCentre());
        compare(fn[f], expected(f, {}));
      }
      click(t->stateTabs(), t->stateTabs().tabBox(0).getCentre());
      if (!typeFilter(*t, t->filterField(), "op2")) bad.add(juce::String(name) + " saisie non traitee");
      compare("texte op2", expected(0, "op2"));
      if (!typeFilter(*t, t->filterField(), {})) bad.add(juce::String(name) + " saisie vide non traitee");
      rig.m->refreshNow();
      if (!(stateOf(*rig.p) == before && rig.p->canUndo() == undoB && rig.p->undoLabel() == labelB && rig.p->dirty() == dirtyB)) bad.add(juce::String(name) + " ecriture");
    }
    tk::result("FD-FILTER", bad.isEmpty(), "memes emplacements en NEURAL et en TABLE, conformes a la definition, aucune ecriture : %s%s%s", sizes.joinIntoString(", ").toRawUTF8(),
               bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }

  // ================================================================ FD-REACH-MOD (liens inactifs de la matrice)
  {
    Rig rig;
    rig.size(1440, 900, true);
    juce::StringArray bad;
    const auto md = modulatableDests();
    ParamId noAudio = ParamId::Count;
    for (auto d : md)
      if (noAudio == ParamId::Count && (paramSpec(d).rates & kRateAudio) == 0) noAudio = d;
    const auto idDis = md.empty() ? 0u : addLink(rig, ModSource::Lfo1, md.front(), 0.5f, ModPolarity::Centered, false, false);
    const auto idAud = noAudio == ParamId::Count ? 0u : addLink(rig, ModSource::Lfo2, noAudio, 0.5f, ModPolarity::Centered, false, true, ModRate::Audio);
    const auto st = modRouteStatus(rig.p->currentMod());
    auto* t = matrixTool(rig, 0);
    int reached = 0;
    juce::String reasons;
    if (t == nullptr || idDis == 0 || idAud == 0 || st.size() != 2 || st[0] != ModInactive::Disabled || st[1] != ModInactive::AudioRateUnsupported) {
      bad.add("patch d'essai (Disabled, AudioRateUnsupported) non construit");
    } else {
      rig.m->refreshNow();
      auto& view = t->neuralView();
      auto& host = t->host();
      const std::tuple<std::uint32_t, ModSource, ModInactive> links[] = {{idDis, ModSource::Lfo1, ModInactive::Disabled}, {idAud, ModSource::Lfo2, ModInactive::AudioRateUnsupported}};
      for (const auto& [id, src, why] : links) {
        const juce::String reason = engineText(modInactiveText(why));
        reasons << (reasons.isEmpty() ? "" : ", ") << reason;
        host.hostClearSelection();
        host.hostFocusNode(static_cast<int>(src));
        key(view, juce::KeyPress::tabKey);
        const bool kb = t->selectedLink() == id;
        rig.m->refreshNow();
        const bool card = t->cardRow("STATUS").contains(reason);
        rig.m->showSubContext(2, 2, 1);
        auto* d = t->rowDepth(id);
        const bool table = t->tableRow(id) != nullptr && d != nullptr && d->getWantsKeyboardFocus() && t->rowStatus(id).contains(reason);
        rig.m->showSubContext(2, 2, 0);
        if (kb && card && table) ++reached;
        else bad.add(reason + (kb ? "" : " clavier") + (card ? "" : " carte") + (table ? "" : " TABLE"));
      }
      // réactivation d'un lien Disabled par la bascule ON de sa rangée (transaction), puis Undo
      const auto before = stateOf(*rig.p);
      rig.m->showSubContext(2, 2, 1);
      auto* on = t->rowOn(idDis);
      if (on == nullptr) {
        bad.add("bascule ON introuvable");
      } else {
        toggleClick(*on);
        const auto st2 = modRouteStatus(rig.p->currentMod());
        const bool active = !st2.empty() && st2[0] == ModInactive::Active && rig.p->undoLabel() == "matrice : modification";
        rig.p->undo();
        rig.m->refreshNow();
        if (!active) bad.add("ON ne reactive pas (ou libelle Undo)");
        if (stateOf(*rig.p) != before) bad.add("Undo ne rend pas l'etat");
      }
      rig.m->showSubContext(2, 2, 0);
    }
    tk::result("FD-REACH-MOD", bad.isEmpty(), "liens inactifs (%s) atteints au clavier, raison dans la carte et dans STATUS, rangee et profondeur focalisables : %d / 2 ; ON reactive par transaction, Undo rend l'etat%s%s",
               reasons.toRawUTF8(), reached, bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }

  // ================================================================ FD-CREATE-MOD
  {
    juce::StringArray bad, tried;
    {
      Rig rig;
      rig.size(1440, 900, true);
      buildS64(rig);
      rig.blocks(60, true);
      auto* t = matrixTool(rig, 0);
      if (t == nullptr) {
        bad.add("outil MODULATION introuvable");
      } else {
        rig.m->refreshNow();
        const auto before = stateOf(*rig.p);
        const auto n0 = rig.p->currentMod().routes.size();
        auto& view = t->neuralView();
        auto& host = t->host();
        auto tryAt = [&](const juce::String& what, juce::Point<float> p) {
          doubleClick(view, p);
          if (auto* d = t->cardDepth()) d->hideTextBox(true);
          key(view, juce::KeyPress::returnKey);
          if (auto* d = t->cardDepth()) d->hideTextBox(true);
          rig.m->refreshNow();
          tried.add(what);
        };
        auto firstNode = [&](net::Node::Shape sh) -> const net::Node* {
          for (const auto& n : view.scene().nodes)
            if (n.shape == sh && !n.label.isEmpty()) return &n;
          return nullptr;
        };
        host.hostClearSelection();
        if (const auto* n = firstNode(net::Node::Shape::Source)) tryAt("source", n->box.getCentre());
        host.hostClearSelection();
        if (const auto* n = firstNode(net::Node::Shape::Domain)) tryAt("domaine", n->box.getCentre());
        host.hostClearSelection();
        for (size_t k = 0; k < view.scene().links.size(); ++k)
          if (view.scene().links[k].bundle > 1) {
            tryAt("faisceau", net::linkPoint(view.scene(), static_cast<int>(k), 0.5f));
            break;
          }
        host.hostClearSelection();
        host.hostFocusNode(lfo1);
        if (const auto* n = firstNode(net::Node::Shape::Destination)) tryAt("destination", n->box.getCentre());
        host.hostFocusNode(lfo1);
        for (size_t k = 0; k < view.scene().links.size(); ++k)
          if (view.scene().links[k].bundle == 1 && view.scene().links[k].id != 0) {
            tryAt("lien", net::linkPoint(view.scene(), static_cast<int>(k), 0.5f));
            break;
          }
        host.hostClearSelection();
        tryAt("vide", view.scene().area.getBottomRight() - juce::Point<float>(4.0f, 4.0f));
        rig.size(960, 640, true);
        t = matrixTool(rig, 0);
        rig.m->refreshNow();
        t->host().hostClearSelection();
        for (const auto& n : t->neuralView().scene().nodes)
          if (n.shape == net::Node::Shape::Family) {
            doubleClick(t->neuralView(), n.box.getCentre());
            if (auto* d = t->cardDepth()) d->hideTextBox(true);
            key(t->neuralView(), juce::KeyPress::returnKey);
            if (auto* d = t->cardDepth()) d->hideTextBox(true);
            tried.add("famille");
            break;
          }
        t->host().hostClearSelection();
        rig.m->refreshNow();
        if (!(rig.p->currentMod().routes.size() == n0 && stateOf(*rig.p) == before)) bad.add("la vue NEURAL a ecrit");
        if (tried.size() != 7) bad.add("sortes essayees incompletes");
      }
    }
    int items = 0, nonMod = 0;
    const int wantItems = static_cast<int>(modulatableDests().size());
    {
      Rig rig;
      rig.size(1440, 900, true);
      auto* t = matrixTool(rig, 1);
      if (t == nullptr) {
        bad.add("TABLE introuvable");
      } else {
        auto& dst = t->addDestSelector();
        items = dst.getNumItems();
        for (int k = 0; k < items; ++k) nonMod += paramModulatable(static_cast<ParamId>(dst.getItemId(k) - 1)) ? 0 : 1;
        if (items != wantItems || nonMod != 0) bad.add("selecteur : destinations");
        const auto before = stateOf(*rig.p);
        const auto n0 = rig.p->currentMod().routes.size();
        t->addSourceSelector().setSelectedId(lfo1, juce::dontSendNotification);
        dst.setSelectedItemIndex(0, juce::dontSendNotification);
        if (t->addKey().onClick) t->addKey().onClick();
        const bool added = rig.p->currentMod().routes.size() == n0 + 1 && rig.p->undoLabel() == "matrice : ajout";
        rig.p->undo();
        rig.m->refreshNow();
        if (!added) bad.add("ajout par le selecteur");
        if (stateOf(*rig.p) != before) bad.add("Undo de l'ajout");
      }
    }
    tk::result("FD-CREATE-MOD", bad.isEmpty(), "NEURAL : double-clic et Entree sur %s : aucun lien cree, etat inchange ; selecteur d'ajout : %d destinations (modulables %d, autres %d), ajout et Undo par la "
               "transaction de la matrice ; FM et CROSS : FA-GHOST et FB-GHOST%s%s",
               tried.joinIntoString(", ").toRawUTF8(), items, wantItems, nonMod, bad.isEmpty() ? "" : " ; ecarts : ", bad.joinIntoString(", ").toRawUTF8());
  }
}
