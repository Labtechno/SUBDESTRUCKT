// T2-R1-01. Même pilote pour les deux arbres. Seul le binaire de référence écrit les entrées.
#include "plugin/PluginProcessor.h"
#ifdef SBD_OBSERVE_OUTPUT
#include "tests/surete/ObservationSortie.h"
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef T2_CANDIDATE
#include "tests/support/TensorTestAccess.h"

namespace sbd {
Engine& TensorTestAccess::engine(SubdestrucktProcessor& processor) { return processor.engine_; }
}  // namespace sbd
#endif

namespace {
namespace fs = std::filesystem;
using namespace sbd;

constexpr std::array<const char*, 7> names{"Init (0.1.0-b5)", "Cross Metal", "FM Bell Bank", "Doom Fold Comb",
                                           "Glitch Lab", "Spectral Formants", "Ring Destroyer"};
constexpr int rates[] = {44100, 48000, 96000};
constexpr int irregular[] = {17, 48, 63, 1, 64, 65, 127, 257};

struct Host final : juce::AudioPlayHead {
  juce::Optional<PositionInfo> position;
  juce::Optional<PositionInfo> getPosition() const override { return position; }

  // Renvoie la première frontière de transport à ne pas franchir pendant le bloc.
  int locate(char scene, int start, int rate) {
    const int end = 2 * rate;
    const int stop = 7 * rate / 4;
    if (scene == 'A' && start < rate) {
      position = {};
      return rate;
    }

    PositionInfo info;
    info.setIsPlaying(scene == 'B' || (scene != 'A' && start < stop));
    info.setTimeSignature(TimeSignature{4, 4});
    int next = end;
    int sample = scene == 'A' ? 0 : start;
    double bpm = 120.0;
    if (scene == 'C' || scene == 'D') {
      sample = std::min(start, stop);
      if (start < stop) next = stop;
    }
    double ppq = 2.0 * sample / rate;
    if (scene == 'C') {
      info.setIsLooping(true);
      info.setLoopPoints(LoopPoints{8.0, 9.75});
      if (start < rate / 2) {
        next = rate / 2;
        ppq += 8.0;
      } else {
        bpm = 90.0;
        if (start < rate) {
          next = rate;
          ppq = 9.0 + 1.5 * (sample - rate / 2) / rate;
        } else {
          sample -= rate;
          ppq = 8.0 + 1.5 * sample / rate;
        }
      }
      sample += 4 * rate;
    }
    info.setTimeInSamples(sample);
    info.setTimeInSeconds(double(sample) / rate);
    info.setBpm(bpm);
    info.setPpqPosition(ppq);
    info.setPpqPositionOfLastBarStart(4.0 * std::floor(ppq / 4.0));
    position = info;
    return next;
  }
};

void keyboard(juce::MidiBuffer& midi, char scene, int rate) {
  if (scene == 'A') return;
  using M = juce::MidiMessage;
  midi.addEvent(M::noteOn(1, 60, juce::uint8(100)), 17);
  midi.addEvent(M::noteOn(1, 67, juce::uint8(90)), 4095);
  midi.addEvent(M::pitchWheel(1, 8192 + 4096), 5000);
  midi.addEvent(M::pitchWheel(1, 8192), 7000);
  midi.addEvent(M::noteOff(1, 67), 8192);
  midi.addEvent(M::controllerEvent(1, 64, 127), 9000);
  midi.addEvent(M::noteOff(1, 60), 12289);
  midi.addEvent(M::controllerEvent(1, 64, 0), 16383);
  if (scene == 'C') {
    midi.addEvent(M::allNotesOff(1), 5 * rate / 4);
    midi.addEvent(M::allSoundOff(1), 3 * rate / 2);
  }
}

#ifdef T2_CANDIDATE
void checkEmpty(const tensor::Sequencer& s) {
  const auto encode = [](const tensor::Pattern& pattern) {
    char ab[tensor::encodedSize + 1], cd[tensor::extraCurvesSize + 1];
    tensor::encodePattern(pattern, ab);
    tensor::encodeExtraCurves(pattern, cd);
    return std::string(ab) + cd;
  };
  const auto empty = encode(tensor::Pattern{});
  for (const auto& pattern : s.patterns)
    if (encode(pattern) != empty) throw std::runtime_error("mémoire TENSOR différente du défaut T1");
}

struct EmptyPass {
  // Le retour du rendu restaure le compteur direct, y compris si le droit temporaire prend fin.
  struct Progress {
    std::uint64_t batches = 0;
    int remaining = 0;
  } live, offline;
  std::uint64_t segments = 0;

  void observe(const Engine& e, bool rendering, int start, int n, int panicEnd, const juce::MidiBuffer& midi) {
    const auto& b = TensorTestAccess::bridge(e);
    auto& previous = rendering ? offline : live;
    if (previous.batches == 0) checkEmpty(b.sequencer());
    if (b.sequencer().localRun || std::fpclassify(b.output().gate) != FP_ZERO || b.emitted() != -1)
      throw std::runtime_error("RUN ou note TENSOR à vide au bloc " + std::to_string(start));
    if (e.autonomyAuthorized() && n > previous.remaining && b.batches() <= previous.batches)
      throw std::runtime_error("lot TENSOR absent au bloc " + std::to_string(start));
    previous = {b.batches(), b.remaining()};

    // Aucun bloc du pilote ne dépasse le maximum préparé. Seuls les offsets MIDI
    // distincts et la fin de la rampe Panic (5 ms) coupent le rendu historique.
    ++segments;
    int last = 0;
    for (const auto event : midi) {
      if (event.samplePosition != last) ++segments;
      last = event.samplePosition;
    }
    if (start < panicEnd && panicEnd < start + n) ++segments;
    const auto actual = TensorTestAccess::segments(e);
    if (actual != segments)
      throw std::runtime_error("bloc " + std::to_string(start) + ", segments DSP " +
                               std::to_string(actual) + " au lieu de " + std::to_string(segments));
  }
};
#endif

void render(const fs::path& output, size_t preset, PluginState state, char scene, int config, [[maybe_unused]] bool forced) {
  const int rate = rates[config];
  const int maximum = config == 0 ? 512 : config == 1 ? 257 : 256;
  const Quality quality = config == 2 ? Quality::High : Quality::Normal;
  if (scene == 'C') {
    state.params[ParamId::VoiceMode] = 1.0f;      // Legato
    state.params[ParamId::VoicePriority] = 2.0f;  // High
  }
  Host host;
  auto processor = std::make_unique<SubdestrucktProcessor>(output.parent_path().string());
  if (!(processor->midiLearn() == MidiLearnMap{}) || !processor->applyPresetState(state, names[preset]))
    throw std::runtime_error("profil MIDI ou preset incorrect");
  processor->setQuality(quality);
  processor->setPlayHead(&host);
  processor->setNonRealtime(scene == 'D');
#ifdef T2_CANDIDATE
  EmptyPass pass;
  if (processor->parameters().base(idx(ParamId::TensorEnabled)) != 0.0f)
    throw std::runtime_error("TENSOR actif par défaut");
  if (forced) {
    if (!processor->setTensorParameter(ParamId::TensorEnabled, 1.0f))
      throw std::runtime_error("activation du pont forcé refusée");
    auto& engine = TensorTestAccess::engine(*processor);
    checkEmpty(TensorTestAccess::bridge(engine).initial);
    TensorTestAccess::activate(engine);
  }
  const int panicEnd = scene == 'C' ? 3 * rate / 2 + static_cast<int>(std::lround(0.005 * rate)) : -1;
#endif
  processor->prepareToPlay(rate, maximum);
  if (!processor->engine().setup().supported || processor->quality() != quality || processor->snapshotState().seed != state.seed)
    throw std::runtime_error("préparation, qualité ou graine incorrecte");
  const int latency = processor->getLatencySamples();
#ifdef SBD_OBSERVE_OUTPUT
  sbd_observation::negativeTests();
  sbd_observation::Take take(2 * rate);
#endif
  juce::MidiBuffer events;
  keyboard(events, scene, rate);
  std::vector<float> audio;
  audio.reserve(static_cast<size_t>(4 * rate));
  size_t block = 0;
  for (int start = 0; start < 2 * rate;) {
    const int next = host.locate(scene, start, rate);
    if (scene == 'D' && start == 7 * rate / 4) processor->setNonRealtime(false);
    const int target = config == 1 ? irregular[block % std::size(irregular)] : maximum;
    const int n = std::min(next - start, target);
    juce::AudioBuffer<float> buffer(2, n);
    buffer.clear();
    juce::MidiBuffer midi;
    midi.addEvents(events, start, n, -start);
#ifdef SBD_OBSERVE_OUTPUT
    take.expect(start, n);
#endif
    processor->processBlock(buffer, midi);
#ifdef SBD_OBSERVE_OUTPUT
    take.complete();
#endif
#ifdef T2_CANDIDATE
    if (forced) pass.observe(processor->engine(), processor->isNonRealtime(), start, n, panicEnd, midi);
    else if (TensorTestAccess::bridge(processor->engine()).batches() != 0)
      throw std::runtime_error("lot TENSOR sur OFF au bloc " + std::to_string(start));
#endif
    if (latency < 0 || latency != processor->getLatencySamples()) throw std::runtime_error("latence invalide ou instable");
    for (int i = 0; i < n; ++i)
      for (int ch = 0; ch < 2; ++ch)
        audio.push_back(buffer.getSample(ch, i));
    start += n;
    ++block;
  }
#ifdef T2_CANDIDATE
  if (forced) {
    if ((scene == 'D' ? pass.offline : pass.live).batches == 0)
      throw std::runtime_error("aucun lot TENSOR dans le contexte essayé");
    std::cout << output.filename().string() << " lots directs " << pass.live.batches
              << ", lots export " << pass.offline.batches << ", segments DSP " << pass.segments << '\n';
  }
#endif
#ifdef SBD_OBSERVE_OUTPUT
  take.write(output, latency);
#endif
  processor->releaseResources();
  static_assert(sizeof(float) == 4);
  const auto header = static_cast<std::uint32_t>(latency);
  std::ofstream file(output, std::ios::binary);
  file.exceptions(std::ios::failbit | std::ios::badbit);
  file.write(reinterpret_cast<const char*>(&header), sizeof(header));
  file.write(reinterpret_cast<const char*>(audio.data()), static_cast<std::streamsize>(audio.size() * sizeof(float)));
  file.close();
}
}  // namespace

int main(int argc, char** argv) {
  std::string current;
  try {
    const std::string mode = argc == 4 ? argv[3] : "";
#ifdef T2_CANDIDATE
    if (mode != "candidate" && mode != "forced")
      throw std::runtime_error("usage : render <entrées> <sorties> <candidate|forced>");
#else
    if (mode != "ref") throw std::runtime_error("usage : render <entrées> <sorties> ref");
#endif
    juce::ScopedJuceInitialiser_GUI juceInit;
    const fs::path inputs = argv[1], outputs = argv[2];
    fs::create_directories(outputs);
    MidiLearnMap::setPathOverride((outputs / "empty-midi-profile").string());
    if (mode == "ref") {
      fs::create_directories(inputs);
      const auto bank = factoryPresets();
      if (bank.size() != names.size()) throw std::runtime_error("nombre de presets de référence incorrect");
      for (size_t i = 0; i < names.size(); ++i) {
        if (bank[i].first.name != names[i]) throw std::runtime_error("ordre des presets de référence incorrect");
        std::ofstream out(inputs / ("0" + std::to_string(i) + ".sdpreset"), std::ios::binary);
        out.exceptions(std::ios::failbit | std::ios::badbit);
        out << encodeState(bank[i].second, "T2-R1-01", StateScope::Preset);
        out.close();
      }
    }
    for (size_t i = 0; i < names.size(); ++i) {
      const std::string key = "0" + std::to_string(i);
      current = key + ".sdpreset";
      std::ifstream in(inputs / current, std::ios::binary);
      if (!in) throw std::runtime_error("entrée de référence absente");
      const std::string bytes{std::istreambuf_iterator<char>(in), {}};
      PluginState state;
      std::string error;
      if (!decodeState(bytes, state, error) || state.hasInstance) throw std::runtime_error("preset illisible " + error);
      for (char scene : {'A', 'B', 'C', 'D'})
        for (int config = 0; config < 3; ++config) {
          current = key + "-" + scene + "-" + std::to_string(config) + ".bin";
          render(outputs / current, i, state, scene, config, mode == "forced");
        }
      std::cout << mode << " " << names[i] << " (12 rendus)" << std::endl;
    }
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "T2-R1-01 " << current << " " << e.what() << std::endl;
    return 1;
  }
}
