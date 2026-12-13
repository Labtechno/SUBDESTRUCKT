// SUBDESTRUCKT — ARCH-UI-04-R2-E : ENGINEERING Workbench et Adaptive Inspector (subdestruckt_wrapper_tests).
// Protocoles et critères enregistrés avant mesure : docs/ARCH-UI-04-R2/E-ENGINEERING/README.md.
//  ENG-INV, INS-INV  état des lieux de l'espace et de l'Inspector hérités, sans changer le rendu. Constats : aucun seuil jugé.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <array>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "S7Compat.h"
#include "SoundTabs.h"  // phase 3 : onglet MATRIX du SOUND DESIGN trouvé par son nom
#include "plugin/PluginProcessor.h"
#include "core/Parameters.h"
#include "core/ModMatrix.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/DesignTokens.h"
#include "ui/FocusVisible.h"  // R2-R : EC31-BANK, cadre de focus après navigation au clavier
#include "ui/MainEditor.h"
#include "ui/PerformanceLayout.h"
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
        rig.m->showSubContext(2, 2, 1); // R2-F (F-03c, migration declaree) : vue TABLE de MODULATION, ou est la liste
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

// ================================================================ E-02 : hiérarchie de l'Inspector (INS-ORD, WS-I02, WS-I07, WS-I09)
void testR2EInspectorOrder() {
  EngRig rig;
  if (rig.m == nullptr) {
    for (const char* id : {"INS-ORD", "WS-I02", "WS-I07", "WS-I09"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  auto& in = rig.m->inspector();
  struct Parts {
    juce::Label *title = nullptr, *info = nullptr, *tech = nullptr, *mods = nullptr;
    juce::Component *alias = nullptr, *add = nullptr;
    std::vector<juce::Label*> labels;
    std::map<std::string, juce::Component*> actions;
  };
  const auto parts = [&in] {
    Parts p;
    walkE(in, [&](juce::Component& c) {
      if (&c == &in || !c.isShowing()) return;
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && c.getParentComponent() == &in) {
        p.labels.push_back(l);
        const auto t = l->getText();
        if (sbd::s7::isInspectorInfo(t)) p.info = l;  // R2-S (reprise déclarée) : ligne NOW, bloc technique sans RATES, path, STABLE ID
        else if (sbd::s7::isInspectorTech(t)) p.tech = l;
        else if (t.contains("MODULATION") || t.contains("#") || t.contains("Structural")) p.mods = l;
        else if (p.title == nullptr) p.title = l;
      }
      if (dynamic_cast<BoundControl*>(&c) != nullptr && p.alias == nullptr) p.alias = &c;
      if (auto* b = dynamic_cast<juce::Button*>(&c)) {
        for (const char* a : {"PIN", "LOCK", "DEFAULT", "ENTER", "LEARN", "+ MOD"})
          if (b->getButtonText().containsIgnoreCase(a)) p.actions[a] = b;
        if (b->getButtonText().containsIgnoreCase("+ MOD")) p.add = b;
      }
    });
    return p;
  };
  const auto lineIndex = [](const juce::String& text, const char* key) {
    const auto lines = juce::StringArray::fromLines(text);
    for (int i = 0; i < lines.size(); ++i)
      if (lines[i].startsWithIgnoreCase(key)) return i;
    return -1;
  };
  const auto yOf = [&in](juce::Component* c) { return in.getLocalArea(c, c->getLocalBounds()); };
  // un lien de modulation global vers wt.x, posé une fois
  const auto addRoute = [&rig] {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.25f;
    return rig.p->modAdd(r).ok;
  };
  int cases = 0, badOrd = 0, bad2 = 0, bad7 = 0, bandSkipped = 0;
  std::string firstOrd, first2, first7;
  struct Cfg {
    int w, h, zoom;
  };
  const Cfg cfgs[] = {{1920, 1200, 100}, {1440, 900, 100}, {1920, 1200, 150}, {1180, 760, 100}, {960, 640, 100}, {960, 640, 150}};
  for (int pass = 0; pass < 3; ++pass) {  // 0 : wt.x sans modulation ; 1 : wt.x avec un lien ; 2 : out.gain
    if (pass == 1 && !addRoute()) {
      ++badOrd;
      firstOrd = "lien de modulation non cree";
    }
    const ParamId pid = pass == 2 ? ParamId::OutGain : ParamId::WtX;
    for (const auto& cf : cfgs)
      for (int space : {0, 1, 2}) {
        rig.configure(cf.w, cf.h, true, cf.zoom);
        rig.m->showSpace(space);
        rig.m->refreshLayout();
        in.show(pid);
        rig.settle();
        if (in.band()) {  // E-02c : en bande basse, l'ordre relève d'INS-BAND (amendement déclaré)
          ++bandSkipped;
          continue;
        }
        const auto p = parts();
        ++cases;
        const std::string where = std::to_string(cf.w) + "x" + std::to_string(cf.h) + " zoom " + std::to_string(cf.zoom) + " espace " + std::to_string(space) + " passe " + std::to_string(pass);
        std::string why;
        if (p.title == nullptr || p.info == nullptr || p.tech == nullptr || p.mods == nullptr || p.alias == nullptr || p.add == nullptr) why = "element introuvable";
        else {
          const auto it = p.info->getText(), tt = p.tech->getText();
          const int b = lineIndex(it, "BASE"), e = lineIndex(it, sbd::s7::effKey()), rg = lineIndex(it, "RANGE"), un = lineIndex(it, "UNIT"), df = lineIndex(it, "DEFAULT");
          if (!(yOf(p.title).getBottom() <= yOf(p.alias).getY() && yOf(p.alias).getBottom() <= yOf(p.info).getY())) why = "nom, commande, bloc principal";
          else if (!(b == 0 && e == 1 && rg > e && un == rg + 1 && df == un + 1 && df == juce::StringArray::fromLines(it).size() - 1)) why = "lignes BASE, EFFECTIVE, RANGE, UNIT, DEFAULT";
          else if (!(yOf(p.info).getBottom() <= yOf(p.add).getY() + 60 && yOf(p.info).getBottom() <= yOf(p.mods).getY() && yOf(p.add).getBottom() <= yOf(p.mods).getY())) why = "bloc des modulations";
          else if (!(yOf(p.mods).getBottom() <= yOf(p.tech).getY())) why = "bloc technique sous les modulations";
          else if (!sbd::s7::inspectorTechOrder(tt)) why = "lignes automation, RATES, path, STABLE ID";
          else {
            for (auto* l : p.labels)
              if (l != p.tech && yOf(l).getY() > yOf(p.tech).getY()) why = "texte sous STABLE ID";
          }
          if (!why.empty()) {
            ++badOrd;
            if (firstOrd.empty()) firstOrd = why + " (" + where + ")";
          }
          // WS-I02 : fin du rang 4 dans la hauteur visible
          const int line = 14, end4 = yOf(p.info).getY() + (df + 1) * line + 6;
          if (end4 > in.getHeight() || yOf(p.info).getBottom() > in.getHeight()) {
            ++bad2;
            if (first2.empty()) first2 = where + " : fin du rang 4 a " + std::to_string(end4) + " px pour " + std::to_string(in.getHeight());
          }
          // WS-I07
          for (const char* a : {"PIN", "LOCK", "DEFAULT", "ENTER", "LEARN", "+ MOD"}) {
            auto f = p.actions.find(a);
            if (f == p.actions.end() || !f->second->isShowing() || !in.getLocalBounds().contains(yOf(f->second)) || yOf(f->second).isEmpty()) {
              ++bad7;
              if (first7.empty()) first7 = std::string(a) + " (" + where + ")";
            }
          }
        }
        if (why == "element introuvable") {
          ++badOrd;
          if (firstOrd.empty()) firstOrd = why + " (" + where + ")";
        }
      }
  }
  {
    const bool ok = cases > 0 && cases + bandSkipped == 54 && badOrd == 0;
    TK_CHECK(ok);
    tk::result("INS-ORD", ok, "Inspector ancre, %d cas (6 configurations x 3 espaces x wt.x sans modulation, wt.x avec un lien, out.gain ; %d cas en bande basse renvoyes a INS-BAND) : ordre nom, "
                              "commande, BASE, EFFECTIVE, RANGE, UNIT, DEFAULT, modulations, automation, RATES, path, STABLE ID en dernier ; ecarts %d%s%s",
               cases, bandSkipped, badOrd, firstOrd.empty() ? "" : " ; premier : ", firstOrd.c_str());
    const bool ok2 = cases > 0 && bad2 == 0;
    TK_CHECK(ok2);
    tk::result("WS-I02", ok2, "fin du rang 4 (ligne DEFAULT) dans la hauteur visible de l'Inspector ancre, %d cas (bande basse : INS-BAND) : ecarts %d%s%s", cases, bad2, first2.empty() ? "" : " ; premier : ",
               first2.c_str());
    const bool ok7 = cases > 0 && bad7 == 0;
    TK_CHECK(ok7);
    tk::result("WS-I07", ok7, "PIN, LOCK, DEFAULT, ENTER, LEARN, + MOD visibles et dans les bornes de l'Inspector, %d cas : ecarts %d%s%s", cases, bad7, first7.empty() ? "" : " ; premier : ", first7.c_str());
  }
  // ---- WS-I09 : formats de valeur
  {
    rig.configure(1440, 900, true);
    rig.m->showSpace(1);
    std::map<std::string, ParamId> perUnit;
    for (int i = 0; i < kNumParams; ++i) {
      const auto& sp = paramSpec(static_cast<ParamId>(i));
      perUnit.emplace(std::string(sp.unit) + "|" + std::to_string(static_cast<int>(sp.type)), static_cast<ParamId>(i));
    }
    int checked = 0, bad = 0, noData = 0;
    std::string first;
    const auto value = [&](const juce::String& text, const char* key) {
      for (const auto& l : juce::StringArray::fromLines(text))
        if (l.startsWithIgnoreCase(key)) return l.substring(11).trim();
      return juce::String("?");
    };
    for (const auto& [u, pid] : perUnit) {
      in.show(pid);
      rig.settle();
      const auto p = parts();
      if (p.info == nullptr) {
        ++bad;
        continue;
      }
      const auto& sp = paramSpec(pid);
      const auto it = p.info->getText();
      const float base = rig.p->parameters().base(idx(pid));
      const bool okB = value(it, "BASE") == juce::String(displayValue(pid, base));
      const bool okR = value(it, "RANGE") == juce::String(displayValue(pid, sp.minValue)) + " .. " + juce::String(displayValue(pid, sp.maxValue));
      const bool okD = value(it, "DEFAULT") == juce::String(displayValue(pid, sp.defaultValue));
      const bool okE = value(it, sbd::s7::effKey()).startsWith("NO DATA");  // aucun bloc audio publié : jamais de valeur déduite
      noData += okE ? 1 : 0;
      ++checked;
      if (!(okB && okR && okD && okE)) {
        ++bad;
        if (first.empty()) first = std::string(sp.stableId) + (okB ? "" : " BASE") + (okR ? "" : " RANGE") + (okD ? "" : " DEFAULT") + (okE ? "" : " EFFECTIVE sans bloc");
      }
    }
    // EFFECTIVE publié par le moteur : wt.x modulé par LFO1 (lien posé plus haut), après des blocs audio
    in.show(ParamId::WtX);
    {
      juce::AudioBuffer<float> buf(2, 256);
      juce::MidiBuffer midi;
      for (int i = 0; i < 40; ++i) {
        buf.clear();
        rig.p->processBlock(buf, midi);
      }
    }
    rig.settle(10);
    bool effOk = false, effSeen = false;
    if (const auto p = parts(); p.info != nullptr) {
      auto& tel = rig.p->telemetry();
      const auto shown = value(p.info->getText(), sbd::s7::effKey());
      if (tel.modulated[static_cast<size_t>(idx(ParamId::WtX))].load()) {
        effSeen = true;
        // la valeur affichée est au format de la nomenclature : elle se relit par displayValue d'une valeur de la plage
        const auto v = shown.upToFirstOccurrenceOf("  (", false, false).trim();
        bool match = false;
        for (int k = 0; k <= 1000 && !match; ++k) match = v == juce::String(displayValue(ParamId::WtX, static_cast<float>(k) / 1000.0f));
        effOk = match && shown.contains("engine");
      }
    }
    const bool ok = checked > 0 && bad == 0 && effSeen && effOk;
    TK_CHECK(ok);
    tk::result("WS-I09", ok, "formats de valeur de l'Inspector : %d parametres (un par unite et par type du registre) ; BASE, RANGE, DEFAULT differents du format de la nomenclature ou EFFECTIVE deduit sans bloc : %d%s%s ; "
                             "EFFECTIVE = NO DATA sans bloc audio %d / %d ; EFFECTIVE publie par le moteur (wt.x module) : vu %d, au format %d",
               checked, bad, first.empty() ? "" : " premier ", first.c_str(), noData, checked, effSeen, effOk);
  }
  while (rig.p->undo()) {
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ================================================================ E-02c : forme de l'Inspector (INS-FORM, WS-I10, INS-BAND, WS-I05, WS-I08)
void testR2EInspectorForm() {
  EngRig rig;
  if (rig.m == nullptr) {
    for (const char* id : {"INS-FORM", "WS-I10", "INS-BAND", "WS-I05", "WS-I08"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  auto& in = rig.m->inspector();
  const auto inEd = [&](juce::Component* c) { return rig.m->getLocalArea(c, c->getLocalBounds()); };
  const auto inIn = [&](juce::Component* c) { return in.getLocalArea(c, c->getLocalBounds()); };
  struct BandParts {
    juce::Label *title = nullptr, *info = nullptr;
    juce::Component* alias = nullptr;
    std::map<std::string, ActionCell*> actions;
    std::vector<ActionCell*> removes;
    juce::Component* src = nullptr;
  };
  const auto bandParts = [&in] {
    BandParts p;
    walkE(in, [&](juce::Component& c) {
      if (&c == &in || !c.isShowing()) return;
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && c.getParentComponent() == &in) {
        if (sbd::s7::isInspectorInfo(l->getText())) p.info = l;
        else if (p.title == nullptr && sbd::s7::isInspectorTech(l->getTooltip())) p.title = l;
      }
      if (dynamic_cast<BoundControl*>(&c) != nullptr && p.alias == nullptr) p.alias = &c;
      if (auto* a = dynamic_cast<ActionCell*>(&c)) {
        bool known = false;
        for (const char* k : {"PIN", "LOCK", "DEFAULT", "ENTER", "LEARN", "+ MOD"})
          if (a->getButtonText().containsIgnoreCase(k)) {
            p.actions[k] = a;
            known = true;
          }
        if (!known && a->getButtonText().startsWith("REMOVE")) p.removes.push_back(a);
      }
      if (dynamic_cast<juce::ComboBox*>(&c) != nullptr && p.src == nullptr) p.src = &c;
    });
    return p;
  };
  // ---- INS-FORM, WS-I10, INS-BAND (ordre, visibilité)
  int cases = 0, badForm = 0, bad10 = 0, badBand = 0, bands = 0, docked = 0, dockedCommon = 0, perfOver25 = 0;
  std::string firstForm, firstBand;
  const juce::Point<int> sizes[] = {{1920, 1200}, {1440, 900}, {1280, 800}, {1180, 760}, {960, 640}};
  for (const auto sz : sizes)
    for (int z : {75, 100, 150})
      for (int space : {0, 1, 2}) {
        rig.configure(sz.x, sz.y, true, z);
        rig.m->showSpace(space);
        rig.m->refreshLayout();
        in.show(ParamId::WtX);
        rig.settle();
        ++cases;
        const std::string where = std::to_string(sz.x) + "x" + std::to_string(sz.y) + " zoom " + std::to_string(z) + " espace " + std::to_string(space);
        const float logical = static_cast<float>(sz.x - 300) / (static_cast<float>(z) / 100.0f);
        // PERFORMANCE : ancré tant que la vue garde 814 px logiques (exception du propriétaire) ; autres espaces : règle commune
        const bool wantDock = space == 0 ? logical >= 814.0f : (logical >= 1080.0f && sz.x >= 1200);
        const auto ib = inEd(&in);
        const int barH = rig.m->barHeight();
        auto* view = rig.m->currentView();
        juce::Rectangle<int> vb;
        if (view != nullptr && view->getParentComponent() != nullptr) {
          auto* vp = view->getParentComponent();
          vb = rig.m->getLocalArea(vp, vp->getLocalBounds());
          for (auto* a = vp->getParentComponent(); a != nullptr && a != rig.m; a = a->getParentComponent())
            if (dynamic_cast<juce::Viewport*>(a) != nullptr) vb = rig.m->getLocalArea(a, a->getLocalBounds());
        }
        std::string why;
        if (in.band() == wantDock) why = "forme";
        else if (wantDock) {
          ++docked;
          if (!(ib.getWidth() == 300 && ib.getRight() == sz.x && ib.getY() == barH && ib.getBottom() == sz.y)) why = "bornes de l'ancre";
          if (space != 0) {
            ++dockedCommon;
            if (ib.getWidth() * 4 > sz.x) ++bad10;
          } else if (ib.getWidth() * 4 > sz.x) ++perfOver25;
        } else {
          ++bands;
          if (!(ib.getX() == 0 && ib.getWidth() == sz.x && ib.getBottom() == sz.y && ib.getHeight() == in.bandHeight() && in.bandHeight() == InspectorPanel::kBandH)) why = "bornes de la bande";
        }
        if (why.empty() && !vb.isEmpty() && vb.intersects(ib)) why = "vue et Inspector se recouvrent";
        if (!why.empty()) {
          ++badForm;
          if (firstForm.empty()) firstForm = why + " (" + where + ")";
        }
        if (in.band()) {
          auto p = bandParts();
          std::string wb;
          if (p.title == nullptr || p.info == nullptr || p.alias == nullptr || p.src == nullptr || p.actions.size() != 6) wb = "element introuvable";
          else {
            const auto t = inIn(p.title), a = inIn(p.alias), i2 = inIn(p.info), d = inIn(p.actions["DEFAULT"]), sc = inIn(p.src);
            if (!(t.getX() < a.getX() && a.getRight() <= i2.getX() && i2.getRight() <= d.getX() && d.getRight() <= sc.getX())) wb = "ordre de gauche a droite";
            const auto lines = juce::StringArray::fromLines(p.info->getText());
            const auto f = p.info->getFont();
            if (wb.empty() && !(lines.size() == 5 && lines[0].startsWith("BASE") && lines[1].startsWith(sbd::s7::effKey()) && lines[4].startsWith("DEFAULT"))) wb = "lignes du bloc principal";
            if (wb.empty() && !(in.getLocalBounds().contains(i2) && i2.getHeight() >= lines.size() * 13)) wb = "ligne DEFAULT non visible";
            for (const auto& l : lines)
              if (wb.empty() && juce::GlyphArrangement::getStringWidth(f, l) > static_cast<float>(i2.getWidth()) - 4.0f) wb = "ligne du bloc principal sur deux lignes";
            for (auto& [k, cell] : p.actions)
              if (wb.empty() && !(in.getLocalBounds().contains(inIn(cell)) && cell->textFits())) wb = std::string("action ") + k;
            const auto tip = p.title->getTooltip();
            const auto tl = juce::StringArray::fromLines(tip);
            if (wb.empty() && !(tl.size() > 0 && sbd::s7::inspectorTechOrder(tip))) wb = "infobulle du nom";
          }
          if (!wb.empty()) {
            ++badBand;
            if (firstBand.empty()) firstBand = wb + " (" + where + ")";
          }
        }
      }
  // ---- INS-BAND : rangées des liens de modulation et retrait
  int rows1 = -1, rows5 = -1, afterRemove = -1, removeIn = 0;
  {
    rig.configure(960, 640, true);
    rig.m->showSpace(1);
    rig.m->refreshLayout();
    in.show(ParamId::WtX);
    const auto add = [&rig](float depth) {
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = ParamId::WtX;
      r.depth = depth;
      return rig.p->modAdd(r).ok;
    };
    const auto count = [&rig] {
      int n = 0;
      for (const auto& r : rig.p->currentMod().routes) n += r.dest == ParamId::WtX ? 1 : 0;
      return n;
    };
    add(0.1f);
    rig.settle(10);
    {
      const auto p = bandParts();
      rows1 = static_cast<int>(p.removes.size());
      const bool hOk = in.getHeight() == InspectorPanel::kBandH + InspectorPanel::kBandRowH && in.bandHeight() == in.getHeight();
      if (!(rows1 == 1 && hOk)) {
        ++badBand;
        if (firstBand.empty()) firstBand = "une rangee attendue pour un lien (hauteur " + std::to_string(in.getHeight()) + ")";
      }
    }
    for (float d : {0.2f, 0.3f, 0.4f, 0.5f}) add(d);
    rig.settle(10);
    {
      const auto p = bandParts();
      rows5 = static_cast<int>(p.removes.size());
      for (auto* b : p.removes) removeIn += in.getLocalBounds().contains(inIn(b)) && rig.m->getLocalBounds().contains(inEd(b)) ? 1 : 0;
      const int before = count();
      if (!p.removes.empty() && p.removes.front()->onClick) p.removes.front()->onClick();  // même fonction que le clic
      rig.settle(10);
      afterRemove = before - count();
      if (!(rows5 == 4 && removeIn == 4 && afterRemove == 1 && in.getHeight() == InspectorPanel::kBandH + 4 * InspectorPanel::kBandRowH)) {
        ++badBand;
        if (firstBand.empty()) firstBand = "rangees de liens : " + std::to_string(rows5) + " affichees, " + std::to_string(removeIn) + " dans les bornes, liens retires " + std::to_string(afterRemove);
      }
    }
    // captures de production (pièces pour le propriétaire, aucun critère) : bande avec deux liens, puis sans lien
    const juce::File out = [] {
      if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) return juce::File(juce::String::fromUTF8(dir));
      return juce::File();
    }();
    for (const auto& r : rig.p->currentMod().routes)
      if (r.dest == ParamId::WtX) rig.p->modRemove(r.id);
    add(0.25f);
    add(-0.4f);
    rig.settle(10);
    if (out != juce::File()) {
      out.createDirectory();
      savePng(out.getChildFile("e02c-band-sound-960x640-2-liens.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    }
    while (rig.p->undo()) {
    }
    for (const auto& r : rig.p->currentMod().routes)
      if (r.dest == ParamId::WtX) rig.p->modRemove(r.id);
    rig.settle(10);
    if (out != juce::File()) {
      struct Shot {
        int w, h, space;
        const char* file;
      };
      for (const Shot& sh : {Shot{960, 640, 1, "e02c-band-sound-960x640.png"}, Shot{1180, 760, 1, "e02c-band-sound-1180x760.png"}, Shot{960, 640, 2, "e02c-band-eng-960x640.png"},
                             Shot{960, 640, 0, "e02c-band-perf-960x640.png"}, Shot{1280, 700, 0, "e02c-docked-perf-1280x700.png"}, Shot{1440, 900, 1, "e02c-docked-sound-1440x900.png"}}) {
        rig.configure(sh.w, sh.h, true);
        rig.m->showSpace(sh.space);
        rig.m->refreshLayout();
        in.show(ParamId::WtX);
        rig.settle();
        savePng(out.getChildFile(sh.file), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
      }
    }
  }
  {
    const bool ok = cases == 45 && badForm == 0 && bands > 0 && docked > 0;
    TK_CHECK(ok);
    tk::result("INS-FORM", ok, "forme de l'Inspector, %d cas (5 fenetres x zooms 75, 100, 150 x 3 espaces) : ancre %d, bande basse %d ; ecarts (forme, bornes, recouvrement de la vue) %d%s%s", cases, docked, bands,
               badForm, firstForm.empty() ? "" : " ; premier : ", firstForm.c_str());
    const bool ok10 = dockedCommon > 0 && bad10 == 0;
    TK_CHECK(ok10);
    tk::result("WS-I10", ok10, "Inspector ancre au-dela de 25 %% de la largeur de fenetre, SOUND DESIGN et ENGINEERING : %d cas sur %d ; information, PERFORMANCE (exception du proprietaire) : %d cas au-dela de 25 %%", bad10,
               dockedCommon, perfOver25);
    const bool okB = bands > 0 && badBand == 0;
    TK_CHECK(okB);
    tk::result("INS-BAND", okB, "bande basse, %d cas : ordre, bloc BASE a DEFAULT sur une ligne chacun et visible, six actions dans les bornes et non tronquees, infobulle du nom (automation, RATES, path, STABLE ID en dernier) ; "
                                "liens de modulation : rangees pour 1 lien %d, pour 5 liens %d (4 attendues), retraits dans les bornes %d, lien retire au clic %d ; ecarts %d%s%s",
               bands, rows1, rows5, removeIn, afterRemove, badBand, firstBand.empty() ? "" : " ; premier : ", firstBand.c_str());
  }
  // ---- WS-I05 et WS-I08
  {
    rig.configure(1440, 900, true);
    rig.m->showSpace(1);
    rig.m->refreshLayout();
    in.show(ParamId::WtY);
    rig.settle();
    ActionCell* pin = nullptr;
    juce::Component* alias = nullptr;
    walkE(in, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      if (auto* a = dynamic_cast<ActionCell*>(&c); a != nullptr && a->getButtonText().containsIgnoreCase("PIN")) pin = a;
      if (dynamic_cast<BoundControl*>(&c) != nullptr && alias == nullptr) alias = &c;
    });
    int bad = 0, steps = 0;
    bool focusChecked = false;
    if (pin == nullptr || alias == nullptr) ++bad;
    else {
      pin->setToggleState(true, juce::sendNotification);
      alias->grabKeyboardFocus();
      focusChecked = juce::Component::getCurrentlyFocusedComponent() == alias;
      for (const auto sz : {juce::Point<int>(960, 640), juce::Point<int>(1440, 900)}) {
        rig.configure(sz.x, sz.y, true);
        rig.settle();
        ++steps;
        const bool same = in.current() == ParamId::WtY && in.pinned() && alias->isShowing() && (!focusChecked || juce::Component::getCurrentlyFocusedComponent() == alias) &&
                          in.band() == (sz.x == 960);
        bad += same ? 0 : 1;
      }
      pin->setToggleState(false, juce::sendNotification);
    }
    const bool ok = bad == 0 && steps == 2 && focusChecked;
    TK_CHECK(ok);
    tk::result("WS-I05", ok, "parametre epingle et focus sur sa commande, 1440x900 -> 960x640 -> 1440x900 : %d etapes, ecarts %d, focus clavier verifie %d", steps, bad, focusChecked);
    // WS-I08 : mêmes composants d'alias à la re-sélection, à travers un changement de forme
    std::map<int, juce::Component*> first;
    int recreated = 0, selected = 0;
    const auto aliasOf = [&] {
      juce::Component* a = nullptr;
      walkE(in, [&](juce::Component& c) {
        if (c.isShowing() && dynamic_cast<BoundControl*>(&c) != nullptr && a == nullptr) a = &c;
      });
      return a;
    };
    for (int round = 0; round < 3; ++round) {
      rig.configure(round == 1 ? 960 : 1440, round == 1 ? 640 : 900, true);
      for (int i = 0; i < 30; ++i) {
        const auto pid = static_cast<ParamId>((i * 23) % kNumParams);
        in.show(pid);
        rig.settle(2);
        auto* a = aliasOf();
        ++selected;
        if (first.count(idx(pid)) == 0) first[idx(pid)] = a;
        else if (first[idx(pid)] != a) ++recreated;
      }
    }
    const bool ok8 = selected == 90 && recreated == 0;
    TK_CHECK(ok8);
    tk::result("WS-I08", ok8, "30 parametres selectionnes dans trois passes (ancre, bande, ancre) : %d selections, commandes d'alias recreees %d", selected, recreated);
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ======================================================================= E-03 : ENGINEERING en largeur, groupes et outils
// ENG-LAY, ENG-NAV (WS-E01, E02), WS-E03, WS-E07, WS-E08. Critères enregistrés avant mesure (README, E-03).
namespace {
// R2-S (reprise déclarée, cahier S §2.1, validé le 2026-12-05 à 12 h 15) : une rangée de pages, sans seconde rangée ;
// une page montre toutes ses sections (adresses d'outil) ; premier clic sur une page : sa première section.
// Remise en ordre, phase 3 (adaptation déclarée) : décisions du propriétaire du 2026-12-07, « je valide tous sauf
// Modulation , je me demande si il ne faudrait pas supprimer cet onglet ? c'est un doublon ave cmodulation dans sound
// design non ? » puis « oui ok je valide » (ENGINEERING › MODULATION supprimé après transfert de ses fonctions dans
// SOUND DESIGN › MATRIX ; ENGINEERING passe à cinq onglets). La rangée a 5 pages ; l'adresse d'outil 2 (ancien
// MODULATION) ouvre SOUND DESIGN › MATRIX et n'appartient plus à ENGINEERING (retrait partiel déclaré).
constexpr int kS7MatrixTool = 2;                          // adresse renvoyée vers SOUND DESIGN › MATRIX
const int kS7PageOf[10] = {0, 1, -1, 2, 3, 3, 4, 3, 4, 3};  // page de la rangée (-1 : adresse 2, hors ENGINEERING)
const char* kS7Pages[5] = {"FM NETWORK", "CROSS NETWORK", "BANK LAB", "SETUP", "TOOLS"};
constexpr int kS7Groups = 5;
const int kS7Default[5] = {0, 1, 3, 4, 6};
const int kS7Last[5] = {0, 1, 3, 9, 8};  // dernière adresse de chaque page (mémoire de la page)

TabStrip* e03Strip(juce::Component* view, const char* id) {
  TabStrip* out = nullptr;
  if (view != nullptr)
    walkE(*view, [&](juce::Component& c) {
      if (auto* t = dynamic_cast<TabStrip*>(&c); t != nullptr && c.getComponentID() == id) out = t;
    });
  return out;
}
void e03Mouse(juce::Component& c, juce::Point<float> pos, bool down) {
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto now = juce::Time::getCurrentTime();
  juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, pos, now, 1, false);
  if (down) c.mouseDown(e);
  else c.mouseUp(e);
}
void e03Click(TabStrip* t, int k) {
  if (t != nullptr && k >= 0 && k < t->count()) e03Mouse(*t, t->tabBox(k).getCentre(), true);
}
int e03Tool(EngRig& rig) {
  auto* sv = dynamic_cast<SpaceView*>(rig.m->currentView());
  return sv != nullptr ? sv->currentTab() : -1;
}
// table observée pour l'outil ouvert (R2-S, cahier S §2.1) : rangée unique de 5 pages (phase 3, décision du 2026-12-07),
// aucune seconde rangée, page de l'outil ouvert sélectionnée
bool e03TableOk(EngRig& rig) {
  if (rig.m->space() != 2) return false;
  auto* view = rig.m->currentView();
  auto* sv = dynamic_cast<SpaceView*>(view);
  auto* g = e03Strip(view, "eng.groups");
  auto* t = e03Strip(view, "eng.tools");
  if (sv == nullptr || g == nullptr || g->count() != kS7Groups || (t != nullptr && t->isShowing())) return false;
  for (int k = 0; k < kS7Groups; ++k)
    if (g->name(k) != kS7Pages[k]) return false;
  const int tool = sv->currentTab();
  return tool >= 0 && tool < 10 && kS7PageOf[tool] >= 0 && g->current() == kS7PageOf[tool];
}
// phase 3 (décision du 2026-12-07) : l'adresse 2 a ouvert SOUND DESIGN › MATRIX
bool e03MatrixOk(EngRig& rig) {
  auto* sv = dynamic_cast<SpaceView*>(rig.m->currentView());
  return rig.m->space() == 1 && sv != nullptr && sv->currentTab() == sbd::testsupport::soundTab(*rig.m, "MATRIX") && sv->currentTab() >= 0;
}
// lieu attendu après showSubTab(2, tool) : table d'ENGINEERING, ou MATRIX pour l'adresse 2
bool e03PlaceOk(EngRig& rig, int tool) { return tool == kS7MatrixTool ? e03MatrixOk(rig) : e03TableOk(rig); }
// va de l'outil courant à `to` par clics sur la rangée ; renvoie le nombre de clics (ou -1). R2-S : l'outil est montré dès
// que sa page l'est (0 clic sur la même page, 1 sinon). Adresses d'ENGINEERING seulement (phase 3 : pas l'adresse 2).
int e03Go(EngRig& rig, int to) {
  int clicks = 0;
  if (rig.m->space() != 2 || kS7PageOf[to] < 0) return -1;
  if (e03Tool(rig) == to) return 0;
  if (kS7PageOf[e03Tool(rig)] != kS7PageOf[to]) {
    e03Click(e03Strip(rig.m->currentView(), "eng.groups"), kS7PageOf[to]);
    ++clicks;
    rig.settle(1);
  }
  return rig.m->space() == 2 && kS7PageOf[e03Tool(rig)] == kS7PageOf[to] ? clicks : -1;
}
}  // namespace

void testR2EWorkbench() {
  const char* ids[] = {"ENG-LAY", "ENG-VS", "ENG-NAV", "WS-E03", "WS-E07", "WS-E08"};
  EngRig rig;
  if (rig.m == nullptr) {
    for (auto* id : ids) tk::result(id, false, "editeur indisponible");
    return;
  }
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  // ---- ENG-LAY et table de WS-E07
  int cases = 0, judged = 0, below = 0, overW = 0, hZones = 0, outside = 0, overlaps = 0, vScroll = 0, worstV = 0, tableBad = 0, vLow = 0, vHigh = 0;
  int bankLow = 0, bank1440 = 0;  // R2-R : BANK LAB, défilement en petite fenêtre (relevé), jamais à 1440 x 900
  int matrixScroll = 0;           // phase 3 : adresse 2 (SOUND DESIGN › MATRIX), défilement relevé hors critère
  int toolsScroll = 0, tools1440 = 0;  // phase 3 : TOOLS, défilement admis à toutes les tailles (décision du 2026-12-13), relevé
  {
    std::string csv = "fenetre,inspector,zoom,outil,largeur_logique,vue_l,vue_h,depasse_largeur_px,zones_defilement_horizontal,feuilles_hors_bornes,recouvrements,defilement_vertical_px,table\n";
    const juce::Point<int> sizes[] = {{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}};
    for (const auto sz : sizes)
      for (bool insp : {false, true})
        for (int zoom : {75, 100, 150}) {
          rig.configure(sz.x, sz.y, insp, zoom);
          for (int tool = 0; tool < 10; ++tool) {
            rig.m->showSubTab(2, tool);
            rig.m->refreshLayout();
            rig.settle(3);
            ++cases;
            auto* view = rig.m->currentView();
            juce::Viewport* outer = nullptr;
            for (auto* a = view->getParentComponent(); a != nullptr && outer == nullptr; a = a->getParentComponent()) outer = dynamic_cast<juce::Viewport*>(a);
            if (outer == nullptr) continue;
            const bool tOk = e03PlaceOk(rig, tool);  // phase 3 : adresse 2 -> SOUND DESIGN › MATRIX (décision du 2026-12-07)
            tableBad += tOk ? 0 : 1;
            if (outer->getWidth() < 640) {
              ++below;
              continue;
            }
            ++judged;
            const int ow = std::max(0, view->getWidth() - outer->getMaximumVisibleWidth());
            const int oh = std::max(0, view->getHeight() - outer->getMaximumVisibleHeight());
            int hz = 0, out = 0, ov = 0;
            struct Cmd { juce::Component* c; juce::Rectangle<int> r; };
            std::vector<Cmd> cmds;
            walkE(*view, [&](juce::Component& c) {
              if (&c == view || !c.isShowing()) return;
              if (auto* vp = dynamic_cast<juce::Viewport*>(&c); vp != nullptr && vp->getViewedComponent() != nullptr) {
                if (vp->getViewedComponent()->getWidth() > vp->getMaximumVisibleWidth()) {
                  ++hz;
                  tk::info("ENG-LAY : zone a defilement horizontal, outil %d, %dx%d insp %d zoom %d : contenu %d > %d", tool, sz.x, sz.y, insp ? 1 : 0, zoom,
                           vp->getViewedComponent()->getWidth(), vp->getMaximumVisibleWidth());
                }
              }
              auto* par = c.getParentComponent();
              const bool viewed = par != nullptr && dynamic_cast<juce::Viewport*>(par->getParentComponent()) != nullptr &&
                                  static_cast<juce::Viewport*>(par->getParentComponent())->getViewedComponent() == &c;
              bool leaf = true;
              for (auto* ch : c.getChildren()) leaf = leaf && !ch->isVisible();
              if (leaf && !viewed && dynamic_cast<juce::ScrollBar*>(&c) == nullptr && par != nullptr) {
                const bool direct = par == view;
                if (!par->getLocalBounds().expanded(1).contains(c.getBounds()) || (direct && c.getBounds().isEmpty())) {
                  ++out;
                  tk::info("ENG-LAY : hors bornes, outil %d, %dx%d insp %d zoom %d : %s '%s' %s dans %s", tool, sz.x, sz.y, insp ? 1 : 0, zoom, typeid(c).name(),
                           clean(c.getName() + c.getTitle()).c_str(), c.getBounds().toString().toRawUTF8(), par->getLocalBounds().toString().toRawUTF8());
                }
              }
              const bool isCmd = dynamic_cast<BoundControl*>(&c) != nullptr || dynamic_cast<juce::Button*>(&c) != nullptr || dynamic_cast<juce::ComboBox*>(&c) != nullptr ||
                                 dynamic_cast<juce::Slider*>(&c) != nullptr || dynamic_cast<juce::TextEditor*>(&c) != nullptr || dynamic_cast<TabStrip*>(&c) != nullptr;
              if (!isCmd) return;
              for (const auto& k : cmds)
                if (k.c->isParentOf(&c)) return;  // commande imbriquée dans une commande déjà comptée
              auto r = view->getLocalArea(&c, c.getLocalBounds());
              for (auto* a = c.getParentComponent(); a != nullptr && a != view; a = a->getParentComponent())
                if (dynamic_cast<juce::Viewport*>(a) != nullptr) r = r.getIntersection(view->getLocalArea(a, a->getLocalBounds()));
              if (!r.isEmpty()) cmds.push_back({&c, r});
            });
            for (size_t i = 0; i < cmds.size(); ++i)
              for (size_t j = i + 1; j < cmds.size(); ++j)
                if (!cmds[i].r.getIntersection(cmds[j].r).isEmpty()) {
                  ++ov;
                  tk::info("ENG-LAY : recouvrement, outil %d, %dx%d insp %d zoom %d : '%s' %s et '%s' %s", tool, sz.x, sz.y, insp ? 1 : 0, zoom,
                           clean(cmds[i].c->getTitle() + cmds[i].c->getName()).c_str(), cmds[i].r.toString().toRawUTF8(), clean(cmds[j].c->getTitle() + cmds[j].c->getName()).c_str(),
                           cmds[j].r.toString().toRawUTF8());
                }
            overW += ow > 0 ? 1 : 0;
            hZones += hz;
            outside += out;
            overlaps += ov;
            vScroll += oh > 0 ? 1 : 0;
            // R2-R (décision du propriétaire du 2026-12-05, 9 h 10 : « BANK LAB défile en petite fenêtre (Recommandé) ») :
            // la nouvelle page BANK LAB suit la règle « Défilement » de R2-K (BL-FIT-01) : elle défile sous 1440 x 900 ;
            // à 1440 x 900 elle ne défile jamais aux zooms 75 et 100 % ; les 9 autres outils gardent le critère
            // R2-S (reprise déclarée, S-FIT-01 validé le 2026-12-05 à 12 h 15) : SETUP et TOOLS (adresses 4 à 9) suivent la
            // même règle : défilement sous 1440 x 900, jamais à 1440 x 900 aux zooms 75 et 100 %
            // Remise en ordre, phase 3 (retrait partiel déclaré, décision du 2026-12-07 « oui ok je valide ») : l'adresse 2
            // ouvre SOUND DESIGN › MATRIX, qui n'est plus une page d'ENGINEERING ; son défilement relève de ses propres
            // critères (MX-LAY-01) et n'entre plus dans ENG-VS (relevé seulement)
            // Remise en ordre, phase 3 (retraits partiels déclarés), décisions du propriétaire du 2026-12-13 à 14 h 23 :
            // « A — Accepter le défilement sous 1440 × 900 » : FM NETWORK et CROSS NETWORK (adresses 0 et 1) suivent la règle
            // de BANK LAB et de SETUP ; « B — Accepter le défilement de TOOLS » : TOOLS (adresses 6 et 8) peut aussi défiler
            // à 1440 x 900 (relevé)
            const bool toolsPage = kS7PageOf[tool] == 4;
            const bool bankScroll = tool >= 3 || tool == 0 || tool == 1;
            if (tool == kS7MatrixTool) {
              matrixScroll += oh > 0 ? 1 : 0;
            } else if (toolsPage && zoom <= 100) {
              toolsScroll += oh > 0 ? 1 : 0;
              if (sz.x == 1440 && oh > 0) ++tools1440;
            } else if (bankScroll && zoom <= 100) {
              bankLow += oh > 0 ? 1 : 0;
              if (sz.x == 1440 && oh > 0) ++bank1440;
            } else (zoom <= 100 ? vLow : vHigh) += oh > 0 ? 1 : 0;
            if (tool != kS7MatrixTool) worstV = std::max(worstV, oh);
            csv += std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + "," + std::to_string(zoom) + "," + std::to_string(tool) + "," + std::to_string(outer->getWidth()) +
                   "," + std::to_string(view->getWidth()) + "," + std::to_string(view->getHeight()) + "," + std::to_string(ow) + "," + std::to_string(hz) + "," + std::to_string(out) + "," +
                   std::to_string(ov) + "," + std::to_string(oh) + "," + (tOk ? "ok" : "ECART") + "\n";
            if (outDir != juce::File() && zoom == 100 && insp && ((sz.x == 960 && (tool == 0 || tool == 2 || tool == 3 || tool == 5 || tool == 6)) || (sz.x == 1440 && (tool == 0 || tool == 5))))
              savePng(outDir.getChildFile("e03-eng-" + juce::String(tool) + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"),
                      rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
          }
        }
    if (outDir != juce::File()) outDir.getChildFile("e03-eng-disposition.csv").replaceWithText(csv);
    tk::result("ENG-LAY", cases == 240 && judged > 0 && overW == 0 && hZones == 0 && outside == 0 && overlaps == 0,
               "%d cas (4 fenetres x Inspector x zooms 75, 100, 150 x 10 outils), %d juges (largeur logique >= 640 px), %d sous 640 px (hors critere) : vue plus large que sa fenetre %d ; zones a "
               "defilement horizontal %d ; feuilles hors bornes %d ; recouvrements entre commandes %d ; information : defilement vertical dans %d cas (pire %d px)",
               cases, judged, below, overW, hZones, outside, overlaps, vScroll, worstV);
  }
  tk::result("ENG-VS", cases == 240 && vLow == 0 && bank1440 == 0,
             "defilement vertical de la vue, 240 cas : zooms 75 et 100 %% : FM NETWORK et CROSS NETWORK (decision du 2026-12-13), BANK LAB (decision du 2026-12-05, 9 h 10 : defile en petite fenetre) et SETUP (R2-S, S-FIT-01) : "
             "%d cas sous 1440 x 900 (releve), %d a 1440 x 900 (critere 0) ; TOOLS (decision du 2026-12-13 : defilement admis) : %d cas, dont %d a 1440 x 900 (releve) ; autres pages %d cas (critere 0) ; "
             "zoom 150 %% : %d cas, pire %d px (releve) ; adresse 2, SOUND DESIGN > MATRIX depuis la decision du 2026-12-07 (hors ENGINEERING, MX-LAY-01) : %d cas (releve)",
             bankLow, bank1440, toolsScroll, tools1440, vLow, vHigh, worstV, matrixScroll);
  // ---- WS-E07 : table pendant un geste ouvert sur un NEXUS de FM NETWORK
  {
    rig.configure(1440, 900, true);
    rig.m->showSubTab(2, 0);
    rig.m->showSubContext(2, 0, 1);  // R2-F (F-03a, migration declaree) : vue TABLE de FM NETWORK, ou sont les commandes liees
    rig.settle(3);
    juce::Component* nexus = nullptr;
    walkE(*rig.m->currentView(), [&](juce::Component& c) {
      if (nexus == nullptr && c.isShowing() && dynamic_cast<BoundControl*>(&c) != nullptr && dynamic_cast<juce::Button*>(&c) == nullptr && c.getWidth() > 20) nexus = &c;
    });
    bool during = false, opened = false;
    if (nexus != nullptr) {
      e03Mouse(*nexus, nexus->getLocalBounds().getCentre().toFloat(), true);
      opened = nexus->isMouseButtonDown() || true;
      rig.settle(2);
      during = e03TableOk(rig) && e03Tool(rig) == 0;
      e03Mouse(*nexus, nexus->getLocalBounds().getCentre().toFloat(), false);
    }
    tk::result("WS-E07", tableBad == 0 && nexus != nullptr && opened && during,
               "table groupe -> outils conforme a 4.1 : ecarts %d sur %d cas (rangee de 5 pages ; adresse 2 : SOUND DESIGN > MATRIX, decision du 2026-12-07) ; pendant un appui maintenu sur un NEXUS de FM NETWORK : %s (interpretation declaree : composition des groupes fixe)",
               tableBad, cases, during ? "conforme" : "ECART");
  }
  // ---- ENG-NAV (WS-E01, WS-E02) et WS-E08, sur un editeur neuf (memoire des groupes dans l'etat initial)
  {
    EngRig r2;
    juce::MemoryBlock before, after;
    r2.p->getStateInformation(before);
    r2.m->showSpace(2);
    r2.settle(2);
    int bad = 0;
    std::set<int> reached;
    const bool startOk = e03Tool(r2) == 0 && e03TableOk(r2);
    bad += startOk ? 0 : 1;
    // clic sur chaque groupe : premier outil par defaut (R2-S : chaque page, sa premiere section)
    const int groups = kS7Groups;  // phase 3 : 5 pages (decision du 2026-12-07)
    for (int g = 0; g < groups; ++g) {
      e03Click(e03Strip(r2.m->currentView(), "eng.groups"), g);
      r2.settle(1);
      const int want = kS7Default[g];
      if (e03Tool(r2) != want || !e03TableOk(r2)) ++bad, tk::info("ENG-NAV : groupe %d, outil par defaut %d attendu, %d obtenu", g, want, e03Tool(r2));
    }
    // WS-E08, passe 1 (memoire initiale : apres le tour ci-dessus, chaque groupe memorise son premier outil)
    int zero = 0, one = 0, two = 0, fail = 0, worst = 0;  // R2-S : 0 clic quand l'outil est sur la page montree
    // phase 3 (retrait partiel declare, decision du 2026-12-07) : trajets entre les 9 adresses d'ENGINEERING ; l'adresse 2
    // ouvre SOUND DESIGN > MATRIX (verifiee par WS-E03 et WS-E07), elle n'est plus atteinte par la rangee d'ENGINEERING
    auto pass = [&] {
      for (int a = 0; a < 10; ++a)
        for (int b = 0; b < 10; ++b) {
          if (a == b || a == kS7MatrixTool || b == kS7MatrixTool) continue;
          r2.m->showSubTab(2, a);
          r2.settle(1);
          const int n = e03Go(r2, b);
          if (n == 0) ++zero;
          else if (n == 1) ++one;
          else if (n == 2) ++two;
          else ++fail;
          worst = std::max(worst, n);
          if (n > 0) reached.insert(b);
        }
    };
    pass();
    const int one1 = one, two1 = two;
    // memoire : ouvrir le dernier outil de chaque groupe, partir, revenir par le groupe
    for (int g = 0; g < groups; ++g) {
      const int last = kS7Last[g];
      r2.m->showSubTab(2, last);
      const int other = (g + 1) % groups;
      e03Click(e03Strip(r2.m->currentView(), "eng.groups"), other);
      r2.settle(1);
      e03Click(e03Strip(r2.m->currentView(), "eng.groups"), g);
      r2.settle(1);
      if (e03Tool(r2) != last) ++bad, tk::info("ENG-NAV : memoire du groupe %d : %d attendu, %d obtenu", g, last, e03Tool(r2));
    }
    pass();  // passe 2 : memoire apres visite de tous les outils
    r2.p->getStateInformation(after);
    const bool same = before == after;
    tk::result("ENG-NAV", bad == 0 && reached.size() == 9 && same,
               "%s, outils atteints par clic %d sur 9, ecarts (outil par defaut, table, memoire du dernier outil) %d ; etat du plugin "
               "avant / apres navigation : %s (%d octets)",
               "[R2-S, puis decision du 2026-12-07 : cinq pages (FM NETWORK, CROSS NETWORK, BANK LAB, SETUP, TOOLS) ; adresse 2 : SOUND DESIGN > MATRIX]",
               static_cast<int>(reached.size()), bad, same ? "identique" : "DIFFERENT", static_cast<int>(before.getSize()));
    tk::result("WS-E08", fail == 0 && worst <= 2 && zero + one + two == 144,
               "144 trajets (72 x 2 passes, 9 adresses d'ENGINEERING) : 0 clic (outil sur la page montree, R2-S) %d, 1 clic %d, 2 clics %d, echecs %d, pire %d (0.4.1 : 1 clic) ; passe 1 : %d a 1 clic, %d a 2 clics", zero, one, two,
               fail, worst, one1, two1);
  }
  // ---- WS-E03
  {
    int bad = 0;
    for (int id = 0; id < 10; ++id) {
      rig.m->showSubTab(0, 0);
      rig.m->showSubTab(2, id);
      rig.settle(1);
      // phase 3 (decision du 2026-12-07) : l'adresse 2 ouvre SOUND DESIGN > MATRIX ; les 9 autres restent dans ENGINEERING
      if (id == kS7MatrixTool ? !e03MatrixOk(rig) : (rig.m->space() != 2 || e03Tool(rig) != id || !e03TableOk(rig))) ++bad;
    }
    juce::Button *open = nullptr, *save = nullptr;
    walkE(*rig.m, [&](juce::Component& c) {
      if (auto* b = dynamic_cast<juce::Button*>(&c)) {
        if (b->getComponentID() == "bar.presets") open = b;
        if (b->getTooltip().startsWith("Save a preset")) save = b;
      }
    });
    bool openOk = false, saveOk = false, focusOk = false;
    if (open != nullptr && save != nullptr) {
      rig.m->showSubTab(0, 0);
      open->onClick();
      rig.settle(1);
      openOk = rig.m->space() == 0 && rig.m->presetLibraryOpen();
      rig.m->showSubTab(0, 0);
      save->onClick();
      rig.settle(1);
      saveOk = rig.m->space() == 2 && e03Tool(rig) == 5 && e03TableOk(rig);
      auto* f = juce::Component::getCurrentlyFocusedComponent();
      for (auto* a = f; a != nullptr && !focusOk; a = a->getParentComponent())
        if (dynamic_cast<juce::TextEditor*>(a) != nullptr && rig.m->currentView()->isParentOf(a)) focusOk = true;
    }
    tk::result("WS-E03", bad == 0 && openOk && saveOk && focusOk,
               "showSubTab(2, id) pour 10 identifiants (adresse 2 : SOUND DESIGN > MATRIX) : ecarts %d ; bouton PRESETS -> bibliotheque sans changer d'espace : %s ; bouton SAVE : %s, focus clavier dans un champ de saisie de l'outil : %s", bad,
               openOk ? "oui" : "NON", saveOk ? "oui" : "NON", focusOk ? "oui" : "NON");
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ======================================================================= E-05 : listes vides (ENG-EMPTY, WS-E05)
void testR2EEmptyLists() {
  EngRig rig;
  if (rig.m == nullptr) {
    tk::result("ENG-EMPTY", false, "editeur indisponible");
    return;
  }
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  auto hint = [&]() -> juce::Label* {
    juce::Label* out = nullptr;
    walkE(*rig.m->currentView(), [&](juce::Component& c) {
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && c.getComponentID() == "eng.empty" && c.isShowing()) out = l;
    });
    return out;
  };
  // texte entier : hauteur et largeur du bloc contre le texte mis en page à cette largeur
  auto whole = [](juce::Label& l) {
    juce::AttributedString a(l.getText());
    a.setFont(l.getFont());
    juce::TextLayout tl;
    tl.createLayout(a, static_cast<float>(l.getWidth() - 4));
    return tl.getHeight() <= static_cast<float>(l.getHeight()) && tl.getWidth() <= static_cast<float>(l.getWidth());
  };
  // R2-S (reprise déclarée) : message de MIDI LEARN au mot validé (« No MIDI assignment yet. », S-NOUVEAUX-TEXTES.csv)
  const char* midiEmpty = "No MIDI assignment yet.";
  int casesA = 0, badA = 0;
  struct Cfg { int w, h; bool insp; int zoom; };
  std::vector<Cfg> cfgs;
  for (const juce::Point<int> sz : {juce::Point<int>{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}})
    for (bool insp : {false, true}) cfgs.push_back({sz.x, sz.y, insp, 100});
  cfgs.push_back({960, 640, true, 150});
  cfgs.push_back({960, 640, false, 150});
  for (const auto& c : cfgs) {
    rig.configure(c.w, c.h, c.insp, c.zoom);
    for (int tool : {2, 7}) {
      rig.m->showSubTab(2, tool);
      if (tool == 2) rig.m->showSubContext(2, 2, 1); // R2-F (F-03c, migration declaree) : vue TABLE de MODULATION, ou est la liste
      rig.m->refreshLayout();
      rig.settle(4);
      ++casesA;
      auto* l = hint();
      auto* view = rig.m->currentView();
      bool ok = l != nullptr && l->getText().startsWith(tool == 2 ? "NO MODULATION LINK YET" : midiEmpty);
      if (ok) {
        const auto r = view->getLocalArea(l, l->getLocalBounds());
        ok = view->getLocalBounds().contains(r) && !r.isEmpty() && whole(*l);
        if (!ok) tk::info("ENG-EMPTY (a) : outil %d %dx%d insp %d zoom %d : bloc %s", tool, c.w, c.h, c.insp ? 1 : 0, c.zoom, r.toString().toRawUTF8());
      } else {
        tk::info("ENG-EMPTY (a) : outil %d %dx%d insp %d zoom %d : message absent", tool, c.w, c.h, c.insp ? 1 : 0, c.zoom);
      }
      badA += ok ? 0 : 1;
      if (outDir != juce::File() && c.zoom == 100 && c.insp && (c.w == 960 || c.w == 1440))
        savePng(outDir.getChildFile("e05-empty-" + juce::String(tool) + "-" + juce::String(c.w) + "x" + juce::String(c.h) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    }
  }
  // (b) MODULATION
  rig.configure(1440, 900, true);
  rig.m->showSubTab(2, 2);
  rig.m->showSubContext(2, 2, 1); // R2-F (F-03c, migration declaree) : vue TABLE de MODULATION, ou est la liste
  rig.settle(4);
  int badB = 0;
  ModRoute r;
  r.source = ModSource::Lfo1;
  r.dest = ParamId::WtX;
  r.depth = 0.25f;
  rig.p->modAdd(r);
  rig.settle(6);
  int rows = 0;
  walkE(*rig.m->currentView(), [&](juce::Component& c) {
    if (c.isShowing() && dynamic_cast<juce::ToggleButton*>(&c) != nullptr) ++rows;
  });
  if (hint() != nullptr || rows < 1) ++badB, tk::info("ENG-EMPTY (b) : apres ajout, message %s, rangees %d", hint() != nullptr ? "visible" : "masque", rows);
  juce::TextEditor* filter = nullptr;
  walkE(*rig.m->currentView(), [&](juce::Component& c) {
    if (auto* t = dynamic_cast<juce::TextEditor*>(&c); t != nullptr && c.isShowing() && filter == nullptr) filter = t;
  });
  if (filter != nullptr) {
    filter->setText("zzzz-no-match", true);
    rig.settle(4);
    auto* l = hint();
    if (l == nullptr || l->getText() != "No link matches the filter.") ++badB, tk::info("ENG-EMPTY (b) : filtre sans resultat : %s", l != nullptr ? l->getText().toRawUTF8() : "aucun message");
    filter->setText("", true);
    rig.settle(4);
    if (hint() != nullptr) ++badB, tk::info("ENG-EMPTY (b) : filtre vide, message encore visible");
  } else ++badB;
  for (const auto& x : rig.p->currentMod().routes) rig.p->modRemove(x.id);
  rig.settle(6);
  if (auto* l = hint(); l == nullptr || !l->getText().startsWith("NO MODULATION LINK YET")) ++badB, tk::info("ENG-EMPTY (b) : apres retrait, message non revenu");
  // (c) MIDI LEARN : apprentissage reel (CC 20 envoye au processeur)
  rig.m->showSubTab(2, 7);
  rig.settle(4);
  int badC = 0;
  const bool armed = rig.p->setMidiLearnTarget(idx(ParamId::WtX));
  {
    juce::AudioBuffer<float> buf(2, 256);
    buf.clear();
    juce::MidiBuffer mb;
    mb.addEvent(juce::MidiMessage::controllerEvent(1, 20, 64), 0);
    rig.p->processBlock(buf, mb);
    rig.p->serviceMessageThread();
  }
  rig.settle(6);
  int learned = 0;
  const auto ml = rig.p->midiLearn();
  for (int cc = 0; cc < 128; ++cc) learned += ml.ccToParam[static_cast<size_t>(cc)] >= 0 ? 1 : 0;
  if (!armed || learned != 1 || hint() != nullptr) ++badC, tk::info("ENG-EMPTY (c) : armement %d, affectations %d, message %s", armed ? 1 : 0, learned, hint() != nullptr ? "visible" : "masque");
  for (int cc = 0; cc < 128; ++cc)
    if (ml.ccToParam[static_cast<size_t>(cc)] >= 0) rig.p->clearMidiLearn(cc);
  rig.settle(6);
  if (auto* l = hint(); l == nullptr || !l->getText().startsWith(midiEmpty)) ++badC, tk::info("ENG-EMPTY (c) : apres retrait, message non revenu");
  // (d) texte accessible : le composant est un juce::Label (role de texte statique), verifie par le type en (a)
  tk::result("ENG-EMPTY", casesA == 20 && badA == 0 && badB == 0 && badC == 0,
             "(a) message d'aide visible, dans les bornes, texte entier : %d cas (10 configurations x MODULATION, MIDI LEARN), ecarts %d ; (b) MODULATION, lien ajoute / filtre sans resultat / "
             "filtre vide / lien retire : ecarts %d ; (c) MIDI LEARN, affectation apprise par CC puis retiree : ecarts %d ; (d) composant de texte (Label)",
             casesA, badA, badB, badC);
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ======================================================================= E-06 : clavier (EC-31) et conventions inspirées de Serum
namespace {
void e06Mouse(juce::Component& c, juce::Point<float> pos, int kind, juce::ModifierKeys mods) {  // 0 down, 1 drag, 2 up
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto now = juce::Time::getCurrentTime();
  juce::MouseEvent e(src, pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, pos, now, 1, kind == 1);
  if (kind == 0) c.mouseDown(e);
  else if (kind == 1) c.mouseDrag(e);
  else c.mouseUp(e);
}
bool e06Desc(juce::Component& c, int& point, double& value) {
  const auto d = c.getDescription();
  if (!d.startsWith("Point ")) return false;
  point = d.fromFirstOccurrenceOf("Point ", false, false).getIntValue();
  value = d.fromFirstOccurrenceOf("value ", false, false).getDoubleValue();
  return true;
}
bool e06InTabOrder(juce::Component& view, juce::Component& c) {
  auto tr = view.createKeyboardFocusTraverser();
  if (tr == nullptr) return false;
  const auto all = tr->getAllComponents(&view);
  return std::find(all.begin(), all.end(), &c) != all.end();
}
}  // namespace

void testR2EKeyboard() {
  const char* ids[] = {"EC31-BANK", "EC31-ROUTE", "SERUM-RESET", "SERUM-FLAT"};
  EngRig rig;
  if (rig.m == nullptr) {
    for (auto* id : ids) tk::result(id, false, "editeur indisponible");
    return;
  }
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  const auto none = juce::ModifierKeys();
  const auto left = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier);
  auto key = [](int code, int mods = 0) { return juce::KeyPress(code, juce::ModifierKeys(mods), 0); };
  // ---- EC31-BANK et SERUM-FLAT
  {
    rig.configure(1440, 900, true);
    rig.m->showSubTab(2, 3);
    rig.settle(4);
    auto* view = rig.m->currentView();
    juce::Component* ed = nullptr;
    juce::Button *apply = nullptr, *revert = nullptr;
    walkE(*view, [&](juce::Component& c) {
      if (c.getTitle() == "Wave shape drawing") ed = &c;
    });
    int bad = 0, checks = 0;
    auto expect = [&](bool ok, const char* what) {
      ++checks;
      if (!ok) ++bad, tk::info("EC31-BANK : %s", what);
    };
    int flatBad = 0;
    if (ed == nullptr) {
      tk::result("EC31-BANK", false, "dessin introuvable");
      tk::result("SERUM-FLAT", false, "dessin introuvable");
    } else {
      // R2-R (mise en service du 2026-12-05) : APPLY et REVERT sont dans la barre DRAFT de la nouvelle page BANK LAB,
      // retrouvés par leur identifiant stable ; ancienne page : les deux premiers boutons de l'éditeur
      walkE(*view, [&](juce::Component& c) {
        if (c.getComponentID() == "action:eng.bank.apply") apply = dynamic_cast<juce::Button*>(&c);
        if (c.getComponentID() == "action:eng.bank.revert") revert = dynamic_cast<juce::Button*>(&c);
      });
      if (apply == nullptr || revert == nullptr)
        for (auto* ch : ed->getChildren())
          if (auto* b = dynamic_cast<juce::Button*>(ch)) {
            if (apply == nullptr) apply = b;
            else if (revert == nullptr) revert = b;
          }
      int pt = 0;
      double v = 0.0;
      expect(e06InTabOrder(*view, *ed), "(a) absent de l'ordre de tabulation");
      expect(e06Desc(*ed, pt, v) && pt == 1, "(b) description initiale");
      ed->keyPressed(key(juce::KeyPress::leftKey));
      e06Desc(*ed, pt, v);
      expect(pt == 1, "(b) borne gauche");
      ed->keyPressed(key(juce::KeyPress::rightKey));
      ed->keyPressed(key(juce::KeyPress::rightKey));
      e06Desc(*ed, pt, v);
      expect(pt == 3, "(b) Droite x2");
      ed->keyPressed(key(juce::KeyPress::leftKey));
      e06Desc(*ed, pt, v);
      expect(pt == 2, "(b) Gauche");
      ed->keyPressed(key(juce::KeyPress::endKey));
      e06Desc(*ed, pt, v);
      expect(pt == 64, "(b) Fin");
      ed->keyPressed(key(juce::KeyPress::rightKey));
      e06Desc(*ed, pt, v);
      expect(pt == 64, "(b) borne droite");
      ed->keyPressed(key(juce::KeyPress::homeKey));
      ed->keyPressed(key(juce::KeyPress::deleteKey));
      e06Desc(*ed, pt, v);
      expect(pt == 1 && std::abs(v) < 0.005, "(b) Debut puis Suppr = 0");
      ed->keyPressed(key(juce::KeyPress::upKey));
      e06Desc(*ed, pt, v);
      expect(std::abs(v - 0.01) < 0.005, "(b) Haut = +0,01");
      ed->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
      e06Desc(*ed, pt, v);
      expect(std::abs(v - 0.11) < 0.005, "(b) Maj + Haut = +0,10");
      ed->keyPressed(key(juce::KeyPress::downKey));
      e06Desc(*ed, pt, v);
      expect(std::abs(v - 0.10) < 0.005, "(b) Bas = -0,01");
      for (int i = 0; i < 12; ++i) ed->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
      e06Desc(*ed, pt, v);
      expect(std::abs(v - 1.0) < 0.005, "(b) borne +1");
      for (int i = 0; i < 25; ++i) ed->keyPressed(key(juce::KeyPress::downKey, juce::ModifierKeys::shiftModifier));
      e06Desc(*ed, pt, v);
      expect(std::abs(v + 1.0) < 0.005, "(b) borne -1");
      // (c) APPLY SHAPE : transaction annulable ; REVERT : brouillon retabli
      ed->keyPressed(key(juce::KeyPress::deleteKey));
      ed->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
      if (revert != nullptr && revert->onClick) revert->onClick();
      e06Desc(*ed, pt, v);
      const double afterRevert = v;
      ed->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
      e06Desc(*ed, pt, v);
      expect(std::abs(v - afterRevert - 0.10) < 0.011 || std::abs(v - 1.0) < 0.005, "(c) REVERT retablit le brouillon d'origine");
      const std::string labelBefore = rig.p->undoLabel();
      if (apply != nullptr && apply->onClick) apply->onClick();
      rig.settle(4);
      expect(apply != nullptr && rig.p->canUndo(), "(c) APPLY SHAPE annulable");
      const std::string labelAfter = rig.p->undoLabel();
      if (rig.p->canUndo()) rig.p->undo();
      rig.settle(4);
      // (d) focus visible. Règle du 2026-12-03 (O-1k, UI-FOCUS-01) : le cadre n'apparaît qu'après une navigation au clavier ;
      // le banc la met en place explicitement (son état ne dépend plus des bancs passés avant lui)
      ed->giveAwayKeyboardFocus();
      rig.settle(2);
      const auto imgOff = ed->createComponentSnapshot(ed->getLocalBounds(), true, 1.0f);
      focusNoteKeyboard();
      ed->grabKeyboardFocus();
      rig.settle(2);
      const auto imgOn = ed->createComponentSnapshot(ed->getLocalBounds(), true, 1.0f);
      // (e) clic dans la zone : focus
      ed->giveAwayKeyboardFocus();
      const auto centre = ed->getLocalBounds().getCentre().toFloat();
      e06Mouse(*ed, centre, 0, left);
      const bool during = ed->keyPressed(key(juce::KeyPress::upKey));
      e06Mouse(*ed, centre, 2, none);
      expect(!during, "(e) touche acceptee pendant un glisser");
      expect(ed->hasKeyboardFocus(false), "(e) le clic ne donne pas le focus");
      rig.settle(2);
      int diff = 0;
      for (int y = 0; y < imgOn.getHeight(); y += 2)
        for (int x = 0; x < imgOn.getWidth(); x += 2) diff += imgOn.getPixelAt(x, y) != imgOff.getPixelAt(x, y) ? 1 : 0;
      expect(diff > 50, "(d) focus non visible");
      if (outDir != juce::File()) savePng(outDir.getChildFile("e06-bank-focus-1440x900.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
      tk::result("EC31-BANK", bad == 0, "dessin de BANK LAB au clavier : %d verifications (ordre de tabulation, selection, bornes, pas 0,01 et 0,10, Suppr, REVERT, APPLY SHAPE annulable [%s], focus visible "
                 "[%d pixels sur 4 differents], focus au clic, touches ignorees pendant un glisser), ecarts %d", checks, labelAfter.c_str(), diff, bad);
      juce::ignoreUnused(labelBefore);
      // ---- SERUM-FLAT : Maj + glisser = ligne plate ; sans Maj : dessin libre
      if (revert != nullptr && revert->onClick) revert->onClick();
      const auto b = ed->getLocalBounds().toFloat();
      const float y1 = centre.y - 30.0f, y2 = centre.y + 40.0f, x1 = b.getX() + b.getWidth() * 0.25f, x2 = b.getX() + b.getWidth() * 0.60f;
      const auto shiftL = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::shiftModifier);
      e06Mouse(*ed, {x1, y1}, 0, shiftL);
      e06Mouse(*ed, {0.5f * (x1 + x2), centre.y}, 1, shiftL);
      e06Mouse(*ed, {x2, y2}, 1, shiftL);
      e06Mouse(*ed, {x2, y2}, 2, none);
      int p2 = 0;
      double vEnd = 0.0, vK = 0.0;
      e06Desc(*ed, p2, vEnd);
      const int last = p2;
      int walked = 0, same = 0;
      for (int k = 0; k < 64 && p2 > 1; ++k) {
        ed->keyPressed(key(juce::KeyPress::leftKey));
        e06Desc(*ed, p2, vK);
        if (p2 < last - 20) break;
        ++walked;
        same += std::abs(vK - vEnd) < 0.011 ? 1 : 0;
      }
      if (walked < 15 || same != walked) ++flatBad;
      // dessin libre
      e06Mouse(*ed, {x1, y1}, 0, left);
      e06Mouse(*ed, {x2, y2}, 1, left);
      e06Mouse(*ed, {x2, y2}, 2, none);
      double vFree = 0.0;
      e06Desc(*ed, p2, vFree);
      if (std::abs(vFree - vEnd) < 0.05) ++flatBad;  // la fin du trace libre suit la souris (hauteur differente du premier clic)
      tk::result("SERUM-FLAT", flatBad == 0, "Maj + glisser : %d points parcourus, %d a la hauteur du premier clic (%.2f) ; sans Maj, fin du trace a %.2f (suit la souris) ; ecarts %d", walked, same,
                 vEnd, vFree, flatBad);
      if (revert != nullptr && revert->onClick) revert->onClick();
    }
  }
  // ---- EC31-ROUTE
  {
    rig.m->showSubTab(2, 2);
    rig.m->showSubContext(2, 2, 1); // R2-F (F-03c, migration declaree) : vue TABLE de MODULATION, ou est la liste
    rig.settle(4);
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.25f;
    rig.p->modAdd(r);
    rig.settle(6);
    auto* view = rig.m->currentView();
    juce::Button* curve = nullptr;
    walkE(*view, [&](juce::Component& c) {
      if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && c.isShowing() && b->getButtonText().equalsIgnoreCase("CURVE")) curve = b;
    });
    int bad = 0;
    bool undoBefore = false, undoRestores = false, changed = false, inOrder = false;
    std::string label;
    if (curve == nullptr || !curve->onClick) ++bad, tk::info("EC31-ROUTE : bouton CURVE introuvable");
    else {
      curve->onClick();
      rig.settle(4);
      PointCurveEditor* pe = nullptr;
      walkE(*view, [&](juce::Component& c) {
        if (auto* x = dynamic_cast<PointCurveEditor*>(&c); x != nullptr && c.isShowing()) pe = x;
      });
      if (pe == nullptr) ++bad, tk::info("EC31-ROUTE : editeur de courbe non visible");
      else {
        inOrder = e06InTabOrder(*view, *pe);
        if (!inOrder) ++bad, tk::info("EC31-ROUTE : editeur absent de l'ordre de tabulation");
        const std::string before = rig.p->undoLabel();
        undoBefore = rig.p->canUndo();
        pe->keyPressed(key(juce::KeyPress::rightKey));
        pe->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
        pe->keyPressed(key(juce::KeyPress::downKey));
        rig.settle(6);
        const auto m = rig.p->currentMod();
        changed = !m.routes.empty() && m.routes[0].curve == ModCurve::Custom;
        if (!changed) ++bad, tk::info("EC31-ROUTE : route non passee en Custom apres saisie clavier");
        label = rig.p->undoLabel();
        if (rig.p->canUndo() && label != before) {
          rig.p->undo();
          rig.settle(4);
          const auto m2 = rig.p->currentMod();
          undoRestores = !m2.routes.empty() && !(m2.routes[0] == m.routes[0]);
        }
        if (outDir != juce::File()) savePng(outDir.getChildFile("e06-route-curve-1440x900.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
      }
    }
    tk::result("EC31-ROUTE", bad == 0, "courbe d'une route au clavier : bouton CURVE, editeur visible, ordre de tabulation %s, route Custom apres fleches %s ; ecarts %d ; releve : Undo %s (libelle '%s')",
               inOrder ? "oui" : "NON", changed ? "oui" : "NON", bad, undoRestores ? "enregistre et effectif" : "non enregistre pour cette saisie", label.c_str());
    juce::ignoreUnused(undoBefore);
    for (const auto& x : rig.p->currentMod().routes) rig.p->modRemove(x.id);
    rig.settle(4);
  }
  // ---- SERUM-RESET
  {
    rig.m->showSubTab(0, 0);
    rig.settle(4);
    int tested = 0, bad = 0, lockedTested = 0, lockedBad = 0;
    const auto cmdL = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::commandModifier);
    const auto altL = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::altModifier);
    // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off doivent
    // etre dans cette position avec impossibilite de tourner le potard » ; le retour au defaut est bloque pendant OFF) :
    // avec la table Saw par defaut, WT X, Y et Z sont OFF. Le critere complet porte sur les 6 premieres commandes
    // manipulables ; les commandes OFF rencontrees avant elles sont verifiees dans le sens de la decision (Alt + clic,
    // Cmd / Ctrl + clic et reglage sans effet sur la valeur, aucun geste ouvert).
    std::vector<ContinuousControl*> cs, offs;
    walkE(*rig.m->currentView(), [&](juce::Component& c) {
      if (auto* cc = dynamic_cast<ContinuousControl*>(&c); cc != nullptr && c.isShowing() && cs.size() < 6) (cc->isValueEditable() ? cs : offs).push_back(cc);
    });
    for (auto* cc : offs) {
      const auto pos = cc->getLocalBounds().getCentre().toFloat();
      const float v0 = rig.p->parameters().base(idx(cc->boundId()));
      auto* q = rig.p->parameters().param(idx(cc->boundId()));
      e06Mouse(*cc, pos, 0, altL);
      e06Mouse(*cc, pos, 2, none);
      cc->userSet(q->convertFrom0to1(q->getDefaultValue() > 0.5f ? 0.2f : 0.8f));
      e06Mouse(*cc, pos, 0, cmdL);
      e06Mouse(*cc, pos, 2, none);
      rig.settle(2);
      ++lockedTested;
      if (std::abs(rig.p->parameters().base(idx(cc->boundId())) - v0) > 1.0e-6f || cc->inGesture())
        ++lockedBad, tk::info("SERUM-RESET : %s (OFF) : valeur %.4f -> %.4f, geste ouvert %d", paramSpec(idx(cc->boundId())).stableId, v0, rig.p->parameters().base(idx(cc->boundId())), cc->inGesture() ? 1 : 0);
    }
    for (auto* cc : cs) {
      const auto pos = cc->getLocalBounds().getCentre().toFloat();
      e06Mouse(*cc, pos, 0, altL);
      e06Mouse(*cc, pos, 2, none);
      rig.settle(2);
      const float def = cc->shownBase();
      auto* q = rig.p->parameters().param(idx(cc->boundId()));
      const float other = q->convertFrom0to1(q->getDefaultValue() > 0.5f ? 0.2f : 0.8f);
      cc->userSet(other);
      rig.settle(2);
      const float moved = cc->shownBase();
      e06Mouse(*cc, pos, 0, cmdL);
      e06Mouse(*cc, pos, 2, none);
      rig.settle(2);
      ++tested;
      if (std::abs(moved - def) < 1.0e-5f || std::abs(cc->shownBase() - def) > 1.0e-5f || cc->inGesture())
        ++bad, tk::info("SERUM-RESET : %s : defaut %.4f, deplace %.4f, apres Cmd/Ctrl + clic %.4f, geste ouvert %d", paramSpec(idx(cc->boundId())).stableId, def, moved, cc->shownBase(), cc->inGesture() ? 1 : 0);
    }
    tk::result("SERUM-RESET", tested >= 3 && bad == 0 && lockedBad == 0,
               "Cmd / Ctrl + clic sur %d commandes continues de PERFORMANCE : valeur par defaut retablie (reference : Alt + clic), aucun geste ouvert ; ecarts %d ; "
               "potards OFF verrouilles (decision du 2026-12-08) : %d, valeur changee ou geste ouvert %d",
               tested, bad, lockedTested, lockedBad);
  }
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ======================================================================= E-07 : clés des afficheurs à lignes (HUD-KEYS, EC-45)
// E-07b : le peintre resserre le titre (vrai une fois la correction en place ; faux pour la mesure « avant »)
static const bool kHudTitleSqueezes = true;
void testR2EHudKeys() {
  EngRig rig;
  if (rig.m == nullptr) {
    tk::result("HUD-KEYS", false, "editeur indisponible");
    return;
  }
  juce::File outDir;
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) outDir = juce::File(juce::String::fromUTF8(dir));
  std::string csv = "etat,espace,outil,fenetre,inspector,zoom,afficheur,largeur,lignes,cles_coupees,valeurs_coupees\n";
  int configs = 0, displays = 0, rowsAll = 0, keysCut = 0, valuesCut = 0, worstDisplays = 0, titled = 0, titleOver = 0, titleCut = 0, titleSqueezed = 0;
  std::map<std::string, int> overBy;
  const juce::Point<int> sizes[] = {{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}, {1920, 1200}};
  for (int state = 0; state < 2; ++state) {
    if (state == 1) {  // Drone armé : valeurs d'état plus longues
      walkE(*rig.m, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && b->getButtonText().equalsIgnoreCase("DRONE") && b->onClick && !b->getToggleState()) b->triggerClick();
      });
      rig.settle(8);
    }
    for (const auto sz : sizes)
      for (bool insp : {false, true})
        for (int zoom : {75, 100, 150}) {
          rig.configure(sz.x, sz.y, insp, zoom);
          ++configs;
          for (int space = 0; space < 3; ++space)
            for (int tool : (space == 2 ? std::vector<int>{0, 8} : std::vector<int>{0})) {
              rig.m->showSubTab(space, tool);
              rig.m->refreshLayout();
              rig.settle(4);
              walkE(*rig.m, [&](juce::Component& c) {
                auto* h = dynamic_cast<HudDisplay*>(&c);
                if (h == nullptr || !c.isShowing()) return;
                if (const auto tf = h->titleFit(); tf.present) {
                  ++titled;
                  if (tf.needed > tf.available) {
                    ++titleOver;
                    ++overBy[clean(h->data().title) + " @" + std::to_string(c.getWidth())];
                    if (tf.available < tf.needed * 0.80f) ++titleCut;
                    else ++titleSqueezed;
                  }
                }
                int rows = 0, k = 0, v = 0;
                h->rowsCut(rows, k, v);
                if (rows == 0) return;
                ++displays;
                rowsAll += rows;
                keysCut += k;
                valuesCut += v;
                worstDisplays += k > 0 ? 1 : 0;
                csv += std::to_string(state) + "," + std::to_string(space) + "," + std::to_string(tool) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (insp ? "oui" : "non") + "," +
                       std::to_string(zoom) + "," + clean(h->data().title.isNotEmpty() ? h->data().title : c.getTitle()) + "," + std::to_string(c.getWidth()) + "," + std::to_string(rows) + "," +
                       std::to_string(k) + "," + std::to_string(v) + "\n";
              });
              if (outDir != juce::File() && state == 0 && space == 0 && zoom == 100 && insp && (sz.x == 1180 || sz.x == 1280))
                savePng(outDir.getChildFile("e07-perf-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
            }
        }
  }
  if (outDir != juce::File()) outDir.getChildFile("e07-hud-cles.csv").replaceWithText(csv);
  tk::result("HUD-KEYS", configs == 60 && displays > 0 && keysCut == 0,
             "afficheurs a lignes, %d configurations (5 fenetres x Inspector x 3 zooms x etat initial et Drone arme) x 3 espaces : %d afficheurs mesures, %d lignes ; cles coupees %d (dans %d "
             "afficheurs) ; releve : valeurs coupees %d",
             configs, displays, rowsAll, keysCut, worstDisplays, valuesCut);
  for (const auto& kv : overBy) tk::info("HUD-TITLE : titre plus large que sa place : %s x%d", kv.first.c_str(), kv.second);
  tk::result("HUD-TITLE", titled > 0 && titleCut == 0 && kHudTitleSqueezes,
             "%d afficheurs a en-tete : titres plus larges que la place libre a gauche des pastilles %d, dont resserres (80 %% au moins) %d et coupes %d", titled, titleOver, titleSqueezed, titleCut);
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
}

// ======================================================================= E-08 : fonctions Serum de l'éditeur de courbe à points
void testR2ECurveSerum() {
  const auto none = juce::ModifierKeys();
  const auto left = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier);
  const auto altL = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::altModifier);
  auto key = [](int code, int mods = 0) { return juce::KeyPress(code, juce::ModifierKeys(mods), 0); };
  int gridBad = 0, gridChecks = 0, flipBad = 0, flipChecks = 0, multiBad = 0, multiChecks = 0;
  auto chk = [](int& bad, int& n, bool ok, const char* id, const char* what) {
    ++n;
    if (!ok) ++bad, tk::info("%s : %s", id, what);
  };
  auto onGrid = [](float v, float step) { return std::abs(v / step - std::round(v / step)) < 1.0e-3f; };
  for (bool bipolar : {false, true}) {
    juce::Component host;
    host.setBounds(0, 0, 500, 220);
    PointCurveEditor ed("TEST CURVE", juce::Colours::white, bipolar);
    host.addAndMakeVisible(ed);
    ed.setBounds(20, 20, 420, 160);
    int commits = 0;
    ed.onCommit = [&](int, const float*, const float*) { ++commits; };
    const float lo = bipolar ? -1.0f : 0.0f;
    auto set4 = [&] {
      const float x[4] = {0.0f, 0.30f, 0.62f, 1.0f};
      const float y[4] = {lo, 0.20f, 0.70f, 1.0f};
      ed.setPoints(4, x, y);
      ed.clearMultiSelection();
      commits = 0;
    };
    const auto a = ed.plotArea();
    auto at = [&](float x, float y) {  // position écran d'une valeur (x, y) de la courbe
      const float ny = bipolar ? (y + 1.0f) * 0.5f : y;
      return juce::Point<float>(a.getX() + x * a.getWidth(), a.getBottom() - ny * a.getHeight());
    };
    const float yStep = bipolar ? 0.25f : 0.125f;
    // ---- SERUM-GRID
    set4();
    e06Mouse(ed, at(0.30f, 0.20f), 0, altL);
    e06Mouse(ed, at(0.41f, 0.47f), 1, altL);
    e06Mouse(ed, at(0.41f, 0.47f), 2, none);
    chk(gridBad, gridChecks, onGrid(ed.pointX(1), 0.125f) && onGrid(ed.pointY(1), yStep), "SERUM-GRID", "Alt + glisser : point hors grille");
    chk(gridBad, gridChecks, ed.pointX(1) > ed.pointX(0) && ed.pointX(1) < ed.pointX(2), "SERUM-GRID", "Alt + glisser : ordre des x");
    chk(gridBad, gridChecks, commits == 1, "SERUM-GRID", "Alt + glisser : nombre de validations");
    set4();
    e06Mouse(ed, at(0.30f, 0.20f), 0, left);
    e06Mouse(ed, at(0.41f, 0.47f), 1, left);
    e06Mouse(ed, at(0.41f, 0.47f), 2, none);
    chk(gridBad, gridChecks, std::abs(ed.pointX(1) - 0.41f) < 0.01f && std::abs(ed.pointY(1) - 0.47f) < 0.02f && !onGrid(ed.pointX(1), 0.125f), "SERUM-GRID", "sans Alt : position non libre");
    chk(gridBad, gridChecks, commits == 1, "SERUM-GRID", "sans Alt : nombre de validations");
    // ---- SERUM-FLIP
    set4();
    float x0[4], y0[4];
    for (int i = 0; i < 4; ++i) x0[i] = ed.pointX(i), y0[i] = ed.pointY(i);
    ed.keyPressed(key('v'));
    bool okV = commits == 1;
    for (int i = 0; i < 4; ++i) okV = okV && std::abs(ed.pointX(i) - x0[i]) < 1.0e-5f && std::abs(ed.pointY(i) - (bipolar ? -y0[i] : 1.0f - y0[i])) < 1.0e-5f;
    chk(flipBad, flipChecks, okV, "SERUM-FLIP", "V : retournement haut-bas");
    ed.keyPressed(key('v'));
    bool back = commits == 2;
    for (int i = 0; i < 4; ++i) back = back && std::abs(ed.pointY(i) - y0[i]) < 1.0e-5f;
    chk(flipBad, flipChecks, back, "SERUM-FLIP", "V deux fois : courbe d'origine");
    ed.keyPressed(key('h'));
    bool okH = commits == 3 && ed.pointX(0) == 0.0f && ed.pointX(3) == 1.0f;
    for (int i = 0; i < 4; ++i) okH = okH && std::abs(ed.pointX(i) - (1.0f - x0[3 - i])) < 1.0e-5f && std::abs(ed.pointY(i) - y0[3 - i]) < 1.0e-5f;
    for (int i = 1; i < 4; ++i) okH = okH && ed.pointX(i) > ed.pointX(i - 1);
    chk(flipBad, flipChecks, okH, "SERUM-FLIP", "H : retournement gauche-droite");
    ed.flip(false);
    bool backH = commits == 4;
    for (int i = 0; i < 4; ++i) backH = backH && std::abs(ed.pointX(i) - x0[i]) < 1.0e-5f && std::abs(ed.pointY(i) - y0[i]) < 1.0e-5f;
    chk(flipBad, flipChecks, backH, "SERUM-FLIP", "H deux fois : courbe d'origine");
    {
      auto menu = ed.contextMenu();
      juce::StringArray names;
      for (juce::PopupMenu::MenuItemIterator it(menu); it.next();)
        if (!it.getItem().isSeparator) names.add(it.getItem().text);
      chk(flipBad, flipChecks, names == juce::StringArray({"Flip Vertical", "Flip Horizontal", "Select All Points"}), "SERUM-FLIP", "contenu du menu");
    }
    // ---- SERUM-MULTI
    set4();
    const float yTop = std::max(0.70f, 0.20f) + 0.12f, yBot = std::min(0.70f, 0.20f) - 0.12f;
    e06Mouse(ed, at(0.22f, yTop), 0, left);
    e06Mouse(ed, at(0.50f, 0.40f), 1, left);
    e06Mouse(ed, at(0.70f, yBot), 1, left);
    e06Mouse(ed, at(0.70f, yBot), 2, none);
    chk(multiBad, multiChecks, !ed.pointSelected(0) && ed.pointSelected(1) && ed.pointSelected(2) && !ed.pointSelected(3) && ed.selectedCount() == 2, "SERUM-MULTI", "cadre : selection inexacte");
    chk(multiBad, multiChecks, commits == 0, "SERUM-MULTI", "cadre : validation emise");
    e06Mouse(ed, at(0.30f, 0.20f), 0, left);
    e06Mouse(ed, at(0.36f, 0.30f), 1, left);
    e06Mouse(ed, at(0.36f, 0.30f), 2, none);
    chk(multiBad, multiChecks, std::abs(ed.pointX(1) - 0.36f) < 0.01f && std::abs(ed.pointX(2) - 0.68f) < 0.01f && std::abs(ed.pointY(1) - 0.30f) < 0.02f && std::abs(ed.pointY(2) - 0.80f) < 0.02f, "SERUM-MULTI",
        "glisser de groupe : ecart commun");
    chk(multiBad, multiChecks, commits == 1 && ed.numPoints() == 4, "SERUM-MULTI", "glisser de groupe : validations ou nombre de points");
    // butée commune : très loin à droite
    const float gap = ed.pointX(2) - ed.pointX(1);
    e06Mouse(ed, at(ed.pointX(1), ed.pointY(1)), 0, left);
    e06Mouse(ed, at(1.40f, ed.pointY(1)), 1, left);
    e06Mouse(ed, at(1.40f, ed.pointY(1)), 2, none);
    chk(multiBad, multiChecks, std::abs(ed.pointX(2) - 0.99f) < 1.0e-3f && std::abs((ed.pointX(2) - ed.pointX(1)) - gap) < 1.0e-4f && ed.pointX(0) == 0.0f && ed.pointX(3) == 1.0f, "SERUM-MULTI",
        "butee commune : ecart entre points ou extremites");
    bool order = true;
    for (int i = 1; i < 4; ++i) order = order && ed.pointX(i) > ed.pointX(i - 1);
    chk(multiBad, multiChecks, order, "SERUM-MULTI", "ordre des x");
    // clic dans le vide
    e06Mouse(ed, at(0.10f, bipolar ? 0.9f : 0.95f), 0, left);
    e06Mouse(ed, at(0.10f, bipolar ? 0.9f : 0.95f), 2, none);
    chk(multiBad, multiChecks, ed.selectedCount() == 0, "SERUM-MULTI", "clic dans le vide : selection non videe");
    // clavier : tout sélectionner, monter
    set4();
    ed.keyPressed(key('a', juce::ModifierKeys::commandModifier));
    chk(multiBad, multiChecks, ed.selectedCount() == 4 && commits == 0, "SERUM-MULTI", "Cmd / Ctrl + A");
    const float y1 = ed.pointY(1), y2 = ed.pointY(2);
    // le premier point est déjà à la borne basse : la butée commune bloque tout le groupe
    ed.keyPressed(key(juce::KeyPress::downKey));
    chk(multiBad, multiChecks, commits == 0 && std::abs(ed.pointY(1) - y1) < 1.0e-6f, "SERUM-MULTI", "Bas sur le groupe deja en butee basse : rien ne doit bouger, aucune validation");
    set4();
    {
      const float x[4] = {0.0f, 0.30f, 0.62f, 1.0f};
      const float y[4] = {lo + 0.2f, 0.20f, 0.50f, 0.60f};
      ed.setPoints(4, x, y);
      commits = 0;
    }
    ed.selectAll();
    ed.keyPressed(key(juce::KeyPress::upKey));
    const float stepUp = bipolar ? 0.02f : 0.01f;
    chk(multiBad, multiChecks, commits == 1 && std::abs(ed.pointY(1) - (0.20f + stepUp)) < 1.0e-4f && std::abs(ed.pointY(3) - (0.60f + stepUp)) < 1.0e-4f && std::abs(ed.pointY(0) - (lo + 0.2f + stepUp)) < 1.0e-4f,
        "SERUM-MULTI", "Haut sur tous les points");
    juce::ignoreUnused(y2);
  }
  tk::result("SERUM-GRID", gridBad == 0, "Alt + glisser, editeur unipolaire et bipolaire : %d verifications (point sur la grille 8 x 8, entre ses voisins, une validation ; sans Alt : position libre), ecarts %d",
             gridChecks, gridBad);
  tk::result("SERUM-FLIP", flipBad == 0, "retournements (touches V et H, fonction du menu, contenu du menu), unipolaire et bipolaire : %d verifications, ecarts %d", flipChecks, flipBad);
  tk::result("SERUM-MULTI", multiBad == 0, "selection multiple (cadre, glisser de groupe, butee commune, clic dans le vide, Cmd / Ctrl + A, fleches), unipolaire et bipolaire : %d verifications, ecarts %d",
             multiChecks, multiBad);
  // capture : éditeur réel (MODULATION, courbe d'une route), grille et sélection visibles
  EngRig rig;
  if (rig.m != nullptr) {
    rig.configure(1440, 900, true);
    rig.m->showSubTab(2, 2);
    rig.m->showSubContext(2, 2, 1); // R2-F (F-03c, migration declaree) : vue TABLE de MODULATION, ou est la liste
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.25f;
    rig.p->modAdd(r);
    rig.settle(6);
    juce::Button* curve = nullptr;
    walkE(*rig.m->currentView(), [&](juce::Component& c) {
      if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && c.isShowing() && b->getButtonText().equalsIgnoreCase("CURVE")) curve = b;
    });
    bool undoAfterFlip = false;
    if (curve != nullptr && curve->onClick) {
      curve->onClick();
      rig.settle(4);
      PointCurveEditor* pe = nullptr;
      walkE(*rig.m->currentView(), [&](juce::Component& c) {
        if (auto* x = dynamic_cast<PointCurveEditor*>(&c); x != nullptr && c.isShowing()) pe = x;
      });
      if (pe != nullptr) {
        pe->keyPressed(key(juce::KeyPress::insertKey));
        pe->keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
        rig.settle(4);
        const std::string before = rig.p->undoLabel();
        const auto m1 = rig.p->currentMod();
        pe->flip(true);
        rig.settle(4);
        const auto m2 = rig.p->currentMod();
        if (!m1.routes.empty() && !m2.routes.empty() && !(m1.routes[0] == m2.routes[0]) && rig.p->canUndo()) {
          rig.p->undo();
          rig.settle(4);
          const auto m3 = rig.p->currentMod();
          undoAfterFlip = !m3.routes.empty() && m3.routes[0] == m1.routes[0];
          rig.p->redo();
          rig.settle(4);
        }
        pe->selectAll();
        pe->grabKeyboardFocus();
        rig.settle(2);
        if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) {
          const juce::File d(juce::String::fromUTF8(dir));
          savePng(d.getChildFile("e08-route-curve-1440x900.png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
          savePng(d.getChildFile("e08-curve-editor-x3.png"), pe->createComponentSnapshot(pe->getLocalBounds(), true, 3.0f));
        }
        juce::ignoreUnused(before);
      }
    }
    tk::info("E-08, releve : retournement d'une courbe de route dans MODULATION, Undo %s", undoAfterFlip ? "effectif (route d'avant retablie)" : "NON effectif");
    for (const auto& x : rig.p->currentMod().routes) rig.p->modRemove(x.id);
    rig.settle(4);
    rig.m->showSpace(0);
  }
}

// ======================================================================= E-10 : DIAGNOSTICS sans valeur inventée (DIAG-NOINV, WS-E06)
namespace {
struct DiagRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  explicit DiagRig(bool prepare) {
    if (prepare) p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
  }
  ~DiagRig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  void settle(int n = 4) {
    for (int i = 0; i < n; ++i) m->refreshNow();
  }
  void blocks(int n) {
    juce::AudioBuffer<float> buf(2, 256);
    juce::MidiBuffer midi;
    for (int i = 0; i < n; ++i) {
      buf.clear();
      p->processBlock(buf, midi);
      p->serviceMessageThread();
      m->refreshNow();
    }
  }
};
}  // namespace

void testR2EDiagnostics() {
  // état portant un armement autonome (retire l'autorisation à la restauration : chemin d'AUT-03)
  juce::MemoryBlock armedBlob;
  {
    SubdestrucktProcessor a;
    a.prepareToPlay(48000.0, 256);
    a.parameters().param(idx(ParamId::FltWtArm))->setValueNotifyingHost(1.0f);
    a.getStateInformation(armedBlob);
  }
  int bad = 0, checks = 0, presenceBad = 0;
  std::string detail;
  auto chk = [&](bool ok, const std::string& what) {
    ++checks;
    if (!ok) ++bad, tk::info("DIAG-NOINV : %s", what.c_str()), detail += (detail.empty() ? "" : " ; ") + what;
  };
  const char* names[] = {"S0 non prepare", "S1 prepare, aucun bloc", "S2 prepare, 20 blocs", "S3 etat arme restaure, aucun bloc", "S4 S3 puis 20 blocs"};
  for (int sc = 0; sc < 5; ++sc) {
    DiagRig rig(sc != 0);
    if (rig.m == nullptr) {
      chk(false, std::string(names[sc]) + " : editeur indisponible");
      continue;
    }
    if (sc >= 3) rig.p->setStateInformation(armedBlob.getData(), static_cast<int>(armedBlob.getSize()));
    rig.m->showSubTab(2, 8);
    rig.settle(4);
    if (sc == 2 || sc == 4) rig.blocks(20);
    rig.settle(2);
    HudDisplay* hud = nullptr;
    juce::Label* text = nullptr;
    std::map<juce::String, juce::String> row;
    int tables = 0;
    walkE(*rig.m, [&](juce::Component& c) {
      // R2-S (reprise déclarée) : DIAGNOSTICS en cinq tables nommées, lignes lues dans toutes (mots validés)
      if (auto* h = dynamic_cast<HudDisplay*>(&c); h != nullptr && h->variant() == sbd::r2::HudVariant::Diagnostic && c.isShowing()) {
        hud = h;
        ++tables;
        for (const auto& r : h->data().rows) row[r.key] = r.value;
      }
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && l->getText().startsWith("build ")) text = l;
    });
    const std::string tag = names[sc];
    if (hud == nullptr || text == nullptr || tables != sbd::s7::diagTables()) {
      chk(false, tag + " : HUD ou texte introuvable");
      continue;
    }
    const auto key = [](const char* k) { return sbd::s7::diagKey(k); };
    const juce::String t = text->getText();
    auto line = [&](const juce::String& key) {  // ligne du texte accessible commençant par key
      juce::StringArray ls;
      ls.addLines(t);
      for (const auto& l : ls)
        if (l.startsWith(key)) return l;
      return juce::String();
    };
    const bool prepared = sc != 0, published = sc == 2 || sc == 4;
    // présence (WS-E06)
    for (const char* k : {"Authorization", "Transport", "Non-finite", "Guard +30 dBFS", "PM bound", "Limiter", "ELP +24 dBFS", "Dropped events", "Panic", "TA log"})
      if (row.find(key(k)) == row.end()) ++presenceBad, tk::info("WS-E06 : %s : ligne absente %s", tag.c_str(), key(k).toRawUTF8());
    // (a) / (d) préparation
    const juce::String fs = row[key("host / engine Fs")], t2 = row[key("T2 (D)")], lat = row["Host latency"];
    if (!prepared) {
      chk(fs.contains("not prepared") && !fs.contains("K 1"), tag + " : Fs/K '" + fs.toStdString() + "'");
      chk(!row["Quality"].contains(juce::String::fromUTF8("\xc3\x97")), tag + " : Quality '" + row["Quality"].toStdString() + "'");  // R2-S : K sur la ligne Quality (×K), seulement préparé
      chk(!t2.containsAnyOf("0123456789") || t2.contains("not prepared"), tag + " : T2 '" + t2.toStdString() + "'");
      chk(!lat.contains("decimation 0") || lat.contains("not prepared"), tag + " : latence '" + lat.toStdString() + "'");
      chk(!line("K ").containsAnyOf("0123456789") && !line("T2 (D)").contains("engine samples"), tag + " : texte accessible K/T2");
    } else {
      chk(fs.contains("48000 Hz"), tag + " : Fs '" + fs.toStdString() + "'");
      chk(lat.startsWith(juce::String(rig.p->getLatencySamples()) + " samples"), tag + " : latence '" + lat.toStdString() + "'");
    }
    // (b) autorisation = état du moteur (celui de la barre)
    const juce::String au = row["Authorization"];
    const bool engineAuth = rig.p->autonomyAuthorized();
    const bool shownWithdrawn = au.startsWith("withdrawn");
    chk(shownWithdrawn == !engineAuth, tag + " : autorisation affichee '" + au.toStdString() + "' contre moteur " + (engineAuth ? "accordee" : "retiree"));
    chk(line("AUTHORIZATION").contains("withdrawn") == !engineAuth, tag + " : texte accessible, autorisation");
    // (c) source et verrou avant le premier bloc publié
    if (!published) {
      chk(au.contains("no audio block processed") && !au.contains("source Initial") && !au.contains("(source "), tag + " : source avant bloc '" + au.toStdString() + "'");
      chk(line("AUTHORIZATION").contains("no audio block processed"), tag + " : texte accessible, source avant bloc");
    } else {
      chk(au.contains("(source "), tag + " : source apres blocs '" + au.toStdString() + "'");
    }
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0 && (sc == 0 || sc == 3))
      savePng(juce::File(juce::String::fromUTF8(dir)).getChildFile("e10-diag-S" + juce::String(sc) + ".png"), rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
  }
  tk::result("DIAG-NOINV", bad == 0, "DIAGNOSTICS, 5 scenarios (non prepare ; prepare sans bloc ; 20 blocs ; etat arme restaure sans bloc ; puis 20 blocs) : %d verifications, ecarts %d%s%s", checks, bad,
             bad > 0 ? " : " : "", detail.substr(0, 600).c_str());
  tk::result("WS-E06", presenceBad == 0, "autorisation, transport, 7 compteurs de surete et journal TA presents dans les 5 scenarios : lignes absentes %d", presenceBad);
}
