// État de projet TENSOR. Les paramètres de lecture restent distincts des données d'édition.
#pragma once

#include <array>
#include <cstdint>
#include <string>

#include "../tensor/Sequencer.h"

namespace sbd {

// Conserver la forme écrite : pour ALTER, une chaîne absente diffère d'un B5 de repos.
struct TensorMemory {
  std::string pattern;   // vide, B1, B2, B3 ou B5 (notes, articulations et courbes A/B)
  std::string curvesCD;  // vide ou C1

  bool decode(tensor::Pattern& out) const;
  bool operator==(const TensorMemory& other) const { return pattern == other.pattern && curvesCD == other.curvesCD; }
};

struct TensorState {
  std::array<TensorMemory, tensor::memoryCount> memories;
  std::string mutationDistribution = "near";
  int editMemory = 0;
  bool editFollow = true;
  std::string randomGenerationVersion = "06", alterGenerationVersion = "03";
  std::string compositionState = "010000000000000000";
  std::string randomV3Config = "304800003C14";
  int randomScope = 0, alterScope = 1;
  int alterAmount = 25, alterMode = 0, curveCharacter = 0;

  bool operator==(const TensorState& other) const;
  bool operator!=(const TensorState& other) const { return !(*this == other); }
  // PLAY effectif fourni par le moteur, jamais la demande en attente. L'appelant garde
  // cette cible pour toute la durée de l'action, y compris si PLAY avance entre-temps.
  int editTarget(int playing) const noexcept;
  bool selectEditMemory(int index) noexcept;
  bool setEditFollow(bool follow, int playing) noexcept;
};

// Image immuable préparée hors audio, copiable sans allocation aux frontières de bloc.
struct TensorImage {
  std::array<tensor::Pattern, tensor::memoryCount> patterns;
  bool notes = false;
  std::uint64_t generation = 0;
};

constexpr bool validTensorMemory(int index) noexcept { return index >= 0 && index < tensor::memoryCount; }
constexpr std::uint32_t tensorSeed(std::uint16_t high, std::uint16_t low) noexcept {
  return (std::uint32_t{high} << 16) | low;
}

bool validateTensorState(const TensorState& state, std::string& error);
bool prepareTensorImage(const TensorState& state, std::uint64_t generation, TensorImage& out, std::string& error);

}  // namespace sbd
