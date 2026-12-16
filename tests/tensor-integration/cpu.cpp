// T2-CPU-01, T3-CPU-01 et CPU-NEG-01. Une invocation = une série complète sur un seul cœur, sans éditeur.
#include "core/PresetOps.h"
#include "engine/Engine.h"
#ifdef T2_CANDIDATE
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"
#endif
#ifdef T3_CANDIDATE
#include "engine/TensorBridge.h"
#endif

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace {
using namespace sbd;
constexpr int warmup = 256, blocks = 2048;

#ifdef T3_CANDIDATE
// En charge, jouer le motif du témoin natif T2 via la publication de production.
// Pour isoler la prise, comparer deux séries avec exactement les mêmes réglages
// par bloc et le même contenu entendu sur A1. Les quinze autres mémoires varient.
struct Images {
  TensorImage model;
  ParamValues settings;
  std::array<std::uint64_t, blocks> generations{};
  bool replace;

  Images(const std::string& mode, const ParamValues& sound) : settings(sound), replace(mode == "replace") {
    if (!replace && mode != "stable" && mode != "image") throw std::runtime_error("mode T3 inconnu");
    tensor::Sequencer native(48000.0);
    t2::load(native);
    model.patterns.fill(native.patterns[0]);
    model.notes = true;
    settings[ParamId::TensorMasterSeedHi] = 0x1234;
    settings[ParamId::TensorMasterSeedLo] = 0x5678;
    settings[ParamId::TensorMutationEnabled] = mode == "image";
    settings[ParamId::TensorMutationProbability] = 75;
    for (int c = 0; c < tensor::curveCount; ++c) {
      auto at = [c](ParamId first) { return static_cast<ParamId>(idx(first) + 6 * c); };
      settings[at(ParamId::TensorCurveAEnabled)] = 1;
      settings[at(ParamId::TensorCurveAProbability)] = 75;
      settings[at(ParamId::TensorCurveADeviation)] = 65;
      settings[at(ParamId::TensorCurveAPolarity)] = c >= 2;
    }
  }

  void stage(Engine& e, int i) {
    if (!settings.flag(ParamId::TensorMutationEnabled)) settings[ParamId::TensorMutationProbability] = i % 101;
    if (i != 0 && !replace) return;
    auto image = std::make_unique<TensorImage>(model);
    image->generation = e.tensorRevision() + 2;
    for (int m = 1; m < tensor::memoryCount; ++m)
      image->patterns[m].curves[3].original[tensor::stepCount - 1] = static_cast<std::uint16_t>(i + m);
    e.beginTensorUpdate();
    e.finishTensorUpdate(std::move(image));
  }

  void observe(Engine& e, int i, bool proof) {
    const auto generation = e.tensorGeneration();
    const int applied = replace ? i : 0;
    if (generation != 2 * static_cast<std::uint64_t>(applied + 1))
      throw std::runtime_error("génération T3 absente ou retardée au bloc " + std::to_string(i));
    if (i >= warmup) generations[i - warmup] = generation / 2;  // numéro de prise, deux marqueurs par génération
    if (proof) {
      const auto& seq = TensorTestAccess::bridge(e).sequencer();
      for (int m = 1; m < tensor::memoryCount; ++m)
        if (seq.patterns[m].curves[3].original[tensor::stepCount - 1] != applied + m)
          throw std::runtime_error("image T3 incomplète au bloc " + std::to_string(i));
    }
    e.collectTensorGarbage();
  }
};
#elif defined(T2_CANDIDATE)
// Le témoin reçoit le même flux Pitch/Gate et quatre courbes au même instant,
// sans lancer le séquenceur ni son horloge dans la fenêtre chronométrée.
const tensor::Output* nextBatch = nullptr;
const tensor::Output* endBatch = nullptr;
bool overflow = false;
void inject(TensorBridge& bridge) noexcept {
  if (nextBatch == endBatch) {
    overflow = true;
    TensorTestAccess::supply(bridge, {}, 0);
    return;
  }
  TensorTestAccess::supply(bridge, *nextBatch++, 12u);  // Charge : C et D bipolaires
}

std::vector<tensor::Output> trace(double rate, int frames) {
  tensor::Sequencer native(rate);
  t2::load(native);
  native.setSampleRate(rate);
  tensor::Transport t;
  t.hostPattern = t.playing = true;
  std::vector<tensor::Output> result;
  for (int i = 0; i < frames; i += tensor::batchFrames) {
    t.position = tensor::quarter * (2.0 * i / rate);
    t.barStart = 4 * tensor::quarter * std::floor(t.position / (4 * tensor::quarter));
    result.push_back(native.render(t, false, false));
  }
  return result;
}
#endif

// La spécialisation normale ne chronomètre que le traitement d'origine.
template<bool slow>
int runSeries(const std::string& mode, int preset, int rate, int size, bool proof, const char* path) {
  const auto bank = factoryPresets();
  auto state = bank.at(preset).second;
  if (bank.at(preset).first.name != (preset ? "Cross Metal" : "Init (0.1.0-b5)") ||
      (size != 64 && size != 512) || (rate != 48000 && rate != 96000))
    throw std::runtime_error("configuration CPU invalide");
  const auto waves = FactoryBanks::get(state.bank);
  if (!waves) throw std::runtime_error("banque indisponible");
  Engine e(waves);
#ifdef T2_CANDIDATE
  // Y compris les témoins ralentis. Le choix reste hors de la boucle chronométrée.
  state.params[ParamId::TensorEnabled] = mode == "empty" ? 0.0f : 1.0f;
  const auto connect = [&] {
    const ParamId dest[]{ParamId::WtX, ParamId::WtY, ParamId::WtLevel, ParamId::Op1Level};
    for (int i = 0; i < 4; ++i) {
      ModRoute route;
      route.source = static_cast<ModSource>(static_cast<int>(ModSource::TensorA) + i);
      route.dest = dest[i];
      route.rate = ModRate::Audio;
      route.depth = 0.125f;
      if (!modAdd(state.mod, route).ok || modRouteStatus(state.mod).back() != ModInactive::Active)
        throw std::runtime_error("liaison Charge inactive");
    }
  };
#ifdef T3_CANDIDATE
  Images images(mode, state.params);
  connect();
#else
  std::vector<tensor::Output> prepared;
  if (mode == "active" || mode == "replay") {
    if (mode == "active") t2::load(TensorTestAccess::bridge(e).initial);
    else {
      prepared = trace(rate, (blocks + warmup) * size);
      nextBatch = prepared.data();
      endBatch = nextBatch + prepared.size();
      TensorTestAccess::replay(e, inject);
    }
    connect();
  } else if (mode != "empty") throw std::runtime_error("mode inconnu");
#endif
#else
  if (mode != "empty") throw std::runtime_error("mode hors référence");
#endif
  e.setParameters(state.params);
  e.setSeed(state.seed);
  e.setLfoCurves(state.lfoCurves);
  if (!e.prepare(rate, size, Quality::Normal)) throw std::runtime_error("préparation CPU");
  RouteTable routes;
  std::string error;
  if (!routes.assign(state.routes, state.nextRouteId, error)) throw std::runtime_error(error);
  e.setTopologyImmediate(routes.compile());
  e.setModMatrixImmediate(*compileModMatrix(state.mod));

  std::ofstream file(path, std::ios::binary);
  file.exceptions(std::ios::failbit | std::ios::badbit);
  std::array<float, 512> l{}, r{};
  std::array<long long, blocks> ns{};
  const auto key = MidiEvent::noteOn(17, 60, 100);
  TransportInfo t;
  t.valid = t.playing = true;
#ifdef T2_CANDIDATE
  t.hasBpm = t.hasPpq = true;
#endif
  bool audible = false;
  using Clock = std::chrono::steady_clock;
#ifndef T3_CANDIDATE
  constexpr auto delay = std::chrono::microseconds(100);
  auto minimum = Clock::duration::max();
  int delayed = 0;
#endif
  for (int i = 0; i < warmup + blocks; ++i) {
    t.ppq = 2.0 * i * size / rate;
    e.setTransport(t);
    const int count = i == 0 && mode == "empty" ? 1 : 0;
#ifdef T3_CANDIDATE
    images.stage(e, i);  // producteur, hors mesure
    const auto process = [&] {
      e.setProjectParameters(images.settings, e.tensorRevision());
      e.process(l.data(), r.data(), size, &key, count);
    };
    if (proof || i < warmup) process();
    else {
      const auto a = Clock::now();
      process();
      const auto b = Clock::now();
      ns[i - warmup] = std::chrono::duration_cast<std::chrono::nanoseconds>(b - a).count();
    }
    images.observe(e, i, proof);  // contrôle et collecte hors mesure
#else
    if constexpr (slow) {
      // Même retard après chaque bloc, y compris pendant la chauffe et la preuve audio.
      const auto a = Clock::now();
      e.process(l.data(), r.data(), size, &key, count);
      const auto start = Clock::now();
      auto b = start;
      while (b - start < delay) b = Clock::now();
      minimum = std::min(minimum, b - start);
      ++delayed;
      if (!proof && i >= warmup)
        ns[i - warmup] = std::chrono::duration_cast<std::chrono::nanoseconds>(b - a).count();
    } else if (proof || i < warmup) {
      e.process(l.data(), r.data(), size, &key, count);
    } else {
      const auto a = Clock::now();
      e.process(l.data(), r.data(), size, &key, count);
      const auto b = Clock::now();
      ns[i - warmup] = std::chrono::duration_cast<std::chrono::nanoseconds>(b - a).count();
    }
#endif
    if (proof) {
      for (int k = 0; k < size; ++k) {
        if (!std::isfinite(l[k]) || !std::isfinite(r[k])) throw std::runtime_error("signal CPU non fini");
        audible |= l[k] != 0 || r[k] != 0;
      }
      for (const auto* data : {l.data(), r.data()})
        file.write(reinterpret_cast<const char*>(data), size * sizeof(float));
    }
  }
  if (proof && !audible) throw std::runtime_error("signal CPU muet");
#ifdef T3_CANDIDATE
  if (!proof)
    for (int i = 0; i < blocks; ++i) file << ns[i] << '\t' << images.generations[i] << '\n';
#else
  if (!proof) for (auto elapsed : ns) file << elapsed << '\n';
#endif
  file.close();
#ifdef T3_CANDIDATE
  if (TensorTestAccess::bridge(e).batches() != static_cast<std::uint64_t>((warmup + blocks) * size / tensor::batchFrames))
    throw std::runtime_error("nombre de lots CPU T3");
#elif defined(T2_CANDIDATE)
  const auto batches = TensorTestAccess::bridge(e).batches();
  if ((mode == "active" && batches != static_cast<std::uint64_t>((warmup + blocks) * size / 64)) ||
      (mode == "replay" && (batches || overflow || nextBatch != endBatch)))
    throw std::runtime_error("nombre de lots CPU");
#endif
#ifndef T3_CANDIDATE
  if constexpr (slow) {
    if (delayed != warmup + blocks || minimum < delay)
      throw std::runtime_error("retard CPU-NEG-01 incomplet");
    const long long minNs = std::chrono::duration_cast<std::chrono::nanoseconds>(minimum).count();
    std::printf("CPU-NEG-01 blocks=%d min_ns=%lld\n", delayed, minNs);
  }
#endif
  return 0;
}
}  // namespace

int main(int argc, char** argv) try {
  if (argc != 7) throw std::runtime_error("usage : cpu mode preset fréquence taille preuve|mesure fichier");
  const std::string mode(argv[1]);
  const int preset = std::stoi(argv[2]), rate = std::stoi(argv[3]), size = std::stoi(argv[4]);
  const bool proof = std::string(argv[5]) == "preuve";
  if (!proof && std::string(argv[5]) != "mesure") throw std::runtime_error("action CPU inconnue");
#if defined(T2_CANDIDATE) && !defined(T3_CANDIDATE)
  if (mode == "empty-slow" || mode == "replay-slow") {
    if (preset != 1 || rate != 48000 || size != 64) throw std::runtime_error("configuration CPU-NEG-01 invalide");
    return runSeries<true>(mode == "empty-slow" ? "empty" : "replay", preset, rate, size, proof, argv[6]);
  }
#endif
  return runSeries<false>(mode, preset, rate, size, proof, argv[6]);
} catch (const std::exception& e) {
  std::fprintf(stderr, "CPU : %s\n", e.what());
  return 1;
}
