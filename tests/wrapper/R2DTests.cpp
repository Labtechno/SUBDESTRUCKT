// SUBDESTRUCKT — ARCH-UI-04-R2-D : SOUND DESIGN Adaptive Engine Workspace (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/D-SOUND-DESIGN/README.md.
//  SD-INV  état des lieux de l'écran hérité, sans changer le rendu : pour chaque zone défilante visible de chaque onglet et
//          sous-contexte, défilement nécessaire et vide sous le contenu. Constat : aucun seuil jugé.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <array>
#include <cstdlib>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/DesignTokens.h"
#include "ui/FlowPanel.h"
#include "ui/MainEditor.h"
#include "ui/ModEditors.h"
#include "ui/SoundLayout.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"
#include "ui/ZOrderDisplay.h"
#include "SoundTabs.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

struct SdRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  SdRig() {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
  }
  ~SdRig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  void configure(int w, int h, bool inspector, int zoom = 100) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->setZoomPercent(zoom);
    m->setInspectorOpen(inspector);
    m->refreshLayout();
  }
};

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

std::string zoneName(juce::Component& vp) {
  std::string name;
  for (auto* a = vp.getParentComponent(); a != nullptr; a = a->getParentComponent())
    if (auto* pl = dynamic_cast<Plate*>(a)) {
      const auto t = pl->title().toStdString();
      name = name.empty() ? t : t + " > " + name;
    }
  for (auto& ch : name)
    if (ch == ',') ch = ' ';
  return name;
}


// ---------------------------------------------------------------- R2-M (M-6) : critères généraux de R2-D sur la nouvelle vue
// La nouvelle vue SOUND DESIGN (ui/SoundDesignV2.cpp) n'a ni colonnes ni sous-onglets : quatre pages (ENGINES, CROSS,
// PROCESS, MODULATION) qui tiennent en largeur et s'empilent sous la largeur des maquettes (décision R2-D du 2026-11-29).
// WS-S01, WS-S03, WS-S05, WS-S07 et WS-S08 y sont remesurés avec le texte enregistré de R2-WORKSPACE-SPEC.md.

// R2-M (M-6) : critères de l'ancienne disposition en colonnes retirés au basculement (M-RETIRED-CRITERIA.csv) : ils ne
// sont mesurés et rapportés que tant que l'ancienne vue est en service
bool oldSoundDesign(MainEditor& m) {
  const int space = m.space();
  m.showSpace(1);
  const bool old = dynamic_cast<SoundProbe*>(m.currentView()) != nullptr;
  m.showSpace(space);
  return old;
}

juce::Viewport* enclosingViewport(juce::Component& view) {
  for (auto* a = view.getParentComponent(); a != nullptr; a = a->getParentComponent())
    if (auto* v = dynamic_cast<juce::Viewport*>(a)) return v;
  return nullptr;
}

TabStrip* pageStrip(juce::Component& view) {  // rangée des quatre pages de la nouvelle vue
  TabStrip* t = nullptr;
  walk(view, [&](juce::Component& c) {
    if (auto* s = dynamic_cast<TabStrip*>(&c); t == nullptr && s != nullptr && s->isVisible() && s->count() == 4) t = s;
  });
  return t;
}

// WS-S07, WS-S08 et WS-S05 sur la nouvelle vue
void wsLayoutV2(SdRig& rig) {
  {
    int configs = 0, cases = 0, hOver = 0, hOverNominal = 0, innerH = 0, belowMin = 0;
    std::string first;
    const juce::Point<int> sizes[] = {{1920, 1200}, {1440, 900}, {1180, 760}, {960, 640}};
    for (const auto sz : sizes)
      for (bool insp : {false, true})
        for (int z : {75, 100, 150}) {
          rig.configure(sz.x, sz.y, insp, z);
          ++configs;
          for (int tab = 0; tab < rig.m->numTabs(1); ++tab) {
            rig.m->showSubTab(1, tab);
            rig.m->refreshLayout();
            auto* view = rig.m->currentView();
            if (view == nullptr) continue;
            auto* outer = enclosingViewport(*view);
            const int logicalW = outer != nullptr ? outer->getWidth() : view->getWidth();
            if (logicalW < 640) {  // sous le minimum de la vue : défilement de la vue admis, hors critère (même règle que R2-D)
              ++belowMin;
              continue;
            }
            ++cases;
            if (outer != nullptr && (view->getWidth() > outer->getMaximumVisibleWidth() || outer->canScrollHorizontally())) {
              ++hOver;
              hOverNominal += (sz.x == 1440 && insp && z == 100) ? 1 : 0;
              if (first.empty())
                first = std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : "") + " zoom " + std::to_string(z) + " page " + std::to_string(tab) + " : vue " +
                        std::to_string(view->getWidth()) + " px, fenetre " + std::to_string(outer->getMaximumVisibleWidth()) + " px";
            }
            walk(*view, [&](juce::Component& c) {
              if (auto* vp = dynamic_cast<juce::Viewport*>(&c); vp != nullptr && vp->isShowing() && vp->getViewedComponent() != nullptr &&
                                                               vp->getViewedComponent()->getWidth() > vp->getMaximumVisibleWidth())
                ++innerH;
            });
          }
        }
    const bool ok7 = cases > 0 && hOverNominal == 0 && innerH == 0;
    TK_CHECK(ok7);
    tk::result("WS-S07", ok7,
               "nouvelle vue (4 pages) : nominal 1440x900, Inspector ancre, zoom 100 : vue plus large que sa fenetre %d cas ; zones internes a defilement horizontal (toutes configurations) %d",
               hOverNominal, innerH);
    const bool ok8 = cases > 0 && hOver == 0 && innerH == 0;
    TK_CHECK(ok8);
    tk::result("WS-S08", ok8,
               "nouvelle vue : %d configurations (4 fenetres x Inspector x zooms 75, 100, 150), %d cas de largeur logique >= 640 px (4 pages) : vue plus large que sa fenetre ou "
               "defilement horizontal %d ; zones internes a defilement horizontal %d ; sous 640 px (hors critere) %d%s%s",
               configs, cases, hOver, innerH, belowMin, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  // WS-S05 : aucune commande recréée ni reparentée par un changement de page ou le passage pleine largeur -> pile -> pleine largeur
  const auto snapshot = [&] {
    std::vector<std::pair<juce::Component*, juce::Component*>> v;
    if (auto* view = rig.m->currentView())
      walk(*view, [&](juce::Component& c) {
        if (dynamic_cast<BoundControl*>(&c) != nullptr) v.push_back({&c, c.getParentComponent()});
      });
    std::sort(v.begin(), v.end());
    return v;
  };
  const auto pages = [&] {
    for (int t = 0; t < 4; ++t) {
      rig.m->showSubTab(1, t);
      rig.m->refreshLayout();
    }
  };
  rig.configure(1440, 900, false);
  rig.m->showSubTab(1, 0);
  rig.m->refreshLayout();
  const auto before = snapshot();
  pages();
  rig.configure(960, 640, false);
  pages();
  rig.configure(1180, 760, true);
  pages();
  rig.configure(1440, 900, false);
  rig.m->showSubTab(1, 0);
  rig.m->refreshLayout();
  const auto after = snapshot();
  const bool ok5 = !before.empty() && before == after;
  TK_CHECK(ok5);
  tk::result("WS-S05", ok5,
             "nouvelle vue : quatre pages, puis pleine largeur -> pile (960x640, 1180x760 Inspector) -> pleine largeur : commandes avant %d, apres %d, memes composants et memes parents %d",
             static_cast<int>(before.size()), static_cast<int>(after.size()), before == after ? 1 : 0);
}

// SD-SOLO-NAV (WS-S09) sur la nouvelle vue : WT et FM ensemble sur ENGINES, CROSS sur sa propre page (décision du
// propriétaire du 2026-12-02) ; chaque page atteinte par la rangée des pages au clic et au clavier (960 x 640 et
// 1440 x 900) ; aller-retour sans perte (mêmes composants, zoom choisi d'un éditeur d'enveloppe gardé) ; nom accessible
void soloNavV2(SdRig& rig) {
  int bad = 0, clicks = 0, keys = 0;
  std::string first;
  const auto fail = [&](const std::string& w) {
    ++bad;
    if (first.empty()) first = w;
  };
  const auto tabNow = [&] {
    auto* sv = dynamic_cast<SpaceView*>(rig.m->currentView());
    return sv != nullptr ? sv->currentTab() : -1;
  };
  for (const juce::Point<int> sz : {juce::Point<int>{960, 640}, {1440, 900}}) {
    const std::string at = " a " + std::to_string(sz.x) + "x" + std::to_string(sz.y);
    rig.configure(sz.x, sz.y, false);
    rig.m->showSubTab(1, 0);
    rig.m->refreshLayout();
    auto* view = rig.m->currentView();
    auto* strip = view != nullptr ? pageStrip(*view) : nullptr;
    if (strip == nullptr) {
      fail("rangee des pages introuvable" + at);
      continue;
    }
    if (strip->getTitle().isEmpty()) fail("nom accessible de la rangee des pages" + at);
    if (!strip->isShowing() || strip->getRight() > view->getWidth() || !strip->textFits()) fail("rangee des pages coupee" + at);
    for (int k = 0; k < 4; ++k) {  // au clic
      const auto c = strip->tabBox(k).getCentre();
      const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), c, juce::ModifierKeys::leftButtonModifier, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, strip, strip,
                               juce::Time::getCurrentTime(), c, juce::Time::getCurrentTime(), 1, false);
      strip->mouseDown(e);
      rig.m->refreshLayout();
      ++clicks;
      if (tabNow() != k || strip->current() != k) fail("page " + std::to_string(k) + " au clic" + at);
    }
    rig.m->showSubTab(1, 0);
    rig.m->refreshLayout();
    strip->grabKeyboardFocus();
    for (int k = 1; k < 4; ++k) {  // au clavier : flèche droite, puis retour à gauche
      strip->keyPressed(juce::KeyPress(juce::KeyPress::rightKey));
      rig.m->refreshLayout();
      ++keys;
      if (tabNow() != k) fail("page " + std::to_string(k) + " au clavier" + at);
    }
    for (int k = 2; k >= 0; --k) {
      strip->keyPressed(juce::KeyPress(juce::KeyPress::leftKey));
      rig.m->refreshLayout();
      ++keys;
      if (tabNow() != k) fail("page " + std::to_string(k) + " au clavier (gauche)" + at);
    }
  }
  // WT et FM ensemble sur ENGINES ; CROSS sur sa page
  rig.configure(1440, 900, false);
  const auto domainsShown = [&](int page) {
    rig.m->showSubTab(1, page);
    rig.m->refreshLayout();
    std::set<int> d;
    for (auto* b : rig.m->visibleControls()) d.insert(static_cast<int>(domainOf(b->boundId())));
    return d;
  };
  const auto eng = domainsShown(0), crs = domainsShown(1);
  if (eng.count(static_cast<int>(Domain3::Wt)) == 0 || eng.count(static_cast<int>(Domain3::Fm)) == 0) fail("WT et FM pas ensemble sur ENGINES");
  if (crs.count(static_cast<int>(Domain3::Cross)) == 0) fail("CROSS absent de sa page");
  // aller-retour sans perte : composants, zoom choisi
  rig.m->showSubTab(1, 3);
  rig.m->refreshLayout();
  std::vector<juce::Component*> before;
  walk(*rig.m->currentView(), [&](juce::Component& c) {
    if (dynamic_cast<BoundControl*>(&c) != nullptr) before.push_back(&c);
  });
  TimeEnvelopeEditor* ed = nullptr;
  walk(*rig.m->currentView(), [&](juce::Component& c) {
    if (auto* t = dynamic_cast<TimeEnvelopeEditor*>(&c); ed == nullptr && t != nullptr && t->isShowing()) ed = t;
  });
  if (ed == nullptr) fail("editeur d'enveloppe introuvable");
  else {
    ed->setWindow(2.9);
    for (int page : {1, 0, 2, 3}) {
      rig.m->showSubTab(1, page);
      rig.m->refreshLayout();
      rig.m->refreshNow();
    }
    if (ed->autoZoom() || std::abs(ed->window() - 2.9) > 1.0e-9) fail("zoom choisi perdu apres aller-retour");
    ed->resetWindow();
  }
  std::vector<juce::Component*> after;
  walk(*rig.m->currentView(), [&](juce::Component& c) {
    if (dynamic_cast<BoundControl*>(&c) != nullptr) after.push_back(&c);
  });
  if (before.empty() || before != after) fail("commandes recreees apres aller-retour");
  const bool ok = bad == 0 && clicks == 8 && keys == 12;
  TK_CHECK(ok);
  tk::result("SD-SOLO-NAV", ok,
             "nouvelle vue (WS-S09) : WT et FM ensemble sur ENGINES, CROSS sur sa page (decision du proprietaire du 2026-12-02) ; quatre pages atteintes par la rangee des pages "
             "au clic (%d) et au clavier (%d) a 960x640 et 1440x900 ; aller-retour sans perte (memes composants, zoom choisi garde) ; nom accessible : ecarts %d%s%s",
             clicks, keys, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// WS-S01 et WS-S03 sur la nouvelle vue
void wsContextOrderV2(SdRig& rig) {
  const auto settle = [&rig](int n = 8) {
    for (int i = 0; i < n; ++i) rig.m->refreshNow();
  };
  const auto hostSet = [&rig](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  // ---- WS-S01 : le contexte (espace, page, rangée des pages, position de défilement) ne change que par une action explicite
  {
    const auto context = [&] {  // espace, page, rangée des pages, défilement horizontal
      std::vector<int> c;
      auto* view = rig.m->currentView();
      auto* sv = dynamic_cast<SpaceView*>(view);
      c.push_back(rig.m->space());
      c.push_back(sv != nullptr ? sv->currentTab() : -1);
      auto* strip = view != nullptr ? pageStrip(*view) : nullptr;
      c.push_back(strip != nullptr ? strip->current() : -1);
      c.push_back(rig.m->viewport().getViewPositionX());
      return c;
    };
    int steps = 0, bad = 0, automated = 0, scrolled = 0, clamped = 0;
    std::string first;
    struct Case {
      int w, h, tab;
    };
    // pleine largeur : les quatre pages ; en pile : PROCESS (hauteur qui dépend des types) et MODULATION, défilées à
    // mi-course
    const Case cases[] = {{1440, 900, 0}, {1440, 900, 1}, {1440, 900, 2}, {1440, 900, 3}, {1180, 760, 2}, {960, 640, 2}, {960, 640, 3}};
    for (const auto& cs : cases) {
      rig.configure(cs.w, cs.h, false);
      rig.m->showSubTab(1, cs.tab);
      rig.m->refreshLayout();
      settle();
      auto& vp = rig.m->viewport();
      const auto maxY = [&] { return std::max(0, rig.m->currentView()->getHeight() - vp.getMaximumVisibleHeight()); };
      if (maxY() > 0) {
        vp.setViewPosition(0, maxY() / 2);
        ++scrolled;
      }
      const auto c0 = context();
      // position de défilement gardée ; seul recalage admis : contenu devenu plus court que la position (la fenêtre de
      // défilement la ramène alors au plus bas possible, et elle y reste)
      int expectY = vp.getViewPositionY();
      const auto check = [&](const std::string& what) {
        ++steps;
        if (maxY() < expectY) expectY = maxY(), ++clamped;
        if (context() != c0 || vp.getViewPositionY() != expectY) {
          ++bad;
          if (first.empty())
            first = what + " (" + std::to_string(cs.w) + "x" + std::to_string(cs.h) + ", page " + std::to_string(cs.tab) + ", defilement " +
                    std::to_string(vp.getViewPositionY()) + " pour " + std::to_string(expectY) + ")";
        }
      };
      settle(200);
      check("200 rafraichissements");
      std::vector<ParamId> ids;
      if (auto* view = rig.m->currentView())
        walk(*view, [&](juce::Component& x) {
          if (auto* b = dynamic_cast<BoundControl*>(&x); b != nullptr && x.isShowing()) {
            const auto& sp = paramSpec(b->boundId());
            if (sp.type == ParamType::Choice || sp.type == ParamType::Bool) ids.push_back(b->boundId());
          }
        });
      std::sort(ids.begin(), ids.end());
      ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
      for (ParamId id : ids) {
        const auto& sp = paramSpec(id);
        const float orig = rig.p->parameters().base(idx(id));
        for (float v = sp.minValue; v <= sp.maxValue + 0.5f; v += 1.0f) {
          hostSet(id, v);
          settle(2);
          ++automated;
          check(std::string("automation ") + sp.stableId);
        }
        hostSet(id, orig);
        settle(2);
      }
      // édition par l'utilisateur puis Undo et Redo (une commande de choix de la page)
      for (ParamId id : ids) {
        BoundControl* bc = nullptr;
        if (auto* view = rig.m->currentView())
          walk(*view, [&](juce::Component& x) {
            if (auto* b = dynamic_cast<BoundControl*>(&x); bc == nullptr && b != nullptr && x.isShowing() && b->boundId() == id) bc = b;
          });
        if (bc == nullptr) continue;
        const auto& sp = paramSpec(id);
        const float orig = rig.p->parameters().base(idx(id));
        bc->userSet(orig < sp.maxValue - 0.5f ? orig + 1.0f : orig - 1.0f);
        settle();
        rig.p->undo();
        settle();
        check("Undo");
        rig.p->redo();
        settle();
        check("Redo");
        rig.p->undo();
        settle();
        break;
      }
    }
    // contre-épreuve : un clic sur la rangée des pages change bien le contexte
    rig.configure(1440, 900, false);
    rig.m->showSubTab(1, 0);
    rig.m->refreshLayout();
    settle();
    bool counter = false;
    if (auto* view = rig.m->currentView())
      if (auto* strip = pageStrip(*view)) {
        const auto c0 = context();
        const auto b = strip->tabBox(2);
        const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), b.getCentre(), juce::ModifierKeys::leftButtonModifier, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, strip, strip,
                                 juce::Time::getCurrentTime(), b.getCentre(), juce::Time::getCurrentTime(), 1, false);
        strip->mouseDown(e);
        rig.m->refreshLayout();
        counter = context() != c0 && dynamic_cast<SpaceView*>(rig.m->currentView())->currentTab() == 2;
      }
    while (rig.p->undo()) {
    }
    const bool ok = steps > 0 && bad == 0 && counter && scrolled > 0;
    TK_CHECK(ok);
    tk::result("WS-S01", ok,
               "nouvelle vue : contexte (espace, page, rangee des pages, position de defilement) releve dans %d cas (4 pages pleine largeur ; PROCESS et MODULATION en pile, %d "
               "defiles a mi-course) : %d verifications apres 200 rafraichissements, %d automations de choix ou d'interrupteur par l'hote, Undo et Redo ; changements de contexte "
               "sans action %d%s%s (recalages du defilement sur un contenu devenu plus court, admis : %d) ; contre-epreuve (clic sur la rangee des pages) %d",
               static_cast<int>(std::size(cases)), scrolled, steps, automated, bad, first.empty() ? "" : " ; premier : ", first.c_str(), clamped, counter ? 1 : 0);
  }
  // ---- WS-S03 : ordre affiché = ordre du moteur : WT CHAIN et FM CHAIN avant Cross Audio, GLOBAL CHAIN après, puis
  // OUTPUT SAFETY ; modules de chaque chaîne dans l'ordre réel (filtre en Pre puis en Post) ; ordre Z effectif affiché
  {
    int bad = 0, checks = 0;
    std::string first;
    const auto fail = [&](const std::string& w) {
      ++bad;
      if (first.empty()) first = w;
    };
    // ordre de lecture : bande plus haute d'abord (sans recouvrement vertical), sinon de gauche à droite
    const auto before = [](juce::Rectangle<int> a, juce::Rectangle<int> b) {
      if (a.getBottom() <= b.getY()) return true;
      if (b.getBottom() <= a.getY()) return false;
      return a.getRight() <= b.getX();
    };
    static constexpr ParamId kF[3] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
    static constexpr ParamId kD1[3] = {ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type};
    static constexpr ParamId kD2[3] = {ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type};
    const char* want[3] = {"WT CHAIN", "FM CHAIN", "GLOBAL CHAIN"};
    const char* note[3] = {"before Cross Audio", "before Cross Audio", "after Cross Audio"};
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {960, 640}}) {
      const std::string at = " a " + std::to_string(sz.x) + "x" + std::to_string(sz.y);
      rig.configure(sz.x, sz.y, false);
      rig.m->showSubTab(1, 2);
      rig.m->refreshLayout();
      settle();
      auto* view = rig.m->currentView();
      if (view == nullptr) {
        fail("vue absente" + at);
        continue;
      }
      // (a) plaques des chaînes et mentions
      Plate* chain[3] = {nullptr, nullptr, nullptr};
      walk(*view, [&](juce::Component& c) {
        if (auto* pl = dynamic_cast<Plate*>(&c); pl != nullptr && pl->isShowing())
          for (int k = 0; k < 3; ++k)
            if (pl->title() == want[k]) chain[k] = pl;
      });
      const auto area = [view](juce::Component* c) { return view->getLocalArea(c, c->getLocalBounds()); };
      for (int k = 0; k < 3; ++k) {
        ++checks;
        if (chain[k] == nullptr || chain[k]->note() != note[k]) fail(std::string(want[k]) + " : plaque ou mention" + at);
        if (k > 0 && chain[k] != nullptr && chain[k - 1] != nullptr && !before(area(chain[k - 1]), area(chain[k]))) fail(std::string("ordre ") + want[k - 1] + " / " + want[k] + at);
      }
      // (b) OUTPUT SAFETY après GLOBAL CHAIN
      juce::Component* safety[2] = {nullptr, nullptr};
      walk(*view, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) {
          if (b->boundId() == ParamId::OutLimiter) safety[0] = &c;
          if (b->boundId() == ParamId::OutCeiling) safety[1] = &c;
        }
      });
      for (auto* sc : safety) {
        ++checks;
        if (sc == nullptr) fail("OUTPUT SAFETY introuvable" + at);
        else if (chain[2] != nullptr && !before(area(chain[2]), area(sc)))
          fail("OUTPUT SAFETY (" + sc->getTitle().toStdString() + ") affiche avant la fin de GLOBAL CHAIN" + at);
      }
      // (c) modules de chaque chaîne, filtre en Pre puis en Post
      for (int k = 0; k < 3 && chain[k] != nullptr; ++k) {
        const auto posId = static_cast<ParamId>(idx(kF[k]) + static_cast<int>(FltOff::Pos));
        for (int post = 0; post < 2; ++post) {
          hostSet(posId, static_cast<float>(post));
          settle();
          std::vector<std::pair<int, int>> mods;  // (y dans la vue, rang : 0 filtre, 1 DESTRUCT 1, 2 DESTRUCT 2)
          walk(*chain[k], [&](juce::Component& c) {
            if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) {
              const int rank = b->boundId() == kF[k] ? 0 : b->boundId() == kD1[k] ? 1 : b->boundId() == kD2[k] ? 2 : -1;
              if (rank >= 0) mods.push_back({area(&c).getY(), rank});
            }
          });
          std::sort(mods.begin(), mods.end());
          std::vector<int> got;
          for (const auto& m : mods) got.push_back(m.second);
          const std::vector<int> exp = post == 1 ? std::vector<int>{1, 2, 0} : std::vector<int>{0, 1, 2};
          ++checks;
          if (got != exp) fail(std::string(want[k]) + (post ? " Post" : " Pre") + " : ordre des modules" + at);
        }
        hostSet(posId, paramSpec(posId).defaultValue);
        settle();
      }
      // (d) texte du flux (accessibilité)
      FlowPanel* flow = nullptr;
      walk(*view, [&](juce::Component& c) {
        if (auto* f = dynamic_cast<FlowPanel*>(&c); flow == nullptr && f != nullptr && f->isShowing()) flow = f;
      });
      ++checks;
      const auto text = flow != nullptr ? flow->getDescription() : juce::String();
      const int a = text.indexOf("[WT chain]"), b = text.indexOf("[FM chain]"), c = text.indexOf("Cross Audio"), d = text.indexOf("[global chain]"), e = text.indexOf("output");
      if (!(a >= 0 && a < b && b < c && c < d && d < e)) fail("texte du flux" + at);
    }
    // (e) ordre Z effectif affiché (page ENGINES)
    rig.configure(1440, 900, false);
    rig.m->showSubTab(1, 0);
    rig.m->refreshLayout();
    settle();
    ZOrderDisplay* z = nullptr;
    if (auto* view = rig.m->currentView())
      walk(*view, [&](juce::Component& c) {
        if (auto* d = dynamic_cast<ZOrderDisplay*>(&c); z == nullptr && d != nullptr && d->isShowing()) z = d;
      });
    ++checks;
    if (z == nullptr || z->pipeline().isEmpty()) fail("ordre Z absent de ENGINES");
    const bool ok = checks > 0 && bad == 0;
    TK_CHECK(ok);
    tk::result("WS-S03", ok,
               "nouvelle vue (PROCESS a 1440x900 et 960x640, ENGINES) : plaques WT, FM, GLOBAL et mentions before / after Cross Audio, puis OUTPUT SAFETY ; modules de chaque "
               "chaine en Pre et en Post ; texte du flux ; ordre Z affiche : %d verifications, ecarts %d%s%s",
               checks, bad, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

}  // namespace

void testR2DInventory() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("SD-INV", false, "editeur indisponible");
    return;
  }
  if (!oldSoundDesign(*rig.m)) return;  // R2-M : SD-INV retiré avec l'ancienne vue
  static const char* kTab[] = {"ENGINES", "PROCESS", "MODULATION"};
  struct Sum {
    int zones = 0, scrolling = 0, hScroll = 0, controls = 0, hidden = 0;
    long scrollPx = 0, emptyPx = 0;
    int worstScroll = 0;
    std::string worstZone;
    int emptyWhileScroll = 0;  // configurations où une zone défile pendant qu'une autre a plus de 100 px de vide
    int viewOverX = 0, viewOverY = 0;  // dépassement de la vue entière sur sa fenêtre défilante (px logiques)
  };
  std::map<std::string, Sum> sums;
  std::string csv = "onglet,sous_contexte,fenetre,inspector,zone,hauteur_visible,contenu_utile,defilement_px,vide_px,largeur_visible,largeur_contenu,commandes,commandes_sans_defiler\n";
  int rows = 0;
  const juce::Point<int> sizes[] = {{1440, 900}, {1180, 760}, {960, 640}};
  for (const auto sz : sizes)
    for (bool insp : {false, true}) {
      rig.configure(sz.x, sz.y, insp);
      for (int tab = 0; tab < rig.m->numTabs(1); ++tab) {
        const int subs = rig.m->numSubContexts(1, tab);
        for (int sub = 0; sub < subs; ++sub) {
          rig.m->showSubTab(1, tab);
          rig.m->showSubContext(1, tab, sub);
          rig.m->refreshLayout();
          rig.m->refreshNow();
          auto* view = rig.m->currentView();
          if (view == nullptr) continue;
          const std::string key = std::string(kTab[std::min(tab, 2)]) + " " + std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : " sans Inspector");
          auto& S = sums[key];
          int maxScroll = 0, maxEmpty = 0;
          for (auto* a = view->getParentComponent(); a != nullptr; a = a->getParentComponent())
            if (auto* outer = dynamic_cast<juce::Viewport*>(a)) {  // fenêtre défilante de l'éditeur autour de la vue
              S.viewOverX = std::max(S.viewOverX, view->getWidth() - outer->getMaximumVisibleWidth());
              S.viewOverY = std::max(S.viewOverY, view->getHeight() - outer->getMaximumVisibleHeight());
              break;
            }
          walk(*view, [&](juce::Component& c) {
            auto* vp = dynamic_cast<juce::Viewport*>(&c);
            if (vp == nullptr || !vp->isShowing() || vp->getViewedComponent() == nullptr) return;
            auto* content = vp->getViewedComponent();
            int used = 0, n = 0, fit = 0;
            const int vh = vp->getMaximumVisibleHeight(), vw = vp->getMaximumVisibleWidth();
            walk(*content, [&](juce::Component& k) {
              if (dynamic_cast<BoundControl*>(&k) == nullptr || !k.isVisible()) return;
              for (auto* a = k.getParentComponent(); a != nullptr && a != content; a = a->getParentComponent())
                if (!a->isVisible()) return;
              const int bottom = content->getLocalArea(&k, k.getLocalBounds()).getBottom();
              used = std::max(used, bottom);
              ++n;
              fit += bottom <= vh ? 1 : 0;
            });
            if (n == 0) return;
            const int scroll = std::max(0, used - vh), empty = std::max(0, vh - used);
            const std::string zone = zoneName(*vp);
            csv += std::string(kTab[std::min(tab, 2)]) + "," + std::to_string(sub) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + "," + zone +
                   "," + std::to_string(vh) + "," + std::to_string(used) + "," + std::to_string(scroll) + "," + std::to_string(empty) + "," + std::to_string(vw) + "," +
                   std::to_string(content->getWidth()) + "," + std::to_string(n) + "," + std::to_string(fit) + "\n";
            ++rows;
            ++S.zones;
            S.scrolling += scroll > 0 ? 1 : 0;
            S.hScroll += content->getWidth() > vw ? 1 : 0;
            S.controls += n;
            S.hidden += n - fit;
            S.scrollPx += scroll;
            S.emptyPx += empty;
            if (scroll > S.worstScroll) {
              S.worstScroll = scroll;
              S.worstZone = zone + " (sous-contexte " + std::to_string(sub) + ")";
            }
            maxScroll = std::max(maxScroll, scroll);
            maxEmpty = std::max(maxEmpty, empty);
          });
          S.emptyWhileScroll += (maxScroll > 0 && maxEmpty > 100) ? 1 : 0;
        }
      }
    }
  std::string syn = "onglet_fenetre,zones,zones_qui_defilent,defilement_horizontal,commandes,commandes_hors_vue,pire_defilement_px,pire_zone,vide_cumule_px,configurations_vide_face_a_defilement,vue_depasse_largeur_px,vue_depasse_hauteur_px\n";
  int totalScrolling = 0, totalH = 0, viewH = 0, viewV = 0;
  for (const auto& [k, S] : sums) {
    syn += k + "," + std::to_string(S.zones) + "," + std::to_string(S.scrolling) + "," + std::to_string(S.hScroll) + "," + std::to_string(S.controls) + "," + std::to_string(S.hidden) + "," +
           std::to_string(S.worstScroll) + "," + S.worstZone + "," + std::to_string(S.emptyPx) + "," + std::to_string(S.emptyWhileScroll) + "," + std::to_string(std::max(0, S.viewOverX)) + "," +
           std::to_string(std::max(0, S.viewOverY)) + "\n";
    viewH += S.viewOverX > 0 ? 1 : 0;
    viewV += S.viewOverY > 0 ? 1 : 0;
    totalScrolling += S.scrolling;
    totalH += S.hScroll;
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("d02-sd-inventaire.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
    d.getChildFile("d02-sd-synthese.csv").replaceWithText(juce::String::fromUTF8(syn.c_str()));
    for (const auto sz : {juce::Point<int>(1440, 900), juce::Point<int>(960, 640)}) {
      rig.configure(sz.x, sz.y, false);
      for (int tab = 0; tab < rig.m->numTabs(1); ++tab) {
        rig.m->showSubTab(1, tab);
        rig.m->showSubContext(1, tab, 0);
        rig.m->refreshLayout();
        rig.m->refreshNow();
        const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
        juce::FileOutputStream os(d.getChildFile(juce::String("d02-sound-") + juce::String(kTab[std::min(tab, 2)]).toLowerCase() + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"));
        if (os.openedOk()) {
          os.setPosition(0);
          os.truncate();
          juce::PNGImageFormat().writeImageToStream(img, os);
        }
      }
    }
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
  const bool ok = rows > 0;
  TK_CHECK(ok);
  tk::result("SD-INV", ok, "[CONSTAT, aucun seuil juge] etat des lieux de SOUND DESIGN : %d mesures de zones defilantes (3 fenetres x Inspector x onglets x sous-contextes) ; zones qui defilent %d ; "
                           "defilement horizontal dans une zone %d ; vue entiere plus large que la fenetre : %d cas sur %d, plus haute : %d (d02-sd-inventaire.csv, d02-sd-synthese.csv)",
             rows, totalScrolling, totalH, viewH, static_cast<int>(sums.size()), viewV);
}

// ================================================================ D-03 : prototype géométrique de la répartition (SD-PT01)
void testR2DPrototype() {
  // ---- invariants de la fonction pure
  {
    int bad = 0, cases = 0;
    for (int w = 500; w <= 2600; w += 7)
      for (SoundRule r : {SoundRule::Equal, SoundRule::Focus50, SoundRule::Focus60})
        for (int f = 0; f < 3; ++f) {
          ++cases;
          const auto c = computeSoundColumns(w, tok::gap, f, r);
          const bool sum = c.w[0] + c.w[1] + c.w[2] + 2 * tok::gap == w;
          const bool minOk = w < 3 * kSoundRailMin + 2 * tok::gap || (c.w[0] >= kSoundRailMin && c.w[1] >= kSoundRailMin && c.w[2] >= kSoundRailMin);
          // EQ = production actuelle : tiers à gauche et à droite, reste au centre
          const int third = (w - 2 * tok::gap) / 3;
          const bool eq = r != SoundRule::Equal || (c.w[0] == third && c.w[2] == third && c.w[1] == w - 2 * tok::gap - 2 * third);
          const bool focusWidest = r == SoundRule::Equal || c.fellBack || (c.w[static_cast<size_t>(f)] >= c.w[(static_cast<size_t>(f) + 1) % 3]);
          bad += (sum && minOk && eq && focusWidest) ? 0 : 1;
        }
    const bool ok = bad == 0;
    TK_CHECK(ok);
    tk::result("SD-PT01-INV", ok, "computeSoundColumns : %d cas (largeurs 500 a 2600, 3 regles, 3 colonnes en cours) ; somme != largeur, colonne sous 204 px, EQ different de la production ou colonne en cours non la plus large : %d",
               cases, bad);
  }
  SdRig rig;
  auto* probeHost = rig.m;
  if (probeHost == nullptr) {
    tk::result("SD-PT01", false, "editeur indisponible");
    return;
  }
  if (!oldSoundDesign(*rig.m)) return;  // R2-M : SD-PT01 et SD-PT01-NEED retirés avec l'ancienne vue
  static const char* kTab[] = {"ENGINES", "PROCESS", "MODULATION"};
  static const char* kRule[] = {"EQ", "F50", "F60", "NEED", "SOLO"};
  struct Sum {
    int cases = 0, focusScroll = 0, railScroll = 0, anyScroll = 0, worst = 0, tabsBad = 0, fellBack = 0;
    long total = 0;
  };
  std::map<std::string, Sum> sums;
  std::string csv = "onglet,sous_contexte,fenetre,inspector,regle,colonne_en_cours,colonne,largeur,hauteur_dispo,hauteur_necessaire,depassement_px,onglets_locaux_px,onglets_tiennent\n";
  int rows = 0, needCases = 0, needBad = 0;
  const juce::Point<int> sizes[] = {{1440, 900}, {1180, 760}, {960, 640}};
  rig.configure(1440, 900, false);
  for (int tab = 0; tab < rig.m->numTabs(1); ++tab)
    for (int sub = 0; sub < rig.m->numSubContexts(1, tab); ++sub) {
      rig.m->showSubTab(1, tab);
      rig.m->showSubContext(1, tab, sub);
      rig.m->refreshLayout();
      rig.m->refreshNow();
      auto* probe = dynamic_cast<SoundProbe*>(rig.m->currentView());
      if (probe == nullptr) continue;
      const auto cols = probe->soundColumns();
      if (cols.size() != 3) continue;
      for (const auto sz : sizes)
        for (bool insp : {false, true}) {
          const int lw = sz.x - (insp ? tok::inspectorW : 0), lh = sz.y - rig.m->barHeight();
          const int availW = lw - 2 * tok::gap, availH = lh - probe->soundColumnsTop() - tok::gap;
          const std::array<SoundNeed, 3> need{SoundNeed{cols[0].neededHeight, cols[0].tabsWidth}, SoundNeed{cols[1].neededHeight, cols[1].tabsWidth},
                                              SoundNeed{cols[2].neededHeight, cols[2].tabsWidth}};
          for (int f = 0; f < 3; ++f) {  // SOLO : la colonne en cours seule, sur toute la largeur
            auto& S = sums[std::string("SOLO ") + std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : " sans Inspector")];
            const size_t k = static_cast<size_t>(f);
            const int need1 = cols[k].neededHeight(availW), over = std::max(0, need1 - availH);
            const bool tabsOk = cols[k].tabsWidth <= availW;
            csv += std::string(kTab[std::min(tab, 2)]) + "," + std::to_string(sub) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + ",SOLO," +
                   std::to_string(f) + "," + std::to_string(f) + "," + std::to_string(availW) + "," + std::to_string(availH) + "," + std::to_string(need1) + "," + std::to_string(over) + "," +
                   std::to_string(cols[k].tabsWidth) + "," + (tabsOk ? "oui" : "non") + "\n";
            ++rows;
            ++S.cases;
            S.anyScroll += over > 0 ? 1 : 0;
            S.focusScroll += over > 0 ? 1 : 0;
            S.worst = std::max(S.worst, over);
            S.total += over;
            S.tabsBad += tabsOk ? 0 : 1;
          }
          for (int r = 0; r < 4; ++r)
            for (int f = 0; f < (r == 0 ? 1 : 3); ++f) {
              const auto c = r == 3 ? computeSoundColumnsByNeed(availW, tok::gap, f, availH, need) : computeSoundColumns(availW, tok::gap, f, static_cast<SoundRule>(r));
              if (r == 3) {  // invariants de NEED, sur les mesures réelles
                ++needCases;
                const bool sum = c.w[0] + c.w[1] + c.w[2] + 2 * tok::gap == availW;
                const bool minOk = availW - 2 * tok::gap < 3 * kSoundRailMin || (c.w[0] >= kSoundRailMin && c.w[1] >= kSoundRailMin && c.w[2] >= kSoundRailMin);
                needBad += (sum && minOk) ? 0 : 1;
              }
              auto& S = sums[std::string(kRule[r]) + " " + std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : " sans Inspector")];
              ++S.cases;
              S.fellBack += c.fellBack ? 1 : 0;
              bool any = false, rail = false, foc = false;
              for (size_t k = 0; k < 3; ++k) {
                const int need = cols[k].neededHeight(c.w[k]);
                const int over = std::max(0, need - availH);
                const bool tabsOk = cols[k].tabsWidth <= c.w[k];
                csv += std::string(kTab[std::min(tab, 2)]) + "," + std::to_string(sub) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + "," + kRule[r] + "," +
                       (r == 0 ? "-" : std::to_string(f)) + "," + std::to_string(k) + "," + std::to_string(c.w[k]) + "," + std::to_string(availH) + "," + std::to_string(need) + "," +
                       std::to_string(over) + "," + std::to_string(cols[k].tabsWidth) + "," + (tabsOk ? "oui" : "non") + "\n";
                ++rows;
                any = any || over > 0;
                if (r != 0 && static_cast<int>(k) == f) foc = foc || over > 0;
                else rail = rail || over > 0;
                S.worst = std::max(S.worst, over);
                S.total += over;
                S.tabsBad += tabsOk ? 0 : 1;
              }
              S.anyScroll += any ? 1 : 0;
              S.focusScroll += foc ? 1 : 0;
              S.railScroll += rail ? 1 : 0;
            }
        }
    }
  std::string syn = "regle_fenetre,cas,cas_avec_defilement,colonne_en_cours_defile,autre_colonne_defile,pire_depassement_px,depassement_cumule_px,onglets_locaux_trop_larges,repli_sur_EQ\n";
  for (const auto& [k, S] : sums)
    syn += k + "," + std::to_string(S.cases) + "," + std::to_string(S.anyScroll) + "," + std::to_string(S.focusScroll) + "," + std::to_string(S.railScroll) + "," + std::to_string(S.worst) + "," +
           std::to_string(S.total) + "," + std::to_string(S.tabsBad) + "," + std::to_string(S.fellBack) + "\n";
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("d03-sd-pt01.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
    d.getChildFile("d03-sd-pt01-synthese.csv").replaceWithText(juce::String::fromUTF8(syn.c_str()));
    rig.configure(1440, 900, false);
  }
  rig.m->showSpace(0);
  const bool ok = rows > 0;
  TK_CHECK(ok);
  tk::result("SD-PT01", ok, "[CONSTAT, aucun seuil juge] prototype de repartition : %d mesures de colonnes (3 fenetres x Inspector x onglets x sous-contextes x regles EQ, F50, F60, NEED, SOLO x colonne en cours) (d03-sd-pt01.csv, d03-sd-pt01-synthese.csv)", rows);
  const bool okN = needCases > 0 && needBad == 0;
  TK_CHECK(okN);
  tk::result("SD-PT01-NEED", okN, "regle NEED sur les panneaux reels : %d cas ; somme != largeur ou colonne sous 204 px : %d", needCases, needBad);
}

// ================================================================ D-04 : balayage du seuil NEED / SOLO (SD-PT02)
void testR2DThreshold() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("SD-PT02", false, "editeur indisponible");
    return;
  }
  if (!oldSoundDesign(*rig.m)) return;  // R2-M : SD-PT02, SD-SHARE et SD-PT02-INV retirés avec l'ancienne vue
  const auto set = [&rig](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  struct Acc {
    int cases = 0, needFocus = 0, needAny = 0, solo = 0, tabsBad = 0, tFocus = 0, tAny = 0, tTabsBad = 0, tAnyNoShare = 0;
  };
  std::map<std::pair<int, int>, Acc> acc[2];  // [état du préréglage] (hauteur, largeur)
  int invCases = 0, invBad = 0, shareCases = 0, shareWithSurplus = 0, shareBad = 0;
  rig.configure(1440, 900, false);
  for (int state = 0; state < 2; ++state) {
    if (state == 1) {  // préréglage « chargé »
      for (ParamId id : {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType, ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type, ParamId::WtZAType, ParamId::WtSync}) set(id, 1.0f);
      for (ParamId id : {ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type, ParamId::WtZBType}) set(id, 2.0f);
      set(ParamId::OutLimiter, 1.0f);
      rig.m->refreshNow();
    }
    for (int tab = 0; tab < rig.m->numTabs(1); ++tab)
      for (int sub = 0; sub < rig.m->numSubContexts(1, tab); ++sub) {
        rig.m->showSubTab(1, tab);
        rig.m->showSubContext(1, tab, sub);
        rig.m->refreshLayout();
        rig.m->refreshNow();
        auto* probe = dynamic_cast<SoundProbe*>(rig.m->currentView());
        if (probe == nullptr) continue;
        const auto cols = probe->soundColumns();
        if (cols.size() != 3) continue;
        const std::array<SoundNeed, 3> need{SoundNeed{cols[0].neededHeight, cols[0].tabsWidth}, SoundNeed{cols[1].neededHeight, cols[1].tabsWidth},
                                            SoundNeed{cols[2].neededHeight, cols[2].tabsWidth}};
        for (int vh : {558, 678, 818})
          for (int vw = 660; vw <= 1500; vw += 20) {
            const int availW = vw - 2 * tok::gap, availH = vh - probe->soundColumnsTop() - tok::gap;
            for (int f = 0; f < 3; ++f) {
              auto& A = acc[state][{vh, vw}];
              ++A.cases;
              const auto c = computeSoundColumnsByNeed(availW, tok::gap, f, availH, need);
              bool any = false;
              for (size_t k = 0; k < 3; ++k) {
                const bool over = cols[k].neededHeight(c.w[k]) > availH;
                any = any || over;
                if (static_cast<int>(k) == f && over) ++A.needFocus;
                A.tabsBad += cols[k].tabsWidth > c.w[k] ? 1 : 0;
              }
              A.needAny += any ? 1 : 0;
              {  // NEED-T
                const auto t = computeSoundColumnsNeedT(availW, tok::gap, f, availH, need);
                bool anyT = false;
                int floors = 0;
                bool under = false;
                for (size_t k = 0; k < 3; ++k) {
                  const bool over = cols[k].neededHeight(t.w[k]) > availH;
                  anyT = anyT || over;
                  if (static_cast<int>(k) == f && over) ++A.tFocus;
                  A.tTabsBad += cols[k].tabsWidth > t.w[k] ? 1 : 0;
                  const int fl = std::max(kSoundRailMin, cols[k].tabsWidth);
                  floors += fl;
                  under = under || t.w[k] < fl;
                }
                A.tAny += anyT ? 1 : 0;
                {  // règle précédente : toute la place en trop à la colonne en cours
                  auto prev = t.need;
                  if (t.surplus > 0) prev[static_cast<size_t>(f)] += t.surplus;
                  else prev = t.w;
                  bool anyP = false;
                  for (size_t k = 0; k < 3; ++k) anyP = anyP || cols[k].neededHeight(prev[k]) > availH;
                  A.tAnyNoShare += anyP ? 1 : 0;
                }
                ++invCases;
                const bool sum = t.w[0] + t.w[1] + t.w[2] + 2 * tok::gap == availW;
                invBad += (sum && (floors > availW - 2 * tok::gap || !under)) ? 0 : 1;
                {  // SD-SHARE : partage de la place en trop
                  ++shareCases;
                  const size_t ff = static_cast<size_t>(f), aa = (ff + 1) % 3, bb = (ff + 2) % 3;
                  bool okS = sum;
                  if (t.surplus > 0) {
                    ++shareWithSurplus;
                    const int gf = t.w[ff] - t.need[ff], ga = t.w[aa] - t.need[aa], gb = t.w[bb] - t.need[bb];
                    okS = okS && gf >= 0 && ga >= 0 && gb >= 0 && gf >= ga && gf >= gb && std::abs(ga - gb) <= 1 && gf + ga + gb == t.surplus;
                  }
                  shareBad += okS ? 0 : 1;
                }
              }
              A.solo += cols[static_cast<size_t>(f)].neededHeight(availW) > availH ? 1 : 0;
            }
          }
      }
  }
  // retour au préréglage initial (valeurs par défaut)
  for (ParamId id : {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType, ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type, ParamId::WtZAType, ParamId::WtSync,
                     ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type, ParamId::WtZBType, ParamId::OutLimiter})
    set(id, paramSpec(id).defaultValue);
  std::string csv = "prereglage,hauteur_vue,largeur_vue,cas,need_colonne_en_cours_defile,need_une_colonne_defile,solo_defile,need_onglets_locaux_trop_larges,needt_colonne_en_cours_defile,needt_une_colonne_defile,needt_onglets_locaux_trop_larges\n";
  int rows = 0;
  for (int state = 0; state < 2; ++state)
    for (const auto& [k, A] : acc[state]) {
      csv += std::string(state == 0 ? "initial" : "charge") + "," + std::to_string(k.first) + "," + std::to_string(k.second) + "," + std::to_string(A.cases) + "," + std::to_string(A.needFocus) + "," +
             std::to_string(A.needAny) + "," + std::to_string(A.solo) + "," + std::to_string(A.tabsBad) + "," + std::to_string(A.tFocus) + "," + std::to_string(A.tAny) + "," +
             std::to_string(A.tTabsBad) + "\n";
      ++rows;
    }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("d04-sd-pt02.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
  }
  rig.m->showSpace(0);
  const bool ok = rows == 2 * 3 * 43;
  TK_CHECK(ok);
  tk::result("SD-PT02", ok, "[CONSTAT, aucun seuil juge] balayage NEED / SOLO : %d lignes (2 etats du prereglage x 3 hauteurs x 43 largeurs de 660 a 1500 px) (d04-sd-pt02.csv)", rows);
  const bool okI = invCases > 0 && invBad == 0;
  TK_CHECK(okI);
  // SD-SHARE : aucun cas ne défile davantage qu'avec la règle précédente (table de référence : besoin seul, sans partage)
  int worse = 0, widths = 0;
  for (int state = 0; state < 2; ++state)
    for (const auto& [k, A] : acc[state]) {
      ++widths;
      worse += A.tAny > A.tAnyNoShare ? 1 : 0;
    }
  const bool okS = shareCases > 0 && shareBad == 0 && shareWithSurplus > 0 && worse == 0;
  TK_CHECK(okS);
  tk::result("SD-SHARE", okS, "partage 2 : 1 : 1 de la place en trop : %d cas dont %d avec place en trop ; somme, besoin tenu ou parts incorrectes : %d ; largeurs ou une colonne defile davantage qu'avec "
                              "le besoin seul : %d sur %d", shareCases, shareWithSurplus, shareBad, worse, widths);
  tk::result("SD-PT02-INV", okI, "regle NEED-T sur les panneaux reels : %d cas ; somme != largeur ou colonne sous son plancher (onglets locaux, 204 px) : %d", invCases, invBad);
}

// ================================================================ D-04 : répartition de production (SD-LAY, WS-S07, WS-S08, SD-SOLO-NAV, WS-S05)
void testR2DLayout() {
  SdRig rig;
  if (rig.m == nullptr) {
    for (const char* id : {"SD-LAY", "WS-S07", "WS-S08", "SD-SOLO-NAV", "WS-S05"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  const auto probeOf = [&rig] { return dynamic_cast<SoundProbe*>(rig.m->currentView()); };
  rig.m->showSpace(1);
  if (probeOf() == nullptr) {  // R2-M : nouvelle vue (sans colonnes) : critères généraux remesurés ; SD-LAY retiré avec l'ancienne vue
    wsLayoutV2(rig);
    soloNavV2(rig);
    return;
  }
  const auto go = [&rig](int tab, int sub) {
    rig.m->showSubTab(1, tab);
    rig.m->showSubContext(1, tab, sub);
    rig.m->refreshLayout();
    rig.m->refreshNow();
  };
  // ---- SD-LAY, WS-S07, WS-S08
  {
    int configs = 0, cases = 0, bad = 0, three = 0, solo = 0, hOver = 0, hOverNominal = 0, innerH = 0, belowMin = 0;
    std::string first;
    const juce::Point<int> sizes[] = {{1920, 1200}, {1440, 900}, {1180, 760}, {960, 640}};
    for (const auto sz : sizes)
      for (bool insp : {false, true})
        for (int z : {75, 100, 150}) {
          rig.configure(sz.x, sz.y, insp, z);
          ++configs;
          for (int tab = 0; tab < rig.m->numTabs(1); ++tab)
            for (int sub = 0; sub < rig.m->numSubContexts(1, tab); ++sub) {
              go(tab, sub);
              auto* pr = probeOf();
              auto* view = rig.m->currentView();
              if (pr == nullptr || view == nullptr) continue;
              juce::Viewport* outer = nullptr;
              for (auto* a = view->getParentComponent(); a != nullptr && outer == nullptr; a = a->getParentComponent()) outer = dynamic_cast<juce::Viewport*>(a);
              const int logicalW = outer != nullptr ? outer->getWidth() : view->getWidth();
              if (logicalW < 640) {  // sous le minimum de la vue : défilement de la vue admis, hors critère
                ++belowMin;
                continue;
              }
              for (int f = 0; f < 3; ++f) {
                pr->setSoundFocus(f);
                ++cases;
                std::string why;
                const bool wantSolo = view->getWidth() < 1080;
                if (pr->soundSolo() != wantSolo) why = "disposition";
                if (outer != nullptr && view->getWidth() > outer->getMaximumVisibleWidth()) {
                  ++hOver;
                  hOverNominal += (sz.x == 1440 && insp && z == 100) ? 1 : 0;
                  if (why.empty()) why = "vue plus large que sa fenetre";
                }
                walk(*view, [&](juce::Component& c) {
                  if (auto* vp = dynamic_cast<juce::Viewport*>(&c); vp != nullptr && vp->isShowing() && vp->getViewedComponent() != nullptr &&
                                                                   vp->getViewedComponent()->getWidth() > vp->getMaximumVisibleWidth())
                    ++innerH;
                });
                const auto cols = pr->soundColumns();
                juce::Component* col[3] = {pr->soundColumn(0), pr->soundColumn(1), pr->soundColumn(2)};
                if (pr->soundSolo()) {
                  ++solo;
                  int vis = 0;
                  for (int k = 0; k < 3; ++k) vis += col[k]->isVisible() ? 1 : 0;
                  auto* sel = dynamic_cast<TabStrip*>(pr->soundSelector());
                  const auto b = col[f]->getBounds();
                  const bool full = b.getX() == tok::gap && b.getRight() == view->getWidth() - tok::gap && b.getBottom() == view->getHeight() - tok::gap;
                  if (why.empty() && !(vis == 1 && col[f]->isVisible() && full)) why = "SOLO : colonne";
                  if (why.empty() && !(sel != nullptr && sel->isShowing() && sel->count() == 3 && sel->current() == f && sel->getRight() <= view->getWidth() && sel->textFits()))
                    why = "SOLO : selecteur";
                } else {
                  ++three;
                  const int availW = view->getWidth() - 2 * tok::gap, top = pr->soundColumnsTop(), availH = view->getHeight() - top - tok::gap;
                  const std::array<SoundNeed, 3> need{SoundNeed{cols[0].neededHeight, cols[0].tabsWidth}, SoundNeed{cols[1].neededHeight, cols[1].tabsWidth},
                                                      SoundNeed{cols[2].neededHeight, cols[2].tabsWidth}};
                  const auto c = computeSoundColumnsNeedT(availW, tok::gap, f, availH, need);
                  int x = tok::gap;
                  for (size_t k = 0; k < 3; ++k) {
                    const juce::Rectangle<int> exp(x, top, c.w[k], availH);
                    if (why.empty() && (!col[k]->isVisible() || col[k]->getBounds() != exp)) why = "bornes de colonne";
                    if (why.empty() && c.w[k] < std::max(kSoundRailMin, cols[k].tabsWidth)) why = "colonne sous son plancher";
                    x += c.w[k] + tok::gap;
                  }
                  if (why.empty() && pr->soundSelector()->isVisible()) why = "selecteur visible en trois colonnes";
                  if (why.empty() && !(dynamic_cast<Plate*>(col[f]) != nullptr && dynamic_cast<Plate*>(col[f])->active())) why = "marque de la colonne en cours";
                }
                if (!why.empty()) {
                  ++bad;
                  if (first.empty())
                    first = why + " (" + std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : "") + " zoom " + std::to_string(z) + ", onglet " + std::to_string(tab) + " sous-contexte " +
                            std::to_string(sub) + " colonne " + std::to_string(f) + ", vue " + std::to_string(view->getWidth()) + " px)";
                }
              }
              pr->setSoundFocus(0);
            }
        }
    const bool ok = cases > 0 && bad == 0 && three > 0 && solo > 0;
    TK_CHECK(ok);
    tk::result("SD-LAY", ok, "%d configurations (4 fenetres x Inspector x zooms 75, 100, 150), %d cas (onglets x sous-contextes x colonne en cours) : trois colonnes %d, SOLO %d, "
                             "sous le minimum de 640 px (hors critere) %d contextes ; ecarts %d%s%s",
               configs, cases, three, solo, belowMin, bad, first.empty() ? "" : " ; premier : ", first.c_str());
    const bool ok7 = cases > 0 && hOverNominal == 0 && innerH == 0;
    TK_CHECK(ok7);
    tk::result("WS-S07", ok7, "nominal 1440x900, Inspector ancre, zoom 100 : vue plus large que sa fenetre %d cas ; zones internes a defilement horizontal (toutes configurations) %d", hOverNominal, innerH);
    const bool ok8 = cases > 0 && hOver == 0 && innerH == 0;
    TK_CHECK(ok8);
    tk::result("WS-S08", ok8, "toutes configurations de largeur logique >= 640 px (%d cas) : vue plus large que sa fenetre %d ; zones internes a defilement horizontal %d", cases, hOver, innerH);
  }
  // ---- SD-SOLO-NAV (WS-S09) et WS-S05
  {
    rig.configure(960, 640, false);
    go(0, 0);
    auto* pr = probeOf();
    auto* sel = pr != nullptr ? dynamic_cast<TabStrip*>(pr->soundSelector()) : nullptr;
    int bad = 0;
    std::string first;
    const auto fail = [&](const char* w) {
      ++bad;
      if (first.empty()) first = w;
    };
    if (pr == nullptr || sel == nullptr || !pr->soundSolo()) fail("SOLO attendu a 960x640");
    else {
      if (sel->getTitle().isEmpty()) fail("nom accessible du selecteur");
      // au clic : chaque position
      for (int k = 0; k < 3; ++k) {
        const auto pt = juce::Point<int>(static_cast<int>((static_cast<float>(k) + 0.5f) * static_cast<float>(sel->getWidth()) / 3.0f), sel->getHeight() / 2);
        juce::Component* hit = nullptr;
        int cur = -1;
        for (int x = 2; x < sel->getWidth() - 2 && cur != k; x += 3) {  // position du segment k (largeurs R1 inégales)
          const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), juce::Point<float>(static_cast<float>(x), static_cast<float>(pt.y)), juce::ModifierKeys::leftButtonModifier, 0.0f, 0.0f,
                                   0.0f, 0.0f, 0.0f, sel, sel, juce::Time::getCurrentTime(), juce::Point<float>(static_cast<float>(x), static_cast<float>(pt.y)), juce::Time::getCurrentTime(), 1, false);
          sel->mouseDown(e);
          cur = sel->current();
        }
        juce::ignoreUnused(hit);
        if (cur != k || pr->soundFocus() != k || !pr->soundColumn(k)->isVisible()) fail("selecteur au clic");
      }
      // au clavier : flèches
      pr->setSoundFocus(0);
      sel->grabKeyboardFocus();
      for (int k = 1; k < 3; ++k) {
        sel->keyPressed(juce::KeyPress(juce::KeyPress::rightKey));
        if (pr->soundFocus() != k || !pr->soundColumn(k)->isVisible()) fail("selecteur au clavier");
      }
      // onglet local conservé après un aller-retour
      pr->setSoundFocus(2);
      TabStrip* local = nullptr;
      walk(*pr->soundColumn(2), [&](juce::Component& c) {
        if (local == nullptr)
          if (auto* t = dynamic_cast<TabStrip*>(&c); t != nullptr && t->isVisible()) local = t;
      });
      if (local == nullptr || local->count() < 3) fail("onglets locaux FM introuvables");
      else {
        local->setCurrent(2);
        if (local->onChange) local->onChange(2);
        pr->setSoundFocus(0);
        pr->setSoundFocus(2);
        if (local->current() != 2) fail("onglet local perdu");
      }
    }
    const bool ok = bad == 0;
    TK_CHECK(ok);
    tk::result("SD-SOLO-NAV", ok, "SOLO a 960x640 : trois colonnes atteintes par le selecteur au clic et au clavier, onglet local conserve apres aller-retour, nom accessible : ecarts %d%s%s", bad,
               first.empty() ? "" : " ; premier : ", first.c_str());
    // WS-S05 : mêmes composants avant et après changement de colonne en cours et passage trois colonnes <-> SOLO
    const auto snapshot = [&] {
      std::vector<juce::Component*> v;
      auto* view = rig.m->currentView();
      if (view != nullptr)
        walk(*view, [&](juce::Component& c) {
          if (dynamic_cast<BoundControl*>(&c) != nullptr) v.push_back(&c);
        });
      std::sort(v.begin(), v.end());
      return v;
    };
    rig.configure(1440, 900, false);
    go(0, 0);
    const auto before = snapshot();
    for (int f = 0; f < 3; ++f) probeOf()->setSoundFocus(f);
    rig.configure(960, 640, false);
    for (int f = 0; f < 3; ++f) probeOf()->setSoundFocus(f);
    rig.configure(1440, 900, false);
    probeOf()->setSoundFocus(0);
    go(0, 0);
    const auto after = snapshot();
    const bool ok5 = !before.empty() && before == after;
    TK_CHECK(ok5);
    tk::result("WS-S05", ok5, "changement de colonne en cours, trois colonnes -> SOLO -> trois colonnes : commandes avant %d, apres %d, memes composants %d", static_cast<int>(before.size()),
               static_cast<int>(after.size()), before == after ? 1 : 0);
  }
  // captures de production (pièces pour le propriétaire, aucun critère)
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    struct Shot {
      int w, h;
      bool insp;
      int tab, focus;
      const char* file;
    };
    const Shot shots[] = {{1440, 900, false, 0, 2, "d04-sound-engines-1440x900-fm.png"},          {1440, 900, false, 0, 0, "d04-sound-engines-1440x900-wt.png"},
                          {1440, 900, true, 0, 2, "d04-sound-engines-1440x900-inspector-fm.png"}, {1440, 900, false, 1, 0, "d04-sound-process-1440x900.png"},
                          {1440, 900, false, 2, 0, "d04-sound-modulation-1440x900.png"},          {960, 640, false, 0, 2, "d04-sound-engines-960x640-fm.png"},
                          {960, 640, false, 0, 0, "d04-sound-engines-960x640-wt.png"},            {960, 640, false, 1, 0, "d04-sound-process-960x640.png"}};
    for (const auto& sh : shots) {
      rig.configure(sh.w, sh.h, sh.insp);
      go(sh.tab, 0);
      if (auto* pr = probeOf()) pr->setSoundFocus(sh.focus);
      rig.m->refreshNow();
      const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
      juce::FileOutputStream os(d.getChildFile(sh.file));
      if (os.openedOk()) {
        os.setPosition(0);
        os.truncate();
        juce::PNGImageFormat().writeImageToStream(img, os);
      }
      if (auto* pr = probeOf()) pr->setSoundFocus(0);
    }
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ================================================================ D-05 : changements de type et de mode (SD-TYPE, constat)
void testR2DTypeChange() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("SD-TYPE", false, "editeur indisponible");
    return;
  }
  rig.configure(1440, 900, false);
  const auto settle = [&rig] {
    for (int i = 0; i < 8; ++i) rig.m->refreshNow();
  };
  const auto controls = [&rig] {
    std::map<juce::Component*, int> v;  // composant -> paramètre
    if (auto* view = rig.m->currentView())
      walk(*view, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) v[&c] = idx(b->boundId());
      });
    return v;
  };
  std::string csv = "onglet,sous_contexte,parametre,valeur_essayee,commandes_avant,commandes_detruites_ou_creees,commande_modifiee_detruite,focus_clavier_conserve,position_inchangee\n";
  int tested = 0, restructuring = 0, selfDestroyed = 0, focusLost = 0, moved = 0, maxDestroyed = 0;
  int recreated = 0, movedInPanel = 0, focusUnchecked = 0;  // SD-TYPE-K
  std::string firstK;
  std::string worst;
  for (int tab = 0; tab < rig.m->numTabs(1); ++tab)
    for (int sub = 0; sub < rig.m->numSubContexts(1, tab); ++sub) {
      rig.m->showSubTab(1, tab);
      rig.m->showSubContext(1, tab, sub);
      rig.m->refreshLayout();
      settle();
      std::vector<ParamId> ids;
      for (const auto& [c, pid] : controls()) {
        const auto& sp = paramSpec(static_cast<ParamId>(pid));
        if (sp.type == ParamType::Choice || sp.type == ParamType::Bool) ids.push_back(static_cast<ParamId>(pid));
      }
      std::sort(ids.begin(), ids.end());
      ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
      for (ParamId pid : ids) {
        const auto& sp = paramSpec(pid);
        const float orig = rig.p->parameters().base(idx(pid));
        int worstDestroyed = -1, selfD = 0, focusKept = 1, same = 1, before = 0, recreatedHere = 0, sameInPanel = 1;
        float tried = orig;
        for (float v = sp.minValue; v <= sp.maxValue + 0.5f; v += 1.0f) {
          if (std::abs(v - orig) < 0.5f) continue;
          const auto c0 = controls();
          BoundControl* target = nullptr;
          juce::Component* tc = nullptr;
          for (const auto& [c, id] : c0)
            if (id == idx(pid)) {
              tc = c;
              target = dynamic_cast<BoundControl*>(c);
            }
          if (target == nullptr) break;
          auto* view = rig.m->currentView();
          const auto pos0 = view->getLocalArea(tc, tc->getLocalBounds());
          const auto inPanel0 = tc->getBounds();
          juce::Component* const parent0 = tc->getParentComponent();
          tc->grabKeyboardFocus();
          const bool hadFocus = juce::Component::getCurrentlyFocusedComponent() == tc;
          target->userSet(v);
          settle();
          const auto c1 = controls();
          int destroyed = 0;
          for (const auto& [c, id] : c0) destroyed += c1.count(c) == 0 ? 1 : 0;
          for (const auto& [c, id] : c1) destroyed += c0.count(c) == 0 ? 1 : 0;  // D-05 : créées aussi (composition changée)
          juce::Component* tc1 = nullptr;
          for (const auto& [c, id] : c1)
            if (id == idx(pid)) tc1 = c;
          if (destroyed > worstDestroyed) {
            worstDestroyed = destroyed;
            tried = v;
            before = static_cast<int>(c0.size());
            selfD = c1.count(tc) == 0 ? 1 : 0;
            auto* fc = juce::Component::getCurrentlyFocusedComponent();
            auto* fb = dynamic_cast<BoundControl*>(fc);
            focusKept = !hadFocus ? -1 : ((fb != nullptr && fb->boundId() == pid) ? 1 : 0);
            same = (tc1 != nullptr && view->getLocalArea(tc1, tc1->getLocalBounds()) == pos0) ? 1 : 0;
            sameInPanel = (tc1 != nullptr && tc1->getParentComponent() == parent0 && tc1->getBounds() == inPanel0) ? 1 : 0;
            // commandes dont le paramètre reste visible mais dont le composant a changé : recréées à tort
            recreatedHere = 0;
            for (const auto& [c, id2] : c0) {
              if (c1.count(c) != 0) continue;
              for (const auto& [d2, id3] : c1)
                if (id3 == id2) {
                  ++recreatedHere;
                  break;
                }
            }
          }
          // retour à la valeur d'origine par le même chemin
          for (const auto& [c, id] : c1)
            if (id == idx(pid))
              if (auto* b = dynamic_cast<BoundControl*>(c)) {
                b->userSet(orig);
                break;
              }
          settle();
        }
        if (worstDestroyed < 0) continue;
        ++tested;
        csv += std::string(tab == 0 ? "ENGINES" : tab == 1 ? "PROCESS" : "MODULATION") + "," + std::to_string(sub) + "," + sp.stableId + "," + std::to_string(static_cast<int>(tried)) + "," +
               std::to_string(before) + "," + std::to_string(worstDestroyed) + "," + std::to_string(selfD) + "," + std::to_string(focusKept) + "," + std::to_string(same) + "\n";
        if (worstDestroyed > 0) {
          ++restructuring;
          selfDestroyed += selfD;
          recreated += recreatedHere;
          movedInPanel += sameInPanel ? 0 : 1;
          focusUnchecked += focusKept < 0 ? 1 : 0;
          if (firstK.empty() && (selfD != 0 || focusKept == 0 || recreatedHere != 0 || !sameInPanel)) firstK = sp.stableId;
          focusLost += focusKept == 0 ? 1 : 0;
          moved += same ? 0 : 1;
          if (worstDestroyed > maxDestroyed) {
            maxDestroyed = worstDestroyed;
            worst = sp.stableId;
          }
        }
      }
    }
  while (rig.p->undo()) {
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("d05-sd-type.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
  }
  rig.m->showSpace(0);
  const bool ok = tested > 0;
  TK_CHECK(ok);
  tk::result("SD-TYPE", ok, "[CONSTAT, aucun seuil juge] %d commandes de choix ou d'interrupteur essayees ; changent la composition d'un panneau : %d ; parmi elles : commande modifiee elle-meme detruite %d, "
                            "focus clavier perdu %d, position changee %d ; pire cas : %d commandes detruites ou creees (%s) (d05-sd-type.csv)",
             tested, restructuring, selfDestroyed, focusLost, moved, maxDestroyed, worst.c_str());
  const bool okK = restructuring > 0 && selfDestroyed == 0 && focusLost == 0 && recreated == 0 && movedInPanel == 0 && focusUnchecked == 0;
  TK_CHECK(okK);
  tk::result("SD-TYPE-K", okK, "%d commandes qui changent la composition de leur panneau : commande modifiee detruite %d, focus clavier perdu %d (non verifiable %d), position dans le panneau changee %d, "
                              "commandes recreees alors que leur parametre reste %d%s%s",
             restructuring, selfDestroyed, focusLost, focusUnchecked, movedInPanel, recreated, firstK.empty() ? "" : " ; premier : ", firstK.c_str());
}

// ================================================================ D-06 : paramètres conditionnels masqués (SD-COND, constat)
void testR2DConditional() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("SD-COND", false, "editeur indisponible");
    return;
  }
  rig.configure(1440, 900, false);
  const auto settle = [&rig] {
    for (int i = 0; i < 8; ++i) rig.m->refreshNow();
  };
  const auto visible = [&rig] {
    std::map<int, BoundControl*> v;  // paramètre -> commande visible
    if (auto* view = rig.m->currentView())
      walk(*view, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) v[idx(b->boundId())] = b;
      });
    return v;
  };
  std::string csv = "onglet,sous_contexte,parametre_masque,apparait_avec,valeur\n";
  std::map<int, int> hiddenAll;  // paramètre masqué -> nombre de contextes
  int contexts = 0, contextsWithHidden = 0, worst = 0, visibleTotal = 0;
  std::string worstCtx;
  for (int tab = 0; tab < rig.m->numTabs(1); ++tab)
    for (int sub = 0; sub < rig.m->numSubContexts(1, tab); ++sub) {
      rig.m->showSubTab(1, tab);
      rig.m->showSubContext(1, tab, sub);
      rig.m->refreshLayout();
      settle();
      ++contexts;
      const auto v0 = visible();
      visibleTotal += static_cast<int>(v0.size());
      std::map<int, std::pair<int, int>> hidden;  // masqué -> (commande, valeur)
      for (const auto& [pid, b0] : v0) {
        const auto& sp = paramSpec(static_cast<ParamId>(pid));
        if (sp.type != ParamType::Choice && sp.type != ParamType::Bool) continue;
        const float orig = rig.p->parameters().base(pid);
        for (float val = sp.minValue; val <= sp.maxValue + 0.5f; val += 1.0f) {
          if (std::abs(val - orig) < 0.5f) continue;
          auto cur = visible();
          if (cur.count(pid) == 0) break;
          cur[pid]->userSet(val);
          settle();
          for (const auto& [p2, b2] : visible())
            if (v0.count(p2) == 0 && hidden.count(p2) == 0) hidden[p2] = {pid, static_cast<int>(val)};
          auto back = visible();
          if (back.count(pid) != 0) back[pid]->userSet(orig);
          settle();
        }
      }
      const std::string ctx = std::string(tab == 0 ? "ENGINES" : tab == 1 ? "PROCESS" : "MODULATION") + "," + std::to_string(sub);
      for (const auto& [p2, how] : hidden) {
        csv += ctx + "," + paramSpec(static_cast<ParamId>(p2)).stableId + "," + paramSpec(static_cast<ParamId>(how.first)).stableId + "," + std::to_string(how.second) + "\n";
        ++hiddenAll[p2];
      }
      contextsWithHidden += hidden.empty() ? 0 : 1;
      if (static_cast<int>(hidden.size()) > worst) {
        worst = static_cast<int>(hidden.size());
        worstCtx = ctx;
      }
    }
  while (rig.p->undo()) {
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
    const juce::File d(juce::String::fromUTF8(dir));
    d.createDirectory();
    d.getChildFile("d06-sd-cond.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
  }
  rig.m->showSpace(0);
  const bool ok = contexts > 0;
  TK_CHECK(ok);
  tk::result("SD-COND", ok, "[CONSTAT, aucun seuil juge] %d contextes de SOUND DESIGN, prereglage initial : %d parametres conditionnels distincts masques (visibles seulement apres un changement de type ou de mode), "
                            "dans %d contextes ; pire contexte : %d (%s) ; commandes visibles cumulees %d (d06-sd-cond.csv)",
             contexts, static_cast<int>(hiddenAll.size()), contextsWithHidden, worst, worstCtx.c_str(), visibleTotal);
}

// ================================================================ D-07 (EC-42) : monture d'éditeur gardée en image (BEZEL-ID)
void testR2DBezelCache() {
  const auto render = [](float scale, juce::Rectangle<int> local, const std::function<void(juce::Graphics&)>& paint) {
    juce::Image img(juce::Image::ARGB, juce::roundToInt(local.getWidth() * scale) + 2, juce::roundToInt(local.getHeight() * scale) + 2, true);
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(scale));
    paint(g);
    return img;
  };
  const auto maxDiff = [](const juce::Image& a, const juce::Image& b, int& pixels) {
    int worst = 0;
    for (int y = 0; y < a.getHeight(); ++y)
      for (int x = 0; x < a.getWidth(); ++x) {
        const auto p = a.getPixelAt(x, y), q = b.getPixelAt(x, y);
        const int d = std::max({std::abs(p.getRed() - q.getRed()), std::abs(p.getGreen() - q.getGreen()), std::abs(p.getBlue() - q.getBlue()), std::abs(p.getAlpha() - q.getAlpha())});
        if (d > 0) ++pixels;
        worst = std::max(worst, d);
      }
    return worst;
  };
  struct Kind {
    const char* name;
    sbd::r2::Domain domain;
    const char* title;
    const char* source;
    sbd::r2::HudNature nature;
    juce::Rectangle<int> size;
  };
  const Kind kinds[] = {{"enveloppe", sbd::r2::Domain::Mod, "ENVELOPE AMP", "DAHDSR (positions = parameter range)", sbd::r2::HudNature::Base, {0, 0, 720, 150}},
                        {"courbe", sbd::r2::Domain::Mod, "LFO CUSTOM SHAPE", "4 points", sbd::r2::HudNature::Base, {0, 0, 330, 150}},
                        {"optical", sbd::r2::Domain::Wt, "Z ORDER", "parameters", sbd::r2::HudNature::State, {0, 0, 250, 78}}};
  int cases = 0, exactBad = 0, exactPixels = 0, fracWorst = 0, hits = 0;
  std::string first;
  for (float scale : {1.0f, 2.0f, 1.5f})
    for (const auto& k : kinds) {
      sbd::r2::HudMountCache cache;  // un cache par composant, gardé d'une étape à l'autre
      for (int step = 0; step < 4; ++step) {  // données initiales, titre changé, source changée, taille changée
        sbd::r2::HudMount m;
        m.domain = k.domain;
        m.title = step >= 1 ? juce::String(k.title) + " B" : juce::String(k.title);
        m.source = step >= 2 ? juce::String("5 points") : juce::String(k.source);
        m.natures = {k.nature};
        const auto local = step >= 3 ? k.size.withWidth(k.size.getWidth() - 37).withHeight(k.size.getHeight() - 11) : k.size;
        const auto direct = render(scale, local, [&](juce::Graphics& g) { sbd::r2::paintHudBezel(g, local, m); });
        const auto cached1 = render(scale, local, [&](juce::Graphics& g) { sbd::r2::paintHudBezel(g, local, m, &cache); });
        const auto cached2 = render(scale, local, [&](juce::Graphics& g) { sbd::r2::paintHudBezel(g, local, m, &cache); });  // second rendu : image réutilisée
        hits += cache.holdsImage() ? 1 : 0;
        for (const auto* img : {&cached1, &cached2}) {
          int px = 0;
          const int worst = maxDiff(direct, *img, px);
          ++cases;
          if (scale == 1.5f) fracWorst = std::max(fracWorst, worst);
          else if (worst != 0) {
            ++exactBad;
            exactPixels += px;
            if (first.empty()) first = std::string(k.name) + " echelle " + std::to_string(static_cast<int>(scale)) + " etape " + std::to_string(step);
          }
        }
      }
    }
  const bool ok = cases == 72 && exactBad == 0 && hits > 0;
  TK_CHECK(ok);
  tk::result("BEZEL-ID", ok, "monture d'editeur gardee en image contre rendu direct (paintHudBezel) : %d comparaisons (3 montures x 4 etapes x 2 rendus x echelles 1, 2 et 1,5) ; echelles 1 et 2 : "
                             "comparaisons differentes %d (%d pixels)%s%s ; image effectivement gardee %d fois ; echelle 1,5 (information) : ecart maximal par canal %d sur 255",
             cases, exactBad, exactPixels, first.empty() ? "" : " premiere ", first.c_str(), hits, fracWorst);
}

// ================================================================ D-07 : contexte stable (WS-S01) et ordre du moteur (WS-S03)
void testR2DContextAndOrder() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("WS-S01", false, "editeur indisponible");
    tk::result("WS-S03", false, "editeur indisponible");
    return;
  }
  rig.configure(1440, 900, false);
  const auto settle = [&rig](int n = 8) {
    for (int i = 0; i < n; ++i) rig.m->refreshNow();
  };
  const auto probeOf = [&rig] { return dynamic_cast<SoundProbe*>(rig.m->currentView()); };
  rig.m->showSpace(1);
  if (probeOf() == nullptr) {  // R2-M : nouvelle vue : WS-S01 et WS-S03 remesurés sur ses quatre pages
    wsContextOrderV2(rig);
    return;
  }
  const auto hostSet = [&rig](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  // ---- WS-S01
  {
    const auto context = [&] {  // onglet, colonne en cours, onglet local de chaque colonne
      std::vector<int> c;
      auto* sv = dynamic_cast<SpaceView*>(rig.m->currentView());
      auto* pr = probeOf();
      c.push_back(sv != nullptr ? sv->currentTab() : -1);
      c.push_back(pr != nullptr ? pr->soundFocus() : -1);
      c.push_back(pr != nullptr && pr->soundSolo() ? 1 : 0);
      if (pr != nullptr)
        for (int k = 0; k < 3; ++k)
          walk(*pr->soundColumn(k), [&](juce::Component& x) {
            if (auto* t = dynamic_cast<TabStrip*>(&x)) c.push_back(t->current());
          });
      return c;
    };
    int steps = 0, bad = 0, automated = 0;
    std::string first;
    for (int tab = 0; tab < rig.m->numTabs(1); ++tab) {
      rig.m->showSubTab(1, tab);
      rig.m->showSubContext(1, tab, tab == 1 ? 0 : 1);  // un onglet local autre que le premier
      if (auto* pr = probeOf()) pr->setSoundFocus(1);
      rig.m->refreshLayout();
      settle();
      const auto c0 = context();
      const auto check = [&](const char* what) {
        ++steps;
        if (context() != c0) {
          ++bad;
          if (first.empty()) first = std::string(what) + " (onglet " + std::to_string(tab) + ")";
        }
      };
      settle(200);
      check("200 rafraichissements");
      std::vector<ParamId> ids;
      if (auto* view = rig.m->currentView())
        walk(*view, [&](juce::Component& x) {
          if (auto* b = dynamic_cast<BoundControl*>(&x); b != nullptr && x.isShowing()) {
            const auto& sp = paramSpec(b->boundId());
            if (sp.type == ParamType::Choice || sp.type == ParamType::Bool) ids.push_back(b->boundId());
          }
        });
      std::sort(ids.begin(), ids.end());
      ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
      for (ParamId id : ids) {
        const auto& sp = paramSpec(id);
        const float orig = rig.p->parameters().base(idx(id));
        for (float v = sp.minValue; v <= sp.maxValue + 0.5f; v += 1.0f) {
          hostSet(id, v);
          settle();
          ++automated;
          check((std::string("automation ") + sp.stableId).c_str());
        }
        hostSet(id, orig);
        settle();
      }
      // édition par l'utilisateur puis Undo et Redo
      for (ParamId id : ids) {
        BoundControl* bc = nullptr;
        if (auto* view = rig.m->currentView())
          walk(*view, [&](juce::Component& x) {
            if (auto* b = dynamic_cast<BoundControl*>(&x); bc == nullptr && b != nullptr && x.isShowing() && b->boundId() == id) bc = b;
          });
        if (bc == nullptr) continue;
        const auto& sp = paramSpec(id);
        const float orig = rig.p->parameters().base(idx(id));
        bc->userSet(orig < sp.maxValue - 0.5f ? orig + 1.0f : orig - 1.0f);
        settle();
        rig.p->undo();
        settle();
        check("Undo");
        rig.p->redo();
        settle();
        check("Redo");
        rig.p->undo();
        settle();
        break;  // une commande par onglet suffit
      }
    }
    // contre-épreuve : un clic sur un onglet local change bien le contexte
    rig.m->showSubTab(1, 0);
    rig.m->showSubContext(1, 0, 0);
    settle();
    bool counter = false;
    if (auto* pr = probeOf()) {
      TabStrip* local = nullptr;
      walk(*pr->soundColumn(0), [&](juce::Component& x) {
        if (auto* t = dynamic_cast<TabStrip*>(&x); local == nullptr && t != nullptr && t->isVisible() && t->count() > 1) local = t;
      });
      if (local != nullptr) {
        const int before = local->current();
        local->setCurrent(before == 0 ? 1 : 0);
        if (local->onChange) local->onChange(local->current());
        counter = local->current() != before;
      }
    }
    while (rig.p->undo()) {
    }
    const bool ok = steps > 0 && bad == 0 && counter;
    TK_CHECK(ok);
    tk::result("WS-S01", ok, "contexte (onglet, colonne en cours, onglets locaux) releve dans 3 onglets : %d verifications apres 200 rafraichissements, %d automations de choix ou d'interrupteur par l'hote, Undo et Redo ; "
                             "changements de contexte sans action %d%s%s ; contre-epreuve (clic sur un onglet local) %d",
               steps, automated, bad, first.empty() ? "" : " ; premier : ", first.c_str(), counter);
  }
  // ---- WS-S03
  {
    int bad = 0, checks = 0;
    std::string first;
    const auto fail = [&](const std::string& w) {
      ++bad;
      if (first.empty()) first = w;
    };
    rig.configure(1440, 900, false);
    rig.m->showSubTab(1, sbd::testsupport::soundTabOld(*rig.m, 1));
    rig.m->refreshLayout();
    settle();
    auto* pr = probeOf();
    if (pr == nullptr || pr->soundSolo()) fail("trois colonnes attendues");
    else {
      // (a) colonnes de gauche à droite et mentions
      Plate* col[3] = {dynamic_cast<Plate*>(pr->soundColumn(0)), dynamic_cast<Plate*>(pr->soundColumn(1)), dynamic_cast<Plate*>(pr->soundColumn(2))};
      const char* want[3] = {"WT CHAIN", "FM CHAIN", "GLOBAL CHAIN"};
      const char* note[3] = {"before Cross Audio", "before Cross Audio", "after Cross Audio"};
      for (int k = 0; k < 3; ++k) {
        ++checks;
        if (col[k] == nullptr || col[k]->title() != want[k] || col[k]->note() != note[k]) fail(std::string("colonne ") + std::to_string(k));
        if (k > 0 && col[k] != nullptr && col[k - 1] != nullptr && col[k]->getX() <= col[k - 1]->getX()) fail("ordre des colonnes");
      }
      // (b) ordre des plaques dans chaque chaîne, filtre en Pre puis en Post
      static constexpr ParamId kF[3] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
      for (int k = 0; k < 3 && col[k] != nullptr; ++k) {
        const auto posId = static_cast<ParamId>(idx(kF[k]) + static_cast<int>(FltOff::Pos));
        for (int post = 0; post < 2; ++post) {
          hostSet(posId, static_cast<float>(post));
          settle();
          std::vector<std::pair<int, std::string>> plates;  // (y dans la colonne, titre)
          walk(*col[k], [&](juce::Component& x) {
            if (auto* p = dynamic_cast<Plate*>(&x); p != nullptr && p != col[k] && p->isShowing()) plates.push_back({col[k]->getLocalArea(p, p->getLocalBounds()).getY(), p->title().toStdString()});
          });
          std::sort(plates.begin(), plates.end());
          std::vector<std::string> got;
          for (const auto& p : plates) got.push_back(p.second);
          std::vector<std::string> exp = post == 1 ? std::vector<std::string>{"DESTRUCT 1", "DESTRUCT 2", "FILTER"} : std::vector<std::string>{"FILTER", "DESTRUCT 1", "DESTRUCT 2"};
          if (k == 2) exp.push_back("OUTPUT SAFETY");
          ++checks;
          if (got != exp) {
            std::string g;
            for (const auto& t : got) g += t + " | ";
            fail(std::string(want[k]) + (post ? " Post : " : " Pre : ") + g);
          }
        }
        hostSet(posId, paramSpec(posId).defaultValue);
        settle();
      }
      // (c) texte du flux
      const auto flow = pr->soundFlowText();
      const int a = flow.indexOf("[WT chain]"), b = flow.indexOf("[FM chain]"), c = flow.indexOf("Cross Audio"), d = flow.indexOf("[global chain]"), e = flow.indexOf("output");
      ++checks;
      if (!(a >= 0 && a < b && b < c && c < d && d < e)) fail("texte du flux");
      // sélecteur SOLO : même ordre
      rig.configure(960, 640, false);
      rig.m->showSubTab(1, sbd::testsupport::soundTabOld(*rig.m, 1));
      rig.m->refreshLayout();
      settle();
      auto* sel = dynamic_cast<TabStrip*>(probeOf()->soundSelector());
      ++checks;
      if (sel == nullptr || !sel->isShowing() || sel->count() != 3 || sel->name(0) != "WT CHAIN" || sel->name(1) != "FM CHAIN" || sel->name(2) != "GLOBAL CHAIN") fail("selecteur SOLO");
    }
    const bool ok = checks > 0 && bad == 0;
    TK_CHECK(ok);
    tk::result("WS-S03", ok, "ordre du moteur : colonnes WT, FM, globale et mentions before / after Cross Audio ; plaques de chaque chaine en Pre et en Post, sortie en dernier ; texte du flux ; selecteur SOLO : "
                             "%d verifications, ecarts %d%s%s",
               checks, bad, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ================================================================ D-07 (EC-31) : clavier de l'éditeur de courbe à points (EC31-KB)
void testR2DCurveKeyboard() {
  int bad = 0, checks = 0, undoAfterKey = 0;
  std::string first;
  const auto expect = [&](bool cond, const char* what) {
    ++checks;
    if (!cond) {
      ++bad;
      if (first.empty()) first = what;
    }
  };
  const auto near = [](float a, float b) { return std::abs(a - b) < 1.0e-4f; };
  using KP = juce::KeyPress;
  // ---- composant seul : effets, bornes, validations
  {
    PointCurveEditor ed("LFO CUSTOM SHAPE", tok::mod, true);
    ed.setBounds(0, 0, 330, 150);
    int commits = 0;
    ed.onCommit = [&commits](int, const float*, const float*) { ++commits; };
    const float x0[3] = {0.0f, 0.5f, 1.0f}, y0[3] = {-1.0f, 0.0f, 1.0f};
    ed.setPoints(3, x0, y0);
    const auto key = [&ed](int code, juce::ModifierKeys m = {}) { return ed.keyPressed(KP(code, m, 0)); };
    expect(ed.getWantsKeyboardFocus(), "focus clavier accepte");
    expect(ed.selectedPoint() == 0, "selection initiale");
    expect(key(KP::rightKey) && ed.selectedPoint() == 1 && commits == 0, "fleche droite : point suivant sans validation");
    expect(key(KP::upKey) && near(ed.pointY(1), 0.02f) && commits == 1, "haut : +1 % (plage bipolaire)");
    expect(key(KP::downKey, juce::ModifierKeys::shiftModifier) && near(ed.pointY(1), -0.18f) && commits == 2, "Maj + bas : -10 %");
    expect(key(KP::rightKey, juce::ModifierKeys::commandModifier) && near(ed.pointX(1), 0.51f) && commits == 3, "Cmd + droite : position +1 %");
    expect(key(KP::leftKey, juce::ModifierKeys::ctrlModifier) && near(ed.pointX(1), 0.50f) && commits == 4, "Ctrl + gauche : position -1 %");
    expect(key(KP::insertKey) && ed.numPoints() == 4 && ed.selectedPoint() == 2 && near(ed.pointX(2), 0.75f) && commits == 5, "Inser : point au milieu du segment suivant");
    expect(ed.keyPressed(KP('+', juce::ModifierKeys(), '+')) && ed.numPoints() == 5 && commits == 6, "+ : nouveau point");
    expect(key(KP::deleteKey) && ed.numPoints() == 4 && commits == 7, "Suppr : point retire");
    expect(ed.getDescription().contains("of 4"), "description du point a jour");
    // bornes : extrémités
    while (ed.selectedPoint() > 0) key(KP::leftKey);
    const int c0 = commits;
    expect(key(KP::leftKey) && ed.selectedPoint() == 0 && commits == c0, "gauche a la premiere extremite : rien");
    expect(key(KP::rightKey, juce::ModifierKeys::commandModifier) && near(ed.pointX(0), 0.0f) && commits == c0, "extremite fixe en position");
    expect(key(KP::deleteKey) && ed.numPoints() == 4 && commits == c0, "extremite non retirable");
    expect(key(KP::downKey) && near(ed.pointY(0), -1.0f) && commits == c0, "valeur deja au minimum : aucune validation");
    // 8 points au plus
    for (int i = 0; i < 12; ++i) key(KP::insertKey);
    expect(ed.numPoints() == 8, "8 points au plus");
    bool ordered = true;
    for (int i = 1; i < ed.numPoints(); ++i) ordered = ordered && ed.pointX(i) - ed.pointX(i - 1) >= 0.01f - 1.0e-5f;
    expect(ordered, "positions croissantes, ecart >= 0,01");
    const int c1 = commits;
    expect(key(KP::insertKey) && commits == c1, "Inser a 8 points : aucune validation");
    // position bornée par les voisins
    while (ed.selectedPoint() != 1) key(ed.selectedPoint() > 1 ? KP::leftKey : KP::rightKey);
    for (int i = 0; i < 200; ++i) key(KP::rightKey, juce::ModifierKeys::commandModifier);
    expect(ed.pointX(2) - ed.pointX(1) >= 0.01f - 1.0e-5f, "position bornee par le voisin");
    expect(ed.getTitle().isNotEmpty() && ed.getHelpText().contains("Insert"), "nom accessible et aide");
  }
  // ---- éditeur réel : LFO en forme Custom, une touche = une transaction Undo
  {
    SdRig rig;
    if (rig.m == nullptr) expect(false, "editeur indisponible");
    else {
      rig.configure(1440, 900, false);
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(ParamId::Lfo1Shape)])) hp->setValueNotifyingHost(hp->convertTo0to1(7.0f));
      rig.m->showSubTab(1, sbd::testsupport::soundTabOld(*rig.m, 2));
      rig.m->showSubContext(1, sbd::testsupport::soundTabOld(*rig.m, 2), 0);
      rig.m->refreshLayout();
      for (int i = 0; i < 8; ++i) rig.m->refreshNow();
      PointCurveEditor* ed = nullptr;
      if (auto* view = rig.m->currentView())
        walk(*view, [&](juce::Component& c) {
          if (auto* e = dynamic_cast<PointCurveEditor*>(&c); ed == nullptr && e != nullptr && e->isShowing()) ed = e;
        });
      expect(ed != nullptr, "editeur de courbe visible en forme Custom");
      if (ed != nullptr) {
        while (rig.p->undo()) {
        }
        const float y0 = ed->pointY(0);
        // rendu avec et sans focus
        const auto shot = [&] { return ed->createComponentSnapshot(ed->getLocalBounds(), true, 1.0f); };
        const auto a = shot();
        ed->grabKeyboardFocus();
        const bool focused = juce::Component::getCurrentlyFocusedComponent() == ed;
        const auto b = shot();
        int diff = 0;
        for (int y = 0; y < a.getHeight(); ++y)
          for (int x = 0; x < a.getWidth(); ++x) diff += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
        expect(focused && diff > 0, "focus pris et visible (rendu different)");
        // ordre de tabulation : l'éditeur est atteint par le parcours du focus
        bool inOrder = false;
        if (auto trav = rig.m->createKeyboardFocusTraverser())
          for (auto* c : trav->getAllComponents(rig.m)) inOrder = inOrder || c == ed;
        expect(inOrder, "editeur dans l'ordre de tabulation");
        ed->keyPressed(KP(KP::upKey, juce::ModifierKeys(), 0));
        for (int i = 0; i < 4; ++i) rig.m->refreshNow();
        const float y1 = ed->pointY(0);
        const float inProc = rig.p->lfoCurves()[0].y[0];
        expect(!near(y1, y0), "touche : courbe modifiee dans l'editeur reel");
        expect(near(inProc, y1), "touche : courbe appliquee au processeur");
        // EC-43 (défaut antérieur, verrou plugin/ maintenu par le propriétaire) : la courbe n'entre pas dans l'historique
        while (undoAfterKey < 50 && rig.p->undo()) ++undoAfterKey;
      }
    }
  }
  const bool ok = checks > 0 && bad == 0;
  TK_CHECK(ok);
  tk::result("EC31-KB", ok, "clavier de l'editeur de courbe a points : %d verifications (composant seul : selection, valeur, position, ajout, retrait, bornes, validations ; editeur reel : focus visible, "
                            "ordre de tabulation, une touche = une validation appliquee au processeur) ; ecarts %d%s%s ; information EC-43 : transactions Undo apres une touche %d (la courbe n'entre pas dans l'historique)",
             checks, bad, first.empty() ? "" : " ; premier : ", first.c_str(), undoAfterKey);
}

// ================================================================ D-07 : images de monture rendues par les onglets quittés (MOUNT-TAB)
void testR2DMountTab() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("MOUNT-TAB", false, "editeur indisponible");
    return;
  }
  rig.configure(1440, 900, false);
  int bad = 0, heldHiddenTotal = 0, ownersTotal = 0, diffTotal = 0, heldShownTotal = 0;
  std::string detail;
  for (int space : {1, 2}) {
    rig.m->showSubTab(space, 0);
    rig.m->refreshLayout();
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    const auto shot = [&] { return rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 2.0f); };
    const auto before = shot();
    for (int tab = 0; tab < rig.m->numTabs(space); ++tab)
      for (int sub = 0; sub < rig.m->numSubContexts(space, tab); ++sub) {
        rig.m->showSubTab(space, tab);
        rig.m->showSubContext(space, tab, sub);
        rig.m->refreshLayout();
        (void)shot();  // rendu : les montures affichées prennent leur image
      }
    for (int i = 0; i < 60; ++i) rig.m->refreshNow();
    int owners = 0, heldHidden = 0, heldShown = 0;
    if (auto* view = rig.m->currentView())
      walk(*view, [&](juce::Component& c) {
        if (auto* o = dynamic_cast<sbd::r2::HudMountOwner*>(&c)) {
          ++owners;
          if (o->holdsMountCache()) (c.isShowing() ? heldShown : heldHidden) += 1;
        }
      });
    rig.m->showSubTab(space, 0);
    rig.m->showSubContext(space, 0, 0);
    rig.m->refreshLayout();
    for (int i = 0; i < 4; ++i) rig.m->refreshNow();
    const auto after = shot();
    int diff = 0;
    for (int y = 0; y < before.getHeight(); ++y)
      for (int x = 0; x < before.getWidth(); ++x) diff += before.getPixelAt(x, y) != after.getPixelAt(x, y) ? 1 : 0;
    ownersTotal += owners;
    heldHiddenTotal += heldHidden;
    heldShownTotal += heldShown;
    diffTotal += diff;
    bad += (heldHidden == 0 && diff == 0) ? 0 : 1;
    detail += std::string(space == 1 ? "SOUND DESIGN" : " ; ENGINEERING") + " : " + std::to_string(owners) + " porteurs, images gardees par des porteurs non affiches " + std::to_string(heldHidden) +
              ", par des porteurs affiches " + std::to_string(heldShown) + ", pixels differents au retour " + std::to_string(diff);
  }
  rig.m->showSpace(0);
  const bool ok = bad == 0 && ownersTotal > 0;
  TK_CHECK(ok);
  tk::result("MOUNT-TAB", ok, "visite de tous les onglets puis 60 rafraichissements : %s", detail.c_str());
}
