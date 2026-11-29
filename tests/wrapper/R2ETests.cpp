// SUBDESTRUCKT — ARCH-UI-04-R2-E : ENGINEERING Workbench et Adaptive Inspector (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/E-ENGINEERING/README.md.
//  ENG-INV, INS-INV  état des lieux de l'espace et de l'Inspector hérités, sans changer le rendu. Constats : aucun seuil jugé.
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
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
#include "ui/MainEditor.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

struct EngRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  EngRig() {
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
  ~EngRig() {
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
  void settle(int n = 6) {
    for (int i = 0; i < n; ++i) m->refreshNow();
  }
};

void walkE(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walkE(*ch, f);
}

std::string clean(juce::String s) {
  s = s.replaceCharacters(",\n\r", "   ");
  return s.substring(0, 60).toStdString();
}

void savePng(const juce::File& f, const juce::Image& img) {
  juce::FileOutputStream os(f);
  if (!os.openedOk()) return;
  os.setPosition(0);
  os.truncate();
  juce::PNGImageFormat().writeImageToStream(img, os);
}

}  // namespace

void testR2EInventory() {
  EngRig rig;
  if (rig.m == nullptr) {
    tk::result("ENG-INV", false, "editeur indisponible");
    tk::result("INS-INV", false, "editeur indisponible");
    return;
  }
  const juce::Point<int> sizes[] = {{1440, 900}, {1180, 760}, {960, 640}};
  // ---- ENG-INV
  {
    std::string csv = "outil,nom,fenetre,inspector,vue_l,vue_h,depasse_largeur_px,depasse_hauteur_px,zones_defilantes,zones_qui_defilent,pire_defilement_px,commandes_liees_visibles,"
                      "feuilles_visibles,remplissage_pct,vide_en_bas_px\n";
    int rows = 0, overW = 0, overH = 0, scrolling = 0;
    for (const auto sz : sizes)
      for (bool insp : {false, true}) {
        rig.configure(sz.x, sz.y, insp);
        for (int tool = 0; tool < rig.m->numTabs(2); ++tool) {
          rig.m->showSubTab(2, tool);
          rig.m->refreshLayout();
          rig.settle();
          auto* view = rig.m->currentView();
          auto* sv = dynamic_cast<SpaceView*>(view);
          if (view == nullptr || sv == nullptr) continue;
          juce::Viewport* outer = nullptr;
          for (auto* a = view->getParentComponent(); a != nullptr && outer == nullptr; a = a->getParentComponent()) outer = dynamic_cast<juce::Viewport*>(a);
          const int ow = outer != nullptr ? std::max(0, view->getWidth() - outer->getMaximumVisibleWidth()) : 0;
          const int oh = outer != nullptr ? std::max(0, view->getHeight() - outer->getMaximumVisibleHeight()) : 0;
          int zones = 0, zScroll = 0, worst = 0, bound = 0, leaves = 0, bottom = 0;
          double leafArea = 0.0;
          const auto vb = view->getLocalBounds();
          walkE(*view, [&](juce::Component& c) {
            if (&c == view || !c.isShowing()) return;
            if (auto* vp = dynamic_cast<juce::Viewport*>(&c); vp != nullptr && vp->getViewedComponent() != nullptr) {
              ++zones;
              int used = 0;
              walkE(*vp->getViewedComponent(), [&](juce::Component& k) {
                if (&k != vp->getViewedComponent() && k.isShowing() && k.getNumChildComponents() == 0)
                  used = std::max(used, vp->getViewedComponent()->getLocalArea(&k, k.getLocalBounds()).getBottom());
              });
              const int s = std::max(0, used - vp->getMaximumVisibleHeight());
              zScroll += s > 0 ? 1 : 0;
              worst = std::max(worst, s);
            }
            if (dynamic_cast<BoundControl*>(&c) != nullptr) ++bound;
            bool leaf = true;
            for (auto* ch : c.getChildren()) leaf = leaf && !ch->isVisible();
            if (leaf && dynamic_cast<juce::Viewport*>(&c) == nullptr && dynamic_cast<juce::ScrollBar*>(&c) == nullptr) {
              const auto r = view->getLocalArea(&c, c.getLocalBounds()).getIntersection(vb);
              if (!r.isEmpty()) {
                ++leaves;
                leafArea += static_cast<double>(r.getWidth()) * r.getHeight();
                bottom = std::max(bottom, r.getBottom());
              }
            }
          });
          const double fill = 100.0 * leafArea / std::max(1.0, static_cast<double>(vb.getWidth()) * vb.getHeight());
          csv += std::to_string(tool) + "," + clean(sv->tabName(tool)) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + "," + std::to_string(vb.getWidth()) + "," +
                 std::to_string(vb.getHeight()) + "," + std::to_string(ow) + "," + std::to_string(oh) + "," + std::to_string(zones) + "," + std::to_string(zScroll) + "," + std::to_string(worst) + "," +
                 std::to_string(bound) + "," + std::to_string(leaves) + "," + juce::String(fill, 1).toStdString() + "," + std::to_string(std::max(0, vb.getHeight() - bottom)) + "\n";
          ++rows;
          overW += ow > 0 ? 1 : 0;
          overH += oh > 0 ? 1 : 0;
          scrolling += zScroll > 0 ? 1 : 0;
        }
      }
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
      const juce::File d(juce::String::fromUTF8(dir));
      d.createDirectory();
      d.getChildFile("e01-eng-inventaire.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
      for (const auto sz : {juce::Point<int>(1440, 900), juce::Point<int>(960, 640)}) {
        rig.configure(sz.x, sz.y, false);
        for (int tool = 0; tool < rig.m->numTabs(2); ++tool) {
          if (sz.x == 960 && tool != 0 && tool != 2 && tool != 5) continue;
          rig.m->showSubTab(2, tool);
          rig.m->refreshLayout();
          rig.settle();
          savePng(d.getChildFile("e01-eng-" + juce::String(tool) + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
        }
      }
    }
    const bool ok = rows == 60;
    TK_CHECK(ok);
    tk::result("ENG-INV", ok, "[CONSTAT, aucun seuil juge] ENGINEERING : %d mesures (10 outils x 3 fenetres x Inspector) ; vue plus large que la fenetre %d, plus haute %d ; mesures avec une zone interne qui defile %d "
                              "(e01-eng-inventaire.csv)",
               rows, overW, overH, scrolling);
  }
  // ---- INS-INV
  {
    std::string csv = "fenetre,espace,inspector_l,inspector_h,part_largeur_pct,largeur_logique_vue,contenu_bas_px,depasse_hauteur_px,rang,y,hauteur,type,texte,atteignable\n";
    int rows = 0, configs = 0, over25 = 0, actionsMissing = 0;
    static const char* kActions[] = {"PIN", "LOCK", "DEFAULT", "ENTER", "LEARN", "+ MOD"};
    for (const auto sz : sizes)
      for (int space : {0, 1, 2}) {
        rig.configure(sz.x, sz.y, true);
        rig.m->showSpace(space);
        rig.m->refreshLayout();
        rig.m->inspector().show(ParamId::WtX);
        rig.settle();
        auto& in = rig.m->inspector();
        auto* view = rig.m->currentView();
        ++configs;
        const double pct = 100.0 * in.getWidth() / std::max(1, sz.x);
        over25 += pct > 25.0 ? 1 : 0;
        struct Item {
          int y, h;
          std::string type, text;
          bool reach;
        };
        std::vector<Item> items;
        int bottom = 0;
        walkE(in, [&](juce::Component& c) {
          if (&c == &in || !c.isShowing()) return;
          bool leaf = true;
          for (auto* ch : c.getChildren()) leaf = leaf && !ch->isVisible();
          if (!leaf) return;
          const auto r = in.getLocalArea(&c, c.getLocalBounds());
          juce::String text;
          std::string type = "autre";
          if (auto* l = dynamic_cast<juce::Label*>(&c)) text = l->getText(), type = "texte";
          else if (auto* b = dynamic_cast<juce::Button*>(&c)) text = b->getButtonText(), type = "bouton";
          else if (auto* bc = dynamic_cast<BoundControl*>(&c)) text = bc->labelShown(), type = "commande";
          else if (dynamic_cast<juce::ComboBox*>(&c) != nullptr) text = c.getTitle(), type = "liste";
          else if (dynamic_cast<juce::Slider*>(&c) != nullptr) text = c.getTitle(), type = "curseur";
          else if (dynamic_cast<juce::TextEditor*>(&c) != nullptr) text = c.getTitle(), type = "saisie";
          else text = c.getTitle();
          const bool reach = in.getLocalBounds().contains(r) && c.isEnabled();
          items.push_back({r.getY(), r.getHeight(), type, clean(text), reach});
          bottom = std::max(bottom, r.getBottom());
        });
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) { return a.y < b.y; });
        for (const char* a : kActions) {
          bool found = false;
          for (const auto& it : items) found = found || (it.type == "bouton" && juce::String(it.text).containsIgnoreCase(a) && it.reach);
          actionsMissing += found ? 0 : 1;
        }
        int rank = 0;
        for (const auto& it : items) {
          csv += std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + std::to_string(space) + "," + std::to_string(in.getWidth()) + "," + std::to_string(in.getHeight()) + "," +
                 juce::String(pct, 1).toStdString() + "," + std::to_string(view != nullptr && view->getParentComponent() != nullptr ? view->getParentComponent()->getWidth() : -1) + "," +
                 std::to_string(bottom) + "," + std::to_string(std::max(0, bottom - in.getHeight())) + "," + std::to_string(++rank) + "," + std::to_string(it.y) + "," + std::to_string(it.h) + "," + it.type + "," +
                 it.text + "," + (it.reach ? "oui" : "non") + "\n";
          ++rows;
        }
      }
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
      const juce::File d(juce::String::fromUTF8(dir));
      d.createDirectory();
      d.getChildFile("e01-ins-inventaire.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
      for (const auto sz : sizes) {
        rig.configure(sz.x, sz.y, true);
        rig.m->showSubTab(2, 2);
        rig.m->inspector().show(ParamId::WtX);
        rig.m->refreshLayout();
        rig.settle();
        savePng(d.getChildFile("e01-ins-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
      }
    }
    const bool ok = rows > 0 && configs == 9;
    TK_CHECK(ok);
    tk::result("INS-INV", ok, "[CONSTAT, aucun seuil juge] Inspector, wt.x selectionne : %d configurations (3 fenetres x 3 espaces), %d elements releves ; Inspector au-dela de 25 %% de la largeur de fenetre : %d ; "
                              "actions PIN, LOCK, DEFAULT, ENTER, LEARN, + MOD non trouvees ou non atteignables (cumul) : %d (e01-ins-inventaire.csv)",
               configs, rows, over25, actionsMissing);
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}
