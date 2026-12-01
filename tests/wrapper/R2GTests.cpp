// SUBDESTRUCKT — ARCH-UI-04-R2-G — Reactive Signal Flow (subdestruckt_wrapper_tests).
// Protocoles enregistrés avant mesure : docs/ARCH-UI-04-R2/G-REACTIVE-FLOW/README.md.
//  RG-INV  G-01 : état des lieux mesuré de la réactivité (relevé non jugé, état « avant ») : 17 contextes x 3 états
//          (repos, jeu, éditeur masqué) ; zones invalidées et leurs composants, durée d'un rafraîchissement, coût du rendu
//          des zones invalidées, reconstructions des outils réseau éditeur masqué.
//  RG-MOCK G-02 : planches du flux réactif (prototype ui/r2/R2Flow, non branché) : 6 états x 3 largeurs mesurées dans
//          l'éditeur, montages de la page PROCESS ; contrôles du protocole (couches, provenance, textes, états, SRC).
//  RG-COST G-02 (PT-04, TEL-08) : coût du dessin du panneau (monture et flux) en REACTIVE et en OFF, échelles 1 et 2 ;
//          aire des couches qui changent au jeu.
//  RG-PREF, RG-OFF, RG-HIDE, RG-REST  G-03a : préférence REACTIVE / OFF de l'ordinateur et son interrupteur ; mode OFF
//          (groupes 1 et 2 arrêtés, groupe 3 vivant) ; éditeur masqué (TEL-04) ; repeints au repos.
//  RG-FLOW, RG-COST-P  G-03b : SIGNAL FLOW de production (taille, contrôles de RG-MOCK, zones invalidées, structure) ;
//          coût d'un rafraîchissement au jeu (zones invalidées, structure gardée en image).
//  RG-ENG2 G-03c : réserve ENG-2 corrigée (vue NEURAL gardée en image tant que la scène ne change pas) : gain sur le rendu
//          complet d'ENG-2, identité pixel pour pixel, aucun surcoût quand la scène change, image rendue au masquage.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <typeinfo>
#include <vector>

#if defined(__GNUG__) || defined(__clang__)
#include <cxxabi.h>
#include <cstdlib>
#endif

#include "TestKit.h"
#include "core/ModMatrix.h"
#include "core/Parameters.h"
#include "core/Topology.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/FlowPanel.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/NeuralViews.h"
#include "ui/TelemetryWatch.h"
#include "ui/Views.h"
#include "ui/r2/R2Flow.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Network.h"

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
             "releve non juge (G-01 : etat avant ; depuis G-03a : etat apres) : %d / %d contextes x 3 etats ; contextes invalides au jeu %d, au repos %d, editeur masque %d ; duree mediane d'un rafraichissement "
             "jeu %.2f ms, masque %.2f ms ; reconstructions des outils reseau editeur masque %d ; CSV %s%s%s",
             measured, static_cast<int>(std::size(ctxs)), playDirty, restDirty, hiddenDirty, median(playTicks), median(hiddenTicks), hiddenRebuilds, write ? "ecrit" : "non demande",
             missing.isEmpty() ? "" : " ; manquants : ", missing.joinIntoString(", ").toRawUTF8());
}

// ============================================================================ G-02 : maquettes du flux réactif (RG-MOCK) et
// PT-04, coût de la réactivité (RG-COST). Protocole : README de R2-G, section G-02 (enregistré avant mesure).
namespace {

namespace fl = sbd::r2::flow;
namespace tk2 = sbd::ui::tok;
using sbd::r2::HudNature;

constexpr int kFlowPanelH = 124;  // hauteur proposée du panneau (au lieu de 64)

struct HeadG : juce::AudioPlayHead {
  bool playing = true;
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo p;
    p.setIsPlaying(playing);
    p.setBpm(120.0);
    p.setTimeInSeconds(0.0);
    p.setPpqPosition(0.0);
    return p;
  }
};

void setParamG(SubdestrucktProcessor& p, int i, float v) {
  if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[i])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
}
float normG(const SubdestrucktProcessor& p, int i, float v) {
  if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[i])) return juce::jlimit(0.0f, 1.0f, hp->convertTo0to1(v));
  return 0.0f;
}
int fltParam(int loc, FltOff o) { return idx(ParamId::FltWtType) + loc * static_cast<int>(FltOff::Count) + static_cast<int>(o); }
int dstParam(int loc, int slot, DstOff o) { return idx(ParamId::DstWt1Type) + (2 * loc + slot) * static_cast<int>(DstOff::Count) + static_cast<int>(o); }

// patch des planches : chaînes variées (filtre Pre et Post, étages Off), Cross Audio Ring, balance, limiteur, LFO 1 sur la
// coupure du filtre WT et sur WT X, une route CROSS
void applyPatchG(SubdestrucktProcessor& p) {
  setParamG(p, fltParam(0, FltOff::Type), 1.0f);         // WT : F1 Multimode (Pre)
  setParamG(p, dstParam(0, 0, DstOff::Type), 1.0f);      // WT DST1 : N1
  setParamG(p, dstParam(1, 0, DstOff::Type), 2.0f);      // FM DST1 : D1
  setParamG(p, fltParam(2, FltOff::Type), 3.0f);         // GLOBAL : F3 Nonlinear, Post
  setParamG(p, fltParam(2, FltOff::Pos), 1.0f);
  setParamG(p, dstParam(2, 0, DstOff::Type), 4.0f);      // GLOBAL DST1 : S1
  setParamG(p, idx(ParamId::CrossAudioMode), 2.0f);      // Ring
  setParamG(p, idx(ParamId::CrossAudioAmount), 0.4f);
  setParamG(p, idx(ParamId::PerfBalance), 0.4f);
  setParamG(p, idx(ParamId::OutLimiter), 1.0f);
  setParamG(p, idx(ParamId::Lfo1Rate), 0.7f);
  ModRoute a;
  a.source = ModSource::Lfo1;
  a.dest = ParamId::FltWtCutoff;
  a.depth = 0.5f;
  p.modAdd(a);
  ModRoute x;
  x.source = ModSource::Lfo1;
  x.dest = ParamId::WtX;
  x.depth = 0.3f;
  p.modAdd(x);
  for (int s = 0; s < kMaxRoutes; ++s) {  // première route CROSS (ajoutée si absente : aucun refus de transaction affiché)
    const auto& i = routeSlotInfo(s);
    if (i.kind != RouteKind::CrossForward) continue;
    bool present = false;
    for (const auto& r : p.currentRoutes()) present = present || (r.src == i.src && r.dst == i.dst);
    if (!present) p.applyTopology({RouteTable::Op::add(i.src, i.dst)});
    setParamG(p, idx(i.depthParam), 0.5f * paramSpec(i.depthParam).maxValue);
    break;
  }
}

// lecteur du modèle et de la télémétrie publiée (aucune écriture) ; une lecture par rafraîchissement
struct MockReader {
  TelemetryWatch watch;
  std::uint32_t lim = 0, elp = 0, clip = 0;
  bool primed = false;
  void poll(SubdestrucktProcessor& p) { watch.poll(p.telemetry()); }
  fl::Data read(SubdestrucktProcessor& p);
};

const char* const kTransportNames[] = {"never observed", "STOPPED", "PLAYING"};

juce::String transportText(const Telemetry& t) {
  return juce::String::fromUTF8(kTransportNames[juce::jlimit(0, 2, t.transportState.load())]) +
         (t.offline.load() ? "  " + nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps réel (transport)")) : juce::String());
}
juce::String executionText(const Telemetry& t) {  // mêmes libellés qu'AUTONOMOUS STATES (PerformanceView)
  return t.autonomyAuthorized.load() ? nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autorisée"))
                                     : (t.autonomyLatched.load() ? nomenclatureText("state.revoked", nomen::kState, juce::String::fromUTF8("révoquée (Panic)"))
                                                                 : nomenclatureText("state.suspended", nomen::kState, "suspendue"));
}

fl::Data MockReader::read(SubdestrucktProcessor& p) {
  fl::Data d;
  auto& t = p.telemetry();
  const auto pv = p.parameters().values();
  const bool pub = watch.published();
  // valeur utilisée par le moteur : Effective si la destination est publiée modulée, sinon valeur de base
  const auto engineValue = [&](int i) {
    return pub && t.modulated[static_cast<size_t>(i)].load() != 0 ? t.effective[static_cast<size_t>(i)].load() : pv.v[static_cast<size_t>(i)];
  };
  const auto stage = [&](int typeId, const char* slot, int principalOff, int count) {
    fl::Stage s;
    s.slot = slot;
    const int ty = static_cast<int>(engineValue(typeId) + 0.5f);
    s.off = ty == 0;
    s.type = s.off ? juce::String("OFF") : juce::String(choiceLabel(static_cast<ParamId>(typeId), ty)).upToFirstOccurrenceOf(" ", false, false);
    if (pub) {  // Effective montrée : premier paramètre de l'étage publié modulé, principal d'abord
      std::vector<int> cand{typeId + principalOff};
      for (int k = 0; k < count; ++k)
        if (k != principalOff) cand.push_back(typeId + k);
      for (const int i : cand)
        if (t.modulated[static_cast<size_t>(i)].load() != 0) {
          s.effParam = i;
          s.eff = normG(p, i, t.effective[static_cast<size_t>(i)].load());
          break;
        }
    }
    return s;
  };
  for (int loc = 0; loc < 3; ++loc) {
    const bool post = engineValue(fltParam(loc, FltOff::Pos)) >= 0.5f;  // Chain.cpp : filtre avant (Pre) ou après (Post)
    const auto f = stage(fltParam(loc, FltOff::Type), "FLT", static_cast<int>(FltOff::Cutoff), static_cast<int>(FltOff::Count));
    const auto d1 = stage(dstParam(loc, 0, DstOff::Type), "DST1", static_cast<int>(DstOff::Mix), static_cast<int>(DstOff::Count));
    const auto d2 = stage(dstParam(loc, 1, DstOff::Type), "DST2", static_cast<int>(DstOff::Mix), static_cast<int>(DstOff::Count));
    auto& st = loc == 0 ? d.wt : loc == 1 ? d.fm : d.gl;
    st = post ? std::array<fl::Stage, 3>{d1, d2, f} : std::array<fl::Stage, 3>{f, d1, d2};
  }
  d.crossMode = pv.choice(ParamId::CrossAudioMode);
  d.amWtToFm = pv.choice(ParamId::CrossAmDir) == 0;
  d.crossAmount = pv[ParamId::CrossAudioAmount];
  d.balance = pv[ParamId::PerfBalance];
  d.outGainDb = pv[ParamId::OutGain];
  d.limiter = pv.flag(ParamId::OutLimiter);
  std::vector<int> fmSlots, crossSlots;
  for (const auto& r : p.currentRoutes()) {
    const int s = routeSlot(r.src, r.dst);
    if (s >= 0) (routeSlotInfo(s).kind == RouteKind::Internal ? fmSlots : crossSlots).push_back(s);
  }
  d.fmRoutes = !fmSlots.empty();
  d.crossRoutes = !crossSlots.empty();
  d.published = pub;
  d.live = watch.live();
  d.unavailable = availReason(watch.state());
  if (pub) {
    d.note = t.currentNote.load();
    d.gate = t.gate.load();
    d.env = juce::jlimit(0.0f, 1.0f, t.envelope.load());
    d.wtPos = {normG(p, idx(ParamId::WtX), t.wtX.load()), normG(p, idx(ParamId::WtY), t.wtY.load()), normG(p, idx(ParamId::WtZ), t.wtZ.load())};
    for (const int s : fmSlots) d.fmDepth = std::max(d.fmDepth, std::fabs(t.effectiveDepth[static_cast<size_t>(s)].load()) / 8.0f);
    for (const int s : crossSlots) {
      const auto& spec = paramSpec(routeSlotInfo(s).depthParam);
      const float range = std::max(std::fabs(spec.minValue), std::fabs(spec.maxValue));
      d.crossDepth = std::max(d.crossDepth, std::fabs(t.effectiveDepth[static_cast<size_t>(s)].load()) / std::max(1e-6f, range));
    }
    d.fmDepth = juce::jlimit(0.0f, 1.0f, d.fmDepth);
    d.crossDepth = juce::jlimit(0.0f, 1.0f, d.crossDepth);
    if (t.transitionPhase.load() != 0)
      for (int s = 0; s < kMaxRoutes; ++s) {
        const float g = t.edgeGain[static_cast<size_t>(s)].load();
        if (g > 0.0f && g < 0.999f) (routeSlotInfo(s).kind == RouteKind::Internal ? d.fmFade : d.crossFade) = true;
      }
    const auto effN = [&](ParamId id) -> std::optional<float> {
      const int i = idx(id);
      if (t.modulated[static_cast<size_t>(i)].load() == 0) return std::nullopt;
      return normG(p, i, t.effective[static_cast<size_t>(i)].load());
    };
    d.balanceEff = effN(ParamId::PerfBalance);
    d.crossAmountEff = effN(ParamId::CrossAudioAmount);
    d.outGainEff = effN(ParamId::OutGain);
  }
  const float pk = std::max(t.peakL.load(), t.peakR.load());
  if (d.live) {
    d.peakDb = pk > 1e-6f ? juce::Decibels::gainToDecibels(pk) : -120.0f;
    const auto L = t.limiterHits.load(), E = t.elpHits.load(), C = t.outputClampHits.load();
    if (primed) {
      d.limHit = L != lim;
      d.elpHit = E != elp;
      d.clipHit = C != clip;
    }
    lim = L;
    elp = E;
    clip = C;
    primed = true;
  }
  d.transportKey = nomenclatureText("perf.auth.transport", nomen::kOut, "Transport");
  d.executionKey = nomenclatureText("perf.auth.exec", nomen::kOut, juce::String::fromUTF8("Exécution"));
  d.outputKey = "Output";
  d.transport = transportText(t);
  d.authorized = t.autonomyAuthorized.load();
  d.execution = executionText(t);
  d.output = !d.live ? juce::String(kTelNoData) : (pk > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE"));
  return d;
}

std::vector<HudNature> naturesOf(fl::Mode m) {
  if (m == fl::Mode::Reactive) return {HudNature::Base, HudNature::Eff, HudNature::Meas, HudNature::State};
  return {HudNature::Base, HudNature::State};
}

// panneau complet (monture réelle OpticalDisplay et flux) à l'origine du contexte
void paintPanelG(juce::Graphics& g, OpticalDisplay& od, const fl::Scene& sc) {
  od.paintEntireComponent(g, false);
  fl::paintFlow(g, sc);
}

struct BoardRow {
  juce::String caption;
  int width = 0;
  fl::Mode mode = fl::Mode::Reactive;
  fl::Data data;
};

juce::Image boardImage(const juce::String& heading, const std::vector<BoardRow>& rows, const juce::String& title, const juce::String& tap) {
  const float sc = 2.0f;
  int W = 0;
  for (const auto& r : rows) W = std::max(W, r.width);
  W += 24;
  const int H = 32 + static_cast<int>(rows.size()) * (20 + kFlowPanelH + 12);
  juce::Image img(juce::Image::ARGB, juce::roundToInt(static_cast<float>(W) * sc), juce::roundToInt(static_cast<float>(H) * sc), true);
  juce::Graphics g(img);
  g.addTransform(juce::AffineTransform::scale(sc));
  g.fillAll(tk2::chassis);
  g.setFont(sbd::r2::labelFont(13.0f, true));
  g.setColour(tk2::text);
  g.drawText(heading, 12, 7, W - 24, 18, juce::Justification::centredLeft, false);
  int y = 32;
  for (const auto& r : rows) {
    g.setFont(sbd::r2::labelFont(12.0f));
    g.setColour(tk2::textDim);
    g.drawText(r.caption, 12, y, W - 24, 16, juce::Justification::centredLeft, false);
    y += 20;
    OpticalDisplay od(title, tap);
    od.setHud(sbd::r2::Domain::Neutral, naturesOf(r.mode));
    od.setBounds(0, 0, r.width, kFlowPanelH);
    const auto scene = fl::flowScene(od.content().toFloat(), r.data, r.mode);
    juce::Graphics::ScopedSaveState ss(g);
    g.addTransform(juce::AffineTransform::translation(12.0f, static_cast<float>(y)));
    paintPanelG(g, od, scene);
    y += kFlowPanelH + 12;
  }
  return img;
}

// contrôles RG-MOCK d'une scène
struct MockCheck {
  int items = 0, activity = 0, texts = 0, overlaps = 0, overflows = 0, small = 0, badSources = 0, badRings = 0, rings = 0;
  bool src = false, noData = false, wtBars = false, peakText = false, cutoffRing = false;
  int stateValues = 0;
  bool statesOk = false;
  std::string issue;
  void note(const std::string& s) {
    if (issue.empty()) issue = s;
  }
};

MockCheck checkScene(const fl::Scene& sc, const fl::Data& d, SubdestrucktProcessor& p) {
  static const std::set<std::string> allowed{"T-03 gate", "T-03 currentNote", "T-06 envelope", "T-12 wtX wtY wtZ", "T-13 effectiveDepth FM",
                                             "T-13 effectiveDepth CROSS", "T-15 edgeGain", "T-11 effective", "T-17 peak", "T-20 limiterHits",
                                             "T-20 elpHits", "T-20 outputClampHits"};
  MockCheck c;
  c.items = static_cast<int>(sc.items.size());
  std::vector<const fl::Item*> textual, marks;
  std::vector<const fl::Item*> values;
  for (const auto& it : sc.items) {
    const bool isText = it.kind == fl::Item::Kind::Text || it.kind == fl::Item::Kind::Chip;
    if (isText) {
      textual.push_back(&it);
      ++c.texts;
      if (it.size < 12.0f) {
        ++c.small;
        c.note("texte sous 12 px : " + it.text.toStdString());
      }
      if (!it.clip.expanded(0.5f).contains(it.box) || !sc.area.expanded(0.5f).contains(it.box)) {
        ++c.overflows;
        c.note("debordement : " + it.text.toStdString());
      }
    }
    if (it.kind == fl::Item::Kind::Bar || it.kind == fl::Item::Kind::Bars3 || it.kind == fl::Item::Kind::Ring || it.kind == fl::Item::Kind::Led)
      marks.push_back(&it);
    if (it.layer == fl::Layer::Activity) {
      ++c.activity;
      if (allowed.count(it.source) == 0) {
        ++c.badSources;
        c.note(std::string("source hors liste : ") + it.source);
      }
    }
    if (it.kind == fl::Item::Kind::Ring) {
      ++c.rings;
      const bool mod = it.param >= 0 && it.param < kNumParams && p.telemetry().modulated[static_cast<size_t>(it.param)].load() != 0;
      if (!mod) {
        ++c.badRings;
        c.note("anneau sans destination publiee modulee");
      }
      if (it.param == idx(ParamId::FltWtCutoff)) c.cutoffRing = true;
    }
    if (it.kind == fl::Item::Kind::Bars3) c.wtBars = true;
    if (it.kind == fl::Item::Kind::Text && std::string(it.source) == "T-17 peak" && it.layer == fl::Layer::Activity) c.peakText = true;
    if (it.layer == fl::Layer::Source && std::string(it.source) == "source") c.src = true;
    if (it.layer == fl::Layer::Source && it.text == kTelNoData) c.noData = true;
    if (it.layer == fl::Layer::States && it.bold) values.push_back(&it);
  }
  const auto area = [](juce::Rectangle<float> a, juce::Rectangle<float> b) {
    const auto i = a.getIntersection(b);
    return i.getWidth() * i.getHeight();
  };
  for (size_t i = 0; i < textual.size(); ++i) {
    for (size_t j = i + 1; j < textual.size(); ++j)
      if (area(textual[i]->box, textual[j]->box) > 0.25f) {
        ++c.overlaps;
        c.note("chevauchement : " + textual[i]->text.toStdString() + " / " + textual[j]->text.toStdString());
      }
    for (const auto* m : marks)
      if (area(textual[i]->box, m->box) > 0.25f) {
        ++c.overlaps;
        c.note("texte sous un indicateur : " + textual[i]->text.toStdString());
      }
  }
  // TEL-05 : trois valeurs d'état distinctes, chacune conforme à sa seule source
  c.stateValues = static_cast<int>(values.size());
  if (values.size() == 3) {
    auto& t = p.telemetry();
    const float pk = std::max(t.peakL.load(), t.peakR.load());
    const juce::String out = !d.live ? juce::String(kTelNoData) : (pk > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE"));
    c.statesOk = std::string(values[0]->source) == "T-05 transportState" && values[0]->text == transportText(t) &&
                 std::string(values[1]->source) == "T-05 autonomyAuthorized" && values[1]->text == executionText(t) &&
                 std::string(values[2]->source) == "T-17 peak" && values[2]->text == out;
    if (!c.statesOk) c.note("etats : " + values[0]->text.toStdString() + " | " + values[1]->text.toStdString() + " | " + values[2]->text.toStdString());
  } else {
    c.note("etats : " + std::to_string(values.size()) + " valeurs");
  }
  return c;
}

juce::MemoryBlock stateBlob(SubdestrucktProcessor& p) {
  juce::MemoryBlock b;
  p.getStateInformation(b);
  return b;
}

struct Sc {
  const char* key = "";
  const char* caption = "";
  fl::Mode mode = fl::Mode::Reactive;
  HeadG head;
  std::unique_ptr<SubdestrucktProcessor> own;
  SubdestrucktProcessor* p = nullptr;
  MockReader rd;
  fl::Data d;
  juce::MemoryBlock before;
};

void runBlocks(SubdestrucktProcessor& p, int n, int noteOnAt, int noteOffAt) {
  juce::AudioBuffer<float> buf(2, 256);
  for (int k = 0; k < n; ++k) {
    buf.clear();
    juce::MidiBuffer midi;
    if (k == noteOnAt) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
    if (k == noteOffAt) midi.addEvent(juce::MidiMessage::noteOff(1, 48), 0);
    p.processBlock(buf, midi);
  }
}

// deux lectures séparées de `blocks` blocs (la première amorce les compteurs T-20) ; la seconde donne les données
void readAfter(Sc& s, int blocks) {
  s.rd.poll(*s.p);
  s.rd.read(*s.p);
  runBlocks(*s.p, blocks, -1, -1);
  s.rd.poll(*s.p);
  s.d = s.rd.read(*s.p);
}

std::unique_ptr<Sc> makeSc(const char* key, const char* caption) {
  auto s = std::make_unique<Sc>();
  s->key = key;
  s->caption = caption;
  s->own = std::make_unique<SubdestrucktProcessor>();
  s->p = s->own.get();
  s->p->prepareToPlay(48000.0, 256);
  applyPatchG(*s->p);
  s->rd.poll(*s->p);  // première lecture : éditeur ouvert, aucun bloc encore traité
  return s;
}

OpticalDisplay* findFlowPanel(juce::Component& root, const juce::String& title) {
  OpticalDisplay* found = nullptr;
  walk(root, [&](juce::Component& c) {
    if (auto* od = dynamic_cast<OpticalDisplay*>(&c); od != nullptr && found == nullptr && od->isShowing() && od->title() == title) found = od;
  });
  return found;
}

// montage de la page PROCESS : panneau porté à 124 px, colonnes décalées d'autant (leur disposition interne réagit), flux
// de la maquette peint à la place du texte (maquette déclarée comme telle)
juce::Image montageImage(Rig& rig, OpticalDisplay& fd, const fl::Data& d, const juce::String& title, const juce::String& tap) {
  const int grow = kFlowPanelH - fd.getHeight();
  fd.setBounds(fd.getBounds().withHeight(kFlowPanelH));
  if (auto* pr = dynamic_cast<SoundProbe*>(rig.m->currentView()))
    for (int k = 0; k < 3; ++k)
      if (auto* col = pr->soundColumn(k)) col->setBounds(col->getBounds().withTrimmedTop(grow));
  const float sc = 2.0f;
  const int W = rig.host.getWidth(), H = rig.host.getHeight();
  juce::Image img(juce::Image::ARGB, juce::roundToInt(static_cast<float>(W) * sc), juce::roundToInt(static_cast<float>(H) * sc), true);
  juce::Graphics g(img);
  g.addTransform(juce::AffineTransform::scale(sc));
  rig.host.paintEntireComponent(g, true);
  const auto hb = rig.host.getLocalArea(&fd, fd.getLocalBounds());
  OpticalDisplay od(title, tap);
  od.setHud(sbd::r2::Domain::Neutral, naturesOf(fl::Mode::Reactive));
  od.setBounds(0, 0, hb.getWidth(), hb.getHeight());
  const auto scene = fl::flowScene(od.content().toFloat(), d, fl::Mode::Reactive);
  juce::Graphics::ScopedSaveState ss(g);
  g.addTransform(juce::AffineTransform::translation(static_cast<float>(hb.getX()), static_cast<float>(hb.getY())));
  paintPanelG(g, od, scene);
  return img;
}

void savePngG(const juce::File& f, const juce::Image& img) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

struct Cost {
  double buildMed = 0.0, buildMax = 0.0, drawMed = 0.0, drawMax = 0.0;
  int n = 0;
};

Cost measureCost(OpticalDisplay& od, const fl::Data& d, fl::Mode mode, float scale) {
  Cost c;
  const auto area = od.content().toFloat();
  const int W = juce::roundToInt(static_cast<float>(od.getWidth()) * scale), H = juce::roundToInt(static_cast<float>(od.getHeight()) * scale);
  juce::Image img(juce::Image::ARGB, W, H, true);
  std::vector<double> build, draw;
  for (int i = 0; i < 33; ++i) {
    img.clear(img.getBounds());
    const auto t0 = Clock::now();
    const auto scene = fl::flowScene(area, d, mode);
    const auto t1 = Clock::now();
    {
      juce::Graphics g(img);
      g.addTransform(juce::AffineTransform::scale(scale));
      paintPanelG(g, od, scene);
    }
    volatile auto px = img.getPixelAt(W / 2, H / 2).getARGB();
    juce::ignoreUnused(px);
    const auto t2 = Clock::now();
    if (i < 3) continue;  // 3 dessins de chauffe
    build.push_back(msBetween(t0, t1));
    draw.push_back(msBetween(t1, t2));
  }
  c.n = static_cast<int>(draw.size());
  c.buildMed = median(build);
  c.drawMed = median(draw);
  c.buildMax = *std::max_element(build.begin(), build.end());
  c.drawMax = *std::max_element(draw.begin(), draw.end());
  return c;
}

double zonesArea(const fl::Scene& sc) {
  juce::RectangleList<int> rl;
  for (const auto& z : fl::changingZones(sc)) rl.add(z.getSmallestIntegerContainer().getIntersection(sc.area.getSmallestIntegerContainer().expanded(6)));
  double a = 0.0;
  for (const auto& r : rl) a += static_cast<double>(r.getWidth()) * r.getHeight();
  return a;
}

}  // namespace

void testR2GMock() {
  const auto outDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool write = outDir != juce::File() && outDir.isDirectory();
  const juce::String title = nomenclatureText("sound.flow", nomen::kTitle, "FLUX DU SIGNAL");
  const juce::String tap = juce::String::fromUTF8("actual engine order");
  juce::StringArray problems;

  // ---- largeurs du panneau mesurées dans l'éditeur, montages de la page PROCESS (même patch, note tenue, transport en lecture)
  struct Size {
    const char* name;
    int w, h;
    bool insp;
    int panel = 0;
  };
  std::array<Size, 3> sizes{Size{"1440 x 900, Inspector ouvert", 1440, 900, true}, Size{"1440 x 900, Inspector ferme", 1440, 900, false},
                            Size{"960 x 640", 960, 640, false}};
  fl::Data montageData;
  int montages = 0;
  {
    Rig rig;
    if (rig.m == nullptr) {
      tk::result("RG-MOCK", false, "editeur indisponible");
      tk::result("RG-COST", false, "editeur indisponible");
      return;
    }
    applyPatchG(*rig.p);
    HeadG head;
    rig.p->setPlayHead(&head);
    MockReader rd;
    rd.poll(*rig.p);
    rig.blocks(40, true);
    rig.m->showSpace(1);
    rig.m->showSubTab(1, 1);
    for (auto& sz : sizes) {
      rig.host.setSize(sz.w, sz.h);
      rig.m->setSize(sz.w, sz.h);
      rig.m->setInspectorOpen(sz.insp);
      rig.m->refreshLayout();
      rig.m->refreshNow();
      rig.m->refreshNow();
      auto* fd = findFlowPanel(*rig.m, title);
      if (fd == nullptr) {
        problems.add(juce::String("panneau introuvable (") + sz.name + ")");
        continue;
      }
      sz.panel = fd->getWidth();
      tk::info("RG-MOCK largeur du panneau SIGNAL FLOW, %s : %d px (hauteur actuelle %d px, contenu %d px)", sz.name, fd->getWidth(), fd->getHeight(), fd->content().getWidth());
      if (sz.w == 1440 && !sz.insp) continue;  // montages : 1440 avec Inspector (référence) et 960 x 640
      rd.poll(*rig.p);
      rd.read(*rig.p);
      rig.blocks(6, false);
      rd.poll(*rig.p);
      montageData = rd.read(*rig.p);
      rig.m->refreshNow();  // la barre et la page lisent le même instant que le flux
      const auto img = montageImage(rig, *fd, montageData, title, tap);
      ++montages;
      if (write) savePngG(outDir.getChildFile(sz.w == 1440 ? "g02-montage-1440.png" : "g02-montage-960.png"), img);
      rig.m->refreshLayout();  // disposition de production rétablie
    }
    rig.p->setPlayHead(nullptr);
  }

  // ---- six états (planches), chacun sur son propre processeur au même patch
  std::vector<std::unique_ptr<Sc>> scs;
  {
    auto s = makeSc("1-nodata", "(1) editeur ouvert, aucun bloc audio traite : NO DATA");
    s->d = s->rd.read(*s->p);
    scs.push_back(std::move(s));
  }
  Sc* reactive = nullptr;
  {
    auto s = makeSc("2-reactive", "(2) REACTIVE : note tenue, LFO 1 sur FLT WT Cutoff et WT X, route CROSS, transport en lecture");
    s->p->setPlayHead(&s->head);
    runBlocks(*s->p, 40, 0, -1);
    readAfter(*s, 6);
    reactive = s.get();
    scs.push_back(std::move(s));
  }
  {
    auto s = std::make_unique<Sc>();
    s->key = "3-off";
    s->caption = "(3) meme instant en OFF";
    s->mode = fl::Mode::Off;
    s->p = reactive->p;
    s->d = reactive->d;
    scs.push_back(std::move(s));
  }
  {
    juce::MemoryBlock armed;
    {
      SubdestrucktProcessor a;
      a.prepareToPlay(48000.0, 256);
      applyPatchG(a);
      setParamG(a, idx(ParamId::FltWtArm), 1.0f);
      a.getStateInformation(armed);
    }
    auto s = makeSc("4-suspended", "(4) execution suspendue : etat restaure avec un armement (FLT WT), note tenue, transport en lecture");
    s->p->setStateInformation(armed.getData(), static_cast<int>(armed.getSize()));
    s->p->setPlayHead(&s->head);
    runBlocks(*s->p, 40, 0, -1);
    readAfter(*s, 6);
    scs.push_back(std::move(s));
  }
  {
    auto s = makeSc("5-stopped", "(5) transport arrete, traine apres relachement de la note (STOPPED, SIGNAL)");
    s->head.playing = false;
    s->p->setPlayHead(&s->head);
    runBlocks(*s->p, 34, 0, 30);
    readAfter(*s, 3);
    scs.push_back(std::move(s));
  }
  {
    auto s = makeSc("6-silence", "(6) transport en lecture, aucune note (SILENCE)");
    s->p->setPlayHead(&s->head);
    runBlocks(*s->p, 40, -1, -1);
    readAfter(*s, 6);
    scs.push_back(std::move(s));
  }
  for (auto& s : scs) s->before = stateBlob(*s->p);

  // ---- planches et contrôles RG-MOCK
  juce::String csv = "etat;largeur_px;elements;activite;textes;chevauchements;debordements;sous_12px;sources_hors_liste;anneaux;anneaux_non_publies;src;etats;verdict;premier_ecart\n";
  int boards = 0, boardsOk = 0;
  for (auto& s : scs) {
    std::vector<BoardRow> rows;
    for (const auto& sz : sizes) {
      if (sz.panel <= 0) continue;
      OpticalDisplay od(title, tap);
      od.setBounds(0, 0, sz.panel, kFlowPanelH);
      const auto scene = fl::flowScene(od.content().toFloat(), s->d, s->mode);
      const auto c = checkScene(scene, s->d, *s->p);
      const std::string k = s->key;
      bool specific = true;
      std::string why;
      if (k == "1-nodata") {
        specific = c.activity == 0 && c.noData && s->d.output == kTelNoData && !s->d.published;
        why = "NO DATA : activite " + std::to_string(c.activity) + ", mention " + std::to_string(c.noData);
      } else if (k == "2-reactive") {
        specific = c.activity > 0 && c.cutoffRing && c.wtBars && c.peakText && s->d.live;
        why = "REACTIVE : activite " + std::to_string(c.activity) + ", anneau Cutoff " + std::to_string(c.cutoffRing) + ", barres WT " + std::to_string(c.wtBars) +
              ", crete " + std::to_string(c.peakText);
      } else if (k == "3-off") {
        specific = c.activity == 0 && c.stateValues == 3;
        why = "OFF : activite " + std::to_string(c.activity);
      } else if (k == "4-suspended") {
        specific = !s->d.authorized && !s->p->telemetry().autonomyLatched.load();
        why = "SUSPENDED : execution " + s->d.execution.toStdString();
      } else if (k == "5-stopped") {
        specific = s->p->telemetry().transportState.load() == 1 && s->d.output == "SIGNAL";
        why = "STOPPED : transport " + s->d.transport.toStdString() + ", sortie " + s->d.output.toStdString();
      } else if (k == "6-silence") {
        specific = s->d.output == "SILENCE";
        why = "SILENCE : sortie " + s->d.output.toStdString();
      }
      const bool ok = c.items > 0 && c.overlaps == 0 && c.overflows == 0 && c.small == 0 && c.badSources == 0 && c.badRings == 0 && c.src && c.statesOk && specific;
      ++boards;
      boardsOk += ok ? 1 : 0;
      if (!ok) problems.add(juce::String(s->key) + " @" + juce::String(sz.panel) + " : " + (specific ? juce::String(c.issue) : juce::String(why)));
      csv << s->key << ";" << sz.panel << ";" << c.items << ";" << c.activity << ";" << c.texts << ";" << c.overlaps << ";" << c.overflows << ";" << c.small << ";"
          << c.badSources << ";" << c.rings << ";" << c.badRings << ";" << (c.src ? 1 : 0) << ";" << (c.statesOk ? 1 : 0) << ";" << (ok ? "PASS" : "FAIL") << ";"
          << juce::String(c.issue.empty() && !specific ? why : c.issue).replaceCharacter(';', ',') << "\n";
      tk::info("RG-MOCK %s @%d px : %s ; elements %d, activite %d, textes %d, anneaux %d ; %s%s", s->key, sz.panel, ok ? "conforme" : "ECART", c.items, c.activity, c.texts, c.rings,
               why.c_str(), c.issue.empty() ? "" : (" ; " + c.issue).c_str());
      rows.push_back({juce::String(sz.name) + " : panneau " + juce::String(sz.panel) + " x " + juce::String(kFlowPanelH) + " px", sz.panel, s->mode, s->d});
    }
    if (write && !rows.empty())
      savePngG(outDir.getChildFile(juce::String("g02-flow-") + s->key + ".png"),
               boardImage(juce::String("G-02 SIGNAL FLOW (maquette, prototype non branche) - ") + s->caption, rows, title, tap));
  }
  // aucune écriture dans le processeur (lecture, scènes et dessins)
  int unchanged = 0;
  for (auto& s : scs) unchanged += stateBlob(*s->p) == s->before ? 1 : 0;
  if (unchanged != static_cast<int>(scs.size())) problems.add("etat du processeur modifie par la lecture ou le dessin");
  if (write) outDir.getChildFile("g02-rg-mock.csv").replaceWithText(csv);
  const bool sizesOk = std::all_of(sizes.begin(), sizes.end(), [](const Size& z) { return z.panel > 0; });
  const bool mockOk = sizesOk && boards == 18 && boardsOk == boards && unchanged == static_cast<int>(scs.size()) && montages == 2;
  tk::result("RG-MOCK", mockOk,
             "%d / %d planches conformes (6 etats x 3 largeurs : %d, %d, %d px) ; montages PROCESS %d / 2 ; etat du processeur inchange %d / %d ; fichiers %s%s%s",
             boardsOk, boards, sizes[0].panel, sizes[1].panel, sizes[2].panel, montages, unchanged, static_cast<int>(scs.size()), write ? "ecrits" : "non demandes",
             problems.isEmpty() ? "" : " ; ecarts : ", problems.joinIntoString(" | ").substring(0, 600).toRawUTF8());

  // ---- PT-04 (TEL-08) : coût du dessin du panneau, REACTIVE et OFF, échelles 1 et 2 ; aire des couches qui changent au jeu
  juce::String cost = "largeur_px;echelle;mode;construction_mediane_ms;construction_max_ms;dessin_median_ms;dessin_max_ms;n;aire_changeante_px;aire_panneau_px\n";
  int cases = 0;
  for (const auto& sz : sizes) {
    if (sz.panel <= 0) continue;
    for (const float scale : {1.0f, 2.0f})
      for (const fl::Mode mode : {fl::Mode::Reactive, fl::Mode::Off}) {
        OpticalDisplay od(title, tap);
        od.setHud(sbd::r2::Domain::Neutral, naturesOf(mode));
        od.setBounds(0, 0, sz.panel, kFlowPanelH);
        const auto c = measureCost(od, reactive->d, mode, scale);
        const auto scene = fl::flowScene(od.content().toFloat(), reactive->d, mode);
        const double zone = zonesArea(scene);
        const double panel = static_cast<double>(sz.panel) * kFlowPanelH;
        cases += c.n == 30 ? 1 : 0;
        const char* mname = mode == fl::Mode::Reactive ? "REACTIVE" : "OFF";
        cost << sz.panel << ";" << static_cast<int>(scale) << ";" << mname << ";" << juce::String(c.buildMed, 4) << ";" << juce::String(c.buildMax, 4) << ";"
             << juce::String(c.drawMed, 4) << ";" << juce::String(c.drawMax, 4) << ";" << c.n << ";" << juce::String(zone, 0) << ";" << juce::String(panel, 0) << "\n";
        tk::info("RG-COST %d px, echelle %d, %s : construction %.3f ms (max %.3f), dessin %.3f ms (max %.3f) ; aire changeante au jeu %.0f px sur %.0f (%.1f %%)", sz.panel,
                 static_cast<int>(scale), mname, c.buildMed, c.buildMax, c.drawMed, c.drawMax, zone, panel, 100.0 * zone / panel);
      }
  }
  if (write) outDir.getChildFile("g02-pt04.csv").replaceWithText(cost);
  tk::result("RG-COST", cases == 12, "[PT-04, releve sans seuil] %d / 12 cas mesures (3 largeurs x 2 echelles x REACTIVE / OFF, 30 dessins apres 3 de chauffe) ; CSV %s", cases,
             write ? "ecrit" : "non demande");
  for (auto& s : scs)
    if (s->own) s->own->setPlayHead(nullptr);
}

// ============================================================================ G-03a : préférence, mode OFF, éditeur masqué
// (TEL-04), repeints au repos. Protocole : README de R2-G, section G-03a (enregistré avant mesure).
namespace {

const Ctx kCtx17[] = {{"PERF-SCOPE", 0, 0, 0}, {"PERF-SPECTRUM", 0, 0, 1}, {"PERF-XY", 0, 0, 2}, {"PERF-NETWORK", 0, 0, 3}, {"SD-ENGINES", 1, 0, -1},
                      {"SD-PROCESS", 1, 1, -1}, {"SD-MODULATION", 1, 2, -1}, {"ENG-0", 2, 0, -1},     {"ENG-1", 2, 1, -1},       {"ENG-2", 2, 2, -1},
                      {"ENG-3", 2, 3, -1},     {"ENG-4", 2, 4, -1},       {"ENG-5", 2, 5, -1},       {"ENG-6", 2, 6, -1},       {"ENG-7", 2, 7, -1},
                      {"ENG-8", 2, 8, -1},     {"ENG-9", 2, 9, -1}};

void showContext(Rig& rig, const Ctx& c) {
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
}

// patch de G-03a : LFO 1 sur deux destinations (WT X : NEXUS et XY de position ; CROSS WT>FM : plan du Core), route CROSS
// présente (topologie par défaut, ajoutée sinon)
void applyPatchA(SubdestrucktProcessor& p) {
  setParamG(p, idx(ParamId::Lfo1Rate), 0.7f);
  for (ParamId d : {ParamId::WtX, ParamId::CrossFwd}) {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = d;
    r.depth = 0.3f;
    p.modAdd(r);
  }
  for (int s = 0; s < kMaxRoutes; ++s) {
    const auto& i = routeSlotInfo(s);
    if (i.kind != RouteKind::CrossForward) continue;
    bool present = false;
    for (const auto& r : p.currentRoutes()) present = present || (r.src == i.src && r.dst == i.dst);
    if (!present) p.applyTopology({RouteTable::Op::add(i.src, i.dst)});
    break;
  }
}

bool sceneActive(const sbd::r2::net::Scene& s) {
  for (const auto& l : s.links)
    if (l.effective || l.gain < 0.999f) return true;
  for (const auto& n : s.nodes)
    if (n.activity || n.ring) return true;
  return false;
}

// ce qui est dessiné, éléments affichés seulement : repères Effective (groupe 2), activité des réseaux (groupe 1)
struct OffScan {
  int controls = 0, effMarkers = 0, xy = 0, xyEff = 0, cores = 0, coreEff = 0, nets = 0, netAct = 0, scenes = 0, sceneAct = 0;
  void add(const OffScan& o) {
    controls += o.controls;
    effMarkers += o.effMarkers;
    xy += o.xy;
    xyEff += o.xyEff;
    cores += o.cores;
    coreEff += o.coreEff;
    nets += o.nets;
    netAct += o.netAct;
    scenes += o.scenes;
    sceneAct += o.sceneAct;
  }
  int activity() const { return effMarkers + xyEff + coreEff + netAct + sceneAct; }
};

OffScan scanShown(MainEditor& m) {
  OffScan o;
  walk(m, [&](juce::Component& c) {
    if (!c.isShowing()) return;
    if (auto* cc = dynamic_cast<ContinuousControl*>(&c)) {
      ++o.controls;
      o.effMarkers += cc->shownEffective() >= 0.0f ? 1 : 0;
    }
    if (auto* xy = dynamic_cast<XYView*>(&c)) {
      ++o.xy;
      o.xyEff += xy->effectiveShown() ? 1 : 0;
    }
    if (auto* cp = dynamic_cast<CorePad*>(&c)) {
      ++o.cores;
      o.coreEff += cp->effectiveShown() ? 1 : 0;
    }
    if (auto* nv = dynamic_cast<NetworkView*>(&c)) {
      ++o.nets;
      o.netAct += nv->activityShown() ? 1 : 0;
    }
    if (auto* v = dynamic_cast<NeuralView*>(&c)) {
      ++o.scenes;
      o.sceneAct += sceneActive(v->scene()) ? 1 : 0;
    }
  });
  return o;
}

std::string scanText(const OffScan& o) {
  return "reperes EFF " + std::to_string(o.effMarkers) + "/" + std::to_string(o.controls) + ", XY " + std::to_string(o.xyEff) + "/" + std::to_string(o.xy) + ", Core " +
         std::to_string(o.coreEff) + "/" + std::to_string(o.cores) + ", NETWORK " + std::to_string(o.netAct) + "/" + std::to_string(o.nets) + ", scenes NEURAL " +
         std::to_string(o.sceneAct) + "/" + std::to_string(o.scenes);
}

bool barPeakLive(MainEditor& m, SubdestrucktProcessor& p) {
  const auto& d = m.peakDisplay().data();
  auto& t = p.telemetry();
  const float pk = std::max(t.peakL.load(), t.peakR.load());
  const float db = pk > 1e-6f ? 20.0f * std::log10(pk) : -120.0f;
  return d.unavailable.isEmpty() && d.value == displayDbfs(db);
}

// groupe 3 du contexte : oscilloscope ou spectre avec données ; AUTONOMOUS STATES avec la ligne Output
bool group3Alive(MainEditor& m, std::string& what) {
  bool ok = true;
  walk(m, [&](juce::Component& c) {
    if (!c.isShowing()) return;
    if (auto* sv = dynamic_cast<ScopeView*>(&c)) {
      const auto d = sv->hudData();
      const bool data = d.unavailable.isEmpty() && (!d.samples.empty() || !d.spectrumDb.empty());
      ok = ok && data;
      what += data ? " oscilloscope/spectre:donnees" : " oscilloscope/spectre:VIDE";
    }
    if (auto* h = dynamic_cast<HudDisplay*>(&c); h != nullptr && h->data().title == "AUTONOMOUS STATES") {
      bool out = false;
      for (const auto& r : h->data().rows) out = out || (r.key == "Output" && (r.value == "SIGNAL" || r.value == "SILENCE"));
      ok = ok && out;
      what += out ? " etats:Output" : " etats:SANS-OUTPUT";
    }
  });
  return ok;
}

ContinuousControl* findShownControl(MainEditor& m, ParamId id) {
  ContinuousControl* f = nullptr;
  walk(m, [&](juce::Component& c) {
    if (auto* cc = dynamic_cast<ContinuousControl*>(&c); cc != nullptr && f == nullptr && cc->isShowing() && cc->boundId() == id) f = cc;
  });
  return f;
}

juce::Component* findById(juce::Component& root, const juce::String& id) {
  juce::Component* f = nullptr;
  walk(root, [&](juce::Component& c) {
    if (f == nullptr && c.getComponentID() == id) f = &c;
  });
  return f;
}

std::string fileOf(const std::string& path) { return juce::File(path).loadFileAsString().toStdString(); }

}  // namespace

void testR2GProdA() {
  // ================================================================ RG-PREF
  {
    std::vector<std::string> bad;
    const auto chk = [&](bool c, const std::string& w) {
      if (!c) bad.push_back(w);
    };
    const auto path = DisplayPrefs::path();
    juce::File(path).deleteFile();
    DisplayPrefs::reload();
    chk(DisplayPrefs::reactive(), "(a) sans fichier : pas REACTIVE");
    juce::File(path).replaceWithText("reactive maybe\n");
    DisplayPrefs::reload();
    chk(DisplayPrefs::reactive(), "(a) fichier invalide : pas REACTIVE");
    juce::File(path).replaceWithText(juce::String::fromUTF8("\xff\xfe\x00garbage"));
    DisplayPrefs::reload();
    chk(DisplayPrefs::reactive(), "(a) fichier illisible : pas REACTIVE");
    juce::File(path).deleteFile();
    DisplayPrefs::reload();
    Rig a, b;
    chk(a.m != nullptr && b.m != nullptr, "editeurs indisponibles");
    if (a.m != nullptr && b.m != nullptr) {
      for (Rig* r : {&a, &b}) {
        r->blocks(10, true);
        r->m->showSpace(2);
        r->m->showSubTab(2, 8);
        r->m->refreshLayout();
        r->m->refreshNow();
      }
      auto* ca = dynamic_cast<NeuralCell*>(findById(*a.m, "action:eng.diag.reactive"));
      auto* cb = dynamic_cast<NeuralCell*>(findById(*b.m, "action:eng.diag.reactive"));
      chk(ca != nullptr && cb != nullptr && ca->isShowing() && cb->isShowing(), "(d) interrupteur absent de DIAGNOSTICS ou non affiche");
      if (ca != nullptr && cb != nullptr) {
        chk(ca->getTitle().isNotEmpty(), "(d) nom accessible vide");
        chk(ca->getToggleState() && ca->cellState() == CellState::Active, "(d) etat affiche != REACTIVE au depart");
        // présent dans DIAGNOSTICS seulement
        a.m->showSubTab(2, 7);
        a.m->refreshLayout();
        chk(!ca->isShowing(), "(d) interrupteur affiche hors DIAGNOSTICS");
        a.m->showSubTab(2, 8);
        a.m->refreshLayout();
        a.m->refreshNow();
        const auto stateA = stateBlob(*a.p), stateB = stateBlob(*b.p);
        // choix de l'utilisateur : activation de la cellule (Espace, même chemin onClick que le clic, AX-03)
        ca->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
        chk(!DisplayPrefs::reactive(), "(b) OFF non pris apres activation");
        chk(fileOf(path).find("reactive 0") != std::string::npos, "(b) fichier non ecrit (reactive 0)");
        a.m->refreshNow();
        chk(!ca->getToggleState() && ca->cellState() == CellState::Off, "(d) etat affiche != OFF apres le choix");
        b.m->refreshNow();
        chk(!cb->getToggleState() && cb->cellState() == CellState::Off, "(b) second editeur ouvert : OFF non suivi au rafraichissement suivant");
        {
          Rig c;  // éditeur neuf : préférence relue à l'ouverture
          if (c.m != nullptr) {
            c.m->showSpace(2);
            c.m->showSubTab(2, 8);
            c.m->refreshLayout();
            c.m->refreshNow();
            auto* cc = dynamic_cast<NeuralCell*>(findById(*c.m, "action:eng.diag.reactive"));
            chk(cc != nullptr && !cc->getToggleState(), "(b) editeur neuf : OFF non relu");
          }
        }
        chk(stateBlob(*a.p) == stateA && stateBlob(*b.p) == stateB, "(c) etat du processeur modifie par la preference");
        ca->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));  // retour à REACTIVE par le même chemin
        chk(DisplayPrefs::reactive() && fileOf(path).find("reactive 1") != std::string::npos, "(b) retour a REACTIVE non ecrit");
        chk(stateBlob(*a.p) == stateA, "(c) etat modifie au retour a REACTIVE");
      }
    }
    juce::File(path).deleteFile();
    DisplayPrefs::reload();
    tk::result("RG-PREF", bad.empty(),
               "defaut REACTIVE (sans fichier, invalide, illisible), choix OFF par l'interrupteur de DIAGNOSTICS (fichier ecrit, second editeur suivi, editeur neuf relu), etat du "
               "processeur inchange, retour REACTIVE : %d ecart(s)%s%s",
               static_cast<int>(bad.size()), bad.empty() ? "" : " ; premier : ", bad.empty() ? "" : bad.front().c_str());
  }

  // ================================================================ RG-OFF, RG-HIDE, RG-REST (17 contextes)
  OffScan onSum, offSum;
  int offBad = 0, hideBad = 0, restBad = 0, captureOk = 0;
  std::vector<std::string> offIssues, hideIssues, restIssues;
  std::vector<double> hiddenTicks;
  for (const auto& c : kCtx17) {
    Rig rig;
    if (rig.m == nullptr || rig.peer == nullptr) {
      ++offBad;
      offIssues.push_back(std::string(c.name) + " : editeur indisponible");
      continue;
    }
    applyPatchA(*rig.p);
    HeadG head;
    rig.p->setPlayHead(&head);
    rig.blocks(40, true);
    showContext(rig, c);
    for (int k = 0; k < 3; ++k) {
      rig.blocks(6, false);
      rig.m->refreshNow();
    }
    // REACTIVE (contrôle positif)
    const auto on = scanShown(*rig.m);
    onSum.add(on);
    // OFF : groupes 1 et 2 arrêtés, groupe 3 vivant
    DisplayPrefs::setReactive(false);
    for (int k = 0; k < 3; ++k) {
      rig.blocks(6, false);
      rig.m->refreshNow();
    }
    const auto off = scanShown(*rig.m);
    offSum.add(off);
    std::string g3;
    const bool alive = group3Alive(*rig.m, g3) && barPeakLive(*rig.m, *rig.p);
    if (off.activity() != 0 || !alive) {
      ++offBad;
      offIssues.push_back(std::string(c.name) + " : OFF " + scanText(off) + " ; groupe 3" + g3 + (barPeakLive(*rig.m, *rig.p) ? " barre:live" : " barre:NON"));
    }
    tk::info("RG-OFF %s : REACTIVE %s ; OFF %s ; groupe 3%s", c.name, scanText(on).c_str(), scanText(off).c_str(), g3.c_str());
    DisplayPrefs::setReactive(true);
    for (int k = 0; k < 2; ++k) {
      rig.blocks(6, false);
      rig.m->refreshNow();
    }
    // éditeur masqué (TEL-04)
    {
      auto* ctl = findShownControl(*rig.m, ParamId::WtX);
      if (ctl == nullptr) ctl = findShownControl(*rig.m, ParamId::CrossFwd);
      const float eff0 = ctl != nullptr ? ctl->shownEffective() : -2.0f;  // relevé juste avant le masquage
      const bool captureArmed = false;  // capture : éditeur à part, après les 17 contextes
      const int r0 = toolRebuilds(*rig.m);
      rig.host.setVisible(false);
      rig.peer->dirty.clear();
      rig.peer->calls.clear();
      rig.peer->recordCalls = true;
      int dirtyTicks = 0;
      bool effFrozen = true;
      for (int k = 0; k < 30; ++k) {
        rig.blocks(6, false);
        rig.peer->calls.clear();
        const auto t0 = Clock::now();
        rig.m->refreshNow();
        hiddenTicks.push_back(msBetween(t0, Clock::now()));
        bool any = false;
        for (const auto& r : rig.peer->calls) any = any || !r.isEmpty();
        dirtyTicks += any ? 1 : 0;
        if (ctl != nullptr) effFrozen = effFrozen && ctl->shownEffective() == eff0;
      }
      rig.peer->recordCalls = false;
      const int rebuilds = toolRebuilds(*rig.m) - r0;
      const bool captured = !captureArmed || !rig.p->captures().empty();
      if (captureArmed && captured) ++captureOk;
      rig.host.setVisible(true);
      rig.blocks(6, false);
      rig.m->refreshNow();
      const bool peakNow = barPeakLive(*rig.m, *rig.p);
      const bool effMoved = ctl == nullptr || eff0 < 0.0f || ctl->shownEffective() != eff0;
      if (dirtyTicks != 0 || rebuilds != 0 || !effFrozen || !captured || !peakNow || !effMoved) {
        ++hideBad;
        hideIssues.push_back(std::string(c.name) + " : invalides " + std::to_string(dirtyTicks) + ", reconstructions " + std::to_string(rebuilds) + ", Effective fige " +
                             std::to_string(effFrozen) + ", capture " + std::to_string(captured) + ", crete au retour " + std::to_string(peakNow) + ", Effective au retour " +
                             std::to_string(effMoved));
      }
      tk::info("RG-HIDE %s : invalides %d/30, reconstructions %d, Effective %s, capture %s, crete au retour %d", c.name, dirtyTicks, rebuilds,
               ctl == nullptr ? "sans commande modulee affichee" : (effFrozen && effMoved ? "fige puis repris" : "ECART"), captureArmed ? (captured ? "collectee" : "NON") : "-",
               peakNow);
    }
    // repos (aucun bloc)
    {
      rig.peer->dirty.clear();
      rig.peer->calls.clear();
      rig.peer->recordCalls = true;
      int dirtyTicks = 0;
      std::map<std::string, int> origins;
      for (int k = 0; k < 30; ++k) {
        rig.peer->calls.clear();
        rig.m->refreshNow();
        bool any = false;
        for (const auto& r : rig.peer->calls)
          if (!r.isEmpty()) {
            any = true;
            origins[originLabel(*rig.m, *originOf(*rig.m, *rig.m, r))]++;
          }
        dirtyTicks += any ? 1 : 0;
      }
      rig.peer->recordCalls = false;
      Measure mm;
      mm.origins = origins;
      if (dirtyTicks > 1) {
        ++restBad;
        restIssues.push_back(std::string(c.name) + " : " + std::to_string(dirtyTicks) + "/30 (" + originsText(mm).toStdString() + ")");
      }
      tk::info("RG-REST %s : %d/30 rafraichissements invalides au repos%s%s", c.name, dirtyTicks, origins.empty() ? "" : " ; origines ", originsText(mm).toRawUTF8());
    }
    rig.p->setPlayHead(nullptr);
  }
  {  // capture demandée avant le masquage (SOUND DESIGN › PROCESS, D2 chargé sur DST WT1), collectée pendant le masquage
    Rig rig;
    if (rig.m != nullptr && rig.peer != nullptr) {
      applyPatchA(*rig.p);
      setParamG(*rig.p, dstParam(0, 0, DstOff::Type), 6.0f);
      rig.blocks(40, true);
      showContext(rig, kCtx17[5]);
      for (int k = 0; k < 3; ++k) {
        rig.blocks(6, false);
        rig.m->refreshNow();
      }
      if (auto* cap = dynamic_cast<juce::Button*>(findById(*rig.m, "action:sound.chain.capture")); cap != nullptr && cap->onClick) {
        const size_t before = rig.p->captures().size();
        cap->onClick();
        rig.host.setVisible(false);
        for (int k = 0; k < 30; ++k) {
          rig.blocks(6, false);
          rig.m->refreshNow();
        }
        const bool collected = rig.p->captures().size() > before;
        captureOk += collected ? 1 : 0;
        if (!collected) hideIssues.push_back("capture non collectee pendant le masquage");
        tk::info("RG-HIDE capture : %d asset(s) avant, %d apres 30 rafraichissements masques", static_cast<int>(before), static_cast<int>(rig.p->captures().size()));
        rig.host.setVisible(true);
      } else {
        hideIssues.push_back("touche CAPTURE introuvable");
      }
    }
  }
  DisplayPrefs::setReactive(true);
  juce::File(DisplayPrefs::path()).deleteFile();
  DisplayPrefs::reload();
  const int n = static_cast<int>(std::size(kCtx17));
  const bool positive = onSum.effMarkers > 0 && onSum.xyEff > 0 && onSum.coreEff > 0 && onSum.netAct > 0 && onSum.sceneAct > 0;
  tk::result("RG-OFF", offBad == 0 && positive,
             "OFF, note tenue, LFO sur WT X et CROSS WT>FM, route CROSS : %d / %d contextes sans repere Effective ni activite reseau, groupe 3 vivant (barre, oscilloscope ou "
             "spectre, etats) ; total OFF %s ; controle positif REACTIVE %s%s%s",
             n - offBad, n, scanText(offSum).c_str(), scanText(onSum).c_str(), offIssues.empty() ? "" : " ; ecart : ", offIssues.empty() ? "" : offIssues.front().c_str());
  tk::result("RG-HIDE", hideBad == 0 && captureOk == 1,
             "editeur masque, 6 blocs par rafraichissement, 30 rafraichissements : %d / %d contextes sans invalidation, sans reconstruction, Effective des commandes fige ; capture "
             "collectee pendant le masquage %d / 1 ; duree mediane d'un rafraichissement masque %.4f ms ; au retour, crete de la barre = crete publiee%s%s",
             n - hideBad, n, captureOk, median(hiddenTicks), hideIssues.empty() ? "" : " ; ecart : ", hideIssues.empty() ? "" : hideIssues.front().c_str());
  tk::result("RG-REST", restBad == 0, "repos, 30 rafraichissements : %d / %d contextes invalides au plus une fois%s%s", n - restBad, n, restIssues.empty() ? "" : " ; ecart : ",
             restIssues.empty() ? "" : restIssues.front().c_str());
}

// ============================================================================ G-03b : SIGNAL FLOW de production (RG-FLOW)
// et PT-04 en production (RG-COST-P). Protocole : README de R2-G, section G-03b (enregistré avant mesure).
namespace {

FlowPanel* findFlowPanelProd(MainEditor& m) {
  FlowPanel* f = nullptr;
  walk(m, [&](juce::Component& c) {
    if (auto* p = dynamic_cast<FlowPanel*>(&c); p != nullptr && f == nullptr && p->isShowing()) f = p;
  });
  return f;
}

bool zonesCovered(const FlowPanel& fp, std::string& why) {
  juce::RectangleList<int> allowed;
  for (const auto& z : fl::changingZones(fp.scene())) allowed.add(z.expanded(2.0f).getSmallestIntegerContainer());
  for (const auto& z : fp.lastZones())
    if (z != fp.getLocalBounds() && !allowed.containsRectangle(z)) {
      why = "zone " + z.toString().toStdString() + " hors des zones d'activite";
      return false;
    }
  return true;
}

// textes de la voie (centre vertical cy) triés de gauche à droite : ordre des étages tel que dessiné
std::vector<std::string> laneSlots(const fl::Scene& sc, float cy) {
  std::vector<std::pair<float, std::string>> v;
  for (const auto& it : sc.items)
    if (it.kind == fl::Item::Kind::Text && it.layer == fl::Layer::Structure && (it.text == "FLT" || it.text == "DST1" || it.text == "DST2") &&
        std::abs(it.box.getBottom() - cy) < 1.5f)
      v.push_back({it.box.getX(), it.text.toStdString()});
  std::sort(v.begin(), v.end());
  std::vector<std::string> out;
  for (const auto& p : v) out.push_back(p.second);
  return out;
}

bool sceneHasText(const fl::Scene& sc, const juce::String& t) {
  for (const auto& it : sc.items)
    if (it.text == t) return true;
  return false;
}

}  // namespace

// capture de l'éditeur entier à l'échelle 2 (preuves de validation, G-03b)
void captureHost(Rig& rig, const juce::File& f) {
  const float sc = 2.0f;
  juce::Image img(juce::Image::ARGB, juce::roundToInt(static_cast<float>(rig.host.getWidth()) * sc), juce::roundToInt(static_cast<float>(rig.host.getHeight()) * sc), true);
  {
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(sc));
    rig.host.paintEntireComponent(g, true);
  }
  savePngG(f, img);
}

void testR2GProdB() {
  const auto capDir = juce::File(juce::SystemStats::getEnvironmentVariable("SBD_B2_OUT", {}));
  const bool caps = capDir != juce::File() && capDir.isDirectory();
  struct Size {
    const char* name;
    int w, h;
    bool insp;
    int expect;  // largeur mesurée en G-02 (runs 91, Linux)
  };
  const Size sizes[] = {{"1440 x 900, Inspector ouvert", 1440, 900, true, 856}, {"1440 x 900, Inspector ferme", 1440, 900, false, 1156}, {"960 x 640", 960, 640, false, 676}};
  std::vector<std::string> bad;
  juce::String cost = "largeur_px;echelle;rafraichissement_median_ms;rafraichissement_max_ms;aire_mediane_px;n;dessin_complet_ms\n";
  std::vector<double> scale2Medians;
  int measured = 0;
  for (const auto& sz : sizes) {
    Rig rig;
    if (rig.m == nullptr || rig.peer == nullptr) {
      bad.push_back("editeur indisponible");
      continue;
    }
    applyPatchG(*rig.p);
    HeadG head;
    rig.p->setPlayHead(&head);
    rig.blocks(40, true);
    rig.host.setSize(sz.w, sz.h);
    rig.m->setSize(sz.w, sz.h);
    rig.m->setInspectorOpen(sz.insp);
    showContext(rig, kCtx17[5]);  // SD-PROCESS
    for (int k = 0; k < 3; ++k) {
      rig.blocks(6, false);
      rig.m->refreshNow();
    }
    auto* fp = findFlowPanelProd(*rig.m);
    if (fp == nullptr) {
      bad.push_back(std::string(sz.name) + " : panneau introuvable");
      continue;
    }
    const std::string tag = std::string(sz.name) + " ";
    // (a) taille
    if (fp->getHeight() != 124 || fp->getWidth() != sz.expect) bad.push_back(tag + "(a) panneau " + std::to_string(fp->getWidth()) + " x " + std::to_string(fp->getHeight()));
    // (b) contrôles de RG-MOCK sur la scène de production, REACTIVE
    {
      const auto c = checkScene(fp->scene(), fp->data(), *rig.p);
      if (!(c.items > 0 && c.activity > 0 && c.overlaps == 0 && c.overflows == 0 && c.small == 0 && c.badSources == 0 && c.badRings == 0 && c.src && c.statesOk))
        bad.push_back(tag + "(b) REACTIVE : " + c.issue + " (activite " + std::to_string(c.activity) + ")");
    }
    if (caps)  // preuve de validation : page PROCESS au jeu, flux de production en REACTIVE
      captureHost(rig, capDir.getChildFile(juce::String("g03-process-") + juce::String(sz.w) + "x" + juce::String(sz.h) + (sz.insp ? "-inspector" : "") + ".png"));
    // (c) au jeu : zones invalidées contenues dans les zones d'activité, aucune reconstruction complète
    int playZones = 0;
    {
      const int full0 = fp->fullRepaints();
      std::string why;
      for (int k = 0; k < 30; ++k) {
        rig.blocks(6, false);
        rig.m->refreshNow();
        playZones += static_cast<int>(fp->lastZones().size());
        if (!zonesCovered(*fp, why)) {
          bad.push_back(tag + "(c) jeu : " + why);
          break;
        }
      }
      if (fp->fullRepaints() != full0) bad.push_back(tag + "(c) jeu : " + std::to_string(fp->fullRepaints() - full0) + " redessin(s) complet(s) sans changement de structure");
      if (playZones == 0) bad.push_back(tag + "(c) jeu : aucune zone invalidee (flux fige)");
    }
    // PT-04 en production : coût d'un rafraîchissement au jeu (zones invalidées), échelles 1 et 2 ; dessin complet
    {
      const auto pb = rig.host.getLocalArea(fp, fp->getLocalBounds());
      for (const float scale : {1.0f, 2.0f}) {
        juce::Image img(juce::Image::ARGB, juce::roundToInt(static_cast<float>(pb.getWidth()) * scale), juce::roundToInt(static_cast<float>(pb.getHeight()) * scale), true);
        const auto paintZones = [&](const juce::RectangleList<int>& zonesHost) {
          juce::Graphics g(img);
          g.addTransform(juce::AffineTransform::translation(static_cast<float>(-pb.getX()), static_cast<float>(-pb.getY())).scaled(scale));
          g.reduceClipRegion(zonesHost);
          rig.host.paintEntireComponent(g, true);
        };
        // dessin complet (structure refaite à cette échelle), puis image gardée
        fp->releaseMountCache();
        juce::RectangleList<int> whole(pb);
        const auto t0 = Clock::now();
        paintZones(whole);
        const double fullMs = msBetween(t0, Clock::now());
        std::vector<double> times, areas;
        for (int k = 0; k < 33; ++k) {
          rig.blocks(6, false);
          rig.m->refreshNow();
          juce::RectangleList<int> zl;
          double area = 0.0;
          for (const auto& z : fp->lastZones()) {
            const auto zh = rig.host.getLocalArea(fp, z);
            zl.add(zh);
            area += static_cast<double>(z.getWidth()) * z.getHeight();
          }
          if (zl.isEmpty()) continue;
          const auto t1 = Clock::now();
          paintZones(zl);
          volatile auto px = img.getPixelAt(0, 0).getARGB();
          juce::ignoreUnused(px);
          const double ms = msBetween(t1, Clock::now());
          if (k < 3) continue;
          times.push_back(ms);
          areas.push_back(area);
        }
        const double med = median(times), mx = times.empty() ? 0.0 : *std::max_element(times.begin(), times.end());
        if (scale == 2.0f) scale2Medians.push_back(med);
        measured += times.size() >= 20 ? 1 : 0;
        cost << fp->getWidth() << ";" << static_cast<int>(scale) << ";" << juce::String(med, 4) << ";" << juce::String(mx, 4) << ";" << juce::String(median(areas), 0) << ";"
             << static_cast<int>(times.size()) << ";" << juce::String(fullMs, 3) << "\n";
        tk::info("RG-COST-P %d px, echelle %d : rafraichissement au jeu %.3f ms (max %.3f), aire mediane %.0f px, %d mesures ; dessin complet %.3f ms", fp->getWidth(),
                 static_cast<int>(scale), med, mx, median(areas), static_cast<int>(times.size()), fullMs);
      }
    }
    // (c) au repos (aucun bloc) : au plus une invalidation (passage réel de la mesure à NO DATA)
    {
      const int z0 = fp->zoneRepaints(), f0 = fp->fullRepaints();
      for (int k = 0; k < 30; ++k) rig.m->refreshNow();
      const int inval = (fp->zoneRepaints() - z0) + (fp->fullRepaints() - f0);
      if (inval > 1) bad.push_back(tag + "(c) repos : " + std::to_string(inval) + " invalidations");
      tk::info("RG-FLOW %s : jeu %d zones en 30 rafraichissements ; repos %d invalidation(s)", sz.name, playZones, inval);
    }
    // (b) et (c) en OFF, note tenue : aucune couche d'activité, aucune invalidation au jeu
    {
      rig.blocks(6, false);
      rig.m->refreshNow();
      DisplayPrefs::setReactive(false);
      rig.blocks(6, false);
      rig.m->refreshNow();
      const auto c = checkScene(fp->scene(), fp->data(), *rig.p);
      if (!(c.activity == 0 && c.overlaps == 0 && c.overflows == 0 && c.small == 0 && c.src && c.statesOk)) bad.push_back(tag + "(b) OFF : " + c.issue + " (activite " + std::to_string(c.activity) + ")");
      const int z0 = fp->zoneRepaints(), f0 = fp->fullRepaints();
      for (int k = 0; k < 30; ++k) {
        rig.blocks(6, false);
        rig.m->refreshNow();
      }
      const int inval = (fp->zoneRepaints() - z0) + (fp->fullRepaints() - f0);
      if (inval != 0) bad.push_back(tag + "(c) OFF au jeu : " + std::to_string(inval) + " invalidations");
      if (caps && sz.w == 1440 && sz.insp) captureHost(rig, capDir.getChildFile("g03-process-1440x900-inspector-off.png"));
      DisplayPrefs::setReactive(true);
      rig.blocks(6, false);
      rig.m->refreshNow();
    }
    // (d) changement de structure dessiné au rafraîchissement suivant
    {
      const float c1 = fp->content().toFloat().getY() + 14.0f;  // voie WT : bas des libellés d'étage à c1 - 6.5 + 6.5
      int f0 = fp->fullRepaints();
      setParamG(*rig.p, dstParam(1, 1, DstOff::Type), 5.0f);  // FM DST2 : N2
      rig.m->refreshNow();
      if (!(fp->fullRepaints() > f0 && sceneHasText(fp->scene(), "N2"))) bad.push_back(tag + "(d) type d'etage non dessine au rafraichissement suivant");
      f0 = fp->fullRepaints();
      setParamG(*rig.p, fltParam(0, FltOff::Pos), 1.0f);  // WT : filtre Post
      rig.m->refreshNow();
      const auto order = laneSlots(fp->scene(), c1);
      if (!(fp->fullRepaints() > f0 && order == std::vector<std::string>{"DST1", "DST2", "FLT"}))
        bad.push_back(tag + "(d) ordre Post non dessine (" + std::to_string(order.size()) + " etages lus)");
      f0 = fp->fullRepaints();
      setParamG(*rig.p, idx(ParamId::CrossAudioMode), 3.0f);  // AM
      rig.m->refreshNow();
      bool am = false;
      for (const auto& it : fp->scene().items) am = am || it.text.startsWith("AM ");
      if (!(fp->fullRepaints() > f0 && am)) bad.push_back(tag + "(d) mode Cross Audio non dessine");
    }
    rig.p->setPlayHead(nullptr);
  }
  if (caps) {  // preuve de validation : interrupteur REACTIVE DISPLAY de DIAGNOSTICS, allumé puis éteint
    Rig rig;
    if (rig.m != nullptr) {
      rig.blocks(20, true);
      showContext(rig, kCtx17[15]);  // ENG-8
      rig.m->refreshNow();
      captureHost(rig, capDir.getChildFile("g03-diagnostics-1440x900-reactive.png"));
      if (auto* cell = dynamic_cast<NeuralCell*>(findById(*rig.m, "action:eng.diag.reactive"))) {
        cell->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
        rig.blocks(6, false);
        rig.m->refreshNow();
        captureHost(rig, capDir.getChildFile("g03-diagnostics-1440x900-off.png"));
        cell->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
      }
    }
    DisplayPrefs::setReactive(true);
    juce::File(DisplayPrefs::path()).deleteFile();
    DisplayPrefs::reload();
  }
  if (caps) capDir.getChildFile("g03-pt04-production.csv").replaceWithText(cost);
  tk::result("RG-FLOW", bad.empty(),
             "SIGNAL FLOW de production aux 3 tailles : (a) 124 px et largeurs de G-02 ; (b) controles de RG-MOCK en REACTIVE et en OFF ; (c) zones invalidees au jeu dans les "
             "zones d'activite, repos au plus 1, OFF 0 ; (d) type, position Pre / Post et mode dessines au rafraichissement suivant : %d ecart(s)%s%s",
             static_cast<int>(bad.size()), bad.empty() ? "" : " ; premier : ", bad.empty() ? "" : bad.front().c_str());
  bool within = true;
  juce::StringArray meds;
  for (const double m : scale2Medians) {
    within = within && m <= 2.0;
    meds.add(juce::String(m, 3));
  }
#if JUCE_MAC
  const bool verdict = within;
  const char* platform = "macOS : verdict 2 ms";
#else
  const bool verdict = true;
  const char* platform = "Linux : information (verdict sous macOS)";
#endif
  tk::result("RG-COST-P", measured == 6 && scale2Medians.size() == 3 && verdict,
             "[PT-04 en production, %s] %d / 6 cas mesures (3 largeurs x echelles 1 et 2, 30 rafraichissements apres 3) ; medianes a l'echelle 2 : %s ms (seuil 2 ms : %s)", platform,
             measured, meds.joinIntoString(" / ").toRawUTF8(), within ? "tenu" : "depasse");
}

// ============================================================================ G-03c : réserve ENG-2 corrigée (RG-ENG2)
// Protocole enregistré avant mesure (README de G-REACTIVE-FLOW, G-03c et ses précisions) : la vue NEURAL garde son dessin
// en image tant que la scène ne change pas. (a) page ENG-2 à 1440 x 900 avec Inspector, état du banc GC-01, rendu complet
// répété sans changement, 3 + 20 rendus à l'échelle 2, image activée puis désactivée ; (b) identité pixel pour pixel ;
// (c) scène changée à chaque rafraîchissement ; (d) image rendue quand la vue est masquée, une seule à la fois.
namespace {

MatrixToolApi* findMatrixToolG(MainEditor& m) {
  MatrixToolApi* t = nullptr;
  walk(m, [&](juce::Component& c) {
    if (t == nullptr) t = dynamic_cast<MatrixToolApi*>(&c);
  });
  return t;
}

std::vector<NeuralView*> neuralViewsG(MainEditor& m) {
  std::vector<NeuralView*> v;
  walk(m, [&](juce::Component& c) {
    if (auto* n = dynamic_cast<NeuralView*>(&c)) v.push_back(n);
  });
  return v;
}

NeuralView* shownNeuralG(MainEditor& m) {
  for (auto* n : neuralViewsG(m))
    if (n->isShowing()) return n;
  return nullptr;
}

int heldNeuralG(MainEditor& m) {
  int n = 0;
  for (auto* v : neuralViewsG(m)) n += v->holdsMountCache() ? 1 : 0;
  return n;
}

// rendu forcé d'une zone de l'hôte à l'échelle donnée, comme le banc GC-01 (type d'image natif : CoreGraphics sous macOS)
juce::Image renderHostG(Rig& rig, float scale, double* ms, juce::Rectangle<int> area = {}) {
  if (area.isEmpty()) area = rig.host.getLocalBounds();
  juce::Image img;
  JUCE_AUTORELEASEPOOL {
    const auto t0 = Clock::now();
    img = juce::Image(juce::Image::ARGB, juce::roundToInt(static_cast<float>(area.getWidth()) * scale), juce::roundToInt(static_cast<float>(area.getHeight()) * scale), true);
    {
      juce::Graphics g(img);
      g.addTransform(juce::AffineTransform::translation(static_cast<float>(-area.getX()), static_cast<float>(-area.getY())).scaled(scale));
      g.reduceClipRegion(area);
      rig.host.paintEntireComponent(g, true);
    }
    volatile auto px = img.getPixelAt(0, 0).getARGB();
    juce::ignoreUnused(px);
    if (ms != nullptr) *ms = msBetween(t0, Clock::now());
  }
  return img;
}

int pixelDiffG(const juce::Image& a, const juce::Image& b, int& maxChannel) {
  maxChannel = 0;
  if (a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight()) {
    maxChannel = 255;
    return -1;
  }
  int n = 0;
  const juce::Image::BitmapData da(a, juce::Image::BitmapData::readOnly), db(b, juce::Image::BitmapData::readOnly);
  for (int y = 0; y < a.getHeight(); ++y)
    for (int x = 0; x < a.getWidth(); ++x) {
      const auto pa = da.getPixelColour(x, y), pb = db.getPixelColour(x, y);
      if (pa.getARGB() == pb.getARGB()) continue;
      ++n;
      maxChannel = std::max({maxChannel, std::abs(pa.getRed() - pb.getRed()), std::abs(pa.getGreen() - pb.getGreen()), std::abs(pa.getBlue() - pb.getBlue()),
                             std::abs(pa.getAlpha() - pb.getAlpha())});
    }
  return n;
}

}  // namespace

void testR2GEng2() {
  Rig rig;
  if (rig.m == nullptr || rig.peer == nullptr) {
    tk::result("RG-ENG2", false, "editeur indisponible");
    return;
  }
  rig.blocks(94, false);  // 0,5 s de son, comme le banc GC-01 (patch par défaut)
  rig.m->showSubTab(2, 2);  // ENG-2 : MODULATION
  rig.m->refreshLayout();
  rig.m->refreshNow();
  auto* mt = findMatrixToolG(*rig.m);
  if (mt == nullptr) {
    tk::result("RG-ENG2", false, "outil MODULATION introuvable");
    return;
  }
  mt->setView(0);
  rig.m->refreshLayout();
  rig.m->refreshNow();
  auto& nv = mt->neuralView();
  std::vector<std::string> bad;
  juce::String info;

  // (a) rendu complet répété sans changement : image activée puis désactivée, 3 + 20 rendus à l'échelle 2
  const int req0 = nv.repaintRequests();
  auto series = [&](bool on, int& builds, int& blits) {
    nv.setImageCache(on);
    const int b0 = nv.imageBuilds(), l0 = nv.imageBlits();
    std::vector<double> t;
    for (int k = 0; k < 23; ++k) {
      double ms = 0.0;
      (void)renderHostG(rig, 2.0f, &ms);
      if (k >= 3) t.push_back(ms);
    }
    builds = nv.imageBuilds() - b0;
    blits = nv.imageBlits() - l0;
    return median(t);
  };
  int bOn = 0, lOn = 0, bOff = 0, lOff = 0;
  const double medOn = series(true, bOn, lOn);
  const double medOff = series(false, bOff, lOff);
  const bool still = nv.repaintRequests() == req0;
  const double ratio = medOff > 0.0 ? medOn / medOff : 99.0;
  if (!(bOn == 1 && lOn == 21 && bOff == 0 && lOff == 0 && still))
    bad.push_back("(a) image activee : " + std::to_string(bOn) + " image(s) faite(s), " + std::to_string(lOn) + " pose(s) (attendu 1 et 21) ; desactivee : " + std::to_string(bOff) +
                  " et " + std::to_string(lOff) + " ; scene inchangee " + (still ? "oui" : "NON"));
  nv.setImageCache(true);
  (void)renderHostG(rig, 2.0f, nullptr);
  (void)renderHostG(rig, 2.0f, nullptr);
  const auto imgSize = nv.imageZone(), canvas = nv.imageCanvas();
  const double mb = static_cast<double>(imgSize.getWidth()) * imgSize.getHeight() * 4.0 / (1024.0 * 1024.0);
  const double mbCanvas = static_cast<double>(canvas.getWidth()) * canvas.getHeight() * 4.0 / (1024.0 * 1024.0);

  // (b) identité pixel pour pixel : vues NEURAL de FM, CROSS et MODULATION, échelles 1 et 2 ; zoom 75 % (information)
  int compared = 0, diffPixels = 0, zoomPixels = 0, zoomMax = 0, zoomBuilds = 0, zoomBlits = 0;
  const char* names[3] = {"FM", "CROSS", "MODULATION"};
  for (int tab = 0; tab < 3; ++tab) {
    rig.m->showSubTab(2, tab);
    rig.m->refreshLayout();
    rig.m->refreshNow();
    auto* v = shownNeuralG(*rig.m);
    if (v == nullptr) {
      bad.push_back(std::string("(b) vue NEURAL ") + names[tab] + " introuvable");
      continue;
    }
    for (const float scale : {1.0f, 2.0f}) {
      v->setImageCache(true);
      const int b0 = v->imageBuilds(), l0 = v->imageBlits();
      const auto first = renderHostG(rig, scale, nullptr);
      const auto built = renderHostG(rig, scale, nullptr);
      const auto posed = renderHostG(rig, scale, nullptr);
      const bool used = v->imageBuilds() - b0 == 1 && v->imageBlits() - l0 == 1;
      v->setImageCache(false);
      const auto direct = renderHostG(rig, scale, nullptr);
      int m1 = 0, m2 = 0, m3 = 0;
      const int d1 = pixelDiffG(built, direct, m1), d2 = pixelDiffG(posed, direct, m2), d3 = pixelDiffG(first, direct, m3);
      compared += 3;
      diffPixels += std::abs(d1) + std::abs(d2) + std::abs(d3);
      if (!used || d1 != 0 || d2 != 0 || d3 != 0)
        bad.push_back(std::string("(b) ") + names[tab] + " x" + std::to_string(static_cast<int>(scale)) + " : image " + (used ? "utilisee" : "NON utilisee") + ", pixels differents " +
                      std::to_string(d1) + " (rendu qui la fait), " + std::to_string(d2) + " (rendu pose), " + std::to_string(d3) + " (premier rendu), ecart max " +
                      std::to_string(std::max({m1, m2, m3})));
      v->setImageCache(true);
    }
    // zoom 75 % (échelle physique 1,5) : écart relevé, non jugé
    rig.m->setZoomPercent(75);
    rig.m->refreshLayout();
    rig.m->refreshNow();
    if (auto* z = shownNeuralG(*rig.m)) {
      z->setImageCache(true);
      const int b0 = z->imageBuilds(), l0 = z->imageBlits();
      (void)renderHostG(rig, 2.0f, nullptr);
      (void)renderHostG(rig, 2.0f, nullptr);
      const auto posed = renderHostG(rig, 2.0f, nullptr);
      zoomBuilds += z->imageBuilds() - b0;
      zoomBlits += z->imageBlits() - l0;
      z->setImageCache(false);
      const auto direct = renderHostG(rig, 2.0f, nullptr);
      int mx = 0;
      zoomPixels += std::abs(pixelDiffG(posed, direct, mx));
      zoomMax = std::max(zoomMax, mx);
      z->setImageCache(true);
    }
    rig.m->setZoomPercent(100);
    rig.m->refreshLayout();
    rig.m->refreshNow();
  }

  // (c) scène changée à chaque rafraîchissement : aucune image faite ; coût d'un rafraîchissement de la vue (zone de la vue,
  // échelle 2), image autorisée et désactivée en alternance ; coût du dessin qui fait l'image (information)
  rig.m->showSubTab(2, 2);
  rig.m->refreshLayout();
  rig.m->refreshNow();
  nv.releaseMountCache();
  const auto area = rig.host.getLocalArea(&nv, nv.getLocalBounds());
  const int bC = nv.imageBuilds();
  bool heldDuring = false;
  std::vector<double> tOn, tOff;
  for (int k = 0; k < 23; ++k) {
    double a = 0.0, b = 0.0;
    nv.setImageCache(true);
    nv.setScene(sbd::r2::net::Scene(nv.scene()));
    (void)renderHostG(rig, 2.0f, &a, area);
    heldDuring = heldDuring || nv.holdsMountCache();
    nv.setImageCache(false);
    nv.setScene(sbd::r2::net::Scene(nv.scene()));
    (void)renderHostG(rig, 2.0f, &b, area);
    if (k >= 3) {
      tOn.push_back(a);
      tOff.push_back(b);
    }
  }
  const bool noImage = nv.imageBuilds() == bC && !heldDuring;
  const double ratioC = median(tOff) > 0.0 ? median(tOn) / median(tOff) : 99.0;
  if (!noImage) bad.push_back("(c) image faite alors que la scene change a chaque rafraichissement");
  std::vector<double> tDirect, tBuild;
  for (int k = 0; k < 13; ++k) {
    double a = 0.0, b = 0.0;
    nv.setImageCache(true);
    nv.setScene(sbd::r2::net::Scene(nv.scene()));
    (void)renderHostG(rig, 2.0f, &a, area);  // scène nouvelle : dessin direct
    (void)renderHostG(rig, 2.0f, &b, area);  // même scène : dessin dans l'image, puis copie
    if (k >= 3) {
      tDirect.push_back(a);
      tBuild.push_back(b);
    }
  }
  const double ratioBuild = median(tDirect) > 0.0 ? median(tBuild) / median(tDirect) : 99.0;

  // (d) image rendue quand la vue est masquée ; au plus une image gardée parmi les trois vues NEURAL
  int maxHeld = 0;
  std::string hide;
  const auto twice = [&] {
    (void)renderHostG(rig, 2.0f, nullptr);
    (void)renderHostG(rig, 2.0f, nullptr);
    maxHeld = std::max(maxHeld, heldNeuralG(*rig.m));
  };
  nv.setImageCache(true);
  twice();
  const bool heldA = nv.holdsMountCache();
  mt->setView(1);
  const bool relTable = !nv.holdsMountCache();
  mt->setView(0);
  rig.m->refreshLayout();
  twice();
  const bool heldB = nv.holdsMountCache();
  rig.m->showSubTab(2, 0);
  rig.m->refreshLayout();
  const bool relTool = !nv.holdsMountCache();
  rig.m->refreshNow();
  twice();
  rig.m->showSubTab(2, 1);
  rig.m->refreshLayout();
  rig.m->refreshNow();
  twice();
  const bool heldOther = heldNeuralG(*rig.m) == 1;
  rig.m->showSpace(0);
  rig.m->refreshLayout();
  const bool relSpace = heldNeuralG(*rig.m) == 0;
  const bool hideOk = heldA && relTable && heldB && relTool && heldOther && relSpace && maxHeld <= 1;
  if (!hideOk)
    bad.push_back(std::string("(d) image gardee ") + (heldA && heldB ? "oui" : "NON") + ", rendue en TABLE " + (relTable ? "oui" : "NON") + ", a l'outil suivant " + (relTool ? "oui" : "NON") +
                  ", gardee par l'outil affiche " + (heldOther ? "oui" : "NON") + ", rendue a l'espace suivant " + (relSpace ? "oui" : "NON") + ", au plus une a la fois " +
                  (maxHeld <= 1 ? "oui" : "NON"));

#if JUCE_MAC
  const bool timeOk = ratio <= 0.75 && ratioC <= 1.10;
  const char* platform = "macOS : verdict";
#else
  const bool timeOk = true;
  const char* platform = "Linux : information (verdict sous macOS)";
#endif
  info << "ENG-2 rendu complet x2 : image " << juce::String(medOn, 2) << " ms, sans image " << juce::String(medOff, 2) << " ms, rapport " << juce::String(ratio, 3)
       << " (seuil 0,75) ; scene changee a chaque rafraichissement : vue " << juce::String(median(tOn), 3) << " ms contre " << juce::String(median(tOff), 3) << " ms, rapport "
       << juce::String(ratioC, 3) << " (seuil 1,10) ; dessin qui fait l'image " << juce::String(median(tBuild), 3) << " ms contre dessin direct " << juce::String(median(tDirect), 3)
       << " ms, rapport " << juce::String(ratioBuild, 3) << " (information) ; zone recopiee " << imgSize.getWidth() << " x " << imgSize.getHeight() << " px a l'echelle 2 ("
       << juce::String(mb, 1) << " Mo), image allouee " << canvas.getWidth() << " x " << canvas.getHeight() << " px (" << juce::String(mbCanvas, 1)
       << " Mo, lignes hors de la zone jamais ecrites) ; zoom 75 % : " << zoomBuilds << " image(s) faite(s), " << zoomBlits << " pose(s), " << zoomPixels << " pixels differents, ecart max " << zoomMax;
  tk::info("RG-ENG2 %s", info.toRawUTF8());
  for (const auto& b : bad) tk::info("RG-ENG2 ecart : %s", b.c_str());
  tk::result("RG-ENG2", bad.empty() && timeOk,
             "[%s] (a) %s ; (b) %d comparaisons (3 vues x echelles 1 et 2 x 3 rendus), %d pixels differents ; (c) aucune image faite %s ; (d) masquage %s ; %d ecart(s)%s%s", platform,
             info.toRawUTF8(), compared, diffPixels, noImage ? "oui" : "NON", hideOk ? "conforme" : "ECART", static_cast<int>(bad.size()), bad.empty() ? "" : " ; premier : ",
             bad.empty() ? "" : bad.front().c_str());
}
