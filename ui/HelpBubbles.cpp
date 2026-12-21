// SUBDESTRUCKT — ARCH-UI-04-R2-P (étape 5, INC-11 b) — bulles d'aide. Contrat : HelpBubbles.h.
#include "ui/HelpBubbles.h"

#include <unordered_map>

#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/MicroChoice.h"
#include "ui/ModEditors.h"
#include "ui/TensorView.h"

namespace sbd::ui::help {

namespace {

juce::String u8(const char* s) { return juce::String::fromUTF8(s); }

// ------------------------------------------------------------------ préférence de langue
struct PrefState {
  bool loaded = false;
  Lang lang = Lang::En;
  unsigned generation = 0;
  std::string override;
};

PrefState& prefs() {
  static PrefState s;
  return s;
}

// « language fr » ou « language en » ; lignes vides et commentaires ignorés ; tout autre contenu : invalide
bool readPref(const std::string& path, Lang& out) {
  const juce::File f(path);
  if (!f.existsAsFile()) return false;
  juce::StringArray rows;
  f.readLines(rows);
  for (const auto& l : rows) {
    const auto t = l.trim();
    if (t.isEmpty() || t.startsWithChar('#')) continue;
    if (t == "language fr") {
      out = Lang::Fr;
      return true;
    }
    if (t == "language en") {
      out = Lang::En;
      return true;
    }
    return false;
  }
  return false;
}

// ------------------------------------------------------------------ propriétés d'une étiquette
const juce::Identifier kRef{"sbdHelpRef"}, kGest{"sbdHelpGest"}, kCap{"sbdHelpCaption"}, kStates{"sbdHelpStates"};
const juce::String kCaptionFromText = juce::String::charToString(0x02) + "text";

juce::String componentText(juce::Component& c) {
  if (auto* b = dynamic_cast<juce::Button*>(&c)) return b->getButtonText();
  if (auto* l = dynamic_cast<juce::Label*>(&c)) return l->getText();
  if (auto* cb = dynamic_cast<juce::ComboBox*>(&c)) return cb->getText();
  return {};
}

// poignée d'une source de modulation -> texte (une bulle par famille de poignée : macros, Y2)
juce::String gripRef(ModSource s) {
  switch (s) {
    case ModSource::EnvAmp: return "ui.sd.grip.env_amp";
    case ModSource::EnvWt: return "ui.sd.grip.env_wt";
    case ModSource::EnvFm: return "ui.sd.grip.env_fm";
    case ModSource::EnvAux1: return "ui.sd.grip.env_aux1";
    case ModSource::EnvAux2: return "ui.sd.grip.env_aux2";
    case ModSource::Lfo1: return "ui.sd.grip.lfo1";
    case ModSource::Lfo2: return "ui.sd.grip.lfo2";
    case ModSource::Lfo3: return "ui.sd.grip.lfo3";
    case ModSource::Lfo4: return "ui.sd.grip.lfo4";
    case ModSource::RandomHold: return "ui.sd.grip.rnd_hold";
    case ModSource::RandomSmooth: return "ui.sd.grip.rnd_smooth";
    case ModSource::Chaos: return "ui.sd.grip.chaos";
    case ModSource::Follower1: return "ui.sd.grip.fol1";
    case ModSource::Follower2: return "ui.sd.grip.fol2";
    case ModSource::Follower3: return "ui.sd.grip.fol3";
    case ModSource::Macro1:
    case ModSource::Macro2:
    case ModSource::Macro3:
    case ModSource::Macro4: return "ui.perf.macro_grip";
    case ModSource::Y2Wt1:
    case ModSource::Y2Wt2:
    case ModSource::Y2Fm1:
    case ModSource::Y2Fm2:
    case ModSource::Y2Gl1:
    case ModSource::Y2Gl2: return "ui.sd.y2_grip";
    default: return {};
  }
}

// le nom complet contient déjà le libellé (« onglet ENGINES », « drone ») : le nom seul, sans répétition
bool nameHoldsCaption(const juce::String& name, const juce::String& caption) {
  if (caption.isEmpty()) return true;
  const auto n = name.toLowerCase(), c = caption.toLowerCase();
  const int at = n.indexOf(c);
  if (at < 0) return false;
  const auto isWord = [](juce::juce_wchar ch) { return juce::CharacterFunctions::isLetterOrDigit(ch); };
  const bool before = at == 0 || !isWord(n[at - 1]);
  const bool after = at + c.length() >= n.length() || !isWord(n[at + c.length()]);
  return before && after;
}

// première lettre en capitale, sans dépendre de la locale du processus (towupper laisse « é » en minuscule en locale C) :
// ASCII et Latin-1 (à … þ -> À … Þ, sauf ÷)
juce::String capitalFirst(const juce::String& s) {
  if (s.isEmpty()) return s;
  auto c = s[0];
  if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
  else if (c >= 0xE0 && c <= 0xFE && c != 0xF7) c -= 0x20;
  return juce::String::charToString(c) + s.substring(1);
}

// Les coordonnées d'une case et les valeurs affichées proviennent de la vue.
// Le fournisseur résout le point à la demande, sans abonnement ni copie audio.
class TensorSpots final : public Provider {
 public:
  explicit TensorSpots(TensorView& view) : view_(view) {}

  bool helpAt(juce::Point<int> local, Lang lang, Spot& out) const override {
    auto& grid = view_.grid();
    if (grid.getBounds().contains(local)) return gridAt(grid, local - grid.getPosition(), lang, out);
    auto& panel = view_.compose();
    if (panel.getBounds().contains(local)) return composeAt(panel, local - panel.getPosition(), lang, out);
    for (auto* strip : {&view_.tracks(), &view_.mode()}) {
      const bool mode = strip == &view_.mode();
      for (int i = 0; i < (mode ? 2 : 4); ++i) {
        if (!strip->keyBox(i).contains(local - strip->getPosition())) continue;
        out.caption = mode ? juce::String(i ? "LINEAR" : "STEPPED") : juce::String::charToString('A' + i);
        return ref(out, mode ? "mode" : "drift");
      }
    }
    const auto& d = view_.readout();
    const auto memory = view_.memoryBox();
    if (memory.contains(local)) {
      const bool play = local.x < memory.getCentreX();
      out.states.add(play ? d.play : d.next);
      return ref(out, play ? "play" : "next", Gest::None);
    }
    const auto transport = view_.transportBox();
    if (transport.contains(local)) {
      const auto inner = transport.toFloat().reduced(5, 2);
      const float where = (static_cast<float>(local.x) - inner.getX()) / inner.getWidth();
      out.states.add(where < .345f ? d.origin : where < .647f ? d.step : d.gate);
      return ref(out, where < .345f ? "origin" : where < .647f ? "step" : "gate_out", Gest::None);
    }
    if (view_.lengthBox().contains(local)) {
      out.states.add(juce::String(d.length));
      return ref(out, "length", Gest::None);
    }
    if (view_.statusBox().contains(local)) {
      out.states.add(d.status);
      return ref(out, "status", Gest::None);
    }
    if (view_.seedBox().contains(local)) {
      out.states.add(view_.seedText());
      return ref(out, "seed", Gest::None);
    }
    if (view_.keyboardBox().contains(local)) {
      out.ref = paramSpec(ParamId::TensorMutationScale).stableId;
      return true;
    }
    return false;
  }

  static bool button(const TensorButton& b, Spot& out) {
    constexpr const char* names[]{"edit", "copy", "paste", "length", "length", "follow", "run",
                                  "reset", "resync", "help", "bank", "bank"};
    static_assert(std::size(names) == static_cast<std::size_t>(TensorCommand::Count));
    out.caption = b.getTitle();
    if (const auto value = b.valueText(); value.isNotEmpty()) out.states.add(value);
    return ref(out, names[static_cast<std::size_t>(b.action())]);
  }

 private:
  static bool ref(Spot& out, const juce::String& key, Gest g = Gest::TensorAction) {
    out.ref = "ui.t5." + key;
    out.gest = g;
    return find(out.ref) != nullptr;
  }

  static bool gridAt(const TensorGrid& grid, juce::Point<int> p, Lang lang, Spot& out) {
    using Z = TensorGrid::Zone;
    const auto zone = grid.zoneAt(p);
    const auto side = grid.box(Z::FieldMenu);
    const auto draw = grid.box(Z::Draw);
    if (draw.withX(side.getX()).withWidth(side.getWidth()).contains(p)) {
      if (grid.curve() < 0) return ref(out, "keys", Gest::None);
      const int row = (p.y - draw.getY()) * 3 / draw.getHeight();
      const auto seen = grid.observation(grid.curve());
      if (seen.step >= 0)
        out.states.add(row == 0 ? juce::String(seen.step + 1).paddedLeft('0', 2)
                                : juce::String(row == 1 ? seen.original : seen.generated) + " %");
      return ref(out, row == 0 ? "observed" : "values", Gest::None);
    }
    for (int i = 0; i < 4; ++i) {
      auto b = grid.box(static_cast<Z>(static_cast<int>(Z::MiniA) + i));
      if (!b.withLeft(side.getX()).contains(p)) continue;
      out.states.add(juce::String::charToString('A' + i) + "  " + juce::String(grid.valueAtSelection(i)) + " %");
      return ref(out, "curves", Gest::None);
    }
    if (grid.box(Z::OutputA).withLeft(12).withRight(grid.box(Z::OutputA).getX()).contains(p)) {
      if (grid.refused()) out.states.add(line("state.t5.tie", lang));
      return ref(out, grid.refused() ? "tie" : "curves", Gest::None);
    }
    if (zone == Z::Draw) {
      if (grid.curve() < 0) return ref(out, "keys", Gest::TensorStroke);
      return ref(out, "cv." + juce::String::charToString('a' + grid.curve()), Gest::TensorStroke);
    }
    if (zone == Z::Tie) {
      for (int i = 0; i < 32; ++i)
        if (grid.cell(zone, i).contains(p) && !tensor::tieAdjacent(grid.pattern(), grid.first() + i))
          out.states.add(line("state.t5.tie", lang));
    }
    if (zone == Z::FieldMenu) {
      out.states.add(grid.field() == TensorGrid::Field::Level ? "LEVEL" :
                     grid.field() == TensorGrid::Field::Length ? "LENGTH" : "PROBABILITY");
    }
    if (zone == Z::None) {
      for (const auto z : {Z::Numbers, Z::Rest, Z::Tie})
        if (grid.box(z).withX(side.getX()).withWidth(side.getWidth()).contains(p))
          return ref(out, z == Z::Numbers ? "step_number" : z == Z::Rest ? "rest" : "tie", Gest::None);
      for (const auto minus : {Z::NoteMinus, Z::LevelMinus, Z::LengthMinus, Z::ProbMinus}) {
        const auto plus = static_cast<Z>(static_cast<int>(minus) + 1);
        if (grid.box(minus).getUnion(grid.box(plus)).contains(p))
          return ref(out, minus == Z::NoteMinus ? "note" : minus == Z::LevelMinus ? "level" :
                          minus == Z::LengthMinus ? "step_length" : "probability", Gest::None);
      }
      return false;
    }
    constexpr const char* names[]{"keys", "cv.a", "cv.b", "cv.c", "cv.d", "oct", "oct", "page", "page",
                                  "page_follow", "step_number", "", "gate", "gate", "rest", "tie", "note", "note",
                                  "level", "level", "step_length", "step_length", "probability", "probability"};
    static_assert(std::size(names) == static_cast<std::size_t>(Z::Policy));
    if (zone >= Z::Policy) return false;
    const auto gesture = zone == Z::Gate || zone == Z::Rest || zone == Z::Tie ? Gest::TensorStroke : Gest::TensorAction;
    return ref(out, names[static_cast<std::size_t>(zone)], gesture);
  }

  static bool composeAt(const TensorCompose& panel, juce::Point<int> p, Lang lang, Spot& out) {
    using Z = TensorCompose::Zone;
    constexpr const char* names[]{"action", "action", "all", "keys", "gate", "cv.a", "cv.b", "cv.c", "cv.d",
                                  "pitch_mode", "pitch_mode", "curve", "range", "range", "range", "range", "range",
                                  "root", "scale", "amount", "density", "composition_tie", "", "diagnostic"};
    static_assert(std::size(names) == static_cast<std::size_t>(Z::Count));
    for (int i = 0; i < static_cast<int>(Z::Count); ++i) {
      auto z = static_cast<Z>(i);
      const auto& button = panel.control(z);
      if (!button.isVisible() || !button.getBounds().contains(p)) continue;
      const auto action = juce::String(panel.altering() ? "alter." : "random.");
      if (z == Z::Execute)
        return ref(out, action + juce::String(choiceLabel(ParamId::TensorPattern, panel.target())).toLowerCase());
      if (z >= Z::All && z <= Z::CvD) return ref(out, action + names[i]);
      if (z == Z::Random || z == Z::Alter || z == Z::Free || z == Z::Musical) out.caption = panel.label(z);
      if (z == Z::Scale || z == Z::Root || z == Z::Curve || z == Z::Range) out.states.add(panel.valueText(z));
      if (!panel.effective(z)) out.states.add(line("state.t5.ineffective", lang));
      return ref(out, names[i], z >= Z::Amount && z <= Z::Tie ? Gest::TensorMicro : Gest::TensorAction);
    }
    const auto range = panel.control(Z::Range).getBounds();
    if (range.withTop(range.getY() - 18).withBottom(panel.control(Z::HighPlus).getBottom()).contains(p)) {
      out.states.add(panel.valueText(Z::Range));
      if (!panel.effective(Z::Range)) out.states.add(line("state.t5.ineffective", lang));
      return ref(out, "range", Gest::None);
    }
    return false;
  }
  TensorView& view_;
};

bool spotOne(UiContext& ctx, juce::Component& k, juce::Point<int> local, Lang l, Spot& s) {
  if (auto* p = dynamic_cast<Provider*>(&k)) {
    Spot t;
    if (p->helpAt(local, l, t)) {
      s = std::move(t);
      return true;
    }
  }
  if (auto* b = dynamic_cast<BoundControl*>(&k); b != nullptr && b->boundId() != ParamId::Count) {
    const auto id = b->boundId();
    Spot t;
    t.ref = paramSpec(id).stableId;
    if (k.getProperties().contains("u1FmHelp")) t.ref=k.getProperties()["u1FmHelp"].toString();
    const auto reason=k.getProperties()["u1FmReason"].toString();
    if (reason.isNotEmpty()) t.states.add(line(reason.toRawUTF8(),l));
    t.caption = b->labelShown();
    if (isTensorParam(id)) {
      t.gest = paramSpec(id).type == ParamType::Int ? Gest::TensorMicro : Gest::TensorAction;
      if (paramSpec(id).type == ParamType::Choice) {
        const auto choice = juce::roundToInt(b->shownBase());
        if (juce::isPositiveAndBelow(choice, choiceCount(id))) t.states.add(choiceLabel(id, choice));
      }
      if (!find(t.ref)) return false;
      s = std::move(t);
      return true;
    }
    if (auto* cc = dynamic_cast<ContinuousControl*>(&k)) {
      t.gest = Gest::Knob;
      if (bool(k.getProperties()["u1Push"])) {
        const auto dial=cc->knobBox();
        if (local.toFloat().getDistanceFrom(dial.getCentre()) <= dial.getWidth()*.5f) {
          const auto* grid=find("ui.u1.cross.grid");
          if (!grid) return false;
          t.states.add(u8(l==Lang::Fr ? grid->phraseFr : grid->phraseEn));
          t.gest=Gest::None;
        } else if (cc->valueBox().contains(local.toFloat())) {
          t.gest=Gest::CrossPush;
        } else if (cc->ringAt(local.toFloat())<0) {
          s.ref="ui.u1.cross.cell";
          return find(s.ref)!=nullptr;
        }
      }
      t.modulated = ctx.modRings && ctx.modCount[static_cast<size_t>(idx(id))] > 0;  // anneaux : Alt+glisser, Maj+Alt+clic
      if (cc->inactive()) t.states.add(inactiveLine(cc->inactiveWhy(), l));
    } else if (dynamic_cast<MicroChoice*>(&k) != nullptr) {
      t.gest = Gest::Choice;
    } else if (auto* st = dynamic_cast<SynapticTrack*>(&k)) {
      t.gest = st->isDetent() ? Gest::Detent : (bool(k.getProperties()["u1Fm"]) || bool(k.getProperties()["u1Process"])) ? Gest::List : st->segmented() ? Gest::Segments : Gest::Choice;
    } else if (dynamic_cast<NeuralCell*>(&k) != nullptr) {
      t.gest = Gest::Switch;
    } else if (dynamic_cast<CurveHandle*>(&k) != nullptr) {
      t.gest = Gest::CurveHandle;
    }
    if (const int cc = ctx.learnCc[static_cast<size_t>(idx(id))]; cc >= 0) t.states.add(learnLine(cc, l));
    if (find(t.ref) == nullptr) return false;
    s = std::move(t);
    return true;
  }
  if (auto* g = dynamic_cast<ModGrip*>(&k)) {
    Spot t;
    t.ref = gripRef(g->source());
    t.gest = Gest::Grip;
    if (t.ref.isEmpty() || find(t.ref) == nullptr) return false;
    s = std::move(t);
    return true;
  }
  if (auto* button = dynamic_cast<TensorButton*>(&k)) {
    Spot t;
    if (!TensorSpots::button(*button, t)) return false;
    s = std::move(t);
    return true;
  }
  if (auto* view = dynamic_cast<TensorView*>(&k)) {
    Spot t;
    if (!TensorSpots(*view).helpAt(local, l, t)) return false;
    s = std::move(t);
    return true;
  }
  const auto& props = k.getProperties();
  if (props.contains(kRef)) {
    Spot t;
    t.ref = props[kRef].toString();
    t.gest = static_cast<Gest>(static_cast<int>(props[kGest]));
    t.caption = props[kCap].toString();
    if (t.caption == kCaptionFromText) t.caption = componentText(k);
    if (const auto fn = props[kStates]; fn.isMethod()) {
      const juce::var arg(l == Lang::Fr ? 1 : 0);
      const auto r = fn.getNativeFunction()(juce::var::NativeFunctionArgs(juce::var(), &arg, 1));
      if (const auto* a = r.getArray())
        for (const auto& v : *a)
          if (v.toString().isNotEmpty()) t.states.add(v.toString());
    }
    if (find(t.ref) == nullptr) return false;
    s = std::move(t);
    return true;
  }
  return false;
}

}  // namespace

// ------------------------------------------------------------------ préférence
std::string Prefs::defaultPath() {
  // à côté de la préférence d'affichage (G-03a) : dossier Labtechno/SUBDESTRUCKT des données de l'utilisateur
  return juce::File(DisplayPrefs::defaultPath()).getSiblingFile("help_language.txt").getFullPathName().toStdString();
}

std::string Prefs::path() { return prefs().override.empty() ? defaultPath() : prefs().override; }

void Prefs::setPathOverride(const std::string& p) {
  prefs().override = p;
  reload();
}

void Prefs::reload() {
  Lang v = Lang::En;
  if (!readPref(path(), v)) v = Lang::En;  // sans fichier, illisible ou invalide : anglais
  auto& s = prefs();
  if (!s.loaded || v != s.lang) {
    s.lang = v;
    ++s.generation;
  }
  s.loaded = true;
}

Lang Prefs::language() {
  if (!prefs().loaded) reload();
  return prefs().lang;
}

void Prefs::setLanguage(Lang lang) {
  auto& s = prefs();
  if (!s.loaded) reload();
  const juce::File f(path());
  f.getParentDirectory().createDirectory();
  f.replaceWithText(juce::String("# SUBDESTRUCKT help language (this computer; never in a preset or a project)\nlanguage ") + (lang == Lang::Fr ? "fr" : "en") + "\n");
  if (lang != s.lang) {
    s.lang = lang;
    ++s.generation;
  }
}

unsigned Prefs::generation() {
  if (!prefs().loaded) reload();
  return prefs().generation;
}

// ------------------------------------------------------------------ textes
const std::vector<Text>& texts() {
  static const std::vector<Text> t{
#define SBD_HELP_TEXT(ref, fam, nfr, pfr, nen, pen) Text{ref, fam, nfr, pfr, nen, pen},
#include "ui/r2/HelpTexts.inc"
#undef SBD_HELP_TEXT
  };
  return t;
}

#include "ui/u1/ScenePathsHelp.inc"
const Text* find(const juce::String& ref) {
  if (ref.startsWith("ui.paths."))
    for (const auto& t : pathTexts) if (ref == t.ref) return &t;
  static const std::unordered_map<std::string, const Text*> byRef = [] {
    std::unordered_map<std::string, const Text*> m;
    for (const auto& t : texts()) m.emplace(t.ref, &t);
    return m;
  }();
  const auto it = byRef.find(ref.toStdString());
  return it == byRef.end() ? nullptr : it->second;
}

// ------------------------------------------------------------------ lignes validées (table générée ui/r2/HelpLines.inc)
juce::String line(const char* key, Lang l) {
  struct Line {
    const char *key, *fr, *en;
  };
  static const std::unordered_map<std::string, Line> table = [] {
    std::unordered_map<std::string, Line> m;
#define SBD_HELP_LINE(k, fr, en) m.emplace(k, Line{k, fr, en});
#include "ui/r2/HelpLines.inc"
#undef SBD_HELP_LINE
    return m;
  }();
  const auto it = table.find(key);
  jassert(it != table.end());
  if (it == table.end()) return {};
  return u8(l == Lang::Fr ? it->second.fr : it->second.en);
}

juce::String line(const char* key, Lang l, const juce::String& part) { return line(key, l).replace("{}", part); }

// gestes : une ligne par famille (lignes validées avec les textes, vérifiées dans le code ; RP-GEST-01 les mesure)
juce::String gestures(Gest g, Lang l) {
  switch (g) {
    case Gest::Knob: return line("gest.knob", l);
    case Gest::CrossPush: return line("gest.u1_push", l);
    case Gest::Detent: return line("gest.u1_detent", l);
    case Gest::WaveMap: return line("gest.u1_map", l);
    case Gest::WaveView: return line("gest.u1_view", l);
    case Gest::Choice: return line("gest.choice", l);
    case Gest::Segments: return line("gest.segments", l);
    case Gest::List: return line("gest.list", l);
    case Gest::BankList: return line("gest.bank", l);
    case Gest::TopologyList: return line("gest.topology", l);
    case Gest::Action: return line("gest.action", l);
    case Gest::Switch: return line("gest.switch", l);
    case Gest::Flow: return line("gest.flow", l);
    case Gest::EnvScreen: return line("gest.env", l);
    case Gest::CurveHandle: return line("gest.curve", l);
    case Gest::LfoScreen: return line("gest.lfo", l);
    case Gest::MxHeaders: return line("gest.mx_headers", l);
    case Gest::MxOn: return line("gest.mx_on", l);
    case Gest::MxList: return line("gest.mx_list", l);
    case Gest::MxAmount: return line("gest.mx_amount", l);
    case Gest::MxDest: return line("gest.mx_dest", l);
    case Gest::MxMode: return line("gest.mx_mode", l);
    case Gest::MxAdd: return line("gest.mx_add", l);
    case Gest::Peak: return line("gest.peak", l);
    case Gest::Tabs: return line("gest.tabs", l);
    case Gest::XyPad: return line("gest.xy", l);
    case Gest::MacroName: return line("gest.macro_name", l);
    case Gest::Grip: return line("gest.grip", l);
    case Gest::Rotate: return line("gest.rotate", l);
    case Gest::Orbit3D: return line("gest.orbit3d", l);  // R2-T (validé le 2026-12-05 à 23 h 00)
    case Gest::Enlarge: return line("gest.enlarge", l);
    case Gest::CrossPad: return line("gest.cross_pad", l);
    case Gest::Modes: return line("gest.modes", l);
    case Gest::ModesList: return line("gest.modes_list", l);
    case Gest::BankGrid: return line("gest.bank_grid", l);
    case Gest::BankHeader: return line("gest.bank_header", l);
    case Gest::BankDraw: return line("gest.bank_draw", l);
    case Gest::Slider: return line("gest.slider", l);
    case Gest::TextField: return line("gest.text_field", l);
    case Gest::TensorMicro: return line("gest.t5.micro", l);
    case Gest::TensorAction: return line("gest.t5.action", l);
    case Gest::TensorStroke: return line("gest.t5.stroke", l);
    case Gest::None:
    case Gest::Count: break;
  }
  return {};
}

juce::String modulatedExtra(Lang l) { return line("gest.knob_mod", l); }

// ------------------------------------------------------------------ états
juce::String inactiveLine(const juce::String& why, Lang l) {
  if (why.isEmpty()) return line("state.inactive", l);
  // raisons connues de l'interface (PERFORMANCE, réseaux d'ENGINEERING), écrites en anglais par les vues ; une autre raison
  // passe telle quelle
  juce::String w = why;
  for (const char* k : {"reason.type_off", "reason.not_used", "reason.no_route", "reason.wt_x_flat", "reason.wt_y_flat", "reason.wt_z_off", "reason.wt_z_depth_zero",
                      "reason.cross_operator_off", "reason.cross_direction", "reason.cross_master_zero", "reason.cross_forward_zero", "reason.cross_reverse_zero",
                      "reason.cross_no_usable", "reason.cross_no_bus_route", "reason.cross_audio_mix"})
    if (why == line(k, Lang::En)) w = line(k, l);
  return line("state.inactive_why", l, w);
}

juce::String learnLine(int cc, Lang l) { return line("state.learn", l, juce::String(cc)); }

// ------------------------------------------------------------------ étiquettes et composition
void tag(juce::Component& c, const juce::String& ref, Gest g, const juce::String& caption, StateFn states) {
  auto& p = c.getProperties();
  p.set(kRef, ref);
  p.set(kGest, static_cast<int>(g));
  p.set(kCap, caption);
  if (states) {
    p.set(kStates, juce::var(juce::var::NativeFunction([fn = std::move(states)](const juce::var::NativeFunctionArgs& a) {
            const Lang l = a.numArguments > 0 && static_cast<int>(a.arguments[0]) == 1 ? Lang::Fr : Lang::En;
            juce::Array<juce::var> out;
            for (const auto& s : fn(l)) out.add(s);
            return juce::var(out);
          })));
  } else {
    p.remove(kStates);
  }
}

bool tagged(const juce::Component& c) { return c.getProperties().contains(kRef); }

juce::String textCaption() { return kCaptionFromText; }

juce::String compose(const Spot& s, Lang l) {
  if (s.ref == "ui.u1.wt.views" && s.gest == Gest::Tabs)
    return juce::String::charToString(kMark) + "N" + s.caption + "\nG" + gestures(s.gest,l);
  const auto* t = find(s.ref);
  if (t == nullptr) return {};
  const bool fr = l == Lang::Fr;
  const auto name = u8(fr ? t->nameFr : t->nameEn);
  const auto caption = s.caption.trim();
  const auto first = s.ref.startsWith("ui.t5.") && caption.isNotEmpty() ? caption :
                     nameHoldsCaption(name, caption) ? capitalFirst(name) : caption + u8(" — ") + name;
  auto g = gestures(s.gest, l);
  if (s.modulated && s.gest == Gest::Knob) g << u8(" · ") << modulatedExtra(l);
  const auto clean = [](const juce::String& x) { return x.replaceCharacters("\r\n", "  ").trim(); };
  juce::String out = juce::String::charToString(kMark);
  auto phrase = u8(fr ? t->phraseFr : t->phraseEn);
  juce::String replacement;
  if (s.ref.startsWith("flt.")) {
    for (const auto* key : {"formant.res", "formant.key", "formant.cutoff"}) {
      const auto translated = line(key,l);
      if (s.states.contains(translated)) replacement = translated;
    }
  }
  out << "N" << clean(first) << "\nP" << clean(replacement.isEmpty() ? phrase : replacement);
  if (g.isNotEmpty()) out << "\nG" << g;
  for (const auto& st : s.states)
    if (st != replacement && st.trim().isNotEmpty()) out << "\nS" << clean(st);
  return out;
}

bool localHelpAllowed(const juce::Component& c) {
  for (auto* k = &c; k; k = k->getParentComponent())
    if (auto* view = dynamic_cast<const TensorView*>(k)) return view->readout().help;
  return true;
}

bool spotFor(UiContext& ctx, juce::Component& c, juce::Point<int> local, Lang l, Spot& out, juce::Component** owner) {
  if (!localHelpAllowed(c)) return false;
  // remontée bornée : un enfant sans liaison (texte d'une liste, éditeur d'une courbe, rangées d'un tableau) prend la bulle
  // du premier parent lié ; un composant lié répond toujours pour lui-même
  juce::Component* k = &c;
  auto p = local;
  for (int depth = 0; k != nullptr && depth < 8; ++depth) {
    if (dynamic_cast<juce::AudioProcessorEditor*>(k) != nullptr) break;
    if (spotOne(ctx, *k, p, l, out)) {
      if (out.ref.startsWith("flt.")) {
        for (auto type : {ParamId::FltWtType,ParamId::FltFmType,ParamId::FltGlType}) {
          const auto prefix = juce::String(paramSpec(type).stableId).upToLastOccurrenceOf(".",true,false);
          if (!out.ref.startsWith(prefix)) continue;
          const auto key = out.ref.substring(prefix.length());
          const bool on = ctx.proc.parameters().base(idx(type)) == 5;
          if (key == "type") out.states.add(line("formant.type",l));
          if (on && (key == "res" || key == "key" || key == "cutoff"))
            out.states.add(line(("formant."+key).toRawUTF8(),l));
          if (!on && (key == "vowel" || key == "shift")) out.states.add(line("formant.inactive",l));
          break;
        }
      }
      if (owner != nullptr) *owner = k;
      return true;
    }
    auto* parent = k->getParentComponent();
    if (parent == nullptr) break;
    p = parent->getLocalPoint(k, p);
    k = parent;
  }
  return false;
}

juce::String bubbleFor(UiContext& ctx, juce::Component& c, juce::Point<int> local, Lang l) {
  Spot s;
  return spotFor(ctx, c, local, l, s) ? compose(s, l) : juce::String();
}

bool isComposed(const juce::String& tip) { return tip.isNotEmpty() && tip[0] == kMark; }

Lines lines(const juce::String& tip) {
  Lines r;
  if (!isComposed(tip)) {
    r.phrase = tip;
    return r;
  }
  juce::StringArray a;
  a.addTokens(tip.substring(1), "\n", "");
  for (const auto& x : a) {
    if (x.isEmpty()) continue;
    const auto body = x.substring(1);
    switch (x[0]) {
      case 'N': r.name = body; break;
      case 'P': r.phrase = body; break;
      case 'G': r.gestures = body; break;
      case 'S': r.states.add(body); break;
      default: break;
    }
  }
  return r;
}

juce::String plainText(const juce::String& tip) {
  if (!isComposed(tip)) return tip;
  const auto r = lines(tip);
  juce::StringArray a{r.name, r.phrase};
  if (r.gestures.isNotEmpty()) a.add(r.gestures);
  a.addArray(r.states);
  return a.joinIntoString("\n");
}

// ------------------------------------------------------------------ fenêtre des bulles
namespace {
std::function<bool()>& foregroundCheck() {
  static std::function<bool()> f = [] { return juce::Process::isForegroundProcess(); };
  return f;
}
}  // namespace

void TooltipWindow::setForegroundCheck(std::function<bool()> f) {
  foregroundCheck() = f ? std::move(f) : std::function<bool()>([] { return juce::Process::isForegroundProcess(); });
}

juce::String TooltipWindow::getTipFor(juce::Component& c) {
  if (!localHelpAllowed(c)) return {};
  const auto legacy = juce::TooltipWindow::getTipFor(c);  // garde de JUCE : processus au premier plan ou fenêtre intégrée
  if (!ctx_.helpBubbles) return legacy;
  if (juce::ModifierKeys::getCurrentModifiers().isAnyMouseButtonDown() || c.isCurrentlyBlockedByAnotherModalComponent()) return {};
  // une infobulle actuelle rendue dit que la garde de JUCE est passée ; sinon (ou sans infobulle) : premier plan exigé
  if (legacy.isEmpty() && !foregroundCheck()()) return {};
  const auto tip = bubbleFor(ctx_, c, c.getMouseXYRelative(), Prefs::language());
  if (c.findParentComponentOfClass<TensorView>()) return tip;
  return tip.isEmpty() ? legacy : tip;
}

}  // namespace sbd::ui::help
