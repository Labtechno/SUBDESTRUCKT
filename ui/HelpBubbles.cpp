// SUBDESTRUCKT — ARCH-UI-04-R2-P (étape 5, INC-11 b) — bulles d'aide. Contrat : HelpBubbles.h.
#include "ui/HelpBubbles.h"

#include <unordered_map>

#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/MicroChoice.h"
#include "ui/ModEditors.h"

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
    t.caption = b->labelShown();
    if (auto* cc = dynamic_cast<ContinuousControl*>(&k)) {
      t.gest = Gest::Knob;
      t.modulated = ctx.modRings && ctx.modCount[static_cast<size_t>(idx(id))] > 0;  // anneaux : Alt+glisser, Maj+Alt+clic
      if (cc->inactive()) t.states.add(inactiveLine(cc->inactiveWhy(), l));
    } else if (dynamic_cast<MicroChoice*>(&k) != nullptr) {
      t.gest = Gest::Choice;
    } else if (auto* st = dynamic_cast<SynapticTrack*>(&k)) {
      t.gest = st->segmented() ? Gest::Segments : Gest::Choice;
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

const Text* find(const juce::String& ref) {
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
  const auto* t = find(s.ref);
  if (t == nullptr) return {};
  const bool fr = l == Lang::Fr;
  const auto name = u8(fr ? t->nameFr : t->nameEn);
  const auto caption = s.caption.trim();
  const auto first = nameHoldsCaption(name, caption) ? capitalFirst(name) : caption + u8(" — ") + name;
  auto g = gestures(s.gest, l);
  if (s.modulated && s.gest == Gest::Knob) g << u8(" · ") << modulatedExtra(l);
  const auto clean = [](const juce::String& x) { return x.replaceCharacters("\r\n", "  ").trim(); };
  juce::String out = juce::String::charToString(kMark);
  out << "N" << clean(first) << "\nP" << clean(u8(fr ? t->phraseFr : t->phraseEn));
  if (g.isNotEmpty()) out << "\nG" << g;
  for (const auto& st : s.states)
    if (st.trim().isNotEmpty()) out << "\nS" << clean(st);
  return out;
}

bool spotFor(UiContext& ctx, juce::Component& c, juce::Point<int> local, Lang l, Spot& out, juce::Component** owner) {
  // remontée bornée : un enfant sans liaison (texte d'une liste, éditeur d'une courbe, rangées d'un tableau) prend la bulle
  // du premier parent lié ; un composant lié répond toujours pour lui-même
  juce::Component* k = &c;
  auto p = local;
  for (int depth = 0; k != nullptr && depth < 8; ++depth) {
    if (dynamic_cast<juce::AudioProcessorEditor*>(k) != nullptr) break;
    if (spotOne(ctx, *k, p, l, out)) {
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
  const auto legacy = juce::TooltipWindow::getTipFor(c);  // garde de JUCE : processus au premier plan ou fenêtre intégrée
  if (!ctx_.helpBubbles) return legacy;
  if (juce::ModifierKeys::getCurrentModifiers().isAnyMouseButtonDown() || c.isCurrentlyBlockedByAnotherModalComponent()) return {};
  // une infobulle actuelle rendue dit que la garde de JUCE est passée ; sinon (ou sans infobulle) : premier plan exigé
  if (legacy.isEmpty() && !foregroundCheck()()) return {};
  const auto tip = bubbleFor(ctx_, c, c.getMouseXYRelative(), Prefs::language());
  return tip.isEmpty() ? legacy : tip;
}

}  // namespace sbd::ui::help
