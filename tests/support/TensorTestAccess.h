// Accès privés réservés aux bancs. Aucun réglage supplémentaire dans le produit.
#pragma once
#include "engine/Engine.h"

namespace sbd {
class SubdestrucktProcessor;
struct TensorTestAccess {
  static Engine& engine(SubdestrucktProcessor&);
  static bool editTensorRate(SubdestrucktProcessor&, int rate);
  static TensorBridge& bridge(Engine& e) { return *e.tensor_; }
  static const TensorBridge& bridge(const Engine& e) { return *e.tensor_; }
  static void activate(Engine& e) { e.tensorActive_ = true; }
  static const TransportInfo& transport(const Engine& e) { return e.transport_; }
  static bool latched(const Engine& e) { return e.auth_.latched(); }
  static bool gate(const Engine& e) { return e.gate_; }
  static int note(const Engine& e) { return e.currentNote_; }
  static int velocity(const Engine& e) { return e.velocity_; }
  static int size(const Engine& e) { return e.stackSize_; }
  static bool held(const Engine& e, int pitch, bool tensor) {
    return e.heldIndex(pitch, tensor ? MidiEvent::Origin::Tensor : MidiEvent::Origin::Keyboard) >= 0;
  }
  static std::uint64_t segments(const Engine& e) { return e.tensorSegments_; }
  static std::uint64_t retriggers(const Engine& e) { return e.tensorRetriggers_; }
  static bool canRetireTensor(const Engine& e) { return e.tensorExchange_.canRetire(); }
  static bool tensorWaiting(const Engine& e) { return e.tensorExchange_.hasPending(); }
  static void replay(Engine& e, void (*feed)(TensorBridge&) noexcept) { e.tensorInput_ = feed; }
  static void supply(TensorBridge& b, const tensor::Output& output, unsigned mask) {
    auto& c = b.active();
    c.output = output;
    c.bipolar = mask;
    c.left = tensor::batchFrames;
  }
};
}  // namespace sbd
