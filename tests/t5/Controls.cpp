// T5-BIND et T5-MICRO. Attentes fixées indépendamment de la fabrique et du registre compilé.
#include "Support.h"
#include "ui/TensorControls.h"
#include "ui/MicroChoice.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#else
namespace juce::detail { bool dispatchNextMessageOnSystemQueue(bool); }
#endif

namespace t5 {
namespace controls {
using namespace sbd;
using namespace sbd::ui;
using Processor = SubdestrucktProcessor;
using Keys = juce::KeyPress;
using Mods = juce::ModifierKeys;

struct Expected {
  std::string key, name;
  int maximum, initial;
  const char* labels = nullptr;
  ParamType type() const { return labels ? ParamType::Choice : maximum == 1 ? ParamType::Bool : ParamType::Int; }
};

// Les suffixes et l'ordre des mots sont significatifs, y compris les quatre
// répétitions de DRIFT et les deux syntaxes « CV A Output » / « Curve A … ».
std::vector<Expected> contract() {
  std::vector<Expected> rows{
      {"timing_division", "Rate", 10, 3, "1/2|1/4|1/8|1/16|1/32|1/64|1/4T|1/8T|1/16T|1/32T|1/64T"},
      {"timing_swing", "Swing", 100, 0},
      {"curve_a_output", "CV A Output", 1, 1},
      {"curve_b_output", "CV B Output", 1, 1},
      {"curve_c_output", "CV C Output", 1, 1},
      {"curve_d_output", "CV D Output", 1, 1},
      {"pattern", "Pattern", 15, 0, "A1|A2|A3|A4|A5|A6|A7|A8|B1|B2|B3|B4|B5|B6|B7|B8"},
      {"musical_policy", "Gate Policy: Legacy / Logical V1", 1, 0, "Legacy|Logical V1"},
      {"mutation_enabled", "Pitch Mutation Enabled", 1, 0},
      {"mutation_probability", "Pitch Mutation Probability", 100, 0},
      {"mutation_range", "Pitch Mutation Range in Degrees", 12, 2},
      {"mutation_root", "Pitch Mutation Root", 11, 0, "C|C#|D|D#|E|F|F#|G|G#|A|A#|B"},
      {"mutation_scale", "Pitch Mutation Scale", 14, 0,
       "Ionian|Dorian|Phrygian|Lydian|Mixolydian|Aeolian|Locrian|Major Pentatonic|Minor Pentatonic|Minor Blues|"
       "Harmonic Minor|Melodic Minor Ascending|Whole Tone|Diminished Half-Whole|Diminished Whole-Half"},
      {"master_seed_hi", "Master Seed High Word", 65535, 0},
      {"master_seed_lo", "Master Seed Low Word", 65535, 1},
      {"seed_mode", "Locked or Evolving", 1, 0, "Locked|Evolving"},
      {"swing_pitch", "Swing Pitch Gate", 1, 1},
      {"swing_a", "Swing Curve A", 1, 1},
      {"swing_b", "Swing Curve B", 1, 1},
      {"swing_c", "Swing Curve C", 1, 1},
      {"swing_d", "Swing Curve D", 1, 1},
      {"resync_mode", "Resync Beat or Bar", 1, 0, "Beat|Bar"}};
  for (int i = 0; i != 4; ++i) {
    const auto key = std::string("curve_") + "abcd"[i] + "_";
    const auto name = std::string("Curve ") + "ABCD"[i] + " ";
    rows.push_back({key + "enabled", name + "Variation Enabled", 1, 0});
    rows.push_back({key + "probability", name + "Excitation Probability", 100, 0});
    rows.push_back({key + "deviation", name + "Drift Deviation", 100, 0});
    rows.push_back({key + "speed", name + "Drift Half Life", 8, 4, "0.5|1|2|4|8|16|32|64|128"});
    rows.push_back({key + "polarity", name + "UNI or BI", 1, 0, "UNI|BI"});
    rows.push_back({key + "level", name + "Output Level", 100, 100});
  }
  rows.push_back({"enabled", "On/Off", 1, 0});
  return rows;
}

// Un témoin attaché aux 782 paramètres détecte aussi un écho d'une valeur
// inchangée ou un geste parasite sur une autre commande.
struct Monitor final : juce::AudioProcessorParameter::Listener {
  Processor& p;
  int publications = 0;
  std::string events;
  std::vector<int> targets;
  std::vector<std::uint32_t> seeds;
  explicit Monitor(Processor& proc) : p(proc) {
    p.setStateListener([this] { ++publications; });
    for (auto* a : p.getParameters()) a->addListener(this);
  }
  ~Monitor() override {
    for (auto* a : p.getParameters()) a->removeListener(this);
    p.setStateListener({});
  }
  void parameterValueChanged(int index, float) override {
    events += 'V';
    targets.push_back(index);
    // Pendant setExact, la projection documentaire doit déjà contenir
    // les DEUX mots définitifs, même dans le premier des deux rappels.
    if (index == 748 || index == 749) seeds.push_back(tensorSeed(p.snapshotState().params));
  }
  void parameterGestureChanged(int index, bool start) override {
    events += start ? '[' : ']';
    targets.push_back(index);
  }
  void clear() {
    publications = 0;
    events.clear();
    targets.clear();
    seeds.clear();
  }
  bool match(ParamId id, const char* stream, int count) const {
    if (events != stream || publications != count) {
      std::fprintf(stderr, "  %s : reçu '%s' (%d), attendu '%s' (%d)\n",
                   paramSpec(id).stableId, events.c_str(), publications, stream, count);
      return false;
    }
    for (int target : targets) T5_CHECK(target == idx(id));
    return true;
  }
};

struct Machine {
  std::unique_ptr<Processor> proc;
  Processor& p;
  UiContext ctx;
  Monitor log;
  explicit Machine(const char* workspace)
      : proc(std::make_unique<Processor>(
            juce::File::getCurrentWorkingDirectory().getChildFile(workspace).getFullPathName().toStdString())),
        p(*proc), ctx{p, [](ParamId) {}}, log(p) {
    ctx.learnCc.fill(-1);
  }
};

struct Pair {
  Machine& m;
  Processor& p;
  Monitor& log;
  ParamId id;
  std::unique_ptr<juce::Component> control, alias;
  BoundControl *direct, *other;
  PluginState before;
  std::uint64_t revision = 0;
  bool redo = false;

  Pair(Machine& rig, ParamId parameter)
      : m(rig), p(rig.p), log(rig.log), id(parameter), control(makeTensorControl(m.ctx, id)),
        alias(makeTensorControl(m.ctx, id, true)), direct(asBound(control.get())), other(asBound(alias.get())) {}

  bool ready() {
    T5_CHECK(direct && other && direct != other && m.ctx.registry.size() == 2);
    for (auto* bound : {direct, other}) {
      T5_CHECK(bound->boundId() == id);
      auto& c = bound->asComponent();
      day::enable(c);
      c.setSize(64, 74);
      c.setVisible(true);
    }
    return true;
  }
  bool reflect(int value) {
    for (auto* bound : {direct, other}) {
      bound->tick();
      T5_CHECK(bound->shownBase() == static_cast<float>(value));
      if (auto* list = dynamic_cast<MicroChoice*>(bound))
        T5_CHECK(list->index() == value && list->shownOption() == bound->optionsShown()[value]);
    }
    return true;
  }
  void begin() {
    log.clear();
    before = p.snapshotState();
    revision = p.beginTensorEdit().revision();
    redo = p.canRedo();
  }
  bool untouched() const {
    T5_CHECK(log.match(id, "", 0));
    T5_CHECK(p.snapshotState() == before && p.beginTensorEdit().revision() == revision);
    T5_CHECK(!p.canUndo() && p.canRedo() == redo);
    return true;
  }
  bool host(int value) {
    begin();
    auto* a = p.parameters().param(idx(id));
    a->setValueNotifyingHost(a->convertTo0to1(static_cast<float>(value)));
    T5_CHECK(reflect(value) && log.match(id, "V", 0));
    auto expected = before;
    expected.params[id] = static_cast<float>(value);
    T5_CHECK(p.snapshotState() == expected && p.beginTensorEdit().revision() == revision);
    T5_CHECK(!p.canUndo() && p.canRedo() == redo);
    return true;
  }
  bool committed(int value) {
    T5_CHECK(reflect(value));
    if (before.params[id] == value) return untouched();
    auto expected = before;
    expected.params[id] = static_cast<float>(value);
    T5_CHECK(log.match(id, (idx(id) < 742 || idx(id) == 781) ? "[V]" : "V", 1));
    T5_CHECK(p.snapshotState() == expected && p.beginTensorEdit().revision() == revision + 2);
    if (idx(id) == 748 || idx(id) == 749) {
      const auto seed = (std::uint32_t(expected.params.choice(ParamId::TensorMasterSeedHi)) << 16) |
                        std::uint32_t(expected.params.choice(ParamId::TensorMasterSeedLo));
      T5_CHECK(log.seeds.size() == 1 && log.seeds.front() == seed);
      T5_CHECK(tensorSeed(p.beginTensorEdit().projection().params) == seed);
    }
    T5_CHECK(p.canUndo() && !p.canRedo());
    log.clear();
    T5_CHECK(p.undo() && !p.canUndo() && p.canRedo());
    T5_CHECK(p.snapshotState() == before && reflect(before.params.choice(id)) && log.match(id, "V", 1));
    return true;
  }

  bool binding(const Expected& row) {
    const int i = idx(id);
    auto* a = p.parameters().param(i);
    T5_CHECK(a && p.getParameters()[i] == a && a->getParameterIndex() == i);
    T5_CHECK(a->getParameterID() == juce::String("tensor." + row.key));
    T5_CHECK(a->getName(256) == juce::String("TENSOR " + row.name));
    T5_CHECK(a->isAutomatable() == (i < 742 || i == 781));
    T5_CHECK(a->getNumSteps() == row.maximum + 1 && a->convertFrom0to1(0) == 0 &&
             a->convertFrom0to1(1) == row.maximum && a->convertFrom0to1(a->getDefaultValue()) == row.initial);
    T5_CHECK(p.parameters().base(i) == row.initial && reflect(row.initial));
    auto* choice = dynamic_cast<juce::AudioParameterChoice*>(a);
    T5_CHECK((row.type() == ParamType::Choice && choice) ||
             (row.type() == ParamType::Int && dynamic_cast<juce::AudioParameterInt*>(a)) ||
             (row.type() == ParamType::Bool && dynamic_cast<juce::AudioParameterBool*>(a)));
    if (choice) {
      const auto labels = juce::StringArray::fromTokens(row.labels, "|", "");
      T5_CHECK(labels.size() == row.maximum + 1 && choice->choices == labels);
      T5_CHECK(direct->optionsShown() == labels && other->optionsShown() == labels);
    }
    std::vector<int> values{0, row.initial, row.maximum};
    if (choice)
      for (int option = 0; option <= row.maximum; ++option) values.push_back(option);
    for (int value : values) {
      const int origin = value ? 0 : row.maximum;
      T5_CHECK(host(origin) && host(value));
      for (auto* bound : {direct, other}) {
        begin();
        bound->userSet(static_cast<float>(value));  // identique, y compris en présence d'un Redo
        T5_CHECK(committed(value));
        T5_CHECK(host(origin));
        begin();
        bound->userSet(static_cast<float>(value));
        T5_CHECK(committed(value));
        T5_CHECK(host(value));
      }
    }
    return true;
  }
};

using Point = juce::Point<float>;
juce::MouseEvent mouse(juce::Component& c, Point pos, Point down, int flags = 0, int clicks = 1) {
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos,
                          Mods(Mods::leftButtonModifier | flags), 0, 0, 0, 0, 0, &c, &c, now, down, now,
                          clicks, pos != down);
}

// Événements envoyés seulement à l'objet JUCE. Entrée et Échap dans un
// TextEditor sont asynchrones, puis la destruction de l'éditeur l'est aussi.
bool pump() {
  auto done = std::make_shared<std::atomic<bool>>(false);
  juce::MessageManager::callAsync([done] { done->store(true); });
  const auto start = juce::Time::getMillisecondCounter();
  while (!done->load() && juce::Time::getMillisecondCounter() - start < 1000) {
#if JUCE_MAC
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, .002, true);
#else
    if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
  }
  return done->load();
}

bool enter(Pair& pair, ContinuousControl& k, const juce::String& text, int expected, bool byClick, bool escape) {
  pair.begin();
  if (byClick) {
    const auto value = k.valueBox().getCentre();
    k.mouseDoubleClick(mouse(k, value, value, 0, 2));
  } else {
    T5_CHECK(k.keyPressed(Keys(Keys::returnKey)));
  }
  juce::Component::SafePointer<juce::TextEditor> entry;
  for (auto* child : k.getChildren())
    if (auto* field = dynamic_cast<juce::TextEditor*>(child); field && field->isVisible()) entry = field;
  T5_CHECK(entry != nullptr);
  entry->setText(text, false);
  k.tick();
  T5_CHECK(entry->getText() == text && pair.untouched());
  T5_CHECK(entry->keyPressed(Keys(escape ? Keys::escapeKey : Keys::returnKey)));
  T5_CHECK(pump() && pump() && entry == nullptr);
  T5_CHECK(!k.inGesture() && pair.committed(expected));
  return true;
}

bool drag(Pair& pair, ContinuousControl& k, int maximum, bool fine) {
  T5_CHECK(pair.host(0));
  const auto start = k.knobBox().getCentre();
  const int mods = fine ? Mods::shiftModifier : 0;
  pair.begin();
  k.mouseDown(mouse(k, start, start, mods));
  T5_CHECK(k.inGesture());
  // Les deux premières sondes entourent le seuil de 1/2 en mode fin.
  // Arrondir 4,7 avant d'appliquer le facteur 1/10 donnerait un pas de trop.
  for (double units : {4.7, 5.1, maximum * .49, maximum * .93, double(maximum)}) {
    const auto dy = static_cast<float>(220.0 * units / maximum);
    const auto expected = static_cast<float>(std::round(units / (fine ? 10.0 : 1.0)));
    for (float dx : {0.0f, 130.0f, -130.0f}) {
      k.mouseDrag(mouse(k, start.translated(dx, -dy), start, mods));
      T5_CHECK(k.shownBase() == expected);
      k.tick();
      T5_CHECK(k.shownBase() == expected && pair.untouched());
    }
  }
  k.mouseUp(mouse(k, start.translated(-130, -220), start, mods));
  T5_CHECK(!k.inGesture() && pair.committed(fine ? int(std::round(maximum / 10.0)) : maximum));
  return true;
}

bool micro(Pair& pair, ContinuousControl& k, const Expected& row) {
  const int maximum = row.maximum, middle = maximum / 2;
  T5_CHECK(k.density() == Density::Micro && k.form() == Form::Rotary && k.isValueEditable());
  T5_CHECK(!k.knobBox().isEmpty() && !k.valueBox().isEmpty());
  const auto body = k.knobBox().getCentre();
  T5_CHECK(!k.valueBox().contains(body));

  T5_CHECK(drag(pair, k, maximum, false) && drag(pair, k, maximum, true));
  T5_CHECK(pair.host(middle));
  pair.begin();
  k.mouseDown(mouse(k, body, body));
  k.mouseDrag(mouse(k, body.translated(211, 0), body));
  k.tick();
  T5_CHECK(k.shownBase() == middle && pair.untouched());
  k.mouseUp(mouse(k, body.translated(211, 0), body));
  T5_CHECK(pair.committed(middle));

  for (int mode = 0; mode != 4; ++mode) {
    pair.begin();
    const auto down = body.translated(0, 220);
    k.mouseDown(mouse(k, body, body));
    k.mouseDrag(mouse(k, down, body));
    T5_CHECK(k.shownBase() == 0 && k.inGesture() && pair.untouched());
    switch (mode) {
      case 0: T5_CHECK(k.keyPressed(Keys(Keys::escapeKey))); break;
      case 1: cancelTensorGesture(k); break;
      case 2: k.focusLost(juce::Component::focusChangedDirectly); break;
      case 3: k.setVisible(false); k.setVisible(true); break;
    }
    k.mouseUp(mouse(k, down, body));
    T5_CHECK(!k.inGesture() && pair.reflect(middle) && pair.untouched());
  }

  for (int code : {Keys::leftKey, Keys::rightKey, Keys::upKey, Keys::downKey}) {
    pair.begin();
    T5_CHECK(k.keyPressed(Keys(code)));
    T5_CHECK(pair.committed(middle + (code == Keys::leftKey || code == Keys::downKey ? -1 : 1)));
  }
  T5_CHECK(pair.host(row.initial == maximum ? 0 : maximum));
  pair.begin();
  T5_CHECK(k.keyPressed(Keys(Keys::deleteKey)) && pair.committed(row.initial));
  pair.begin();
  k.mouseDoubleClick(mouse(k, body, body, 0, 2));
  T5_CHECK(pair.committed(row.initial));
  for (int mod : {Mods::commandModifier, Mods::ctrlModifier}) {
    pair.begin();
    k.mouseDown(mouse(k, body, body, mod));
    k.mouseUp(mouse(k, body, body, mod));
    T5_CHECK(!k.inGesture() && pair.committed(row.initial));
  }

  T5_CHECK(pair.host(0));
  const int value = idx(pair.id) == 748 ? 35243 : idx(pair.id) == 749 ? 52719 : middle;
  T5_CHECK(enter(pair, k, juce::String(value), value, false, false));
  T5_CHECK(enter(pair, k, juce::String(maximum), maximum, true, false));
  T5_CHECK(enter(pair, k, juce::String(value), 0, false, true));
  T5_CHECK(enter(pair, k, juce::String(maximum + 1), 0, false, false));
  T5_CHECK(enter(pair, k, "4.5", 0, false, false));
  T5_CHECK(enter(pair, k, "7abc", 0, false, false));

  // Automatisation du paramètre cible au milieu du geste. L'aperçu garde
  // sa valeur locale, puis le refus tardif rend la main à l'hôte.
  pair.begin();
  k.mouseDown(mouse(k, body, body));
  k.mouseDrag(mouse(k, body.translated(0, -220), body));
  auto* parameter = pair.p.parameters().param(idx(pair.id));
  parameter->setValueNotifyingHost(parameter->convertTo0to1(static_cast<float>(middle)));
  k.tick();
  T5_CHECK(k.shownBase() == maximum && pair.log.match(pair.id, "V", 0));
  k.mouseUp(mouse(k, body.translated(0, -220), body));
  T5_CHECK(!k.inGesture() && pair.reflect(middle));
  T5_CHECK(pair.log.match(pair.id, idx(pair.id) == 736 ? "V[]" : "V", 0));
  T5_CHECK(pair.p.beginTensorEdit().revision() == pair.revision && !pair.p.canUndo() && pair.p.canRedo() == pair.redo);
  return true;
}

bool words(Machine& rig) {
  auto& p = rig.p;
  auto& log = rig.log;
  for (std::uint32_t seed : {0u, 0xffffffffu, 0x89abcdefu}) {
    const auto revision = p.beginTensorEdit().revision();
    log.clear();
    T5_CHECK(p.setTensorSeed(seed));
    T5_CHECK(log.publications == 1 && log.events == "VV");
    T5_CHECK(log.targets.size() == 2 && log.targets[0] == 748 && log.targets[1] == 749);
    T5_CHECK(log.seeds.size() == 2 && log.seeds[0] == seed && log.seeds[1] == seed);
    const auto edit = p.beginTensorEdit();
    T5_CHECK(edit.revision() == revision + 2 && tensorSeed(edit.projection().params) == seed);
    T5_CHECK(p.parameters().base(748) == (seed >> 16) && p.parameters().base(749) == (seed & 65535u));
  }
  T5_CHECK(p.parameters().base(748) == 35243 && p.parameters().base(749) == 52719);
  return true;
}
}  // namespace controls

bool bindTest() {
  using namespace controls;
  Machine rig("BIND");
  const auto rows = contract();
  T5_CHECK(rig.p.getParameters().size() == 788 && rows.size() == 47);
  int integers = 0, booleans = 0, choices = 0, options = 0, automatic = 0;
  int i = 735;
  for (const auto& row : rows) {
    Pair pair(rig, static_cast<ParamId>(i));
    if (!pair.ready() || !pair.binding(row)) {
      std::fprintf(stderr, "  T5-BIND paramètre %d tensor.%s\n", i, row.key.c_str());
      return false;
    }
    automatic += rig.p.parameters().param(i)->isAutomatable();
    if (row.type() == ParamType::Bool) ++booleans;
    if (row.type() == ParamType::Int) ++integers;
    if (row.type() == ParamType::Choice) {
      ++choices;
      options += row.maximum + 1;
    }
    if (i == 780) T5_CHECK(integers == 17 && booleans == 14 && choices == 15 && options == 104 && automatic == 7);
    ++i;
  }
  T5_CHECK(rig.ctx.registry.empty() && integers == 17 && booleans == 15 && choices == 15 &&
           options == 104 && automatic == 8);
  std::printf("  46 + 1 commandes et alias, 17 entiers, 14 + 1 bascules, 15 choix, 104 options, 7 + 1 automatisables\n");
  return legacyControls();
}

bool microTest() {
  using namespace controls;
  Machine rig("MICRO");
  int i = 735, count = 0;
  for (const auto& row : contract()) {
    const auto id = static_cast<ParamId>(i++);
    if (row.type() != ParamType::Int) continue;
    Pair pair(rig, id);
    T5_CHECK(pair.ready());
    for (auto* bound : {pair.direct, pair.other}) {
      auto* knob = dynamic_cast<ContinuousControl*>(bound);
      if (!knob || !micro(pair, *knob, row)) {
        std::fprintf(stderr, "  T5-MICRO tensor.%s, %s\n", row.key.c_str(), bound == pair.direct ? "plaque" : "alias");
        return false;
      }
    }
    ++count;
  }
  T5_CHECK(count == 17 && rig.ctx.registry.empty() && words(rig));
  std::printf("  17 Micro et 17 alias, deux axes, Maj 1/10, annulations, saisie et graine 89ABCDEF\n");
  return true;
}
}  // namespace t5
