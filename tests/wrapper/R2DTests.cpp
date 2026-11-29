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
#include <string>
#include <vector>

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
#include "ui/MainEditor.h"
#include "ui/SoundLayout.h"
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
    // maquettes à composants réels (mode prototype de la vue, inactif en production) : pièces pour le propriétaire
    struct Shot {
      int w, h;
      bool insp;
      int mode, focus;
      const char* file;
    };
    const Shot shots[] = {{1440, 900, false, 0, 0, "d03-maquette-1440x900-actuel.png"},        {1440, 900, false, 1, 2, "d03-maquette-1440x900-need-fm.png"},
                          {1440, 900, false, 1, 0, "d03-maquette-1440x900-need-wt.png"},       {1440, 900, true, 1, 2, "d03-maquette-1440x900-inspector-need-fm.png"},
                          {960, 640, false, 0, 0, "d03-maquette-960x640-actuel.png"},          {960, 640, false, 2, 2, "d03-maquette-960x640-solo-fm.png"},
                          {960, 640, false, 2, 0, "d03-maquette-960x640-solo-wt.png"}};
    for (const auto& sh : shots) {
      rig.m->showSubTab(1, 0);
      rig.m->showSubContext(1, 0, 0);
      auto* pr = dynamic_cast<SoundProbe*>(rig.m->currentView());
      if (pr == nullptr) break;
      pr->setSoundPrototype(sh.mode, sh.focus);
      rig.configure(sh.w, sh.h, sh.insp);
      rig.m->showSubTab(1, 0);
      pr->setSoundPrototype(sh.mode, sh.focus);
      rig.m->refreshLayout();
      rig.m->refreshNow();
      const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
      juce::FileOutputStream os(d.getChildFile(sh.file));
      if (os.openedOk()) {
        os.setPosition(0);
        os.truncate();
        juce::PNGImageFormat().writeImageToStream(img, os);
      }
      pr->setSoundPrototype(0, 0);
    }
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
  const auto set = [&rig](ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  };
  struct Acc {
    int cases = 0, needFocus = 0, needAny = 0, solo = 0, tabsBad = 0, tFocus = 0, tAny = 0, tTabsBad = 0;
  };
  std::map<std::pair<int, int>, Acc> acc[2];  // [état du préréglage] (hauteur, largeur)
  int invCases = 0, invBad = 0;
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
                ++invCases;
                const bool sum = t.w[0] + t.w[1] + t.w[2] + 2 * tok::gap == availW;
                invBad += (sum && (floors > availW - 2 * tok::gap || !under)) ? 0 : 1;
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
  tk::result("SD-PT02-INV", okI, "regle NEED-T sur les panneaux reels : %d cas ; somme != largeur ou colonne sous son plancher (onglets locaux, 204 px) : %d", invCases, invBad);
}
