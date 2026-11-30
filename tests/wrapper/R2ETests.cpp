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
#include "core/ModMatrix.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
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
        if (t.contains("EFFECTIVE")) p.info = l;
        else if (t.contains("STABLE ID")) p.tech = l;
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
  int cases = 0, badOrd = 0, bad2 = 0, bad7 = 0;
  std::string firstOrd, first2, first7;
  struct Cfg {
    int w, h, zoom;
  };
  const Cfg cfgs[] = {{1440, 900, 100}, {1180, 760, 100}, {960, 640, 100}, {960, 640, 150}};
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
        const auto p = parts();
        ++cases;
        const std::string where = std::to_string(cf.w) + "x" + std::to_string(cf.h) + " zoom " + std::to_string(cf.zoom) + " espace " + std::to_string(space) + " passe " + std::to_string(pass);
        std::string why;
        if (p.title == nullptr || p.info == nullptr || p.tech == nullptr || p.mods == nullptr || p.alias == nullptr || p.add == nullptr) why = "element introuvable";
        else {
          const auto it = p.info->getText(), tt = p.tech->getText();
          const int b = lineIndex(it, "BASE"), e = lineIndex(it, "EFFECTIVE"), rg = lineIndex(it, "RANGE"), un = lineIndex(it, "UNIT"), df = lineIndex(it, "DEFAULT");
          const int au = lineIndex(tt, "automation"), ra = lineIndex(tt, "RATES"), pa = lineIndex(tt, "path"), sid = lineIndex(tt, "STABLE ID");
          const int lastTech = juce::StringArray::fromLines(tt).size() - 1;
          if (!(yOf(p.title).getBottom() <= yOf(p.alias).getY() && yOf(p.alias).getBottom() <= yOf(p.info).getY())) why = "nom, commande, bloc principal";
          else if (!(b == 0 && e == 1 && rg > e && un == rg + 1 && df == un + 1 && df == juce::StringArray::fromLines(it).size() - 1)) why = "lignes BASE, EFFECTIVE, RANGE, UNIT, DEFAULT";
          else if (!(yOf(p.info).getBottom() <= yOf(p.add).getY() + 60 && yOf(p.info).getBottom() <= yOf(p.mods).getY() && yOf(p.add).getBottom() <= yOf(p.mods).getY())) why = "bloc des modulations";
          else if (!(yOf(p.mods).getBottom() <= yOf(p.tech).getY())) why = "bloc technique sous les modulations";
          else if (!(au == 0 && ra > au && pa == ra + 1 && sid == pa + 1 && sid == lastTech)) why = "lignes automation, RATES, path, STABLE ID";
          else {
            for (auto* l : p.labels)
              if (l != p.tech && yOf(l).getY() > yOf(p.tech).getY()) why = "texte sous STABLE ID";
          }
          if (cf.zoom == 100 && !why.empty()) {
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
        if (cf.zoom == 100 && why == "element introuvable") {
          ++badOrd;
          if (firstOrd.empty()) firstOrd = why + " (" + where + ")";
        }
      }
  }
  {
    const bool ok = cases == 36 && badOrd == 0;
    TK_CHECK(ok);
    tk::result("INS-ORD", ok, "Inspector ancre, %d cas (3 fenetres + zoom 150 x 3 espaces x wt.x sans modulation, wt.x avec un lien, out.gain) : ordre nom, commande, BASE, EFFECTIVE, RANGE, UNIT, DEFAULT, "
                              "modulations, automation, RATES, path, STABLE ID en dernier ; ecarts (zoom 100) %d%s%s",
               cases, badOrd, firstOrd.empty() ? "" : " ; premier : ", firstOrd.c_str());
    const bool ok2 = cases == 36 && bad2 == 0;
    TK_CHECK(ok2);
    tk::result("WS-I02", ok2, "fin du rang 4 (ligne DEFAULT) dans la hauteur visible de l'Inspector, %d cas dont 960x640 au zoom 150 : ecarts %d%s%s", cases, bad2, first2.empty() ? "" : " ; premier : ",
               first2.c_str());
    const bool ok7 = cases == 36 && bad7 == 0;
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
      const bool okE = value(it, "EFFECTIVE").startsWith("NO DATA");  // aucun bloc audio publié : jamais de valeur déduite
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
      const auto shown = value(p.info->getText(), "EFFECTIVE");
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

// ================================================================ E-02b : maquettes de l'Inspector en petite fenêtre (INS-PT, constat)
void testR2EInspectorPrototype() {
  EngRig rig;
  if (rig.m == nullptr) {
    tk::result("INS-PT", false, "editeur indisponible");
    return;
  }
  static const char* kForm[] = {"DOCKED 300", "BAND", "NARROW 204"};
  std::string csv = "forme,fenetre,espace,vue_l,vue_h,sound_solo,rang4_visible,actions_dans_les_bornes,actions_tronquees\n";
  int rows = 0;
  auto& in = rig.m->inspector();
  const juce::File out = [] {
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) return juce::File(juce::String::fromUTF8(dir));
    return juce::File();
  }();
  if (out != juce::File()) out.createDirectory();
  for (const auto sz : {juce::Point<int>(960, 640), juce::Point<int>(1180, 760)})
    for (int form = 0; form < 3; ++form)
      for (int space : {1, 2}) {
        rig.m->setInspectorPrototype(form);
        rig.configure(sz.x, sz.y, true);
        rig.m->showSubTab(space, space == 2 ? 4 : 0);
        rig.m->refreshLayout();
        in.show(ParamId::WtX);
        rig.settle();
        auto* view = rig.m->currentView();
        auto* host = view != nullptr ? view->getParentComponent() : nullptr;
        auto* sp = dynamic_cast<SoundProbe*>(view);
        int inside = 0, truncated = 0;
        bool rank4 = false;
        walkE(in, [&](juce::Component& c) {
          if (!c.isShowing()) return;
          const auto r = in.getLocalArea(&c, c.getLocalBounds());
          if (auto* a = dynamic_cast<ActionCell*>(&c)) {
            for (const char* k : {"PIN", "LOCK", "DEFAULT", "ENTER", "LEARN", "+ MOD"})
              if (a->getButtonText().containsIgnoreCase(k)) {
                inside += in.getLocalBounds().contains(r) && !r.isEmpty() ? 1 : 0;
                truncated += a->textFits() ? 0 : 1;
              }
          }
          if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && l->getText().contains("EFFECTIVE")) {
            const int lines = juce::StringArray::fromLines(l->getText()).size();
            rank4 = in.getLocalBounds().contains(r) && r.getHeight() >= lines * 13;
          }
        });
        csv += std::string(kForm[form]) + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + (space == 1 ? "SOUND DESIGN" : "ENGINEERING") + "," + std::to_string(host != nullptr ? host->getWidth() : -1) + "," +
               std::to_string(host != nullptr ? host->getHeight() : -1) + "," + (sp != nullptr ? (sp->soundSolo() ? "un moteur" : "trois colonnes") : "-") + "," + (rank4 ? "oui" : "non") + "," +
               std::to_string(inside) + "," + std::to_string(truncated) + "\n";
        ++rows;
        if (out != juce::File())
          savePng(out.getChildFile("e02b-ins-" + juce::String(form == 0 ? "docked" : form == 1 ? "band" : "narrow") + "-" + juce::String(space == 1 ? "sound" : "eng") + "-" + juce::String(sz.x) + "x" +
                                   juce::String(sz.y) + ".png"),
                  rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
      }
  rig.m->setInspectorPrototype(0);
  if (out != juce::File()) out.getChildFile("e02b-ins-pt.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
  const bool ok = rows == 12 && in.prototypeForm() == 0;
  TK_CHECK(ok);
  tk::result("INS-PT", ok, "[CONSTAT, aucun seuil juge] maquettes de l'Inspector : %d mesures (2 fenetres x 3 formes x SOUND DESIGN, ENGINEERING) ; mode prototype remis a 0 (%d) (e02b-ins-pt.csv)", rows,
             in.prototypeForm());
}

// ================================================================ E-02c : Inspector en PERFORMANCE, ancré contre bande basse (INS-PT-PERF, constat)
void testR2EInspectorPerf() {
  EngRig rig;
  if (rig.m == nullptr) {
    tk::result("INS-PT-PERF", false, "editeur indisponible");
    return;
  }
  static const char* kDisp[] = {"WIDE", "STANDARD", "COMPACT", "CONSTRAINED"};
  std::string csv = "forme,fenetre,vue_l,vue_h,disposition,cote_pad,depasse_largeur_px,depasse_hauteur_px\n";
  int rows = 0;
  const juce::File out = [] {
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0) return juce::File(juce::String::fromUTF8(dir));
    return juce::File();
  }();
  if (out != juce::File()) out.createDirectory();
  for (const auto sz : {juce::Point<int>(960, 640), juce::Point<int>(1080, 700), juce::Point<int>(1180, 760), juce::Point<int>(1280, 800), juce::Point<int>(1440, 900)})
    for (int form : {0, 1}) {
      rig.m->setInspectorPrototype(form);
      rig.configure(sz.x, sz.y, true);
      rig.m->showSpace(0);
      rig.m->refreshLayout();
      rig.m->inspector().show(ParamId::WtX);
      rig.settle();
      auto* view = rig.m->currentView();
      auto* pr = dynamic_cast<PerfProbe*>(view);
      juce::Viewport* outer = nullptr;
      for (auto* a = view != nullptr ? view->getParentComponent() : nullptr; a != nullptr && outer == nullptr; a = a->getParentComponent()) outer = dynamic_cast<juce::Viewport*>(a);
      if (view == nullptr || pr == nullptr || outer == nullptr) continue;
      const auto& L = pr->perfLayout();
      csv += std::string(form == 0 ? "DOCKED 300" : "BAND") + "," + std::to_string(sz.x) + "x" + std::to_string(sz.y) + "," + std::to_string(outer->getWidth()) + "," + std::to_string(outer->getHeight()) + "," +
             kDisp[std::min(3, static_cast<int>(L.disposition))] + "," + std::to_string(L.pad.getWidth()) + "," + std::to_string(std::max(0, view->getWidth() - outer->getMaximumVisibleWidth())) + "," +
             std::to_string(std::max(0, view->getHeight() - outer->getMaximumVisibleHeight())) + "\n";
      ++rows;
      if (out != juce::File() && (sz.x == 960 || sz.x == 1180))
        savePng(out.getChildFile("e02c-perf-" + juce::String(form == 0 ? "docked" : "band") + "-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png"),
                rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f));
    }
  rig.m->setInspectorPrototype(0);
  if (out != juce::File()) out.getChildFile("e02c-ins-pt-perf.csv").replaceWithText(juce::String::fromUTF8(csv.c_str()));
  rig.configure(1440, 900, true);
  rig.m->showSpace(0);
  const bool ok = rows == 10;
  TK_CHECK(ok);
  tk::result("INS-PT-PERF", ok, "[CONSTAT, aucun seuil juge] PERFORMANCE, Inspector ancre contre bande basse : %d mesures (5 fenetres x 2 formes) (e02c-ins-pt-perf.csv)", rows);
}
