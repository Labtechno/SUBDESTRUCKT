// SUBDESTRUCKT — R2-S (étape 7, ENGINEERING, A-10, INC-14) : bancs de la nouvelle ENGINEERING (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure (docs/ARCH-UI-04-R2/S-ENGINEERING/CAHIER-DES-CHARGES.md §4, validé par le propriétaire
// le 2026-12-05 à 12 h 15). La nouvelle ENGINEERING est en service (décision du 2026-12-05 à 15 h 53) ; l'ancienne a été
// retirée du code (ménage du code, même jour) : S-SAME-01 compare avec l'inventaire figé juste avant ce retrait.
//  S-TAB-01   une rangée de 6 onglets ; les 10 adresses d'outil ouvrent la bonne page et la bonne section
//  S-SAME-01  chaque commande des 10 outils existe toujours, même identifiant, même action (inventaire avant / après)
//  S-FIT-01   SETUP et TOOLS sans chevauchement ni débordement ; à 1440 x 900 (zooms 75 et 100 %) sans défilement
//             (TOOLS : défilement admis à 1440 x 900, décision du propriétaire du 2026-12-13)
//  S-TXT-01   aucun nom interne ni mot de la liste de jargon dans les textes visibles d'ENGINEERING et de l'Inspector
//  S-KEY-01   ordre de tabulation de SETUP et de TOOLS : de haut en bas, section par section ; focus visible
//  S-COST-01  dessin de SETUP et de TOOLS : 2 ms au plus (médiane de 31)
//  S-DIAG-01  (ajouté après l'essai dans Reason du 2026-12-05, défaut D-S-2, avant la mesure de la correction) :
//             DIAGNOSTICS aux tailles de référence : aucune valeur coupée, valeurs réelles et valeurs les plus longues
//             (version d'une construction réelle, 192 kHz, charge à 100 %, coûts de dessin à 999,99 ms, compteurs à 7 chiffres)
//  S-PAINT-01 (ajouté après l'essai dans Reason du 2026-12-05, défaut D-S-1, avant la mesure de la correction) :
//             changement de page par les onglets : tout ce qui change à l'écran est invalidé (rendu partiel des zones
//             invalidées sur l'image d'avant = rendu complet d'après, au pixel près)
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/MainEditor.h"
#include "ui/Views.h"

#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif
#if !JUCE_MAC
namespace juce::detail {
bool dispatchNextMessageOnSystemQueue(bool returnIfNoPendingMessages);
}  // namespace juce::detail
#endif

using namespace sbd;
using namespace sbd::ui;

namespace {

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

double nowMs() { return juce::Time::getMillisecondCounterHiRes(); }

// éditeur sur le bureau (comme dans un hôte)
struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  explicit Rig(int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, w, h);
    m->setBounds(0, 0, w, h);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
    m->setInspectorOpen(false);
    m->showSubTab(2, 0);
    settle();
  }
  ~Rig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  void settle(int n = 4) {
    for (int i = 0; i < n; ++i) m->refreshNow();
  }
  void size(int w, int h) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->refreshLayout();
    settle();
  }
  void open(int tool) {
    m->showSubTab(2, tool);
    m->refreshLayout();
    settle(3);
  }
};

}  // namespace

// captures des pages SETUP et TOOLS (aucun test)
void captureS7(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  auto save = [&](juce::Component& c, const juce::String& name) {
    const auto img = c.createComponentSnapshot(c.getLocalBounds(), true, 1.0f);
    juce::File f = out.getChildFile(name);
    f.deleteFile();
    juce::FileOutputStream os(f);
    juce::PNGImageFormat png;
    if (os.openedOk()) png.writeImageToStream(img, os);
    std::printf("capture %s\n", f.getFullPathName().toRawUTF8());
  };
  Rig rig;
  if (rig.m == nullptr) return;
  struct Shot {
    int w, h;
    bool insp;
    const char* tag;
  } shots[] = {{1440, 900, false, "1440x900"}, {1440, 900, true, "1440x900-inspector"}, {1180, 760, false, "1180x760"}};
  for (const auto& s : shots) {
    rig.size(s.w, s.h);
    rig.m->setInspectorOpen(s.insp);
    rig.m->refreshLayout();
    for (int tool : {5, 8, 0}) {
      rig.open(tool);
      save(*rig.m, juce::String("s7-") + (tool == 5 ? "setup" : tool == 8 ? "tools" : "fm") + "-" + s.tag + ".png");
    }
  }
}

namespace {

// commandes montrées d'une page : paramètre, identifiant, ou genre + texte (renommages validés le 2026-12-05 à 12 h 15)
std::string commandKey(juce::Component& c) {
  static const std::map<std::string, std::string> renamed = {{"LEARN TARGET", "LEARN"}, {"COMMIT", "KEEP"}, {"RESET", "BACK TO START"}, {"CAPTURE", "CAPTURE NOW"}};
  if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && b->boundId() != ParamId::Count) return "param:" + std::string(paramSpec(b->boundId()).stableId);
  const auto id = c.getComponentID().toStdString();
  const bool interactive = dynamic_cast<juce::Button*>(&c) != nullptr || dynamic_cast<juce::ComboBox*>(&c) != nullptr || dynamic_cast<juce::Slider*>(&c) != nullptr ||
                           dynamic_cast<juce::TextEditor*>(&c) != nullptr || dynamic_cast<BoundControl*>(&c) != nullptr;
  if (!interactive) return {};
  if (!id.empty()) return "id:" + id;
  if (auto* cb = dynamic_cast<juce::ComboBox*>(&c)) return "list:" + (cb->getTitle().isNotEmpty() ? cb->getTitle() : cb->getItemText(0)).toStdString();
  if (auto* sl = dynamic_cast<juce::Slider*>(&c)) return "slider:" + sl->getTitle().toStdString();
  if (auto* te = dynamic_cast<juce::TextEditor*>(&c)) return "field:" + te->getTextToShowWhenEmpty().toStdString();
  if (auto* bt = dynamic_cast<juce::Button*>(&c)) {
    auto t = bt->getButtonText().toStdString();
    if (auto it = renamed.find(t); it != renamed.end()) t = it->second;
    return "button:" + t;
  }
  return {};
}

std::multiset<std::string> inventory(Rig& rig, int tool) {
  rig.open(tool);
  std::multiset<std::string> out;
  if (auto* v = rig.m->currentView())
    walk(*v, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      if (auto k = commandKey(c); !k.empty()) out.insert(k);
    });
  return out;
}

juce::Viewport* outerViewport(juce::Component* view) {
  for (auto* a = view != nullptr ? view->getParentComponent() : nullptr; a != nullptr; a = a->getParentComponent())
    if (auto* vp = dynamic_cast<juce::Viewport*>(a)) return vp;
  return nullptr;
}

}  // namespace

// ---------------------------------------------------------------- S-TAB-01
void testS7Tab01() {
  int bad = 0, checks = 0;
  std::string first;
  auto expect = [&](bool ok, const std::string& what) {
    ++checks;
    if (!ok && bad++ == 0) first = what;
  };
  Rig rig;
  if (rig.m == nullptr) {
    tk::result("S-TAB-01", false, "editeur introuvable");
    return;
  }
  TabStrip* pages = nullptr;
  TabStrip* tools = nullptr;
  rig.open(0);
  walk(*rig.m->currentView(), [&](juce::Component& c) {
    if (c.getComponentID() == "eng.groups") pages = dynamic_cast<TabStrip*>(&c);
    if (c.getComponentID() == "eng.tools") tools = dynamic_cast<TabStrip*>(&c);
  });
  // Remise en ordre, phase 3 (adaptation declaree) : decisions du proprietaire du 2026-12-07, « je valide tous sauf
  // Modulation , je me demande si il ne faudrait pas supprimer cet onglet ? c'est un doublon ave cmodulation dans sound
  // design non ? » puis « oui ok je valide » (ENGINEERING passe a cinq onglets ; l'adresse 2, ancien MODULATION, ouvre
  // SOUND DESIGN › MATRIX).
  static const char* names[5] = {"FM NETWORK", "CROSS NETWORK", "BANK LAB", "SETUP", "TOOLS"};
  expect(pages != nullptr && pages->count() == 5, "rangee de 5 onglets");
  if (pages != nullptr && pages->count() == 5)
    for (int k = 0; k < 5; ++k) expect(pages->name(k) == names[k], std::string("onglet ") + names[k]);
  expect(tools == nullptr || !tools->isShowing(), "rangee des outils cachee");
  // une adresse d'outil ouvre sa page ; son contenu est montre (adresse 2 : SOUND DESIGN › MATRIX)
  static const int pageOf[10] = {0, 1, -1, 2, 3, 3, 4, 3, 4, 3};
  // phase 3 : l'integration du Random des liaisons (decision du 2026-12-07, `8365124`) a donne un identifiant de composant
  // au bouton RANDOMIZE ; son texte et son action sont inchanges
  static const char* marker[10] = {"", "", "", "", "param:voice.mode", "list:Presets", "id:eng.random.randomize", "button:LEARN", "id:action:eng.diag.reactive", "id:action:eng.captures.now"};
  for (int t = 0; t < 10; ++t) {
    const auto inv = inventory(rig, t);
    auto* v = dynamic_cast<SpaceView*>(rig.m->currentView());
    if (pageOf[t] < 0) {  // adresse 2 : MATRIX du SOUND DESIGN
      expect(rig.m->space() == 1 && v != nullptr && rig.m->contextName(1, v->currentTab(), 0).contains("MATRIX"), "adresse 2 : SOUND DESIGN > MATRIX");
      rig.m->showSubTab(2, 0);
      rig.settle(2);
      continue;
    }
    expect(v != nullptr && rig.m->space() == 2 && v->currentTab() == t, "adresse " + std::to_string(t) + " gardee");
    expect(pages != nullptr && pages->current() == pageOf[t], "adresse " + std::to_string(t) + " : page " + std::to_string(pageOf[t]));
    if (*marker[t] != 0) expect(inv.count(marker[t]) > 0, "adresse " + std::to_string(t) + " : " + marker[t] + " montre");
    if (pageOf[t] == 3)  // SETUP : les quatre anciens outils sont montres ensemble
      for (const char* m : {"param:voice.mode", "list:Presets", "button:LEARN", "id:action:eng.captures.now"}) expect(inv.count(m) > 0, std::string("SETUP montre ") + m);
    if (pageOf[t] == 4)
      for (const char* m : {"id:eng.random.randomize", "id:action:eng.diag.reactive"}) expect(inv.count(m) > 0, std::string("TOOLS montre ") + m);
  }
  // clic sur un onglet : la page s'ouvre (SETUP puis TOOLS, puis retour a FM NETWORK)
  if (pages != nullptr && pages->onChange) {
    for (int p : {3, 4, 0}) {
      pages->onChange(p);
      rig.m->refreshLayout();
      rig.settle(2);
      auto* v = dynamic_cast<SpaceView*>(rig.m->currentView());
      expect(v != nullptr && pageOf[v->currentTab()] == p, "clic sur l'onglet " + std::to_string(p));
    }
  }
  TK_CHECK(bad == 0);
  tk::result("S-TAB-01", bad == 0, "%d verifications : rangee de 5 onglets (FM NETWORK, CROSS NETWORK, BANK LAB, SETUP, TOOLS ; decision du 2026-12-07), 10 adresses d'outil -> page et contenu (adresse 2 : SOUND DESIGN > MATRIX), clics sur les onglets ; ecarts %d%s%s",
             checks, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- S-SAME-01
void testS7Same01() {
  // avant : inventaire de l'ancienne ENGINEERING (10 outils), figé juste avant le retrait de son code (ménage du code du
  // 2026-12-05) ; une clé par ligne, répétitions gardées
  std::multiset<std::string> before, after;
  {
    juce::StringArray lines;
    lines.addLines(juce::File::getCurrentWorkingDirectory().getChildFile("docs/ARCH-UI-04-R2/S-ENGINEERING/S-INVENTAIRE-AVANT.txt").loadFileAsString());
    for (const auto& l : lines)
      if (l.isNotEmpty()) before.insert(l.toStdString());
  }
  {
    Rig rig;
    if (rig.m != nullptr)
      for (int page : {0, 1, 2, 3, 4, 6}) {  // une adresse par page
        const auto inv = inventory(rig, page);
        after.insert(inv.begin(), inv.end());
      }
  }
  std::vector<std::string> missing, extra;
  std::set_difference(before.begin(), before.end(), after.begin(), after.end(), std::back_inserter(missing));
  std::set_difference(after.begin(), after.end(), before.begin(), before.end(), std::back_inserter(extra));
  // ajout déclaré : HELP LANGUAGE (R2-P, validé le 2026-12-05 ; montré avec les bulles d'aide, en service depuis le
  // 2026-12-05 à 19 h 50) n'était pas dans l'inventaire de l'ancienne ENGINEERING ; il doit être présent, une fois
  int added = 0;
  extra.erase(std::remove_if(extra.begin(), extra.end(), [&added](const std::string& k) { return k == "id:action:eng.diag.help_language" && ++added == 1; }), extra.end());
  // Remise en ordre, phase 3 (adaptation déclarée, REMISE-EN-ORDRE-CI.md) : écarts expliqués par des décisions datées du
  // propriétaire ; chaque écart déclaré doit être observé exactement, tout autre écart reste un échec.
  const auto takeOne = [](std::vector<std::string>& v, const std::string& k) {
    const auto it = std::find(v.begin(), v.end(), k);
    if (it == v.end()) return false;
    v.erase(it);
    return true;
  };
  // (1) même commande, même action, nouvelle clé : six commandes du Random repérées par leur identifiant de composant depuis
  // le Random des liaisons (décision du 2026-12-07, « j'aimerais aussi avec une option qui permet du ramdom sur les liasons ,
  // que me propose tu ? » puis « je valide », `8365124`) ; adresse 2, ancien MODULATION, reportée sur SOUND DESIGN › MATRIX
  // (décisions du 2026-12-07, « je valide tous sauf Modulation […] » puis « oui ok je valide » ; choix du 2026-12-13 à
  // 14 h 23, « A — Reporter sur MATRIX ce qui y a un équivalent, et retirer le reste en citant votre décision du 7 décembre ») :
  // le filtre et l'ajout de liaison de l'ancien outil sont ceux de MATRIX
  static const std::pair<const char*, const char*> renamedKeys[] = {
      {"button:RANDOMIZE", "id:eng.random.randomize"}, {"button:MUTATE", "id:eng.random.mutate"},     {"button:EVOLVE", "id:eng.random.evolve"},
      {"button:STOP", "id:eng.random.stop"},           {"list:Profile", "id:eng.random.profile"},     {"slider:Intensity", "id:eng.random.intensity"},
      {"field:Filter source / dest\xe2\x80\xa6", "field:Filter source / dest..."},};
  // (2) commande retirée : la famille Topology du Random, remplacée par le Random des liaisons (même décision du 2026-12-07)
  static const char* removedKeys[] = {"button:Topology","id:action:eng.view.link"};
  // (3) commandes ajoutées : MATRIX (maquettes validées le 2026-12-07 : cartes, TABLE, recherche et filtres, éditeur
  // avancé) ; filtres ALL / CONNECTED / FREE / LOOPS de FM NETWORK et de CROSS NETWORK (maquettes ENGINEERING validées le
  // 2026-12-07) ; Random des liaisons et protection des délais (2026-12-07), diagnostics repliés (FM-RANDOM-2026-12-07.md),
  // Random contextuel et changement de table d'onde (demande validée du 2026-12-08, RANDOM-CONTEXTUEL.md)
  static const char* addedKeys[] = {"button:ALL", "button:ACTIVE", "button:INACTIVE", "button:MODULATED",
                                    "id:mx.0", "id:mx.1", "id:mx.2", "id:mx.3", "id:mx.4", "id:mx.5", "id:mx.6", "id:mx.7", "id:mx.8", "id:mx.9", "id:mx.10", "id:mx.11", "id:mx.12", "id:mx.13", "id:mx.14", "id:mx.15", "id:mx.16", "id:mx.17", "id:mx.18", "id:mx.19",
                                    "button:ALL", "button:CONNECTED", "button:FREE", "button:LOOPS", "button:ALL", "button:CONNECTED", "button:FREE", "button:LOOPS",
                                    "id:eng.random.links", "id:eng.random.links.fm", "id:eng.random.links.cross", "id:eng.random.links.modulation",
                                    "id:eng.random.links.mode", "id:eng.random.envelope_delays", "id:eng.random.diagnostics_toggle", "id:eng.random.contextual",
                                    "id:eng.random.wavetable_bank"};
  int renamedSeen = 0, removedSeen = 0, addedSeen = 0;
  for (const auto& [from, to] : renamedKeys)
    if (std::find(missing.begin(), missing.end(), from) != missing.end() && std::find(extra.begin(), extra.end(), to) != extra.end()) {
      takeOne(missing, from);
      takeOne(extra, to);
      ++renamedSeen;
    }
  for (const char* k : removedKeys) removedSeen += takeOne(missing, k) ? 1 : 0;
  for (const char* k : addedKeys) addedSeen += takeOne(extra, k) ? 1 : 0;
  const int renamedN = static_cast<int>(std::size(renamedKeys)), removedN = static_cast<int>(std::size(removedKeys)), addedN = static_cast<int>(std::size(addedKeys));
  for (const auto& k : missing) tk::info("S-SAME-01 : disparue, non declaree : %s", k.c_str());
  for (const auto& k : extra) tk::info("S-SAME-01 : en plus, non declaree : %s", k.c_str());
  const bool ok = !before.empty() && missing.empty() && extra.empty() && added == 1 && renamedSeen == renamedN && removedSeen == removedN && addedSeen == addedN;
  TK_CHECK(ok);
  tk::result("S-SAME-01", ok, "commandes des 10 outils : avant %d, apres %d ; ecarts declares (decisions des 2026-12-07 et 2026-12-08, adresse 2 reportee sur MATRIX) : cles changees %d / %d, retiree %d / %d, ajoutees %d / %d ; "
             "non declarees : disparues %d%s%s, en plus %d%s%s (renommages valides : LEARN, KEEP, BACK TO START, CAPTURE NOW ; ajout declare : HELP LANGUAGE %d / 1)",
             static_cast<int>(before.size()), static_cast<int>(after.size()), renamedSeen, renamedN, removedSeen, removedN, addedSeen, addedN, static_cast<int>(missing.size()),
             missing.empty() ? "" : " premiere ", missing.empty() ? "" : missing.front().c_str(), static_cast<int>(extra.size()), extra.empty() ? "" : " premiere ",
             extra.empty() ? "" : extra.front().c_str(), added);
}

// ---------------------------------------------------------------- S-FIT-01
void testS7Fit01() {
  int bad = 0, cases = 0, scrolled = 0, tools1440 = 0;
  std::string first;
  Rig rig;
  if (rig.m == nullptr) {
    tk::result("S-FIT-01", false, "editeur introuvable");
    return;
  }
  struct Case {
    int w, h;
    bool insp;
    int zoom;
    bool noScroll;
  } cs[] = {{1440, 900, false, 100, true}, {1440, 900, true, 100, true}, {1440, 900, false, 75, true}, {1440, 900, true, 75, true},
            {1180, 760, false, 100, false}, {1180, 760, true, 100, false}, {960, 640, false, 100, false}, {960, 640, true, 100, false}};
  for (const auto& c : cs)
    for (int tool : {5, 8}) {
      ++cases;
      rig.size(c.w, c.h);
      rig.m->setZoomPercent(c.zoom);
      rig.m->setInspectorOpen(c.insp);
      rig.m->refreshLayout();
      rig.open(tool);
      auto* view = rig.m->currentView();
      auto* sv = dynamic_cast<SpaceView*>(view);
      const std::string where = std::to_string(c.w) + "x" + std::to_string(c.h) + (c.insp ? " Inspector" : "") + " zoom " + std::to_string(c.zoom) + (tool == 5 ? " SETUP" : " TOOLS");
      if (view == nullptr || sv == nullptr) {
        ++bad;
        continue;
      }
      std::vector<juce::Component*> kids;
      for (auto* k : view->getChildren())  // le message d'une liste vide est posé dans le cadre de sa liste (E-05)
        if (k->isVisible() && !k->getBounds().isEmpty() && k->getComponentID() != "eng.empty") kids.push_back(k);
      // Remise en ordre, phase 3 (correction du banc, déclarée) : depuis l'alignement sur les maquettes validées le 2026-12-07
      // (658ad30), l'aide de TUNING (« CUSTOM uses the note offsets below. ») est posée dans la plaque TUNING, entre ses
      // commandes. Un texte statique posé sur une plaque n'est un chevauchement que s'il couvre l'une des commandes montrées
      // de cette plaque ; les autres paires gardent le critère tel quel.
      auto overlapping = [&](juce::Component* a, juce::Component* b) {
        if (!a->getBounds().intersects(b->getBounds())) return false;
        auto* label = dynamic_cast<juce::Label*>(a) != nullptr ? a : (dynamic_cast<juce::Label*>(b) != nullptr ? b : nullptr);
        auto* plate = label == a ? b : a;
        if (label == nullptr || dynamic_cast<juce::Label*>(plate) != nullptr || !plate->getBounds().contains(label->getBounds())) return true;
        bool covers = false;
        walk(*plate, [&](juce::Component& c) {
          if (&c != plate && c.isShowing() && commandKey(c).size() > 0 && view->getLocalArea(&c, c.getLocalBounds()).intersects(label->getBounds())) covers = true;
        });
        return covers;
      };
      for (size_t i = 0; i < kids.size(); ++i) {
        if (!view->getLocalBounds().contains(kids[i]->getBounds())) {
          if (bad++ == 0) first = where + " : hors de la vue " + kids[i]->getComponentID().toStdString() + " " + kids[i]->getTitle().toStdString();
        }
        for (size_t j = i + 1; j < kids.size(); ++j)
          if (overlapping(kids[i], kids[j]) && (bad < 8 ? (tk::info("S-FIT-01 : %s : %s/%s x %s/%s", where.c_str(), kids[i]->getComponentID().toRawUTF8(),
                                                                                              kids[i]->getTitle().toRawUTF8(), kids[j]->getComponentID().toRawUTF8(), kids[j]->getTitle().toRawUTF8()), true) : true) && bad++ == 0)
            first = where + " : " + kids[i]->getComponentID().toStdString() + "/" + kids[i]->getTitle().toStdString() + " x " + kids[j]->getComponentID().toStdString() + "/" +
                    kids[j]->getTitle().toStdString();
      }
      auto* vp = outerViewport(view);
      const bool scrolls = vp != nullptr && view->getHeight() > vp->getMaximumVisibleHeight();
      scrolled += scrolls ? 1 : 0;
      // Remise en ordre, phase 3 (retrait partiel déclaré) : décision du propriétaire du 2026-12-13 à 14 h 23 (« B — Accepter
      // le défilement de TOOLS ») ; TOOLS peut défiler à 1440 x 900 (relevé), SETUP garde le critère
      if (c.noScroll && tool == 8) {
        tools1440 += scrolls ? 1 : 0;
      } else if (c.noScroll && scrolls && bad++ == 0) {
        first = where + " : la page defile";
      }
      if (view->getHeight() < sv->minimumHeightFor(view->getWidth()) && bad++ == 0) first = where + " : vue plus basse que sa hauteur necessaire";
    }
  rig.m->setZoomPercent(100);
  TK_CHECK(bad == 0);
  tk::result("S-FIT-01", bad == 0, "SETUP et TOOLS, %d cas (1440 x 900 zooms 75 et 100 %%, 1180 x 760, 960 x 640, Inspector ferme ou ouvert) : chevauchements, debordements ou defilement de SETUP a 1440 x 900 %d ; "
             "TOOLS a 1440 x 900 (defilement admis, decision du 2026-12-13) : %d cas sur 4 defilent (releve) ; defilement, toutes tailles : %d cas%s%s",
             cases, bad, tools1440, scrolled, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- S-TXT-01
void testS7Txt01() {
  static const char* banned[] = {"StableModRouteID", "published sources", "(validated, Undo)", "not saved in the preset", "per-user", "reserved CCs", "autonomous armings",
                                 "(wt.", "wt.x", "Learning:", "assignment(s)", "Evolve counters", "(unchanged)", "R2 CAPTURES", "AND authorized", "factory:", ".sdwt",
                                 "user banks", "parameter(s)", "Inspector \xe2\x80\xba Randomize lock", "T2 (D)", "Thiran", "engine Fs", "Non-finite", "Guard +30",
                                 "PM bound", "ELP +24", "TA log", "generation ", "source=", "decimated", "STABLE ID", "StableID", "RATES:", "path       ",
                                 "COMMIT", "LEARN TARGET"};
  int texts = 0, bad = 0;
  std::string first;
  auto scan = [&](const juce::String& s, const std::string& where) {
    if (s.isEmpty()) return;
    ++texts;
    for (const char* w : banned)
      if (s.contains(juce::String::fromUTF8(w))) {
        if (bad < 12) tk::info("S-TXT-01 : %s : %s dans \"%s\"", where.c_str(), w, s.substring(0, 120).toRawUTF8());
        if (bad++ == 0) first = where + " : " + w + " dans \"" + s.substring(0, 90).toStdString() + "\"";
      }
  };
  Rig rig;
  if (rig.m == nullptr) {
    tk::result("S-TXT-01", false, "editeur introuvable");
    return;
  }
  rig.m->setInspectorOpen(true);
  rig.m->refreshLayout();
  // défaut D-S-3 (trouvé pendant la phase S-4, 2026-12-05) : la liste des destinations de MODULATION › TABLE montrait
  // l'identifiant interne (« WT X  (wt.x) ») ; le relevé, fait sans liaison et sur les vues par défaut, ne la voyait pas.
  // Relevé renforcé avant la correction : une liaison de modulation, et la vue TABLE des trois outils réseau en plus
  {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.3f;
    rig.p->modAdd(r);
    rig.m->refreshNow();
  }
  static const char* pageName[6] = {"FM NETWORK", "CROSS NETWORK", "MODULATION", "BANK LAB", "SETUP", "TOOLS"};
  const int tools[6] = {0, 1, 2, 3, 4, 6};
  for (int pass = 0; pass < 9; ++pass) {
    const int p = pass < 6 ? pass : pass - 6;  // passes 6 à 8 : vues TABLE de FM NETWORK, CROSS NETWORK et MODULATION
    rig.open(tools[p]);
    if (pass >= 6) {
      rig.m->showSubContext(2, tools[p], 1);
      rig.m->refreshLayout();
      for (int k = 0; k < 4; ++k) rig.m->refreshNow();
      rig.m->refreshLayout();
    }
    walk(*rig.m, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      const std::string where = std::string(pageName[p]) + (pass >= 6 ? " / TABLE" : "");
      if (auto* l = dynamic_cast<juce::Label*>(&c)) scan(l->getText(), where);
      if (auto* b = dynamic_cast<juce::Button*>(&c)) scan(b->getButtonText(), where);
      if (auto* cb = dynamic_cast<juce::ComboBox*>(&c)) {
        scan(cb->getText(), where);
        for (int i = 0; i < cb->getNumItems(); ++i) scan(cb->getItemText(i), where);
      }
      if (auto* te = dynamic_cast<juce::TextEditor*>(&c)) scan(te->getTextToShowWhenEmpty(), where);
      // infobulles : remplacées par les bulles d'aide (phase S-4, reste de R2-P), hors de ce critère
      scan(c.getTitle(), where + " (titre)");
      if (auto* h = dynamic_cast<HudDisplay*>(&c)) {
        scan(h->data().title, where + " (afficheur)");
        scan(h->data().source, where + " (afficheur)");
        for (const auto& r : h->data().rows) {
          scan(r.key, where + " (afficheur)");
          scan(r.value, where + " (afficheur)");
        }
      }
    });
    if (pass >= 6) rig.m->showSubContext(2, tools[p], 0);
  }
  TK_CHECK(bad == 0);
  tk::result("S-TXT-01", bad == 0, "%d textes visibles des 6 pages d'ENGINEERING (vues TABLE des outils reseau comprises, une liaison de modulation) et de l'Inspector examines (libelles, boutons, listes, champs, titres, afficheurs ; infobulles : avec les bulles d'aide) : mots de jargon %d%s%s",
             texts, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- S-KEY-01
void testS7Key01() {
  int bad = 0, steps = 0, diff = 0;
  std::string first;
  Rig rig;
  if (rig.m == nullptr) {
    tk::result("S-KEY-01", false, "editeur introuvable");
    return;
  }
  for (int tool : {5, 8}) {
    rig.open(tool);
    auto* view = rig.m->currentView();
    // sections dans l'ordre de lecture : rectangles des plaques (titres des sections montrés)
    std::vector<juce::Rectangle<int>> plates;
    walk(*view, [&](juce::Component& c) {
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && l->isShowing() && l->getParentComponent() == view)
        for (const char* t : {"VOICE", "TUNING", "PRESETS", "MIDI LEARN", "CAPTURES", "RANDOMIZE", "DIAGNOSTICS"})
          if (l->getText() == t) plates.push_back(l->getBounds());
    });
    std::sort(plates.begin(), plates.end(), [](auto a, auto b) { return a.getY() < b.getY(); });
    auto sectionOf = [&](juce::Component& c) {  // colonne : le titre le plus à droite qui commence avant la commande ; puis le plus proche au-dessus
      const auto p = view->getLocalArea(&c, c.getLocalBounds()).getCentre();
      int col = -1;
      for (const auto& t : plates)
        if (t.getX() <= p.x + 4) col = std::max(col, t.getX());
      int best = -1, bestY = -1;
      for (size_t k = 0; k < plates.size(); ++k)
        if (plates[k].getX() == col && plates[k].getY() <= p.y && plates[k].getY() > bestY) best = static_cast<int>(k), bestY = plates[k].getY();
      return best;
    };
    // ordre de tabulation de la page (traverseur du clavier de JUCE), commandes montrées seulement
    std::vector<juce::Component*> order;
    if (auto trav = view->createKeyboardFocusTraverser())
      for (auto* c : trav->getAllComponents(view))
        if (c->isShowing() && view->isParentOf(c) && commandKey(*c).size() > 0) order.push_back(c);
    // une section n'est jamais reprise après l'avoir quittée (de haut en bas, section par section)
    std::set<int> done;
    int cur = -2;
    for (auto* c : order) {
      ++steps;
      const int s = sectionOf(*c);
      if (std::getenv("SBD_S7_KEYTRACE") != nullptr) std::printf("  ordre %s : %s -> section %d\n", tool == 5 ? "SETUP" : "TOOLS", commandKey(*c).c_str(), s);
      if (s == cur) continue;
      if (done.count(s) > 0 && bad++ == 0) first = std::string(tool == 5 ? "SETUP" : "TOOLS") + " : section reprise apres l'avoir quittee (" + commandKey(*c) + ")";
      if (cur != -2) done.insert(cur);
      cur = s;
    }
    // focus visible : une commande au clavier se dessine autrement
    if (!order.empty()) {
      auto* c = order.front();
      focusvis::shown() = false;
      const auto off = c->createComponentSnapshot(c->getLocalBounds(), true, 1.0f);
      focusNoteKeyboard();
      c->grabKeyboardFocus();
      const auto on = c->createComponentSnapshot(c->getLocalBounds(), true, 1.0f);
      int d = 0;
      for (int y = 0; y < std::min(off.getHeight(), on.getHeight()); ++y)
        for (int x = 0; x < std::min(off.getWidth(), on.getWidth()); ++x) d += off.getPixelAt(x, y) != on.getPixelAt(x, y) ? 1 : 0;
      diff += d;
      if (d < 20 && bad++ == 0) first = std::string(tool == 5 ? "SETUP" : "TOOLS") + " : focus invisible sur " + commandKey(*c);
      focusvis::shown() = false;
    }
  }
  TK_CHECK(bad == 0);
  tk::result("S-KEY-01", bad == 0, "SETUP et TOOLS : %d pas de tabulation, aucune section reprise apres l'avoir quittee, focus visible (%d pixels changes) ; ecarts %d%s%s", steps, diff,
             bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- S-COST-01
void testS7Cost01() {
  Rig rig;
  if (rig.m == nullptr) {
    tk::result("S-COST-01", false, "editeur introuvable");
    return;
  }
  double worst = 0.0;
  juce::String detail;
  for (int tool : {5, 8}) {
    rig.open(tool);
    auto* view = rig.m->currentView();
    juce::Image img(juce::Image::ARGB, std::max(1, view->getWidth()), std::max(1, view->getHeight()), true);
    for (int i = 0; i < 3; ++i) {
      juce::Graphics g(img);
      view->paintEntireComponent(g, true);
    }
    std::vector<double> t;
    for (int i = 0; i < 31; ++i) {
      const double t0 = nowMs();
      {
        juce::Graphics g(img);
        view->paintEntireComponent(g, true);
      }
      t.push_back(nowMs() - t0);
    }
    std::sort(t.begin(), t.end());
    const double med = t[t.size() / 2];
    if (std::getenv("SBD_S7_PROFILE") != nullptr) {  // mise au point : coût de chaque enfant de la vue
      for (auto* c : view->getChildren()) {
        if (!c->isVisible() || c->getWidth() <= 0 || c->getHeight() <= 0) continue;
        juce::Image im(juce::Image::ARGB, c->getWidth(), c->getHeight(), true);
        const double t0 = nowMs();
        for (int i = 0; i < 10; ++i) {
          juce::Graphics g(im);
          c->paintEntireComponent(g, true);
        }
        const double dt = (nowMs() - t0) / 10.0;
        if (dt > 0.05) std::printf("  profil %-34s %-28s %dx%d %.3f ms\n", c->getComponentID().toRawUTF8(), c->getTitle().substring(0, 28).toRawUTF8(), c->getWidth(), c->getHeight(), dt);
      }
      juce::Image im(juce::Image::ARGB, view->getWidth(), view->getHeight(), true);
      const double t0 = nowMs();
      for (int i = 0; i < 10; ++i) {
        juce::Graphics g(im);
        view->paint(g);
      }
      std::printf("  profil vue seule %.3f ms\n", (nowMs() - t0) / 10.0);
    }
    worst = std::max(worst, med);
    detail << (tool == 5 ? "SETUP " : "  TOOLS ") << juce::String(med, 2) << " ms (plus long " << juce::String(t.back(), 2) << ")";
  }
  TK_CHECK(worst <= 2.0);
  tk::result("S-COST-01", worst <= 2.0, "dessin de la page, mediane de 31 : %s ; seuil 2 ms", detail.toRawUTF8());
}

// ---------------------------------------------------------------- S-PAINT-01
namespace {
juce::Image renderOf(juce::Component& root, juce::Rectangle<int> area) {
  juce::Image img(juce::Image::ARGB, std::max(1, area.getWidth()), std::max(1, area.getHeight()), true, juce::SoftwareImageType());
  juce::Graphics g(img);
  g.addTransform(juce::AffineTransform::translation(static_cast<float>(-area.getX()), static_cast<float>(-area.getY())));
  g.reduceClipRegion(area);
  root.paintEntireComponent(g, true);
  return img;
}
}  // namespace

void testS7Paint01() {
  // affichage OFF (préférence de l'ordinateur) : réseaux et marqueurs immobiles, le rendu ne dépend plus de l'heure ; seule
  // l'invalidation est jugée (l'animation des réseaux se redessine d'elle-même en affichage REACTIVE)
  const bool reactiveBefore = DisplayPrefs::reactive();
  DisplayPrefs::setReactive(false);
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m == nullptr) {
    tk::result("S-PAINT-01", false, "editeur introuvable");
    return;
  }
  sbd::testsupport::TestHost host;
  int cases = 0, bad = 0, worst = 0, partialWorst = 0;
  std::string first;
  for (const auto sz : {juce::Point<int>{1440, 900}, {1180, 760}}) {
    host.setBounds(0, 0, sz.x, sz.y);
    m->setBounds(0, 0, sz.x, sz.y);
    host.addAndMakeVisible(*m);
    host.setVisible(true);
    if (host.getPeer() == nullptr) host.addToDesktop(0);
    auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
    m->refreshLayout();
    // phase 3 (decision du 2026-12-07, retrait partiel declare) : cinq pages ; la page MODULATION n'existe plus
    for (int from = 0; from < 5 && peer != nullptr; ++from)
      for (int to = 0; to < 5; ++to) {
        if (from == to) continue;
        static const int firstTool[5] = {0, 1, 3, 4, 6};
        m->showSubTab(2, firstTool[from]);
        m->refreshLayout();
        for (int k = 0; k < 2; ++k) m->refreshNow();
        TabStrip* strip = nullptr;
        std::function<void(juce::Component&)> find = [&](juce::Component& c) {
          if (auto* t = dynamic_cast<TabStrip*>(&c); t != nullptr && c.getComponentID() == "eng.groups" && c.isShowing()) strip = t;
          for (auto* ch : c.getChildren()) find(*ch);
        };
        find(*m);
        if (strip == nullptr) {
          ++bad;
          if (first.empty()) first = "rangee d'onglets introuvable";
          continue;
        }
        const auto all = host.getLocalBounds();
        const auto beforeImg = renderOf(host, all);  // l'écran avant le clic
        peer->dirty.clear();
        {  // clic réel sur l'onglet de la page d'arrivée
          auto src = juce::Desktop::getInstance().getMainMouseSource();
          const auto pos = strip->tabBox(to).getCentre().toFloat();
          const auto now = juce::Time::getCurrentTime();
          juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, strip, strip, now, pos, now, 1, false);
          strip->mouseDown(e);
        }
        m->refreshNow();
        const auto dirty = peer->dirty;
        (void)renderOf(host, all);  // premier dessin de la page (images gardées des vues réseau)
        const auto full = renderOf(host, all);
        // critère : tout pixel qui change entre l'écran d'avant et celui d'après est dans une zone invalidée (sinon l'écran
        // garde l'ancien pixel : plaques de TOOLS restées sous SETUP dans Reason) ; relevé : fidélité du rendu partiel
        int diff = 0, partial = 0;
        juce::Rectangle<int> where;
        for (int y = 0; y < full.getHeight(); ++y)
          for (int x = 0; x < full.getWidth(); ++x)
            if (full.getPixelAt(x, y).getARGB() != beforeImg.getPixelAt(x, y).getARGB() && !dirty.containsPoint({x, y})) {
              ++diff;
              where = where.isEmpty() ? juce::Rectangle<int>(x, y, 1, 1) : where.getUnion({x, y, 1, 1});
            }
        {
          auto composite = beforeImg.createCopy();
          {
            juce::Graphics g(composite);
            for (const auto& r : dirty) g.drawImageAt(renderOf(host, r), r.getX(), r.getY());
          }
          for (int y = 0; y < full.getHeight(); ++y)
            for (int x = 0; x < full.getWidth(); ++x) partial += full.getPixelAt(x, y).getARGB() != composite.getPixelAt(x, y).getARGB() ? 1 : 0;
          partialWorst = std::max(partialWorst, partial);
        }
        if (diff > 0 && first.empty())
          first = "zone " + where.toString().toStdString() + " non invalidee, " + std::to_string(sz.x) + "x" + std::to_string(sz.y) + " page " + std::to_string(from) + " -> " + std::to_string(to) +
                  " : " + std::to_string(diff) + " px";
        ++cases;
        worst = std::max(worst, diff);
        bad += diff > 0 ? 1 : 0;
      }
    host.removeChildComponent(m);
  }
  host.removeFromDesktop();
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  DisplayPrefs::setReactive(reactiveBefore);
  TK_CHECK(cases == 40 && bad == 0);
  tk::result("S-PAINT-01", cases == 40 && bad == 0,
             "changement de page par l'onglet (5 pages depuis la decision du 2026-12-07, 20 passages, 1440 x 900 et 1180 x 760) : %d cas, pixels changes hors des zones invalidees : ecarts %d%s%s (pire %d px) ; releve : "
             "rendu partiel des zones invalidees contre rendu complet, pire %d px (anticrenelage aux bords des zones)",
             cases, bad, first.empty() ? "" : " ; premier : ", first.c_str(), worst, partialWorst);
}

// ---------------------------------------------------------------- S-DIAG-01
void testS7Diag01() {
  // lignes dont la longueur dépend de l'ordinateur ou de l'histoire (chemin, texte d'un message, liste des modules armés) :
  // relevées, non jugées
  const std::set<juce::String> free = {"Preset folder", "Last message", "Modules"};
  // valeurs les plus longues d'une construction réelle (la CI et le Mac du propriétaire ont des numéros de construction de
  // 9 chiffres et un commit ; les bancs locaux « b0 » et « unknown ») et des mesures extrêmes
  const std::map<juce::String, juce::String> longest = {
      {"Version", diagVersionText("0.5.0-b263391629", "ba4ab76eb78022c721c9bff03d6f10601b5967c0")},  // format de production
      {"Sample rate", juce::String::fromUTF8("192000 Hz (host) \xc2\xb7 384000 Hz (engine)")},
      {"CPU", "100.0 % of a block (this computer)"},
      {"Quality", juce::String::fromUTF8("Ultra  (\xc3\x97" "8)")},
      {"Feedback delay", "16.00 engine samples"},
      {"Host latency", "9999 samples"},
      {"FM network drawing", "999.99 ms (mean 999.99, max 999.99)"},
      {"CROSS network drawing", "999.99 ms (mean 999.99, max 999.99)"},
      {"MODULATION drawing", "999.99 ms (mean 999.99, max 999.99)"},
      {"Authorizations", juce::String::fromUTF8("9999999 given \xc2\xb7 9999999 withdrawn")},
      {"Banks saved in the library", "9999"}};
  int configs = 0, tables = 0, cut = 0, freeCut = 0;
  std::string first;
  struct Cfg {
    int w, h;
    bool insp;
  };
  for (const Cfg c : {Cfg{1440, 900, false}, Cfg{1440, 900, true}, Cfg{1180, 760, false}, Cfg{1180, 760, true}, Cfg{960, 640, false}}) {
    Rig rig(c.w, c.h);
    if (rig.m == nullptr) return;
    rig.m->setInspectorOpen(c.insp);
    for (size_t k = 0; k < 3; ++k) {  // trois vues réseau dessinées : leurs lignes de coût sont présentes
      auto& ns = rig.m->context().netPaint[k];
      ns.frames = 9999999, ns.lastMs = 999.99, ns.maxMs = 999.99, ns.sumMs = 999.99 * 9999999.0, ns.scale = 2.0f;
    }
    rig.open(8);
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    ++configs;
    std::function<void(juce::Component&)> walk = [&](juce::Component& comp) {
      if (auto* h = dynamic_cast<HudDisplay*>(&comp); h != nullptr && comp.isShowing() && h->variant() == sbd::r2::HudVariant::Diagnostic) {
        ++tables;
        for (int pass = 0; pass < 2; ++pass) {  // valeurs affichées, puis les plus longues à la même place
          auto d = h->data();
          if (pass == 1)
            for (auto& r : d.rows)
              if (auto it = longest.find(r.key); it != longest.end()) r.value = it->second;
          for (const auto& r : d.rows) {  // ligne par ligne : la clé et la valeur tiennent
            HudDisplay one(h->variant(), sbd::r2::Domain::Neutral);
            one.setFlatMount(h->flatMount());
            one.setBounds(h->getBounds());
            auto dd = d;
            for (auto& rr : dd.rows)
              if (rr.key != r.key) rr.value = "0";
            one.setData(dd);
            int rows = 0, kc = 0, vc = 0;
            one.rowsCut(rows, kc, vc);
            if (kc + vc == 0) continue;
            if (free.count(r.key) > 0) {
              ++freeCut;
              continue;
            }
            ++cut;
            if (first.empty())
              first = std::to_string(c.w) + "x" + std::to_string(c.h) + (c.insp ? " Inspector" : "") + " " + h->data().title.toStdString() + " " + std::to_string(h->getWidth()) + " px : " +
                      r.key.toStdString() + " = " + r.value.toStdString() + (pass == 1 ? " (valeur la plus longue)" : "");
          }
        }
      }
      for (auto* ch : comp.getChildren()) walk(*ch);
    };
    walk(*rig.m);
  }
  const bool ok = configs == 5 && tables == 25 && cut == 0;
  TK_CHECK(ok);
  tk::result("S-DIAG-01", ok,
             "DIAGNOSTICS, %d configurations (1440 x 900 et 1180 x 760 avec et sans Inspector, 960 x 640) : %d tables, valeurs affichees puis les plus longues : coupees %d%s%s ; releve "
             "(chemin, message, modules) : %d",
             configs, tables, cut, first.empty() ? "" : " ; premiere : ", first.c_str(), freeCut);
}

// Ménage du code (décision du propriétaire du 2026-12-05, « Ménage du code ») : photographie de toutes les pages, pour
// prouver qu'aucun pixel ne change entre avant et après (aucun test : SBD_SNAP_ALL=<dossier>). Rendu déterministe :
// affichage OFF (réseaux immobiles), aucun bloc audio, coûts de dessin des réseaux remis à zéro avant chaque image.
void snapAll(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  DisplayPrefs::setReactive(false);
  Rig rig(1440, 900);
  if (rig.m == nullptr) return;
  int n = 0;
  auto save = [&](const juce::String& name) {
    for (auto& ns : rig.m->context().netPaint) ns = {};
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
    juce::File f = out.getChildFile(name + ".png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
    ++n;
  };
  struct Cfg {
    int w, h;
    bool insp;
  };
  for (const Cfg c : {Cfg{1440, 900, false}, Cfg{1440, 900, true}, Cfg{1180, 760, false}, Cfg{1180, 760, true}, Cfg{960, 640, false}, Cfg{960, 640, true}}) {
    rig.size(c.w, c.h);
    rig.m->setInspectorOpen(c.insp);
    rig.m->refreshLayout();
    const juce::String tag = juce::String(c.w) + "x" + juce::String(c.h) + (c.insp ? "-insp" : "");
    rig.m->showSubTab(0, 0);
    rig.m->refreshLayout();
    save("perf-" + tag);
    for (int t = 0; t < rig.m->numTabs(1); ++t) {
      rig.m->showSubTab(1, t);
      rig.m->refreshLayout();
      save("sound-" + juce::String(t) + "-" + tag);
    }
    for (int t = 0; t < 10; ++t) {
      rig.open(t);
      save("eng-" + juce::String(t) + "-" + tag);
    }
    for (int t = 0; t < 3; ++t) {  // vues TABLE des trois outils réseau
      rig.m->showSubTab(2, t);
      rig.m->showSubContext(2, t, 1);
      rig.m->refreshLayout();
      save("eng-" + juce::String(t) + "-table-" + tag);
    }
  }
  std::printf("snap : %d images dans %s\n", n, out.getFullPathName().toRawUTF8());
}

// mise au point : largeurs naturelles des tables de DIAGNOSTICS (aucune clé ni valeur coupée) contre leur largeur
void probeS7Diag() {
  for (const auto sz : {juce::Point<int>{1440, 900}, {1280, 700}, {1180, 760}, {960, 640}})
    for (bool insp : {false, true}) {
      Rig rig(sz.x, sz.y);
      if (rig.m == nullptr) return;
      rig.m->setInspectorOpen(insp);
      for (int extreme = 0; extreme < 2; ++extreme) {
        if (extreme == 1)
          for (size_t k = 0; k < 3; ++k) {
            auto& ns = rig.m->context().netPaint[k];
            ns.frames = 9999999, ns.lastMs = 999.99, ns.maxMs = 999.99, ns.sumMs = 999.99 * 9999999.0, ns.scale = 2.0f;
          }
        rig.open(8);
        for (int k = 0; k < 3; ++k) rig.m->refreshNow();
        std::string line;
        std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
          if (auto* h = dynamic_cast<HudDisplay*>(&c); h != nullptr && c.isShowing() && h->variant() == sbd::r2::HudVariant::Diagnostic)
            line += " " + h->data().title.toStdString() + " " + std::to_string(c.getWidth()) + "/" + std::to_string(h->rowsNaturalWidth());
          for (auto* ch : c.getChildren()) walk(*ch);
        };
        walk(*rig.m);
        std::printf("  diag %dx%d insp %d extreme %d :%s\n", sz.x, sz.y, insp ? 1 : 0, extreme, line.c_str());
      }
    }
}

// mise au point : SETUP ouverte par son onglet après TOOLS (essai dans Reason : deux cadres vides sous les sections)
void probeS7Nav() {
  Rig rig(1440, 900);
  if (rig.m == nullptr) return;
  rig.open(0);
  rig.open(8);
  rig.open(4);
  auto* view = rig.m->currentView();
  std::printf("  vue %s ; editeur %dx%d\n", view->getBounds().toString().toRawUTF8(), rig.m->getWidth(), rig.m->getHeight());
  std::function<void(juce::Component&, int)> walk = [&](juce::Component& c, int depth) {
    for (auto* ch : c.getChildren()) {
      if (!ch->isVisible()) continue;
      const auto r = rig.m->getLocalArea(ch, ch->getLocalBounds());
      if (r.getBottom() > 640 && r.getY() < 900 && r.getHeight() < 400 && depth <= 4)
        std::printf("  %*s%s id=%s %s\n", depth * 2, "", typeid(*ch).name(), ch->getComponentID().toRawUTF8(), r.toString().toRawUTF8());
      walk(*ch, depth + 1);
    }
  };
  walk(*rig.m, 0);
  const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
  juce::File f("/tmp/s7-nav-setup.png");
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

void runR2STests() {
  testS7Tab01();
  testS7Same01();
  testS7Fit01();
  testS7Txt01();
  testS7Key01();
  testS7Cost01();
  testS7Paint01();
  testS7Diag01();
}
