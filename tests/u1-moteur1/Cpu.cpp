// Une série, même processeur et même chronologie des deux côtés. L'éditeur
// existe réellement dans la scène ouverte. Lecture hors chronomètre.
#include "plugin/PluginProcessor.h"
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#include "support/TensorTestAccess.h"
#include "support/TensorPatterns.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace sbd;
namespace {
void require(bool ok, const char* cause) { if (!ok) throw std::runtime_error(cause); }
struct ClockHost final : juce::AudioPlayHead {
  PositionInfo pos;
  juce::Optional<PositionInfo> getPosition() const override { return pos; }
};
}

int main(int argc, char** argv) try {
  require(argc == 7, "arguments");
  const std::string mode(argv[1]);
  const int preset = std::stoi(argv[2]), rate = std::stoi(argv[3]), n = std::stoi(argv[4]);
  const bool active = mode.at(0) == 'A', proof = std::string(argv[5]) == "preuve";
  const int view = std::stoi(mode.substr(1));  // -1 ouvert, 0 fermé, 1..n en service, 101.. après arrêt
  const auto dir = std::filesystem::path(argv[6]).parent_path().string();
  juce::ScopedJuceInitialiser_GUI gui;
  MidiLearnMap::setPathOverride(dir + "/midi");
  ui::DisplayPrefs::setPathOverride(dir + "/display");
  ui::help::Prefs::setPathOverride(dir + "/help");
  ClockHost host;
  host.pos.setIsPlaying(true);
  host.pos.setBpm(120);
  auto p = std::make_unique<SubdestrucktProcessor>(dir);
  auto bank = factoryPresets();
  auto state = bank.at(preset).second;
  require(bank.at(preset).first.name == (preset ? "Cross Metal" : "Init (0.1.0-b5)"), "preset");
  state.params[ParamId::TensorEnabled] = active;
  if (active) {
    tensor::Sequencer seq(48000);
    t2::load(seq);
    require(editTensorMemory(state.tensor, 0, seq.patterns[0]).changed(), "motif");
    const ParamId dest[]{ParamId::WtX, ParamId::WtY, ParamId::WtLevel, ParamId::Op1Level};
    for (int i = 0; i < 4; ++i) {
      ModRoute r;
      r.source = static_cast<ModSource>(int(ModSource::TensorA) + i);
      r.dest = dest[i];
      r.rate = ModRate::Audio;
      r.depth = 0.125f;
      require(modAdd(state.mod, r).ok && modRouteStatus(state.mod).back() == ModInactive::Active, "route");
    }
  }
  require(p->applyPresetState(state, bank[preset].first.name), "chargement");
  p->setQuality(Quality::Normal);
  // Le preset charge le son seul. Installer séparément le projet sans
  // réarmer les réglages de son neutralisés par le chargement du preset.
  auto project = p->snapshotState();
  project.tensor = state.tensor;
  project.params[ParamId::TensorEnabled] = state.params[ParamId::TensorEnabled];
  require(p->applyState(project), "projet TENSOR");
  p->setPlayHead(&host);
  p->prepareToPlay(rate, n);
  require(p->engine().setup().supported, "préparation");
  const auto installed = p->snapshotState();
  require(installed.params.flag(ParamId::TensorEnabled) == active, "interrupteur TENSOR");
  require(installed.tensor == state.tensor, "mémoire TENSOR");
  require(installed.mod == state.mod, "liaisons TENSOR");
  bool emitted = false;
  unsigned curves = 0;
  std::unique_ptr<juce::AudioProcessorEditor> editor(view == -1 ? p->createEditor() : nullptr);
  require(view != -1 || editor, "éditeur");
  std::ofstream out(argv[6], std::ios::binary);
  out.exceptions(std::ios::failbit | std::ios::badbit);
  juce::AudioBuffer<float> audio(2, n);
  juce::MidiBuffer midi;
  using Clock = std::chrono::steady_clock;
  std::array<long long, 2048> times{};
  bool sound = false;
#ifdef U1M_CANDIDATE
  auto& channel = p->telemetry().observation;
  int wanted = view > 0 ? view % 100 : 0;
  if (wanted) require(channel.request(wanted), "demande");
#endif
  for (int i = 0; i < 2304; ++i) {
    host.pos.setTimeInSamples(int64_t(i) * n);
    host.pos.setPpqPosition(2.0 * i * n / rate);
    midi.clear();
    if (!active && !i) midi.addEvent(juce::MidiMessage::noteOn(1, 60, juce::uint8(100)), 17);
    audio.clear();
#ifdef U1M_CANDIDATE
    if (i == 128 && view >= 100) { channel.request(0); wanted = 0; }
#endif
    const auto start = Clock::now();
    p->processBlock(audio, midi);
    const auto end = Clock::now();
    // Lire le pont après le chronométrage sur les deux arbres.
    const auto& bridge = TensorTestAccess::bridge(p->engine());
    emitted |= bridge.emitted() == 48 || bridge.emitted() == 72;
    for (int c = 0; c < 4; ++c)
      if (bridge.output().curves[c] != 0) curves |= 1u << c;
    if (!active) require(!bridge.batches() && bridge.emitted() == -1 && !curves, "activité TENSOR sur OFF");
    if (i >= 256) times[i-256] = std::chrono::duration_cast<std::chrono::nanoseconds>(end-start).count();
#ifdef U1M_CANDIDATE
    int dates = 0;
    while (const auto* packet = channel.front()) {
      require(wanted && packet->header.profile == wanted && packet->header.count, "profil");
      dates += packet->header.count;
      channel.pop();
    }
    require(!channel.losses() && dates == (wanted == 6 || wanted == 7 ? 1 : wanted ? n * p->engine().setup().oversampling : 0), "dates");
#endif
    for (int c = 0; c < 2; ++c) {
      const auto* data = audio.getReadPointer(c);
      if (proof) out.write(reinterpret_cast<const char*>(data), n * sizeof(float));
      for (int k = 0; k < n; ++k) {
        require(std::isfinite(data[k]), "non fini");
        sound |= data[k] != 0;
      }
    }
  }
  if (active) require(emitted && curves == 15, "notes ou courbes TENSOR absentes");
  require(sound, "silence");
  if (!proof) for (auto v : times) out << v << '\n';
  out.close();
  return 0;
} catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }
