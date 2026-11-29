// SUBDESTRUCKT — ARCH-UI-04-R2-D : SOUND DESIGN Adaptive Engine Workspace (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/D-SOUND-DESIGN/README.md.
//  SD-INV  état des lieux de l'écran hérité, sans changer le rendu : pour chaque zone défilante visible de chaque onglet et
//          sous-contexte, défilement nécessaire et vide sous le contenu. Constat : aucun seuil jugé.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Views.h"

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
  void configure(int w, int h, bool inspector) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->setZoomPercent(100);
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

}  // namespace

void testR2DInventory() {
  SdRig rig;
  if (rig.m == nullptr) {
    tk::result("SD-INV", false, "editeur indisponible");
    return;
  }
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
