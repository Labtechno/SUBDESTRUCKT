// Accès privés réservés aux bancs. Aucun réglage supplémentaire dans le produit.
#pragma once
#include "engine/Engine.h"

namespace sbd {
class SubdestrucktProcessor;
struct TensorTestAccess {
  static Engine& engine(SubdestrucktProcessor&);
  static TensorBridge& bridge(Engine& e) { return *e.tensor_; }
  static const TensorBridge& bridge(const Engine& e) { return *e.tensor_; }
  static void activate(Engine& e) { e.tensorActive_ = true; }
  static const TransportInfo& transport(const Engine& e) { return e.transport_; }
  static bool latched(const Engine& e) { return e.auth_.latched(); }
  static bool gate(const Engine& e) { return e.gate_; }
  static int note(const Engine& e) { return e.currentNote_; }
  static int velocity(const Engine& e) { return e.velocity_; }
};
}  // namespace sbd
