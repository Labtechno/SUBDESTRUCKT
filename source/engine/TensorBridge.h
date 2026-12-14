// Adaptation des blocs hôte aux lots fixes du séquenceur TENSOR.
#pragma once

#include <cstdint>

#include "../tensor/Sequencer.h"

namespace sbd {
struct TransportInfo;

class TensorBridge {
 public:
  // Modèle hors audio, sans état d'exécution. En T2 seules les épreuves le configurent.
  tensor::Sequencer initial{48000.0};
  void prepare(double rate) noexcept;

  // Un appel par bloc hôte non vide. Les découpes DSP ne fournissent pas de nouveaux repères.
  void beginBlock(const TransportInfo& host, bool authorized) noexcept;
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
  unsigned mask() const noexcept { return active().bipolar; }
  std::uint64_t batches() const noexcept { return active().batches; }

  bool switches[tensor::curveCount]{true, true, true, true};
  bool toggleRun = false, reset = false;
  void requestResync(bool bar) noexcept { active().seq.requestResync(bar); }
  void setCurveGeneration(int i, const tensor::CurveGeneration& value) noexcept {
    active().seq.setCurveGeneration(i, value);
  }

 private:
  friend struct TensorTestAccess;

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
    unsigned bipolar = 0;
    std::uint64_t batches = 0;
    bool authorized = false;
    bool blocked = false;
    void prepare(const tensor::Sequencer& model) noexcept;
  };
  Context live_, render_;
  int emitted_ = -1;
  bool offline_ = false, interrupted_ = false;
  double rate_ = 48000.0;
  Context& active() noexcept { return offline_ ? render_ : live_; }
  const Context& active() const noexcept { return offline_ ? render_ : live_; }
};
}  // namespace sbd
