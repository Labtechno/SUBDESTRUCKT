// Adaptation des blocs hôte aux lots fixes du séquenceur TENSOR.
#pragma once

#include <cstdint>

#include "../core/TensorState.h"
#include "../tensor/Sequencer.h"
#include "Telemetry.h"

namespace sbd {
struct TransportInfo;

class TensorBridge {
 public:
  // Modèle hors audio, sans état d'exécution. En T2 seules les épreuves le configurent.
  tensor::Sequencer initial{48000.0};
  void prepare(double rate) noexcept;
  void reconcileVoice() noexcept { emitted_ = -1; }
  // Prise au début du bloc, y compris si un autre projet vient d'être publié
  // depuis la lecture JUCE. L'image attend sa propre version des paramètres.
  void stage(const TensorImage& image) noexcept { staged_ = image; waiting_ = true; }
  bool ready(std::uint64_t revision) const noexcept {
    return waiting_ ? staged_.generation == revision : image_.generation == revision;
  }
  bool hasImage() const noexcept { return haveImage_; }
  bool installStaged() noexcept;
  // Côté audio. Les mémoires et réglages en attente ne touchent pas le lot en cours.
  void setImage(const TensorImage& image) noexcept;
  void setSettings(const TensorSettings& settings) noexcept {
    settings_ = settings;
    configured_ = true;
  }
  bool resyncBar() const noexcept { return settings_.resyncBar; }
  bool needsFronts() const noexcept { return image_.notes || active().notes || emitted_ >= 0; }
  std::uint64_t generation() const noexcept { return active().generation; }

  // Un appel par bloc hôte non vide. Les découpes DSP ne fournissent pas de nouveaux repères.
  void beginBlock(const TransportInfo& host, bool authorized, bool enabled = true) noexcept;
  void renderBatch() noexcept;  // au premier échantillon à traiter quand remaining() == 0
  void advance(int count) noexcept;  // 0 <= count <= remaining(), en échantillons hôte
  void release() noexcept;

  // Le consommateur traite une interruption avant les fronts du nouveau lot.
  // Si les deux hauteurs existent, jouer la nouvelle avant de retirer l'ancienne (Tie).
  struct Front {
    int on = -1, off = -1, velocity = 0;
  };
  Front takeFront() noexcept;
  void silenceNotes() noexcept;
  int emitted() const noexcept { return emitted_; }

  int remaining() const noexcept { return active().left; }
  bool interrupted() const noexcept { return interrupted_; }
  const tensor::Output& output() const noexcept { return active().output; }
  const tensor::Sequencer& sequencer() const noexcept { return active().seq; }
  const tensor::Transport& transport() const noexcept { return active().last; }
  unsigned mask() const noexcept { return active().enabled ? active().bipolar : 0u; }
  std::uint64_t batches() const noexcept { return active().batches; }

  bool switches[tensor::curveCount]{true, true, true, true};
  bool toggleRun = false, reset = false;
  void requestResync(bool bar) noexcept {
    resync_ = true;
    resyncBar_ = bar;
  }
  void setCurveGeneration(int i, const tensor::CurveGeneration& value) noexcept {
    active().seq.setCurveGeneration(i, value);
  }

 private:
  friend struct TensorTestAccess;
  friend class Engine;

  struct Clock {
    bool playing = false, known = false;
    double tempo = 120.0, ppq = 0.0, barOrigin = 0.0;
    int numerator = 4, denominator = 4;
    bool loop = false;
    double start = 0.0, end = 0.0;
    bool haveSamples = false;
    std::int64_t samples = 0;
    std::uint64_t elapsed = 0;

    double rawPosition(double rate) const noexcept;
    double position(double rate) const noexcept;
    double barLength() const noexcept { return 4.0 * numerator / denominator; }
    bool update(const TransportInfo& host, double rate) noexcept;
    tensor::Transport atBatch(double rate) const noexcept;
  };

  struct Context {
    tensor::Sequencer seq{48000.0};
    Clock clock;
    tensor::Transport last;
    tensor::Output output;
    int left = 0;
    unsigned bipolar = 0, awaitVisit = 0;
    bool enabled = false;
    std::uint64_t batches = 0;
    bool authorized = false;
    bool blocked = false;
    bool install = false, notes = false;
    bool runPending = false, resyncPending = false, resyncBar = false;
    std::uint64_t generation = 0;
    TensorFrame frame;
    TensorDirty dirty{};
    void beginEpoch() noexcept;
    void prepare(const tensor::Sequencer& model) noexcept;
  };
  Context live_, render_;
  TensorImage image_{}, staged_{};
  bool waiting_ = false;
  TensorSettings settings_{};
  bool haveImage_ = false, configured_ = false;
  bool resync_ = false, resyncBar_ = false;
  int emitted_ = -1;
  bool offline_ = false, interrupted_ = false;
  double rate_ = 48000.0;
  Context& active() noexcept { return offline_ ? render_ : live_; }
  const Context& active() const noexcept { return offline_ ? render_ : live_; }
  void advanceClock(int count) noexcept;
  void publishLive(TensorPublication& dest) noexcept {
    if (live_.enabled && live_.frame.valid) dest.publish(live_.frame, live_.dirty);
    else dest.invalidate();
  }
};
}  // namespace sbd
