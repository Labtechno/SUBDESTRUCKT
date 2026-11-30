// SUBDESTRUCKT — ARCH-UI-04-R2-F : réseaux NEURAL / TABLE (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/F-NEURAL-NETWORK/README.md.
//  ROB-ASYNC  F-00 (PERF-ROB, réserve de B2-07) : les rappels différés de l'éditeur sont exercés en faisant réellement
//             tourner la file de messages de JUCE (témoin posté, file traitée jusqu'à lui), avec contrôles positifs,
//             destruction de l'éditeur avant traitement et concurrence avec une restauration d'état sur un autre thread.
//  NET-INV    F-01 : état des lieux mesuré des trois réseaux (FM NETWORK, CROSS NETWORK, MODULATION) avant les vues
//             NEURAL / TABLE : emplacements, graphe actuel, coûts de rendu, matrice à 64 liens, filtre, clavier,
//             captures. Critère de complétude du relevé ; aucun seuil sur les valeurs (constats).
//  NET-MOCK   F-02 : planches de maquette des vues NEURAL et TABLE (prototype ui/r2/R2Network, non branché) sur les
//             données réelles ; positions stables, libellés de nœud sans chevauchement et à 12 px, aucune écriture.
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
#include "ui/EngineText.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Network.h"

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

// ============================================================================ F-02 : maquettes NEURAL / TABLE (NET-MOCK)
namespace {

namespace net = sbd::r2::net;

juce::String utf8(const char* s) { return juce::String::fromUTF8(s); }  // littéraux UTF-8 (puces, flèches)

// Zone de contenu de l'outil d'ENGINEERING ouvert (sous les rangées d'onglets), partie visible, coordonnées de l'éditeur.
// R2-F (F-03a, précision déclarée) : seules les deux rangées de navigation comptent (eng.groups, eng.tools), pas la barre
// de l'outil FM NETWORK de production : les planches gardent la zone de F-02.
juce::Rectangle<int> toolContentArea(MainEditor& m) {
  auto* v = m.currentView();
  if (v == nullptr) return {};
  int top = 0;
  for (auto* ch : v->getChildren())
    if (ch->isVisible() && dynamic_cast<TabStrip*>(ch) != nullptr && (ch->getComponentID() == "eng.groups" || ch->getComponentID() == "eng.tools")) top = std::max(top, ch->getBottom());
  const auto r = m.getLocalArea(v, v->getLocalBounds().withTrimmedTop(top + 6));
  const auto vis = m.getLocalArea(&m.viewport(), m.viewport().getLocalBounds());
  return r.getIntersection(vis).reduced(8, 0).withTrimmedBottom(6);
}

// Vue NEURAL proposée : monture HUD plate de l'ENGINEERING (DB2-12 B, définitive) et scène du prototype.
class MockScene : public juce::Component {
 public:
  sbd::r2::HudMount mount;
  std::function<net::Scene(juce::Rectangle<float>)> build;
  net::Scene scene;
  juce::Rectangle<float> contentArea() const {
    juce::Image scratch(juce::Image::ARGB, std::max(1, getWidth()), std::max(1, getHeight()), true);
    juce::Graphics g(scratch);
    return sbd::r2::paintHudMount(g, getLocalBounds(), mount);
  }
  void rebuild() {
    if (build) scene = build(contentArea().reduced(10.0f, 6.0f));
  }
  void paint(juce::Graphics& g) override {
    sbd::r2::paintHudMount(g, getLocalBounds(), mount);
    net::paintScene(g, scene);
  }
};

// Carte de focus proposée : liaison ou nœud sélectionné, identités et profondeur (NN-18, NN-19), touches (NN-15).
class MockFocusCard : public juce::Component {
 public:
  juce::String title;
  std::vector<std::pair<juce::String, juce::String>> rows;
  juce::OwnedArray<ActionCell> keys;
  void setKeys(const juce::StringArray& k, juce::Colour accent) {
    keys.clear();
    for (const auto& s : k) addAndMakeVisible(keys.add(new ActionCell(s, accent)));
    resized();
  }
  void resized() override {
    auto r = getLocalBounds().reduced(14, 12);
    for (int i = keys.size() - 1; i >= 0; --i) keys[i]->setBounds(r.removeFromBottom(28).reduced(0, 2));
  }
  void paint(juce::Graphics& g) override {
    sbd::r2::HudMount m;
    m.domain = sbd::r2::Domain::Neutral;
    m.title = "FOCUS";
    m.source = "selection (view state, not saved)";
    m.natures = {sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
    m.flat = true;
    auto c = sbd::r2::paintHudMount(g, getLocalBounds(), m).reduced(8.0f, 6.0f);
    g.setColour(tok::text);
    g.setFont(sbd::r2::labelFont(13.0f, true));
    g.drawFittedText(title, c.removeFromTop(22.0f).toNearestInt(), juce::Justification::centredLeft, 1, 1.0f);
    c.removeFromTop(6.0f);
    for (const auto& [k, v] : rows) {
      auto row = c.removeFromTop(19.0f);
      g.setFont(sbd::r2::labelFont(10.5f, true));
      g.setColour(tok::textDim);
      g.drawText(k, row.removeFromLeft(86.0f), juce::Justification::centredLeft, false);
      g.setFont(sbd::r2::valueFont(11.0f));
      g.setColour(tok::text);
      g.drawFittedText(v, row.toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
    }
  }
};

// Liste à colonnes proposée pour la vue TABLE de FM et CROSS (choix C2, option B).
struct TableRow {
  juce::String route, depth, cls, status, id, action;
  float amount = 0.0f;
  bool negative = false, present = false, bipolar = false;
  juce::Colour colour;
};
class MockTable : public juce::Component {
 public:
  std::vector<TableRow> rows;
  int columns = 1;
  void paint(juce::Graphics& g) override {
    const int per = (static_cast<int>(rows.size()) + columns - 1) / std::max(1, columns);
    const float colW = static_cast<float>(getWidth()) / static_cast<float>(columns);
    const float rh = 24.0f;
    for (int c = 0; c < columns; ++c) {
      juce::Rectangle<float> r(colW * static_cast<float>(c) + (c > 0 ? 8.0f : 0.0f), 0.0f, colW - (c > 0 ? 8.0f : 0.0f), static_cast<float>(getHeight()));
      g.setColour(tok::glass);
      g.fillRoundedRectangle(r, tok::radiusSmall);
      g.setColour(tok::glassEdge);
      g.drawRoundedRectangle(r.reduced(0.5f), tok::radiusSmall, 1.0f);
      auto in = r.reduced(10.0f, 6.0f);
      const float w0 = in.getWidth() * 0.30f, w1 = in.getWidth() * 0.26f, w2 = in.getWidth() * 0.12f, w3 = in.getWidth() * 0.10f, w4 = in.getWidth() * 0.08f;
      auto head = in.removeFromTop(rh);
      g.setFont(sbd::r2::labelFont(10.5f, true));
      g.setColour(tok::textDim);
      const char* hd[6] = {"SOURCE \xe2\x86\x92 DEST", "DEPTH", "CLASS", "STATUS", "ID", ""};
      const float ws[6] = {w0, w1, w2, w3, w4, in.getWidth() - w0 - w1 - w2 - w3 - w4};
      float x = head.getX();
      for (int k = 0; k < 6; ++k) {
        g.drawText(juce::String::fromUTF8(hd[k]), juce::Rectangle<float>(x + 4.0f, head.getY(), ws[k] - 4.0f, rh), juce::Justification::centredLeft, false);
        x += ws[k];
      }
      g.setColour(tok::glassEdge);
      g.drawHorizontalLine(static_cast<int>(head.getBottom()), head.getX(), head.getRight());
      for (int i = c * per; i < std::min(static_cast<int>(rows.size()), (c + 1) * per); ++i) {
        const auto& t = rows[static_cast<size_t>(i)];
        auto row = in.removeFromTop(rh);
        if (((i - c * per) & 1) == 1) {
          g.setColour(tok::carbon.withAlpha(0.35f));
          g.fillRect(row);
        }
        float xx = row.getX();
        auto cell = [&](int k) {
          juce::Rectangle<float> b(xx + 4.0f, row.getY(), ws[k] - 8.0f, rh);
          xx += ws[k];
          return b;
        };
        g.setFont(sbd::r2::labelFont(12.0f, true));
        g.setColour(t.present ? tok::text : tok::textMute);
        g.drawText(t.route, cell(0), juce::Justification::centredLeft, true);
        auto d = cell(1);
        g.setFont(sbd::r2::valueFont(11.0f));
        g.drawText(t.depth, d.removeFromLeft(64.0f), juce::Justification::centredLeft, false);
        auto bar = d.reduced(2.0f, 9.0f);
        g.setColour(tok::track);
        g.fillRoundedRectangle(bar, 2.0f);
        g.setColour(t.colour.withAlpha(t.present ? 0.9f : 0.3f));
        if (t.bipolar) {  // zéro au centre : vers la gauche si négative, vers la droite sinon
          const float half = bar.getWidth() * 0.5f, w = std::max(2.0f, half * t.amount);
          g.fillRoundedRectangle(t.negative ? bar.withX(bar.getCentreX() - w).withWidth(w) : bar.withX(bar.getCentreX()).withWidth(w), 2.0f);
          g.setColour(tok::textMute);
          g.drawVerticalLine(static_cast<int>(bar.getCentreX()), bar.getY() - 2.0f, bar.getBottom() + 2.0f);
        } else {
          g.fillRoundedRectangle(bar.withWidth(std::max(2.0f, bar.getWidth() * t.amount)), 2.0f);
        }
        g.setFont(sbd::r2::valueFont(11.0f, true));
        g.setColour(t.present ? tok::text : tok::textMute);
        g.drawText(t.cls, cell(2), juce::Justification::centredLeft, false);
        g.drawText(t.status, cell(3), juce::Justification::centredLeft, false);
        g.drawText(t.id, cell(4), juce::Justification::centredLeft, false);
        auto a = cell(5).reduced(0.0f, 3.0f);
        sbd::r2::draw::titaniumKey(g, a.withWidth(std::min(a.getWidth(), 92.0f)), sbd::r2::tok2::titaniumFace, true, false, false);
        g.setFont(sbd::r2::labelFont(10.5f, true));
        g.setColour(tok::text);
        g.drawText(t.action, a.withWidth(std::min(a.getWidth(), 92.0f)), juce::Justification::centred, false);
      }
    }
  }
};

// Outil proposé : barre (NEURAL / TABLE, filtres, SHOW AVAILABLE), vue, carte de focus, aide clavier. Composants réels de
// l'éditeur (onglets, touches, champ, liste déroulante) peints hors écran avec l'apparence de l'éditeur.
class MockTool : public juce::Component {
 public:
  TabStrip view{tok::cross}, state{tok::cross};
  ActionCell avail{"SHOW AVAILABLE", tok::cross};
  juce::ComboBox topo;
  juce::TextEditor filter;
  juce::Label counter, tag, hint;
  MockScene scene;
  MockFocusCard card;
  MockTable table;
  bool neural = true, hasCard = true, hasTopo = false;
  MockTool() {
    view.setTabs({nomenclatureText("eng.view.neural", nomen::kTitle, "NEURAL"), nomenclatureText("eng.view.table", nomen::kTitle, "TABLE")});
    filter.setTextToShowWhenEmpty("Filter source / dest" + juce::String::fromUTF8("\xe2\x80\xa6"), tok::textMute);
    topo.setTextWhenNothingSelected(nomenclatureText("eng.fm.topology", nomen::kOut, juce::String::fromUTF8("Topologie FM préréglée…")));
    for (auto* l : {&counter, &tag, &hint}) l->setFont(sbd::r2::labelFont(11.0f, l == &tag));
    counter.setColour(juce::Label::textColourId, tok::textDim);
    counter.setJustificationType(juce::Justification::centredRight);
    tag.setText(juce::String::fromUTF8("MAQUETTE \xe2\x80\x94 PROPOS\xc3\x89" "E"), juce::dontSendNotification);
    tag.setColour(juce::Label::textColourId, tok::warn);
    tag.setColour(juce::Label::outlineColourId, tok::warn.withAlpha(0.6f));
    tag.setJustificationType(juce::Justification::centred);
    hint.setColour(juce::Label::textColourId, tok::textDim);
    for (auto* c : std::initializer_list<juce::Component*>{&view, &state, &avail, &topo, &filter, &counter, &tag, &hint, &scene, &card, &table}) addAndMakeVisible(c);
  }
  void layout() {
    topo.setVisible(hasTopo);
    scene.setVisible(neural);
    card.setVisible(neural && hasCard);
    table.setVisible(!neural);
    view.setCurrent(neural ? 0 : 1);
    auto r = getLocalBounds();
    hint.setBounds(r.removeFromBottom(22));
    // barre : rangée unique si elle tient, sinon deux rangées (repli, comme les outils d'ENGINEERING)
    const int tagW = 180, counterW = 230;
    std::vector<std::pair<juce::Component*, int>> items{{&view, view.preferredWidth() + 8}};
    if (hasTopo) items.push_back({&topo, 230});
    items.push_back({&state, state.preferredWidth() + 8});
    items.push_back({&avail, 160});
    items.push_back({&filter, 210});
    int need = 0;
    for (const auto& it : items) need += it.second + 10;
    const bool one = need + tagW + counterW + 20 <= r.getWidth();
    auto bar = r.removeFromTop(one ? 34 : 68);
    auto row1 = bar.removeFromTop(34);
    auto row2 = one ? row1 : bar;
    tag.setBounds(row1.removeFromRight(tagW).reduced(4, 6));
    counter.setBounds((one ? row1 : row2).removeFromRight(counterW).reduced(4, 4));
    auto* row = &row1;
    int k = 0;
    for (const auto& it : items) {
      if (!one && k == 2) row = &row2;
      it.first->setBounds(row->removeFromLeft(it.second).reduced(0, 3));
      row->removeFromLeft(10);
      ++k;
    }
    r.removeFromTop(6);
    if (neural) {
      if (hasCard) {
        card.setBounds(r.removeFromRight(std::min(300, r.getWidth() / 3)));
        r.removeFromRight(10);
      }
      scene.setBounds(r);
      scene.rebuild();
    } else {
      table.setBounds(r);
    }
  }
};

}  // namespace

namespace {

net::RouteData readRoutes(AsyncRig& rig) {
  net::RouteData d;
  d.routes = rig.p->currentRoutes();
  for (int s = 0; s < kMaxRoutes; ++s) d.base[static_cast<size_t>(s)] = rig.p->parameters().base(idx(routeSlotInfo(s).depthParam));
  if (rig.m->context().watch.published()) {
    std::array<float, kMaxRoutes> e{}, gn{};
    for (int s = 0; s < kMaxRoutes; ++s) {
      e[static_cast<size_t>(s)] = rig.p->telemetry().effectiveDepth[static_cast<size_t>(s)].load();
      gn[static_cast<size_t>(s)] = rig.p->telemetry().edgeGain[static_cast<size_t>(s)].load();
    }
    d.effective = e;
    d.gain = gn;
  }
  return d;
}

net::MatrixData readMatrix(AsyncRig& rig) {
  net::MatrixData d;
  d.state = rig.p->currentMod();
  d.status = modRouteStatus(d.state);
  if (rig.m->context().watch.published()) {
    std::array<float, kNumModSources> v{};
    for (int k = 0; k < kNumModSources; ++k) v[static_cast<size_t>(k)] = rig.p->telemetry().sources[static_cast<size_t>(k)].load();
    d.sources = v;
  }
  return d;
}

// États des maquettes et de PT-03 (F-02) : S55p (55 routes, profondeurs posées par le chemin hôte, motif déterministe),
// S64 (même construction que NET-INV), puis une seconde de blocs du moteur réel avec une note tenue (télémétrie publiée).
void buildMockStates(AsyncRig& rig, const std::function<void()>& settle) {
  // ===== S55p : 55 routes (transaction), profondeurs posées par le chemin des paramètres (motif déterministe)
  {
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
  // ===== S64 : même construction que NET-INV
  {
    std::vector<ParamId> modDest;
    for (int i = 0; i < kNumParams; ++i)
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
  // moteur réel : une note tenue, 1 s de blocs (télémétrie publiée : profondeurs effectives, fondus, sources)
  {
    juce::AudioBuffer<float> buf(2, 256);
    for (int b = 0; b < 190; ++b) {
      juce::MidiBuffer midi;
      if (b == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      buf.clear();
      rig.p->processBlock(buf, midi);
    }
    settle();
  }
}

}  // namespace

void testR2FMockups() {
  AsyncRig rig;
  if (rig.m == nullptr) {
    tk::result("NET-MOCK", false, "editeur indisponible");
    return;
  }
  int bad = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    if (ok) return;
    ++bad;
    tk::info("NET-MOCK : %s", what.c_str());
    if (detail.size() < 400) detail += (detail.empty() ? "" : " ; ") + what;
  };
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  auto settle = [&] {
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    pumpUntilSentinel(2000);
    for (int i = 0; i < 2; ++i) rig.m->refreshNow();
  };
  rig.configure(1440, 900, false);
  settle();

  // ---- lecture du modèle réel (aucune écriture)
  auto routeData = [&] { return readRoutes(rig); };
  auto matrixData = [&] { return readMatrix(rig); };

  // ---- planches : capture réelle de l'outil, zone de contenu remplacée par l'outil proposé
  int boards = 0, boardsWanted = 0;
  std::vector<std::pair<std::string, net::Scene>> scenes;  // scènes dessinées (contrôles NN-14, NN-16)
  auto board = [&](const juce::String& file, int w, int h, int tool, const std::function<void(MockTool&)>& setup) {
    ++boardsWanted;
    rig.configure(w, h, false);
    rig.m->showSubTab(2, tool);
    rig.m->refreshLayout();
    settle();
    juce::Image img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
    const auto area = toolContentArea(*rig.m);
    if (area.isEmpty() || !img.isValid()) {
      chk(false, file.toStdString() + " : zone de l'outil introuvable");
      return;
    }
    auto mock = std::make_unique<MockTool>();
    mock->setLookAndFeel(&rig.m->getLookAndFeel());
    mock->setBounds(area.withZeroOrigin());
    setup(*mock);
    mock->layout();
    {
      juce::Graphics g(img);
      g.setOrigin(area.getPosition());
      g.reduceClipRegion(area.withZeroOrigin().expanded(8, 0));
      g.fillAll(tok::chassis);
      mock->paintEntireComponent(g, true);
    }
    if (mock->neural) {
      const auto& sc = mock->scene.scene;
      scenes.emplace_back(file.toStdString(), sc);
      tk::info("NET-MOCK %s : scene %.0f x %.0f, liaisons visibles %d, faisceaux %s, sources repliees %s", file.toRawUTF8(), sc.area.getWidth(), sc.area.getHeight(), sc.visibleLinks,
               sc.bundled ? "oui" : "non", sc.compact ? "oui" : "non");
    }
    mock->setLookAndFeel(nullptr);
    if (outDir == juce::File()) return;
    const auto f = outDir.getChildFile(file);
    savePngF(f, img);
    if (f.existsAsFile()) ++boards;
  };
  auto hudMount = [](const juce::String& title, sbd::r2::Domain dom, const juce::String& src) {
    sbd::r2::HudMount m;
    m.domain = dom;
    m.title = title;
    m.source = src;
    m.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
    m.flat = true;
    return m;
  };
  const juce::String kHintNeural = juce::String::fromUTF8(
      "Keyboard: arrows node to node \xc2\xb7 Tab links of the node \xc2\xb7 Enter edit depth \xc2\xb7 Delete remove (validated, Undo) \xc2\xb7 Esc leave \xc2\xb7 "
      "click: select \xc2\xb7 the view choice is not saved in the preset");
  const juce::String kHintTable = juce::String::fromUTF8("Keyboard: Tab / Shift+Tab cells \xc2\xb7 Enter edit depth \xc2\xb7 Space add / remove the route (validated, Undo)");
  const auto before = stateOf(*rig.p);
  int fmLinks55 = -1, crossVisible55 = -1, crossForward55 = -1, mod64Visible = -1;

  // ===== S0 : FM avec SHOW AVAILABLE (13 emplacements libres en pointillé)
  {
    const auto d = routeData();
    board("f02-fm-neural-s0-available-1440x900.png", 1440, 900, 0, [&](MockTool& t) {
      t.hasTopo = true;
      t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
      t.avail.setButtonText("SHOW AVAILABLE: ON");
      t.counter.setText(juce::String(static_cast<int>(d.routes.size())) + utf8(" / 55 routes  \xc2\xb7  FM 1 / 16"), juce::dontSendNotification);
      t.hint.setText(kHintNeural, juce::dontSendNotification);
      t.scene.mount = hudMount(utf8("FM NETWORK  \xc2\xb7  NEURAL"), sbd::r2::Domain::Fm, "compiled routes (Topology) + depth parameters; dotted = available slot (OFF)");
      t.scene.build = [d](juce::Rectangle<float> a) {
        net::ViewState v;
        v.showAvailable = true;
        return net::fmScene(a, d, v);
      };
      t.card.title = "NODE  OP1";
      t.card.rows = {{"IN", utf8("1 route (OP2 \xe2\x86\x92 OP1)")}, {"OUT", "0 route"}, {"AVAILABLE", "6 slots (dotted)"}, {"ADD", "Enter on a dotted link: ADD: I / D (T2) shown first"}};
      t.card.setKeys({"+ ROUTE (Enter)"}, tok::fm);
    });
  }

  const bool s0NoWrite = stateOf(*rig.p) == before;  // planche S0 : aucune écriture
  buildMockStates(rig, settle);
  chk(rig.m->context().watch.published(), "telemetrie non publiee apres 190 blocs");
  const auto stateMock = stateOf(*rig.p);  // état de référence des planches S55p / S64 (contrôle d'écriture)
  const auto d55 = routeData();
  const auto m64 = matrixData();
  {
    int fm = 0;
    for (const auto& r : d55.routes) fm += (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= 1 && r.dst <= 4) ? 1 : 0;
    fmLinks55 = fm;
  }
  auto fmCard = [&](MockTool& t, std::uint32_t id) {
    for (const auto& r : d55.routes)
      if (r.id == id) {
        const int slot = routeSlot(r.src, r.dst);
        const auto& spec = paramSpec(routeSlotInfo(slot).depthParam);
        const float base = d55.base[static_cast<size_t>(slot)];
        t.card.title = juce::String(nodeName(r.src)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + (r.src == portNode(r.dst) ? juce::String("FB") : juce::String(portName(r.dst)));
        juce::String eff = juce::String::fromUTF8("\xe2\x80\x94 (no block published)");
        if (d55.effective) eff = juce::String((*d55.effective)[static_cast<size_t>(slot)], 2) + " " + spec.unit + " (engine)";
        t.card.rows = {{"ROUTE ID", "#" + juce::String(static_cast<int>(r.id)) + "  (StableRouteID)"},
                       {"CLASS", r.cls == CausalClass::Delayed ? "D (T2)  Delayed, sticky" : "I  Immediate, sticky"},
                       {"DEPTH", juce::String(base, 2) + " " + spec.unit},
                       {"STABLE ID", spec.stableId},
                       {"EFFECTIVE", eff},
                       {"STATUS", "ON"}};
      }
  };
  std::uint32_t fmSel = 0;
  for (const auto& r : d55.routes)
    if (r.src == kNodeOP2 && r.dst == kNodeOP1) fmSel = r.id;

  // ===== FM NEURAL S55p : densité maximale, sans focus ; puis focus OP2 et liaison sélectionnée
  for (const bool focus : {false, true}) {
    board(focus ? "f02-fm-neural-focus-1440x900.png" : "f02-fm-neural-s55p-1440x900.png", 1440, 900, 0, [&](MockTool& t) {
      t.hasTopo = true;
      t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
      t.counter.setText(utf8("FM 16 / 16 routes  \xc2\xb7  12 D (T2)"), juce::dontSendNotification);
      t.hint.setText(kHintNeural, juce::dontSendNotification);
      t.scene.mount = hudMount(utf8("FM NETWORK  \xc2\xb7  NEURAL"), sbd::r2::Domain::Fm, "compiled routes (Topology) + depth parameters; inner trace = Effective (engine)");
      t.scene.build = [&, focus](juce::Rectangle<float> a) {
        net::ViewState v;
        if (focus) {
          v.focusKey = kNodeOP2;
          v.focusRoute = fmSel;
        }
        return net::fmScene(a, d55, v);
      };
      if (focus) {
        fmCard(t, fmSel);
        t.card.setKeys({"EDIT DEPTH (Enter)", utf8("\xe2\x88\x92 ROUTE (Delete)")}, tok::fm);
      } else {
        t.card.title = "NO SELECTION";
        t.card.rows = {{"NODES", utf8("OP1 \xc2\xb7 OP2 \xc2\xb7 OP3 \xc2\xb7 OP4 (fixed)")}, {"ROUTES", "16 present, 0 available"}, {"SELECT", "click a node or a link, or Tab"}};
      }
    });
  }

  // ===== CROSS NEURAL S55p : faisceaux (39 > 24), tracés organique et orthogonal ; focus OP2 déplié
  std::uint32_t crossSel = 0;
  for (const auto& r : d55.routes)
    if (r.src == kNodeOP2 && r.dst >= kPortWtX && crossSel == 0) {
      const int slot = routeSlot(r.src, r.dst);
      if (d55.base[static_cast<size_t>(slot)] < 0.0f) crossSel = r.id;
    }
  {
    net::ViewState all;
    all.bundleAbove = 1000;
    const auto sc = net::crossScene({0.0f, 0.0f, 1000.0f, 700.0f}, d55, all);
    crossVisible55 = sc.visibleLinks;
    int fwd = 0;
    for (const auto& l : sc.links) fwd += (!l.ghost && l.from == 7) ? 1 : 0;
    crossForward55 = fwd;
  }
  const struct {
    const char* file;
    net::LinkStyle style;
    bool focus;
  } crossBoards[3] = {{"f02-cross-neural-organic-1440x900.png", net::LinkStyle::Organic, false},
                      {"f02-cross-neural-orthogonal-1440x900.png", net::LinkStyle::Orthogonal, false},
                      {"f02-cross-neural-focus-1440x900.png", net::LinkStyle::Organic, true}};
  for (const auto& cb : crossBoards) {
    board(cb.file, 1440, 900, 1, [&](MockTool& t) {
      t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
      t.counter.setText(utf8("CROSS 39 / 39 routes  \xc2\xb7  bundles above 24"), juce::dontSendNotification);
      t.hint.setText(kHintNeural, juce::dontSendNotification);
      t.scene.mount = hudMount(juce::String::fromUTF8("CROSS NETWORK  \xc2\xb7  NEURAL"), sbd::r2::Domain::Cross,
                               "compiled routes (Topology) + depth parameters; dashed = negative depth (bipolar ports)");
      const auto style = cb.style;
      const bool focus = cb.focus;
      t.scene.build = [&, style, focus](juce::Rectangle<float> a) {
        net::ViewState v;
        v.style = style;
        if (focus) {
          v.focusKey = kNodeOP2;
          v.focusRoute = crossSel;
        }
        return net::crossScene(a, d55, v);
      };
      if (focus) {
        fmCard(t, crossSel);
        t.card.setKeys({"EDIT DEPTH (Enter)", utf8("\xe2\x88\x92 ROUTE (Delete)")}, tok::cross);
      } else {
        t.card.title = "NO SELECTION";
        t.card.rows = {{"LINKS", "39 visible > 24: bundled per source"}, {"UNFOLD", "focus a node (click, arrows)"}, {"PORTS", "PHASE FREQ X Y Z LVL CHAR (fixed order)"}};
      }
    });
  }

  // ===== matrice S64 : faisceaux source -> domaine ; tracés ; focus d'un domaine (tiroir déplié) ; filtre
  net::MatrixLayout layout;
  mod64Visible = static_cast<int>(m64.state.routes.size());
  std::uint32_t modSel = 0;
  for (const auto& r : m64.state.routes)
    if (modSel == 0 && net::MatrixLayout::domainOf(r.dest) == 4) modSel = r.id;
  auto modCard = [&](MockTool& t, std::uint32_t id) {
    for (size_t k = 0; k < m64.state.routes.size(); ++k) {
      const auto& r = m64.state.routes[k];
      if (r.id != id) continue;
      t.card.title = juce::String(modSourceLabel(r.source)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + paramSpec(r.dest).name;
      t.card.rows = {{"LINK ID", "#" + juce::String(static_cast<int>(r.id)) + "  (StableModRouteID)"},
                     {"DEST ID", paramSpec(r.dest).stableId},
                     {"DEPTH", juce::String(r.depth, 2)},
                     {"CURVE", modCurveName(r.curve)},
                     {"RATE", r.rate == ModRate::Audio ? "Audio" : "Control"},
                     {"VIA", r.via == ModSource::None ? "(none)" : modSourceLabel(r.via)},
                     {"POLARITY", r.polarity == ModPolarity::Centered ? "Centered (filled diamond)" : "Free (hollow diamond)"},
                     {"LOCK", r.locked ? "on" : "off"},
                     {"STATUS", engineText(modInactiveText(m64.status[k]))}};
    }
  };
  int inactive64 = 0;
  for (const auto st : m64.status) inactive64 += st != ModInactive::Active ? 1 : 0;
  const struct {
    const char* file;
    net::LinkStyle style;
    int focusDomain;
    const char* filter;
  } modBoards[4] = {{"f02-mod-neural-organic-1440x900.png", net::LinkStyle::Organic, -1, ""},
                    {"f02-mod-neural-orthogonal-1440x900.png", net::LinkStyle::Orthogonal, -1, ""},
                    {"f02-mod-neural-focus-1440x900.png", net::LinkStyle::Organic, 4, ""},
                    {"f02-mod-neural-filter-1440x900.png", net::LinkStyle::Organic, -1, "lfo"}};
  for (const auto& mb : modBoards) {
    board(mb.file, 1440, 900, 2, [&](MockTool& t) {
      t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "MODULATED"});
      t.avail.setButtonText("+ LINK");
      t.filter.setText(mb.filter, false);
      t.counter.setText(utf8("64 / 64 links  \xc2\xb7  ") + juce::String(inactive64) + utf8(" inactive  \xc2\xb7  bundles above 24"), juce::dontSendNotification);
      t.hint.setText(kHintNeural, juce::dontSendNotification);
      t.scene.mount = hudMount(utf8("GLOBAL MOD MATRIX  \xc2\xb7  NEURAL"), sbd::r2::Domain::Mod,
                               "ModMatrix links (64 max); destinations kept in insertion order per domain; dotted = inactive");
      const auto style = mb.style;
      const int fd = mb.focusDomain;
      const juce::String flt = mb.filter;
      t.scene.build = [&, style, fd, flt](juce::Rectangle<float> a) {
        net::ViewState v;
        v.style = style;
        v.focusDomain = fd;
        v.filter = flt;
        if (fd >= 0) v.focusRoute = modSel;
        return net::matrixScene(a, m64, layout, v);
      };
      if (fd >= 0) {
        modCard(t, modSel);
        t.card.setKeys({"EDIT DEPTH (Enter)", "REMOVE (Delete)"}, tok::mod);
      } else {
        t.card.title = flt.isEmpty() ? juce::String("NO SELECTION") : "FILTER  \"" + flt + "\"";
        t.card.rows = {{"SOURCES", "32, grouped by family (fixed)"}, {"DOMAINS", "WT FM CROSS DST FLT ENV/LFO OUT"}, {"UNFOLD", "focus a source or a domain"}};
      }
    });
  }

  // ===== TABLE de FM et CROSS : liste à colonnes (choix C2, option B)
  auto tableRows = [&](bool internal) {
    std::vector<TableRow> rows;
    for (int s = 0; s < kMaxRoutes; ++s) {
      const auto& i = routeSlotInfo(s);
      if ((i.kind == RouteKind::Internal) != internal) continue;
      const auto& spec = paramSpec(i.depthParam);
      const Route* r = nullptr;
      for (const auto& x : d55.routes)
        if (x.src == i.src && x.dst == i.dst) r = &x;
      TableRow t;
      t.route = juce::String(nodeName(i.src)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + (i.src == portNode(i.dst) && internal ? juce::String("FB") : juce::String(portName(i.dst)));
      const float base = d55.base[static_cast<size_t>(s)];
      const float range = std::max(std::fabs(spec.minValue), std::fabs(spec.maxValue));
      t.depth = juce::String(base, 2) + (spec.unit[0] ? " " + juce::String(spec.unit) : juce::String());
      t.amount = juce::jlimit(0.0f, 1.0f, std::fabs(base) / std::max(1e-6f, range));
      t.negative = base < 0.0f;
      t.bipolar = spec.minValue < 0.0f;
      t.present = r != nullptr;
      t.cls = r ? (r->cls == CausalClass::Delayed ? "D (T2)" : "I") : "ADD: I";
      t.status = r ? "ON" : "OFF";
      t.id = r ? "#" + juce::String(static_cast<int>(r->id)) : juce::String::fromUTF8("\xe2\x80\x94");
      t.action = r ? juce::String::fromUTF8("\xe2\x88\x92 ROUTE") : "+ ROUTE";
      t.colour = internal ? tok::fm : tok::cross;
      rows.push_back(t);
    }
    return rows;
  };
  for (const bool internal : {true, false}) {
    board(internal ? "f02-fm-table-list-1440x900.png" : "f02-cross-table-list-1440x900.png", 1440, 900, internal ? 0 : 1, [&](MockTool& t) {
      t.neural = false;
      t.hasTopo = internal;
      t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
      t.counter.setText(internal ? "FM 16 / 16 routes" : "CROSS 39 / 39 routes", juce::dontSendNotification);
      t.hint.setText(kHintTable, juce::dontSendNotification);
      t.table.rows = tableRows(internal);
      t.table.columns = internal ? 1 : 2;
    });
  }

  // ===== petite taille : 960 x 640
  board("f02-fm-neural-960x640.png", 960, 640, 0, [&](MockTool& t) {
    t.hasTopo = true;
    t.hasCard = false;
    t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
    t.counter.setText(utf8("FM 16 / 16  \xc2\xb7  12 D (T2)"), juce::dontSendNotification);
    t.hint.setText(utf8("Arrows node to node \xc2\xb7 Tab links \xc2\xb7 Enter edit \xc2\xb7 Delete remove \xc2\xb7 Esc"), juce::dontSendNotification);
    t.scene.mount = hudMount(utf8("FM NETWORK  \xc2\xb7  NEURAL"), sbd::r2::Domain::Fm, "compiled routes + depth parameters");
    t.scene.build = [&](juce::Rectangle<float> a) {
      net::ViewState v;
      v.focusKey = kNodeOP2;
      v.focusRoute = fmSel;
      return net::fmScene(a, d55, v);
    };
  });
  board("f02-cross-neural-960x640.png", 960, 640, 1, [&](MockTool& t) {
    t.hasCard = false;
    t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "D (T2)"});
    t.counter.setText("CROSS 39 / 39", juce::dontSendNotification);
    t.hint.setText(utf8("Arrows node to node \xc2\xb7 Tab links \xc2\xb7 Enter edit \xc2\xb7 Delete remove \xc2\xb7 Esc"), juce::dontSendNotification);
    t.scene.mount = hudMount(juce::String::fromUTF8("CROSS NETWORK  \xc2\xb7  NEURAL"), sbd::r2::Domain::Cross, "compiled routes + depth parameters");
    t.scene.build = [&](juce::Rectangle<float> a) {
      net::ViewState v;
      v.focusKey = kNodeOP2;
      return net::crossScene(a, d55, v);
    };
  });
  board("f02-mod-neural-960x640.png", 960, 640, 2, [&](MockTool& t) {
    t.hasCard = false;
    t.state.setTabs({"ALL", "ACTIVE", "INACTIVE", "MODULATED"});
    t.avail.setButtonText("+ LINK");
    t.counter.setText("64 / 64 links", juce::dontSendNotification);
    t.hint.setText(utf8("Arrows node to node \xc2\xb7 Tab links \xc2\xb7 Enter edit \xc2\xb7 Delete remove \xc2\xb7 Esc"), juce::dontSendNotification);
    t.scene.mount = hudMount(utf8("GLOBAL MOD MATRIX  \xc2\xb7  NEURAL"), sbd::r2::Domain::Mod, "ModMatrix links; sources folded by family below 12 px");
    t.scene.build = [&](juce::Rectangle<float> a) {
      net::ViewState v;
      return net::matrixScene(a, m64, layout, v);
    };
  });

  // ---- contrôles NET-MOCK
  chk(fmLinks55 == 16, "FM S55 : " + std::to_string(fmLinks55) + " liaisons");
  chk(crossVisible55 == 39 && crossForward55 == 4, "CROSS S55 : " + std::to_string(crossVisible55) + " liaisons, " + std::to_string(crossForward55) + " WT -> OPn");
  chk(mod64Visible == 64, "matrice S64 : " + std::to_string(mod64Visible) + " liens");
  // positions des nœuds avant et après ajout et retrait (NN-09, NN-10)
  int moved = 0;
  {
    const juce::Rectangle<float> a(0.0f, 0.0f, 1100.0f, 700.0f);
    auto boxes = [](const net::Scene& s) {
      std::map<int, juce::Rectangle<float>> m;
      for (const auto& n : s.nodes) m[n.key] = n.box;
      return m;
    };
    net::RouteData less = d55;
    less.routes.erase(less.routes.begin());  // une route en moins
    for (const bool cross : {false, true}) {
      const auto b0 = boxes(cross ? net::crossScene(a, d55, {}) : net::fmScene(a, d55, {}));
      const auto b1 = boxes(cross ? net::crossScene(a, less, {}) : net::fmScene(a, less, {}));
      for (const auto& [k, r] : b0)
        if (b1.count(k) == 0 || b1.at(k) != r) ++moved;
    }
    // matrice : liste déroulée (sans faisceau), retrait d'un lien puis ajout d'un lien vers une destination nouvelle
    net::ViewState flat;
    flat.bundleAbove = 1000;
    net::MatrixLayout l2;
    net::MatrixData md = m64;
    const auto s0 = net::matrixScene(a, md, l2, flat);
    md.state.routes.erase(md.state.routes.begin() + 3);
    md.status = modRouteStatus(md.state);
    const auto s1 = net::matrixScene(a, md, l2, flat);
    ModRoute extra;
    extra.source = ModSource::Lfo2;
    extra.depth = 0.4f;
    for (int i = 0; i < kNumParams; ++i) {
      bool usedDest = false;
      for (const auto& r : m64.state.routes) usedDest = usedDest || idx(r.dest) == i;
      if (paramModulatable(static_cast<ParamId>(i)) && !usedDest) {
        extra.dest = static_cast<ParamId>(i);
        break;
      }
    }
    md.state.routes.push_back(extra);
    md.status = modRouteStatus(md.state);
    const auto s2 = net::matrixScene(a, md, l2, flat);
    const auto b0 = boxes(s0), b1 = boxes(s1), b2 = boxes(s2);
    for (const auto& [k, r] : b1)
      if (b0.count(k) == 0 || b0.at(k) != r) ++moved;
    for (const auto& [k, r] : b1)
      if (b2.count(k) == 0 || b2.at(k) != r) ++moved;
  }
  chk(moved == 0, "positions : " + std::to_string(moved) + " noeuds deplaces apres ajout ou retrait");
  // libellés de nœud : aucun chevauchement (NN-14), 12 px logiques au moins (NN-16), sur toutes les scènes dessinées
  int overlaps = 0, small = 0, labels = 0;
  for (const auto& [file, sc] : scenes) {
    const auto lb = net::nodeLabels(sc);
    labels += static_cast<int>(lb.size());
    for (size_t i = 0; i < lb.size(); ++i) {
      small += lb[i].size < 12.0f ? 1 : 0;
      for (size_t j = i + 1; j < lb.size(); ++j)
        if (lb[i].box.intersects(lb[j].box)) {
          ++overlaps;
          if (overlaps <= 3) tk::info("NET-MOCK chevauchement %s : %d / %d", file.c_str(), static_cast<int>(i), static_cast<int>(j));
        }
    }
  }
  chk(overlaps == 0 && small == 0 && labels > 0, "libelles de noeud : " + std::to_string(overlaps) + " chevauchements, " + std::to_string(small) + " sous 12 px, sur " + std::to_string(labels));
  // aucune écriture : construction et dessin des scènes laissent l'état identique (S0 avant S55p ; S55p / S64 ensuite)
  chk(s0NoWrite, "etat du processeur modifie par la planche S0");
  chk(stateOf(*rig.p) == stateMock, "etat du processeur modifie par les planches");
  const bool boardsOk = outDir == juce::File() || boards == boardsWanted;
  chk(boardsOk, "planches " + std::to_string(boards) + " / " + std::to_string(boardsWanted));
  tk::result("NET-MOCK", bad == 0,
             "[MAQUETTES PROPOSEES] planches %d / %d%s ; donnees reelles : FM %d liaisons (S55), CROSS %d dont %d WT -> OPn, matrice %d liens (S64) ; noeuds deplaces apres ajout ou "
             "retrait %d ; libelles de noeud %d : chevauchements %d, sous 12 px %d ; etat du processeur inchange par les planches : %s ; ecarts %d%s%s",
             boards, boardsWanted, outDir == juce::File() ? " (non demandees)" : "", fmLinks55, crossVisible55, crossForward55, mod64Visible, moved, labels, overlaps, small,
             (s0NoWrite && stateOf(*rig.p) == stateMock) ? "oui" : "NON", bad, bad > 0 ? " : " : "", detail.c_str());
}

// ============================================================================ F-02b : PT-03, coût de rendu (NET-COST)
void testR2FCost() {
  AsyncRig rig;
  if (rig.m == nullptr) {
    tk::result("NET-COST", false, "editeur indisponible");
    return;
  }
  int bad = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    if (ok) return;
    ++bad;
    tk::info("NET-COST : %s", what.c_str());
    if (detail.size() < 400) detail += (detail.empty() ? "" : " ; ") + what;
  };
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  auto settle = [&] {
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    pumpUntilSentinel(2000);
    for (int i = 0; i < 2; ++i) rig.m->refreshNow();
  };
  rig.configure(1440, 900, false);
  settle();
  buildMockStates(rig, settle);
  chk(rig.m->context().watch.published(), "telemetrie non publiee");
  const auto ref = stateOf(*rig.p);
  const auto d55 = readRoutes(rig);
  const auto m64 = readMatrix(rig);
  std::uint32_t fmSel = 0, crossSel = 0, modSel = 0;
  for (const auto& r : d55.routes) {
    if (r.src == kNodeOP2 && r.dst == kNodeOP1) fmSel = r.id;
    if (r.src == kNodeOP2 && r.dst >= kPortWtX && crossSel == 0 && d55.base[static_cast<size_t>(routeSlot(r.src, r.dst))] < 0.0f) crossSel = r.id;
  }
  for (const auto& r : m64.state.routes)
    if (modSel == 0 && net::MatrixLayout::domainOf(r.dest) == 4) modSel = r.id;
  net::MatrixLayout layout;
  std::string csv = "vue,focus,echelle,facon,mediane_ms,max_ms,n\n";
  struct Verdict {
    double full = 0.0, cached = 0.0;
  };
  std::map<std::string, Verdict> at2;  // médianes à l'échelle 2, par vue et état de focus
  double sumBest2 = 0.0;
  int cases = 0;
  const char* names[3] = {"FM", "CROSS", "MATRICE"};
  for (int view = 0; view < 3; ++view) {
    rig.m->showSubTab(2, view);
    rig.m->refreshLayout();
    settle();
    const auto area = toolContentArea(*rig.m);
    for (const bool focus : {false, true}) {
      auto mock = std::make_unique<MockTool>();
      mock->setLookAndFeel(&rig.m->getLookAndFeel());
      mock->setBounds(area.withZeroOrigin());
      mock->hasTopo = view == 0;
      mock->state.setTabs({"ALL", "ACTIVE", "INACTIVE", view == 2 ? "MODULATED" : "D (T2)"});
      sbd::r2::HudMount m;
      m.flat = true;
      m.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
      m.domain = view == 0 ? sbd::r2::Domain::Fm : (view == 1 ? sbd::r2::Domain::Cross : sbd::r2::Domain::Mod);
      m.title = utf8(view == 0 ? "FM NETWORK  \xc2\xb7  NEURAL" : (view == 1 ? "CROSS NETWORK  \xc2\xb7  NEURAL" : "GLOBAL MOD MATRIX  \xc2\xb7  NEURAL"));
      m.source = "compiled routes (Topology) + depth parameters";
      mock->scene.mount = m;
      mock->scene.build = [&, view, focus](juce::Rectangle<float> a) {
        net::ViewState v;
        v.style = net::LinkStyle::Organic;  // choix C1 du propriétaire
        if (view == 0) {
          if (focus) {
            v.focusKey = kNodeOP2;
            v.focusRoute = fmSel;
          }
          return net::fmScene(a, d55, v);
        }
        if (view == 1) {
          if (focus) {
            v.focusKey = kNodeOP2;
            v.focusRoute = crossSel;
          }
          return net::crossScene(a, d55, v);
        }
        if (focus) {
          v.focusDomain = 4;
          v.focusRoute = modSel;
        }
        return net::matrixScene(a, m64, layout, v);
      };
      mock->layout();
      auto& sc = mock->scene;
      const auto bounds = sc.getLocalBounds();
      for (const float scale : {1.0f, 2.0f}) {
        const int W = juce::roundToInt(static_cast<float>(bounds.getWidth()) * scale), H = juce::roundToInt(static_cast<float>(bounds.getHeight()) * scale);
        juce::Image img(juce::Image::ARGB, W, H, true);
        // (a) dessin complet : monture et scène
        std::vector<double> tf;
        for (int i = 0; i < 33; ++i) {
          juce::Graphics g(img);
          g.addTransform(juce::AffineTransform::scale(scale));
          const auto t0 = juce::Time::getHighResolutionTicks();
          sc.paintEntireComponent(g, true);
          if (i >= 3) tf.push_back(msSince(t0));
        }
        // (b) parties fixes en cache : fond (monture, en-têtes, éventails) et premier plan (nœuds, étiquette)
        juce::Image bg(juce::Image::ARGB, W, H, true), fg(juce::Image::ARGB, W, H, true);
        {
          juce::Graphics g(bg);
          g.addTransform(juce::AffineTransform::scale(scale));
          sbd::r2::paintHudMount(g, bounds, sc.mount);
          net::paintScene(g, sc.scene, net::Layer::Static);
        }
        {
          juce::Graphics g(fg);
          g.addTransform(juce::AffineTransform::scale(scale));
          net::paintScene(g, sc.scene, net::Layer::Nodes);
        }
        std::vector<double> tc;
        const auto dst = bounds.toFloat();
        for (int i = 0; i < 33; ++i) {
          juce::Graphics g(img);
          g.addTransform(juce::AffineTransform::scale(scale));
          const auto t0 = juce::Time::getHighResolutionTicks();
          g.drawImage(bg, dst);
          net::paintScene(g, sc.scene, net::Layer::Links);
          g.drawImage(fg, dst);
          if (i >= 3) tc.push_back(msSince(t0));
        }
        const auto sf = statOf(tf), sca = statOf(tc);
        cases += (sf.n == 30 ? 1 : 0) + (sca.n == 30 ? 1 : 0);
        const std::string key = std::string(names[view]) + (focus ? " focus" : " sans focus");
        for (int k = 0; k < 2; ++k) {
          const auto& st = k == 0 ? sf : sca;
          csv += std::string(names[view]) + "," + (focus ? "oui" : "non") + "," + std::to_string(static_cast<int>(scale)) + "," + (k == 0 ? "complete" : "cache") + "," +
                 juce::String(st.med, 3).toStdString() + "," + juce::String(st.max, 3).toStdString() + "," + std::to_string(st.n) + "\n";
        }
        tk::info("NET-COST %s, echelle %d : complete %.2f ms (max %.2f), parties fixes en cache %.2f ms (max %.2f) ; scene %d x %d", key.c_str(), static_cast<int>(scale), sf.med, sf.max,
                 sca.med, sca.max, bounds.getWidth(), bounds.getHeight());
        if (scale == 2.0f) {
          at2[key] = {sf.med, sca.med};
          if (!focus) sumBest2 += std::min(sf.med, sca.med);
        }
      }
      mock->setLookAndFeel(nullptr);
    }
  }
  chk(cases == 24, "cas mesures " + std::to_string(cases) + " / 24");
  chk(stateOf(*rig.p) == ref, "etat du processeur modifie par la mesure");
  // conclusion NN-25 (budget 2 ms, échelle 2), jugée sous macOS
  int held = 0, heldFull = 0;
  std::string verdict;
  for (const auto& [k, v] : at2) {
    const bool full = v.full <= 2.0, cached = v.cached <= 2.0;
    held += (full || cached) ? 1 : 0;
    heldFull += full ? 1 : 0;
    verdict += (verdict.empty() ? "" : " ; ") + k + " " + juce::String(v.full, 2).toStdString() + " / " + juce::String(v.cached, 2).toStdString() + " ms";
  }
  if (outDir != juce::File()) outDir.getChildFile("f02-pt03-cost.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
#if JUCE_MAC
  const char* platform = "macOS (machine virtuelle de la CI)";
#else
  const char* platform = "Linux (information, rendu logiciel)";
#endif
  tk::result("NET-COST", bad == 0,
             "[PT-03, %s] 24 cas x 30 dessins : %d ; medianes a l'echelle 2, complete / parties fixes en cache : %s ; NN-25 (2 ms) tenu pour %d / 6 cas (dessin complet seul : %d / 6) ; "
             "somme FM + CROSS + matrice sans focus (64 + 55 liaisons, information) %.2f ms ; etat du processeur inchange : %s ; ecarts %d%s%s",
             platform, cases, verdict.c_str(), held, heldFull, sumBest2, stateOf(*rig.p) == ref ? "oui" : "NON", bad, bad > 0 ? " : " : "", detail.c_str());
}

// ============================================================================ F-02b : PT-03, mesure du repli (NET-COST-R)
// Repli de la spécification : liaisons figées dans l'image ; à 30 Hz, seuls les nœuds sont redessinés (zone de découpe =
// réunion des boîtes de nœuds) sur l'image complète de la vue posée dans cette zone.
void testR2FCostFallback() {
  AsyncRig rig;
  if (rig.m == nullptr) {
    tk::result("NET-COST-R", false, "editeur indisponible");
    return;
  }
  int bad = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    if (ok) return;
    ++bad;
    tk::info("NET-COST-R : %s", what.c_str());
    if (detail.size() < 400) detail += (detail.empty() ? "" : " ; ") + what;
  };
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  auto settle = [&] {
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    pumpUntilSentinel(2000);
    for (int i = 0; i < 2; ++i) rig.m->refreshNow();
  };
  rig.configure(1440, 900, false);
  settle();
  buildMockStates(rig, settle);
  chk(rig.m->context().watch.published(), "telemetrie non publiee");
  const auto ref = stateOf(*rig.p);
  const auto d55 = readRoutes(rig);
  const auto m64 = readMatrix(rig);
  std::uint32_t fmSel = 0, crossSel = 0, modSel = 0;
  for (const auto& r : d55.routes) {
    if (r.src == kNodeOP2 && r.dst == kNodeOP1) fmSel = r.id;
    if (r.src == kNodeOP2 && r.dst >= kPortWtX && crossSel == 0 && d55.base[static_cast<size_t>(routeSlot(r.src, r.dst))] < 0.0f) crossSel = r.id;
  }
  for (const auto& r : m64.state.routes)
    if (modSel == 0 && net::MatrixLayout::domainOf(r.dest) == 4) modSel = r.id;
  net::MatrixLayout layout;
  std::string csv = "vue,focus,echelle,noeuds,surface_noeuds_pct,mediane_ms,max_ms,n\n";
  std::string verdict;
  int cases = 0, held = 0;
  const char* names[3] = {"FM", "CROSS", "MATRICE"};
  for (int view = 0; view < 3; ++view) {
    rig.m->showSubTab(2, view);
    rig.m->refreshLayout();
    settle();
    const auto area = toolContentArea(*rig.m);
    for (const bool focus : {false, true}) {
      auto mock = std::make_unique<MockTool>();
      mock->setLookAndFeel(&rig.m->getLookAndFeel());
      mock->setBounds(area.withZeroOrigin());
      mock->hasTopo = view == 0;
      mock->state.setTabs({"ALL", "ACTIVE", "INACTIVE", view == 2 ? "MODULATED" : "D (T2)"});
      sbd::r2::HudMount m;
      m.flat = true;
      m.natures = {sbd::r2::HudNature::State, sbd::r2::HudNature::Base, sbd::r2::HudNature::Eff};
      m.domain = view == 0 ? sbd::r2::Domain::Fm : (view == 1 ? sbd::r2::Domain::Cross : sbd::r2::Domain::Mod);
      m.title = utf8(view == 0 ? "FM NETWORK  \xc2\xb7  NEURAL" : (view == 1 ? "CROSS NETWORK  \xc2\xb7  NEURAL" : "GLOBAL MOD MATRIX  \xc2\xb7  NEURAL"));
      m.source = "compiled routes (Topology) + depth parameters";
      mock->scene.mount = m;
      mock->scene.build = [&, view, focus](juce::Rectangle<float> a) {
        net::ViewState v;
        v.style = net::LinkStyle::Organic;
        if (view == 0) {
          if (focus) {
            v.focusKey = kNodeOP2;
            v.focusRoute = fmSel;
          }
          return net::fmScene(a, d55, v);
        }
        if (view == 1) {
          if (focus) {
            v.focusKey = kNodeOP2;
            v.focusRoute = crossSel;
          }
          return net::crossScene(a, d55, v);
        }
        if (focus) {
          v.focusDomain = 4;
          v.focusRoute = modSel;
        }
        return net::matrixScene(a, m64, layout, v);
      };
      mock->layout();
      auto& sc = mock->scene;
      const auto bounds = sc.getLocalBounds();
      juce::RectangleList<int> nodesArea;
      int nodes = 0;
      for (const auto& n : sc.scene.nodes) {
        if (n.box.isEmpty()) continue;
        nodesArea.add(n.box.expanded(4.0f).getSmallestIntegerContainer().getIntersection(bounds));
        ++nodes;
      }
      nodesArea.consolidate();
      double nodePx = 0.0;
      for (const auto& r : nodesArea) nodePx += static_cast<double>(r.getWidth()) * r.getHeight();
      const double pct = 100.0 * nodePx / std::max(1.0, static_cast<double>(bounds.getWidth()) * bounds.getHeight());
      for (const float scale : {1.0f, 2.0f}) {
        const int W = juce::roundToInt(static_cast<float>(bounds.getWidth()) * scale), H = juce::roundToInt(static_cast<float>(bounds.getHeight()) * scale);
        juce::Image full(juce::Image::ARGB, W, H, true), img(juce::Image::ARGB, W, H, true);
        {
          juce::Graphics g(full);
          g.addTransform(juce::AffineTransform::scale(scale));
          sc.paintEntireComponent(g, true);
        }
        std::vector<double> t;
        const auto dst = bounds.toFloat();
        for (int i = 0; i < 33; ++i) {
          juce::Graphics g(img);
          g.addTransform(juce::AffineTransform::scale(scale));
          g.reduceClipRegion(nodesArea);
          const auto t0 = juce::Time::getHighResolutionTicks();
          g.drawImage(full, dst);
          net::paintScene(g, sc.scene, net::Layer::Nodes);
          if (i >= 3) t.push_back(msSince(t0));
        }
        const auto st = statOf(t);
        cases += st.n == 30 ? 1 : 0;
        const std::string key = std::string(names[view]) + (focus ? " focus" : " sans focus");
        csv += std::string(names[view]) + "," + (focus ? "oui" : "non") + "," + std::to_string(static_cast<int>(scale)) + "," + std::to_string(nodes) + "," +
               juce::String(pct, 1).toStdString() + "," + juce::String(st.med, 3).toStdString() + "," + juce::String(st.max, 3).toStdString() + "," + std::to_string(st.n) + "\n";
        tk::info("NET-COST-R %s, echelle %d : noeuds seuls %.2f ms (max %.2f) ; %d noeuds, %.1f %% de la vue", key.c_str(), static_cast<int>(scale), st.med, st.max, nodes, pct);
        if (scale == 2.0f) {
          held += st.med <= 2.0 ? 1 : 0;
          verdict += (verdict.empty() ? "" : " ; ") + key + " " + juce::String(st.med, 2).toStdString() + " ms";
        }
      }
      mock->setLookAndFeel(nullptr);
    }
  }
  chk(cases == 12, "cas mesures " + std::to_string(cases) + " / 12");
  chk(stateOf(*rig.p) == ref, "etat du processeur modifie par la mesure");
  if (outDir != juce::File()) outDir.getChildFile("f02-pt03-repli.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
#if JUCE_MAC
  const char* platform = "macOS (machine virtuelle de la CI)";
#else
  const char* platform = "Linux (information, rendu logiciel)";
#endif
  tk::result("NET-COST-R", bad == 0,
             "[PT-03 repli, %s] 12 cas x 30 dessins : %d ; liaisons figees, noeuds seuls redessines, medianes a l'echelle 2 : %s ; NN-25 (2 ms) tenu pour %d / 6 cas ; etat du "
             "processeur inchange : %s ; ecarts %d%s%s",
             platform, cases, verdict.c_str(), held, stateOf(*rig.p) == ref ? "oui" : "NON", bad, bad > 0 ? " : " : "", detail.c_str());
}
