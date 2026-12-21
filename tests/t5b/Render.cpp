// T5b. Le même pilote est lié séparément au produit c76bf80 et au candidat.
// Les deux reçoivent les entrées de 755d9a5. Aucun appel de l'un vers l'autre.
#include "plugin/PluginProcessor.h"
#ifdef SBD_OBSERVE_OUTPUT
#include "tests/surete/ObservationSortie.h"
#endif
#include "tests/support/TensorTestAccess.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
namespace fs = std::filesystem;
using namespace sbd;
using Access = TensorTestAccess;

#ifdef T5B_REFERENCE
static_assert(kNumParams == 781 && kStateVersion == 9);
#elif defined(T5B_CANDIDATE)
static_assert(kNumParams == 782 + 6 && idx(ParamId::TensorEnabled) == 781);
#else
#error "pilote T5b sans rôle"
#endif

// Corpus A–D figé de tensor-integration/render.cpp (T5-R1-01).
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

void program(PluginState& state, bool notes) {
  auto& v = state.params;
  v[ParamId::TensorPattern] = 2;  // A3, puis A6 en cours de lecture
  v[ParamId::TensorTimingSwing] = 22;
  v[ParamId::TensorMasterSeedHi] = 0x1234;
  v[ParamId::TensorMasterSeedLo] = 0x5678;
  v[ParamId::TensorSeedMode] = 0;
  for (int c = 0; c < tensor::curveCount; ++c) {
    auto field = [c](ParamId first) { return static_cast<ParamId>(idx(first) + 6 * c); };
    v[field(ParamId::TensorCurveAEnabled)] = 1;
    v[field(ParamId::TensorCurveAProbability)] = 100;
    v[field(ParamId::TensorCurveADeviation)] = 65;
    v[field(ParamId::TensorCurveAPolarity)] = c >= 2;
  }
  for (int m = 0; m < tensor::memoryCount; ++m) {
    tensor::Pattern pattern;
    pattern.length = 8;
    for (int step = 0; step < tensor::stepCount; ++step) {
      const auto pitch = 42 + (5 * m + 3 * step) % 31;
      pattern.steps[step] = static_cast<std::uint8_t>(pitch + (notes && step % 4 != 2 ? 128 : 0));
      pattern.articulation[step] = {static_cast<std::uint8_t>(77 + step % 37), 65, step % 4 == 0, 100};
      for (int c = 0; c < tensor::curveCount; ++c) {
        pattern.curves[c].linear = (c % 2) != 0;
        pattern.curves[c].original[step] = static_cast<std::uint16_t>(1024 + (6401 * c + 7431 * step + m) % 62000);
      }
    }
    char ab[tensor::encodedSize + 1], cd[tensor::extraCurvesSize + 1];
    tensor::encodePattern(pattern, ab);
    tensor::encodeExtraCurves(pattern, cd);
    state.tensor.memories[static_cast<std::size_t>(m)] = {ab, cd};
  }
}

void matrix(PluginState& state, bool via, bool remove) {
  auto& matrix = state.mod;
  const auto add = [&](ModRoute r) {
    const auto tx = modAdd(matrix, r);
    if (!tx.ok || modRouteStatus(matrix).back() != ModInactive::Active)
      throw std::runtime_error("liaison de contrôle inactive " + tx.error);
  };
  // Modulation témoin sensible aux découpes DSP. Conserver son ordre et son identifiant.
  ModRoute gain;
  gain.source = ModSource::Lfo3;
  gain.dest = ParamId::OutGain;
  gain.depth = 0.075f;
  add(gain);
  const ParamId targets[]{ParamId::Macro1, ParamId::WtLevel, ParamId::Op1Level, ParamId::OutGain};
  for (int c = 0; c < tensor::curveCount; ++c) {
    const auto signal = static_cast<ModSource>(static_cast<int>(ModSource::TensorA) + c);
    ModRoute route;
    route.source = via ? ModSource::Lfo2 : signal;
    route.via = via ? signal : ModSource::None;
    route.viaAmount = 0.25f;
    route.invert = true;
    route.polarity = ModPolarity::Free;
    route.offset = 0.125f;
    route.dest = targets[c];
    route.depth = c == 3 ? -0.05f : 0.25f;
    route.rate = c == 3 ? ModRate::Control : ModRate::Audio;
    add(route);
  }
  ModRoute macro;
  macro.source = ModSource::Macro1;
  macro.dest = ParamId::WtLevel;
  macro.depth = 0.25f;
  macro.rate = ModRate::Audio;
  add(macro);
  if (!remove) return;
  const auto before = matrix.routes.size();
  // Construire le témoin par suppression physique, sans la vue OFF du candidat.
  matrix.routes.erase(std::remove_if(matrix.routes.begin(), matrix.routes.end(), [](const ModRoute& r) {
    return (r.source >= ModSource::TensorA && r.source <= ModSource::TensorD) ||
           (r.via >= ModSource::TensorA && r.via <= ModSource::TensorD);
  }), matrix.routes.end());
  if (matrix.routes.size() + 4 != before) throw std::runtime_error("témoin sans TENSOR incorrect");
}

struct Trace {
  std::ofstream out;
  std::uint64_t batches = 0;
  int pitch = -1;
  unsigned visited = 0, patterns = 0, attacks = 0;
  bool pending = false, wrapped = false, stopped = false, tie = false, rest = false;
  double position = 0;

  void open(fs::path file) {
    out.exceptions(std::ios::badbit | std::ios::failbit);
    out.open(file.replace_extension(".trace"));
    out << std::hexfloat;
  }

  void observe(const Engine& e, int start, int count) {
    const auto& bridge = Access::bridge(e);
    const auto& seq = bridge.sequencer();
    const auto& transport = bridge.transport();
    const auto& output = bridge.output();
    const int note = bridge.emitted();
    // Un bloc d'au plus 64 échantillons peut ouvrir au plus un nouveau lot.
    if (bridge.batches() == batches) return;
    if (bridge.batches() != ++batches) throw std::runtime_error("lot manquant dans la trace");
    const int sample = start + count + bridge.remaining() - tensor::batchFrames;
    if (sample < start || sample >= start + count || (note >= 0 && !Access::held(e, note, true)))
      throw std::runtime_error("date de lot ou tenue TENSOR incohérente");
    if (note >= 0 && note != pitch) {
      ++attacks;
      tie |= pitch >= 0;
    }
    rest |= seq.sounding() && attacks > 0 && note < 0;
    pitch = note;
    if (seq.sounding()) {
      if (seq.playPattern != 2 && seq.playPattern != 5) throw std::runtime_error("Pattern joué inattendu");
      patterns |= 1u << seq.playPattern;
    }
    pending |= seq.pendingMemory() == 5;
    wrapped |= transport.playing && position > transport.position;
    position = transport.position;
    stopped |= !transport.playing && !seq.running && note < 0;
    out << sample << ' ' << batches << ' ' << seq.playPattern << ' ' << seq.pendingMemory() << ' ' << seq.step
        << ' ' << note << ' ' << Access::note(e) << ' ' << Access::velocity(e) << ' ' << Access::gate(e)
        << ' ' << transport.position << ' ' << output.pitch << ' ' << output.gate;
    for (int c = 0; c < tensor::curveCount; ++c) {
      const auto& obs = seq.curveObservation(c);
      if (obs.event && obs.step >= 0 && output.curves[c] != 0.0) visited |= 1u << c;
      out << ' ' << obs.event << ' ' << obs.step << ' ' << obs.generated << ' ' << output.curves[c];
    }
    out << '\n';
  }

  void finish() {
    out.close();
    if (attacks < 2 || !tie || !rest || !pending || !wrapped || !stopped || visited != 15 ||
        patterns != ((1u << 2) | (1u << 5)))
      throw std::runtime_error("scène incomplète : attaques=" + std::to_string(attacks) +
          " Tie/repos/attente/boucle/arrêt=" + std::to_string(tie) + std::to_string(rest) +
          std::to_string(pending) + std::to_string(wrapped) + std::to_string(stopped) +
          " pistes=" + std::to_string(visited) + " motifs=" + std::to_string(patterns));
  }
};

void render(const fs::path& output, PluginState state, std::size_t preset, char scene,
            int config, const std::string& mode) {
  const bool active = scene == 'E';
  [[maybe_unused]] const bool enabled = mode == "plain" || mode == "active" || mode == "notes" || mode == "curves";
  const int rate = rates[config];
  const int maximum = active ? tensor::batchFrames : config == 0 ? 512 : config == 1 ? 257 : 256;
  const auto quality = config == 2 ? Quality::High : Quality::Normal;
  if (scene == 'C') {
    state.params[ParamId::VoiceMode] = 1;
    state.params[ParamId::VoicePriority] = 2;
  }
  Host host;
  auto proc = std::make_unique<SubdestrucktProcessor>(output.parent_path().string());
  if (!(proc->midiLearn() == MidiLearnMap{}) || !proc->applyPresetState(state, names[preset]))
    throw std::runtime_error("profil MIDI ou preset incorrect");
  proc->setQuality(quality);
  if (mode == "plain") {
#ifdef T5B_CANDIDATE
    if (!proc->setTensorParameter(ParamId::TensorEnabled, 1))
      throw std::runtime_error("interrupteur ON refusé");
#endif
  } else {
    state = proc->snapshotState();
    program(state, mode != "curves");
    matrix(state, mode == "via", mode == "clean" || mode == "notes");
    if (mode == "clean") state.tensor.memories = {};
#ifdef T5B_CANDIDATE
    state.params[ParamId::TensorEnabled] = enabled ? 1.0f : 0.0f;
#endif
    if (!proc->applyState(state)) throw std::runtime_error("document refusé");
    const auto installed = proc->snapshotState();
    if (!(installed.mod == state.mod) || installed.tensor != state.tensor || installed.params != state.params)
      throw std::runtime_error("matrice, mémoires ou paramètres modifiés");
  }
#ifdef T5B_CANDIDATE
  if (proc->snapshotState().params.flag(ParamId::TensorEnabled) != enabled)
    throw std::runtime_error("état de l'interrupteur incorrect");
#endif
  proc->setPlayHead(&host);
  proc->setNonRealtime(scene == 'D');
  proc->prepareToPlay(rate, maximum);
  if (!proc->engine().setup().supported || proc->quality() != quality || proc->snapshotState().seed != state.seed)
    throw std::runtime_error("préparation, qualité ou graine incorrecte");
  const int latency = proc->getLatencySamples();
#ifdef SBD_OBSERVE_OUTPUT
  sbd_observation::negativeTests();
  sbd_observation::Take take(2 * rate);
#endif
  juce::MidiBuffer events;
  keyboard(events, active ? 'B' : scene, rate);
  if (active) {
    events.addEvent(juce::MidiMessage::noteOn(1, 73, juce::uint8(99)), rate / 2);
    events.addEvent(juce::MidiMessage::noteOff(1, 73), 5 * rate / 4);
  }
  Trace trace;
  if (mode == "active") trace.open(output);
  std::ofstream file(output, std::ios::binary);
  file.exceptions(std::ios::failbit | std::ios::badbit);
  static_assert(sizeof(float) == 4);
  const auto header = static_cast<std::uint32_t>(latency);
  file.write(reinterpret_cast<const char*>(&header), sizeof(header));

  std::size_t block = 0;
  bool audible = false;
  std::array<float, 1024> audio{};
  for (int start = 0; start < 2 * rate;) {
    const int next = host.locate(active ? 'C' : scene, start, rate);
    if (active && start == rate / 2) proc->parameters().setExact(idx(ParamId::TensorPattern), 5);
    if (scene == 'D' && start == 7 * rate / 4) proc->setNonRealtime(false);
    const int target = !active && config == 1 ? irregular[block % std::size(irregular)] : maximum;
    const int count = std::min(next - start, target);
    juce::AudioBuffer<float> buffer(2, count);
    buffer.clear();
    juce::MidiBuffer midi;
    midi.addEvents(events, start, count, -start);
#ifdef SBD_OBSERVE_OUTPUT
    take.expect(start, count);
#endif
    proc->processBlock(buffer, midi);
#ifdef SBD_OBSERVE_OUTPUT
    take.complete();
#endif
    const auto& e = proc->engine();
    if (mode == "active") trace.observe(e, start, count);
#ifdef T5B_CANDIDATE
    if (!enabled) {
      const auto& bridge = Access::bridge(e);
      if (bridge.batches() || bridge.emitted() != -1 || bridge.output().gate != 0)
        throw std::runtime_error("activité TENSOR sur OFF");
      for (double cv : bridge.output().curves)
        if (cv != 0 || std::signbit(cv)) throw std::runtime_error("sortie CV sur OFF");
    }
#endif
    if (latency < 0 || latency != proc->getLatencySamples()) throw std::runtime_error("latence invalide ou instable");
    for (int i = 0; i < count; ++i) {
      for (int ch = 0; ch < 2; ++ch) {
        const float sample = buffer.getSample(ch, i);
        if (!std::isfinite(sample)) throw std::runtime_error("signal non fini");
        audible |= sample != 0;
        audio[static_cast<std::size_t>(2 * i + ch)] = sample;
      }
    }
    file.write(reinterpret_cast<const char*>(audio.data()), static_cast<std::streamsize>(count * 2 * sizeof(float)));
    start += count;
    ++block;
  }
  file.close();
  if (mode == "active") trace.finish();
  if (preset == 0 && scene != 'A' && !audible) throw std::runtime_error("Init joué muet");
#ifdef SBD_OBSERVE_OUTPUT
  take.write(output, latency);
#endif
  proc->releaseResources();
}
}  // namespace

int main(int argc, char** argv) {
  std::string current;
  try {
    if (argc != 4) throw std::runtime_error("usage : t5b_render <entrées> <sorties> <mode>");
    const fs::path inputs = argv[1], outputs = argv[2];
    const std::string mode = argv[3];
    const bool active = mode == "active" || mode == "muted" || mode == "notes" || mode == "curves";
    if (!active && mode != "plain" && mode != "clean" && mode != "source" && mode != "via")
      throw std::runtime_error("mode inconnu");
#ifdef T5B_REFERENCE
    if (mode != "plain" && mode != "clean" && mode != "active")
      throw std::runtime_error("mode réservé au candidat");
#endif
    juce::ScopedJuceInitialiser_GUI juceInit;
    fs::create_directories(outputs);
    MidiLearnMap::setPathOverride((outputs / "empty-midi-profile").string());
    for (std::size_t i = 0; i < (active ? 1u : names.size()); ++i) {
      const std::string key = "0" + std::to_string(i);
      current = key + ".sdpreset";
      std::ifstream in(inputs / current, std::ios::binary);
      const std::string bytes{std::istreambuf_iterator<char>(in), {}};
      PluginState state;
      std::string error;
      if (!decodeState(bytes, state, error) || state.hasInstance) throw std::runtime_error("preset illisible " + error);
      for (const char scene : active ? std::string("E") : std::string("ABCD"))
        for (int config = 0; config < 3; ++config) {
          current = (active ? "active-" : key + "-" + scene + "-") + std::to_string(config) + ".bin";
          render(outputs / current, state, i, scene, config, mode);
        }
      std::cout << mode << ' ' << names[i] << (active ? " (3 rendus)" : " (12 rendus)") << std::endl;
    }
    return 0;
  } catch (const std::exception& e) {
    std::cerr << "T5b " << current << ' ' << e.what() << std::endl;
    return 1;
  }
}
