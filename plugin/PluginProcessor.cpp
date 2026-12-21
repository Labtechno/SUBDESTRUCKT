#include "PluginProcessor.h"
#include "OutputSafety.h"

#include "core/WtLibrary.h"

#include <algorithm>
#include <chrono>
#include <thread>

#include <fstream>
#include <filesystem>
#include <sstream>

#include "BuildInfo.h"
#include "ui/MainEditor.h"

namespace sbd {

namespace {
const char* kWriter = SUBDESTRUCKT_BUILD_ID " " SUBDESTRUCKT_COMMIT;

std::unique_ptr<juce::RangedAudioParameter> makeParameter(int i) {
  const auto& s = paramSpec(i);
  const juce::ParameterID pid{s.stableId, s.version};
  switch (s.type) {
    case ParamType::Choice: {
      juce::StringArray labels;
      for (int k = 0; k < choiceCount(static_cast<ParamId>(i)); ++k) labels.add(choiceLabel(static_cast<ParamId>(i), k));
      return std::make_unique<juce::AudioParameterChoice>(
          pid, s.name, labels, static_cast<int>(s.defaultValue),
          juce::AudioParameterChoiceAttributes().withAutomatable(s.automatable));
    }
    case ParamType::Bool:
      return std::make_unique<juce::AudioParameterBool>(pid, s.name, s.defaultValue >= 0.5f,
                                                        juce::AudioParameterBoolAttributes().withAutomatable(s.automatable));
    case ParamType::Int:
      return std::make_unique<juce::AudioParameterInt>(
          pid, s.name, static_cast<int>(s.minValue), static_cast<int>(s.maxValue), static_cast<int>(s.defaultValue),
          juce::AudioParameterIntAttributes().withAutomatable(s.automatable).withLabel(s.unit));
    case ParamType::Float: break;
  }
  juce::NormalisableRange<float> range(s.minValue, s.maxValue);
  // Paramètres v1 : correspondance normalisée linéaire de 0.1.0-b5 conservée (automation existante). Nouveaux
  // paramètres en fréquence/durée : correspondance logarithmique centrée sur la moyenne géométrique.
  // MM-2 (2026-12-03) : les attaques v2 dont la plage commence désormais à 0 gardent leur courbure, centrée comme
  // avant sur √(1 ms × max).
  if (s.version > 1 && (s.domain == Domain::Oct || s.domain == Domain::Time) && s.minValue > 0.0f)
    range.setSkewForCentre(std::sqrt(s.minValue * s.maxValue));
  else if (s.version > 1 && s.domain == Domain::Time && s.minValue <= 0.0f && s.maxValue > 0.001f) {
    // même courbe que setSkewForCentre(√(1 ms × max)), calculée en double : une durée de quelques microsecondes fait
    // l'aller-retour valeur -> position -> valeur à 1e-6 près (MM2-04)
    const double skew = std::log(0.5) / std::log(std::sqrt(0.001 * static_cast<double>(s.maxValue)) / static_cast<double>(s.maxValue));
    range = juce::NormalisableRange<float>(
        s.minValue, s.maxValue,
        [skew](float start, float end, float n) {
          const double p = juce::jlimit(0.0, 1.0, static_cast<double>(n));
          return static_cast<float>(start + (static_cast<double>(end) - start) * (p > 0.0 ? std::exp(std::log(p) / skew) : 0.0));
        },
        [skew](float start, float end, float v) {
          const double r = juce::jlimit(0.0, 1.0, (static_cast<double>(v) - start) / (static_cast<double>(end) - start));
          return static_cast<float>(r > 0.0 ? std::pow(r, skew) : 0.0);
        });
  }
  return std::make_unique<juce::AudioParameterFloat>(
      pid, s.name, range, s.defaultValue,
      juce::AudioParameterFloatAttributes().withLabel(s.unit).withAutomatable(s.automatable).withStringFromValueFunction(
          [i](float v, int) { return juce::String(formatValue(static_cast<ParamId>(i), v)); }));
}

float readTyped(const juce::RangedAudioParameter* p, ParamType t) noexcept {
  switch (t) {
    case ParamType::Float: return static_cast<const juce::AudioParameterFloat*>(p)->get();
    case ParamType::Choice: return static_cast<float>(static_cast<const juce::AudioParameterChoice*>(p)->getIndex());
    case ParamType::Bool: return static_cast<const juce::AudioParameterBool*>(p)->get() ? 1.0f : 0.0f;
    case ParamType::Int: return static_cast<float>(static_cast<const juce::AudioParameterInt*>(p)->get());
  }
  return 0.0f;
}
}  // namespace

// ---------------------------------------------------------------- ParameterBridge
float ParameterBridge::base(int index) const noexcept {
  const auto i = static_cast<size_t>(index);
  const float hostValue = readTyped(params_[i], paramSpec(index).type);
  // Valeur exacte restaurée conservée tant que l'hôte n'a pas réellement modifié le paramètre : un écho de la même
  // valeur normalisée (aller-retour float/double de l'hôte, correspondance logarithmique) n'est pas une modification.
  if (!soundIndex(index)) return hostValue;  // les 47 valeurs entières sont exactes dans JUCE
  if (hasExact_[i].load(std::memory_order_acquire) &&
      std::fabs(params_[i]->getValue() - hostValueAtRestore_[i].load(std::memory_order_relaxed)) <= 1e-6f)
    return exact_[i].load(std::memory_order_relaxed);
  return hostValue;
}

void ParameterBridge::setExact(int index, float value) {
  const auto i = static_cast<size_t>(index);
  auto* p = params_[i];
  hasExact_[i].store(false, std::memory_order_release);
  p->setValueNotifyingHost(p->convertTo0to1(value));
  if (!soundIndex(index)) return;
  exact_[i].store(value, std::memory_order_relaxed);
  hostValueAtRestore_[i].store(p->getValue(), std::memory_order_relaxed);  // valeur normalisée hôte
  hasExact_[i].store(true, std::memory_order_release);
}

ParamValues ParameterBridge::values() const noexcept {
  ParamValues v;
  for (int i = 0; i < kNumParams; ++i) v.v[static_cast<size_t>(i)] = base(i);
  return v;
}

// ---------------------------------------------------------------- MIDI Learn (préférence utilisateur globale)
std::string MidiLearnMap::defaultPath() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno")
      .getChildFile("SUBDESTRUCKT")
      .getChildFile("midi_learn.txt")
      .getFullPathName()
      .toStdString();
}

static std::string& learnPathOverride() {
  static std::string p;
  return p;
}
std::string MidiLearnMap::path() { return learnPathOverride().empty() ? defaultPath() : learnPathOverride(); }
void MidiLearnMap::setPathOverride(const std::string& p) { learnPathOverride() = p; }
bool MidiLearnMap::learnableParam(int i) noexcept {
  if (!soundIndex(i) || !paramSpec(i).automatable) return false;
  for (ParamId a : {ParamId::FltWtArm, ParamId::FltFmArm, ParamId::FltGlArm, ParamId::DstWt1Arm, ParamId::DstWt2Arm, ParamId::DstFm1Arm,
                    ParamId::DstFm2Arm, ParamId::DstGl1Arm, ParamId::DstGl2Arm})
    if (i == idx(a)) return false;
  return true;
}

bool MidiLearnMap::load(const std::string& path) {
  std::ifstream in(path);
  if (!in) return false;
  MidiLearnMap m;
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream ls(line);
    int cc = -1;
    std::string sid;
    if (!(ls >> cc >> sid) || cc < 0 || cc > 127 || reservedCc(cc)) continue;  // ligne invalide ou CC réservée : ignorée
    ParamId id;
    if (findParam(sid, id) && learnableParam(idx(id))) m.ccToParam[static_cast<size_t>(cc)] = static_cast<std::int16_t>(idx(id));
  }
  *this = m;
  return true;
}

bool MidiLearnMap::save(const std::string& path) const {
  juce::File(path).getParentDirectory().createDirectory();
  std::ofstream out(path, std::ios::trunc);
  if (!out) return false;
  out << "# SUBDESTRUCKT MIDI Learn (global, hors presets) : <cc> <StableID>\n";
  for (int cc = 0; cc < 128; ++cc)
    if (ccToParam[static_cast<size_t>(cc)] >= 0) out << cc << " " << paramSpec(ccToParam[static_cast<size_t>(cc)]).stableId << "\n";
  return static_cast<bool>(out);
}

// ---------------------------------------------------------------- processeur
static std::string presetDir() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno").getChildFile("SUBDESTRUCKT").getChildFile("Presets").getFullPathName().toStdString();
}

SubdestrucktProcessor::SubdestrucktProcessor(const std::string& presetDirectory)
    : juce::AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      engine_(FactoryBanks::get("factory:saw")),
      library_(presetDirectory.empty() ? presetDir() : presetDirectory) {
  gestures_.owner = this;
  for (int i = 0; i < kNumParams; ++i) {
    auto param = makeParameter(i);
    // Initial value only. Keep the host default and legacy state migration at zero.
    if (i == idx(ParamId::OutLimiter)) param->setValue(1.0f);
    bridge_.attach(i, param.get());
    param->addListener(&gestures_);
    addParameter(param.release());
  }
  const PluginState initial = defaultState();  // preset minimal
  std::string err;
  routes_.assign(initial.routes, initial.nextRouteId, err);
  engine_.setTopologyImmediate(routes_.compile());
  learn_.load(MidiLearnMap::path());
  for (int cc = 0; cc < 128; ++cc) learnRt_[static_cast<size_t>(cc)].store(learn_.ccToParam[static_cast<size_t>(cc)]);
  startTimerHz(30);
}

SubdestrucktProcessor::~SubdestrucktProcessor() {
  stopTimer();
  for (int i = 0; i < kNumParams; ++i) bridge_.param(i)->removeListener(&gestures_);
}

bool SubdestrucktProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
  return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo() && layouts.getMainInputChannelSet().isDisabled();
}

void SubdestrucktProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
  std::lock_guard<std::mutex> lock(controlMutex_);
  sampleRate_ = sampleRate;
  blockSize_ = samplesPerBlock;
  const auto revision = engine_.tensorRevision();
  engine_.setProjectParameters(bridge_.values(), revision);
  engine_.setSeed(seed_);
  engine_.setLfoCurves(lfoCurves_);
  if (auto b = resolveBank(bank_)) engine_.setBankImmediate(b);
  engine_.prepare(sampleRate, samplesPerBlock, instance_.quality);
  CompiledTopology c = routes_.compile();
  c.serial = ++serial_;
  engine_.setTopologyImmediate(c);
  auto m = compileModMatrix(mod_);
  m->serial = ++modSerial_;
  engine_.setModMatrixImmediate(*m);
  engine_.setDrone(instance_.drone);
  // Latence déclarée à l'hôte (PDC) : décimation + chaînes ; ne change qu'aux transitions structurelles.
  setLatencySamples(engine_.setup().latencySamples);
}

void SubdestrucktProcessor::reprepareLocked() {
  if (!(sampleRate_ > 0.0)) return;
  suspendProcessing(true);  // transition contrôlée hors RT : aucun bloc pendant la reconstruction
  const auto revision = engine_.tensorRevision();
  engine_.setProjectParameters(bridge_.values(), revision);
  engine_.setSeed(seed_);
  engine_.setLfoCurves(lfoCurves_);
  if (auto b = resolveBank(bank_)) engine_.setBankImmediate(b);
  engine_.prepare(sampleRate_, blockSize_, instance_.quality, true);
  CompiledTopology c = routes_.compile();
  c.serial = ++serial_;
  engine_.setTopologyImmediate(c);
  auto m = compileModMatrix(mod_);
  m->serial = ++modSerial_;
  engine_.setModMatrixImmediate(*m);
  engine_.setDrone(instance_.drone);
  setLatencySamples(engine_.setup().latencySamples);
  suspendProcessing(false);
}

void SubdestrucktProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
  juce::ScopedNoDenormals noDenormals;
  const auto t0 = juce::Time::getHighResolutionTicks();
  const int n = buffer.getNumSamples();
  if (buffer.getNumChannels() < 2 || n <= 0) {
    buffer.clear();
    return;
  }
  const auto revision = engine_.tensorRevision();
  ParamValues pv = bridge_.values();
  if (evolveActive_.load(std::memory_order_acquire))
    for (int i = 0; i < kNumSoundParams; ++i)
      if (evolvedOn_[static_cast<size_t>(i)].load(std::memory_order_relaxed)) pv.v[static_cast<size_t>(i)] = evolved_[static_cast<size_t>(i)].load(std::memory_order_relaxed);
  engine_.setProjectParameters(pv, revision);
  // Transport (ARCH-G4.3, TRANSPORT AUTHORIZATION) : INCONNU si l'hôte ne fournit ni playhead ni position, ou si le
  // contexte VST3 est absent (JUCE 9.0.6 le remet à zéro : temps = 0/0, non fini) ; jamais assimilé à un ARRÊT.
  TransportInfo tr;
  tr.offline = isNonRealtime();  // VST3 : processMode == kOffline, mis à jour à chaque process()
  if (auto* ph = getPlayHead()) {
    if (const auto pos = ph->getPosition()) {
      const auto secs = pos->getTimeInSeconds();
      if (!secs.hasValue() || std::isfinite(*secs)) {
        tr.valid = true;
        tr.playing = pos->getIsPlaying();
        tr.recording = pos->getIsRecording();
        // Conserver les entrées historiques des LFO et enveloppes. Les replis de TENSOR
        // se font dans le pont à partir des seuls repères disponibles et valides.
        if (const auto bpm = pos->getBpm()) {
          tr.bpm = *bpm;
          tr.hasBpm = std::isfinite(*bpm) && *bpm > 0.0;
        }
        if (const auto ppq = pos->getPpqPosition()) {
          tr.ppq = *ppq;
          tr.hasPpq = std::isfinite(*ppq);
        }
        if (const auto samples = pos->getTimeInSamples()) {
          tr.samples = *samples;
          tr.hasSamples = true;
        }
        if (const auto bar = pos->getPpqPositionOfLastBarStart(); bar && std::isfinite(*bar)) {
          tr.barStart = *bar;
          tr.hasBar = true;
        }
        if (const auto sig = pos->getTimeSignature(); sig && sig->numerator > 0 && sig->denominator > 0) {
          tr.numerator = sig->numerator;
          tr.denominator = sig->denominator;
          tr.hasSignature = true;
        }
        tr.looping = pos->getIsLooping();
        if (const auto loop = pos->getLoopPoints(); loop && std::isfinite(loop->ppqStart) &&
            std::isfinite(loop->ppqEnd) && loop->ppqStart < loop->ppqEnd) {
          tr.loopStart = loop->ppqStart;
          tr.loopEnd = loop->ppqEnd;
          tr.hasLoop = true;
        }
      }
    }
  }
  engine_.setTransport(tr);

  // MIDI -> événements du cœur, décodage des octets bruts (aucun objet alloué). Omni : tous les canaux.
  int count = 0;
  if (panicRequested_.exchange(false)) midi_[static_cast<size_t>(count++)] = MidiEvent::allSoundOff(0);
  for (const auto meta : midi) {
    if (count >= static_cast<int>(midi_.size())) break;
    const juce::uint8* d = meta.data;
    if (meta.numBytes < 2) continue;
    const int status = d[0] & 0xF0;
    const int pos = juce::jlimit(0, n - 1, meta.samplePosition);
    if (status == 0xD0) {
      midi_[static_cast<size_t>(count++)] = MidiEvent::channelPressure(pos, d[1] & 0x7F);
      continue;
    }
    if (meta.numBytes < 3) continue;
    if (status == 0x90) {
      midi_[static_cast<size_t>(count++)] =
          d[2] > 0 ? MidiEvent::noteOn(pos, d[1] & 0x7F, d[2] & 0x7F) : MidiEvent::noteOff(pos, d[1] & 0x7F);
    } else if (status == 0x80) {
      midi_[static_cast<size_t>(count++)] = MidiEvent::noteOff(pos, d[1] & 0x7F);
    } else if (status == 0xE0) {
      midi_[static_cast<size_t>(count++)] = MidiEvent::pitchBend(pos, ((d[2] & 0x7F) << 7 | (d[1] & 0x7F)) - 8192);
    } else if (status == 0xB0) {
      const int cc = d[1] & 0x7F, val = d[2] & 0x7F;
      if (cc == 120) {
        midi_[static_cast<size_t>(count++)] = MidiEvent::allSoundOff(pos);
      } else if (cc == 123) {
        midi_[static_cast<size_t>(count++)] = MidiEvent::allNotesOff(pos);
      } else {
        midi_[static_cast<size_t>(count++)] = MidiEvent::controller(pos, cc, val);
        // MIDI Learn : capture et contrôle (transmis au thread message par une file sans verrou)
        const int target = learnTarget_.load(std::memory_order_relaxed);
        if (target >= 0 && !MidiLearnMap::reservedCc(cc)) {  // CC réservées jamais apprises (lecture d'une constante)
          learnRt_[static_cast<size_t>(cc)].store(static_cast<std::int16_t>(target), std::memory_order_relaxed);
          learnCaptured_.store(cc, std::memory_order_release);
          learnTarget_.store(-1, std::memory_order_relaxed);
        }
        const int mapped = learnRt_[static_cast<size_t>(cc)].load(std::memory_order_relaxed);
        if (mapped >= 0) {
          const std::uint32_t w = ccWrite_.load(std::memory_order_relaxed);
          if (w - ccRead_.load(std::memory_order_acquire) < ccFifo_.size()) {
            ccFifo_[w % ccFifo_.size()] = CcEvent{static_cast<std::int16_t>(mapped), val / 127.0f};
            ccWrite_.store(w + 1, std::memory_order_release);
          }
        }
      }
    }
  }
  engine_.process(buffer.getWritePointer(0), buffer.getWritePointer(1), n, midi_.data(), count);
  outputSafety::process(buffer.getWritePointer(0), buffer.getWritePointer(1), n);
  for (int ch = 2; ch < buffer.getNumChannels(); ++ch) buffer.clear(ch, 0, n);
  const double el = juce::Time::highResolutionTicksToSeconds(juce::Time::getHighResolutionTicks() - t0);
  if (sampleRate_ > 0.0) engine_.telemetry().cpuLoad.store(static_cast<float>(el * sampleRate_ / n), std::memory_order_relaxed);
}

double SubdestrucktProcessor::getTailLengthSeconds() const {
  return static_cast<double>(bridge_.base(static_cast<int>(ParamId::AmpRelease)));
}

juce::AudioProcessorEditor* SubdestrucktProcessor::createEditor() { return new ui::MainEditor(*this); }

// ---------------------------------------------------------------- état
PluginState SubdestrucktProcessor::snapshotState() const {
  PluginState s;
  std::lock_guard<std::mutex> lock(controlMutex_);
  s.params = bridge_.values();
  if (publishingTensor_)
    std::copy(publishingTensor_->v.begin() + kNumSoundParams, publishingTensor_->v.begin() + kTensorEnd,
              s.params.v.begin() + kNumSoundParams);
  s.tensor = tensorState_;
  s.paths = paths_;
  s.routes = routes_.routes();
  s.nextRouteId = routes_.nextRouteId();
  s.bank = bank_;
  if (bank_.rfind("user:", 0) == 0)
    if (auto b = UserBanks::get(bank_)) {  // banque utilisateur : intégrée à l'état (projet/preset autonome)
      s.bankRaw = b->raw();
      s.bankNx = b->nx();
      s.bankNy = b->ny();
      s.bankName = b->name();
    }
  s.mod = mod_;
  s.macroNames = macroNames_;
  s.lfoCurves = lfoCurves_;
  s.seed = seed_;
  s.streamCounters = streamCounters_;
  s.instance = instance_;
  s.captures = captures_;
  return s;
}

std::string SubdestrucktProcessor::encodeCurrentState(StateScope scope) const {
  return encodeState(snapshotState(), kWriter, scope);
}

void SubdestrucktProcessor::getStateInformation(juce::MemoryBlock& destData) {
  // sauvegarde DAW autonome : capture des emplacements D2/S2 armés (gel en cours) avant l'encodage ; attente bornée
  // (50 ms) d'une frontière de bloc audio, sinon la dernière capture connue est conservée.
  std::uint32_t want = 0;
  // instance suspendue (AUT-06) : aucune capture du tampon d'exécution (vide ou non autorisé) ; les captures restaurées
  // sont conservées telles quelles
  // captures retenues non encore restituées (autorisation récente) : conservées telles quelles (aucune perte)
  // ARCH-UI-04-R1 (R-28, TA-R14) : seule une autorisation NORMALE permet la capture automatique ; un rendu hors temps
  // réel sous autorisation temporaire n'écrit jamais dans les captures persistées
  for (int k = 0; k < 6 && engine_.autonomyNormallyAuthorized() && !engine_.capturesPending(); ++k) {
    const int b = idx(ParamId::DstWt1Type) + k * static_cast<int>(DstOff::Count);
    const int t = static_cast<int>(bridge_.values().v[static_cast<size_t>(b)] + 0.5f);
    if ((t == static_cast<int>(DstType::D2) || t == static_cast<int>(DstType::S2)) &&
        bridge_.values().v[static_cast<size_t>(b + static_cast<int>(DstOff::Arm))] >= 0.5f)
      want |= 1u << k;
  }
  if (want) {
    for (int k = 0; k < 6; ++k)
      if (want & (1u << k)) engine_.requestCapture(k);
    for (int i = 0; i < 25 && collectCaptures(want) != want; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(2));
  }
  const std::string text = encodeCurrentState(StateScope::Daw);
  destData.replaceAll(text.data(), text.size());
}

void SubdestrucktProcessor::setStateInformation(const void* data, int sizeInBytes) {
  if (data == nullptr || sizeInBytes <= 0) return;
  const std::string text(static_cast<const char*>(data), static_cast<size_t>(sizeInBytes));
  PluginState s;
  std::string err;
  if (!decodeState(text, s, err)) {  // refus complet : l'état courant est conservé
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Etat refuse : " + err;
    return;
  }
  // projet DAW / duplication d'instance : configuration restaurée fidèlement, armements compris (G-21w) ; l'exécution
  // autonome est suspendue (nouvelle génération, captures retenues par le moteur) jusqu'à une autorisation : début de
  // lecture ou d'enregistrement, rendu hors temps réel, ou action explicite (TRANSPORT AUTHORIZATION, ARCH-G4.3).
  // Drone : `drone_restore` décide de restaurer la configuration du Drone, jamais son exécution (RF-03).
  const bool autonomous = anyArmed(s) || !s.captures.empty() || (s.hasInstance && s.instance.droneRestore && s.instance.drone);
  if (autonomous) engine_.setAutonomyAuthorized(false);
  restoringFromHost_ = true;
  applyState(s, false);
  restoringFromHost_ = false;
  if (autonomous) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ += " ; etats autonomes suspendus jusqu'a la lecture (ou Autoriser)";
  }
}

bool SubdestrucktProcessor::applyState(const PluginState& state, bool fromPreset) {
  if (fromPreset && state.tensorSection) return false;
  bool reprepare = false;
  std::unique_ptr<TensorImage> image;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    if (publishingTensor_) return false;
    std::string err;
    // Un ancien projet efface aussi les données de l'instance, même en v1 sans instance.
    // Les appels génériques sur un son vierge conservent le modèle initial du banc T2.
    if (!fromPreset && (restoringFromHost_ || state.hasTensorData() || engine_.tensorRevision() != 0)) {
      image = std::make_unique<TensorImage>();
      if (!prepareTensorImage(state.tensor, engine_.tensorRevision() + 2, *image, err)) return false;
    }
    if (!validateState(state, err) || !routes_.assign(state.routes, state.nextRouteId, err)) {
      lastMessage_ = "Etat refuse : " + err;
      return false;
    }
    if (image) {
      engine_.beginTensorUpdate();
      engine_.clearTensorCommands();
      image->project = ++tensorProject_;
      publishingTensor_ = &state.params;
      tensorState_ = state.tensor;
      tensorClipboard_ = {};
      undo_.clear();
      gestureBefore_.reset();
      modGestureBefore_.reset();
      gestureDepth_ = 0;
    }
    // Un état générique (hôte, Undo/Redo, transaction) ne prouve pas l'identité d'un fichier de preset.
    presetIdentity_.clear();
    reprepare = state.seed != seed_ || (!fromPreset && state.hasInstance && state.instance.quality != instance_.quality);
    if (paths_ != state.paths || pathPreview_) {
      paths_ = state.paths;
      pathPreview_ = false;
      publishPathsLocked(paths_);
    }
    mod_ = state.mod;
    bank_ = state.bank;
    macroNames_ = state.macroNames;
    lfoCurves_ = state.lfoCurves;
    seed_ = state.seed;
    streamCounters_ = state.streamCounters;
    captures_ = state.captures;
    // captures R2 : préparées ici (hors RT) et publiées au moteur, qui les retient et ne les applique que sous
    // autorisation, à une frontière de bloc (ARCH-G4.3) ; ensemble vide publié pour effacer les captures précédentes
    publishCapturesLocked(true);
    if (!fromPreset && state.hasInstance) {
      instance_.quality = state.instance.quality;
      instance_.droneRestore = state.instance.droneRestore;
      // Drone : restauré seulement si l'autorisation locale enregistrée le permet ; un preset ne l'active jamais
      instance_.drone = state.instance.droneRestore && state.instance.drone;
      engine_.setDrone(instance_.drone);
    }
    // MO3-MSG-01 (autorisation du propriétaire du 2026-12-13 : « Oui, corriger (Recommandé) ») : la version 6 reste le
    // format écrit pour tout état sans liaison OFF (la 7 seulement avec une liaison OFF, voir encodeState) ; une
    // migration n'est donc annoncée que pour une version lue antérieure à 6
    constexpr int kOldestWrittenVersion = 6;
    lastMessage_ = state.sourceVersion < kOldestWrittenVersion ? "Etat v" + std::to_string(state.sourceVersion) + " migre et charge" : "Etat charge";
    if (!state.bankRaw.empty() && !resolveBank(state.bank)) {  // banque utilisateur intégrée : reconstruite hors RT
      std::string e2;
      if (auto b = WtBank::build(state.bank, state.bankName, state.bankNx, state.bankNy, state.bankRaw, WtBank::Options{}, e2)) UserBanks::add(b);
    }
    if (!resolveBank(bank_)) lastMessage_ += " ; banque absente : " + bank_ + " (reference conservee, lecture Saw)";
    publishTopologyLocked();
    publishModLocked();
    publishBankLocked();
    publishCurvesLocked();
  }
  // notifications hôte hors verrou (les écouteurs peuvent rappeler l'API de contrôle)
  for (int i = 0; i < kNumParams; ++i) if (soundIndex(i)) bridge_.setExact(i, state.params.v[static_cast<size_t>(i)]);
  if (image) finishTensorChange(std::move(image), nullptr, state.params);
  if (reprepare) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    reprepareLocked();
  }
  notifyState();
  return true;
}

bool SubdestrucktProcessor::transact(const std::function<bool(PluginState&)>& edit, const std::string& cause) {
  const PluginState before = snapshotState();
  PluginState s = before;
  if (!edit(s)) return false;
  if (s.tensorSection) return false;
  // Y compris pour Init ou un masque forgé qui remplace tout PluginState.
  s.tensor = before.tensor;
  std::copy(before.params.v.begin() + kNumSoundParams, before.params.v.begin() + kTensorEnd, s.params.v.begin() + kNumSoundParams);
  std::string err;
  if (!validateState(s, err)) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = cause + " refuse : " + err;
    return false;
  }
  s.hasInstance = false;  // une transaction d'édition ne modifie pas la préférence d'instance
  const auto presetOrigin = currentPresetIdentity();
  const bool ok = applyState(s, true);
  if (ok) {
    {
      std::lock_guard<std::mutex> lock(controlMutex_);
      presetIdentity_ = presetOrigin;  // édition du preset courant, comme un geste de potentiomètre
    }
    record(before, cause);
    quietStateLoaded();
  }
  return ok;
}

// R2-O (décision du propriétaire du 2026-12-04 : « Corriger, même version », verrou plugin/ levé pour cette seule
// correction) : une modification (transaction, Annuler, Rétablir) applique l'état complet, mais n'annonce plus
// « Etat charge », réservé au chargement d'un preset ou d'un projet ; la barre reste vide. Un avertissement de l'état
// (banque absente) est gardé tel quel.
void SubdestrucktProcessor::quietStateLoaded() {
  std::lock_guard<std::mutex> lock(controlMutex_);
  if (lastMessage_ == "Etat charge") lastMessage_.clear();
}

void SubdestrucktProcessor::record(const PluginState& before, const std::string& cause) {
  if (applyingHistory_) return;
  undo_.push(before, snapshotState(), cause);
  dirty_.store(true);
  markHostDirty();
}

// INC-22 (2026-12-03, décision du propriétaire « Partout, touche plugin/ ») : un réglage non automatisable (type de
// filtre, FREEZE…) ou un état sans paramètre (nom de macro, courbe, banque, réseau, matrice) ne marquait pas le morceau
// modifié : Reason quittait sans proposer d'enregistrer. Chaque transaction de l'utilisateur et chaque changement d'état
// non hôte le signalent maintenant à l'hôte ; jamais pendant la restauration d'un projet par l'hôte.
void SubdestrucktProcessor::markHostDirty() {
  if (restoringFromHost_) return;
  updateHostDisplay(juce::AudioProcessor::ChangeDetails{}.withNonParameterStateChanged(true));
}

void SubdestrucktProcessor::GestureListener::parameterGestureChanged(int index, bool starting) {
  // Les gestes du son restent historiques. Les écritures hôte du suffixe
  // ne sont pas des gestes de l'éditeur TENSOR.
  if (!juce::MessageManager::existsAndIsCurrentThread()) return;  // gestes : thread message uniquement
  if (!soundIndex(index) || owner->applyingHistory_ || owner->restoringFromHost_) return;
  auto& o = *owner;
  if (starting) {
    if (o.gestureDepth_++ == 0) o.gestureBefore_ = std::make_unique<PluginState>(o.snapshotState());
  } else if (o.gestureDepth_ > 0 && --o.gestureDepth_ == 0 && o.gestureBefore_) {
    o.record(*o.gestureBefore_, "geste");
    o.gestureBefore_.reset();
  }
}

int SubdestrucktProcessor::tensorEditTarget() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  const int target = tensorEnabled() ? tensorPlaying() : static_cast<int>(bridge_.base(idx(ParamId::TensorPattern)));
  return tensorState_.editTarget(target);
}

SubdestrucktProcessor::TensorEdit SubdestrucktProcessor::beginTensorEdit() const {
  TensorEdit edit;
  std::lock_guard<std::mutex> lock(controlMutex_);
  if (publishingTensor_ || applyingHistory_ || restoringFromHost_) return edit;
  edit.owner_ = this;
  edit.revision_ = engine_.tensorRevision();
  edit.before_.tensor = tensorState_;
  for (int i = kNumSoundParams; i < kTensorEnd; ++i)
    edit.before_.params[static_cast<ParamId>(i)] = bridge_.base(i);
  edit.playing_ = edit.before_.params.flag(ParamId::TensorEnabled)
                      ? tensorPlaying() : edit.before_.params.choice(ParamId::TensorPattern);
  edit.target_ = tensorState_.editTarget(edit.playing_);
  edit.clipboard_ = tensorClipboard_;
  return edit;
}

bool SubdestrucktProcessor::selectTensorMemory(int index) {
  const auto edit = beginTensorEdit();
  auto next = edit.before_;
  return next.tensor.selectEditMemory(index) && applyTensorChange(edit.before_, next, "TENSOR EDIT", &edit);
}

bool SubdestrucktProcessor::setTensorFollow(bool follow) {
  const auto edit = beginTensorEdit();
  auto next = edit.before_;
  return next.tensor.setEditFollow(follow, edit.playing_) &&
         applyTensorChange(edit.before_, next, "TENSOR EDIT FOLLOWS PLAY", &edit);
}

bool SubdestrucktProcessor::setTensorParameter(ParamId id, float value) {
  return setTensorParameter(beginTensorEdit(), id, value);
}

bool SubdestrucktProcessor::setTensorParameter(const TensorEdit& edit, ParamId id, float value) {
  if (!isTensorParam(id) || id == ParamId::TensorMasterSeedHi || id == ParamId::TensorMasterSeedLo) return false;
  auto next = edit.before_;
  next.params[id] = value;
  return applyTensorChange(edit.before_, next, paramSpec(id).name, &edit);
}

bool SubdestrucktProcessor::setTensorSeed(std::uint32_t seed) {
  return setTensorSeed(beginTensorEdit(), seed);
}

bool SubdestrucktProcessor::setTensorSeed(const TensorEdit& edit, std::uint32_t seed) {
  auto next = edit.before_;
  next.params[ParamId::TensorMasterSeedHi] = static_cast<float>(seed >> 16);
  next.params[ParamId::TensorMasterSeedLo] = static_cast<float>(seed & 0xffffu);
  return applyTensorChange(edit.before_, next, "TENSOR Seed", &edit);
}

TensorCompositionOptions SubdestrucktProcessor::tensorComposition() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return tensorCompositionOptions(tensorState_);
}

bool SubdestrucktProcessor::setTensorComposition(const TensorCompositionOptions& options) {
  return setTensorComposition(beginTensorEdit(), options);
}

bool SubdestrucktProcessor::setTensorComposition(const TensorEdit& edit, const TensorCompositionOptions& options) {
  auto next = edit.before_;
  return editTensorComposition(next.tensor, options).changed() &&
         applyTensorChange(edit.before_, next, "TENSOR Composition", &edit);
}

TensorResult SubdestrucktProcessor::finishTensorEdit(const TensorEdit& edit, const PluginState& after,
                                                    TensorResult result, const char* cause) {
  if (edit.owner_ != this || !validTensorMemory(edit.target_)) return {};
  if (result.changed() && !applyTensorChange(edit.before_, after, cause, &edit)) return {};
  return result;
}

TensorResult SubdestrucktProcessor::editTensor(const TensorEdit& edit, const tensor::Pattern& pattern) {
  auto next = edit.before_;
  const auto result = editTensorMemory(next.tensor, edit.target_, pattern);
  return finishTensorEdit(edit, next, result, "TENSOR Edit");
}

TensorResult SubdestrucktProcessor::composeTensor(const TensorEdit& edit, TensorAction action) {
  auto next = edit.before_;
  const auto result = sbd::composeTensor(next.tensor, edit.target_, tensorSeed(edit.before_.params), action);
  return finishTensorEdit(edit, next, result, action == TensorAction::Random ? "TENSOR RANDOM" : "TENSOR ALTER");
}

TensorResult SubdestrucktProcessor::copyTensor() {
  std::lock_guard<std::mutex> lock(controlMutex_);
  if (publishingTensor_ || applyingHistory_ || restoringFromHost_) return {};
  const int target = tensorEnabled() ? tensorPlaying() : static_cast<int>(bridge_.base(idx(ParamId::TensorPattern)));
  return copyTensorMemory(tensorState_, tensorState_.editTarget(target), tensorClipboard_);
}

TensorResult SubdestrucktProcessor::copyTensor(const TensorEdit& edit) {
  std::lock_guard<std::mutex> lock(controlMutex_);
  if (publishingTensor_ || applyingHistory_ || restoringFromHost_ || edit.owner_ != this ||
      edit.revision_ != engine_.tensorRevision() || !validTensorMemory(edit.target_)) return {};
  return copyTensorMemory(edit.before_.tensor, edit.target_, tensorClipboard_);
}

TensorResult SubdestrucktProcessor::pasteTensor(const TensorEdit& edit) {
  auto next = edit.before_;
  const auto result = pasteTensorMemory(next.tensor, edit.target_, edit.clipboard_);
  return finishTensorEdit(edit, next, result, "TENSOR Paste");
}

void SubdestrucktProcessor::finishTensorChange(std::unique_ptr<TensorImage> image, const ParamValues* before,
                                             const ParamValues& after) {
  // Aucune notification JUCE sous le verrou. La révision reste impaire
  // tant que le dernier paramètre et l'image ne sont pas tous deux disponibles.
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto id = static_cast<ParamId>(i);
    if (!before || (*before)[id] != after[id]) bridge_.setExact(i, after[id]);
  }
  std::lock_guard<std::mutex> lock(controlMutex_);
  engine_.finishTensorUpdate(std::move(image));
  publishingTensor_ = nullptr;
}

static bool sameTensorProjection(const PluginState& a, const PluginState& b) {
  return a.tensor == b.tensor && std::equal(a.params.v.begin() + kNumSoundParams, a.params.v.begin() + kTensorEnd,
                                            b.params.v.begin() + kNumSoundParams);
}

bool SubdestrucktProcessor::applyTensorChange(const PluginState& before, const PluginState& after,
                                            const std::string& cause, const TensorEdit* edit) {
  if (sameTensorProjection(before, after)) return false;
  auto image = std::make_unique<TensorImage>();
  auto publication = after.params;
  std::string error;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    if (publishingTensor_ || before.tensor != tensorState_) return false;
    // Un changement de PLAY est licite. Une autre transaction, un Undo ou
    // un rappel du projet, même identique, périme en revanche le point de départ.
    if (edit && (edit->owner_ != this || !validTensorMemory(edit->target_) || edit->revision_ != engine_.tensorRevision() ||
                 applyingHistory_ || restoringFromHost_)) return false;
    // La graine est une seule cible, y compris quand le geste ne modifie
    // qu'un mot. Une écriture hôte sur l'autre mot périme aussi la capture.
    const bool seedEdit = edit && tensorSeed(before.params) != tensorSeed(after.params);
    for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
      const auto id = static_cast<ParamId>(i);
      const auto value = after.params[id];
      const bool seedWord = id == ParamId::TensorMasterSeedHi || id == ParamId::TensorMasterSeedLo;
      if (!std::isfinite(value) || sanitize(id, value) != value) return false;
      if (before.params[id] != value || (seedEdit && seedWord)) {
        if (bridge_.base(i) != before.params[id]) return false;
      } else if (edit) {
        // Le rappel synchrone qui relit snapshotState voit aussi l'automation
        // étrangère survenue pendant le geste. Aucune réécriture de cette base.
        publication[id] = bridge_.base(i);
      }
    }
    if (!prepareTensorImage(after.tensor, engine_.tensorRevision() + 2, *image, error)) return false;
    image->project = tensorProject_;
    engine_.beginTensorUpdate();
    publishingTensor_ = &publication;
    tensorState_ = after.tensor;
    if (!applyingHistory_) undo_.push(before, after, cause, HistoryDomain::Tensor);
  }
  finishTensorChange(std::move(image), &before.params, after.params);
  notifyState();
  return true;
}

ScenePaths SubdestrucktProcessor::scenePaths(std::uint64_t& revision) const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  revision = pathRevision_;
  return paths_;
}

void SubdestrucktProcessor::publishPathsLocked(const ScenePaths& next) {
  auto& exchange = engine_.pathExchange();
  exchange.collectGarbage();
  exchange.publish(std::make_unique<SceneImage>(SceneImage{next, ++pathRevision_}));
}

// Les aperçus SPEED ne modifient ni snapshotState, ni l'historique.
// Renvoyer le départ en fin de geste annule l'aperçu sans notification.
bool SubdestrucktProcessor::editPaths(const ScenePaths& next, std::uint64_t expected, bool preview) {
  if (!next.valid()) return false;
  PluginState before;
  if (!preview && !applyingHistory_) before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    if (expected != pathRevision_ || publishingTensor_ || restoringFromHost_) return false;
    const bool changed = next != paths_;
    if (!changed && !pathPreview_) return true;
    publishPathsLocked(next);
    pathPreview_ = preview && changed;
    if (preview || !changed) return true;
    paths_ = next;
  }
  if (!applyingHistory_) {
    auto after = before;
    after.paths = next;
    undo_.push(before, after, "PATHS");
  }
  dirty_.store(true);
  notifyState();
  return true;
}

bool SubdestrucktProcessor::applyHistory(bool forward) {
  if (applyingHistory_) return false;
  const auto* entry = undo_.next(forward);
  if (!entry) return false;
  const auto domain = entry->domain;
  const auto& from = forward ? entry->before : entry->after;
  const auto& to = forward ? entry->after : entry->before;
  if (domain == HistoryDomain::Sound && from.paths != to.paths) {
    auto onlyPaths = from;
    onlyPaths.paths = to.paths;
    if (onlyPaths == to) {
      std::uint64_t revision;
      scenePaths(revision);
      applyingHistory_ = true;
      if (forward) undo_.redo(); else undo_.undo();
      const bool ok = editPaths(to.paths, revision);
      if (!ok) { if (forward) undo_.undo(); else undo_.redo(); }
      applyingHistory_ = false;
      return ok;
    }
  }
  const auto current = snapshotState();
  auto target = domain == HistoryDomain::Tensor ? current : to;
  if (domain == HistoryDomain::Tensor) target.tensor = to.tensor;
  // Ne pas rappeler une automation étrangère à l'édition.
  const int first = domain == HistoryDomain::Tensor ? kNumSoundParams : 0;
  const int end = domain == HistoryDomain::Tensor ? kTensorEnd : kNumParams;
  for (int i = first; i < end; ++i) {
    if (domain == HistoryDomain::Sound && !soundIndex(i)) continue;
    const auto id = static_cast<ParamId>(i);
    target.params[id] = from.params[id] == to.params[id] ? current.params[id] : to.params[id];
  }
  applyingHistory_ = true;
  if (forward) undo_.redo(); else undo_.undo();
  // L'hôte a pu rétablir la valeur entre-temps. Dans ce cas seul le curseur
  // avance ou recule d'une entrée, sans réécriture, publication ni notification.
  const bool ok = domain == HistoryDomain::Tensor
                      ? sameTensorProjection(current, target) || applyTensorChange(current, target, entry->cause)
                      : applyState(target, true);
  if (!ok) {
    if (forward) undo_.undo(); else undo_.redo();
  }
  applyingHistory_ = false;
  if (ok && domain == HistoryDomain::Sound) quietStateLoaded();
  return ok;
}

bool SubdestrucktProcessor::undo() { return applyHistory(false); }
bool SubdestrucktProcessor::redo() { return applyHistory(true); }

bool SubdestrucktProcessor::canUndo() const { return undo_.canUndo(); }
bool SubdestrucktProcessor::canRedo() const { return undo_.canRedo(); }
std::string SubdestrucktProcessor::undoLabel() const { return undo_.undoCause(); }
std::string SubdestrucktProcessor::redoLabel() const { return undo_.redoCause(); }

bool SubdestrucktProcessor::randomize(const RandomOptions& o) {
  OpResult result;
  const bool ok = transact([&](PluginState& s) { result = randomizeState(s, o); return result.ok; }, "Randomize");
  if (ok) {
    randomSkippedInactive_.store(result.skippedInactive, std::memory_order_relaxed);
    randomResetInactive_.store(result.resetInactive, std::memory_order_relaxed);
  }
  return ok;
}

bool SubdestrucktProcessor::mutate(const RandomOptions& o) {
  OpResult result;
  const bool ok = transact([&](PluginState& s) { result = mutateState(s, o); return result.ok; }, "Mutate");
  if (ok) {
    randomSkippedInactive_.store(result.skippedInactive, std::memory_order_relaxed);
    randomResetInactive_.store(-1, std::memory_order_relaxed);
  }
  return ok;
}

void SubdestrucktProcessor::evolveStart(const RandomOptions& o, EvolveMode m, float rateHz) {
  evolver_.start(snapshotState(), o, m, rateHz);
  evolveActive_.store(true, std::memory_order_release);
}

void SubdestrucktProcessor::evolveStop() {
  evolver_.stop();
  evolveActive_.store(false, std::memory_order_release);
  for (auto& f : evolvedOn_) f.store(false);
}

void SubdestrucktProcessor::evolveReset() {
  evolver_.reset();
  for (auto& f : evolvedOn_) f.store(false);
}

bool SubdestrucktProcessor::evolveCommit() {
  const Evolver ev = evolver_;
  const bool ok = transact([&](PluginState& s) { return ev.commit(s); }, "Evolve Commit");
  if (ok) evolveReset();
  return ok;
}

bool SubdestrucktProcessor::evolveRunning() const { return evolver_.running(); }

std::vector<PresetInfo> SubdestrucktProcessor::presets() const { return library_.list(); }

void SubdestrucktProcessor::loadDefaultPreset() {
  auto initial = defaultState();
  initial.params[ParamId::OutLimiter] = 1.0f;
  applyState(initial, true);
}

bool SubdestrucktProcessor::loadPreset(const PresetInfo& info) {
  PluginState s;
  std::string err;
  if (!library_.load(info, s, err)) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Preset refuse : " + err;
    return false;
  }
  // Factory Init is a creation action. A user file with that name is a restore.
  if (info.factory && presetIdentity(info) == "factory:Init (0.1.0-b5)")
    s.params[ParamId::OutLimiter] = 1.0f;
  if (!applyPresetState(std::move(s), info.name)) return false;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    presetIdentity_ = presetIdentity(info);
  }
  if (!library_.markUsed(info, err)) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ += " ; historique non enregistre : " + err;
  }
  return true;
}

bool SubdestrucktProcessor::dirty() const {
  if (dirty_.load()) return true;
  if (!paramTouched_.load(std::memory_order_relaxed)) return false;
  const auto& ps = getParameters();
  if (presetParams_.size() != kNumParams) return true;  // aucun preset de référence : ancien comportement
  for (int i = 0; i < kNumParams; ++i)
    if (soundIndex(i) && std::abs(ps[i]->getValue() - presetParams_[static_cast<size_t>(i)]) > 1.0e-6f) return true;
  return false;
}

void SubdestrucktProcessor::rememberPresetParams() {
  const auto& ps = getParameters();
  presetParams_.resize(kNumParams);
  for (int i = 0; i < kNumParams; ++i) if (soundIndex(i)) presetParams_[static_cast<size_t>(i)] = ps[i]->getValue();
  paramTouched_.store(false);
}

bool SubdestrucktProcessor::applyPresetState(PluginState s, const std::string& name) {
  if (s.tensorSection) return false;
  // un preset externe ne peut jamais armer un comportement autonome (filtres auto-oscillants, gels D2/S2/N2)
  const bool hadArms = anyArmed(s);
  disarmAutonomous(s);
  if (!s.captures.empty()) engine_.setAutonomyAuthorized(false);  // captures du preset retenues (AUT-04)
  const PluginState before = snapshotState();
  if (!applyState(s, true)) return false;
  record(before, "preset : " + name);
  if (hadArms) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ += " ; armements du preset ignores (a rearmer manuellement)";
  }
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    presetName_ = name;
  }
  dirty_.store(false);
  rememberPresetParams();  // Q-1
  notifyState();
  return true;
}

bool SubdestrucktProcessor::savePreset(const std::string& name, const std::vector<std::string>& tags) {
  std::string err;
  if (!library_.save(name, snapshotState(), tags, err)) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Sauvegarde refusee : " + err;
    return false;
  }
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    presetName_ = PresetLibrary::sanitizeName(name);
    PresetInfo saved;
    saved.path = (std::filesystem::path(library_.directory()) / (presetName_ + ".sdpreset")).string();
    presetIdentity_ = presetIdentity(saved);
    lastMessage_ = "Preset sauvegarde : " + presetName_;
  }
  dirty_.store(false);
  rememberPresetParams();  // Q-1
  notifyState();
  return true;
}

bool SubdestrucktProcessor::setPresetFavorite(const PresetInfo& info, bool fav) {
  std::string err;
  const bool ok = library_.setFavorite(info, fav, err);
  if (!ok) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Favori non enregistre : " + err;
  }
  return ok;
}

bool SubdestrucktProcessor::importPreset(const std::string& sourcePath, PresetInfo* imported) {
  PresetInfo result;
  std::string err;
  const bool ok = library_.importPreset(sourcePath, result, err);
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = ok ? "Preset importe : " + result.name : "Import refuse : " + err;
  }
  if (ok && imported) *imported = std::move(result);
  return ok;
}

std::string SubdestrucktProcessor::currentPresetIdentity() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return presetIdentity_;
}

std::string SubdestrucktProcessor::presetName() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return presetName_;
}

// ---------------------------------------------------------------- topologie, matrice, banque, courbes
RouteTable::Result SubdestrucktProcessor::applyTopology(const std::vector<RouteTable::Op>& ops) {
  RouteTable::Result res;
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    res = routes_.apply(ops);
    if (res.ok) {
      publishTopologyLocked();
      lastMessage_ = "Transaction appliquee";
    } else {
      lastMessage_ = "Transaction refusee : " + res.error;
    }
  }
  if (res.ok) {
    record(before, "topologie");
    notifyState();
  }
  return res;
}

RouteTable::Result SubdestrucktProcessor::applyFmTopology(int index) {
  std::vector<RouteTable::Op> ops;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    ops = fmTopologyOps(routes_, index);
  }
  return applyTopology(ops);
}

void SubdestrucktProcessor::publishTopologyLocked() {
  engine_.exchange().collectGarbage();  // côté consommateur de la file de retrait : toujours sous controlMutex_
  auto c = std::make_unique<CompiledTopology>(routes_.compile());
  c->serial = ++serial_;
  engine_.exchange().publish(std::move(c));
}

void SubdestrucktProcessor::publishModLocked() {
  engine_.modExchange().collectGarbage();
  auto c = compileModMatrix(mod_);
  c->serial = ++modSerial_;
  engine_.modExchange().publish(std::move(c));
}

void SubdestrucktProcessor::publishBankLocked() {
  engine_.bankExchange().collectGarbage();
  auto b = resolveBank(bank_);
  if (!b) b = FactoryBanks::get("factory:saw");
  engine_.bankExchange().publish(std::make_unique<BankRef>(BankRef{b}));
}

void SubdestrucktProcessor::publishCurvesLocked() {
  engine_.curveExchange().collectGarbage();
  engine_.curveExchange().publish(std::make_unique<std::array<CurvePoints, 4>>(lfoCurves_));
}

ModTxResult SubdestrucktProcessor::modAdd(const ModRoute& r) {
  ModTxResult res;
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    res = sbd::modAdd(mod_, r);
    if (res.ok) publishModLocked();
    lastMessage_ = res.ok ? "Modulation ajoutee" : "Modulation refusee : " + res.error;
  }
  if (res.ok) {
    record(before, "matrice : ajout");
    notifyState();
  }
  return res;
}

ModTxResult SubdestrucktProcessor::modUpdate(const ModRoute& r) {
  ModTxResult res;
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    res = sbd::modUpdate(mod_, r);
    if (res.ok) publishModLocked();
    lastMessage_ = res.ok ? "Modulation modifiee" : "Modulation refusee : " + res.error;
  }
  if (res.ok) {
    record(before, "matrice : modification");
    notifyState();
  }
  return res;
}

void SubdestrucktProcessor::modGestureBegin() {
  if (!modGestureBefore_) modGestureBefore_ = std::make_unique<PluginState>(snapshotState());
}

ModTxResult SubdestrucktProcessor::modUpdateLive(const ModRoute& r) {
  ModTxResult res;
  std::lock_guard<std::mutex> lock(controlMutex_);
  res = sbd::modUpdate(mod_, r);
  if (res.ok) publishModLocked();
  return res;
}

void SubdestrucktProcessor::modGestureEnd() {
  if (!modGestureBefore_) return;
  const auto before = std::move(modGestureBefore_);
  if (before->mod == currentMod()) return;  // rien n'a changé pendant le geste : aucune transaction
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Modulation modifiee";
  }
  record(*before, "matrice : modification");
  notifyState();
}

ModTxResult SubdestrucktProcessor::modRemove(std::uint32_t id) {
  ModTxResult res;
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    res = sbd::modRemove(mod_, id);
    if (res.ok) publishModLocked();
    lastMessage_ = res.ok ? "Modulation retiree" : "Modulation refusee : " + res.error;
  }
  if (res.ok) {
    record(before, "matrice : retrait");
    notifyState();
  }
  return res;
}

bool SubdestrucktProcessor::setBank(const std::string& id) {
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    if (!resolveBank(id)) {
      lastMessage_ = "Banque inconnue : " + id;
      return false;
    }
    bank_ = id;
    publishBankLocked();
    lastMessage_ = "Banque : " + resolveBank(id)->name();
  }
  record(before, "banque");
  notifyState();
  return true;
}

bool SubdestrucktProcessor::importBankWav(const std::string& path, int cycleLength) {
  std::vector<float> mono;
  double sr = 0.0;
  std::string err;
  std::shared_ptr<const WtBank> bank;
  if (readWavMono(path, mono, sr, err)) bank = bankFromCycles(mono, cycleLength, juce::File(path).getFileNameWithoutExtension().toStdString().substr(0, 64), err);
  if (!bank) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Import refuse : " + err;
    return false;
  }
  UserBanks::add(bank);
  return setBank(bank->id());
}

static std::string bankLibraryDir() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno").getChildFile("SUBDESTRUCKT").getChildFile("Wavetables").getFullPathName().toStdString();
}

bool SubdestrucktProcessor::adoptBank(std::shared_ptr<const WtBank> bank, const std::string& err, const char* what) {
  if (!bank) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = std::string(what) + " refuse : " + err;
    return false;
  }
  UserBanks::add(bank);  // préparée hors RT (mip-maps, spectres) avant publication
  return setBank(bank->id());
}

bool SubdestrucktProcessor::generateBank(WtProcedure p, int nx, int ny, std::uint64_t seed, double amount) {
  nx = std::clamp(nx, 1, WtBank::kMaxX);
  ny = std::clamp(ny, 1, WtBank::kMaxY);
  const auto raw = generateProcedural(p, nx, ny, seed, amount);
  std::string err;
  auto b = WtBank::build(userBankId(nx, ny, raw), std::string(procedureName(p)) + " " + std::to_string(seed), nx, ny, raw, WtBank::Options{}, err);
  return adoptBank(b, err, "Generation");
}

bool SubdestrucktProcessor::editCurrentWave(int wave, const std::vector<float>& samples) {
  auto cur = resolveBank(currentBank());
  std::string err = "banque absente";
  std::vector<float> raw;
  std::shared_ptr<const WtBank> b;
  if (cur && replaceWave(cur->raw(), cur->nx(), cur->ny(), wave, samples, raw, err))
    b = WtBank::build(userBankId(cur->nx(), cur->ny(), raw), (cur->name() + " *").substr(0, 64), cur->nx(), cur->ny(), raw, WtBank::Options{}, err);
  return adoptBank(b, err, "Edition de forme");
}

bool SubdestrucktProcessor::saveBankToLibrary(const std::string& name) {
  auto cur = resolveBank(currentBank());
  std::string err = "banque absente";
  bool ok = false;
  std::string path;
  if (cur) {
    const std::string clean = PresetLibrary::sanitizeName(name.empty() ? cur->name() : name);
    juce::File(bankLibraryDir()).createDirectory();
    path = juce::File(bankLibraryDir()).getChildFile(juce::String(clean) + ".sdwt").getFullPathName().toStdString();
    std::string e2;
    auto renamed = WtBank::build(cur->id(), clean, cur->nx(), cur->ny(), cur->raw(), WtBank::Options{}, e2);
    ok = renamed && saveBankFile(path, *renamed, err);
  }
  std::lock_guard<std::mutex> lock(controlMutex_);
  lastMessage_ = ok ? "Banque enregistree : " + path : "Enregistrement refuse : " + err;
  return ok;
}

std::vector<BankFileInfo> SubdestrucktProcessor::bankLibrary() const { return listBankFiles(bankLibraryDir()); }

bool SubdestrucktProcessor::loadBankFromLibrary(const std::string& path) {
  std::string err;
  auto b = loadBankFile(path, err);
  return adoptBank(b, err, "Chargement de banque");
}

bool SubdestrucktProcessor::exportBankWav(const std::string& path) {
  auto b = resolveBank(currentBank());
  std::string err;
  const bool ok = b && writeWavFloat(path, b->raw(), 48000.0, err);
  std::lock_guard<std::mutex> lock(controlMutex_);
  lastMessage_ = ok ? "Banque exportee : " + path : "Export refuse : " + err;
  return ok;
}

void SubdestrucktProcessor::setMacroName(int index, const std::string& name) {
  if (index < 0 || index > 3) return;
  const PluginState before = snapshotState();
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    macroNames_[static_cast<size_t>(index)] = name.substr(0, 64);
  }
  record(before, "nom de macro");
  notifyState();
}

void SubdestrucktProcessor::setLfoCurve(int index, const CurvePoints& c) {
  if (index < 0 || index > 3) return;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    PluginState probe;
    probe.lfoCurves[static_cast<size_t>(index)] = c;
    std::string err;
    if (!validateState(probe, err)) {
      lastMessage_ = "Courbe refusee : " + err;
      return;
    }
    lfoCurves_[static_cast<size_t>(index)] = c;
    publishCurvesLocked();
  }
  notifyState();
}

void SubdestrucktProcessor::setQuality(Quality q) {
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    if (q == instance_.quality) return;
    instance_.quality = q;
    reprepareLocked();
    lastMessage_ = std::string("Quality : ") + qualityName(q);
  }
  notifyState();
}

void SubdestrucktProcessor::setDrone(bool on) {
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    instance_.drone = on;
    engine_.setDrone(on);
  }
  notifyState();
}

void SubdestrucktProcessor::setDroneRestore(bool allowed) {
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    instance_.droneRestore = allowed;
  }
  notifyState();
}

std::vector<Route> SubdestrucktProcessor::currentRoutes() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return routes_.routes();
}
std::uint32_t SubdestrucktProcessor::currentNextRouteId() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return routes_.nextRouteId();
}
ModMatrixState SubdestrucktProcessor::currentMod() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return mod_;
}
std::string SubdestrucktProcessor::currentBank() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return bank_;
}
std::array<std::string, 4> SubdestrucktProcessor::macroNames() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return macroNames_;
}
std::array<CurvePoints, 4> SubdestrucktProcessor::lfoCurves() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return lfoCurves_;
}
Quality SubdestrucktProcessor::quality() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return instance_.quality;
}
bool SubdestrucktProcessor::drone() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return instance_.drone;
}
std::uint32_t SubdestrucktProcessor::collectCaptures(std::uint32_t mask) {
  std::uint32_t got = 0;
  for (int k = 0; k < 6; ++k) {
    if (!(mask & (1u << k))) continue;
    CaptureAsset c;
    if (!engine_.fetchCapture(k, c)) continue;
    std::lock_guard<std::mutex> lock(controlMutex_);
    captures_.erase(std::remove_if(captures_.begin(), captures_.end(), [k](const CaptureAsset& a) { return a.slot == k; }), captures_.end());
    captures_.push_back(std::move(c));
    std::sort(captures_.begin(), captures_.end(), [](const CaptureAsset& a, const CaptureAsset& b) { return a.slot < b.slot; });
    publishCapturesLocked(false);  // contenu déjà présent dans les tampons : retenu, non réappliqué
    got |= 1u << k;
  }
  return got;
}

void SubdestrucktProcessor::requestCapture(int slot) {
  // instance suspendue, ou rendu sous autorisation temporaire (ARCH-UI-04-R1) : ne jamais remplacer une capture
  // persistée par un tampon inactif ou par le contenu d'un rendu
  if (!engine_.autonomyNormallyAuthorized()) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Capture refusee : etats autonomes suspendus (Autoriser d'abord)";
    return;
  }
  engine_.requestCapture(slot);
}

void SubdestrucktProcessor::authorizeAutonomy() {
  // autorisation explicite (Autoriser, clic d'armement ou de Drone dans l'éditeur) : commande atomique lue par le
  // thread audio à la frontière de bloc suivante (captures déjà retenues par le moteur : aucune allocation ici)
  engine_.setAutonomyAuthorized(true);
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = "Etats autonomes autorises";
  }
  notifyState();
}

void SubdestrucktProcessor::publishCapturesLocked(bool apply) {
  engine_.captureExchange().collectGarbage();
  auto set = std::make_unique<CaptureSet>();
  set->items = captures_;
  set->apply = apply;
  engine_.captureExchange().publish(std::move(set));
}

bool SubdestrucktProcessor::autonomySuspended() const {
  if (engine_.autonomyAuthorized()) return false;
  PluginState cfg;
  cfg.params = bridge_.values();
  if (anyArmed(cfg)) return true;
  std::lock_guard<std::mutex> lock(controlMutex_);
  return instance_.drone || !captures_.empty();
}

void SubdestrucktProcessor::clearCapture(int slot) {
  std::lock_guard<std::mutex> lock(controlMutex_);
  captures_.erase(std::remove_if(captures_.begin(), captures_.end(), [slot](const CaptureAsset& a) { return a.slot == slot; }), captures_.end());
  publishCapturesLocked(false);
}

std::vector<CaptureAsset> SubdestrucktProcessor::captures() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return captures_;
}

bool SubdestrucktProcessor::droneRestore() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return instance_.droneRestore;
}
std::string SubdestrucktProcessor::lastMessage() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return lastMessage_;
}
MidiLearnMap SubdestrucktProcessor::midiLearn() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return learn_;
}
void SubdestrucktProcessor::clearMidiLearn(int cc) {
  if (cc < 0 || cc > 127) return;
  std::lock_guard<std::mutex> lock(controlMutex_);
  updateLearnLocked([cc](MidiLearnMap& m) { m.ccToParam[static_cast<size_t>(cc)] = -1; });
  lastMessage_ = "MIDI Learn : CC" + std::to_string(cc) + " supprimee";
}

bool SubdestrucktProcessor::setMidiLearnTarget(int paramIndex) {
  if (paramIndex < 0) {
    learnTarget_.store(-1);
    return true;
  }
  if (!MidiLearnMap::learnableParam(paramIndex)) {
    std::lock_guard<std::mutex> lock(controlMutex_);
    lastMessage_ = std::string("MIDI Learn refuse : ") + paramSpec(paramIndex).stableId +
                   " n'est pas apprenable (non automatisable ou armement autonome : action explicite)";
    return false;
  }
  learnTarget_.store(paramIndex);
  return true;
}

void SubdestrucktProcessor::adoptLearnLocked(const MidiLearnMap& m) {
  learn_ = m;
  for (int cc = 0; cc < 128; ++cc) learnRt_[static_cast<size_t>(cc)].store(learn_.ccToParam[static_cast<size_t>(cc)], std::memory_order_relaxed);
}

void SubdestrucktProcessor::updateLearnLocked(const std::function<void(MidiLearnMap&)>& change) {
  // multi-instance : relecture du profil (modifications des autres instances) avant écriture, aucune perte
  MidiLearnMap disk;
  if (!disk.load(MidiLearnMap::path())) disk = learn_;
  change(disk);
  disk.save(MidiLearnMap::path());
  adoptLearnLocked(disk);
}

void SubdestrucktProcessor::setStateListener(std::function<void()> f) {
  std::lock_guard<std::mutex> lock(controlMutex_);
  stateListener_ = std::move(f);
}

void SubdestrucktProcessor::notifyState() {
  markHostDirty();
  std::function<void()> f;
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    f = stateListener_;
  }
  if (f) f();
}

void SubdestrucktProcessor::updateLatency() {
  // latence exigée par la configuration structurelle courante (décimation + chaînes) ; l'hôte est notifié
  const auto& st = engine_.setup();
  if (!st.supported) return;
  const int required = st.decimatorLatency + Engine::chainLatencyFor(bridge_.values(), st.engineRate, st.oversampling, st.quality);
  if (required != getLatencySamples()) setLatencySamples(required);
}

void SubdestrucktProcessor::timerCallback() { serviceMessageThread(); }

std::string SubdestrucktProcessor::taFlagPath() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno").getChildFile("SUBDESTRUCKT").getChildFile("ta_diagnostics.on").getFullPathName().toStdString();
}
std::string SubdestrucktProcessor::taLogPath() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno").getChildFile("SUBDESTRUCKT").getChildFile("ta_log.txt").getFullPathName().toStdString();
}

std::vector<std::string> SubdestrucktProcessor::taRecentEvents() const {
  std::lock_guard<std::mutex> lock(controlMutex_);
  return taRecent_;
}

void SubdestrucktProcessor::drainTaLogLocked() {
  // journal TRANSPORT AUTHORIZATION : consommé hors RT ; fichier seulement si le drapeau d'activation existe
  if (taFlagPoll_-- <= 0) {
    taFlagPoll_ = 30;
    taFileOn_ = juce::File(taFlagPath()).existsAsFile();
  }
  TaEvent e;
  std::ofstream out;
  while (engine_.taLog().pop(e)) {
    char line[200];
    std::snprintf(line, sizeof line, "%p t=%llu %s source=%s generation=%u fs=%.0f", static_cast<void*>(this),
                  static_cast<unsigned long long>(e.sample), taEventName(e.type), authSourceName(e.source), e.generation, sampleRate_);
    taRecent_.emplace_back(line);
    if (taRecent_.size() > 64) taRecent_.erase(taRecent_.begin());
    if (taFileOn_) {
      if (!out.is_open()) out.open(taLogPath(), std::ios::app);
      if (out) out << juce::Time::getCurrentTime().toISO8601(true).toStdString() << " " << line << '\n';
    }
  }
}

void SubdestrucktProcessor::serviceMessageThread() {
  {
    std::lock_guard<std::mutex> lock(controlMutex_);
    engine_.collectTensorGarbage();
    engine_.pathExchange().collectGarbage();
    engine_.exchange().collectGarbage();
    engine_.modExchange().collectGarbage();
    engine_.bankExchange().collectGarbage();
    engine_.curveExchange().collectGarbage();
    engine_.captureExchange().collectGarbage();
    drainTaLogLocked();
    // Panic (P0-C06) : le Drone désarmé par le moteur l'est aussi dans la configuration d'instance
    const std::uint32_t pn = engine_.telemetry().panics.load(std::memory_order_relaxed);
    if (pn != lastPanics_) {
      lastPanics_ = pn;
      instance_.drone = false;
    }
    const int cap = learnCaptured_.exchange(-1, std::memory_order_acq_rel);
    if (cap >= 0) {
      const int target = learnRt_[static_cast<size_t>(cap)].load();
      // une CC -> un paramètre (remplacement) ; un paramètre -> une CC (l'ancienne CC du paramètre est retirée)
      updateLearnLocked([cap, target](MidiLearnMap& m) {
        for (auto& v : m.ccToParam)
          if (v == target) v = -1;
        m.ccToParam[static_cast<size_t>(cap)] = static_cast<std::int16_t>(target);
      });
      lastMessage_ = "MIDI Learn : CC" + std::to_string(cap) + " -> " + paramSpec(target).stableId;
      if (cap == 1 || cap == 2 || cap == 11) lastMessage_ += " (cette CC reste aussi une source de modulation)";
    } else if (++learnPoll_ >= 30) {  // ~1 s : relecture du profil si une autre instance l'a modifié
      learnPoll_ = 0;
      MidiLearnMap disk;
      if (disk.load(MidiLearnMap::path()) && !(disk == learn_)) adoptLearnLocked(disk);
    }
  }
  // contrôleurs appris : la valeur hôte est mise à jour depuis le thread message (automation cohérente)
  std::uint32_t r = ccRead_.load(std::memory_order_relaxed);
  const std::uint32_t w = ccWrite_.load(std::memory_order_acquire);
  while (r != w) {
    const CcEvent ev = ccFifo_[r % ccFifo_.size()];
    if (soundIndex(ev.param)) {
      auto* p = bridge_.param(ev.param);
      const auto& sp = paramSpec(ev.param);
      p->setValueNotifyingHost(p->convertTo0to1(sp.minValue + ev.value * (sp.maxValue - sp.minValue)));
    }
    ++r;
  }
  ccRead_.store(r, std::memory_order_release);
  const double now = juce::Time::getMillisecondCounterHiRes() * 1e-3;
  const double dt = lastTimer_ > 0.0 ? std::min(0.2, now - lastTimer_) : 1.0 / 30.0;
  lastTimer_ = now;
  if (evolver_.running()) {
    evolver_.step(dt);
    for (int i = 0; i < kNumSoundParams; ++i) {
      const auto id = static_cast<ParamId>(i);
      const float base = bridge_.base(i), v = evolver_.apply(id, base);
      evolved_[static_cast<size_t>(i)].store(v, std::memory_order_relaxed);
      evolvedOn_[static_cast<size_t>(i)].store(v != base, std::memory_order_relaxed);
    }
  }
  updateLatency();
}

}  // namespace sbd

// Point d'entrée exigé par le client de plugin JUCE.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new sbd::SubdestrucktProcessor(); }
