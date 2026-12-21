// SUBDESTRUCKT — L1 — état persistant versionné (preset + état DAW).
//
// Format texte (UTF-8, une entrée par ligne). v3 : ARCH-G4.1 ; v4 : modes de Feedback D2 et Shape Z
// (un état < 4 est migré avec D2 en Legacy) ; v5 : courbures ; v6 : FM VOLUME.
//   SUBDESTRUCKT_STATE <version>
//   writer <identité de build>                        (informatif, ignoré)
//   scope preset|daw                                  (daw : inclut la section instance)
//   param <StableID> <bits IEEE-754 en hex> <lisible> (paramètres présents dans cette version)
//   topology next=<n>
//   route <id> <src> <port> <I|D> [enabled=0]          (triées par identifiant ; suffixe v7, absent = active)
//   bank <assetId>                                    (banque WT référencée)
//   bankdata <nx> <ny> <nom hex> <float32 LE base64>  (banque utilisateur intégrée ; intégrité : id = SHA-256)
//   modnext <n>
//   mod <id> <source> <destStableID> <depthHex> <curve> <C|F> <inv> <offsetHex> <via> <viaHex> <smoothHex> <C|A>
//       <enabled> <locked> <n> <x0Hex> <y0Hex> ...    (une ligne par connexion de la matrice globale)
//   macroname <1..4> <utf8 hex>
//   lfocurve <1..4> <n> <x0Hex> <y0Hex> ...
//   capture <slot> <D2|S2> <fs bits> <frames> <sha16> <float32 LE base64>   (captures créatives R2, intégrité)
//   seed <master 16 hex> <randomize> <mutate> <evolve>  (compteurs de flux)
//   instance quality=<Eco|Normal|High> drone=<0|1> drone_restore=<0|1>   (scope daw uniquement)
//   tensor_begin 2 ... tensor_end   (v10 daw : 47 réglages dont le choix ON/OFF, mêmes champs et mémoires)
//   tensor_begin 1 ... tensor_end   (v9 daw : 46 réglages, 12 champs, 16 paires de chaînes)
//   end
// Aucune autorisation d'exécution n'est jamais enregistrée (TRANSPORT AUTHORIZATION, ARCH-G4.3) ; `drone_restore`
// décide de restaurer la configuration du Drone, pas son exécution.
// Le format v1 (0.1.0-b5) reste lisible : migration explicite (paramètres v1 requis, les autres à leur défaut,
// banque usine, matrice vide). Lecture stricte et transactionnelle : toute anomalie refuse l'état entier ; la sortie
// n'est modifiée qu'en cas de succès. Une version future est refusée explicitement. Le Runtime State n'est pas persisté.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "ModMatrix.h"
#include "Parameters.h"
#include "ScenePaths.h"
#include "TensorState.h"
#include "Topology.h"

namespace sbd {

// v11 pour le type Formant, ses valeurs hors défaut ou ses destinations.
// Section TENSOR 2 obligatoire en v11 DAW, interdite en preset.
// Sans ces ajouts, écrire v10 si le document ou les réglages l'exigent,
// ou si le choix explicite diffère du défaut implicite (présence de liaison).
// Sinon, y compris en preset, v8 dès qu'une liaison de la MATRIX cite TENSOR en
// Source ou Via, même désactivée ou à 0 %, v7 pour une route OFF, v6 autrement.
constexpr int kStateVersion = 11;


struct CurvePoints {
  std::uint8_t n = 2;
  std::array<float, kMaxCurvePoints> x{0.0f, 1.0f}, y{-1.0f, 1.0f};
  bool operator==(const CurvePoints& o) const noexcept;
};

// Capture créative R2 (référentiel §9) : contenu audio Glitch (D2) ou spectre gelé Freeze (S2) d'un emplacement de
// destruction. Pas d'état de continuation exacte (R3 exclu) : tête de lecture et feedback ne sont pas sauvegardés.
struct CaptureAsset {
  int slot = 0;            // 0..5 (WT1, WT2, FM1, FM2, GL1, GL2)
  int kind = 0;            // 0 = D2 (audio stéréo entrelacé), 1 = S2 (amplitudes par canal)
  double sampleRate = 48000.0;
  int frames = 0;          // D2 : trames stéréo ; S2 : nombre de bins par canal (taille FFT / 2 + 1)
  std::vector<float> data; // D2 : L,R entrelacés ; S2 : bins canal 0 puis canal 1
  bool operator==(const CaptureAsset& o) const noexcept {
    return slot == o.slot && kind == o.kind && sampleRate == o.sampleRate && frames == o.frames && data == o.data;
  }
};

// Application/instance state : préférence d'instance/projet, jamais dans un preset (P0-C13, Drone §9).
struct InstanceState {
  Quality quality = Quality::Normal;
  bool drone = false;
  bool droneRestore = false;  // autorisation locale de restaurer Drone au chargement du projet
  bool operator==(const InstanceState& o) const noexcept {
    return quality == o.quality && drone == o.drone && droneRestore == o.droneRestore;
  }
};

inline constexpr int kPathsVersion = 1;  // enveloppe indépendante du document interne
struct PluginState {
  ScenePaths paths;
  ParamValues params = ParamValues::defaults();
  std::vector<Route> routes;
  std::uint32_t nextRouteId = 1;
  std::string bank = "factory:saw";
  // banque utilisateur intégrée (état autonome) : vide pour une banque usine
  std::vector<float> bankRaw;
  int bankNx = 0, bankNy = 0;
  std::string bankName;
  ModMatrixState mod;
  std::array<std::string, 4> macroNames{"Macro 1", "Macro 2", "Macro 3", "Macro 4"};
  std::array<CurvePoints, 4> lfoCurves{};
  std::uint64_t seed = 0x5B0D5EEDULL;
  std::array<std::uint64_t, 3> streamCounters{};  // Randomize, Mutate, Evolve
  InstanceState instance;
  TensorState tensor;  // projet uniquement, les 47 paramètres restent dans params
  std::vector<CaptureAsset> captures;  // captures créatives R2 (presets et projets autonomes)
  int sourceVersion = kStateVersion;  // version lue (diagnostic de migration) ; non comparée
  bool hasInstance = true;            // faux pour un preset (section instance absente) ; non comparé
  bool tensorSection = false;         // présence physique à la lecture, même si tout est au défaut
  bool hasTensorData() const;         // différence documentaire actuelle, indépendante de la version lue
  bool operator==(const PluginState& o) const noexcept {
    return paths == o.paths && params == o.params && routes == o.routes && nextRouteId == o.nextRouteId && bank == o.bank && mod == o.mod &&
           bankRaw == o.bankRaw && bankNx == o.bankNx && bankNy == o.bankNy && bankName == o.bankName &&
           macroNames == o.macroNames && lfoCurves == o.lfoCurves && seed == o.seed &&
           streamCounters == o.streamCounters && instance == o.instance && tensor == o.tensor && captures == o.captures;
  }
  bool operator!=(const PluginState& o) const noexcept { return !(*this == o); }
};

// Preset minimal (état initial) : paramètres par défaut et topologie OP2>OP1 (I), WT>OP1 (I), OP1>WT (D).
PluginState defaultState();

enum class StateScope { Preset, Daw };
std::string encodeState(const PluginState& state, const std::string& writer, StateScope scope = StateScope::Daw);
bool decodeState(const std::string& text, PluginState& out, std::string& error);

// Protection des états autonomes : un preset externe ne peut jamais armer un comportement autonome ; un état DAW ne les
// restaure que si l'autorisation d'instance le permet (P0-C04/C05, §9). Remet à zéro les armements (filtres et destruction).
void disarmAutonomous(PluginState& s) noexcept;
bool anyArmed(const PluginState& s) noexcept;
bool isAutonomyArm(ParamId id) noexcept;  // l'un des 9 armements autonomes

// Base64 (RFC 4648, sans retour à la ligne) partagé par les formats texte (état, banques .sdwt).
std::string base64Encode(const std::uint8_t* data, std::size_t size);
bool base64Decode(const std::string& text, std::vector<std::uint8_t>& out);

// Validation sémantique complète (utilisée par le décodeur et les transactions).
bool validateState(const PluginState& s, std::string& error);

}  // namespace sbd
