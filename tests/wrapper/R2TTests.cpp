#include "ui/day/DayStyle.h"
#include <cstdlib>
// SUBDESTRUCKT — R2-T : PERFORMANCE, troisième version (maquette n° 1, version 4, validée le 2026-12-05 à 22 h 13).
// Critères écrits avant mesure : docs/ARCH-UI-04-R2/T-PERFORMANCE-3/CAHIER-DES-CHARGES.md §8.
//  RT-CTL-01   composition : table du §2, commandes contextuelles, geste hôte, valeur, Undo, noms hôtes
//  RT-CTX-01   réglages du type choisi (§3) : six emplacements, chaque type
//  RT-LAY-01   1440 x 900 et 1920 x 1200 : plaques, commandes, aucune case vide dans les grilles
//  RT-LAY-03   960 x 640 et 1180 x 760 : défilement, tout atteignable
//  RT-SIZE-01  hauteurs de PRISM et CARRIER, cadre XY et pavé carrés
//  RT-MON-01   MONITOR agrandi au double-clic, retour au double-clic
//  RT-PRISM-01 prisme en 3D : gestes, bornes, position, repos
//  RT-CAR-01   CARRIER sans effet stroboscopique
//  RT-MENU-01  menu du clic droit sans identifiant interne (quatre espaces)
//  RT-GRIP-01  plus de poignées de macro dans PERFORMANCE ; poignées de SOUND DESIGN présentes
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/MainEditor.h"
#include "ui/MicroChoice.h"
#include "ui/Monitors.h"
#include "ui/PerfScreens.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

juce::MouseEvent mouseT(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged, int clicks = 1) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, clicks, dragged);
}

struct RigT {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  juce::AudioBuffer<float> buf{2, 256};
  double simMs = 0.0;
  RigT() {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    m->setBounds(0, 0, 1440, 900);
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    m->showSpace(0);
    m->refreshLayout();
  }
  ~RigT() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  template <typename T>
  T* find() {
    T* out = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (out == nullptr) out = dynamic_cast<T*>(&c);
      for (auto* ch : c.getChildren())
        if (out == nullptr) walk(*ch);
    };
    if (m != nullptr && m->currentView() != nullptr) walk(*m->currentView());
    return out;
  }
  void blocks(int n, bool noteOn = false, int note = 48) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      if (noteOn && k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, note, 0.8f), 0);
      p->processBlock(buf, midi);
      simMs += 256.0 * 1000.0 / 48000.0;
    }
  }
  void noteOff(int note) {
    buf.clear();
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOff(1, note), 0);
    p->processBlock(buf, midi);
    simMs += 256.0 * 1000.0 / 48000.0;
  }
  void set(ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  }
  float base(ParamId id) const { return p->parameters().base(idx(id)); }
  void look(int n = 1) {
    for (int k = 0; k < n; ++k) {
      blocks(1);
      m->refreshNow();
    }
  }
};

void walkT(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walkT(*ch, f);
}

std::vector<BoundControl*> boundT(RigT& rig) {
  std::vector<BoundControl*> v;
  if (rig.m != nullptr && rig.m->currentView() != nullptr)
    walkT(*rig.m->currentView(), [&](juce::Component& c) {
      if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) v.push_back(b);
    });
  return v;
}

void sizeT(RigT& rig, int w, int h) {
  rig.host.setBounds(0, 0, w, h);
  rig.m->setBounds(0, 0, w, h);
  rig.m->setZoomPercent(100);
  rig.m->setInspectorOpen(false);
  rig.m->showSpace(0);
  rig.m->refreshLayout();
  for (int k = 0; k < 3; ++k) rig.m->refreshNow();
}

void carrierSelfLoopT(RigT& rig) {  // FM FDBK présent : auto-boucle sur la porteuse de la route interne principale
  int carrier = -1;
  for (const auto& r : rig.p->currentRoutes())
    if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= kNodeOP1 && r.dst <= kNodeOP4 && r.src != r.dst && carrier < 0) carrier = r.dst;
  if (carrier >= 0) rig.p->applyTopology({RouteTable::Op::add(carrier, carrier)});
  rig.blocks(4);
  for (int k = 0; k < 16; ++k) rig.m->refreshNow();  // la vue relit l'état tous les 15 rafraîchissements
}

PerfParts* partsT(RigT& rig) { return rig.m != nullptr ? dynamic_cast<PerfParts*>(rig.m->currentView()) : nullptr; }
juce::Component* partT(RigT& rig, const char* name) {
  if (auto* pp = partsT(rig))
    for (const auto& q : pp->namedParts())
      if (std::string(q.name) == name) return q.comp;
  return nullptr;
}

// table de la composition (cahier des charges §2) : 58 réglages fixes
const std::vector<ParamId>& tableT() {
  using P = ParamId;
  static const std::vector<ParamId> t = {
      P::WtX, P::WtY, P::WtZ, P::WtLevel, P::WtCoarse, P::WtFine, P::WtSync, P::WtChar, P::WtCharMode,
      P::FltWtType, P::FltWtCutoff, P::FltWtRes, P::DstWt1Type, P::DstWt1Mix, P::DstWt1Out,
      P::Macro1, P::Macro2, P::Macro3, P::Macro4,
      P::CrossFwd, P::CrossRev, P::CrossMaster,
      P::FltGlType, P::FltGlCutoff, P::FltGlRes, P::DstGl1Type, P::DstGl1Mix, P::DstGl1Out,
      P::PerfBalance, P::CrossAudioMode, P::CrossAudioAmount, P::OutLimiter, P::OutGain,
      P::FmVolume, P::FmFbMode, P::FmCharMaster,
      P::FltFmType, P::FltFmCutoff, P::FltFmRes, P::DstFm1Type, P::DstFm1Mix, P::DstFm1Out,
      P::Op1Ratio, P::Op1Fine, P::Op1Level, P::Op2Ratio, P::Op2Fine, P::Op2Level, P::Op3Ratio, P::Op3Fine, P::Op3Level, P::Op4Ratio, P::Op4Fine, P::Op4Level,
      P::Op1Wave, P::Op2Wave, P::Op3Wave, P::Op4Wave};
  return t;
}

// réglages du type choisi, référence écrite à partir du cahier des charges (§3), indépendante de la vue
struct Want {
  const char* suffix;  // fin de l'identifiant stable
  const char* caption;
};
std::vector<Want> wantFilter(int t) {
  switch (t) {
    case 2: return {{".comb_fb", "FDBK"}, {".comb_damp", "DAMP"}};
    case 3: return {{".f3_mode", "MODE"}, {".drive", "DRIVE"}};
    case 4: return {{".decay", "DECAY"}, {".bright", "BRIGHT"}};
    case 5: return {{".vowel", "VOWEL"}, {".shift", "SHIFT"}};
    default: return {{".f1_mode", "MODE"}, {".mix", "FLT MIX"}};
  }
}
std::vector<Want> wantDst(int t) {
  switch (t) {
    case 2: return {{".d1.bits", "BITS"}, {".d1.rate", "RATE"}, {".d1.jitter", "JITTER"}};
    case 3: return {{".y1.transient", "TRANS"}, {".y1.thresh", "THRESH"}, {".y1.ratio", "RATIO"}};
    case 4: return {{".s1.mode", "MODE"}, {".s1.freq", "FREQ"}, {".s1.shift", "SHIFT"}};
    case 5: return {{".n2.fb", "FDBK"}, {".n2.delay", "DLY"}, {".n2.selfosc", "SELF OSC"}};
    case 6: return {{".d2.size", "SIZE"}, {".d2.speed", "SPEED"}, {".d2.freeze", "FREEZE"}};
    case 7: return {{".y2.depth", "DEPTH"}, {".y2.sens", "SENS"}, {".y2.release", "REL"}};
    case 8: return {{".s2.freeze", "FREEZE"}, {".s2.blur", "BLUR"}, {".s2.shift", "SHIFT"}};
    default: return {{".n1.drive", "DRIVE"}, {".n1.fold", "FOLD"}, {".n1.sym", "SYM"}};
  }
}
bool endsWith(const std::string& s, const std::string& e) { return s.size() >= e.size() && s.compare(s.size() - e.size(), e.size(), e) == 0; }

// les commandes qu'une plaque montre, rangées par place (lecture : rangée par rangée, de gauche à droite)
std::vector<BoundControl*> inPlate(RigT& rig, juce::Component* plate) {
  std::vector<BoundControl*> v;
  for (auto* b : boundT(rig))
    if (plate != nullptr && plate->isParentOf(&b->asComponent())) v.push_back(b);
  std::sort(v.begin(), v.end(), [](BoundControl* a, BoundControl* b) {
    const auto ra = a->asComponent().getBoundsInParent(), rb = b->asComponent().getBoundsInParent();
    return ra.getY() / 20 != rb.getY() / 20 ? ra.getY() < rb.getY() : ra.getX() < rb.getX();
  });
  return v;
}

// ---------------------------------------------------------------- RT-CTL-01
struct GestT : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0, open = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override {
    if (starting) ++begins, ++open;
    else ++ends, --open;
  }
};

void testCtlT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-CTL-01", false, "editeur indisponible");
    return;
  }
  sizeT(rig, 1440, 900);
  const int initControls = static_cast<int>(boundT(rig).size());
  carrierSelfLoopT(rig);
  auto ctl = boundT(rig);
  int missing = 0, twice = 0, foreign = 0, routes = 0, modType = 0, typeCells = 0;
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  std::vector<int> seen(static_cast<size_t>(kNumParams), 0);
  for (auto* b : ctl) ++seen[static_cast<size_t>(idx(b->boundId()))];
  for (const auto id : tableT()) {
    const int n = seen[static_cast<size_t>(idx(id))];
    if (n == 0) ++missing, note(std::string("absent : ") + paramSpec(id).stableId);
    if (n > 1) ++twice, note(std::string("deux fois : ") + paramSpec(id).stableId);
  }
  const auto inBlock = [](ParamId id, ParamId type, int count) { return idx(id) > idx(type) && idx(id) < idx(type) + count; };
  for (auto* b : ctl) {
    const auto id = b->boundId();
    if (std::find(tableT().begin(), tableT().end(), id) != tableT().end()) continue;
    const std::string sid = paramSpec(id).stableId;
    if (sid.rfind("fm.op", 0) == 0 && endsWith(sid, ".depth")) ++routes;  // FM INDEX, FM FDBK
    else if (sid.rfind("op", 0) == 0 && endsWith(sid, ".mode")) ++modType;
    else if (inBlock(id, ParamId::FltWtType, static_cast<int>(FltOff::Count)) || inBlock(id, ParamId::FltFmType, static_cast<int>(FltOff::Count)) ||
             inBlock(id, ParamId::FltGlType, static_cast<int>(FltOff::Count)) || inBlock(id, ParamId::DstWt1Type, static_cast<int>(DstOff::Count)) ||
             inBlock(id, ParamId::DstFm1Type, static_cast<int>(DstOff::Count)) || inBlock(id, ParamId::DstGl1Type, static_cast<int>(DstOff::Count)))
      ++typeCells;
    else
      ++foreign, note("hors table : " + sid);
  }
  int gestures = 0, value = 0, undo = 0, tested = 0, locked = 0, lockedBad = 0;
  for (auto* b : ctl) {
    const auto id = b->boundId();
    const auto& sp = paramSpec(id);
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)]);
    if (hp == nullptr) {
      ++value, note(std::string("sans parametre hote : ") + sp.stableId);
      continue;
    }
    ++tested;
    const float before = rig.base(id);
    float target;
    if (sp.type == ParamType::Choice || sp.type == ParamType::Bool || sp.type == ParamType::Int) {
      target = before + 1.0f <= sp.maxValue ? before + 1.0f : before - 1.0f;
    } else {
      const float lo = sp.minValue + 0.3f * (sp.maxValue - sp.minValue), hi = sp.minValue + 0.7f * (sp.maxValue - sp.minValue);
      target = std::abs(before - lo) > std::abs(before - hi) ? lo : hi;
    }
    // Adaptation declaree (decision du proprietaire du 2026-12-08 : « Tous les potards off doivent etre dans cette position
    // avec impossibilite de tourner le potard ») : un potard OFF ne doit ni ouvrir de geste hote ni changer de valeur ;
    // il est verifie dans ce sens, sans Undo.
    if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent()); cc != nullptr && !cc->isValueEditable()) {
      ++locked;
      GestT g0;
      hp->addListener(&g0);
      b->userSet(target);
      hp->removeListener(&g0);
      rig.blocks(1);
      if (g0.begins != 0 || g0.ends != 0 || std::abs(rig.base(id) - before) > 1e-6f) ++lockedBad, note(std::string("potard OFF modifie : ") + sp.stableId);
      continue;
    }
    GestT g;
    hp->addListener(&g);
    b->userSet(target);
    hp->removeListener(&g);
    rig.blocks(1);
    const float now = rig.base(id), hostV = hp->convertFrom0to1(hp->getValue());
    const float tol = std::max(1e-4f, 2e-3f * (sp.maxValue - sp.minValue));
    if (g.begins != 1 || g.ends != 1 || g.open != 0) ++gestures, note(std::string("geste : ") + sp.stableId + " " + std::to_string(g.begins) + "/" + std::to_string(g.ends));
    if (std::abs(now - target) > tol || std::abs(hostV - now) > tol || std::abs(b->shownBase() - now) > tol || std::abs(now - before) < tol)
      ++value, note(std::string("valeur : ") + sp.stableId + " cible " + std::to_string(target) + " pont " + std::to_string(now) + " hote " + std::to_string(hostV) + " commande " +
                    std::to_string(b->shownBase()));
    const bool u = rig.p->undo();
    rig.blocks(1);
    if (!u || std::abs(rig.base(id) - before) > tol) ++undo, note(std::string("undo : ") + sp.stableId + " rend " + std::to_string(rig.base(id)) + " au lieu de " + std::to_string(before));
  }
  int names = 0;
  {
    SubdestrucktProcessor ref;
    const auto& a = rig.p->getParameters();
    const auto& r = ref.getParameters();
    names += a.size() == r.size() ? 0 : 1;
    for (int k = 0; k < std::min(a.size(), r.size()); ++k) {
      auto* x = dynamic_cast<juce::AudioProcessorParameterWithID*>(a[k]);
      auto* y = dynamic_cast<juce::AudioProcessorParameterWithID*>(r[k]);
      if (x == nullptr || y == nullptr || x->paramID != y->paramID || x->getName(128) != y->getName(128)) ++names;
    }
  }
  const int total = static_cast<int>(ctl.size());
  const bool ok = total == 76 && initControls == 75 && missing == 0 && twice == 0 && foreign == 0 && routes == 2 && modType == 1 && typeCells == 15 && tested == 76 &&
                  gestures == 0 && value == 0 && undo == 0 && names == 0 && lockedBad == 0;
  TK_CHECK(ok);
  tk::result("RT-CTL-01", ok,
             "PERFORMANCE a 1440 x 900 : %d commandes liees avec FM FDBK (76 attendues ; %d sur le patch initial, 75 attendues) ; table de 58 reglages : absents %d, en double %d ; "
             "contextuelles : routes FM %d (2), MOD TYPE %d (1), reglages du type %d (15) ; hors table %d ; sur %d commandes : geste hote autre qu'un debut et une fin %d, "
             "valeur differente entre commande, pont et hote %d, Undo qui ne rend pas la valeur %d ; dont potards OFF verrouilles %d, modifies %d ; noms hotes ou identifiants differents d'un processeur sans editeur %d%s%s",
             total, initControls, missing, twice, routes, modType, typeCells, foreign, tested, gestures, value, undo, locked, lockedBad, names, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RT-CTX-01
void testCtxT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-CTX-01", false, "editeur indisponible");
    return;
  }
  sizeT(rig, 1440, 900);
  using P = ParamId;
  const struct {
    const char* plate;
    P fType, dType;
  } chains[3] = {{"WT", P::FltWtType, P::DstWt1Type}, {"FM", P::FltFmType, P::DstFm1Type}, {"Global", P::FltGlType, P::DstGl1Type}};
  int extraCases = 0, extraCells = 0;
  int cases = 0, cells = 0, wrongParam = 0, wrongCaption = 0, wrongRule = 0, wrongValue = 0;
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (const auto& ch : chains) {
    auto* plate = partT(rig, ch.plate);
    for (int pass = 0; pass < 2; ++pass) {
      const bool filter = pass == 0;
      const P type = filter ? ch.fType : ch.dType;
      const int n = choiceCount(type);
      for (int t = 0; t < n; ++t) {
        rig.set(type, static_cast<float>(t));
        rig.look(2);
        const bool formant = filter && t == 5;
        if (formant) ++extraCases;
        else ++cases;
        const auto want = filter ? wantFilter(t) : wantDst(t);
        const auto used = filter ? filterParamsFor(type, t) : destructionParamsFor(type, t);
        // cases du type : commandes de la plaque liées au bloc de l'emplacement, hors réglages fixes
        std::vector<BoundControl*> got;
        for (auto* b : inPlate(rig, plate)) {
          const auto id = b->boundId();
          if (formant && idx(id) >= 782 && idx(id) < 788) {
            got.push_back(b);
            continue;
          }
          const int off = idx(id) - idx(type);
          const int count = filter ? static_cast<int>(FltOff::Count) : static_cast<int>(DstOff::Count);
          if (off <= 0 || off >= count) continue;
          if (filter && (off == static_cast<int>(FltOff::Cutoff) || off == static_cast<int>(FltOff::Res))) continue;
          if (!filter && (off == static_cast<int>(DstOff::Mix) || off == static_cast<int>(DstOff::Out))) continue;
          got.push_back(b);
        }
        const std::string tag = std::string(ch.plate) + (filter ? " filtre " : " distorsion ") + std::to_string(t);
        if (got.size() != want.size()) {
          ++wrongParam, note(tag + " : " + std::to_string(got.size()) + " case(s) au lieu de " + std::to_string(want.size()));
          continue;
        }
        for (size_t k = 0; k < want.size(); ++k) {
          if (formant) ++extraCells;
          else ++cells;
          auto* b = got[k];
          if (formant) {
            const int firstId = type == P::FltWtType ? 782 : type == P::FltFmType ? 784 : 786;
            if (idx(b->boundId()) != firstId + static_cast<int>(k))
              ++wrongParam, note(tag + " : paire VOWEL / SHIFT incorrecte");
          }
          const std::string sid = paramSpec(b->boundId()).stableId;
          if (!endsWith(sid, want[k].suffix)) ++wrongParam, note(tag + " : " + sid + " au lieu de *" + want[k].suffix);
          if (b->labelShown() != juce::String(want[k].caption)) ++wrongCaption, note(tag + " : libelle " + b->labelShown().toStdString() + " au lieu de " + want[k].caption);
          if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent())) {
            const bool active = std::find(used.begin(), used.end(), b->boundId()) != used.end();
            if (cc->inactive() == active) ++wrongRule, note(tag + " : disponibilite de " + sid);
          }
          // la case règle son paramètre
          const auto& sp = paramSpec(b->boundId());
          const float before = rig.base(b->boundId());
          const float target = (sp.type == ParamType::Float) ? sp.minValue + 0.4f * (sp.maxValue - sp.minValue) : (before + 1.0f <= sp.maxValue ? before + 1.0f : before - 1.0f);
          // Adaptation declaree (decision du 2026-12-08, potards OFF verrouilles) : une case OFF garde sa valeur
          const auto* lockCc = dynamic_cast<ContinuousControl*>(&b->asComponent());
          const bool lockedCell = lockCc != nullptr && !lockCc->isValueEditable();
          b->userSet(target);
          rig.blocks(1);
          const float gotV = rig.base(b->boundId());
          if (lockedCell ? std::abs(gotV - before) > 1e-6f : std::abs(gotV - target) > std::max(1e-4f, 2e-3f * (sp.maxValue - sp.minValue)))
            ++wrongValue, note(tag + " : valeur de " + sid);
          b->userSet(before);
          rig.blocks(1);
        }
      }
      rig.set(type, 0.0f);
      rig.look(2);
    }
  }
  const bool ok = cases == 3 * (5 + 9) && cells == 3 * (5 * 2 + 9 * 3) &&
                  extraCases == 3 && extraCells == 6 && cases + extraCases == 45 && cells + extraCells == 117 &&
                  wrongParam == 0 && wrongCaption == 0 && wrongRule == 0 && wrongValue == 0;
  TK_CHECK(ok);
  tk::result("RT-CTX-01", ok,
             "reglages du type choisi, 6 emplacements : %d types parcourus (45 attendus), %d cases (117 attendues), historiques %d/%d, Formant %d/%d ; reglage autre que le cahier des charges %d, libelle %d, "
             "capuchon rouge contraire a la regle de SOUND DESIGN %d, case qui ne regle pas son parametre %d%s%s",
             cases + extraCases, cells + extraCells, cases, cells, extraCases, extraCells, wrongParam, wrongCaption, wrongRule, wrongValue, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RT-LAY-01 et RT-LAY-03
const char* const kPlatesT[] = {"Prism", "WT", "Macros", "Core", "Monitor", "Global", "Mix", "Output", "FM wave", "FM", "Operators"};

// aucune case vide : dans chaque bande d'une rangée (74 px), aucun trou où tiendrait une case NEXUS Micro (64 px) entre
// deux éléments, ni au bout de la rangée (64 px et l'écart de la grille, 72 px, jusqu'au bord du contenu de la plaque).
// Précision de mesure déclarée (T-REPRISES-DES-BANCS.csv) : la première mesure (26 et 24 px) était plus stricte que la
// règle « aucune case vide » et ne tenait pas à 1920 x 1200, où les cases s'écartent pour occuper la largeur.
int holesT(juce::Component* plate, std::string& first, const std::string& cfg, const char* name) {
  int bad = 0;
  if (plate == nullptr) return 1;
  auto* pl = dynamic_cast<Plate*>(plate);
  if (pl == nullptr) return 1;
  const auto content = pl->content();
  std::vector<juce::Rectangle<int>> items;
  for (auto* ch : plate->getChildren())
    if (ch->isVisible() && !ch->getBounds().isEmpty() && dynamic_cast<juce::Label*>(ch) == nullptr) items.push_back(ch->getBounds());
  for (int y = content.getY(); y + tok::nexusMicro.h <= content.getBottom() + 1; y += tok::nexusMicro.h + tok::gap) {
    const juce::Rectangle<int> band(content.getX(), y + 10, content.getWidth(), tok::nexusMicro.h - 20);
    std::vector<juce::Rectangle<int>> row;
    for (const auto& r : items)
      if (r.intersects(band)) row.push_back(r);
    if (row.empty()) {
      ++bad;
      if (first.empty()) first = cfg + " " + name + " : rangee vide a y " + std::to_string(y);
      continue;
    }
    std::sort(row.begin(), row.end(), [](const auto& a, const auto& b) { return a.getX() < b.getX(); });
    int right = row.front().getRight();
    for (size_t k = 1; k < row.size(); ++k) {
      if (row[k].getX() - right >= tok::nexusMicro.w) {
        ++bad;
        if (first.empty()) first = cfg + " " + name + " : trou de " + std::to_string(row[k].getX() - right) + " px";
      }
      right = std::max(right, row[k].getRight());
    }
    if (row.front().getX() - content.getX() >= tok::nexusMicro.w + tok::gap || content.getRight() - right >= tok::nexusMicro.w + tok::gap) {
      ++bad;
      if (first.empty()) first = cfg + " " + name + " : rangee courte (" + std::to_string(row.front().getX() - content.getX()) + " / " + std::to_string(content.getRight() - right) + " px des bords)";
    }
  }
  return bad;
}

void testLayoutT() {
  {
    RigT rig;
    int plates = 0, overlap = 0, outside = 0, scroll = 0, ctl = 0, hidden = 0, ctlOverlap = 0, holes = 0, empty = 0;
    std::string first;
    const auto note = [&](const std::string& t) {
      if (first.empty()) first = t;
    };
    if (rig.m != nullptr) {
      carrierSelfLoopT(rig);
      for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}}) {
        sizeT(rig, sz.x, sz.y);
        for (int k = 0; k < 16; ++k) rig.m->refreshNow();
        const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y);
        auto* view = rig.m->currentView();
        auto& vp = rig.m->viewport();
        if (vp.canScrollVertically() || vp.canScrollHorizontally()) ++scroll, note(cfg + " defilement");
        std::vector<std::pair<std::string, juce::Rectangle<int>>> pl;
        for (const char* n : kPlatesT) {
          auto* c = partT(rig, n);
          if (c == nullptr) {
            ++outside, note(cfg + " plaque absente : " + n);
            continue;
          }
          ++plates;
          const auto r = view->getLocalArea(c, c->getLocalBounds());
          if (!c->isShowing() || !view->getLocalBounds().contains(r) || r.isEmpty()) ++outside, note(cfg + " plaque hors vue : " + n);
          // clause reprise de RK-LAY-01 (retiré par R2-T, T-RETIRED-CRITERIA.csv) : aucune plaque vide
          int shownKids = 0;
          for (auto* ch : c->getChildren()) shownKids += ch->isShowing() && !ch->getBounds().isEmpty() ? 1 : 0;
          if (shownKids == 0) ++empty, note(cfg + " plaque vide : " + n);
          pl.push_back({n, r});
        }
        for (size_t a = 0; a < pl.size(); ++a)
          for (size_t b = a + 1; b < pl.size(); ++b)
            if (pl[a].second.intersects(pl[b].second)) ++overlap, note(cfg + " chevauchement " + pl[a].first + " / " + pl[b].first);
        const auto vis = view->getLocalArea(&vp, vp.getLocalBounds());
        std::vector<juce::Rectangle<int>> boxes;
        for (auto* b : boundT(rig)) {
          ++ctl;
          auto& c = b->asComponent();
          const auto r = view->getLocalArea(&c, c.getLocalBounds());
          boxes.push_back(r);
          if (!vis.contains(r)) ++hidden, note(cfg + " commande hors de la zone visible : " + std::string(paramSpec(b->boundId()).stableId));
        }
        for (size_t a = 0; a < boxes.size(); ++a)
          for (size_t c = a + 1; c < boxes.size(); ++c)
            if (boxes[a].intersects(boxes[c])) ++ctlOverlap, note(cfg + " chevauchement de commandes");
        for (const char* n : {"WT", "Global", "FM", "Operators"}) holes += holesT(partT(rig, n), first, cfg, n);
      }
    }
    const bool ok = rig.m != nullptr && plates == 2 * 11 && overlap == 0 && outside == 0 && scroll == 0 && ctl == 2 * 76 && hidden == 0 && ctlOverlap == 0 && holes == 0 &&
                    empty == 0;
    TK_CHECK(ok);
    tk::result("RT-LAY-01", ok,
               "1440 x 900 et 1920 x 1200, Inspector ferme : %d plaques (22 attendues), hors vue ou absentes %d, chevauchements %d, plaques vides %d ; defilement %d ; %d commandes (152 attendues), "
               "hors de la zone visible %d, chevauchements de commandes %d ; cases vides dans WAVETABLE, GLOBAL, FM // TONE et OPERATORS %d%s%s",
               plates, outside, overlap, empty, scroll, ctl, hidden, ctlOverlap, holes, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  {
    RigT rig;
    int ctl = 0, unreachable = 0, overlap = 0, scrolls = 0;
    std::string first;
    if (rig.m != nullptr) {
      carrierSelfLoopT(rig);
      for (const juce::Point<int> sz : {juce::Point<int>{960, 640}, {1180, 760}}) {
        sizeT(rig, sz.x, sz.y);
        for (int k = 0; k < 16; ++k) rig.m->refreshNow();
        const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y);
        auto* view = rig.m->currentView();
        auto& vp = rig.m->viewport();
        scrolls += vp.canScrollVertically() || vp.canScrollHorizontally() ? 1 : 0;
        std::vector<juce::Rectangle<int>> boxes;
        for (auto* b : boundT(rig)) {
          ++ctl;
          auto& c = b->asComponent();
          const auto r = view->getLocalArea(&c, c.getLocalBounds());
          boxes.push_back(r);
          vp.setViewPosition(std::max(0, r.getX() - 8), std::max(0, r.getY() - 8));
          const auto vis = juce::Rectangle<int>(vp.getViewPositionX(), vp.getViewPositionY(), vp.getViewWidth(), vp.getViewHeight());
          if (!view->getLocalBounds().contains(r) || !vis.contains(r)) {
            ++unreachable;
            if (first.empty()) first = cfg + " " + paramSpec(b->boundId()).stableId;
          }
        }
        vp.setViewPosition(0, 0);
        for (size_t a = 0; a < boxes.size(); ++a)
          for (size_t c = a + 1; c < boxes.size(); ++c)
            if (boxes[a].intersects(boxes[c])) {
              ++overlap;
              if (first.empty()) first = cfg + " chevauchement de commandes";
            }
      }
    }
    const bool ok = rig.m != nullptr && ctl == 2 * 76 && unreachable == 0 && overlap == 0 && scrolls == 2;
    TK_CHECK(ok);
    tk::result("RT-LAY-03", ok,
               "960 x 640 et 1180 x 760 (regle : defilement, decision du proprietaire) : %d commandes (152 attendues), inatteignables par defilement %d, chevauchements %d ; "
               "defilement present %d / 2%s%s",
               ctl, unreachable, overlap, scrolls, first.empty() ? "" : " ; premier : ", first.c_str());
  }
}

// ---------------------------------------------------------------- RT-SIZE-01
void testSizeT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-SIZE-01", false, "editeur indisponible");
    return;
  }
  sizeT(rig, 1440, 900);
  auto* prism = partT(rig, "Prism");
  auto* wave = partT(rig, "FM wave");
  auto* xy = rig.find<XyScope>();
  const int hp = prism != nullptr ? prism->getHeight() : -1, hw = wave != nullptr ? wave->getHeight() : -1;
  const int xw = xy != nullptr ? xy->getWidth() : -1, xh = xy != nullptr ? xy->getHeight() : -1;
  const auto pad = xy != nullptr ? xy->plotBox() : juce::Rectangle<float>();
  // Hauteur attendue : 240 px depuis le bandeau compacté, décision du propriétaire du 2026-12-13 à 14 h 23 (« A — Garder
  // 240 px » ; 232 px avant le bandeau compacté) ; tolérance inchangée
  const bool ok = hp == hw && std::abs(hp - 240) <= 2 && std::abs(xw - xh) <= 1 && xw >= 238 && std::abs(pad.getWidth() - pad.getHeight()) <= 1.0f && pad.getWidth() >= 150.0f;
  TK_CHECK(ok);
  tk::result("RT-SIZE-01", ok,
             "1440 x 900 : PRISM %d px, CARRIER %d px (egales, 240 +- 2, decision du 2026-12-13 ; 194 avant R2-T, soit x%.3f) ; cadre XY %d x %d (carre, >= 238) ; pave %.1f x %.1f (carre, >= 150)", hp, hw,
             hp / 194.0, xw, xh, pad.getWidth(), pad.getHeight());
}

// ---------------------------------------------------------------- RT-MON-01
void testMonitorT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-MON-01", false, "editeur indisponible");
    return;
  }
  sizeT(rig, 1440, 900);
  auto* view = rig.m->currentView();
  auto* core = partT(rig, "Core");
  auto* mon = partT(rig, "Monitor");
  auto* panel = dynamic_cast<MonitorPanel*>(partT(rig, "Monitor panel"));
  if (view == nullptr || core == nullptr || mon == nullptr || panel == nullptr) {
    tk::result("RT-MON-01", false, "MONITOR introuvable");
    return;
  }
  const auto r0 = mon->getBounds(), c0 = core->getBounds();
  auto& disp = panel->display();
  const auto pt = disp.getLocalBounds().getCentre().toFloat();
  // un clic simple : rien ne change
  view->mouseDown(mouseT(disp, pt, pt, false, false, 1));
  view->mouseUp(mouseT(disp, pt, pt, false, false, 1));
  rig.look(2);
  const bool single = mon->getBounds() == r0 && core->isVisible();
  // double-clic : agrandi à la place de SYMBIOTIC CORE
  view->mouseDoubleClick(mouseT(disp, pt, pt, false, false, 2));
  rig.look(2);
  const auto r1 = mon->getBounds();
  const bool big = r1 == c0.getUnion(r0) && !core->isVisible() && r1.getHeight() >= 3.4 * r0.getHeight();
  const double ratio = static_cast<double>(r1.getHeight()) / std::max(1, r0.getHeight());
  // nouveau double-clic : retour exact
  view->mouseDoubleClick(mouseT(disp, pt, pt, false, false, 2));
  rig.look(2);
  const bool back = mon->getBounds() == r0 && core->isVisible() && core->getBounds() == c0;
  const bool ok = single && big && back;
  TK_CHECK(ok);
  tk::result("RT-MON-01", ok,
             "1440 x 900 : clic simple sans effet %d ; double-clic : MONITOR de %d a %d px de haut (x%.2f, >= 3,4), bornes = SYMBIOTIC CORE + MONITOR %d, SYMBIOTIC CORE masque %d ; "
             "double-clic : retour exact %d",
             single ? 1 : 0, r0.getHeight(), r1.getHeight(), ratio, r1 == c0.getUnion(r0) ? 1 : 0, core->isVisible() ? 0 : 1, back ? 1 : 0);
}

// ---------------------------------------------------------------- RT-PRISM-01
void testPrismT() {
  RigT rig;
  auto* pr = rig.find<PrismScreen>();
  if (pr == nullptr) {
    tk::result("RT-PRISM-01", false, "prisme introuvable");
    return;
  }
  sizeT(rig, 1440, 900);
  rig.look(10);
  const auto c0 = pr->getLocalBounds().getCentre().toFloat();
  const float y0 = pr->angleDegrees(), p0 = pr->pitchDegrees(), d0 = pr->distance();
  const bool defaults = y0 == PrismScreen::kDefaultAngle && p0 == PrismScreen::kDefaultPitch && d0 == PrismScreen::kDefaultDist;
  // glisser : lacet à l'horizontale, tangage à la verticale, bornés
  int r = pr->repaintsAsked();
  pr->mouseDown(mouseT(*pr, c0, c0, false, false));
  pr->mouseDrag(mouseT(*pr, c0 + juce::Point<float>(50.0f, -25.0f), c0, false, true));
  pr->mouseUp(mouseT(*pr, c0 + juce::Point<float>(50.0f, -25.0f), c0, false, true));
  const bool drag = std::abs(pr->angleDegrees() - (y0 + 30.0f)) < 0.01f && std::abs(pr->pitchDegrees() - (p0 + 10.0f)) < 0.01f && pr->repaintsAsked() - r == 1;
  pr->mouseDown(mouseT(*pr, c0, c0, false, false));
  pr->mouseDrag(mouseT(*pr, c0 + juce::Point<float>(2000.0f, -2000.0f), c0, false, true));
  pr->mouseUp(mouseT(*pr, c0 + juce::Point<float>(2000.0f, -2000.0f), c0, false, true));
  const bool bounds1 = pr->angleDegrees() == PrismScreen::kMaxYaw && pr->pitchDegrees() == PrismScreen::kMaxPitch;
  pr->mouseDown(mouseT(*pr, c0, c0, false, false));
  pr->mouseDrag(mouseT(*pr, c0 + juce::Point<float>(-5000.0f, 5000.0f), c0, false, true));
  pr->mouseUp(mouseT(*pr, c0 + juce::Point<float>(-5000.0f, 5000.0f), c0, false, true));
  const bool bounds2 = pr->angleDegrees() == -PrismScreen::kMaxYaw && pr->pitchDegrees() == 0.0f;
  // molette : la scène s'approche (vers l'écran) ou s'éloigne (vers soi), entre deux bornes
  juce::MouseWheelDetails w{};
  w.deltaX = 0.0f;
  w.deltaY = 0.25f;
  const float dBefore = pr->distance();
  pr->mouseWheelMove(mouseT(*pr, c0, c0, false, false), w);
  const bool closer = pr->distance() < dBefore;
  w.deltaY = -0.5f;
  const float dMid = pr->distance();
  pr->mouseWheelMove(mouseT(*pr, c0, c0, false, false), w);
  const bool farther = pr->distance() > dMid;
  for (int k = 0; k < 40; ++k) pr->mouseWheelMove(mouseT(*pr, c0, c0, false, false), w);
  const bool maxD = pr->distance() == PrismScreen::kMaxDist;
  w.deltaY = 0.5f;
  for (int k = 0; k < 40; ++k) pr->mouseWheelMove(mouseT(*pr, c0, c0, false, false), w);
  const bool minD = pr->distance() == PrismScreen::kMinDist;
  // double-clic : vue de face
  pr->mouseDoubleClick(mouseT(*pr, c0, c0, false, false, 2));
  bool face = pr->angleDegrees() == 0.0f && pr->pitchDegrees() == 0.0f && pr->distance() == PrismScreen::kDefaultDist;
  // de face : une harmonique se projette sur une ligne horizontale à sa valeur nulle (aucune rotation)
  face = face && std::abs(pr->project(0, 8.0f, 0.0f).y - pr->project(PrismModel::kPoints - 1, 8.0f, 0.0f).y) < 0.01f;
  // plan de la position jouée = position jouée
  DisplayPrefs::setReactive(false);
  rig.set(ParamId::WtX, 0.3f);
  rig.look(40);
  const bool position = std::abs(pr->positionShown() - 0.3f) < 1e-3f;
  DisplayPrefs::setReactive(true);
  rig.look(40);
  // repos : aucun repeint sur 30 rafraîchissements
  r = pr->repaintsAsked();
  rig.look(30);
  const int idle = pr->repaintsAsked() - r;
  const bool ok = defaults && drag && bounds1 && bounds2 && closer && farther && maxD && minD && face && position && idle == 0;
  TK_CHECK(ok);
  tk::result("RT-PRISM-01", ok,
             "prisme 3D : vue par defaut (lacet %.0f, tangage %.0f, distance %.1f) %d ; glisser (+50, -25 px) : lacet +30, tangage +10, un repeint %d ; bornes du lacet et du tangage %d / %d ; "
             "molette : plus pres %d, plus loin %d, bornes %d / %d ; double-clic : vue de face %d ; plan = position X jouee %d ; repeints au repos %d (0 attendu)",
             y0, p0, d0, defaults ? 1 : 0, drag ? 1 : 0, bounds1 ? 1 : 0, bounds2 ? 1 : 0, closer ? 1 : 0, farther ? 1 : 0, maxD ? 1 : 0, minD ? 1 : 0, face ? 1 : 0, position ? 1 : 0, idle);
}

// ---------------------------------------------------------------- RT-CAR-01
// décalage (en points) qui rapproche le mieux deux traces (recherche de -20 à +20 points, erreur quadratique)
int shiftT(const FmWaveScreen::Trace& a, const FmWaveScreen::Trace& b) {
  int best = 0;
  double bestE = 1e300;
  for (int s = -20; s <= 20; ++s) {
    double e = 0.0;
    int n = 0;
    for (int j = 25; j < FmWaveScreen::kPoints - 25; ++j) {
      const double d = a.v[static_cast<size_t>(j)] - b.v[static_cast<size_t>(j + s)];
      e += d * d;
      ++n;
    }
    e /= std::max(1, n);
    if (e < bestE) bestE = e, best = s;
  }
  return best;
}

struct CarRun {
  double maxAlphaStep = 0.0, maxScaleStep = 0.0;
  int maxShift = 0, births = 0, locked = 0;
  double noteMs = 1e9;
};

CarRun carRunT(RigT& rig, FmWaveScreen* fw, bool fmIndexZero) {
  CarRun out;
  // son stable (périodique) : modulation croisée coupée (CROSS LVL à 0) ; porteuse seule : routes FM internes à 0
  rig.set(ParamId::CrossMaster, 0.0f);
  if (fmIndexZero)
    for (int i = 0; i < kNumParams; ++i) {
      const std::string sid = paramSpec(i).stableId;
      if (sid.rfind("fm.op", 0) == 0 && endsWith(sid, ".depth")) rig.set(static_cast<ParamId>(i), 0.0f);
    }
  rig.set(ParamId::AmpSustain, 1.0f);
  rig.blocks(1, true, 48);
  rig.m->refreshNow();
  for (int k = 0; k < 190; ++k) rig.look(1);  // ~1 s : régime établi
  std::map<double, float> lastAlpha;
  for (const auto& t : fw->traces()) lastAlpha[t.born] = fw->traceAlpha(t);  // traces déjà nées : leur opacité de départ
  double lastSample = rig.simMs;
  float lastScale = fw->scale();
  double lastBorn = -1.0;
  const FmWaveScreen::Trace* prev = nullptr;
  FmWaveScreen::Trace prevCopy;
  for (int k = 0; k < 750; ++k) {  // 4 s
    rig.look(1);
    if (rig.simMs - lastSample >= FmWaveScreen::kFrameMs) {
      lastSample = rig.simMs;
      std::map<double, float> now;
      for (const auto& t : fw->traces()) {
        const float a = fw->traceAlpha(t);
        now[t.born] = a;
        if (auto it = lastAlpha.find(t.born); it != lastAlpha.end()) out.maxAlphaStep = std::max(out.maxAlphaStep, static_cast<double>(a - it->second));
        else out.maxAlphaStep = std::max(out.maxAlphaStep, static_cast<double>(a));  // naissance : opacité de départ
        if (std::getenv("SBD_R2T_DEBUG") != nullptr && a > 0.3f && lastAlpha.find(t.born) == lastAlpha.end())
          std::fprintf(stderr, "trace nee a %.1f vue a %.1f : opacite %.3f\n", t.born, rig.simMs, a);
      }
      lastAlpha = now;
      out.maxScaleStep = std::max(out.maxScaleStep, static_cast<double>(std::abs(fw->scale() - lastScale) / std::max(1e-6f, lastScale)));
      lastScale = fw->scale();
    }
    if (!fw->traces().empty() && fw->traces().back().born != lastBorn) {
      lastBorn = fw->traces().back().born;
      const auto& t = fw->traces().back();
      ++out.births;
      out.locked += t.zeroLocked ? 1 : 0;
      if (prev != nullptr) out.maxShift = std::max(out.maxShift, std::abs(shiftT(prevCopy, t)));
      if (std::getenv("SBD_R2T_DEBUG") != nullptr && out.births <= 4) {
        std::fprintf(stderr, "naissance %d a %.1f ms, debut %.2f, cale %d, decalage %d :", out.births, t.born, t.start, t.zeroLocked ? 1 : 0, prev != nullptr ? shiftT(prevCopy, t) : 0);
        for (int j = 0; j < 12; ++j) std::fprintf(stderr, " %.3f", t.v[static_cast<size_t>(j * 8)]);
        std::fprintf(stderr, "\n");
      }
      prevCopy = t;
      prev = &prevCopy;
    }
  }
  // changement de note : une trace de la nouvelle note naît en moins de 200 ms
  rig.noteOff(48);
  const double t0 = rig.simMs;
  rig.blocks(1, true, 55);
  const float hz0 = rig.p->telemetry().noteHz.load();
  (void)hz0;
  double born = -1.0;
  for (int k = 0; k < 80 && born < 0.0; ++k) {
    rig.m->refreshNow();
    if (!fw->traces().empty() && fw->traces().back().born > t0) born = fw->traces().back().born;
    rig.blocks(1);
  }
  out.noteMs = born >= 0.0 ? born - t0 : 1e9;
  rig.noteOff(55);
  rig.look(4);
  return out;
}

void testCarrierT() {
  CarRun runs[2];
  bool found = true;
  for (int k = 0; k < 2; ++k) {  // porteuse seule, puis FM (route interne du patch initial)
    RigT rig;
    auto* fw = rig.find<FmWaveScreen>();
    if (fw == nullptr || rig.m == nullptr) {
      found = false;
      break;
    }
    sizeT(rig, 1440, 900);
    DisplayPrefs::setReactive(true);
    fw->setClock([&rig] { return rig.simMs; });
    rig.look(4);
    runs[k] = carRunT(rig, fw, k == 0);
  }
  if (!found) {
    tk::result("RT-CAR-01", false, "ecran CARRIER introuvable");
    return;
  }
  const auto& a = runs[0];
  const auto& b = runs[1];
  const auto pass = [](const CarRun& r) { return r.maxAlphaStep <= 0.15 && r.maxScaleStep <= 0.05 && r.maxShift <= 3 && r.births >= 20 && r.noteMs < 200.0; };
  const bool ok = pass(a) && pass(b);
  TK_CHECK(ok);
  tk::result("RT-CAR-01", ok,
             "CARRIER, note tenue 4 s apres 1 s, 20 images/s : porteuse seule : opacite +%.3f au plus par image (<= 0,15), echelle %.2f %% au plus par image (<= 5), glissement %d point(s) "
             "au plus entre deux naissances (<= 3, 2 %% de 161), %d naissances dont %d calees sur un passage a zero, note suivante visible en %.0f ms (< 200) ; FM (route interne du "
             "patch initial) : +%.3f, %.2f %%, %d point(s), %d naissances (%d calees), %.0f ms ; son stable : CROSS LVL a 0",
             a.maxAlphaStep, 100.0 * a.maxScaleStep, a.maxShift, a.births, a.locked, a.noteMs, b.maxAlphaStep, 100.0 * b.maxScaleStep, b.maxShift, b.births, b.locked, b.noteMs);
}

// ---------------------------------------------------------------- RT-MENU-01
void testMenuT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-MENU-01", false, "editeur indisponible");
    return;
  }
  int menus = 0, withId = 0, perSpace[4]{}, redirected = 0, badTensor = 0;
  std::string first;
  for (int space = 0; space < 4; ++space) {
    rig.m->showSpace(space);
    rig.m->refreshNow();
    auto* v = dynamic_cast<SpaceView*>(rig.m->currentView());
    const int tabs = v != nullptr ? v->numTabs() : 1;
    for (int t = 0; t < tabs; ++t) {
      if (v != nullptr) v->showTab(t);
      rig.m->refreshNow();
      // Remise en ordre, phase 3 (correction du banc) : depuis la decision du proprietaire du 2026-12-07 (ENGINEERING ›
      // MODULATION supprime, fonctions dans SOUND DESIGN › MATRIX), l'adresse 2 d'ENGINEERING ouvre MATRIX. Le banc
      // parcourait ensuite le SOUND DESIGN a la place des pages suivantes d'ENGINEERING. MATRIX est parcourue avec le
      // SOUND DESIGN ; on revient dans l'espace parcouru.
      if (rig.m->space() != space) {
        ++redirected;
        rig.m->showSpace(space);
        rig.m->refreshNow();
        continue;
      }
      walkT(*rig.m->currentView(), [&](juce::Component& c) {
        auto* cc = dynamic_cast<ContinuousControl*>(&c);
        if (cc == nullptr || !c.isShowing()) return;
        ++menus;
        ++perSpace[space];
        const juce::String sid(paramSpec(cc->boundId()).stableId);
        const auto menu = cc->buildMenu();  // le menu doit vivre pendant le parcours
        int titles = 0;
        std::set<int> actions;
        for (juce::PopupMenu::MenuItemIterator it(menu); it.next();) {
          const auto& item = it.getItem();
          if (item.isSectionHeader && item.text == paramSpec(cc->boundId()).name) ++titles;
          if (item.itemID > 0) actions.insert(item.itemID);
          if (item.isSectionHeader && item.text.contains(sid)) {
            ++withId;
            if (first.empty()) first = it.getItem().text.toStdString();
          }
        }
        if (space == 3 && (!isTensorParam(cc->boundId()) || titles != 1 || actions != std::set<int>{1, 2})) ++badTensor;
      });
    }
  }
  rig.m->showSpace(0);
  const bool ok = perSpace[0] > 0 && perSpace[1] > 0 && perSpace[2] > 0 && perSpace[3] > 0 && badTensor == 0 && withId == 0 && redirected == 1;
  TK_CHECK(ok);
  tk::result("RT-MENU-01", ok,
             "menus du clic droit des commandes continues des quatre espaces (tous les onglets) : %d menus (PERFORMANCE %d, SOUND DESIGN %d, ENGINEERING %d, TENSOR %d, chacun > 0, menus TENSOR incorrects %d), titre avec "
             "l'identifiant interne %d (0 attendu) ; adresses renvoyees vers une autre page (ENGINEERING 2 -> SOUND DESIGN > MATRIX) %d%s%s",
             menus, perSpace[0], perSpace[1], perSpace[2], perSpace[3], badTensor, withId, redirected, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RT-GRIP-01
void testGripT() {
  RigT rig;
  if (rig.m == nullptr) {
    tk::result("RT-GRIP-01", false, "editeur indisponible");
    return;
  }
  const auto count = [&]() {
    int n = 0;
    walkT(*rig.m->currentView(), [&](juce::Component& c) { n += dynamic_cast<ModGrip*>(&c) != nullptr && c.isShowing() ? 1 : 0; });
    return n;
  };
  rig.m->showSpace(0);
  rig.m->refreshNow();
  const int perf = count();
  int sd = 0;
  rig.m->showSpace(1);
  if (auto* v = dynamic_cast<SpaceView*>(rig.m->currentView()))
    for (int t = 0; t < v->numTabs(); ++t) {
      v->showTab(t);
      for (int k = 0; k < 3; ++k) rig.m->refreshNow();
      sd += count();
    }
  rig.m->showSpace(0);
  // « inchangées » : 15 poignées avant R2-T dans SOUND DESIGN avec les types par défaut (5 enveloppes, 4 LFO, S&H, SMOOTH,
  // CHAOS, 3 suiveurs ; MO-DND-01 de la base : 25 sources = ces 15 + 4 macros de PERFORMANCE + 6 Y2 de PROCESS)
  // Adaptation declaree (decision du proprietaire du 2026-12-07 : « je trouve que tous les "DRAG" ne sont pas utile éant
  // donné qu'on peut assigner avec le menu du clic droit » puis « je valide ») : les 15 poignees de MODULATION sont
  // retirees ; avec les types par defaut, aucune poignee Y2 n'est montree dans PROCESS. Aucune poignee attendue.
  constexpr int kSoundGripsBefore = 15, kSoundGripsNow = 0;
  const bool ok = perf == 0 && sd == kSoundGripsNow;
  TK_CHECK(ok);
  tk::result("RT-GRIP-01", ok, "poignees de source de modulation visibles : PERFORMANCE %d (0 attendu) ; SOUND DESIGN, tous les onglets %d (%d attendu : %d avant R2-T, retirees de MODULATION le 2026-12-07)", perf, sd,
             kSoundGripsNow, kSoundGripsBefore);
}

}  // namespace

int testDa05Opacity() {
  long long pixels=0, bad=0; int images=0, missing=0;
  for(bool live : {false,true}) {
    RigT rig;
    if(live) { rig.set(ParamId::AmpSustain,1.0f);rig.blocks(20,true,48); }
    auto* mon=rig.find<MonitorPanel>();
    if (!mon) { ++missing; continue; }
    for(auto size : {juce::Point<int>(960,640),{1440,900},{2560,1600}}) {
      sizeT(rig,size.x,size.y);
      for(int zoom : {75,100,125,150}) {
        rig.m->setZoomPercent(zoom);rig.m->refreshLayout();rig.m->refreshNow();
        for(int mode : {0,1}) { mon->selector().setIndex(mode);rig.m->refreshNow();
          for(bool enlarged : {false,true}) {
            if(enlarged) { auto& d=mon->display();auto p=d.getLocalBounds().getCentre().toFloat();rig.m->currentView()->mouseDoubleClick(mouseT(d,p,p,false,false,2));rig.m->refreshLayout(); }
            int screens=0;
            walkT(*rig.m->currentView(),[&](juce::Component& c){
              if (!(dynamic_cast<PrismScreen*>(&c)||dynamic_cast<FmWaveScreen*>(&c)||dynamic_cast<CrossFigure*>(&c)||dynamic_cast<XyScope*>(&c)||dynamic_cast<ScopeView*>(&c))) return;
              ++screens;
              if (auto* plate=c.findParentComponentOfClass<Plate>()) {
                const auto screenBounds=plate->getLocalArea(&c,c.getLocalBounds());
                for(const auto& region : day::coveredPlateRegions(*plate)) {
                  const auto overlap=region.getIntersection(screenBounds);
                  if(!overlap.isEmpty() && !c.getLocalBounds().reduced(12).contains(c.getLocalArea(plate,overlap))) ++missing;
                }
              } else ++missing;
              for(float density : {1.f,2.f}) for(int warm : {0,1}) {
                if(warm==0) if(auto* owner=dynamic_cast<sbd::r2::HudMountOwner*>(&c)) owner->releaseMountCache();
                float scale=density*zoom/100.f;
                auto img=juce::Image(juce::Image::ARGB,juce::roundToInt(c.getWidth()*scale),juce::roundToInt(c.getHeight()*scale),true);
                {juce::Graphics g(img);g.addTransform(juce::AffineTransform::scale(scale));c.paintEntireComponent(g,true);}
                auto area=(c.getLocalBounds().toFloat().reduced(12)*scale).getLargestIntegerWithin().getIntersection(img.getBounds());
                if(area.isEmpty()) { ++missing; continue; }
                juce::Image::BitmapData data(img,juce::Image::BitmapData::readOnly);
                for(int y=area.getY();y<area.getBottom();++y) for(int x=area.getX();x<area.getRight();++x) {++pixels; if(data.getPixelColour(x,y).getAlpha()!=255)++bad;}
                ++images;
              }
            });
            if(screens!=5) ++missing;
          }
          auto& d=mon->display();auto p=d.getLocalBounds().getCentre().toFloat();rig.m->currentView()->mouseDoubleClick(mouseT(d,p,p,false,false,2));rig.m->refreshLayout();
        }
      }
    }
  }
  int guards=0;
  {
    RigT rig;
    auto* screen=rig.find<PrismScreen>();
    if (!screen) ++missing;
    else {
      auto& plate=*screen->getParentComponent();
      const auto centre=plate.getLocalPoint(screen,screen->getLocalBounds().getCentre());
      const auto has=[&] { return day::coveredPlateRegions(plate).containsPoint(centre); };
      if(!has()) ++missing;
      const auto rejects=[&] { ++guards; if(has()) ++missing; };
      screen->setAlpha(.5f); rejects(); screen->setAlpha(1.f);
      screen->setVisible(false); rejects(); screen->setVisible(true);
      screen->setTransform(juce::AffineTransform::scale(.9f)); rejects(); screen->setTransform({});
      juce::DropShadowEffect effect;
      screen->setComponentEffect(&effect); rejects(); screen->setComponentEffect(nullptr);
      plate.setAlpha(.5f); rejects(); plate.setAlpha(1.f);
      plate.setTransform(juce::AffineTransform::scale(.9f)); rejects(); plate.setTransform({});
      plate.setComponentEffect(&effect); rejects(); plate.setComponentEffect(nullptr);
      day::enable(*screen,false); rejects(); day::enable(*screen,true);
      const auto bounds=screen->getBounds();screen->setTopLeftPosition(plate.getWidth()+20,plate.getHeight()+20);rejects();screen->setBounds(bounds);
      if(!has()) ++missing;
    }
    auto* mon=rig.find<MonitorPanel>();
    if (!mon) ++missing;
    else {
      auto& plate=*mon->getParentComponent();auto& screen=mon->display();
      const auto centre=plate.getLocalPoint(&screen,screen.getLocalBounds().getCentre());
      const auto has=[&] { return day::coveredPlateRegions(plate).containsPoint(centre); };
      if(!has()) ++missing;
      const auto rejects=[&] { ++guards; if(has()) ++missing; };
      mon->setAlpha(.5f); rejects(); mon->setAlpha(1.f);
      mon->setVisible(false); rejects(); mon->setVisible(true);
      mon->setTransform(juce::AffineTransform::scale(.9f)); rejects();mon->setTransform({});
      juce::DropShadowEffect effect;mon->setComponentEffect(&effect);rejects();mon->setComponentEffect(nullptr);
      const auto bounds=screen.getBounds();screen.setTopLeftPosition(mon->getWidth()+20,mon->getHeight()+20);rejects();screen.setBounds(bounds);
      if(!has()) ++missing;
    }
  }
  std::printf("DA05-OPACITY images=%d pixels=%lld nonopaque=%lld missing=%d\n",images,pixels,bad,missing);
  std::printf("DA05-GUARDS cases=%d failures=%d\n",guards,missing);
  return bad==0 && missing==0 && images==1920 && guards==14 ? 0 : 1;
}
void testR2T() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-T : PERFORMANCE, troisieme version]\n");
  testCtlT();
  testCtxT();
  testLayoutT();
  testSizeT();
  testMonitorT();
  testPrismT();
  testCarrierT();
  testMenuT();
  testGripT();
}

// captures du lot (aucun test) : 1440 x 900 et 1920 x 1200, types d'exemple, MONITOR agrandi, note jouée
// R2-U (U-1, maquette du style PLASMA) : relevé de la disposition réelle de PERFORMANCE (1440 x 900, types variés, note
// tenue) pour peindre la maquette aux places exactes des commandes ; outil de mise au point, sans critère
void dumpR2U(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  RigT rig;
  if (rig.m == nullptr) return;
  sizeT(rig, 1440, 900);
  using P = ParamId;
  rig.set(P::FltWtType, 2.0f);
  rig.set(P::DstWt1Type, 2.0f);
  rig.set(P::FltFmType, 4.0f);
  rig.set(P::DstFm1Type, 6.0f);
  rig.set(P::FltGlType, 3.0f);
  rig.set(P::DstGl1Type, 8.0f);
  rig.set(P::AmpSustain, 1.0f);
  if (auto* fw = rig.find<FmWaveScreen>()) fw->setClock([&rig] { return rig.simMs; });
  if (auto* core = rig.find<CrossFigure>()) core->setClock([&rig] { return rig.simMs; });
  rig.blocks(1, true, 48);
  rig.look(300);
  for (int k = 0; k < 3; ++k) rig.m->refreshNow();
  for (const float sc : {1.0f, 2.0f}) {
    const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, sc);
    juce::File f = out.getChildFile(sc == 1.0f ? "dev-1x.png" : "dev-2x.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  }
  juce::String js = "[\n";
  bool first = true;
  const auto esc = [](const juce::String& t) { return t.replace("\\", "\\\\").replace("\"", "\\\"").replace("\n", " "); };
  const auto rect = [](juce::Rectangle<int> r) { return "[" + juce::String(r.getX()) + "," + juce::String(r.getY()) + "," + juce::String(r.getWidth()) + "," + juce::String(r.getHeight()) + "]"; };
  const auto rectf = [](juce::Rectangle<float> r) {
    return "[" + juce::String(r.getX(), 2) + "," + juce::String(r.getY(), 2) + "," + juce::String(r.getWidth(), 2) + "," + juce::String(r.getHeight(), 2) + "]";
  };
  std::function<void(juce::Component&, int)> walk = [&](juce::Component& c, int depth) {
    if (!c.isShowing() || c.getWidth() <= 0 || c.getHeight() <= 0) return;
    const auto b = rig.m->getLocalArea(&c, c.getLocalBounds());
    juce::String kind, extra;
    bool leaf = false;
    if (auto* k = dynamic_cast<ContinuousControl*>(&c)) {
      kind = "knob";
      leaf = true;
      const auto o = b.getPosition().toFloat();
      extra = ",\"label\":\"" + esc(k->labelShown()) + "\",\"value\":\"" + esc(k->valueText()) + "\",\"norm\":" + juce::String(k->shownNorm(), 4) +
              ",\"inactive\":" + juce::String(k->inactive() ? 1 : 0) + ",\"domain\":" + juce::String(static_cast<int>(domainOf(k->boundId()))) +
              ",\"group\":\"" + esc(paramSpec(k->boundId()).group) + "\",\"knob\":" + rectf(k->knobBox() + o) + ",\"labelBox\":" + rectf(k->labelBox() + o) +
              ",\"valueBox\":" + rectf(k->valueBox() + o) + ",\"family\":\"" + esc(k->labelFamily()) + "\"";
    } else if (auto* mc = dynamic_cast<MicroChoice*>(&c)) {
      kind = "choice";
      leaf = true;
      extra = ",\"label\":\"" + esc(mc->labelShown()) + "\",\"option\":\"" + esc(mc->shownOption()) + "\",\"domain\":" + juce::String(static_cast<int>(domainOf(mc->boundId()))) +
              ",\"group\":\"" + esc(paramSpec(mc->boundId()).group) + "\"";
    } else if (auto* st = dynamic_cast<SynapticTrack*>(&c)) {
      kind = "track";
      leaf = true;
      extra = ",\"label\":\"" + esc(st->labelShown()) + "\",\"option\":\"" + esc(st->shownLabel()) + "\",\"index\":" + juce::String(static_cast<int>(st->shownBase())) +
              ",\"count\":" + juce::String(st->count()) + ",\"domain\":" + juce::String(static_cast<int>(domainOf(st->boundId()))) + ",\"group\":\"" + esc(paramSpec(st->boundId()).group) + "\"";
    } else if (auto* pl = dynamic_cast<Plate*>(&c)) {
      kind = "plate";
      extra = ",\"title\":\"" + esc(pl->title()) + "\",\"note\":\"" + esc(pl->note()) + "\"";
    } else if (dynamic_cast<PrismScreen*>(&c) != nullptr) {
      kind = "prism", leaf = true;
    } else if (dynamic_cast<FmWaveScreen*>(&c) != nullptr) {
      kind = "carrier", leaf = true;
    } else if (dynamic_cast<CrossFigure*>(&c) != nullptr) {
      kind = "core", leaf = true;
    } else if (dynamic_cast<XyScope*>(&c) != nullptr) {
      kind = "xy", leaf = true;
    } else if (auto* ms = dynamic_cast<ModeSelector*>(&c)) {
      kind = "modesel", leaf = true;
      extra = ",\"index\":" + juce::String(ms->index());
    } else if (dynamic_cast<MonitorPanel*>(&c) != nullptr) {
      kind = "monitor";
    } else if (auto* ts = dynamic_cast<TabStrip*>(&c)) {
      kind = "tabs", leaf = true;
      juce::String names;
      for (int i = 0; i < ts->count(); ++i) names << (i ? "," : "") << "\"" << esc(ts->name(i)) << "\"";
      extra = ",\"current\":" + juce::String(ts->current()) + ",\"names\":[" + names + "]";
    } else if (auto* tb = dynamic_cast<juce::Button*>(&c)) {
      kind = "button", leaf = true;
      extra = ",\"text\":\"" + esc(tb->getButtonText()) + "\",\"on\":" + juce::String(tb->getToggleState() ? 1 : 0);
    } else if (auto* cb = dynamic_cast<juce::ComboBox*>(&c)) {
      kind = "combo", leaf = true;
      extra = ",\"text\":\"" + esc(cb->getText()) + "\"";
    } else if (auto* lb = dynamic_cast<juce::Label*>(&c)) {
      kind = "label", leaf = true;
      extra = ",\"text\":\"" + esc(lb->getText()) + "\",\"title\":\"" + esc(lb->getTitle()) + "\"";
    } else {
      kind = "comp";
    }
    if (!first) js << ",\n";
    first = false;
    js << "{\"kind\":\"" << kind << "\",\"cls\":\"" << esc(typeid(c).name()) << "\",\"name\":\"" << esc(c.getName()) << "\",\"title\":\"" << esc(c.getTitle())
       << "\",\"depth\":" << depth << ",\"b\":" << rect(b) << extra << "}";
    if (leaf) return;
    for (auto* ch : c.getChildren()) walk(*ch, depth + 1);
  };
  for (auto* ch : rig.m->getChildren()) walk(*ch, 0);
  js << "\n]\n";
  out.getChildFile("perf.json").replaceWithText(js);
}

void captureR2T(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  RigT rig;
  if (rig.m == nullptr) return;
  const auto save = [&](const juce::String& name) {
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    const auto img = rig.m->createComponentSnapshot(rig.m->getLocalBounds(), true, 1.0f);
    juce::File f = out.getChildFile(name + ".png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
  };
  sizeT(rig, 1440, 900);
  save("t-perf-1440x900");
  using P = ParamId;
  rig.set(P::FltWtType, 2.0f);
  rig.set(P::DstWt1Type, 2.0f);
  rig.set(P::FltFmType, 4.0f);
  rig.set(P::DstFm1Type, 6.0f);
  rig.set(P::FltGlType, 3.0f);
  rig.set(P::DstGl1Type, 8.0f);
  rig.set(P::AmpSustain, 1.0f);
  if (auto* fw = rig.find<FmWaveScreen>()) fw->setClock([&rig] { return rig.simMs; });
  if (auto* core = rig.find<CrossFigure>()) core->setClock([&rig] { return rig.simMs; });
  rig.blocks(1, true, 48);
  rig.look(300);
  save("t-perf-1440x900-types-note");
  if (auto* panel = dynamic_cast<MonitorPanel*>(partT(rig, "Monitor panel"))) {
    auto& disp = panel->display();
    const auto pt = disp.getLocalBounds().getCentre().toFloat();
    rig.m->currentView()->mouseDoubleClick(mouseT(disp, pt, pt, false, false, 2));
    rig.look(4);
    save("t-perf-1440x900-monitor");
    rig.m->currentView()->mouseDoubleClick(mouseT(disp, pt, pt, false, false, 2));
  }
  sizeT(rig, 1920, 1200);
  rig.look(4);
  save("t-perf-1920x1200-types-note");
  // DA-05 : captures du véritable éditeur aux zooms supportés, y compris la fenêtre minimale.
  if (const char* captureZoom = std::getenv("SBD_DA05_ZOOMS"); captureZoom != nullptr && *captureZoom != 0) {
    for (auto size : {juce::Point<int>(960, 640), {1440, 900}, {2560, 1600}}) {
      sizeT(rig, size.x, size.y);
      for (int zoom : {75, 100, 125, 150}) {
        rig.m->setZoomPercent(zoom);
        rig.look(4);
        save("da05-" + juce::String(size.x) + "x" + juce::String(size.y) + "-zoom-" + juce::String(zoom));
      }
    }
  }
}
