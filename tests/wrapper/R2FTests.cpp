// SUBDESTRUCKT — ARCH-UI-04-R2-F : réseaux NEURAL / TABLE (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/F-NEURAL-NETWORK/README.md.
//  ROB-ASYNC  F-00 (PERF-ROB, réserve de B2-07) : les rappels différés de l'éditeur sont exercés en faisant réellement
//             tourner la file de messages de JUCE (témoin posté, file traitée jusqu'à lui), avec contrôles positifs,
//             destruction de l'éditeur avant traitement et concurrence avec une restauration d'état sur un autre thread.
//  (NET-INV  F-01, état « avant » : retiré à F-03a, déclaré ; code dans l'historique, commit 517ef5c)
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
#include "ui/TensorView.h"
#include "ui/Monitors.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Network.h"
#include "SoundTabs.h"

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
    // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off doivent
    // etre dans cette position avec impossibilite de tourner le potard ») : premier NEXUS manipulable (avec Saw, le premier
    // NEXUS, WT X, est OFF et n'ouvre plus de saisie). Critere inchange.
    return firstShowing<ContinuousControl>(*rig.m->currentView(), [](ContinuousControl& c) { return c.isValueEditable(); });
  });
  // R2-K (K-7, déclaré) : le VALUE FIELD n'existait que dans la PERFORMANCE de R2-J ; avec la nouvelle vue en service, il
  // n'existe plus dans le produit (vérifié : aucun VALUE FIELD dans les trois espaces) et ce cas est sans objet
  bool valueFieldInProduct = true;
  {
    AsyncRig probe;
    if (probe.m != nullptr && dynamic_cast<PerfProbe*>(probe.m->currentView()) == nullptr) {
      int found = 0;
      for (int sp = 0; sp < 3; ++sp) {
        probe.m->showSpace(sp);
        probe.m->refreshNow();
        std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
          if (dynamic_cast<ValueField*>(&c) != nullptr) ++found;
          for (auto* ch : c.getChildren()) walk(*ch);
        };
        if (auto* v = probe.m->currentView()) walk(*v);
      }
      valueFieldInProduct = found > 0;
      if (!valueFieldInProduct) tk::info("ROB-ASYNC : VALUE FIELD absent du produit (nouvelle PERFORMANCE de R2-K) : cas (b3) et (c3) sans objet");
    }
  }
  if (valueFieldInProduct)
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

  // ---- (b4) et (c4) : menus différés du son et de TENSOR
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
         // R2-M : la première page du SOUND DESIGN qui montre une SYNAPTIC TRACK (ENGINES dans l'ancienne vue, PROCESS dans
         // la nouvelle : sélecteurs de type des modules)
         SynapticTrack* c = nullptr;
         for (int t = 0; t < rig.m->numTabs(1) && c == nullptr; ++t) {
           rig.m->showSubTab(1, t);
           rig.m->refreshNow();
           c = firstShowing<SynapticTrack>(*rig.m->currentView());
         }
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
         // R2-I (INC-03) : avec trois modes, le sélecteur ne passe plus en liste à ces tailles. Mise en place : le
         // sélecteur est rétréci pour exercer le même chemin (menu asynchrone de la liste R1)
         if (auto* c = firstShowing<ModeSelector>(*rig.m->currentView())) {
           c->setSize(60, c->getHeight());
           if (c->listMode()) {
             leftClick(*c, c->getLocalBounds().getCentre().toFloat());
             return c;
           }
         }
         return nullptr;
       }},
      {"TENSOR EDIT",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubContext(3, 0, 1);
         rig.m->refreshNow();
         auto* view = dynamic_cast<TensorView*>(rig.m->currentView());
         if (!view) return nullptr;
         auto& edit = view->button(TensorCommand::Edit);
         leftClick(edit, edit.getLocalBounds().getCentre().toFloat());
         return edit.pending() ? &edit : nullptr;
       }},
      {"TENSOR Copy / Paste",
       [](AsyncRig& rig) -> juce::Component* {
         rig.m->showSubContext(3, 0, 2);
         rig.m->refreshNow();
         auto* view = dynamic_cast<TensorView*>(rig.m->currentView());
         if (!view) return nullptr;
         auto& edit = view->button(TensorCommand::Edit);
         rightClick(edit, edit.getLocalBounds().getCentre().toFloat());
         return edit.pending() ? &edit : nullptr;
       }},
      // Remise en ordre, phase 3 (retrait partiel déclaré) : le cas « menu de l'éditeur de courbe » visait la courbe des
      // rangées de l'outil MODULATION d'ENGINEERING, supprimé par les décisions du propriétaire du 2026-12-07 (« je valide
      // tous sauf Modulation […] » puis « oui ok je valide ») ; choix du 2026-12-13 : n° 1, puis réponse « Retire » à la
      // question n° 9. Les trois autres menus gardent le critère.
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
      chk(target != nullptr, std::string("(c) ") + mc.tag + " : composant introuvable");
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

  // ---- (b5) et (c5) : vraie requête DIAG, réponse différée sur la file JUCE.
  // Seul le sélecteur de fichier est remplacé. Garder la réponse déjà en file
  // après la destruction du parent et du dialogue, comme dans T5-DIAG.
  struct Answer {
    int selected = 0, delivered = 0, unexpected = 0;
  };
  struct Delayed final : TensorDiagnostic::Dialog {
    explicit Delayed(std::shared_ptr<Answer> a) : answer(std::move(a)) {}
    std::shared_ptr<Answer> answer;
    void select(juce::Component&, std::function<void(juce::File)> f) override {
      ++answer->selected;
      juce::MessageManager::callAsync([a = answer, reply = std::move(f)] {
        ++a->delivered;
        reply(juce::File{});
      });
    }
    void confirm(juce::Component&, const juce::File&, std::function<void(bool)>) override { ++answer->unexpected; }
    void failure(juce::Component&, const juce::String&) override { ++answer->unexpected; }
    void cancel() override {}
  };
  for (bool close : {false, true}) {
    AsyncRig rig;
    chk(rig.m != nullptr, "TENSOR DIAG : editeur absent");
    if (!rig.m) continue;
    rig.m->showSubContext(3, 0, 3);
    rig.m->refreshNow();
    auto* view = dynamic_cast<TensorView*>(rig.m->currentView());
    chk(view != nullptr, "TENSOR DIAG : vue absente");
    if (!view) continue;
    const auto snap = stateOf(*rig.p);
    auto a = std::make_shared<Answer>();
    std::weak_ptr<Answer> witness = a;
    auto diagnostic = std::make_unique<TensorDiagnostic>(rig.m->context(), std::make_unique<Delayed>(a));
    diagnostic->open(*view);
    chk(diagnostic->pending() && a->selected == 1 && a->delivered == 0, "TENSOR DIAG : reponse non differee");
    if (close) {
      diagnostic.reset();
      rig.close();
      chk(!rig.p->getActiveEditor(), "TENSOR DIAG : editeur residuel");
      ++destroyed;
    } else ++positive;
    chk(pumpUntilSentinel(2000, 50), "TENSOR DIAG : pompe");
    chk(a->delivered == 1 && !a->unexpected && (!diagnostic || !diagnostic->pending()) && stateOf(*rig.p) == snap,
        "TENSOR DIAG : reponse, annulation ou etat");
    diagnostic.reset();
    a.reset();
    chk(witness.expired(), "TENSOR DIAG : rappel retenu");
  }

  // ---- (d) concurrence : restauration d'état par le chemin hôte sur un autre thread, éditeur créé et détruit
  int cycles = 0, tensorCycles = 0;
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
    for (int i = 0; i < 40; ++i) {
      std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
      if (auto* m = dynamic_cast<MainEditor*>(ed.get())) {
        m->setBounds(0, 0, 1440, 900);
        host.addAndMakeVisible(*m);
        if (i < 30) m->showSubTab(i % 3, 0);
        else {
          m->showSubContext(3, 0, (i - 30) % 4);
          auto* view = dynamic_cast<TensorView*>(m->currentView());
          if (m->space() == 3 && view && view->tracks().selected() == (i - 30) % 4) ++tensorCycles;
        }
        m->refreshNow();
      }
      chk(pumpUntilSentinel(2000, 30), "(d) pompe avant destruction");
      p->editorBeingDeleted(ed.get());
      ed.reset();
      chk(pumpUntilSentinel(2000, 10) && p->getActiveEditor() == nullptr, "(d) pompe ou editeur residuel");
      ++cycles;
    }
    stop.store(true);
    worker.join();
    workerDone = true;
    host.removeFromDesktop();
    chk(cycles == 40 && tensorCycles == 10 && restores.load() > 0 && stateOf(*p) == blob, "(d) " + std::to_string(cycles) + " cycles, " + std::to_string(restores.load()) + " restaurations");
    pumpUntilSentinel(2000, 50);
  }
  chk(workerDone, "(d) second thread non termine");

  tk::result("ROB-ASYNC", bad == 0 && pumpOk,
             "file de messages reellement traitee (temoin) : %s ; controles positifs %d (liste des presets mise a jour par le rappel seulement apres traitement ; champ de saisie NEXUS et VALUE FIELD "
             "retire apres traitement ; %d menus ouverts puis fermes sans ecriture) ; destructions avant traitement %d (etat du processeur inchange, aucun menu restant) ; concurrence : %d cycles (dont %d TENSOR) "
             "editeur pendant des restaurations d'etat sur un autre thread ; %d verifications, ecarts %d%s%s",
             pumpOk ? "oui" : "NON", positive, menusOpened, destroyed, cycles, tensorCycles, checks, bad, bad > 0 ? " : " : "", detail.c_str());
}

// R2-F (F-03c, déclaré) : les tests du prototype (NET-MOCK, NET-COST, NET-COST-R, F-02) sont retirés de la barrière et
// des sources ; les trois réseaux ont leur mesure de production (FA-*, FB-*, FC-*). Protocoles et résultats : README de
// F-NEURAL-NETWORK et preuves des runs 77 à 82 ; code dans l'historique (commit 5ccf965 et suivants).
