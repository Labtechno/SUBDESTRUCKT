// SUBDESTRUCKT — ARCH-UI-04-R2-F : réseaux NEURAL / TABLE (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/F-NEURAL-NETWORK/README.md.
//  ROB-ASYNC  F-00 (PERF-ROB, réserve de B2-07) : les rappels différés de l'éditeur sont exercés en faisant réellement
//             tourner la file de messages de JUCE (témoin posté, file traitée jusqu'à lui), avec contrôles positifs,
//             destruction de l'éditeur avant traitement et concurrence avec une restauration d'état sur un autre thread.
//  NET-INV    F-01 : état des lieux mesuré des trois réseaux (FM NETWORK, CROSS NETWORK, MODULATION) avant les vues
//             NEURAL / TABLE : emplacements, graphe actuel, coûts de rendu, matrice à 64 liens, filtre, clavier,
//             captures. Critère de complétude du relevé ; aucun seuil sur les valeurs (constats).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "core/ModMatrix.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/Views.h"

#if !JUCE_MAC
// Traitement d'un message de la file système, défini par JUCE (juce_Messaging_linux.cpp, juce_Messaging_windows.cpp) et
// déclaré seulement dans juce_MessageManager.cpp : même signature, liaison externe.
namespace juce::detail {
bool dispatchNextMessageOnSystemQueue(bool returnIfNoPendingMessages);
}  // namespace juce::detail
#endif

using namespace sbd;
using namespace sbd::ui;

namespace {

// Un pas de traitement de la file (plateforme) : quelques messages au plus, puis rend la main.
void pumpStep() {
#if JUCE_MAC
  CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.002, true);
#else
  if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
}

// Traite la file jusqu'au passage d'un témoin posté maintenant (ordre d'arrivée : tout message posté avant lui est
// traité), puis continue extraMs (minuteries : fermeture des menus orphelins, mises à jour différées). Renvoie faux si le
// témoin ne passe pas dans le délai : la pompe est alors inopérante et le test ne prouve rien.
bool pumpUntilSentinel(int timeoutMs, int extraMs = 0) {
  auto flag = std::make_shared<std::atomic<bool>>(false);
  juce::MessageManager::callAsync([flag] { flag->store(true); });
  const auto t0 = juce::Time::getMillisecondCounter();
  while (!flag->load() && juce::Time::getMillisecondCounter() - t0 < static_cast<juce::uint32>(timeoutMs)) pumpStep();
  const bool ok = flag->load();
  const auto t1 = juce::Time::getMillisecondCounter();
  while (juce::Time::getMillisecondCounter() - t1 < static_cast<juce::uint32>(extraMs)) pumpStep();
  return ok;
}

void walkF(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walkF(*ch, f);
}

juce::MemoryBlock stateOf(SubdestrucktProcessor& p) {
  juce::MemoryBlock b;
  p.getStateInformation(b);
  return b;
}

// Éditeur réel posé sur le bureau ; destructible à la demande (chemin hôte : editorBeingDeleted puis destruction).
struct AsyncRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  AsyncRig() {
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
  ~AsyncRig() {
    close();
    host->removeFromDesktop();
  }
  void configure(int w, int h, bool inspector) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->setInspectorOpen(inspector);
    m->refreshLayout();
    for (int i = 0; i < 3; ++i) m->refreshNow();
  }
};

template <typename T>
T* firstShowing(juce::Component& root, const std::function<bool(T&)>& pred = {}) {
  T* out = nullptr;
  walkF(root, [&](juce::Component& c) {
    if (out != nullptr || !c.isShowing()) return;
    if (auto* t = dynamic_cast<T*>(&c); t != nullptr && (!pred || pred(*t))) out = t;
  });
  return out;
}

juce::TextEditor* entryOf(juce::Component& c) {
  for (auto* ch : c.getChildren())
    if (auto* t = dynamic_cast<juce::TextEditor*>(ch)) return t;
  return nullptr;
}

void rightClick(juce::Component& c, juce::Point<float> pos) {
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto now = juce::Time::getCurrentTime();
  juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::rightButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, pos, now, 1, false);
  c.mouseDown(e);
}
void leftClick(juce::Component& c, juce::Point<float> pos) {
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto now = juce::Time::getCurrentTime();
  juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, pos, now, 1, false);
  c.mouseDown(e);
}

}  // namespace

void testR2FAsync() {
  int bad = 0, checks = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    ++checks;
    if (!ok) {
      ++bad;
      tk::info("ROB-ASYNC : %s", what.c_str());
      if (detail.size() < 500) detail += (detail.empty() ? "" : " ; ") + what;
    }
  };
  // (a) pompe
  const bool pumpOk = pumpUntilSentinel(2000);
  chk(pumpOk, "(a) pompe inoperante : temoin non traite en 2 s");
  int positive = 0, destroyed = 0, menusOpened = 0;

  // ---- (b1) et (c1) : écouteur d'état du processeur -> callAsync -> refreshState (liste PRESETS / STATE)
  {
    AsyncRig rig;
    if (rig.m == nullptr) chk(false, "editeur indisponible");
    else {
      rig.m->showSubTab(2, 5);
      rig.m->refreshNow();
      pumpUntilSentinel(2000);
      const int before = static_cast<int>(rig.p->presets().size());
      juce::ComboBox* list = firstShowing<juce::ComboBox>(*rig.m->currentView(), [&](juce::ComboBox& cb) { return cb.getNumItems() == before; });
      const std::string name = "ROB-ASYNC " + juce::String(juce::Random::getSystemRandom().nextInt(1000000)).toStdString();
      const bool saved = rig.p->savePreset(name, {});
      chk(list != nullptr && saved, "(b1) liste des presets ou sauvegarde indisponible");
      if (list != nullptr && saved) {
        const int unchanged = list->getNumItems();
        pumpUntilSentinel(2000);
        const int after = list->getNumItems();
        chk(unchanged == before && after == before + 1,
            "(b1) liste des presets : " + std::to_string(before) + " avant, " + std::to_string(unchanged) + " avant traitement, " + std::to_string(after) + " apres (attendu +1 apres seulement)");
        ++positive;
      }
      // (c1) : notification postée, éditeur détruit avant traitement
      const std::string name2 = name + " b";
      rig.p->savePreset(name2, {});
      const auto snap = stateOf(*rig.p);
      rig.close();
      chk(pumpUntilSentinel(2000, 300), "(c1) pompe apres destruction");
      chk(stateOf(*rig.p) == snap, "(c1) etat du processeur modifie apres destruction");
      ++destroyed;
      for (const auto& pi : rig.p->presets())
        if (juce::String(pi.name).startsWith("ROB-ASYNC") && !pi.path.empty()) juce::File(juce::String(pi.path)).deleteFile();
    }
  }

  // ---- (b2, b3) et (c2, c3) : fin de saisie numérique d'un NEXUS (ContinuousControl) et d'un VALUE FIELD
  auto entryCase = [&](const char* tag, const std::function<juce::Component*(AsyncRig&)>& find) {
    {  // contrôle positif
      AsyncRig rig;
      juce::Component* c = rig.m != nullptr ? find(rig) : nullptr;
      chk(c != nullptr, std::string("(b) ") + tag + " introuvable");
      if (c == nullptr) return;
      c->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      auto* te = entryOf(*c);
      chk(te != nullptr && te->onReturnKey != nullptr, std::string("(b) ") + tag + " : champ de saisie non ouvert");
      if (te == nullptr || te->onReturnKey == nullptr) return;
      te->onReturnKey();
      const bool stillThere = entryOf(*c) != nullptr;
      pumpUntilSentinel(2000);
      const bool gone = entryOf(*c) == nullptr;
      chk(stillThere && gone, std::string("(b) ") + tag + " : champ " + (stillThere ? "present" : "ABSENT") + " avant traitement, " + (gone ? "retire" : "ENCORE PRESENT") + " apres");
      ++positive;
    }
    {  // destruction avant traitement
      AsyncRig rig;
      juce::Component* c = rig.m != nullptr ? find(rig) : nullptr;
      if (c == nullptr) return;
      c->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      auto* te = entryOf(*c);
      if (te == nullptr || te->onReturnKey == nullptr) return;
      te->onReturnKey();
      const auto snap = stateOf(*rig.p);
      rig.close();
      chk(pumpUntilSentinel(2000, 300), std::string("(c) ") + tag + " : pompe apres destruction");
      chk(stateOf(*rig.p) == snap, std::string("(c) ") + tag + " : etat du processeur modifie apres destruction");
      ++destroyed;
    }
    {  // destruction pendant la saisie (champ ouvert, focus dans le champ) : la perte de focus à la destruction
      AsyncRig rig;
      juce::Component* c = rig.m != nullptr ? find(rig) : nullptr;
      if (c == nullptr) return;
      c->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      if (entryOf(*c) == nullptr) return;
      const auto snap = stateOf(*rig.p);
      rig.close();
      chk(pumpUntilSentinel(2000, 300), std::string("(c) ") + tag + " : pompe apres destruction, saisie ouverte");
      chk(stateOf(*rig.p) == snap, std::string("(c) ") + tag + " : etat modifie par une saisie ouverte a la destruction");
      ++destroyed;
    }
  };
  entryCase("NEXUS", [](AsyncRig& rig) -> juce::Component* {
    rig.m->showSubTab(0, 0);
    rig.m->refreshNow();
    return firstShowing<ContinuousControl>(*rig.m->currentView());
  });
  entryCase("VALUE FIELD", [](AsyncRig& rig) -> juce::Component* {
    rig.m->showSubTab(0, 0);
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1280, 700}, {1180, 760}}) {
      rig.configure(sz.x, sz.y, true);
      if (auto* v = firstShowing<ValueField>(*rig.m->currentView())) return v;
      rig.configure(sz.x, sz.y, false);
      if (auto* v = firstShowing<ValueField>(*rig.m->currentView())) return v;
    }
    return nullptr;
  });

  // ---- (b4) et (c4) : quatre menus différés
  struct MenuCase {
    const char* tag;
    std::function<juce::Component*(AsyncRig&)> open;  // ouvre le menu ; renvoie le composant ciblé (nullptr : introuvable)
  };
  const std::vector<MenuCase> menus = {
      {"menu NEXUS",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubTab(0, 0);
         rig.m->refreshNow();
         auto* c = firstShowing<ContinuousControl>(*rig.m->currentView());
         if (c != nullptr) rightClick(*c, c->getLocalBounds().getCentre().toFloat());
         return c;
       }},
      {"liste SYNAPTIC TRACK",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubTab(1, 0);
         rig.m->refreshNow();
         auto* c = firstShowing<SynapticTrack>(*rig.m->currentView());
         if (c != nullptr) c->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
         return c;
       }},
      {"liste du moniteur",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubTab(0, 0);
         for (const juce::Point<int> sz : {juce::Point<int>{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}})
           for (bool insp : {true, false}) {
             rig.configure(sz.x, sz.y, insp);
             if (auto* c = firstShowing<ModeSelector>(*rig.m->currentView(), [](ModeSelector& s) { return s.listMode(); })) {
               leftClick(*c, c->getLocalBounds().getCentre().toFloat());
               return c;
             }
           }
         return nullptr;
       }},
      {"menu de l'editeur de courbe",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubTab(2, 2);
         ModRoute r;
         r.source = ModSource::Lfo1;
         r.dest = ParamId::WtX;
         r.depth = 0.25f;
         rig.p->modAdd(r);
         for (int i = 0; i < 4; ++i) rig.m->refreshNow();
         auto* curve = firstShowing<juce::Button>(*rig.m->currentView(), [](juce::Button& b) { return b.getButtonText().equalsIgnoreCase("CURVE"); });
         if (curve == nullptr || !curve->onClick) return nullptr;
         curve->onClick();
         rig.m->refreshNow();
         auto* pe = firstShowing<PointCurveEditor>(*rig.m->currentView());
         if (pe != nullptr) rightClick(*pe, pe->getLocalBounds().getCentre().toFloat());
         return pe;
       }},
  };
  for (const auto& mc : menus) {
    {  // contrôle positif : le menu s'ouvre ; fermé sans choix, la file traitée ne laisse ni menu ni écriture
      AsyncRig rig;
      if (rig.m == nullptr) continue;
      juce::PopupMenu::dismissAllActiveMenus();
      pumpUntilSentinel(2000, 50);
      const auto snapBefore = stateOf(*rig.p);
      juce::Component* target = mc.open(rig);
      chk(target != nullptr, std::string("(b) ") + mc.tag + " : composant introuvable");
      if (target == nullptr) continue;
      const auto snap = stateOf(*rig.p);
      const bool opened = juce::PopupMenu::dismissAllActiveMenus();
      chk(opened, std::string("(b) ") + mc.tag + " : menu non ouvert");
      menusOpened += opened ? 1 : 0;
      chk(pumpUntilSentinel(2000, 100), std::string("(b) ") + mc.tag + " : pompe");
      chk(!juce::PopupMenu::dismissAllActiveMenus(), std::string("(b) ") + mc.tag + " : menu encore ouvert apres traitement");
      chk(stateOf(*rig.p) == snap, std::string("(b) ") + mc.tag + " : etat modifie par un menu ferme sans choix");
      juce::ignoreUnused(snapBefore);
      ++positive;
    }
    {  // destruction de l'éditeur, menu ouvert
      AsyncRig rig;
      if (rig.m == nullptr) continue;
      juce::Component* target = mc.open(rig);
      if (target == nullptr) continue;
      const auto snap = stateOf(*rig.p);
      rig.close();
      chk(pumpUntilSentinel(2000, 400), std::string("(c) ") + mc.tag + " : pompe apres destruction");
      const bool leftover = juce::PopupMenu::dismissAllActiveMenus();
      chk(!leftover, std::string("(c) ") + mc.tag + " : menu encore ouvert 400 ms apres la destruction de sa cible");
      if (leftover) pumpUntilSentinel(2000, 50);
      chk(stateOf(*rig.p) == snap, std::string("(c) ") + mc.tag + " : etat du processeur modifie apres destruction");
      ++destroyed;
    }
  }

  // ---- (d) concurrence : restauration d'état par le chemin hôte sur un autre thread, éditeur créé et détruit
  int cycles = 0;
  bool workerDone = false;
  {
    auto p = std::make_unique<SubdestrucktProcessor>();
    p->prepareToPlay(48000.0, 256);
    juce::MemoryBlock blob;
    {
      SubdestrucktProcessor a;
      a.prepareToPlay(48000.0, 256);
      a.parameters().param(idx(ParamId::WtX))->setValueNotifyingHost(0.7f);
      a.getStateInformation(blob);
    }
    std::atomic<bool> stop{false};
    std::atomic<int> restores{0};
    std::thread worker([&] {
      while (!stop.load()) {
        p->setStateInformation(blob.getData(), static_cast<int>(blob.getSize()));
        restores.fetch_add(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
      }
    });
    juce::Component host;
    host.setBounds(40, 40, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    for (int i = 0; i < 30; ++i) {
      std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
      if (auto* m = dynamic_cast<MainEditor*>(ed.get())) {
        m->setBounds(0, 0, 1440, 900);
        host.addAndMakeVisible(*m);
        m->showSubTab(i % 3, 0);
        m->refreshNow();
      }
      pumpUntilSentinel(2000, 30);
      p->editorBeingDeleted(ed.get());
      ed.reset();
      pumpUntilSentinel(2000, 10);
      ++cycles;
    }
    stop.store(true);
    worker.join();
    workerDone = true;
    host.removeFromDesktop();
    chk(cycles == 30 && restores.load() > 0, "(d) " + std::to_string(cycles) + " cycles, " + std::to_string(restores.load()) + " restaurations");
    pumpUntilSentinel(2000, 50);
  }
  chk(workerDone, "(d) second thread non termine");

  tk::result("ROB-ASYNC", bad == 0 && pumpOk,
             "file de messages reellement traitee (temoin) : %s ; controles positifs %d (liste des presets mise a jour par le rappel seulement apres traitement ; champ de saisie NEXUS et VALUE FIELD "
             "retire apres traitement ; %d menus ouverts puis fermes sans ecriture) ; destructions avant traitement %d (etat du processeur inchange, aucun menu restant) ; concurrence : %d cycles "
             "editeur pendant des restaurations d'etat sur un autre thread ; %d verifications, ecarts %d%s%s",
             pumpOk ? "oui" : "NON", positive, menusOpened, destroyed, cycles, checks, bad, bad > 0 ? " : " : "", detail.c_str());
}

// ============================================================================ F-01 : état des lieux des réseaux (NET-INV)
namespace {

struct Stat {
  double med = 0.0, max = 0.0;
  int n = 0;
};

Stat statOf(std::vector<double> v) {
  Stat s;
  s.n = static_cast<int>(v.size());
  if (v.empty()) return s;
  std::sort(v.begin(), v.end());
  s.med = v[v.size() / 2];
  s.max = v.back();
  return s;
}

double msSince(juce::int64 t0) { return juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - t0) * 1000.0; }

// Dessin complet d'un composant et de ses enfants dans une image (rendu natif de la plateforme), à l'échelle donnée.
Stat timePaint(juce::Component& c, float scale, int n) {
  std::vector<double> v;
  const int w = std::max(1, juce::roundToInt(static_cast<float>(c.getWidth()) * scale));
  const int h = std::max(1, juce::roundToInt(static_cast<float>(c.getHeight()) * scale));
  juce::Image img(juce::Image::ARGB, w, h, true);
  for (int i = 0; i < n; ++i) {
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(scale));
    const auto t0 = juce::Time::getHighResolutionTicks();
    c.paintEntireComponent(g, true);
    v.push_back(msSince(t0));
  }
  return statOf(v);
}

void savePngF(const juce::File& f, const juce::Image& img) {
  juce::FileOutputStream os(f);
  if (!os.openedOk()) return;
  os.setPosition(0);
  os.truncate();
  juce::PNGImageFormat().writeImageToStream(img, os);
}

// M2 : faits du graphe actuel d'après les règles de dessin de NetworkView::paint (Monitors.cpp), sans analyse d'image.
// Positions : WT à gauche et BUS à droite à mi-hauteur, OP1..OP4 alignés en colonne au centre (k/3 de la hauteur).
// Une route dont l'origine est son propre nœud d'arrivée est une boucle (ellipse) ; sinon une courbe de l'origine au
// NŒUD d'arrivée (les 7 ports de WT sont confondus avec WT), point de contrôle au milieu décalé verticalement de 14 px,
// vers le haut si l'origine précède l'arrivée dans l'ordre des nœuds, vers le bas sinon ; libellé au point de contrôle.
struct GraphFacts {
  int drawn = 0, loops = 0, paths = 0, onSharedPath = 0, labels = 0, labelsSamePos = 0, fmThroughOp = 0, fmOnColumnShared = 0;
};

GraphFacts graphFacts(const std::vector<Route>& routes) {
  GraphFacts f;
  // coordonnées doublées exactes : x (WT 0, OP 2, BUS 4), y en sixièmes de hauteur (OPk 2(k-1), WT et BUS 3)
  auto px = [](int n) { return n == kNodeWT ? 0 : (n == kNodeBUS ? 4 : 2); };
  auto py = [](int n) { return (n == kNodeWT || n == kNodeBUS) ? 3 : 2 * (n - 1); };
  std::map<std::pair<int, int>, int> pathCount;
  std::map<std::tuple<int, int, int>, int> labelCount;
  std::vector<std::pair<int, int>> column;  // intervalles verticaux des liaisons FM sur la colonne des opérateurs
  for (const auto& r : routes) {
    ++f.drawn;
    const int to = portNode(r.dst);
    if (r.src == to) {
      ++f.loops;
      continue;
    }
    ++pathCount[{r.src, to}];
    ++labelCount[{px(r.src) + px(to), py(r.src) + py(to), r.src < to ? -1 : 1}];
    ++f.labels;
    if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && to >= kNodeOP1 && to <= kNodeOP4) {
      if (std::abs(r.src - to) >= 2) ++f.fmThroughOp;
      column.emplace_back(std::min(r.src, to), std::max(r.src, to));
    }
  }
  f.paths = static_cast<int>(pathCount.size()) + f.loops;
  for (const auto& [k, n] : pathCount)
    if (n > 1) f.onSharedPath += n;
  for (const auto& [k, n] : labelCount)
    if (n > 1) f.labelsSamePos += n;
  for (size_t i = 0; i < column.size(); ++i) {
    bool shared = false;
    for (size_t j = 0; j < column.size() && !shared; ++j)
      if (i != j && std::min(column[i].second, column[j].second) > std::max(column[i].first, column[j].first)) shared = true;
    if (shared) ++f.fmOnColumnShared;
  }
  return f;
}

}  // namespace

void testR2FInventory() {
  AsyncRig rig;
  if (rig.m == nullptr) {
    tk::result("NET-INV", false, "editeur indisponible");
    return;
  }
  int bad = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    if (ok) return;
    ++bad;
    tk::info("NET-INV : %s", what.c_str());
    if (detail.size() < 400) detail += (detail.empty() ? "" : " ; ") + what;
  };
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  std::string csv = "mesure,etat,grandeur,valeur\n";
  auto put = [&](const std::string& m, const std::string& st, const std::string& k, const std::string& v) { csv += m + "," + st + "," + k + "," + v + "\n"; };
  auto num = [](double v) { return juce::String(v, 3).toStdString(); };
  auto putStat = [&](const std::string& m, const std::string& st, const std::string& k, const Stat& s) {
    put(m, st, k + "_mediane_ms", num(s.med));
    put(m, st, k + "_max_ms", num(s.max));
    put(m, st, k + "_n", std::to_string(s.n));
  };
  int captures = 0, capturesWanted = 0;
  auto shot = [&](const juce::String& name, const juce::Image& img) {
    ++capturesWanted;
    if (outDir == juce::File() || !img.isValid()) return;
    savePngF(outDir.getChildFile(name), img);
    if (outDir.getChildFile(name).existsAsFile()) ++captures;
  };
  put("plateforme", "-", "systeme", juce::SystemStats::getOperatingSystemName().replaceCharacter(',', ' ').toStdString());
  auto settle = [&] {
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    pumpUntilSentinel(2000);
    for (int i = 0; i < 2; ++i) rig.m->refreshNow();
  };
  auto openTool = [&](int tool) -> juce::Component* {
    rig.m->showSubTab(2, tool);
    rig.m->refreshLayout();
    settle();
    return rig.m->currentView();
  };
  rig.configure(1440, 900, false);
  settle();

  // ---- S0
  const auto routes0 = rig.p->currentRoutes();
  const auto mod0 = rig.p->currentMod();
  put("S0", "S0", "routes", std::to_string(routes0.size()));
  put("S0", "S0", "liens", std::to_string(mod0.routes.size()));

  // ---- M1 : cellules de route des outils FM NETWORK (0) et CROSS NETWORK (1)
  struct Cell {
    int slot;
    juce::Component* depth;
    juce::Component* button;
  };
  auto cellsIn = [&](juce::Component& view) {
    std::vector<Cell> out;
    walkF(view, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      auto* b = dynamic_cast<BoundControl*>(&c);
      if (b == nullptr) return;
      int slot = -1;
      for (int s = 0; s < kMaxRoutes && slot < 0; ++s)
        if (routeSlotInfo(s).depthParam == b->boundId()) slot = s;
      if (slot < 0) return;
      juce::Component* btn = nullptr;
      if (auto* parent = c.getParentComponent())
        for (auto* sib : parent->getChildren())
          if (dynamic_cast<ActionCell*>(sib) != nullptr) btn = sib;
      out.push_back({slot, &c, btn});
    });
    return out;
  };
  struct CellCount {
    int cells = 0, slots = 0, dup = 0, wrongKind = 0, buttons = 0, fwd = 0, rev = 0;
  };
  auto countCells = [&](const std::vector<Cell>& cells, bool internal) {
    CellCount k;
    std::map<int, int> seen;
    for (const auto& c : cells) {
      ++k.cells;
      ++seen[c.slot];
      const auto kind = routeSlotInfo(c.slot).kind;
      if ((kind == RouteKind::Internal) != internal) ++k.wrongKind;
      if (kind == RouteKind::CrossForward) ++k.fwd;
      if (kind == RouteKind::CrossReverse) ++k.rev;
      if (c.button != nullptr) ++k.buttons;
    }
    k.slots = static_cast<int>(seen.size());
    for (const auto& [s, n] : seen)
      if (n > 1) k.dup += n - 1;
    return k;
  };
  int slotsInternal = 0, slotsFwd = 0, slotsRev = 0;
  for (int s = 0; s < kMaxRoutes; ++s) {
    const auto kind = routeSlotInfo(s).kind;
    (kind == RouteKind::Internal ? slotsInternal : (kind == RouteKind::CrossForward ? slotsFwd : slotsRev))++;
  }
  CellCount fm, cross;
  if (auto* v = openTool(0)) fm = countCells(cellsIn(*v), true);
  if (auto* v = openTool(1)) cross = countCells(cellsIn(*v), false);
  chk(fm.cells == 16 && fm.slots == 16 && fm.dup == 0 && fm.wrongKind == 0 && slotsInternal == 16,
      "M1 FM : " + std::to_string(fm.cells) + " cellules, " + std::to_string(fm.slots) + " emplacements (registre " + std::to_string(slotsInternal) + "), doublons " + std::to_string(fm.dup) +
          ", hors type " + std::to_string(fm.wrongKind));
  chk(cross.cells == 39 && cross.slots == 39 && cross.dup == 0 && cross.wrongKind == 0 && cross.fwd == 4 && cross.rev == 35 && slotsFwd + slotsRev == 39,
      "M1 CROSS : " + std::to_string(cross.cells) + " cellules (" + std::to_string(cross.fwd) + " + " + std::to_string(cross.rev) + "), " + std::to_string(cross.slots) + " emplacements, doublons " +
          std::to_string(cross.dup) + ", hors type " + std::to_string(cross.wrongKind));
  put("M1", "S0", "fm_cellules", std::to_string(fm.cells));
  put("M1", "S0", "fm_boutons_route", std::to_string(fm.buttons));
  put("M1", "S0", "cross_cellules", std::to_string(cross.cells));
  put("M1", "S0", "cross_avant", std::to_string(cross.fwd));
  put("M1", "S0", "cross_arriere", std::to_string(cross.rev));
  put("M1", "S0", "cross_boutons_route", std::to_string(cross.buttons));

  // ---- M2 et M3 à S0 : graphe actuel (outil FM NETWORK, 1440 x 900)
  auto graphPass = [&](const char* st) {
    const auto f = graphFacts(rig.p->currentRoutes());
    put("M2", st, "routes_dessinees", std::to_string(f.drawn));
    put("M2", st, "boucles", std::to_string(f.loops));
    put("M2", st, "traces_distincts", std::to_string(f.paths));
    put("M2", st, "routes_sur_un_trace_partage", std::to_string(f.onSharedPath));
    put("M2", st, "libelles_de_liaison", std::to_string(f.labels));
    put("M2", st, "libelles_a_position_identique", std::to_string(f.labelsSamePos));
    put("M2", st, "liaisons_fm_passant_par_un_operateur", std::to_string(f.fmThroughOp));
    put("M2", st, "liaisons_fm_superposees_sur_la_colonne", std::to_string(f.fmOnColumnShared));
    Stat s1, s2;
    juce::Rectangle<int> box;
    if (auto* v = openTool(0))
      if (auto* net = firstShowing<NetworkView>(*v)) {
        box = net->getBounds();
        net->refresh();
        s1 = timePaint(*net, 1.0f, 30);
        s2 = timePaint(*net, 2.0f, 30);
      }
    put("M3", st, "graphe_taille_px", std::to_string(box.getWidth()) + "x" + std::to_string(box.getHeight()));
    putStat("M3", st, "graphe_dessin_x1", s1);
    putStat("M3", st, "graphe_dessin_x2", s2);
    chk(s1.n == 30 && s2.n == 30, std::string("M3 ") + st + " : dessins du graphe " + std::to_string(s1.n) + " + " + std::to_string(s2.n) + " / 60");
    return std::make_tuple(f, s1, s2);
  };
  const auto [g0, g0s1, g0s2] = graphPass("S0");

  // ---- S55 : toutes les routes autorisées (une transaction d'ajout des routes manquantes)
  {
    std::vector<RouteTable::Op> ops;
    const auto cur = rig.p->currentRoutes();
    for (int s = 0; s < kMaxRoutes; ++s) {
      const auto& i = routeSlotInfo(s);
      bool present = false;
      for (const auto& r : cur) present = present || (r.src == i.src && r.dst == i.dst);
      if (!present) ops.push_back(RouteTable::Op::add(i.src, i.dst));
    }
    const auto res = rig.p->applyTopology(ops);
    chk(res.ok, "S55 : transaction refusee (" + res.error + ")");
    settle();
  }
  const auto routes55 = rig.p->currentRoutes();
  int delayed55 = 0;
  for (const auto& r : routes55) delayed55 += r.cls == CausalClass::Delayed ? 1 : 0;
  chk(routes55.size() == 55, "S55 : " + std::to_string(routes55.size()) + " routes");
  put("S55", "S55", "routes", std::to_string(routes55.size()));
  put("S55", "S55", "routes_D_T2", std::to_string(delayed55));
  const auto [g55, g55s1, g55s2] = graphPass("S55");

  // ---- S64 : 64 liens vers 64 destinations modulables distinctes, réparties dans le registre
  std::vector<ParamId> modDest;
  for (int i = 0; i < kNumParams; ++i)
    if (paramModulatable(static_cast<ParamId>(i))) modDest.push_back(static_cast<ParamId>(i));
  int added = 0, refused = 0, audioAsked = 0;
  std::string refusal65;
  bool refused65 = false;
  std::map<std::string, int> domains;
  {
    std::set<int> used;
    for (const auto& r : rig.p->currentMod().routes) used.insert(idx(r.dest));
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
        const auto res = rig.p->modAdd(r);
        if (!res.ok) {
          ++refused;
          continue;
        }
        used.insert(idx(dest));
        if (r.rate == ModRate::Audio) ++audioAsked;
        ++added;
        break;
      }
    }
    for (const auto& r : rig.p->currentMod().routes) ++domains[juce::String(paramSpec(r.dest).stableId).upToFirstOccurrenceOf(".", false, false).toStdString()];
    // 65e lien : refusé (capacité)
    for (const auto d : modDest)
      if (used.count(idx(d)) == 0) {
        ModRoute r;
        r.source = ModSource::Lfo1;
        r.dest = d;
        r.depth = 0.5f;
        const auto res = rig.p->modAdd(r);
        refused65 = !res.ok;
        refusal65 = res.error;
        break;
      }
    settle();
  }
  const auto mod64 = rig.p->currentMod();
  chk(mod64.routes.size() == 64 && refused65, "S64 : " + std::to_string(mod64.routes.size()) + " liens, 65e " + (refused65 ? "refuse" : "ACCEPTE"));
  put("S64", "S64", "liens", std::to_string(mod64.routes.size()));
  put("S64", "S64", "destinations_modulables_registre", std::to_string(modDest.size()));
  put("S64", "S64", "ajouts_refuses_en_route", std::to_string(refused));
  put("S64", "S64", "cadence_audio_demandee", std::to_string(audioAsked));
  put("S64", "S64", "65e_refus", juce::String(refusal65).replaceCharacters(",\n", "  ").toStdString());
  for (const auto& [d, n] : domains) put("S64", "S64", "domaine_" + d, std::to_string(n));
  std::map<std::string, int> statusCount;
  for (const auto st : modRouteStatus(mod64)) ++statusCount[modInactiveText(st)];
  for (const auto& [t, n] : statusCount) put("M4", "S64", "etat_" + juce::String(t).replaceCharacters(", ", "__").toStdString(), std::to_string(n));

  // ---- M4 : outil MODULATION à S64
  auto listOf = [&](juce::Component& view) -> juce::Viewport* {
    juce::Viewport* best = nullptr;
    walkF(view, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      if (auto* vp = dynamic_cast<juce::Viewport*>(&c); vp != nullptr && vp->getViewedComponent() != nullptr)
        if (best == nullptr || vp->getViewedComponent()->getNumChildComponents() > best->getViewedComponent()->getNumChildComponents()) best = vp;
    });
    return best;
  };
  auto visibleRows = [&](juce::Viewport& vp) {
    vp.setViewPosition(0, 0);
    const auto area = vp.getViewArea();
    int n = 0;
    for (auto* row : vp.getViewedComponent()->getChildren()) n += area.contains(row->getBounds()) ? 1 : 0;
    return n;
  };
  int rows = 0, comps = 0, rowH = 0, listH = 0;
  std::map<std::string, int> visibleAt;
  Stat rebuild, tick, paint1, paint2;
  int filtered = -1, restored = -1;
  bool filterNoWrite = false;
  juce::String filterText;
  int modStops = 0, modSliders = 0, modSlidersReach = 0, modCombos = 0, modCombosReach = 0;
  const juce::Point<int> sizes[] = {{1440, 900}, {1180, 760}, {960, 640}};
  for (const auto sz : sizes) {
    rig.configure(sz.x, sz.y, false);
    auto* v = openTool(2);
    auto* vp = v != nullptr ? listOf(*v) : nullptr;
    const std::string key = std::to_string(sz.x) + "x" + std::to_string(sz.y);
    if (vp == nullptr) {
      chk(false, "M4 " + key + " : liste des liens introuvable");
      continue;
    }
    visibleAt[key] = visibleRows(*vp);
    put("M4", "S64", "rangees_visibles_sans_defilement_" + key, std::to_string(visibleAt[key]));
    put("M4", "S64", "zone_liste_px_" + key, std::to_string(vp->getMaximumVisibleWidth()) + "x" + std::to_string(vp->getMaximumVisibleHeight()));
  }
  rig.configure(1440, 900, false);
  if (auto* v = openTool(2)) {
    if (auto* vp = listOf(*v)) {
      auto* list = vp->getViewedComponent();
      rows = list->getNumChildComponents();
      rowH = rows > 0 ? list->getChildComponent(0)->getHeight() : 0;
      listH = list->getHeight();
      walkF(*list, [&](juce::Component& c) { comps += &c != list ? 1 : 0; });
    }
    auto* filter = firstShowing<juce::TextEditor>(*v);
    auto* sv = dynamic_cast<SpaceView*>(v);
    chk(filter != nullptr && filter->onTextChange != nullptr && sv != nullptr, "M4 : filtre ou vue introuvable");
    if (filter != nullptr && filter->onTextChange != nullptr && sv != nullptr) {
      std::vector<double> t;
      for (int i = 0; i < 10; ++i) {
        const auto t0 = juce::Time::getHighResolutionTicks();
        filter->onTextChange();  // même fonction que la frappe : reconstruction complète de la liste
        t.push_back(msSince(t0));
      }
      rebuild = statOf(t);
      t.clear();
      for (int i = 0; i < 30; ++i) {
        const auto t0 = juce::Time::getHighResolutionTicks();
        sv->tick();
        t.push_back(msSince(t0));
      }
      tick = statOf(t);
      paint1 = timePaint(*v, 1.0f, 30);
      paint2 = timePaint(*v, 2.0f, 30);
      // ---- M5 : filtre saisi par la file de messages (chemin réel du champ), sans écriture
      const auto before = stateOf(*rig.p);
      filterText = juce::String(modSourceLabel(ModSource::Lfo1));
      filter->setText(filterText, true);
      pumpUntilSentinel(2000);
      if (auto* vp = listOf(*v)) filtered = vp->getViewedComponent()->getNumChildComponents();
      filterNoWrite = stateOf(*rig.p) == before;
      filter->setText({}, true);
      pumpUntilSentinel(2000);
      if (auto* vp = listOf(*v)) restored = vp->getViewedComponent()->getNumChildComponents();
      chk(filterNoWrite, "M5 : etat du processeur modifie par le filtre");
      chk(filtered > 0 && filtered < 64 && restored == 64,
          "M5 : filtre '" + filterText.toStdString() + "' : " + std::to_string(filtered) + " rangees, puis " + std::to_string(restored) + " apres effacement");
    }
    // ---- M6 : clavier dans MODULATION à S64
    settle();
    if (auto* v2 = rig.m->currentView()) {
      const auto stops = juce::KeyboardFocusTraverser().getAllComponents(v2);
      modStops = static_cast<int>(stops.size());
      if (auto* vp = listOf(*v2))
        walkF(*vp->getViewedComponent(), [&](juce::Component& c) {
          const bool in = std::find(stops.begin(), stops.end(), &c) != stops.end();
          if (dynamic_cast<juce::Slider*>(&c) != nullptr) {
            ++modSliders;
            modSlidersReach += in ? 1 : 0;
          }
          if (dynamic_cast<juce::ComboBox*>(&c) != nullptr) {
            ++modCombos;
            modCombosReach += in ? 1 : 0;
          }
        });
    }
  }
  chk(rows == 64, "M4 : " + std::to_string(rows) + " rangees dans MODULATION");
  chk(rebuild.n == 10 && tick.n == 30 && paint1.n == 30 && paint2.n == 30, "M4 : durees incompletes");
  put("M4", "S64", "rangees", std::to_string(rows));
  put("M4", "S64", "hauteur_rangee_px", std::to_string(rowH));
  put("M4", "S64", "hauteur_liste_px", std::to_string(listH));
  put("M4", "S64", "composants_de_la_liste", std::to_string(comps));
  putStat("M4", "S64", "reconstruction_liste", rebuild);
  putStat("M4", "S64", "rafraichissement_30Hz", tick);
  putStat("M4", "S64", "dessin_outil_x1", paint1);
  putStat("M4", "S64", "dessin_outil_x2", paint2);
  put("M5", "S64", "filtre", filterText.toStdString());
  put("M5", "S64", "rangees_filtrees", std::to_string(filtered));
  put("M5", "S64", "rangees_apres_effacement", std::to_string(restored));
  put("M5", "S64", "etat_inchange", filterNoWrite ? "oui" : "non");
  put("M6", "S64", "mod_arrets_tabulation", std::to_string(modStops));
  put("M6", "S64", "mod_curseurs_profondeur", std::to_string(modSliders));
  put("M6", "S64", "mod_curseurs_atteints", std::to_string(modSlidersReach));
  put("M6", "S64", "mod_listes_deroulantes", std::to_string(modCombos));
  put("M6", "S64", "mod_listes_atteintes", std::to_string(modCombosReach));

  // ---- M6 : clavier dans FM NETWORK et CROSS NETWORK à S55
  int fmStops = 0, fmBtnReach = 0, fmDepthReach = 0, crossStops = 0, crossBtnReach = 0, crossDepthReach = 0;
  for (int tool : {0, 1}) {
    auto* v = openTool(tool);
    if (v == nullptr) continue;
    const auto stops = juce::KeyboardFocusTraverser().getAllComponents(v);
    int btn = 0, dep = 0;
    for (const auto& c : cellsIn(*v)) {
      btn += (c.button != nullptr && std::find(stops.begin(), stops.end(), c.button) != stops.end()) ? 1 : 0;
      dep += std::find(stops.begin(), stops.end(), c.depth) != stops.end() ? 1 : 0;
    }
    (tool == 0 ? fmStops : crossStops) = static_cast<int>(stops.size());
    (tool == 0 ? fmBtnReach : crossBtnReach) = btn;
    (tool == 0 ? fmDepthReach : crossDepthReach) = dep;
  }
  put("M6", "S55", "fm_arrets_tabulation", std::to_string(fmStops));
  put("M6", "S55", "fm_boutons_route_atteints", std::to_string(fmBtnReach));
  put("M6", "S55", "fm_profondeurs_atteintes", std::to_string(fmDepthReach));
  put("M6", "S55", "cross_arrets_tabulation", std::to_string(crossStops));
  put("M6", "S55", "cross_boutons_route_atteints", std::to_string(crossBtnReach));
  put("M6", "S55", "cross_profondeurs_atteintes", std::to_string(crossDepthReach));

  // ---- M7 : captures (S55 pour FM et CROSS, S64 pour MODULATION), trois tailles ; contenus complets à 1440 x 900
  for (const auto sz : sizes) {
    rig.configure(sz.x, sz.y, false);
    const juce::String key = juce::String(sz.x) + "x" + juce::String(sz.y);
    const char* names[3] = {"fm-s55", "cross-s55", "mod-s64"};
    for (int tool = 0; tool < 3; ++tool) {
      openTool(tool);
      shot("f01-" + juce::String(names[tool]) + "-" + key + ".png", rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    }
  }
  rig.configure(1440, 900, false);
  if (auto* v = openTool(1))
    if (auto* vp = listOf(*v)) shot("f01-cross-s55-contenu.png", vp->getViewedComponent()->createComponentSnapshot(vp->getViewedComponent()->getLocalBounds(), true, 1.0f));
  if (auto* v = openTool(2))
    if (auto* vp = listOf(*v)) shot("f01-mod-s64-liste.png", vp->getViewedComponent()->createComponentSnapshot(vp->getViewedComponent()->getLocalBounds(), true, 1.0f));
  if (auto* v = openTool(0))
    if (auto* net = firstShowing<NetworkView>(*v)) shot("f01-graphe-s55-x2.png", net->createComponentSnapshot(net->getLocalBounds(), true, 2.0f));
  const bool capOk = outDir == juce::File() || captures == capturesWanted;
  chk(capOk, "M7 : captures " + std::to_string(captures) + " / " + std::to_string(capturesWanted));
  if (outDir != juce::File()) {
    juce::File f = outDir.getChildFile("f01-inventory.csv");
    f.replaceWithText(juce::String::fromUTF8(csv.c_str()));
  }

  tk::info("NET-INV graphe actuel S0 -> S55 : %d -> %d routes dessinees, traces distincts %d -> %d, routes sur un trace partage %d -> %d, libelles a position identique %d -> %d, "
           "liaisons FM passant par un operateur %d -> %d, superposees sur la colonne %d -> %d ; dessin S0 %.2f / %.2f ms, S55 %.2f / %.2f ms (medianes x1 / x2)",
           g0.drawn, g55.drawn, g0.paths, g55.paths, g0.onSharedPath, g55.onSharedPath, g0.labelsSamePos, g55.labelsSamePos, g0.fmThroughOp, g55.fmThroughOp, g0.fmOnColumnShared,
           g55.fmOnColumnShared, g0s1.med, g0s2.med, g55s1.med, g55s2.med);
  tk::info("NET-INV MODULATION S64 : %d rangees de %d px, %d composants, visibles sans defilement %d / %d / %d (1440x900 / 1180x760 / 960x640) ; reconstruction complete %.1f ms (max %.1f) ; "
           "rafraichissement 30 Hz %.2f ms (max %.2f) ; dessin de l'outil %.1f / %.1f ms (x1 / x2) ; filtre '%s' : %d rangees, etat %s",
           rows, rowH, comps, visibleAt["1440x900"], visibleAt["1180x760"], visibleAt["960x640"], rebuild.med, rebuild.max, tick.med, tick.max, paint1.med, paint2.med, filterText.toRawUTF8(),
           filtered, filterNoWrite ? "inchange" : "MODIFIE");
  tk::info("NET-INV tabulation : FM %d arrets (boutons de route %d / %d, profondeurs %d), CROSS %d (%d / %d, %d), MODULATION %d (curseurs de profondeur %d / %d, listes %d / %d)", fmStops,
           fmBtnReach, fm.cells, fmDepthReach, crossStops, crossBtnReach, cross.cells, crossDepthReach, modStops, modSlidersReach, modSliders, modCombosReach, modCombos);
  tk::result("NET-INV", bad == 0,
             "[CONSTATS, detail : f01-inventory.csv] S0 %d routes, %d liens ; FM NETWORK %d cellules / 16 emplacements, CROSS NETWORK %d (%d + %d) / 39, doublons %d, hors type %d ; S55 %d routes ; "
             "S64 %d liens, 65e %s ; MODULATION %d rangees, %d visibles sans defilement a 1440x900 ; reconstruction de la liste %.1f ms, dessin de l'outil %.1f ms, graphe S55 %.2f ms (medianes x1) ; "
             "filtre sans ecriture %s ; captures %d / %d%s ; ecarts %d%s%s",
             static_cast<int>(routes0.size()), static_cast<int>(mod0.routes.size()), fm.cells, cross.cells, cross.fwd, cross.rev, fm.dup + cross.dup, fm.wrongKind + cross.wrongKind,
             static_cast<int>(routes55.size()), static_cast<int>(mod64.routes.size()), refused65 ? "refuse" : "ACCEPTE", rows, visibleAt["1440x900"], rebuild.med, paint1.med, g55s1.med,
             filterNoWrite ? "oui" : "NON", captures, capturesWanted, outDir == juce::File() ? " (non demandees)" : "", bad, bad > 0 ? " : " : "", detail.c_str());
}
