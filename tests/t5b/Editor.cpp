// T5b. Le processus d'hébergement n'est lié à aucun des deux plugins.
// Chaque appel charge exactement un module et consigne aussi les paramètres JUCE.
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#if defined(T5B_HOST)
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>
#else
#define T5_EDITOR_FIXTURE
#include "t5/Support.h"
#include "core/RandomContext.h"
#include "core/WtAssets.h"
#include "engine/ModRuntime.h"
#include "support/TensorTestAccess.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "ui/SymbioticLook.h"
#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace sbd;
namespace fs = std::filesystem;
using Str = std::string;
constexpr ParamId power = ParamId::TensorEnabled;
static_assert(kNumSoundParams == 735 && kTensorEnd == 782 && kNumParams == 788 && idx(power) == 781);
#define REQUIRE(...) do { if (!(__VA_ARGS__)) throw std::runtime_error( \
    Str("Editor.cpp:") + std::to_string(__LINE__) + " " #__VA_ARGS__); } while (false)

std::uint32_t numericId(const Str& stable) {
  std::uint32_t h = 0;
  for (unsigned char c : stable) h = h * 31 + c;
  return h & 0x7fffffffu;
}

bool automatic(int i) { return i >= 782 ? true : i >= 735 ? (i <= 741 || i == 781) : paramSpec(i).automatable; }

// U1 A1. Référentiel du banc indépendant des noms publiés par le produit.
struct EnvelopeName { Str previous, current; };
const std::map<Str, EnvelopeName>& envelopeNames() {
  static const auto names = [] {
    std::map<Str, EnvelopeName> result;
    const char* keys[]{"wt", "fm", "aux1", "aux2"};
    const char* old[]{"WT", "FM", "AUX1", "AUX2"};
    const struct { const char *id, *title; } fields[]{
      {"delay","Delay"}, {"attack","Attack"}, {"hold","Hold"}, {"decay","Decay"},
      {"sustain","Sustain"}, {"release","Release"}, {"curve","Curve"}, {"loop","Loop"},
      {"trigger","Trigger"}, {"sync","Tempo Sync"}, {"attack.curve","Attack Curve"},
      {"decay.curve","Decay Curve"}, {"release.curve","Release Curve"}};
    for (int i = 0; i < 4; ++i) for (auto f : fields)
      result.emplace(Str("env.") + keys[i] + "." + f.id,
                     EnvelopeName{Str("ENV ") + old[i] + " " + f.title,
                                  "ENV " + std::to_string(i + 1) + " " + f.title});
    REQUIRE(result.size() == 52);
    return result;
  }();
  return names;
}

PluginState playable() {
  auto s = defaultState();
  tensor::Pattern a;
  a.length = 64;
  for (int i = 0; i < 64; ++i) {
    a.steps[i] = 128 + 54;
    a.articulation[i] = {118, 99, false, 100};
  }
  REQUIRE(editTensorMemory(s.tensor, 0, a).changed());
  tensor::Pattern decoded;
  REQUIRE(s.tensor.memories[0].decode(decoded) && decoded.length == 64);
  for (int i = 0; i < 64; ++i) {
    const auto& gate = decoded.articulation[i];
    REQUIRE(decoded.steps[i] == 128 + 54 && gate.level == 118 && gate.lengthPercent == 99 &&
            !gate.tie && gate.probability == 100);
  }
  return s;
}

// Chaque ligne se termine par un bloc, même les répétitions à l'identique.
const std::vector<std::vector<float>> sequence{
    {0}, {.499f}, {.5f}, {.501f}, {1}, {1}, {1, 0}, {0}, {0, 1}, {.5f, .499f}};

struct Listeners final : juce::AudioProcessorParameter::Listener {
  juce::AudioProcessor& owner;
  int first;
  Str calls;
  std::vector<int> indices;
  explicit Listeners(juce::AudioProcessor& p, int lo = 0) : owner(p), first(lo) {
    for (auto* a : p.getParameters()) if (a->getParameterIndex() >= first && (first!=735 || a->getParameterIndex()<782)) a->addListener(this);
  }
  ~Listeners() override {
    for (auto* a : owner.getParameters()) if (a->getParameterIndex() >= first && (first!=735 || a->getParameterIndex()<782)) a->removeListener(this);
  }
  void parameterValueChanged(int index, float) override { calls += 'V'; indices.push_back(index); }
  void parameterGestureChanged(int index, bool down) override { calls += down ? '[' : ']'; indices.push_back(index); }
  void expect(Str expected, int index = 781) {
    REQUIRE(calls == expected && std::all_of(indices.begin(), indices.end(), [index](int i) { return i == index; }));
    calls.clear();
    indices.clear();
  }
};

#if defined(T5B_HOST)
using Plugin = juce::AudioPluginInstance;
struct Playing final : juce::AudioPlayHead {
  int sample = 0;
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo info;
    info.setIsPlaying(true);
    info.setTimeInSamples(sample);
    info.setBpm(120);
    info.setPpqPosition(sample / 24000.);
    info.setPpqPositionOfLastBarStart(0.);
    info.setTimeSignature(TimeSignature{4, 4});
    return info;
  }
};

// Ne pas déduire le bit du cache du contrôleur VST3 (valeur normalisée
// continue). Demander après chaque bloc l'état effectivement pris par IComponent.
PluginState observed(Plugin& p) {
  juce::MemoryBlock data;
  p.getStateInformation(data);
  auto xml = juce::AudioProcessor::getXmlFromBinary(data.getData(), static_cast<int>(data.getSize()));
  REQUIRE(xml && xml->hasTagName("VST3PluginState"));
  auto* component = xml->getChildByName("IComponent");
  juce::MemoryBlock chunk;
  REQUIRE(component && chunk.fromBase64Encoding(component->getAllSubText()));
  Str text(static_cast<const char*>(chunk.getData()), chunk.getSize());
  const auto end = text.find("\nend\n");
  REQUIRE(end != Str::npos);
  PluginState state;
  Str error;
  REQUIRE(decodeState(text.substr(0, end + 5), state, error));
  return state;
}

void inject(Plugin& p, const PluginState& s) {
  const auto text = encodeState(s, "T5B");
  juce::XmlElement state("VST3PluginState");
  state.createNewChildElement("IComponent")->addTextElement(
      juce::MemoryBlock(text.data(), text.size()).toBase64Encoding());
  juce::MemoryBlock data;
  juce::AudioProcessor::copyXmlToBinary(state, data);
  p.setStateInformation(data.getData(), static_cast<int>(data.getSize()));
  REQUIRE(observed(p) == s);
}

bool process(Plugin& p, Playing& head) {
  juce::AudioBuffer<float> audio(2, 64);
  audio.clear();
  juce::MidiBuffer midi;
  p.processBlock(audio, midi);
  head.sample += 64;
  for (int ch = 0; ch < 2; ++ch)
    for (int i = 0; i < 64; ++i) REQUIRE(std::isfinite(audio.getSample(ch, i)));
  return audio.getMagnitude(0, 64) > 0;
}

void hosted(const char* bundle, const fs::path& out, int count) {
  REQUIRE(count == 781 || count == 788);
  juce::VST3PluginFormatHeadless format;
  juce::OwnedArray<juce::PluginDescription> types;
  format.findAllTypesForFile(types, juce::String(bundle));
  REQUIRE(types.size() == 1 && types[0]->isInstrument && types[0]->name == "SUBDESTRUCKT" &&
          types[0]->manufacturerName == "Labtechno");
  juce::String error;
  Playing clock, other;
  const auto open = [&](Playing& head) {
    auto p = format.createInstanceFromDescription(*types[0], 48000, 64, error);
    REQUIRE(p);
    p->setPlayHead(&head);
    p->setRateAndBufferSizeDetails(48000, 64);
    p->prepareToPlay(48000, 64);
    return p;
  };
  auto p = open(clock), b = open(other);
  std::ofstream product(out), technical(out.string() + ".juce"), log(out.string() + ".blocs");
  std::map<std::uint32_t, int> names;
  for (int i = 0; i < kNumParams; ++i) REQUIRE(names.emplace(numericId(paramSpec(i).stableId), i).second);
  std::vector<juce::AudioProcessorParameter*> params;
  int position = 0, envelopes = 0;
  for (auto* q : p->getParameters()) {
    auto* hp = dynamic_cast<juce::HostedAudioProcessorParameter*>(q);
    REQUIRE(hp && q->getParameterIndex() == position);
    const auto id = static_cast<std::uint32_t>(hp->getParameterID().getLargeIntValue());
    const auto found = names.find(id);
    auto& output = found == names.end() ? technical : product;
    output << position++ << '\t' << id << '\t' << q->getName(256).toStdString() << '\t'
           << q->getLabel().toStdString() << '\t' << std::hexfloat << q->getDefaultValue()
           << '\t' << q->getNumSteps() << '\t' << q->isAutomatable() << '\n';
    if (found == names.end()) continue;
    const int i = found->second;
    REQUIRE(i == static_cast<int>(params.size()) && i < count);
    Str expected = paramSpec(i).name;
    const auto it = envelopeNames().find(paramSpec(i).stableId);
    if (it != envelopeNames().end()) {
      REQUIRE(expected == it->second.current);
      if (count == 781) expected = it->second.previous;
      ++envelopes;
    }
    REQUIRE(q->getName(256) == juce::String(expected) && q->isAutomatable() == automatic(i));
    if (filterTypeId(static_cast<ParamId>(i))) REQUIRE(q->getNumSteps()==(count==781?5:6) && !q->isAutomatable());
    params.push_back(q);
  }
  REQUIRE(static_cast<int>(params.size()) == count && envelopes == 52);
  REQUIRE(observed(*p).params[power] == 0 && observed(*b).params[power] == 0);
  if (count == 788) {
    auto* key = params[781];
    REQUIRE(key->getDefaultValue() == 0 && key->getNumSteps() == 2 && key->getLabel().isEmpty());
    auto model = playable();
    inject(*p, model);
    inject(*b, model);
    Listeners a(*p), isolated(*b);
    for (const auto& writes : sequence) {
      for (float v : writes) { key->setValue(v); log << v << ' '; }
      const bool expected = writes.back() >= .5f;
      model.params[power] = expected;
      const bool sound = process(*p, clock);
      auto image = observed(*p);
      log << "=> " << image.params[power] << " @" << clock.sample - 64 << " audio=" << sound << '\n';
      REQUIRE(image == model && !process(*b, other) && observed(*b).params[power] == 0);
      a.expect("");
      isolated.expect("");
    }
    // Une mémoire remplie, aucune entrée MIDI. L'instance témoin reste éteinte.
    key->setValue(1);
    bool active = false;
    for (int i = 0; i < 128; ++i) {
      active |= process(*p, clock);
      REQUIRE(!process(*b, other));
    }
    REQUIRE(active && observed(*p).params.flag(power) && observed(*b) == playable());
    a.expect("");
    isolated.expect("");
  }
  {
    Listeners a(*p);
    for (int i = 735; i <= 741; ++i) {
      const auto& spec = paramSpec(i);
      const bool high = spec.defaultValue != spec.maxValue;
      params[i]->setValue(high ? 1.f : 0.f);
      process(*p, clock);
      REQUIRE(observed(*p).params.v[i] == (high ? spec.maxValue : spec.minValue));
      REQUIRE(observed(*b).params.v[i] == spec.defaultValue);
      a.expect("");
    }
  }
  p->releaseResources();
  b->releaseResources();
  product.close();
  technical.close();
  log.close();
  REQUIRE(product && technical && log);
}
}  // namespace

int main(int argc, char** argv) {
  juce::MessageManager::getInstance();
  int exit = 0;
  try {
    REQUIRE(argc == 4);
    hosted(argv[1], argv[2], std::stoi(argv[3]));
  } catch (const std::exception& e) {
    std::fprintf(stderr, "Hôte T5b : %s\n", e.what());
    exit = 1;
  }
  juce::MessageManager::deleteInstance();
  return exit;
}
#else
using namespace t5::editor;
using Processor = SubdestrucktProcessor;
using TestRect = juce::Rectangle<int>;
fs::path repo, proof, hostProgram, previousVst, currentVst, writerProgram;
juce::String path(const fs::path& p) { return juce::String(p.string()); }

Str readBytes(const fs::path& p) {
  std::ifstream in(p, std::ios::binary);
  if (!in) throw std::runtime_error("Lecture " + p.string());
  return Str(std::istreambuf_iterator<char>(in), {});
}

void command(const juce::StringArray& args) {
  juce::ChildProcess child;
  REQUIRE(child.start(args));
  const auto output = child.readAllProcessOutput();
  const bool finished = child.waitForProcessToFinish(30000);
  if (!finished || child.getExitCode() != 0)
    throw std::runtime_error((args.joinIntoString(" ") + "\n" + output).toStdString());
}

Str prefix(const Str& s, int lines) {
  std::size_t pos = 0;
  while (lines--) {
    pos = s.find('\n', pos);
    REQUIRE(pos != Str::npos);
    ++pos;
  }
  return s.substr(0, pos);
}
void frozen(const Str& s, int n, const char* hash) {
  const auto bytes = prefix(s, n);
  REQUIRE(sha256Hex(bytes.data(), bytes.size()) == hash);
}

void restore(Processor& p, const Str& bytes) {
  p.setStateInformation(bytes.data(), static_cast<int>(bytes.size()));
}

void registry() {
  struct File { const char* name; int n; const char *old735, *old781; };
  const File files[]{
    {"source/core/ParamTable.inc", 788, "11a1da17c324c88e05b9366bc595892bf108ce35ed6bed0663ef91a858b58ea3",
     "b7ae4196656b399f1c6626416e2370763e6bb91b395e01f76aead592f00dd4dc"},
    {"tests/core/expected_param_ids.txt", 785, "8af3f56fbb842a72e616a712f5fca3d0a87bb79ca227601963b03e48c3322128",
     "831136eff64d7cbe2ef69d505850c88250f78b4968014c9ae23fe08fbd39042c"},
    {"tests/host/expected_vst3_param_ids.txt", 786, "1423199faf1bf6979fcfc78760d3a0ea74cb3beff81787d0e6c751ad4649dba7",
     "4ef865e55d1372964670bfa5d53c72ae318d23217d8e0c399616351b5c73e4bc"}};
  for (int pass = 0; pass <= 2; ++pass) {
    if (pass) command({"python3", path(repo / "tools/gen_params.py"), "--output-root", path(fs::absolute("gen"))});
    for (const auto& f : files) {
      auto text = readBytes(repo / f.name);
      const int total = &f == files ? 798 : f.n + 7;
      REQUIRE(prefix(text,total)==text);
      frozen(text,total,&f==files ? "9c0b0cee4c54f29ac3adb243e2c26cf17a9d247cfc04a6a9054b5c7c2d47b3c7" :
             &f==files+1 ? "5e7e39d8933439040c75367640f1f4fd7a9c6546ebd02d58cbfad307e31a3f33" :
                           "4dfa31b3617165c99909202b1c4832b22a31f114c182c59f010fd5dfd71dda14");
      if (&f == files) {
        frozen(text, 742, "03b4d64e701c3a56ee5920676d81c42e1b9f2a5a0cfa0a6baad32cf760ca15be");
        frozen(text, 788, "203d46eb7272503c3c100ef431609a6b69a1be13713ac58d4e04db8bd9ccabe9");
        frozen(text, 789, "505741d015e3f0dc384ee52b9a8326f0ccc1880d049296fdb82f615991b72633");
        // Rétablir seulement le troisième champ de chaque ligne attendue.
        for (const auto& [id, name] : envelopeNames()) {
          const Str key = ", \"" + id + "\", \"" + name.current + "\", ParamType::";
          const auto at = text.find(key);
          REQUIRE(at != Str::npos && text.find(key, at + 1) == Str::npos);
          text.replace(at, key.size(), ", \"" + id + "\", \"" + name.previous + "\", ParamType::");
        }
      }
      frozen(text, f.n - 46, f.old735);
      frozen(text, f.n, f.old781);
    }
    if (pass) for (auto file : {"source/core/ParamTable.inc", "docs/generated/PARAMETERS.md"})
      REQUIRE(readBytes(fs::path("gen") / file) == readBytes(repo / file));
  }
  auto p = std::make_unique<Processor>(fs::absolute("registre").string());
  REQUIRE(p->getParameters().size() == kNumParams);
  std::istringstream labels(readBytes(repo / files[1].name)), ids(readBytes(repo / files[2].name));
  // Les deux témoins contiennent aussi les commentaires MM-3 et MM-4
  // au milieu des données. Les empreintes ci-dessus les incluent.
  const auto row = [](std::istream& input) {
    Str line;
    do { REQUIRE(std::getline(input, line)); } while (line.rfind("#", 0) == 0);
    return std::istringstream(line);
  };
  Str sid, vst, type, extra;
  std::set<Str> seen, names;
  std::set<std::uint32_t> hashes;
  int version = 0;
  std::uint32_t hash = 0, powerHash = 0;
  const char* types[]{"Float","Choice","Bool","Int"};
  for (int i = 0; i < kNumParams; ++i) {
    const auto& spec = paramSpec(i);
    auto label = row(labels), id = row(ids);
    REQUIRE((label >> sid >> type >> version) && !(label >> extra));
    REQUIRE((id >> vst >> hash) && !(id >> extra));
    if(i==781) powerHash=hash;
    if(filterTypeId(static_cast<Id>(i))) {
      REQUIRE(!spec.automatable && spec.defaultValue==0 && spec.minValue==0 && spec.maxValue==5 &&
              Str(spec.choices)=="Off|F1 Multimode|F2 Comb|F3 Nonlinear|F4 Modal|F5 Formant");
    }
    REQUIRE(sid == vst && sid == spec.stableId && version == spec.version && type == types[int(spec.type)]);
    REQUIRE(seen.insert(sid).second && names.insert(spec.name).second && hashes.insert(hash).second && hash == numericId(sid));
    const auto* a = p->parameters().param(i);
    REQUIRE(a == p->getParameters()[i] && a->getParameterIndex() == i && a->getParameterID() == juce::String(sid));
    REQUIRE(a->getName(256) == juce::String(spec.name) && a->getVersionHint() == version);
    REQUIRE(a->isAutomatable() == automatic(i) && spec.automatable == automatic(i));
    const auto range = a->getNormalisableRange();
    REQUIRE(range.start == spec.minValue && range.end == spec.maxValue && a->getDefaultValue() == a->convertTo0to1(spec.defaultValue));
    if (i == idx(Id::OutLimiter)) REQUIRE(spec.defaultValue == 0.f && p->parameters().base(i) == 1.f);
    else REQUIRE(p->parameters().base(i) == spec.defaultValue);
    if (spec.type != ParamType::Float) REQUIRE(a->getNumSteps() == int(spec.maxValue - spec.minValue + 1));
  }
  REQUIRE(!(labels >> sid) && !(ids >> vst));
  const auto& last = paramSpec(power);
  REQUIRE(numericId("tensor.enabled") == 1612275372u && powerHash == 1612275372u && hash == 680847289u && Str(last.stableId) == "tensor.enabled");
  REQUIRE(Str(last.name) == "TENSOR On/Off" && last.version == 10 && last.type == ParamType::Bool &&
          last.domain == Domain::Disc && last.rates == kRateEvent && last.smoothingMs == 0 && last.defaultValue == 0 &&
          last.minValue == 0 && last.maxValue == 1 && Str(last.presetScope) == "project" && Str(last.group) == "tensor" &&
          !last.randomizable && !last.modScale && last.automatable);
}

void host() {
  for (int i = 0; i < 2; ++i) {
    Fixture f(i ? "wrapper" : "ferme"), other(i ? "isole" : "sans-vue");
    REQUIRE(f.ready() && other.ready());
    if (!i) { f.close(); other.close(); }
    const auto s = playable();
    restore(f.p, encodeState(s, "T5B"));
    restore(other.p, encodeState(s, "T5B"));
    f.clock.running = other.clock.running = true;
    f.advance(2);
    other.advance(2);
    Listeners calls(f.p), untouched(other.p);
    auto* param = f.p.parameters().param(781);
    for (const auto& writes : sequence) {
      auto& bridge = TensorTestAccess::bridge(f.p.engine());
      const auto before = bridge.batches();
      for (float v : writes) param->setValueNotifyingHost(v);
      bool expected = writes.back() >= .5f;
      f.advance(1);
      other.advance(1);
      REQUIRE(f.p.parameters().base(781) == float(expected) && f.p.snapshotState().params.flag(power) == expected);
      REQUIRE(bridge.batches() == before + int(expected));
      if (i) {
        f.m->refreshNow();
        other.m->refreshNow();
        REQUIRE((f.view->readout().origin == "OFF") != expected && other.view->readout().origin == "OFF");
      }
      REQUIRE(!f.p.canUndo() && !f.p.canRedo() && other.p.snapshotState() == s);
      calls.expect(Str(writes.size(), 'V'));
      untouched.expect("");
    }
    for (int n = 735; n < 781; ++n) {
      auto* q = f.p.parameters().param(n);
      REQUIRE(q->isAutomatable() == (n <= 741));
      if (n > 741) continue;
      const auto& spec = paramSpec(n);
      q->setValueNotifyingHost(spec.defaultValue == spec.maxValue ? 0.f : 1.f);
      f.advance(1);
      if (i) f.m->refreshNow();
      REQUIRE(f.p.parameters().base(n) == (spec.defaultValue == spec.maxValue ? spec.minValue : spec.maxValue));
      REQUIRE(!f.p.canUndo() && !f.p.canRedo() && other.p.snapshotState() == s);
      calls.expect("V", n);
      untouched.expect("");
    }
  }
  const auto old = proof / "VST3-c76bf80.tsv", now = proof / "VST3-T5b.tsv";
  REQUIRE(!fs::equivalent(previousVst, currentVst));
  command({path(hostProgram), path(previousVst), path(old), "781"});
  command({path(hostProgram), path(currentVst), path(now), "788"});
  const auto current = readBytes(now);
  REQUIRE(prefix(current, 788) == current);
  auto common = prefix(current, 781);
  for (const auto& [sid, name] : envelopeNames()) {
    const Str key = "\t" + std::to_string(numericId(sid)) + "\t";
    const auto at = common.find(key + name.current + "\t");
    REQUIRE(at != Str::npos);
    common.replace(at + key.size(), name.current.size(), name.previous);
  }
  for (auto type : {Id::FltWtType,Id::FltFmType,Id::FltGlType}) {
    const auto key="\t"+std::to_string(numericId(paramSpec(type).stableId))+"\t";
    const auto pos=common.find(key);
    REQUIRE(pos!=Str::npos && common.find(key,pos+1)==Str::npos);
    const auto end=common.find('\n',pos);
    REQUIRE(end!=Str::npos && common.substr(end-4,4)=="\t6\t0");
    common[end-3]='5';
  }
  REQUIRE(common == readBytes(old));

  // L'ajout historique de tensor.enabled et des six réglages Formant décale de 7 les seules positions
  // des paramètres techniques. Vérifier leurs 2 081 lignes dans l'ordre.
  std::istringstream previous(readBytes(old.string() + ".juce")), next(readBytes(now.string() + ".juce"));
  Str a, b;
  for (int i = 0; i < 2081; ++i) {
    REQUIRE(std::getline(previous, a) && std::getline(next, b));
    REQUIRE(a.rfind(std::to_string(i + 781) + "\t", 0) == 0);
    REQUIRE(b == std::to_string(i + 788) + a.substr(a.find('\t')));
  }
  REQUIRE(!std::getline(previous, a) && !std::getline(next, b));
}

constexpr auto writer = "T2-REF-01";
Str header(int v) { return "SUBDESTRUCKT_STATE " + std::to_string(v) + "\n"; }
Str changed(Str bytes, const Str& from, const Str& replacement) {
  const auto pos = bytes.find(from);
  REQUIRE(pos != Str::npos);
  return bytes.replace(pos, from.size(), replacement);
}
PluginState decode(const Str& bytes, int version, bool bit) {
  auto s = playable();
  s.params[power] = !bit;
  Str reason;
  if (!decodeState(bytes, s, reason)) throw std::runtime_error("Lecture v" + std::to_string(version) + " " + reason);
  REQUIRE(s.sourceVersion == version && s.tensorSection == (version >= 9) && s.params[power] == float(bit));
  return s;
}
void canonical(const PluginState& s, int v, const Str& expected = {}) {
  const auto text = encodeState(s, writer);
  REQUIRE(text.rfind(header(v), 0) == 0 && (expected.empty() || text == expected));
  const auto first = decode(text, v, s.params.flag(power));
  REQUIRE(first == s && first.hasInstance && encodeState(first, writer) == text);
  const auto second = decode(encodeState(first, writer), v, s.params.flag(power));
  REQUIRE(second == first && encodeState(second, writer) == text);
}

// Tous les préfixes v1–v8 dérivent de l'écrivain c76bf80. La v1 n'avait
// ni instance, ni matrice. Une version ne connaît que ses paramètres.
Str historical(const Str& v6, int version) {
  std::istringstream input(v6);
  Str line, out = header(version);
  REQUIRE(std::getline(input, line) && line + "\n" == header(6));
  while (std::getline(input, line)) {
    if (line.rfind("param ", 0) == 0) {
      Id id;
      REQUIRE(findParam(line.substr(6, line.find(' ', 6) - 6), id));
      if (paramSpec(id).version > version) continue;
    } else if (version == 1 && line.rfind("topology ", 0) && line.rfind("route ", 0) && line != "end") continue;
    out += line + "\n";
  }
  return out;
}

void exportFromReference(const fs::path& dir, const char* mode) {
  REQUIRE(fs::create_directories(dir));
  if (Str(mode) == "export-v9") {
    REQUIRE(fs::create_directory(dir / "v9"));
    REQUIRE(fs::create_directory(dir / "draws-v9"));
  }
  command({path(writerProgram), mode, path(fs::absolute(dir))});
}
Str explicitBit(const Str& v9, bool bit) {
  auto result = changed(changed(v9, header(9), header(10)), "tensor_begin 1\n", "tensor_begin 2\n");
  return changed(result, "tensor_field mutation_distribution ",
                 Str("tensor_param tensor.enabled ") + (bit ? "1" : "0") + "\ntensor_field mutation_distribution ");
}
void state() {
  exportFromReference("v6", "export");
  exportFromReference("v8", "export-v8");
  exportFromReference("v9", "export-v9");
  auto p = std::make_unique<Processor>(fs::absolute("etat").string());
  REQUIRE(p->snapshotState().params[power] == 0);
  const auto v6 = readBytes("v6/v6-daw.state");
  for (int v = 1; v <= 7; ++v) {
    auto bytes = v < 6 ? historical(v6, v) : readBytes("v6/v" + std::to_string(v) + "-daw.state");
    const auto old = decode(bytes, v, false);
    REQUIRE(!old.hasTensorData() && old.tensor == TensorState{});
    if (v < 4)
      for (auto id : {Id::DstWt1D2FbMode, Id::DstWt2D2FbMode, Id::DstFm1D2FbMode, Id::DstFm2D2FbMode,
                      Id::DstGl1D2FbMode, Id::DstGl2D2FbMode}) REQUIRE(old.params[id] == 0);
    canonical(old, v == 7 ? 7 : 6, v < 6 ? Str{} : bytes);
    auto on = old;
    on.params[power] = 1;
    REQUIRE(on.hasTensorData());
    canonical(on, 10);
    restore(*p, encodeState(on, writer));
    REQUIRE(p->snapshotState() == on);
    restore(*p, bytes);
    REQUIRE(p->snapshotState() == old);
  }
  const auto blank = decode(changed(v6, header(6), header(8)), 8, false);
  canonical(blank, 6, v6);
  const auto constant = changed(readBytes("v9/v9/timing.state"), "tensor_param tensor.timing_swing 100\n",
                                "tensor_param tensor.timing_swing 0\n");
  const auto section = constant.substr(constant.find("tensor_begin 1\n"));
  REQUIRE(decode(constant, 9, false) == blank);
  canonical(blank, 6, v6);
  for (auto kind : {"source-", "via-"}) for (char c : {'a', 'b', 'c', 'd'}) {
    const auto suffix = Str(kind) + c + ".state";
    const auto original = readBytes("v8/daw-" + suffix), preset = readBytes("v8/preset-" + suffix);
    auto model = decode(original, 8, true);
    REQUIRE(model.mod.routes.size() == 1 && isTensorRoute(model.mod.routes[0]));
    canonical(model, 8, original);
    const auto patch = decode(preset, 8, false);
    REQUIRE(!patch.hasInstance && patch.mod == model.mod && encodeState(model, writer, StateScope::Preset) == preset);
    for (bool enabled : {true, false}) {
      auto on = model;
      auto& link = on.mod.routes.front();
      if (!enabled) { link.enabled = false; link.locked = true; link.viaAmount = 0; link.depth = 0; }
      // Depuis le preset (v8 indépendante du choix du bit), reprendre seulement
      // la ligne de liaison pour décliner le témoin initial désactivé.
      const auto line = [](const Str& text) {
        const auto start = text.find("\nmod ");
        REQUIRE(start != Str::npos);
        return text.substr(start + 1, text.find('\n', start + 1) - start - 1);
      };
      auto v8 = changed(original, line(original), line(encodeState(on, writer, StateScope::Preset)));
      REQUIRE(decode(v8, 8, true) == on);
      canonical(on, 8, v8);
      auto v9 = changed(v8, header(8), header(9));
      v9.replace(v9.size() - 4, 4, section);
      REQUIRE(decode(v9, 9, true) == on);
      auto off = on;
      off.params[power] = 0;
      canonical(off, 10, explicitBit(v9, false));
      restore(*p, v8);
      REQUIRE(p->snapshotState() == on && p->setTensorParameter(power, 0));
      const auto saved = p->encodeCurrentState(StateScope::Daw);
      REQUIRE(decode(saved, 10, false) == off);
      restore(*p, saved);
      REQUIRE(p->snapshotState() == off);
      on.mod.routes.clear();
      canonical(on, 10);
      on.params[power] = 0;
      canonical(on, 6);
    }
  }
  int files = 0;
  for (const Str family : {"timing", "output", "pattern", "policy", "mutation", "seed", "drift", "edit", "versions",
                            "counter", "config", "scopes", "alter", "b5", "c1", "complete"}) {
    const auto old = readBytes("v9/v9/" + family + ".state");
    const bool populated = family == "complete" || family == "b5" || family == "c1";
    auto model = decode(old, 9, populated);
    canonical(model, 10, explicitBit(old, populated));
    for (bool bit : {false, true}) {
      model.params[power] = bit;
      canonical(model, 10, explicitBit(old, bit));
    }
    auto prior = playable();
    prior.params[power] = 1;
    restore(*p, encodeState(prior, writer));
    REQUIRE(p->snapshotState() == prior);
    restore(*p, old);
    model.params[power] = populated;
    REQUIRE(p->snapshotState() == model);
    ++files;
  }
  REQUIRE(files == 16);
  constexpr int length[]{0, 132, 646, 902, 1030};
  for (int m = 0; m < 16; ++m) {
    tensor::Pattern a;
    a.length = 1;
    a.steps[63] = static_cast<std::uint8_t>(128 + m);
    a.curves[2].original[63] = static_cast<std::uint16_t>(44000 + m);
    a.curves[3].original[63] = static_cast<std::uint16_t>(55000 + m);
    char b[1031], c[517];
    tensor::encodePattern(a, b);
    tensor::encodeExtraCurves(a, c);
    for (int n = 0; n < 5; ++n) for (bool cd : {false, true}) {
      auto expected = blank;
      auto& item = expected.tensor.memories[m];
      item.pattern.assign(b, length[n]);
      if (n) item.pattern[1] = "01235"[n];
      if (cd) item.curvesCD = c;
      const auto key = "tensor_memory " + std::to_string(m) + " ";
      const auto old = changed(constant, key + "- -\n", key + (n ? item.pattern : "-") + " " + (cd ? c : "-") + "\n");
      expected.params[power] = n || cd;
      auto observed = decode(old, 9, n || cd);
      REQUIRE(observed == expected);
      tensor::Pattern pattern;
      REQUIRE(observed.tensor.memories[m].decode(pattern));
      if (n) REQUIRE(pattern.length == 1 && pattern.steps[63] == 128 + m);
      if (cd) REQUIRE(pattern.curves[2].original[63] == 44000 + m && pattern.curves[3].original[63] == 55000 + m);
      for (bool bit : {false, true}) {
        expected.params[power] = bit;
        const auto explicitData = explicitBit(old, bit);
        REQUIRE(decode(explicitData, 10, bit) == expected);
        if (!bit && !n && !cd) canonical(expected, 6, v6);
        else canonical(expected, 10, explicitData);
      }
    }
  }
}

void invalid() {
  exportFromReference("ref-bad", "export-v9");
  const auto old = readBytes("ref-bad/v9/timing.state");
  const auto good = explicitBit(old, true);
  auto sentinel = playable();
  sentinel.params[power] = 1;
  sentinel.streamCounters = {7, 11, 13};
  sentinel.sourceVersion = 4;
  sentinel.hasInstance = false;
  sentinel.tensorSection = true;
  const auto unchanged = [&](const PluginState& s) {
    return s == sentinel && s.sourceVersion == 4 && !s.hasInstance && s.tensorSection;
  };
  auto reject = [&](const Str& bytes) {
    auto out = sentinel;
    Str reason;
    if (decodeState(bytes, out, reason) || reason.empty() || !unchanged(out))
      throw std::runtime_error("Refus non atomique, taille " + std::to_string(bytes.size()) + " " + reason);
    return reason;
  };
  std::vector<Str> defects;
  const Str row = "tensor_param tensor.enabled 1\n";
  for (auto v : {"", "-1", "-0", "2", "01", "00", "+1", "+0", "0.5", "1.0", "1e0", "true", "1 ", " 1", "1\r", "1\t"})
    defects.push_back(changed(good, row, Str("tensor_param tensor.enabled ") + v + "\n"));
  defects.push_back(changed(good, row, ""));
  defects.push_back(changed(good, row, row + row));
  defects.push_back(changed(good, row, "tensor_param tensor.enable 1\n"));
  defects.push_back(changed(good, row, "tensor_param\ttensor.enabled 1\n"));
  defects.push_back(changed(changed(good, row, ""), "tensor_begin 2\n", "tensor_begin 2\n" + row));
  defects.push_back(changed(good, header(10), header(9)));
  defects.push_back(changed(old, header(9), header(10)));
  defects.push_back(changed(good, "tensor_begin 2\n", "tensor_begin 1\n"));
  defects.push_back(changed(old, "tensor_begin 1\n", "tensor_begin 2\n"));
  defects.push_back(changed(old, "tensor_field mutation_distribution ", row + "tensor_field mutation_distribution "));
  REQUIRE(!reject(changed(good, header(10), header(11))).empty());
  REQUIRE(reject(changed(good, header(10), header(12))).find("format 12") != Str::npos);
  for (int v : {9, 10}) {
    const auto& text = v == 9 ? old : good;
    decode(text, v, v == 10);
    for (std::size_t n = 0; n < text.size(); ++n) reject(text.substr(0, n));
    const auto pos = text.find("tensor_begin ");
    REQUIRE(pos != Str::npos);
    for (int n : {32768, 32769}) {
      const auto tail = Str(n, 'X') + "end\n";
      const auto reason = reject(text.substr(0, pos) + tail);
      REQUIRE((reason.find("32 KiB") != Str::npos) == (n > 32768));
      if (n == 32768) REQUIRE(reason.find("en-tete") != Str::npos);
    }
    defects.push_back(changed(text, "scope daw", "scope preset"));
    defects.push_back(changed(text, "scope daw", "scope inattendu"));
    defects.push_back(changed(text, "tensor_end\nend\n", "tensor_end\r\nend\n"));
    defects.push_back(changed(text, "tensor_end\nend\n", "tensor_end\nend\r\n"));
    defects.push_back(text + "\n");
    defects.push_back(text + "X");
    defects.push_back(text + '\0');
    PresetInfo info;
    info.path = fs::absolute("projet.sdpreset").string();
    { std::ofstream out(info.path, std::ios::binary); out << text; out.close(); REQUIRE(out); }
    auto result = sentinel;
    Str error;
    REQUIRE(!PresetLibrary(fs::current_path().string()).load(info, result, error) && unchanged(result) &&
            error == "ligne scope invalide (preset, TENSOR v" + std::to_string(v) + ")");
  }
  Fixture f("invalide"), twin("intact");
  for (auto* a : {&f, &twin}) {
    REQUIRE(a->ready());
    restore(a->p, encodeState(sentinel, writer));
    REQUIRE(a->p.setTensorParameter(Id::TensorTimingSwing, 7));
    REQUIRE(a->p.copyTensor().status == TensorStatus::Copied);
    a->clock.running = true;
    a->advance(4);
  }
  const auto before = f.p.snapshotState();
  const auto revision = f.p.engine().tensorRevision();
  Listeners calls(f.p);
  for (const auto& text : defects) {
    reject(text);
    restore(f.p, text);
    REQUIRE(f.p.lastMessage().rfind("Etat refuse", 0) == 0 && f.p.engine().tensorRevision() == revision);
    REQUIRE(f.p.snapshotState() == before && f.p.canUndo() && !f.p.canRedo());
    f.advance(1);
    twin.advance(1);
    for (int ch = 0; ch < 2; ++ch)
      REQUIRE(!std::memcmp(f.audio.getReadPointer(ch), twin.audio.getReadPointer(ch), 64 * sizeof(float)));
    calls.expect("");
  }
  REQUIRE(f.p.undo() && f.p.snapshotState() == sentinel && !f.p.canUndo());
  REQUIRE(f.p.selectTensorMemory(3) && f.p.pasteTensor(f.p.beginTensorEdit()).changed());
  REQUIRE(f.p.snapshotState().tensor.memories[3] == sentinel.tensor.memories[0]);
}

// Campagne T3-R2 reproduite pour chaque état du bouton. Le témoin des
// liaisons protégées utilise les lignes sérialisées, jamais isTensorRoute.
PluginState loaded(bool full, bool bit) {
  auto s = defaultState();
  s.bank = "factory:basic";
  s.params[Id::WtX] = .375f;
  s.streamCounters = {7, 11, 13};
  for (int i = 735; i < 781; ++i) {
    const auto& spec = paramSpec(i);
    s.params.v[i] = spec.defaultValue == spec.maxValue ? spec.minValue : spec.maxValue;
  }
  s.params[power] = bit;
  s.params[Id::TensorMasterSeedHi] = 35243;
  s.params[Id::TensorMasterSeedLo] = 52719;
  auto& t = s.tensor;
  t.editFollow = false;
  t.editMemory = 11;
  t.alterAmount = 81;
  t.alterMode = t.curveCharacter = 1;
  t.randomScope = 3;
  t.alterScope = 4;
  t.randomGenerationVersion = "05";
  t.alterGenerationVersion = "02";
  t.compositionState = "0189ABCDEF12345678";
  t.randomV3Config = "245401025021";
  for (int m = 0; m < 16; ++m) {
    tensor::Pattern a;
    a.length = static_cast<std::uint8_t>(17 + m);
    a.steps[0] = static_cast<std::uint8_t>(128 + 36 + m);
    a.steps[63] = static_cast<std::uint8_t>(128 + 100 + m);
    a.articulation[63] = {127, 99, true, 11};
    for (int c = 0; c < 4; ++c) {
      auto& curve = a.curves[c];
      curve.linear = (m & (1 << c)) != 0;
      curve.original[0] = static_cast<std::uint16_t>(1000 + c * 4096 + m);
      curve.original[63] = static_cast<std::uint16_t>(65535 - m - c);
    }
    REQUIRE(editTensorMemory(t, m, a).changed());
  }
  ModRoute ordinary;
  ordinary.source = ModSource::Velocity;
  ordinary.dest = Id::WtLevel;
  ordinary.depth = -.5f;
  ordinary.rate = full ? ModRate::Audio : ModRate::Control;
  REQUIRE(modAdd(s.mod, ordinary).ok);
  const ModSource tracks[]{ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD};
  for (int i = 0; i < (full ? 63 : 12); ++i) {
    ModRoute route;
    route.source = i % 3 == 1 ? ModSource::Lfo1 : tracks[i % 4];
    route.via = i % 3 == 0 ? ModSource::Velocity : tracks[(i + 1) % 4];
    route.viaAmount = i % 3 == 1 ? 0.f : .25f;
    route.dest = Id::WtLevel;
    route.depth = float(i + 1) / 64;
    route.invert = i % 2 == 0;
    route.smoothMs = 7.5f;
    route.locked = i == 5;
    route.enabled = full || i != 3;
    route.rate = full && i < 16 ? ModRate::Audio : ModRate::Control;
    REQUIRE(modAdd(s.mod, route).ok);
  }
  if (full) {
    auto fewer = s.mod;
    fewer.routes.erase(fewer.routes.begin());
    REQUIRE(compileModMatrix(s.mod)->status[16] == unsigned(ModInactive::AudioRateBudget));
    REQUIRE(compileModMatrix(fewer)->status[15] == unsigned(ModInactive::Active));
  }
  return s;
}
Str links(const PluginState& s) {
  const auto status = compileModMatrix(s.mod);
  Str line, signature;
  std::size_t n = 0;
  std::istringstream input(encodeState(s, writer));
  while (std::getline(input, line)) if (line.rfind("mod ", 0) == 0) {
    REQUIRE(n < status->status.size());
    if (line.find("tensor.") != Str::npos) signature += line + " " + std::to_string(status->status[n]) + "\n";
    ++n;
  }
  REQUIRE(n == s.mod.routes.size());
  return signature;
}
Str project(const PluginState& s) {
  const auto bytes = encodeState(s, writer);
  const auto offset = bytes.find("\ntensor_begin 2\n");
  REQUIRE(offset != Str::npos);
  return bytes.substr(offset);
}

void campaign(bool bit) {
  auto processor = std::make_unique<Processor>(fs::absolute(bit ? "r2-on" : "r2-off").string());
  auto& p = *processor;
  p.prepareToPlay(48000, 64);
  int draws = 0, evolves = 0, rewired = 0, skipped = 0;
  int moves[]{0, 0, 0};
  for (bool full : {false, true}) {
    auto expected = loaded(full, bit);
    restore(p, encodeState(expected, writer));
    const auto revision = p.engine().tensorRevision();
    const auto signature = links(expected);
    REQUIRE(std::count(signature.begin(), signature.end(), '\n') == (full ? 63 : 12));
    auto raw = project(expected);
    Listeners calls(p, 735), added(p,782);
    const auto check = [&](bool keepLinks = true) {
      auto s = p.snapshotState();
      REQUIRE(!std::memcmp(s.params.v.data() + 735, expected.params.v.data() + 735, 47 * sizeof(float)));
      REQUIRE(s.tensor == expected.tensor && project(s) == raw && p.engine().tensorRevision() == revision);
      REQUIRE(!keepLinks || links(s) == signature);
      const auto bytes = encodeState(s, writer, StateScope::Preset);
      REQUIRE(!bytes.empty() && bytes.find("\ntensor_") == Str::npos);
      auto sound = s;
      sound.tensor = {};
      for (int i = 735; i < 782; ++i) sound.params.v[i] = paramSpec(i).defaultValue;
      REQUIRE(encodeState(sound, writer, StateScope::Preset) == bytes);
      REQUIRE(added.calls.find_first_not_of("V")==Str::npos);
      for(int i=782;i<788;++i) REQUIRE(p.parameters().base(i)==s.params.v[i]);
      added.calls.clear(); added.indices.clear();
      calls.expect("");
      return s;
    };
    REQUIRE(check() == expected && !p.canUndo() && !p.canRedo());
    auto unwind = [&](const PluginState& result, int kind) {
      if (result != expected) {
        if (!std::equal(expected.params.v.begin(), expected.params.v.begin() + 735, result.params.v.begin()) ||
            !std::equal(expected.params.v.begin()+782,expected.params.v.end(),result.params.v.begin()+782) ||
            expected.bank != result.bank || expected.routes != result.routes || !(expected.mod == result.mod)) ++moves[kind];
        REQUIRE(p.canUndo() && p.undo() && p.canRedo());
      }
      REQUIRE(check() == expected && !p.canUndo());
    };
    auto draw = [&](const RandomOptions& opt) {
      for (int kind : {0, 1}) {
        REQUIRE(kind ? p.mutate(opt) : p.randomize(opt));
        const auto result = check();
        if (opt.intensity == 0) REQUIRE(result == expected);
        if (!opt.includeLinks || !opt.linkNetworks[2]) REQUIRE(result.mod == expected.mod);
        for (auto id : opt.locks) REQUIRE(expected.params[id] == result.params[id]);
        if (!kind && opt.includeWavetable && opt.intensity > 0 && opt.families[0]) REQUIRE(result.bank != expected.bank);
        if (opt.contextual && p.randomSkippedInactive() > 0) ++skipped;
        if (!(result.mod == expected.mod)) ++rewired;
        ++draws;
        unwind(result, kind);
      }
    };
    const RandomLinkMode modes[]{RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate};
    if (full) {
      for (bool contextual : {false, true}) for (auto mode : modes) {
        RandomOptions opt;
        opt.contextual = contextual;
        opt.includeLinks = true;
        opt.linkNetworks = {false, false, true};
        opt.linkMode = mode;
        opt.linkCount = 16;
        draw(opt);
      }
      continue;
    }
    for (auto purpose : {RandomContextPurpose::Variation, RandomContextPurpose::ResetInactive}) {
      const auto ctx = computeRandomContext(expected, purpose);
      REQUIRE(ctx.active(Id::WtLevel));
      for (int i = 735; i < 782; ++i) REQUIRE(!ctx.active(static_cast<Id>(i)));
    }
    constexpr int families = int(RandomFamily::Count);
    for (auto profile : {RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental, RandomProfile::Custom})
      for (int family = 0; family < families + 2; ++family) for (bool contextual : {false, true}) {
        RandomOptions opt;
        opt.profile = profile;
        opt.contextual = contextual;
        opt.families.fill(family == families);
        if (family < families) opt.families[family] = true;
        opt.includeLinks = true;
        opt.linkNetworks.fill(true);
        opt.linkCount = 16;
        for (auto mode : modes) { opt.linkMode = mode; draw(opt); }
        for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
          juce::AudioBuffer<float> audio(2, 64);
          juce::MidiBuffer midi;
          p.evolveStart(opt, mode, 2.f);
          REQUIRE(p.evolveRunning() && check() == expected);
          p.serviceMessageThread();
          audio.clear();
          p.processBlock(audio, midi);
          REQUIRE(check() == expected);
          p.evolveReset();
          REQUIRE(check() == expected);
          p.serviceMessageThread();
          REQUIRE(check() == expected && p.evolveCommit());
          const auto result = check();
          REQUIRE(result.mod == expected.mod);
          p.evolveStop();
          REQUIRE(!p.evolveRunning() && check() == result);
          const auto before = moves[2];
          unwind(result, 2);
          if (moves[2] > before) REQUIRE(result.streamCounters[2] > expected.streamCounters[2]);
          ++evolves;
        }
      }
    for (unsigned mask = 0; mask < 8; ++mask) for (bool delays : {false, true}) for (bool enabled : {false, true}) {
      RandomOptions opt;
      opt.families.fill(true);
      opt.includeLinks = enabled;
      opt.includeEnvelopeDelays = delays;
      opt.includeWavetable = true;
      opt.locks = {Id::WtLevel, Id::DepthOp2Op1, Id::TensorPattern};
      for (int i = 0; i < 3; ++i) opt.linkNetworks[i] = mask & (1u << i);
      draw(opt);
    }
    RandomOptions opt;
    opt.includeLinks = true;
    opt.intensity = 0;
    draw(opt);
    opt.intensity = 1;
    opt.linkMode = static_cast<RandomLinkMode>(255);
    REQUIRE(!p.randomize(opt) && check() == expected && !p.mutate(opt) && check() == expected);
    auto automate = [&](float value) {
      auto* a = p.parameters().param(736);
      a->setValueNotifyingHost(a->convertTo0to1(value));
      calls.expect("V", 736);
      expected.params[Id::TensorTimingSwing] = value;
      raw = project(expected);
      check();
    };
    opt = RandomOptions{};
    opt.includeLinks = opt.includeWavetable = true;
    opt.linkNetworks.fill(true);
    REQUIRE(p.randomize(opt));
    auto edited = check();
    automate(37);
    REQUIRE(p.undo() && check() == expected);
    automate(61);
    edited.params[Id::TensorTimingSwing] = 61;
    REQUIRE(p.redo() && check() == edited && p.undo() && check() == expected);
    REQUIRE(p.transact([](PluginState& s) {
      s.params[Id::WtX] = .875f;
      s.params[power] = -1;
      s.tensor.memories[0].pattern = "B5";
      return true;
    }, "T5b"));
    REQUIRE(check().params[Id::WtX] == .875f);
    unwind(check(), 0);
    REQUIRE(p.setBank("factory:harmonic") && check().bank == "factory:harmonic");
    REQUIRE(p.generateBank(WtProcedure::PulseWidth, 2, 1, 123, .5));
    auto generated = check();
    REQUIRE(generated.bank.rfind("user:", 0) == 0 && generated.bankRaw.size() == 4096);
    REQUIRE(p.undo() && check().bank == "factory:harmonic" && p.redo() && check() == generated);
    REQUIRE(p.savePreset("T5b", {}) && !p.dirty() && check() == generated);
    automate(23);
    generated.params[Id::TensorTimingSwing] = 23;
    auto* x = p.parameters().param(idx(Id::WtX));
    const auto old = x->getValue();
    REQUIRE(!p.dirty());
    x->setValueNotifyingHost(.875f);
    REQUIRE(p.dirty());
    check();
    x->setValueNotifyingHost(old);
    REQUIRE(!p.dirty() && check() == generated);
    bool factory = false, user = false;
    const auto entries = p.presets();
    for (const auto& entry : entries) if (entry.factory && entry.name == "Cross Metal") {
      REQUIRE(p.loadPreset(entry) && check(false) != generated);
      factory = true;
    }
    for (const auto& entry : entries) if (!entry.factory && entry.name == "T5b") {
      REQUIRE(p.loadPreset(entry) && check() == generated);
      user = true;
    }
    REQUIRE(factory && user);
    p.loadDefaultPreset();
    auto freshInit = defaultState();
    freshInit.params[Id::OutLimiter] = 1.f;
    REQUIRE(encodeState(check(false), writer, StateScope::Preset) == encodeState(freshInit, writer, StateScope::Preset));
  }
  REQUIRE(draws == 558 && evolves == 160 && rewired && skipped && moves[0] && moves[1] && moves[2]);
  REQUIRE(p.savePreset("Controle", {}) && !p.dirty());
  auto s = p.snapshotState();
  const auto before = p.encodeCurrentState(StateScope::Preset);
  REQUIRE(p.setTensorParameter(power, !bit));
  s.params[power] = !bit;
  REQUIRE(!p.dirty() && p.snapshotState() == s && p.encodeCurrentState(StateScope::Preset) == before);
}
void randomProtection() { campaign(false); campaign(true); }

BoundControl& alias(Fixture& f) {
  f.m->setInspectorOpen(true);
  f.m->selectParam(power);
  f.m->refreshLayout();
  auto& panel = f.m->inspector();
  REQUIRE(panel.current() == power);
  BoundControl* found = nullptr;
  for (auto* child : panel.getChildren()) if (auto* b = asBound(child); b && child->isShowing()) {
    REQUIRE(!found && b->boundId() == power && b->asComponent().getTitle() == "TENSOR On/Off");
    found = b;
  }
  REQUIRE(found && found != asBound(&f.view->control(power)));
  return *found;
}

void history() {
  Fixture f("historique");
  REQUIRE(f.ready());
  auto& p = f.p;
  auto& key = f.view->control(power);
  auto& alt = alias(f);
  auto& panel = f.m->inspector();
  const auto action = [&](const char* name) -> ActionCell& {
    for (auto* c : panel.getChildren())
      if (auto* a = dynamic_cast<ActionCell*>(c); a && a->getButtonText() == name) return *a;
    throw std::runtime_error(name);
  };
  action("PIN").setToggleState(true, juce::sendNotificationSync);
  f.m->selectParam(Id::WtX);
  REQUIRE(panel.pinned() && panel.current() == power && !action("LOCK").isEnabled() &&
          !action("LEARN").isEnabled() && !action("+ MOD").isEnabled());
  Listeners calls(p, 735), added(p,782);
  const auto point = key.getLocalBounds().toFloat().getCentre();
  auto send = [&](bool down) {
    const auto now = juce::Time::getCurrentTime();
    const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), point,
                             Mods(down ? Mods::leftButtonModifier : 0), 0, 0, 0, 0, 0, &key, &key, now, point, now, 1, false);
    if (down) key.mouseDown(e);
    else key.mouseUp(e);
  };
  send(true);
  REQUIRE(key.keyPressed(Key(Key::escapeKey)));
  send(false);
  alt.userSet(0.f);
  REQUIRE(!p.canUndo() && !p.canRedo() && p.parameters().base(781) == 0);
  calls.expect("");
  std::vector<PluginState> stack{p.snapshotState()};
  const auto record = [&](bool gesture = false) {
    f.m->refreshLayout();
    calls.expect(gesture ? "[V]" : "");
    if (stack.size()==1) {
      REQUIRE(added.calls=="VVVVVV" && added.indices==std::vector<int>({782,783,784,785,786,787}));
      added.calls.clear(); added.indices.clear();
    } else added.expect("");
    REQUIRE(p.canUndo() && !p.canRedo() && p.snapshotState() != stack.back());
    stack.push_back(p.snapshotState());
    REQUIRE(alt.shownBase() == stack.back().params[power] && asBound(&key)->shownBase() == alt.shownBase());
  };
  REQUIRE(p.transact([](PluginState& s) { s.params[Id::WtX] = .875f; return true; }, "Son"));
  record();
  REQUIRE(click(key) && p.parameters().base(781) == 1);
  record(true);
  tensor::Pattern pattern;
  pattern.steps[0] = 128 + 61;
  REQUIRE(p.editTensor(p.beginTensorEdit(), pattern).changed());
  record();
  REQUIRE(p.copyTensor().status == TensorStatus::Copied);
  alt.userSet(0);
  record(true);
  REQUIRE(p.parameters().base(781) == 0);
  auto automate = [&](Id id, float value) {
    auto* a = p.parameters().param(idx(id));
    a->setValueNotifyingHost(a->convertTo0to1(value));
    calls.expect("V", idx(id));
    for (auto& s : stack) s.params[id] = value;
  };
  automate(Id::TensorPattern, 5);
  REQUIRE(p.tensorEditTarget() == 5 && p.beginTensorEdit().target() == 5);
  REQUIRE(p.pasteTensor(p.beginTensorEdit()).changed());
  record();
  REQUIRE(stack.back().tensor.memories[5] == stack.back().tensor.memories[0]);
  REQUIRE(p.selectTensorMemory(7));
  record();
  automate(Id::TensorPattern, 12);
  REQUIRE(p.tensorEditTarget() == 7 && p.beginTensorEdit().target() == 7);
  REQUIRE(p.composeTensor(p.beginTensorEdit(), TensorAction::Random).changed());
  record();
  REQUIRE(!stack.back().tensor.memories[7].pattern.empty() && !stack.back().params.flag(power));
  alt.userSet(1);
  record(true);
  action("DEFAULT").onClick();
  record(true);
  REQUIRE(!stack.back().params.flag(power));
  automate(Id::TensorTimingSwing, 37);
  int index = static_cast<int>(stack.size()) - 1;
  auto move = [&](int dir) {
    const bool switched = stack[index].params[power] != stack[index + dir].params[power];
    REQUIRE(dir > 0 ? p.redo() : p.undo());
    index += dir;
    calls.expect(switched ? "V" : "");
    REQUIRE(p.snapshotState() == stack[index] && p.canUndo() == (index > 0) && p.canRedo() == (index + 1 < int(stack.size())));
  };
  while (index) { move(-1); move(1); move(-1); }
  automate(Id::TensorTimingSwing, 61);
  while (index + 1 < int(stack.size())) move(1);
  auto stale = p.beginTensorEdit();
  restore(p, encodeState(stack.back(), writer));
  REQUIRE(!p.setTensorParameter(stale, power, 1) && p.snapshotState() == stack.back() && !p.canUndo() && !p.canRedo());
  // Un changement de son ne doit jamais réécrire une automation du bouton.
  REQUIRE(p.transact([](PluginState& s) { s.params[Id::WtX] = .125f; return true; }, "Son"));
  p.parameters().param(781)->setValueNotifyingHost(1);
  REQUIRE(p.undo() && p.parameters().base(781) == 1 && !p.canUndo() && p.redo() && p.parameters().base(781) == 1);
}

void offReadout(TensorView& v) {
  const auto& d = v.readout();
  const auto dash = juce::String::fromUTF8("—");
  REQUIRE(!d.live && !d.running && !d.localRun && d.origin == "OFF" && d.status == "OFF");
  REQUIRE(d.play == dash && d.next == dash && d.step == dash && d.gate == dash && v.button(Cmd::Run).valueText() == dash);
  REQUIRE(!v.button(Cmd::Run).isEnabled() && !v.button(Cmd::Reset).isEnabled() && !v.button(Cmd::Resync).isEnabled());
  REQUIRE(v.control(Id::TensorResyncMode).isEnabled() && v.grid().head() < 0);
  for (int c = 0; c < 4; ++c) {
    REQUIRE(v.grid().observation(c).step < 0);
    for (int i = 0; i < 64; ++i)
      REQUIRE(!v.grid().point(c, i, false).valid && !v.grid().point(c, i, true).valid);
  }
}

void photograph(Fixture& f, const Str& tag, bool reference = false) {
  for (int scale : {1, 2}) {
    const auto shot = f.m->createComponentSnapshot(f.m->getLocalBounds(), true, float(scale));
    REQUIRE(shot.isValid() && shot.getWidth() == f.m->getWidth() * scale && shot.getHeight() == f.m->getHeight() * scale);
    const auto suffix = "-" + std::to_string(scale) + "x.png";
    const juce::File dest(path(proof / ("T5B-" + tag + suffix)));
    {
      auto stream = dest.createOutputStream();
      REQUIRE(stream && stream->openedOk() && juce::PNGImageFormat().writeImageToStream(shot, *stream));
      stream->flush();
      REQUIRE(stream->getStatus().wasOk());
    }
    const auto current = juce::ImageFileFormat::loadFrom(dest);
    REQUIRE(current.getBounds() == shot.getBounds());
    if (!reference) continue;
    const auto previous = repo / "docs/TENSOR/T5-CAPTURES" / ("3889727d-TENSOR-" + tag.substr(3) + suffix);
    auto old = juce::ImageFileFormat::loadFrom(juce::File(path(previous)));
    REQUIRE(old.getBounds() == current.getBounds());
    const TestRect box(821 * scale, 90 * scale, 110 * scale, 26 * scale);
    juce::Image::BitmapData a(old, juce::Image::BitmapData::readOnly), b(current, juce::Image::BitmapData::readOnly);
    int inside = 0, outside = 0;
    for (int y = 0; y < a.height; ++y) for (int x = 0; x < a.width; ++x) {
      if (a.getPixelColour(x, y) == b.getPixelColour(x, y)) continue;
      if (box.contains(x, y)) ++inside;
      else if (++outside == 1) std::fprintf(stderr, "%s premier pixel extérieur %d,%d\n", tag.c_str(), x, y);
    }
    std::printf("Pixels %s %dx, différents dans la touche %d, hors touche %d\n", tag.c_str(), scale, inside, outside);
    REQUIRE(inside > 0 && outside == 0);
  }
}

void captures() {
  Fixture f("facade");
  REQUIRE(f.ready() && f.scene() && f.pending());
  auto& v = *f.view;
  auto& grid = v.grid();
  REQUIRE(f.m->getLocalArea(&v, v.control(power).getBounds()) == TestRect(821, 90, 110, 26));
  photograph(f, "ON-V1", true);
  REQUIRE(click(grid, grid.box(Z::CvA)));
  photograph(f, "ON-CV-A", true);
  const auto selection = grid.selection();
  REQUIRE(click(v.control(power)));
  f.advance(1);
  f.m->refreshNow();
  offReadout(v);
  REQUIRE(grid.selection() == selection && v.readout().edit == 5 && f.p.tensorEditTarget() == 5);
  photograph(f, "OFF-CV-A");
  REQUIRE(click(grid, grid.box(Z::Keys)));
  photograph(f, "OFF-V1");
  f.m->setInspectorOpen(true);
  f.m->selectParam(Id::TensorPattern);
  f.m->refreshLayout();
  f.m->refreshNow();
  bool unavailable = false;
  for (auto* child : f.m->inspector().getChildren()) if (auto* label = dynamic_cast<juce::Label*>(child)) {
    const auto lines = juce::StringArray::fromLines(label->getText());
    if (lines.size() >= 2 && label->isShowing() && lines[0].startsWith("BASE") && lines[1].startsWith("NOW"))
      unavailable = lines[0].substring(4).trim() == "A6" && lines[1].substring(3).trim() == juce::String::fromUTF8("—");
  }
  REQUIRE(unavailable);
  f.m->setInspectorOpen(false);
  auto edit = f.p.beginTensorEdit();
  tensor::Pattern a;
  REQUIRE(edit.read(a));
  a.steps[6] = 128 + 65;
  a.curves[2].original[6] = 54321;
  REQUIRE(f.p.editTensor(edit, a).changed());
  f.advance(1);
  f.m->refreshNow();
  REQUIRE(grid.pattern().steps[6] == 193 && grid.pattern().curves[2].original[6] == 54321);
  offReadout(v);
  // L'export est autorisé à jouer mais ne doit jamais alimenter le curseur.
  f.p.setNonRealtime(true);
  REQUIRE(click(v.control(power)));
  f.m->refreshNow();
  REQUIRE(!v.readout().live && grid.head() < 0);
  const auto time = f.clock.sample;
  for (int i = 0; i < 12; ++i) {
    f.advance(32);
    f.m->refreshNow();
    REQUIRE(!v.readout().live && grid.head() < 0);
  }
  f.p.setNonRealtime(false);
  f.clock.sample = time;
  f.advance(2);
  f.m->refreshNow();
  REQUIRE(v.readout().live && v.readout().play == "A6" && v.readout().running);
  for (int i = 0; i <= TelemetryWatch::kStalePolls; ++i) f.m->refreshNow();
  REQUIRE(!v.readout().live && grid.head() < 0);
}

void location(TensorView& v, juce::Viewport* port, bool on) {
  auto& key = v.control(power);
  const auto plate = v.transportPlate();
  const auto expected = TestRect(plate.getX() + 125, plate.getY() + 6, 110, 26);
  REQUIRE(key.isVisible() && key.isEnabled() && key.getBounds() == expected && plate.contains(expected));
  REQUIRE(v.button(Cmd::Help).getX() == key.getRight() + 4 && v.getLocalBounds().contains(plate));
  REQUIRE((plate.getY() == 8) == (v.getWidth() >= 1180));
  REQUIRE(!plate.intersects(v.patternBox()) && plate.getBottom() + 8 == v.grid().getY());
  auto* binding = asBound(&key);
  REQUIRE(binding && binding->boundId() == power && binding->shownBase() == float(on));
  REQUIRE(binding->textFits() && binding->labelShown() == "TENSOR" && Str(binding->labelFamily()) == "NEURAL CELL");
  int visible = 0;
  for (auto* c : v.getChildren()) if (c->isVisible()) {
    if (auto* control = asBound(c)) { REQUIRE(control->textFits()); ++visible; }
    REQUIRE(!c->getBounds().isEmpty() && v.getLocalBounds().contains(c->getBounds()));
    REQUIRE(c == &key || !expected.intersects(c->getBounds()));
    if (port) {
      const auto target = c->getBounds();
      port->setViewPosition(0, target.getY());
      REQUIRE(port->getViewArea().contains(target.getTopLeft()));
      port->setViewPosition(0, target.getBottom() - port->getViewHeight());
      REQUIRE(port->getViewArea().contains(target.getRight() - 1, target.getBottom() - 1));
    }
  }
  REQUIRE(visible == 29);
  if (port) {
    REQUIRE(!port->getHorizontalScrollBar().isVisible() && port->getViewWidth() >= v.getWidth());
    port->setViewPosition(0, key.getY());
    REQUIRE(port->getViewArea().contains(expected));
  }
  for (int scale : {1, 2}) {
    auto shot = key.createComponentSnapshot(key.getLocalBounds(), true, float(scale));
    REQUIRE(shot.isValid() && shot.getWidth() == 110 * scale && shot.getHeight() == 26 * scale);
    // De l'encre dans chacune des deux parties, sur le fond gris.
    for (auto area : {TestRect(8, 4, 58, 18), TestRect(75, 4, 32, 18)}) {
      int low = 255, high = 0;
      for (int x = area.getX()*scale; x < area.getRight()*scale; ++x)
        for (int y = area.getY()*scale; y < area.getBottom()*scale; ++y) {
          const auto pixel = shot.getPixelAt(x, y);
          const int level = (pixel.getRed() + pixel.getGreen() + pixel.getBlue()) / 3;
          low = std::min(low, level);
          high = std::max(high, level);
        }
      REQUIRE(low < high);
    }
  }
  if (port) port->setViewPosition(0, 0);
}

void geometry(bool suspended) {
  Fixture f(suspended ? "etroit-suspendu" : "etroit-autorise", suspended);
  REQUIRE(f.ready());
  auto& m = *f.m;
  auto& v = *f.view;
  int cases = 0;
  for (bool on : {false, true}) {
    if (on) REQUIRE(f.p.setTensorParameter(power, 1));
    f.advance(2);
    m.refreshNow();
    auto check = [&](int w, int h, int zoom, bool open) {
      f.resize(w, h, zoom, open);
      const bool band = w < 1200 || (w - 300) * 100 < 1080 * zoom;
      REQUIRE(m.inspectorOpen() == open && (!open || m.inspectorBand() == band));
      REQUIRE(f.p.autonomySuspended() == suspended && m.authorizeButton().isShowing() == suspended);
      REQUIRE(m.viewport().getWidth() == (w - (open && !band ? 300 : 0)) * 100 / zoom);
      REQUIRE(v.getWidth() >= 620);
      location(v, &m.viewport(), on);
      if (!on) offReadout(v);
    };
    for (auto size : {juce::Point<int>(960, 640), juce::Point<int>(1440, 900), juce::Point<int>(1920, 1200)})
      for (int zoom : {75, 100, 125, 150}) for (bool open : {false, true}) {
        check(size.x, size.y, zoom, open);
        ++cases;
        if (size.x == 960 && zoom == 150 && open) for (bool lower : {false, true}) {
          m.viewport().setViewPosition(0, lower ? v.getHeight() : 0);
          photograph(f, Str(on ? "ON" : "OFF") + "-960-150-" + (suspended ? "suspendu" : "autorise") +
                        (lower ? "-bas" : "-haut"));
        }
      }
    for (int w : {1199, 1200, 1279, 1280, 1379, 1380, 1479, 1480, 1489, 1490})
      for (bool open : {false, true}) check(w, 900, 100, open);
    for (int w : {1199, 1200}) check(w, 900, 75, true);
    UiContext ctx{f.p, {}};
    TensorView probe(ctx);
    probe.setVisible(true);
    for (int w : {620, 1079, 1080, 1179, 1180}) {
      probe.setSize(w, probe.minimumHeightFor(w));
      if (w == 620) REQUIRE(probe.transportPlate().getWidth() == 604);
      for (int n = 0; n < 4; ++n) {
        probe.showSubContext(0, n);
        location(probe, nullptr, on);
      }
    }
  }
  REQUIRE(cases == 48);
}

void dispatch() {
#if JUCE_MAC
  auto done = std::make_shared<std::atomic<bool>>(false);
  REQUIRE(juce::MessageManager::callAsync([done] { done->store(true); }));
  const auto start = juce::Time::getMillisecondCounter();
  while (!done->load() && juce::Time::getMillisecondCounter() - start < 2000)
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, .002, true);
  REQUIRE(done->load());
#endif
}

void actions(bool compact) {
  Fixture f(compact ? "petit" : "grand");
  REQUIRE(f.ready());
  f.resize(compact ? 960 : 1440, compact ? 640 : 900, compact ? 150 : 100, false);
  auto& v = *f.view;
  auto& key = v.control(power);
  auto* keys = dynamic_cast<TensorKeys*>(&key);
  REQUIRE(keys);
  auto ax = keys->createAccessibilityHandler();
  REQUIRE(ax && ax->getRole() == juce::AccessibilityRole::toggleButton && ax->getValueInterface());
  auto verify = [&](bool on) {
    f.advance(2);
    f.m->refreshNow();
    REQUIRE(ax->getValueInterface()->getCurrentValueAsString() == (on ? "ON" : "OFF"));
    auto& from = v.button(Cmd::LengthPlus);
    from.grabKeyboardFocus();
    dispatch();
    REQUIRE(from.hasKeyboardFocus(false));
    auto tab = [&](juce::Component& target, bool reverse = false) {
      REQUIRE(f.peer->handleKeyPress(Key(Key::tabKey, Mods(reverse ? Mods::shiftModifier : 0), 0)));
      dispatch();
      REQUIRE(target.hasKeyboardFocus(false) && target.isEnabled() && target.isShowing());
      REQUIRE(f.m->viewport().getViewArea().contains(target.getBounds()));
    };
    tab(key);
    tab(v.button(Cmd::Help));
    if (on) { tab(v.button(Cmd::Resync)); tab(v.button(Cmd::Help), true); }
    else { tab(v.control(Id::TensorResyncMode)); tab(v.button(Cmd::Help), true); }
    tab(key, true);
    tab(from, true);
  };
  Listeners calls(f.p);
  verify(false);
  REQUIRE(click(key));
  calls.expect("[V]");
  verify(true);
  REQUIRE(key.keyPressed(Key(Key::spaceKey)));
  calls.expect("[V]");
  verify(false);
  REQUIRE(key.keyPressed(Key(Key::returnKey)));
  calls.expect("[V]");
  verify(true);
  REQUIRE(ax->getActions().invoke(juce::AccessibilityActionType::press));
  calls.expect("[V]");
  verify(false);
  for (int i = 0; i < 4; ++i) REQUIRE(f.p.undo());
  REQUIRE(!f.p.canUndo() && !f.p.parameters().base(781));
}

void idle(bool compact, bool cv) {
  Fixture f("repos", false, 24000);
  REQUIRE(f.ready());
  f.resize(compact ? 960 : 1440, compact ? 640 : 900, compact ? 150 : 100, false);
  REQUIRE(f.scene());
  auto& v = *f.view;
  if (cv) REQUIRE(click(v.grid(), v.grid().box(Z::CvA)));
  REQUIRE(click(v.control(power)));
  f.m->viewport().setViewPosition(0, compact ? v.grid().getY() : 0);
  auto& dirt = f.peer->dirty;
  const auto window = f.m->getLocalArea(&f.m->viewport(), f.m->viewport().getLocalBounds()).getIntersection(f.host.getLocalBounds());
  REQUIRE(!window.isEmpty());
  juce::Image image(juce::Image::ARGB, f.host.getWidth(), f.host.getHeight(), true, juce::SoftwareImageType{});
  auto sample = [&](bool advance) {
    dirt.clear();
    if (advance) f.advance(25);
    f.m->refreshNow();
    if (!dirt.isEmpty()) {
      juce::Graphics g(image);
      g.reduceClipRegion(dirt);
      f.host.paintEntireComponent(g, true);
    }
  };
  for (int n = 0; n < 30; ++n) sample(true);
  offReadout(v);
  int dirty = 0, hidden = 0;
  for (int n = 0; n < 30; ++n) {
    sample(false);
    if (dirt.intersectsRectangle(window)) ++dirty;
  }
  f.host.setVisible(false);
  const auto plate = v.fixedRebuilds();
  const auto grid = v.grid().rebuilds();
  for (int n = 0; n < 30; ++n) {
    sample(true);
    if (!dirt.isEmpty()) ++hidden;
  }
  std::printf("Repos OFF %d %s %d/30, masqué %d/30, reconstructions %u/%d\n", f.m->getWidth(),
              cv ? "CV-A" : "KEYS", dirty, hidden, v.fixedRebuilds() - plate, v.grid().rebuilds() - grid);
  REQUIRE(dirty <= 1 && hidden == 0 && plate == v.fixedRebuilds() && grid == v.grid().rebuilds());
}

void uiTest() {
  captures();
  geometry(false);
  geometry(true);
  for (bool compact : {false, true}) {
    actions(compact);
    for (bool cv : {false, true}) idle(compact, cv);
  }
}

void tooltip(const juce::String& tip, const juce::String& expected, SymbioticLook& look) {
  REQUIRE(help::isComposed(tip));
  const auto lines = help::lines(tip);
  REQUIRE(lines.name.isNotEmpty() && lines.phrase == expected);
  const auto text = help::plainText(tip);
  REQUIRE(text.isNotEmpty() && !text.contains("ui.") && !text.containsAnyOf("{}"));
  for (int i = 0; i < kNumParams; ++i) REQUIRE(!text.contains(paramSpec(i).stableId));
  const auto size = look.getTooltipBounds(tip, {2000, 2000}, {0, 0, 4000, 4000});
  const auto layout = SymbioticLook::tooltipLayout(tip);
  REQUIRE(layout.getWidth() > 0 && layout.getWidth() <= 360.f && layout.getHeight() > 0);
  REQUIRE(size.getWidth() == int(std::ceil(layout.getWidth())) + 2 * SymbioticLook::kTooltipPadX);
  REQUIRE(size.getHeight() == int(std::ceil(layout.getHeight())) + 2 * SymbioticLook::kTooltipPadY);
  juce::Image image(juce::Image::ARGB, size.getWidth(), size.getHeight() + 60, true);
  juce::Graphics g(image);
  look.drawTooltip(g, tip, size.getWidth(), image.getHeight());
  const auto bg = tok::carbon;
  int last = -1;
  for (int y = 3; y < image.getHeight() - 3; ++y)
    for (int x = 4; x < image.getWidth() - 4; ++x) {
      const auto pixel = image.getPixelAt(x, y);
      if (std::abs(int(pixel.getRed()) - bg.getRed()) + std::abs(int(pixel.getGreen()) - bg.getGreen()) +
          std::abs(int(pixel.getBlue()) - bg.getBlue()) > 60) last = y;
    }
  REQUIRE(last > 0 && last <= size.getHeight() - 2);
}

void helpTest() {
  const Str fr = "Active les notes et les quatre courbes de TENSOR. Sur OFF, le clavier reste actif et les mémoires restent modifiables.";
  const Str en = "Turns on TENSOR notes and all four curves. When off, you can still play the keyboard and edit the patterns.";
  // U1 A2 : isoler le supplément, vérifier W019 et restituer les octets A1
  // avant tous les contrôles historiques, y compris tensor.enabled à sa position.
  auto matrixCsv = readBytes(repo / "docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv");
  auto matrixTable = readBytes(repo / "ui/r2/HelpTexts.inc");
  // C2: rebuild the C1 files before checking every historical prefix.
  frozen(matrixCsv,1298,"ee3c69b5aab408f522b3a6c776e4712dad7577ee6953cdb03c67220de1f7729f");
  REQUIRE(prefix(matrixCsv,1298)==matrixCsv);
  matrixCsv.replace(prefix(matrixCsv,1262).size(),312,R"v5(ui.u1.process.module;SOUND DESIGN / PROCESS;PROCESS;Module;ÉCRAN;Module;Les réglages du type choisi sont ici. Cliquez sur le module pour voir ses réglages communs à droite. Sur OFF, le son le traverse et la courbe disparaît.;Module;Settings for the chosen type are here. Click the module for its shared settings on the right. When off, sound passes through and the curve disappears.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  matrixCsv.replace(prefix(matrixCsv,1266).size(),237,R"v5(ui.u1.process.global;SOUND DESIGN / PROCESS;PROCESS;Global chain;ONGLET;Chaîne globale;Cette chaîne reçoit la sortie de CROSS AUDIO. La sortie et les actions sont en bas à droite.;Global chain;This chain receives the CROSS AUDIO output. Output and actions are at the bottom right.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  matrixCsv.insert(prefix(matrixCsv,1272).size(),R"v5(ui.u1.process.layers;SOUND DESIGN / PROCESS;PROCESS;3D view;ÉCRAN;Vue 3D;L’entrée est au fond. Suivez les ondes vers vous dans l’ordre des modules actifs.;3D view;The input is at the back. Follow the waves towards you in the order of the active modules.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  matrixCsv.insert(prefix(matrixCsv,1272).size(),R"v5(ui.u1.process.harmonics;SOUND DESIGN / PROCESS;PROCESS;Harmonics;ONGLET;Harmoniques;Les barres grises montrent les harmoniques de l’entrée. Chaque ligne de couleur montre le résultat après un module.;Harmonics;Grey bars show the input harmonics. Each coloured line shows the result after one module.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  matrixCsv.insert(prefix(matrixCsv,1270).size(),R"v5(ui.u1.process.more;SOUND DESIGN / PROCESS;PROCESS;More settings;ÉCRAN;Autres réglages;Retrouvez ici les autres réglages du type choisi. Ils agissent sur le même module.;More settings;The remaining settings for the selected type are here. They affect the same module.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  matrixCsv.insert(prefix(matrixCsv,1270).size(),R"v5(ui.u1.process.selected;SOUND DESIGN / PROCESS;PROCESS;Selected module;ÉCRAN;Module choisi;Cliquez sur le fond d’un module à gauche pour retrouver ici ses réglages communs.;Selected module;Click the background of a module on the left to see its shared settings here.;U1 A5, relu par Claude le 19 décembre 2026)v5" "\n");
  frozen(matrixTable,1299,"b876d2f3e03e343f5198d0b9e0cb3dece72b902c3d600d8e87cba3b3b231ff9a");
  REQUIRE(prefix(matrixTable,1305)==matrixTable);
  const char* addition[][5]{
      {"flt.wt.vowel","Voyelle du filtre WT","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","WT filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
      {"flt.wt.shift","Décalage des formants WT","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","WT formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."},
      {"flt.fm.vowel","Voyelle du filtre FM","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","FM filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
      {"flt.fm.shift","Décalage des formants FM","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","FM formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."},
      {"flt.gl.vowel","Voyelle du filtre GLOBAL","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","GLOBAL filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
      {"flt.gl.shift","Décalage des formants GLOBAL","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","GLOBAL formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."}
  };
  for(int j=0;j<6;++j) {
    const auto& row=addition[j];
    const auto* t=help::find(row[0]);
    REQUIRE(t && Str(t->family)=="NEXUS Micro" && Str(t->nameFr)==row[1] && Str(t->phraseFr)==row[2] &&
            Str(t->nameEn)==row[3] && Str(t->phraseEn)==row[4]);
    const auto last=prefix(matrixTable,1300+j).substr(prefix(matrixTable,1299+j).size());
    REQUIRE(last.rfind(Str("SBD_HELP_TEXT(\"")+row[0]+"\", ",0)==0);
    for(auto lang : {help::Lang::Fr,help::Lang::En}) {
      help::Spot spot;
      spot.ref=row[0];
      spot.gest=help::Gest::Knob;
      REQUIRE(help::lines(help::compose(spot,lang)).phrase==juce::String::fromUTF8(row[lang==help::Lang::Fr?2:4]));
    }
  }
  matrixTable=prefix(matrixTable,1299);
  matrixTable.replace(prefix(matrixTable,1263).size(),280,R"v5(SBD_HELP_TEXT("ui.u1.process.module", "\303\211CRAN", "Module", "Les r\303\251glages du type choisi sont ici. Cliquez sur le module pour voir ses r\303\251glages communs \303\240 droite. Sur OFF, le son le traverse et la courbe dispara\303\256t.", "Module", "Settings for the chosen type are here. Click the module for its shared settings on the right. When off, sound passes through and the curve disappears."))v5" "\n");
  matrixTable.replace(prefix(matrixTable,1267).size(),199,R"v5(SBD_HELP_TEXT("ui.u1.process.global", "ONGLET", "Cha\303\256ne globale", "Cette cha\303\256ne re\303\247oit la sortie de CROSS AUDIO. La sortie et les actions sont en bas \303\240 droite.", "Global chain", "This chain receives the CROSS AUDIO output. Output and actions are at the bottom right."))v5" "\n");
  matrixTable.insert(prefix(matrixTable,1273).size(),R"v5(SBD_HELP_TEXT("ui.u1.process.layers", "\303\211CRAN", "Vue 3D", "L\342\200\231entr\303\251e est au fond. Suivez les ondes vers vous dans l\342\200\231ordre des modules actifs.", "3D view", "The input is at the back. Follow the waves towards you in the order of the active modules."))v5" "\n");
  matrixTable.insert(prefix(matrixTable,1273).size(),R"v5(SBD_HELP_TEXT("ui.u1.process.harmonics", "ONGLET", "Harmoniques", "Les barres grises montrent les harmoniques de l\342\200\231entr\303\251e. Chaque ligne de couleur montre le r\303\251sultat apr\303\250s un module.", "Harmonics", "Grey bars show the input harmonics. Each coloured line shows the result after one module."))v5" "\n");
  matrixTable.insert(prefix(matrixTable,1271).size(),R"v5(SBD_HELP_TEXT("ui.u1.process.more", "\303\211CRAN", "Autres r\303\251glages", "Retrouvez ici les autres r\303\251glages du type choisi. Ils agissent sur le m\303\252me module.", "More settings", "The remaining settings for the selected type are here. They affect the same module."))v5" "\n");
  matrixTable.insert(prefix(matrixTable,1271).size(),R"v5(SBD_HELP_TEXT("ui.u1.process.selected", "\303\211CRAN", "Module choisi", "Cliquez sur le fond d\342\200\231un module \303\240 gauche pour retrouver ici ses r\303\251glages communs.", "Selected module", "Click the background of a module on the left to see its shared settings here."))v5" "\n");
  // C1 : seul le feuillet 3D de FM a été retiré.
  frozen(matrixCsv,1302,"b75d0b2b0262d65dc2cabdae216d71de45cec9695fa9591faf68d27dd652bcae");
  matrixCsv.insert(prefix(matrixCsv,1167).size(), R"help(ui.u1.fm.prism;SOUND DESIGN / FM;FM;3D view;ÉCRAN;Vue 3D;Retrouvez l’onde FM et le sinus de référence en profondeur.;3D view;See the FM wave and the reference sine wave in depth.;validé par le propriétaire le 2026-12-18 à 23 h 29 (U1 A3 FM))help" "\n");
  frozen(matrixTable,1303,"25f3b4252ec98f41c2f8aa1d75c1352edd98e5b938e2c36336a9af66011a7ade");
  matrixTable.insert(prefix(matrixTable,1168).size(), R"help(SBD_HELP_TEXT("ui.u1.fm.prism", "\303\211CRAN", "Vue 3D", "Retrouvez l\342\200\231onde FM et le sinus de r\303\251f\303\251rence en profondeur.", "3D view", "See the FM wave and the reference sine wave in depth."))help" "\n");
  frozen(matrixCsv,1303,"d07bd7638c6657c3e52f3e31db3e8b0d4af7a9d99316d879bb79511b903ce7c4");
  frozen(matrixTable,1304,"0620a8e4b22558a1720c8e7f90a8d2e7e09e730b46e40d8e57d0697926377d3b");
  auto modulationCsv=prefix(matrixCsv,1289), modulationTable=prefix(matrixTable,1290);
  auto restoreMx=[](Str& data,const Str& now,const Str& before) {
    auto i=data.find(now);
    REQUIRE(i!=Str::npos && data.find(now,i+1)==Str::npos);
    data.replace(i,now.size(),before);
  };
  restoreMx(modulationCsv,R"mx(ui.mx.table;SOUND DESIGN / MATRIX;MATRIX › tableau des liaisons;en-têtes du tableau;CELLULE DE MATRICE;tableau des liaisons;La liste et le réseau montrent les mêmes liaisons. Sélectionnez une ligne pour éclairer son câble. Les filtres et la recherche sont en haut.;link table;The list and network show the same links. Select a row to highlight its cable. Filters and search are at the top.;U1 A7, à relire par Claude)mx",R"mx(ui.mx.table;SOUND DESIGN / MATRIX;MATRIX › tableau des liaisons;en-têtes du tableau;CELLULE DE MATRICE;tableau des liaisons;"Une rangée par liaison, dans l'ordre de la matrice ; choisir une rangée allume sa liaison dans le réseau, à droite.";link table;"One row per link, in matrix order; choosing a row lights up its link in the network on the right.";validé par le propriétaire le 2026-12-05 à 00 h 59 (R2-P, page SOUND DESIGN › MATRIX : « Oui, tout valider (Recommandé) »))mx");
  restoreMx(modulationTable,R"mx(SBD_HELP_TEXT("ui.mx.table", "CELLULE DE MATRICE", "tableau des liaisons", "La liste et le r\303\251seau montrent les m\303\252mes liaisons. S\303\251lectionnez une ligne pour \303\251clairer son c\303\242ble. Les filtres et la recherche sont en haut.", "link table", "The list and network show the same links. Select a row to highlight its cable. Filters and search are at the top."))mx",R"mx(SBD_HELP_TEXT("ui.mx.table", "CELLULE DE MATRICE", "tableau des liaisons", "Une rang\303\251e par liaison, dans l'ordre de la matrice ; choisir une rang\303\251e allume sa liaison dans le r\303\251seau, \303\240 droite.", "link table", "One row per link, in matrix order; choosing a row lights up its link in the network on the right."))mx");
  restoreMx(modulationCsv,R"mx(ui.mx.more;SOUND DESIGN / MATRIX;MATRIX › tableau des liaisons;…;CELLULE DE MATRICE;autres réglages de la liaison;SMOOTH règle le lissage, RATE le rythme, LOCK protège la liaison de RANDOMIZE et MUTATE et REMOVE la supprime.;more link settings;SMOOTH sets smoothing, RATE sets the rate, LOCK protects the link from RANDOMIZE and MUTATE and REMOVE deletes it.;U1 A7, à relire par Claude)mx",R"mx(ui.mx.more;SOUND DESIGN / MATRIX;MATRIX › tableau des liaisons;…;CELLULE DE MATRICE;autres réglages de la liaison;Smooth (lissage de 5 à 200 ms), Audio rate (modulation au rythme audio), Lock (protégée de RANDOMIZE) et Remove (supprimer).;more link settings;Smooth (5 to 200 ms smoothing), Audio rate (modulation at audio rate), Lock (protected from RANDOMIZE) and Remove (delete).;validé par le propriétaire le 2026-12-05 à 00 h 59 (R2-P, page SOUND DESIGN › MATRIX : « Oui, tout valider (Recommandé) »))mx");
  restoreMx(modulationTable,R"mx(SBD_HELP_TEXT("ui.mx.more", "CELLULE DE MATRICE", "autres r\303\251glages de la liaison", "SMOOTH r\303\250gle le lissage, RATE le rythme, LOCK prot\303\250ge la liaison de RANDOMIZE et MUTATE et REMOVE la supprime.", "more link settings", "SMOOTH sets smoothing, RATE sets the rate, LOCK protects the link from RANDOMIZE and MUTATE and REMOVE deletes it."))mx",R"mx(SBD_HELP_TEXT("ui.mx.more", "CELLULE DE MATRICE", "autres r\303\251glages de la liaison", "Smooth (lissage de 5 \303\240 200 ms), Audio rate (modulation au rythme audio), Lock (prot\303\251g\303\251e de RANDOMIZE) et Remove (supprimer).", "more link settings", "Smooth (5 to 200 ms smoothing), Audio rate (modulation at audio rate), Lock (protected from RANDOMIZE) and Remove (delete)."))mx");
  frozen(modulationCsv,1289,"f489845555236efd767253be0f20ee5b91ce62e129ebf10e8d82d6dcc77c7104");
  frozen(modulationTable,1290,"fab28f9fd3859ce0aa7b8e18a902e852a3d2ad1758c8c5ba956d0d03595bf360");
  REQUIRE(prefix(modulationCsv,1289)==modulationCsv && prefix(modulationTable,1290)==modulationTable);
  const auto processCsv=prefix(modulationCsv,1277),processTable=prefix(modulationTable,1278);
  std::istringstream a6(modulationCsv.substr(processCsv.size()));
  Str id6;
  for (int i=0;i<12;++i) {
    REQUIRE(std::getline(a6,id6) && id6.rfind("ui.u1.mod.",0)==0);
    const auto* t=help::find(juce::String(id6.substr(0,id6.find(';'))));
    REQUIRE(t && *t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
  }
  REQUIRE(!std::getline(a6,id6));
  frozen(processCsv,1277,"d7864d307b8103db5db7690d5761b7fd967d96fe2d16895eb9cfffc4898bf02d");
  frozen(processTable,1278,"9fbfb62b6c9f0ae7d05ee44d071bf5261c3232ee5afc0f6f61867f6096e517af");
  REQUIRE(prefix(processCsv,1277)==processCsv && prefix(processTable,1278)==processTable);
  std::istringstream a5(processCsv.substr(prefix(processCsv,1263).size()));
  Str key;
  for (int i=0;i<14;++i) {
    REQUIRE(std::getline(a5,key) && key.rfind("ui.u1.process.",0)==0);
    const auto ref=key.substr(0,key.find(';'));
    const auto* t=help::find(juce::String(ref));
    if(ref=="ui.u1.process.selected" || ref=="ui.u1.process.more" ||
       ref=="ui.u1.process.harmonics" || ref=="ui.u1.process.layers") {
      REQUIRE(!t);
    } else {
      REQUIRE(t && *t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
    }
  }
  REQUIRE(!std::getline(a5,key));
  // Restore exactly the nine bilingual ARM edits before comparing A4.
  auto crossCsv=prefix(processCsv,1263), crossTable=prefix(processTable,1264);
  const auto restoreNine=[](Str& data,const Str& now,const Str& before) {
    size_t pos=0;
    for(int i=0;i<9;++i) {
      pos=data.find(now,pos);
      REQUIRE(pos!=Str::npos);
      data.replace(pos,now.size(),before);
      pos+=before.size();
    }
    REQUIRE(data.find(now)==Str::npos);
  };
  restoreNine(crossCsv,". Quand vous passez de OFF à ON ici, les autres modules armés et le Drone peuvent aussi repartir, même après PANIC. OFF",
              ", une fois autorisé par ce clic ou la lecture ; OFF");
  restoreNine(crossCsv,". When you switch from OFF to ON here, other armed modules and Drone can also start again, even after PANIC. OFF",
              ", once allowed by this click or host playback; OFF");
  restoreNine(crossCsv,"validé par le propriétaire le 2026-12-19 à 9 h 32 (U1 A5 ARM)",
              "validé par le propriétaire le 2026-12-05 à 00 h 50 (R2-P, page SOUND DESIGN › PROCESS : « Oui, tout valider (Recommandé) »)");
  restoreNine(crossTable,". Quand vous passez de OFF \\303\\240 ON ici, les autres modules arm\\303\\251s et le Drone peuvent aussi repartir, m\\303\\252me apr\\303\\250s PANIC. OFF",
              ", une fois autoris\\303\\251 par ce clic ou la lecture ; OFF");
  restoreNine(crossTable,". When you switch from OFF to ON here, other armed modules and Drone can also start again, even after PANIC. OFF",
              ", once allowed by this click or host playback; OFF");
  frozen(crossCsv, 1263, "2d3fedb7f7f5c9737973cb8ea46f3e83ac0c1ff5e3dedc1145c300eba670bc1f");
  frozen(crossTable, 1264, "886ef6bdc206236df74a8c52c0c55d910580af936c579df851614bc8cb930205");
  REQUIRE(prefix(crossCsv,1263)==crossCsv && prefix(crossTable,1264)==crossTable);
  const auto fmCsv=prefix(crossCsv,1246), fmTable=prefix(crossTable,1247);
  std::istringstream entries(crossCsv.substr(fmCsv.size()));
  Str row;
  for(int n=0;n<17;n++) {
    REQUIRE(std::getline(entries,row) && row.rfind("ui.u1.cross.",0)==0);
    const auto* t=help::find(juce::String(row.substr(0,row.find(';'))));
    REQUIRE(t && *t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
  }
  REQUIRE(!std::getline(entries,row));
  frozen(fmCsv, 1246, "5a1499bd421d52c2b8eed5a402d926be515a1b2110f67807bd74af67682c9804");
  frozen(fmTable, 1247, "37640c415d7b750b22463fce329eaa1aa929e4b88d1b413b12e80823480a4e33");
  REQUIRE(prefix(fmCsv, 1246) == fmCsv && prefix(fmTable, 1247) == fmTable);
  const auto fullCsv = prefix(fmCsv, 1110), fullTable = prefix(fmTable, 1111);
  std::istringstream fmLines(fmCsv.substr(fullCsv.size()));
  Str fmLine;
  for (int i = 0; i < 136; ++i) {
    REQUIRE(std::getline(fmLines, fmLine) && fmLine.rfind("ui.u1.fm.", 0) == 0);
    const auto* t = help::find(juce::String(fmLine.substr(0, fmLine.find(';'))));
    if (fmLine.rfind("ui.u1.fm.prism;", 0) == 0) {
      // Only the reconstructed A3 archive still contains the FM 3D sheet.
      REQUIRE(t == nullptr);
    } else {
      REQUIRE(t && *t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
    }
  }
  REQUIRE(!std::getline(fmLines, fmLine));
  frozen(fullCsv, 1110, "b0e11d2846da2b2fbed0245afa27ecbf66eee075d1b9b36bc8c9697d00c6ab0d");
  frozen(fullTable, 1111, "d84bc17beebfe328912bb968b9b90cab491c8a2cfec7a3642da85a6b8dc3bea7");
  REQUIRE(prefix(fullCsv, 1110) == fullCsv && prefix(fullTable, 1111) == fullTable);
  const char* added[] = {
      "map", "cell", "size", "position", "blend", "edges",
      "views", "wave", "harmonics", "prism", "chain", "start",
      "spectral", "phase", "read", "shape", "slots", "meter",
      "order", "dose", "compare", "illustration", "warning", "stages",
      "tuning", "restart", "sync", "character", "level", "conditions",
      "values", "result", "source", "off",
  };
  std::istringstream more(fullCsv.substr(prefix(fullCsv, 1076).size()));
  Str record;
  for (auto key : added) {
    const Str ref = Str("ui.u1.wt.") + key;
    REQUIRE(std::getline(more, record) && record.rfind(ref + ";", 0) == 0);
    const auto* entry = help::find(juce::String(ref));
    REQUIRE(entry && *entry->nameFr && *entry->phraseFr && *entry->nameEn && *entry->phraseEn);
  }
  REQUIRE(!std::getline(more, record));
  const auto* order = help::find("wt.z_order");
  REQUIRE(order && Str(order->phraseFr) == "A>B applique A puis B. B>A fait l’inverse. Les deux transformations doivent agir à la même étape. La chaîne de Z montre leur ordre.");
  REQUIRE(Str(order->phraseEn) == "A>B applies A first, then B. B>A reverses the order. Both transforms must act at the same stage. Z CHAIN shows their order.");
  const auto restoreOrder = [](Str data, int number, const Str& a1) {
    const auto first = prefix(data, number - 1).size();
    data.replace(first, prefix(data, number).size() - first - 1, a1);
    return data;
  };
  const auto csv = restoreOrder(prefix(fullCsv, 1076), 103,
      R"WT(wt.z_order;SOUND DESIGN / ENGINES;WAVETABLE › Character and Z;ORDER;MICRO CHOICE;ordre des transformations Z;"A>B applique ZA puis ZB, B>A l'inverse, mais seulement quand les deux agissent au même stade (harmoniques, lecture ou repli) ; sinon l'ordre est fixe, comme le montre l'écran EFFECTIVE Z ORDER sous les opérateurs.";Z transform order;"A>B applies ZA then ZB, B>A the reverse, but only when both act at the same stage (harmonics, reading or folding); otherwise the order is fixed, as the EFFECTIVE Z ORDER display under the operators shows.";validé par le propriétaire le 2026-12-05 à 00 h 04 (R2-P, page SOUND DESIGN › ENGINES : « Oui, tout valider (Recommandé) »))WT");
  const auto table = restoreOrder(prefix(fullTable, 1077), 104,
      R"WT(SBD_HELP_TEXT("wt.z_order", "MICRO CHOICE", "ordre des transformations Z", "A>B applique ZA puis ZB, B>A l'inverse, mais seulement quand les deux agissent au m\303\252me stade (harmoniques, lecture ou repli) ; sinon l'ordre est fixe, comme le montre l'\303\251cran EFFECTIVE Z ORDER sous les op\303\251rateurs.", "Z transform order", "A>B applies ZA then ZB, B>A the reverse, but only when both act at the same stage (harmonics, reading or folding); otherwise the order is fixed, as the EFFECTIVE Z ORDER display under the operators shows."))WT");
  // Les deux originaux sont reconstruits en mémoire, sans régénérer les aides.
  const auto original = [](const Str& data, bool compiled) {
    std::istringstream input(data);
    Str line, result;
    std::map<Str, int> targets;
    const char* keys[]{"wt", "fm", "aux1", "aux2"};
    const char* old[]{"WT", "FM", "AUX1", "AUX2"};
    for (int i = 0; i < 4; ++i) {
      const Str key = keys[i];
      for (const auto& entry : envelopeNames())
        if (entry.first.rfind("env." + key + ".", 0) == 0) targets.emplace(entry.first, i);
      targets.emplace("ui.sd.env_screen." + key, i);
      targets.emplace("ui.sd.grip.env_" + key, i);
    }
    REQUIRE(targets.size() == 60);
    int engineering = 0;
    while (std::getline(input, line)) {
      const auto replaceOnce = [&](const Str& from, const Str& to) {
        const auto pos = line.find(from);
        REQUIRE(pos != Str::npos && line.find(from, pos + 1) == Str::npos);
        line.replace(pos, from.size(), to);
      };
      Str ref;
      if (!compiled) ref = line.substr(0, line.find(';'));
      else if (line.rfind("SBD_HELP_TEXT(\"", 0) == 0) {
        const auto start = line.find('"') + 1;
        ref = line.substr(start, line.find('"', start) - start);
      }
      const auto target = targets.find(ref);
      if (target != targets.end()) {
        const int i = target->second;
        const Str name = "ENV " + std::to_string(i + 1);
        if (!compiled) replaceOnce("ENVELOPES › " + name + ";", Str("ENVELOPES › ") + old[i] + ";");
        replaceOnce((compiled ? "d\\342\\200\\231" : "d’") + name, Str("de l'enveloppe ") + old[i]);
        replaceOnce(name + " ", Str(old[i]) + " envelope ");
        targets.erase(target);
      } else if (ref == "ui.eng.random.envelope_delays") {
        replaceOnce("AMP, ENV 1, ENV 2, ENV 3 et ENV 4", "AMP, WT, FM, AUX1 et AUX2");
        replaceOnce("AMP, ENV 1, ENV 2, ENV 3 and ENV 4", "AMP, WT, FM, AUX1 and AUX2");
        ++engineering;
      }
      result += line + "\n";
    }
    REQUIRE(targets.empty() && engineering == 1);
    return result;
  };
  frozen(csv, 1076, "3ea3a3e6abe052aa1b469600611650a9c7d3e01977dd65a83eb9858fa608b41a");
  frozen(table, 1077, "1243aaa9008c2c5683abe946b0e8b504919a972f7bb198909be64d10ead708ca");
  const auto oldCsv = original(csv, false), oldTable = original(table, true);
  frozen(oldCsv, 1076, "46f8d2df27f68d21af306b109041784e5fde27340633ca0e7429892bc05c2e48");
  frozen(oldTable, 1077, "181c9e489b2957c7a684410463cb0d7f704a21ab270633c95ae6a2795b0a0317");
  frozen(oldCsv, 1075, "18751b4291755b2bb304aaa7a183ce37f73489b3d042d23cd915c6eb60edf139");
  frozen(oldTable, 1076, "58727f8454d0e188feabf2e6c57110f10d6c4b0d6d6bfbc4addaee7d02e88d92");
  REQUIRE(prefix(csv, 1076) == csv && prefix(table, 1077) == table);
  const auto last = csv.substr(prefix(csv, 1075).size());
  const auto fields = juce::StringArray::fromTokens(juce::String(last).trimEnd(), ";", "\"");
  REQUIRE(fields.size() == 10 && fields[0] == "tensor.enabled" && fields[6].toStdString() == fr && fields[8].toStdString() == en);
  auto* t = help::find("tensor.enabled");
  REQUIRE(t && Str(t->phraseFr) == fr && Str(t->phraseEn) == en);
  Fixture a("aide-a"), b("aide-b");
  REQUIRE(a.ready() && b.ready() && !a.view->readout().help && !b.view->readout().help);
  const auto toggle = [](Fixture& f) {
    const auto state = f.p.snapshotState();
    const auto was = f.view->readout().help;
    REQUIRE(f.view->button(Cmd::Help).keyPressed(Key(Key::returnKey)));
    REQUIRE(was != f.view->readout().help && state == f.p.snapshotState());
  };
  auto& direct = a.view->control(power);
  auto& other = b.view->control(power);
  REQUIRE(!help::localHelpAllowed(direct) && !help::localHelpAllowed(other));
  toggle(a);
  SymbioticLook look;
  for (int n = 0; n < 4; ++n) {
    a.m->showSubContext(3, 0, n);
    REQUIRE(a.view->tracks().selected() == n);
    auto& mirror = alias(a).asComponent();
    for (bool on : {false, true}) {
      asBound(&direct)->userSet(on);
      a.m->refreshLayout();
      REQUIRE(a.view->readout().help && !b.view->readout().help && !b.p.snapshotState().params.flag(power));
      for (auto lang : {help::Lang::Fr, help::Lang::En}) {
        const auto expected = juce::String(lang == help::Lang::Fr ? fr : en);
        REQUIRE(help::bubbleFor(b.m->context(), other, other.getLocalBounds().getCentre(), lang).isEmpty());
        for (auto* control : {&direct, &mirror}) {
          REQUIRE(control->isShowing());
          const auto pt = control->getLocalBounds().getCentre();
          help::Spot s;
          REQUIRE(help::spotFor(a.m->context(), *control, pt, lang, s));
          REQUIRE(s.ref == "tensor.enabled" && s.gest == help::Gest::TensorAction);
          tooltip(help::bubbleFor(a.m->context(), *control, pt, lang), expected, look);
          s.gest = help::Gest::Knob;
          s.modulated = true;
          s.states = {help::inactiveLine("no route: depth kept, no effect", lang), help::learnLine(127, lang)};
          tooltip(help::compose(s, lang), expected, look);
        }
      }
    }
  }
  toggle(b);
  toggle(a);
  REQUIRE(help::localHelpAllowed(other) && !help::localHelpAllowed(direct));
  REQUIRE(help::localHelpAllowed(alias(a).asComponent()));
}

struct Workspace {
  juce::File parent = juce::File::getCurrentWorkingDirectory();
  juce::File temp = juce::File::createTempFile(".t5b");
  void enter() {
    REQUIRE(temp.createDirectory().wasOk() && temp.setAsCurrentWorkingDirectory());
    DisplayPrefs::setPathOverride(temp.getChildFile("display.txt").getFullPathName().toStdString());
    help::Prefs::setPathOverride(temp.getChildFile("help.txt").getFullPathName().toStdString());
    MidiLearnMap::setPathOverride(temp.getChildFile("midi.txt").getFullPathName().toStdString());
  }
  ~Workspace() {
    parent.setAsCurrentWorkingDirectory();
    temp.deleteRecursively();
  }
};
}  // namespace

int main(int argc, char** argv) {
  if (argc != 6) return 2;
  juce::ScopedJuceInitialiser_GUI gui;
  repo = fs::absolute(__FILE__).parent_path().parent_path().parent_path();
  proof = fs::absolute(argv[1]);
  hostProgram = fs::absolute(argv[2]);
  previousVst = fs::absolute(argv[3]);
  currentVst = fs::absolute(argv[4]);
  writerProgram = fs::absolute(argv[5]);
  fs::create_directories(proof);
  Workspace workspace;
  workspace.enter();
  struct Test { const char* id; void (*run)(); const char* detail; };
  const Test tests[]{
    {"T5B-REG-01", registry, "six préfixes, deux générations, 788 noms, domaines et identifiants"},
    {"T5B-HOST-01", host, "wrapper avec et sans éditeur, deux VST3 séparés, automatisations et blocs"},
    {"T5B-STATE-01", state, "v1–v10, 16 mémoires, C/D seuls, Source/Via, bit explicite et réécriture"},
    {"T5B-BAD-01", invalid, "v9/v10, troncatures, grammaire, 32 KiB, projet comme preset, refus atomique"},
    {"T5B-R2-01", randomProtection, "deux états, 558 tirages et 160 Evolve chacun, mémoire et preset"},
    {"T5B-UNDO-01", history, "historique mixte, cible, alias, gestes, annulation et automatisations"},
    {"T5B-UI-01", uiTest, "matrice 48, seuils, captures 1x/2x, pixels, focus, accessibilité et repos OFF"},
    {"T5B-HELP-01", helpTest, "deux langues, quatre pistes, alias, géométrie et indépendance"}};
  int failures = 0, count = 0;
  for (const auto& test : tests) {
    bool ok = false;
    try {
      test.run();
      ok = true;
    } catch (const std::exception& e) {
      std::fprintf(stderr, "%s : %s\n", test.id, e.what());
    }
    ++count;
    if (!ok) ++failures;
    std::printf("RESULT %s %s %s\n", test.id, ok ? "PASS" : "FAIL", test.detail);
    std::fflush(stdout);
  }
  std::printf("t5b_editor : %d controles, %d echecs, %d criteres rapportes\n", count, failures, count);
  return failures ? 1 : 0;
}
#endif
