// SUBDESTRUCKT — ARCH-UI-04-R2-G — Reactive Signal Flow (subdestruckt_wrapper_tests).
// Protocoles enregistrés avant mesure : docs/ARCH-UI-04-R2/G-REACTIVE-FLOW/README.md.
//  RG-INV  G-01 : état des lieux mesuré de la réactivité (relevé non jugé, état « avant ») : 17 contextes x 3 états
//          (repos, jeu, éditeur masqué) ; zones invalidées et leurs composants, durée d'un rafraîchissement, coût du rendu
//          des zones invalidées, reconstructions des outils réseau éditeur masqué.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

#if defined(__GNUG__) || defined(__clang__)
#include <cxxabi.h>
#include <cstdlib>
#endif

#include "TestKit.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/NeuralViews.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

using Clock = std::chrono::steady_clock;
double msBetween(Clock::time_point a, Clock::time_point b) { return std::chrono::duration<double, std::milli>(b - a).count(); }

struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  sbd::testsupport::TestPeer* peer = nullptr;
  juce::AudioBuffer<float> buf{2, 256};
  Rig() {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host.setBounds(0, 0, 1440, 900);
    m->setBounds(0, 0, 1440, 900);
    host.addAndMakeVisible(*m);
    host.setVisible(true);
    host.addToDesktop(0);
    peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
    m->setInspectorOpen(true);
    m->refreshLayout();
    m->refreshNow();
  }
  ~Rig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  void blocks(int n, bool noteOn) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      if (noteOn && k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      p->processBlock(buf, midi);
    }
  }
};

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

std::string typeName(const juce::Component& c) {
  std::string n = typeid(c).name();
#if defined(__GNUG__) || defined(__clang__)
  int status = 0;
  if (char* d = abi::__cxa_demangle(n.c_str(), nullptr, nullptr, &status)) {
    if (status == 0) n = d;
    std::free(d);
  }
#endif
  for (const char* prefix : {"sbd::ui::(anonymous namespace)::", "sbd::ui::", "sbd::r2::", "(anonymous namespace)::", "juce::"}) {
    const std::string pre(prefix);
    for (size_t at = n.find(pre); at != std::string::npos; at = n.find(pre)) n.erase(at, pre.size());
  }
  return n;
}

// plus petit composant visible dont les bornes (coordonnées de l'éditeur) contiennent la zone ; descente par le dessus
juce::Component* originOf(MainEditor& m, juce::Component& c, juce::Rectangle<int> area) {
  for (int k = c.getNumChildComponents() - 1; k >= 0; --k) {
    auto* ch = c.getChildComponent(k);
    if (!ch->isVisible()) continue;
    if (m.getLocalArea(ch, ch->getLocalBounds()).contains(area)) return originOf(m, *ch, area);
  }
  return &c;
}

juce::String idOf(const juce::Component& c) {
  juce::String id = c.getComponentID();
  if (id.isEmpty()) id = c.getTitle();
  if (id.isEmpty()) id = c.getName();
  return id.substring(0, 32);
}

// type et identifiant ; sans identifiant, sa place dans l'éditeur (x,y largeur x hauteur) pour le retrouver sur capture
std::string originLabel(MainEditor& m, const juce::Component& c) {
  std::string s = typeName(c);
  if (const auto id = idOf(c); id.isNotEmpty()) return s + "#" + id.toStdString();
  const auto b = m.getLocalArea(&c, c.getLocalBounds());
  return s + "[" + std::to_string(b.getX()) + "," + std::to_string(b.getY()) + " " + std::to_string(b.getWidth()) + "x" + std::to_string(b.getHeight()) + "]";
}

// rendu forcé d'une zone (échelle 1), comme le banc GC-01
double renderArea(juce::Component& root, juce::Rectangle<int> area) {
  if (area.isEmpty()) return 0.0;
  const auto t0 = Clock::now();
  juce::Image img(juce::Image::ARGB, area.getWidth(), area.getHeight(), true);
  {
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::translation(static_cast<float>(-area.getX()), static_cast<float>(-area.getY())));
    g.reduceClipRegion(area);
    root.paintEntireComponent(g, true);
  }
  volatile auto px = img.getPixelAt(0, 0).getARGB();
  juce::ignoreUnused(px);
  return msBetween(t0, Clock::now());
}

double median(std::vector<double> v) {
  if (v.empty()) return 0.0;
  std::sort(v.begin(), v.end());
  return v[v.size() / 2];
}

struct Ctx {
  const char* name;
  int space, tab, monitor;  // monitor : mode du moniteur de PERFORMANCE (-1 : sans objet)
};

struct Measure {
  int dirtyTicks = 0, emptyCalls = 0;
  double areaMed = 0.0, areaDirtyMed = 0.0, tickMed = 0.0, renderMed = 0.0;
  int rebuilds = 0;
  std::map<std::string, int> origins;  // composant -> rafraîchissements où il s'est invalidé
};

int toolRebuilds(MainEditor& m) {
  int n = 0;
  walk(m, [&](juce::Component& c) {
    if (auto* t = dynamic_cast<NetworkTool*>(&c)) n += t->rebuilds();
    if (auto* t = dynamic_cast<MatrixToolApi*>(&c)) n += t->rebuilds();
  });
  return n;
}

// 30 rafraîchissements ; blocs : 0 (repos) ou 6 par rafraîchissement (jeu, masqué)
Measure measure(Rig& rig, int blocksPerTick, bool render) {
  Measure out;
  std::vector<double> areas, dirtyAreas, ticks, renders;
  const int r0 = toolRebuilds(*rig.m);
  for (int k = 0; k < 30; ++k) {
    if (blocksPerTick > 0) rig.blocks(blocksPerTick, false);
    rig.peer->dirty.clear();
    rig.peer->calls.clear();
    const auto t0 = Clock::now();
    rig.m->refreshNow();
    ticks.push_back(msBetween(t0, Clock::now()));
    double area = 0.0;
    for (const auto& r : rig.peer->dirty) area += static_cast<double>(r.getWidth()) * r.getHeight();
    areas.push_back(area);
    bool any = false;  // une zone invalidée : un appel de repaint à aire non nulle (les appels vides sont comptés à part)
    for (const auto& r : rig.peer->calls) {
      if (r.isEmpty()) ++out.emptyCalls;
      else any = true;
    }
    if (any) {
      ++out.dirtyTicks;
      dirtyAreas.push_back(area);
    }
    std::map<std::string, int> seen;
    for (const auto& r : rig.peer->calls)
      if (!r.isEmpty()) seen[originLabel(*rig.m, *originOf(*rig.m, *rig.m, r))] = 1;
    for (const auto& [k2, v] : seen) out.origins[k2] += v;
    if (render) {
      double t = 0.0;
      for (const auto& r : rig.peer->dirty) t += renderArea(rig.host, r);
      renders.push_back(t);
    }
  }
  out.areaMed = median(areas);
  out.areaDirtyMed = median(dirtyAreas);
  out.tickMed = median(ticks);
  out.renderMed = median(renders);
  out.rebuilds = toolRebuilds(*rig.m) - r0;
  rig.peer->dirty.clear();
  rig.peer->calls.clear();
  return out;
}

juce::String originsText(const Measure& m) {
  std::vector<std::pair<std::string, int>> v(m.origins.begin(), m.origins.end());
  std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
  juce::StringArray parts;
  for (const auto& [k, n] : v) parts.add(juce::String(k) + ":" + juce::String(n));
  return parts.joinIntoString("|");
}

}  // namespace

void testR2GInventory() {
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool write = outDir != juce::File() && outDir.isDirectory();
  const Ctx ctxs[] = {{"PERF-SCOPE", 0, 0, 0},     {"PERF-SPECTRUM", 0, 0, 1}, {"PERF-XY", 0, 0, 2},    {"PERF-NETWORK", 0, 0, 3},  {"SD-ENGINES", 1, 0, -1},
                      {"SD-PROCESS", 1, 1, -1},    {"SD-MODULATION", 1, 2, -1}, {"ENG-0", 2, 0, -1},     {"ENG-1", 2, 1, -1},       {"ENG-2", 2, 2, -1},
                      {"ENG-3", 2, 3, -1},         {"ENG-4", 2, 4, -1},        {"ENG-5", 2, 5, -1},     {"ENG-6", 2, 6, -1},       {"ENG-7", 2, 7, -1},
                      {"ENG-8", 2, 8, -1},         {"ENG-9", 2, 9, -1}};
  juce::String csv = "contexte;etat;rafraichissements_invalides;aire_mediane_px;aire_mediane_invalide_px;appels_vides;duree_mediane_ms;rendu_median_ms;reconstructions;origines\n";
  int measured = 0, playDirty = 0, restDirty = 0, hiddenDirty = 0, hiddenRebuilds = 0;
  std::vector<double> playTicks, hiddenTicks;
  juce::StringArray missing;
  for (const auto& c : ctxs) {
    Rig rig;
    if (rig.m == nullptr || rig.peer == nullptr) {
      missing.add(c.name);
      continue;
    }
    if (c.tab >= rig.m->numTabs(c.space)) {
      missing.add(c.name);
      continue;
    }
    rig.m->showSpace(c.space);
    rig.m->showSubTab(c.space, c.tab);
    if (c.monitor >= 0)
      walk(*rig.m, [&](juce::Component& x) {
        if (auto* mp = dynamic_cast<MonitorPanel*>(&x)) {
          mp->selector().setIndex(c.monitor);
          if (mp->selector().onChange) mp->selector().onChange(c.monitor);
        }
      });
    rig.m->refreshLayout();
    rig.blocks(40, true);  // note tenue ; télémétrie publiée
    rig.m->refreshNow();
    rig.m->refreshNow();
    rig.peer->recordCalls = true;
    const auto play = measure(rig, 6, true);
    const auto rest = measure(rig, 0, false);
    rig.host.setVisible(false);  // fenêtre réduite : éditeur vivant, non affiché
    const auto hidden = measure(rig, 6, false);
    rig.host.setVisible(true);
    rig.peer->recordCalls = false;
    ++measured;
    playDirty += play.dirtyTicks > 0 ? 1 : 0;
    restDirty += rest.dirtyTicks > 0 ? 1 : 0;
    hiddenDirty += hidden.dirtyTicks > 0 ? 1 : 0;
    hiddenRebuilds += hidden.rebuilds;
    playTicks.push_back(play.tickMed);
    hiddenTicks.push_back(hidden.tickMed);
    const std::pair<const char*, const Measure*> rows[] = {{"jeu", &play}, {"repos", &rest}, {"masque", &hidden}};
    for (const auto& [state, mm] : rows)
      csv << c.name << ";" << state << ";" << mm->dirtyTicks << ";" << juce::String(mm->areaMed, 0) << ";" << juce::String(mm->areaDirtyMed, 0) << ";" << mm->emptyCalls << ";"
          << juce::String(mm->tickMed, 3) << ";" << juce::String(mm->renderMed, 3) << ";"
          << mm->rebuilds << ";" << originsText(*mm) << "\n";
    tk::info("RG-INV %s : jeu %d/30 (aire %.0f px quand invalide, %.2f ms, rendu %.2f ms) ; repos %d/30 (aire %.0f px) ; masque %d/30 (%.2f ms, %d reconstructions)", c.name, play.dirtyTicks,
             play.areaDirtyMed, play.tickMed, play.renderMed, rest.dirtyTicks, rest.areaDirtyMed, hidden.dirtyTicks, hidden.tickMed, hidden.rebuilds);
  }
  if (write) outDir.getChildFile("g01-reactivite.csv").replaceWithText(csv);
  const bool ok = measured == static_cast<int>(std::size(ctxs)) && missing.isEmpty();
  tk::result("RG-INV", ok,
             "releve (etat avant, non juge) : %d / %d contextes x 3 etats ; contextes invalides au jeu %d, au repos %d, editeur masque %d ; duree mediane d'un rafraichissement "
             "jeu %.2f ms, masque %.2f ms ; reconstructions des outils reseau editeur masque %d ; CSV %s%s%s",
             measured, static_cast<int>(std::size(ctxs)), playDirty, restDirty, hiddenDirty, median(playTicks), median(hiddenTicks), hiddenRebuilds, write ? "ecrit" : "non demande",
             missing.isEmpty() ? "" : " ; manquants : ", missing.joinIntoString(", ").toRawUTF8());
}
