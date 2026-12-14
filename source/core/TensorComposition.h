// Transactions de contrôle TENSOR, exclusivement hors du traitement audio.
#pragma once

#include "TensorState.h"

namespace sbd {

enum class TensorAction { Random, Alter };
enum class TensorStatus { Changed, Copied, NoChange, Invalid, Unsupported, OutOfScope, NoNote, Exhausted, Empty, SameSource };

struct TensorResult {
  TensorStatus status = TensorStatus::Invalid;
  std::uint64_t derived = 0;  // graine de RANDOM seulement, ALTER gère ses domaines en interne
  bool changed() const noexcept { return status == TensorStatus::Changed; }
};

struct TensorClipboard {
  // Version et source, deux longueurs, blocs documentaires, empreinte FNV-1a.
  std::array<std::uint8_t, 6 + tensor::encodedSize + tensor::extraCurvesSize + 4> bytes{};
  std::size_t size = 0;
};

// Valeurs d'une édition groupée de composition. Les versions et le compteur
// appartiennent au document, jamais aux options modifiables par l'éditeur.
struct TensorCompositionOptions {
  std::string randomV3Config;
  int randomScope = 0, alterScope = 1, alterMode = 0, alterAmount = 25, curveCharacter = 0;
};

TensorCompositionOptions tensorCompositionOptions(const TensorState& state);
TensorResult editTensorComposition(TensorState& state, const TensorCompositionOptions& options);

// L'index est la cible EDIT figée au début de l'action. Un échec laisse la cible intacte.
TensorResult editTensorMemory(TensorState& state, int index, const tensor::Pattern& pattern);
TensorResult composeTensor(TensorState& state, int index, std::uint32_t seed, TensorAction action);
TensorResult copyTensorMemory(const TensorState& state, int index, TensorClipboard& clipboard);
TensorResult pasteTensorMemory(TensorState& state, int index, const TensorClipboard& clipboard);

// Garde commune avant toute écriture d'une composition. Les portées historiques s'arrêtent à B.
bool tensorChangesWithinScope(const tensor::Pattern& before, const tensor::Pattern& after, int scope, bool historical);

}  // namespace sbd
