#include "TensorBridge.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "Engine.h"

namespace sbd {
namespace {
// Garder de la précision pour les fractions de pas, même à la division la plus brève.
bool usablePosition(double ppq) noexcept { return std::isfinite(ppq) && std::abs(ppq) < 0x1p32; }

// Une date exacte peut être juste sous la frontière après conversion du repère
// hôte et addition de la durée. Corriger l'arrondi sans avancer d'un échantillon.
double snap(double now, double boundary) noexcept {
  const double ulp = std::numeric_limits<double>::epsilon() * std::max(1.0, std::abs(boundary));
  return std::abs(now - boundary) <= 4 * ulp ? boundary : now;
}

bool usableTempo(double bpm, double rate) noexcept {
  if (!std::isfinite(bpm) || bpm <= 0.0) return false;
  const double tick = bpm / (60.0 * rate) * tensor::quarter * tensor::batchFrames;
  // Le plus long Gate avec Swing doit tenir dans les compteurs int natifs.
  // Borner aussi le nombre de pas de la division la plus rapide dans un lot.
  return tick > 4 * tensor::quarter / std::numeric_limits<int>::max() &&
         tick <= 8 * tensor::divisionTicks[tensor::divisionCount - 1];
}
}  // namespace

void TensorBridge::Context::beginEpoch() noexcept {
  ++frame.epoch;
  dirty = {};
  for (auto& track : frame.tracks) {
    track.valid = false;
    track.step = track.memory = -1;
    track.turn = 1;
  }
}

void TensorBridge::Context::prepare(const tensor::Sequencer& model) noexcept {
  frame.valid = false;
  beginEpoch();
  seq = model;
  clock = {};
  last = {};
  output = {};
  left = 0;
  bipolar = awaitVisit = 0;
  enabled = false;
  batches = 0;
  authorized = false;
  blocked = false;
  install = notes = false;
  runPending = resyncPending = resyncBar = false;
  generation = 0;
}

bool TensorBridge::installStaged() noexcept {
  if (!waiting_) return false;
  const bool restore = staged_.project != image_.project;
  if (restore) prepare(rate_);
  setImage(staged_);
  waiting_ = false;
  return restore;
}

void TensorBridge::setImage(const TensorImage& image) noexcept {
  image_ = image;
  haveImage_ = true;
  live_.install = render_.install = true;
}

void TensorBridge::prepare(double rate) noexcept {
  rate_ = rate;
  initial.setSampleRate(rate);
  live_.prepare(initial);
  render_.prepare(initial);
  live_.install = render_.install = haveImage_;
  offline_ = interrupted_ = toggleRun = reset = resync_ = false;
  emitted_ = -1;
}

double TensorBridge::Clock::rawPosition(double rate) const noexcept {
  return ppq + static_cast<double>(elapsed) * tempo / (60.0 * rate);
}

double TensorBridge::Clock::position(double rate) const noexcept {
  const double now = rawPosition(rate);
  // Un départ au-delà du cycle reste extérieur. Le modulo ne s'applique qu'après
  // franchissement de la borne droite depuis ce repère.
  if (loop && ppq < end && snap(now, end) >= end) {
    const double length = end - start;
    const double remainder = std::fmod(snap(now, end) - end, length);
    return snap(remainder, length) == length ? start : start + remainder;
  }
  return now;
}

bool TensorBridge::Clock::update(const TransportInfo& host, double rate) noexcept {
  if (!host.valid) return false;  // continuer sur le dernier repère, sans inventer d'arête
  const bool rolling = playing && host.playing;
  const bool edge = playing != host.playing;
  const double expected = position(rate);
  const double raw = rawPosition(rate);
  const double halfSample = 0.5 * tempo / (60.0 * rate);
  const bool cycle = host.looping && host.hasLoop && usablePosition(host.loopStart) &&
                     usablePosition(host.loopEnd) && host.loopStart < host.loopEnd;
  const bool sameLoop = loop && cycle && start == host.loopStart && end == host.loopEnd;
  const bool wrap = sameLoop && ppq < end && raw >= end - halfSample;
  const bool sampleJump = rolling && haveSamples && host.hasSamples && host.samples != samples;
  const bool supplied = host.hasPpq && usablePosition(host.ppq);
  double next = supplied ? host.ppq : expected;
  // Certaines stations signalent la position linéaire du bloc qui traverse le cycle.
  if (wrap && supplied && next >= end && std::abs(next - raw) <= halfSample) next = expected;
  const bool atStart = wrap && std::abs(next - start) <= halfSample && std::abs(raw - end) <= halfSample;
  const bool moved = rolling && std::abs(next - expected) > halfSample && !atStart;
  if (sampleJump && !wrap && !supplied) {
    // Sans PPQ, intégrer seulement l'écart de position projet au dernier tempo fiable.
    const double delta = static_cast<double>(host.samples) - static_cast<double>(samples);
    const double projected = expected + delta * tempo / (60.0 * rate);
    if (usablePosition(projected)) next = projected;
  }
  if (host.hasSamples) {
    haveSamples = true;
    samples = host.samples;
  }
  known = true;
  playing = host.playing;
  const double bpm = host.hasBpm && usableTempo(host.bpm, rate) ? host.bpm : tempo;
  // En l'absence de PPQ, garder le même repère entier entre deux changements.
  if (supplied || sampleJump || edge || wrap || bpm != tempo || ((cycle || loop) && !sameLoop)) {
    ppq = next;
    elapsed = 0;
  }
  tempo = bpm;
  if (host.hasSignature && host.numerator > 0 && host.denominator > 0) {
    numerator = host.numerator;
    denominator = host.denominator;
  }
  if (host.hasBar && usablePosition(host.barStart) && host.barStart <= next && next - host.barStart < barLength())
    barOrigin = host.barStart;
  loop = cycle;
  start = cycle ? host.loopStart : 0.0;
  end = cycle ? host.loopEnd : 0.0;
  return edge || moved || (sampleJump && !wrap);
}

tensor::Transport TensorBridge::Clock::atBatch(double rate) const noexcept {
  const double current = position(rate);
  const double positionPpq = snap(current, std::round(current));
  const double length = barLength();
  const double nearestBar = barOrigin + std::round((positionPpq - barOrigin) / length) * length;
  const double now = snap(positionPpq, nearestBar);
  const double bar = now == nearestBar ? nearestBar : barOrigin + std::floor((now - barOrigin) / length) * length;
  tensor::Transport t;
  t.hostPattern = true;  // ancre fixe zéro, index fourni à la frontière du lot
  t.playing = playing;
  t.tempo = tempo;
  t.position = now * tensor::quarter;
  t.barStart = bar * tensor::quarter;
  t.numerator = numerator;
  t.denominator = denominator;
  t.loopEnabled = loop;
  t.loopStart = start * tensor::quarter;
  t.loopEnd = end * tensor::quarter;
  return t;
}

void TensorBridge::beginBlock(const TransportInfo& host, bool authorized, bool enabled) noexcept {
  const bool switched = offline_ != host.offline;
  offline_ = host.offline;
  if (switched && offline_) {
    render_.prepare(initial);
    render_.install = haveImage_;
  }
  auto& c = active();
  const bool moved = c.clock.update(host, rate_);
  // Le passage en export ne coupe pas le reliquat de lecture directe.
  if (moved) c.beginEpoch();
  interrupted_ = switched || moved || reset || c.authorized != authorized;
  if (interrupted_) emitted_ = -1;
  if (moved || reset) c.blocked = false;
  const bool falling = c.enabled && !enabled;
  c.enabled = enabled;
  if (!enabled) {
    if (falling) {
      // Un arrêt natif met fin au Gate, à la pause hôte et au RUN sans
      // avancer l'horloge ni appeler le chemin musical de renderBatch.
      auto stop = c.clock.atBatch(rate_);
      stop.playing = false;
      stop.requestStop = true;
      if (configured_) stop.patternIndex = settings_.pattern;
      c.seq.render(stop, false, false);
      release();
      c.bipolar = 0;
      c.awaitVisit = (1u << tensor::curveCount) - 1;
    }
    c.runPending = c.resyncPending = false;
    toggleRun = reset = resync_ = false;
    return;
  }
  if (!authorized) {
    if (c.authorized) release();
    toggleRun = reset = resync_ = false;
    return;
  }
  if (moved || reset || !c.authorized) c.left = 0;
  // Un événement reçu pendant le reliquat d'un lot appartient à ce contexte.
  // Un export intercalé avant le lot suivant ne doit pas le consommer.
  c.runPending = c.runPending != toggleRun;
  if (resync_) {
    c.resyncPending = true;
    c.resyncBar = resyncBar_;
  }
  toggleRun = resync_ = false;
  c.authorized = true;
}

void TensorBridge::renderBatch() noexcept {
  auto& c = active();
  if (!c.enabled) return;
  c.last = c.clock.atBatch(rate_);
  c.left = tensor::batchFrames;
  if (!c.authorized) return;
  const auto seed = c.seq.random().seed();
  const auto memory = c.seq.playPattern;
  if (configured_) {
    c.seq.setGeneration(settings_.seed, settings_.locked);
    c.seq.setPolicy(settings_.policy);
    c.seq.setMutation(settings_.mutation);
    for (int i = 0; i < tensor::curveCount; ++i) {
      c.seq.setCurveGeneration(i, settings_.curves[i]);
      switches[i] = settings_.output[i];
    }
  }
  if (c.install) {
    // Ne jamais écraser l'horloge, la phrase ou les générateurs de la lecture courante.
    std::copy(image_.patterns.begin(), image_.patterns.end(), c.seq.patterns);
    c.notes = image_.notes;
    c.generation = image_.generation;
    c.install = false;
  }
  if (c.resyncPending || resync_) c.seq.requestResync(resync_ ? resyncBar_ : c.resyncBar);
  if (configured_) {
    c.last.patternIndex = settings_.pattern;
    c.seq.setTiming(settings_.timing);
  }
  std::uint64_t visits[tensor::curveCount];
  for (int i = 0; i < tensor::curveCount; ++i) visits[i] = c.seq.curveObservation(i).event;
  const bool run = (c.runPending != toggleRun) && c.clock.known;
  const bool pending = c.seq.resyncState == tensor::ResyncState::Pending;
  c.output = tensor::applyOutputSwitches(c.seq.render(c.last, run, reset), switches);
  auto& f = c.frame;
  if (reset || c.generation != f.generation || c.seq.random().seed() != seed ||
      c.seq.playPattern != memory || (f.valid && f.sounding && !c.seq.sounding()) ||
      (pending && c.seq.resyncState == tensor::ResyncState::Applied))
    c.beginEpoch();
  c.runPending = c.resyncPending = false;
  toggleRun = reset = resync_ = false;
  ++c.batches;
  f.valid = true;
  f.known = c.clock.known;
  f.authorized = c.authorized;
  f.hostPlaying = c.last.playing;
  f.localRun = c.seq.localRun;
  f.running = c.seq.running;
  f.sounding = c.seq.sounding();
  f.play = c.seq.playPattern;
  f.next = c.seq.pendingMemory();
  f.step = c.seq.step;
  f.generation = c.generation;
  f.batch = c.batches;
  f.gate = c.output.gate;
  f.resync = c.seq.resyncState;
  // Le séquenceur échantillonne chaque polarité à une visite distincte (Swing).
  for (int i = 0; i < tensor::curveCount; ++i) {
    const auto& obs = c.seq.curveObservation(i);
    auto& track = f.tracks[i];
    track.event = obs.event;
    track.original = obs.original;
    track.generated = obs.generated;
    const bool visited = obs.event != visits[i];
    const bool current = f.sounding && obs.memory == f.play && obs.step >= 0;
    track.valid = current && (visited || track.valid);
    const unsigned bit = 1u << i;
    if (!visited) {
      if (c.awaitVisit & bit) c.output.curves[i] = 0.0;
      continue;
    }
    c.awaitVisit &= ~bit;
    if (c.seq.drift(i).settings.bipolar) c.bipolar |= bit;
    else c.bipolar &= ~bit;
    if (!current) continue;
    // Un retour au même indice compte aussi pour un motif de longueur un.
    if (obs.step <= track.step) ++track.turn;
    track.step = obs.step;
    track.memory = obs.memory;
    const auto slot = track.turn & 1;
    track.points[slot][obs.step] = {f.epoch, track.turn, obs.generated, (c.bipolar & bit) != 0};
    c.dirty[i][slot] |= std::uint64_t{1} << obs.step;
  }
  f.bipolar = c.bipolar;
}

void TensorBridge::advance(int count) noexcept {
  auto& c = active();
  if (c.enabled) c.left -= count;
  advanceClock(count);
}

void TensorBridge::advanceClock(int count) noexcept {
  auto& c = active();
  if (!c.clock.playing) return;
  c.clock.elapsed += static_cast<std::uint64_t>(count);
  if (c.clock.haveSamples) {
    if (c.clock.samples <= std::numeric_limits<std::int64_t>::max() - count) c.clock.samples += count;
    else c.clock.haveSamples = false;
  }
}

TensorBridge::Front TensorBridge::takeFront() noexcept {
  auto& c = active();
  Front change;
  if (!c.enabled) return change;
  // Après suppression du dernier Gate, retirer aussi une note tenue par Tie.
  if (c.output.gate <= 0.0 || (haveImage_ && !c.install && !c.notes)) {
    c.blocked = false;
    change.off = emitted_;
    emitted_ = -1;
  } else if (!c.blocked) {
    const int pitch = std::clamp(static_cast<int>(std::lround(127.0 * c.output.pitch)), 0, 127);
    if (pitch != emitted_) {
      change.on = pitch;
      change.velocity = std::clamp(static_cast<int>(std::lround(127.0 * c.output.gate)), 1, 127);
      change.off = emitted_;
      emitted_ = pitch;
    }
  }
  return change;
}

void TensorBridge::silenceNotes() noexcept {
  // CC123 ne coupe pas l'horloge. Attendre la fin du Gate déjà engagé.
  active().blocked = output().gate > 0;
  emitted_ = -1;
}

void TensorBridge::release() noexcept {
  auto& c = active();
  c.frame.valid = false;
  c.beginEpoch();
  emitted_ = -1;
  c.blocked = false;
  c.authorized = false;
  c.runPending = c.resyncPending = false;
  c.seq.localRun = c.seq.running = false;
  c.seq.resyncState = tensor::ResyncState::Idle;
  c.output = {};
  c.left = 0;
  interrupted_ = true;
  toggleRun = reset = resync_ = false;
}
}  // namespace sbd
