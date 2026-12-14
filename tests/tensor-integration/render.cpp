// T2-R1-01. Même pilote pour les deux arbres. Seul le binaire de référence écrit les entrées.
#include "plugin/PluginProcessor.h"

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

void render(const fs::path& output, size_t preset, PluginState state, char scene, int config) {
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
  processor->prepareToPlay(rate, maximum);
  if (!processor->engine().setup().supported || processor->quality() != quality || processor->snapshotState().seed != state.seed)
    throw std::runtime_error("préparation, qualité ou graine incorrecte");
  const int latency = processor->getLatencySamples();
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
    processor->processBlock(buffer, midi);
    if (latency < 0 || latency != processor->getLatencySamples()) throw std::runtime_error("latence invalide ou instable");
    for (int i = 0; i < n; ++i)
      for (int ch = 0; ch < 2; ++ch)
        audio.push_back(buffer.getSample(ch, i));
    start += n;
    ++block;
  }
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
    if (argc != 4 || (std::string(argv[3]) != "ref" && std::string(argv[3]) != "candidate"))
      throw std::runtime_error("usage : render <entrées> <sorties> <ref|candidate>");
    juce::ScopedJuceInitialiser_GUI juceInit;
    const fs::path inputs = argv[1], outputs = argv[2];
    fs::create_directories(outputs);
    MidiLearnMap::setPathOverride((outputs / "empty-midi-profile").string());
    if (std::string(argv[3]) == "ref") {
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
          render(outputs / current, i, state, scene, config);
        }
      std::cout << argv[3] << " " << names[i] << " (12 rendus)" << std::endl;
    }
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "T2-R1-01 " << current << " " << e.what() << std::endl;
    return 1;
  }
}
