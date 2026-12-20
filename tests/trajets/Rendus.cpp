// TR-SON. Scènes et prises de tests/u1-moteur1/Render.cpp. Les deux
// produits sont postérieurs au § 15 et ont le même défaut de création.
// Deux compilations, aucun partage d'objets entre les produits.
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#include "tests/support/TensorTestAccess.h"
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <iostream>

namespace {
namespace fs = std::filesystem;
using namespace sbd;
using Str = std::string;
#define REQUIRE(x) do { if (!(x)) throw std::runtime_error(#x); } while (false)
Str readBytes(const fs::path& file) {
  std::ifstream in(file);
  REQUIRE(in);
  return {std::istreambuf_iterator<char>(in), {}};
}
uint32_t numericId(const Str& s) {
  uint32_t v = 0;
  for (unsigned char c : s) v = 31 * v + c;
  return v & 0x7fffffffu;
}
bool automatic(int i) { return i >= 735 ? (i <= 741 || i == 781) : paramSpec(i).automatable; }

// Mêmes listes et contraintes de registre que T5b. Les six préfixes sont vérifiés par run.py.
void registry(const fs::path& repo, const fs::path& dir) {
  static_assert(kNumParams == 782);
  auto p = std::make_unique<SubdestrucktProcessor>(dir.string());
  std::ofstream table(dir / "REG.tsv");
  table.exceptions(std::ios::badbit | std::ios::failbit);
  struct File { const char* name; int n; const char *old735, *old781; };
  const File files[]{
    {"source/core/ParamTable.inc", 788, "11a1da17c324c88e05b9366bc595892bf108ce35ed6bed0663ef91a858b58ea3",
     "b7ae4196656b399f1c6626416e2370763e6bb91b395e01f76aead592f00dd4dc"},
    {"tests/core/expected_param_ids.txt", 785, "8af3f56fbb842a72e616a712f5fca3d0a87bb79ca227601963b03e48c3322128",
     "831136eff64d7cbe2ef69d505850c88250f78b4968014c9ae23fe08fbd39042c"},
    {"tests/host/expected_vst3_param_ids.txt", 786, "1423199faf1bf6979fcfc78760d3a0ea74cb3beff81787d0e6c751ad4649dba7",
     "4ef865e55d1372964670bfa5d53c72ae318d23217d8e0c399616351b5c73e4bc"}};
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
  std::uint32_t hash = 0;
  const char* types[]{"Float","Choice","Bool","Int"};
  for (int i = 0; i < kNumParams; ++i) {
    const auto& spec = paramSpec(i);
    auto label = row(labels), id = row(ids);
    REQUIRE((label >> sid >> type >> version) && !(label >> extra));
    REQUIRE((id >> vst >> hash) && !(id >> extra));
    REQUIRE(sid == vst && sid == spec.stableId && version == spec.version && type == types[int(spec.type)]);
    REQUIRE(seen.insert(sid).second && names.insert(spec.name).second && hashes.insert(hash).second && hash == numericId(sid));
    const auto* a = p->parameters().param(i);
    REQUIRE(a == p->getParameters()[i] && a->getParameterIndex() == i && a->getParameterID() == juce::String(sid));
    REQUIRE(a->getName(256) == juce::String(spec.name) && a->getVersionHint() == version);
    REQUIRE(a->isAutomatable() == automatic(i) && spec.automatable == automatic(i));
    const auto range = a->getNormalisableRange();
    REQUIRE(range.start == spec.minValue && range.end == spec.maxValue && a->getDefaultValue() == a->convertTo0to1(spec.defaultValue));
    REQUIRE(p->parameters().base(i) == (i == idx(ParamId::OutLimiter) ? 1.f : spec.defaultValue));
    for (int step=0;step<=256;++step) {
      auto value=a->convertFrom0to1(float(step)/256);
      table<<std::hexfloat<<value<<' '<<a->convertTo0to1(value)<<'\n';
    }
    table << i << '\t' << sid << '\t' << hash << '\t' << spec.name << '\t' << type << '\t'
          << version << '\t' << a->isAutomatable() << '\t' << std::hexfloat << range.start << '\t'
          << range.end << '\t' << spec.defaultValue << '\t' << (spec.choices ? spec.choices : "") << '\n';
    if (spec.type != ParamType::Float) REQUIRE(a->getNumSteps() == int(spec.maxValue - spec.minValue + 1));
  }

  REQUIRE(!(labels >> sid) && !(ids >> vst));
  table.close();
}
struct Host final : juce::AudioPlayHead {
  PositionInfo pos;
  juce::Optional<PositionInfo> getPosition() const override { return pos; }
};

void render(const fs::path& dir, int rate, int block, Quality quality, int scene, int variant) {
  Host host;
  host.pos.setBpm(120);
  host.pos.setIsPlaying(true);
  auto p = std::make_unique<SubdestrucktProcessor>(dir.string());
  const auto bank = factoryPresets();
  const auto& preset = bank.at(scene % 7);
  auto state = preset.second;
  const bool tensorOn = scene % 2;
  state.params[ParamId::TensorEnabled] = tensorOn;
  if (tensorOn) {
    tensor::Pattern pattern;
    pattern.length = 4;
    pattern.steps[0] = 128 + 54;
    pattern.articulation[0] = {106, 77, false, 100};
    REQUIRE(editTensorMemory(state.tensor, 0, pattern).changed());
  }
  if (scene == 4) {
    state.params[ParamId::DstWt1Type] = 6;
    state.params[ParamId::DstGl1Type] = 8;
    state.captures = {{0, 0, 48000, 512, std::vector<float>(1024, .03125f)},
                      {4, 1, 48000, 257, std::vector<float>(514, .25f)}};
  }
  REQUIRE(p->applyPresetState(state, preset.first.name));
  p->setQuality(quality);
  // Le preset charge le son seul. Installer séparément le projet sans
  // réarmer les réglages de son neutralisés par le chargement du preset.
  auto project = p->snapshotState();
  project.tensor = state.tensor;
  project.params[ParamId::TensorEnabled] = state.params[ParamId::TensorEnabled];
#ifdef TR_ENGINE
  if(variant==1) project.paths.micros=10000000;
  if(variant==3) {
    project.paths.mask=15;
    project.paths.flags=0;
    for(auto& loop:project.paths.loops)
      for(int i=0;i<256;++i) loop[size_t(i)]={std::uint16_t(i*128),std::uint16_t(32768-i*128)};
  }
#endif
  if(variant==2 || variant==4) {
    // Atteindre la dernière trame du vrai CLEAR avant de rétablir les
    // mêmes conditions de départ, queues et générateurs compris.
    auto pre=project;
#ifdef TR_ENGINE
    if(variant==2) {
      pre.paths.mask=1;
      pre.paths.loops[0][0]={16384,32768};
    }
#endif
    REQUIRE(p->applyState(pre));
    p->prepareToPlay(rate,block);
    juce::AudioBuffer<float> tmp(2,512);
    juce::MidiBuffer notes;
    notes.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(99)),0);
    p->processBlock(tmp,notes);
#ifdef TR_ENGINE
    REQUIRE(p->engine().activePaths()==unsigned(variant==2));
#endif
    // Même publication que CLEAR, via le rappel de l'état initial, pour
    // comparer aussi la pile de l'hôte sans y ajouter de geste éditorial.
    REQUIRE(p->applyState(project));
    notes.clear();
    p->processBlock(tmp,notes);
#ifdef TR_ENGINE
    REQUIRE(!p->engine().activePaths());
#endif
    p->releaseResources();
    // Le trajet a excité les effets. Repartir du même état sonore et
    // des mêmes réglages d'instance après la purge par prepareToPlay.
  }
  REQUIRE(p->applyState(project));
  p->setPlayHead(&host);
  p->prepareToPlay(rate, block);
  REQUIRE(p->engine().setup().supported && p->quality() == quality);
  const auto installed = p->snapshotState();
  REQUIRE(installed.params.flag(ParamId::TensorEnabled) == tensorOn);
  REQUIRE(installed.tensor == state.tensor);
  REQUIRE(installed.mod == state.mod);
  bool emitted = false;
  const Str id = std::to_string(rate) + "-" + std::to_string(block) + "-" +
                 std::to_string(int(quality)) + "-" + std::to_string(scene);
  std::ofstream raw(dir / (id + ".raw"), std::ios::binary), saved(dir / (id + ".state"));
  raw.exceptions(std::ios::failbit | std::ios::badbit);
  saved.exceptions(std::ios::failbit | std::ios::badbit);
  const int latency = p->getLatencySamples();
  raw.write(reinterpret_cast<const char*>(&latency), 4);
  auto checkpoint = [&] {
    saved << p->dirty() << '\n' << p->undoLabel() << '\n';
    for (auto scope : {StateScope::Daw, StateScope::Preset}) {
      const auto bytes = p->encodeCurrentState(scope);
      PluginState restored;
      Str error;
      REQUIRE(decodeState(bytes, restored, error));
      if (scope == StateScope::Daw) {
        REQUIRE(restored.params.flag(ParamId::TensorEnabled) == tensorOn);
        REQUIRE(restored.tensor == state.tensor);
      }
      auto again=encodeState(restored,"U1M",scope);
#ifdef TR_ENGINE
      if(variant==1) {
        REQUIRE(restored.paths==project.paths && !restored.paths.mask && bytes.size()>8230);
        restored.paths={};
        REQUIRE(again.substr(8230)==encodeState(restored,"U1M",scope));
        saved<<bytes.substr(8230)<<again.substr(8230);
      } else
#endif
        saved << bytes << again;
      REQUIRE(!decodeState("invalid\n" + bytes, restored, error));
      saved << error << '\n';
    }
  };
  checkpoint();
  std::unique_ptr<juce::AudioProcessorEditor> editor(scene ? p->createEditor() : nullptr);
  REQUIRE(!scene || editor);
  bool audible = false;
  const int irregular[] = {17,48,63,1,64,65,127,513};
  int pos = 0;
#ifdef U1M_CANDIDATE
  auto& channel = p->telemetry().observation;
  int wanted = 0;
#endif
  for (int step = 0; pos < rate; ++step) {
    const int n = std::min(rate-pos, scene == 5 ? irregular[step % 8] : block);
    if (step == 6) p->parameters().param(idx(ParamId::WtX))->setValueNotifyingHost(.73f);
    if (step == 16) REQUIRE(p->setBank(p->currentBank() == "factory:metal" ? "factory:saw" : "factory:metal"));
    if (scene == 5 && step == 40) editor.reset();
    if (scene == 5 && step == 52) { editor.reset(p->createEditor()); REQUIRE(editor); }
    p->setNonRealtime(pos >= rate/2 && pos < 3*rate/4);
    host.pos.setTimeInSamples(pos);
    host.pos.setPpqPosition(2.0 * pos / rate);
    host.pos.setIsPlaying(pos < rate/2);
    juce::AudioBuffer<float> audio(2, n);
    audio.clear();
    juce::MidiBuffer midi;
    for (int on : {17, rate/4}) {
      if (on >= pos && on < pos+n) midi.addEvent(juce::MidiMessage::noteOn(1, 60, juce::uint8(99)), on-pos);
      const int off = on + rate/5;
      if (off >= pos && off < pos+n) midi.addEvent(juce::MidiMessage::noteOff(1, 60), off-pos);
    }
#ifdef U1M_CANDIDATE
    const int next = scene < 2 ? 0 : scene == 5 ? (editor ? 1 + (step/9)%3 : 0) : scene == 6 ? 3 : scene >= 7 ? scene-3 : scene-1;
    if (next != wanted) { REQUIRE(channel.request(next)); wanted = next; }
#endif
    const auto original = midi;
    p->processBlock(audio, midi);
    REQUIRE(midi.getNumEvents()==original.getNumEvents());
    auto it=original.begin();
    for(auto e:midi) {
      const auto a=*it;
      REQUIRE(a.samplePosition==e.samplePosition && a.numBytes==e.numBytes &&
              std::equal(a.data,a.data+a.numBytes,e.data));
      saved << e.samplePosition << " " << e.numBytes << '\n';
      ++it;
    }
    const auto& bridge = TensorTestAccess::bridge(p->engine());
    emitted |= bridge.emitted() == 54;
    if (!tensorOn) REQUIRE(!bridge.batches() && bridge.emitted() == -1 && bridge.output().gate == 0);
#ifdef U1M_CANDIDATE
    if (scene != 6) {
      int dates = 0;
      while (const auto* packet = channel.front()) {
        REQUIRE(wanted && packet->header.profile == wanted);
        dates += packet->header.count;
        channel.pop();
      }
      REQUIRE(dates == (wanted == 6 || wanted == 7 ? 1 : wanted ? n*p->engine().setup().oversampling : 0));
    }
#endif
    for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) {
      const float v = audio.getSample(c, i);
      REQUIRE(std::isfinite(v));
      audible |= v != 0;
      raw.write(reinterpret_cast<const char*>(&v), 4);
    }
    pos += n;
  }
  REQUIRE(emitted == tensorOn);
  REQUIRE(audible);
#ifdef U1M_CANDIDATE
  REQUIRE((channel.losses() > 0) == (scene == 6));
#endif
  checkpoint();
  saved.close();
  raw.close();
}
}

int main(int argc, char** argv) try {
  REQUIRE(argc == 3 || argc == 4);
  const int variant = argc==4 ? std::stoi(argv[3]) : 0;
  juce::ScopedJuceInitialiser_GUI gui;
  const fs::path dir(argv[2]);
  REQUIRE(fs::create_directory(dir));
  MidiLearnMap::setPathOverride((dir / "midi").string());
  ui::DisplayPrefs::setPathOverride((dir / "display").string());
  ui::help::Prefs::setPathOverride((dir / "help").string());
  registry(argv[1], dir);
  for (int scene = 0; scene < 18; ++scene)
    for (int rate : {44100,48000,96000}) for (int n : {64,256})
      for (auto q : {Quality::Normal,Quality::High}) render(dir, rate, n, q, scene, variant);
  return 0;
} catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
