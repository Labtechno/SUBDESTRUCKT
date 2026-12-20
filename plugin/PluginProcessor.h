// SUBDESTRUCKT — L0 — adaptateur hôte JUCE/VST3 (V1-SOFTWARE-ARCHITECTURE §2 L0, §10).
//
// Responsabilités : paramètres hôte (StableID <-> identité hôte, jamais d'indice), MIDI -> événements du cœur,
// transport, sortie stéréo, état versionné (codec du cœur), latence déclarée, éditeur.
// L'état éditable non-hôte (routes, matrice, banque, noms, courbes, seed, instance) vit dans ControlState, protégé par
// controlMutex_ (jamais pris par le thread audio) ; il est compilé hors RT puis publié sans verrou vers le moteur.
// Thread audio : processBlock() n'alloue pas, ne verrouille pas, ne fait aucune I/O (vérifié par tests/wrapper).
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "core/ModMatrix.h"
#include "core/PresetOps.h"
#include "core/WtAssets.h"
#include "core/Parameters.h"
#include "core/StateCodec.h"
#include "core/TensorComposition.h"
#include "core/WtLibrary.h"
#include "core/Topology.h"
#include "engine/Engine.h"

namespace sbd {

// Pont paramètres hôte -> valeurs Base exactes. Après une restauration d'état, la valeur Base sauvegardée est
// conservée telle quelle (l'aller-retour hôte normalisé 0..1 en float peut différer d'un ulp) tant que l'hôte ne
// modifie pas le paramètre. Lecture sans verrou ni allocation (thread audio).
class ParameterBridge {
 public:
  void attach(int index, juce::RangedAudioParameter* p) noexcept { params_[static_cast<size_t>(index)] = p; }
  juce::RangedAudioParameter* param(int index) const noexcept { return params_[static_cast<size_t>(index)]; }
  float base(int index) const noexcept;
  void setExact(int index, float value);  // thread de contrôle
  ParamValues values() const noexcept;

 private:
  std::array<juce::RangedAudioParameter*, kNumParams> params_{};
  std::array<std::atomic<float>, kNumParams> exact_{};
  std::array<std::atomic<float>, kNumParams> hostValueAtRestore_{};
  std::array<std::atomic<bool>, kNumParams> hasExact_{};
};

// MIDI Learn : correspondance globale CC -> paramètre, propre à l'utilisateur, jamais dans un preset (P0-C12).
struct MidiLearnMap {
  std::array<std::int16_t, 128> ccToParam{};  // -1 = libre
  MidiLearnMap() { ccToParam.fill(-1); }
  static std::string defaultPath();
  // profil utilisé : chemin par défaut, ou chemin isolé fixé par les tests (jamais le profil réel en test)
  static std::string path();
  static void setPathOverride(const std::string& p);
  // politique (ARCH-G4.2, ML) : CC réservées jamais apprises (Bank Select, Data Entry/RPN/NRPN, sustain, modes)
  static constexpr bool reservedCc(int cc) noexcept {
    return cc == 0 || cc == 6 || cc == 32 || cc == 38 || cc == 64 || (cc >= 96 && cc <= 101) || cc >= 120;
  }
  static bool learnableParam(int paramIndex) noexcept;  // automatisable et hors des 9 armements autonomes
  bool operator==(const MidiLearnMap& o) const { return ccToParam == o.ccToParam; }
  bool load(const std::string& path);
  bool save(const std::string& path) const;
};

class SubdestrucktProcessor : public juce::AudioProcessor, private juce::Timer {
 public:
  explicit SubdestrucktProcessor(const std::string& presetDirectory = {});
  ~SubdestrucktProcessor() override;

  void prepareToPlay(double sampleRate, int samplesPerBlock) override;
  void releaseResources() override {}
  bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
  void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override;
  using juce::AudioProcessor::processBlock;

  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override { return true; }
  const juce::String getName() const override { return "SUBDESTRUCKT"; }
  bool acceptsMidi() const override { return true; }
  bool producesMidi() const override { return false; }
  bool isMidiEffect() const override { return false; }
  double getTailLengthSeconds() const override;

  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int) override { return "Init"; }
  void changeProgramName(int, const juce::String&) override {}

  void getStateInformation(juce::MemoryBlock& destData) override;
  void setStateInformation(const void* data, int sizeInBytes) override;

  // ---- API de contrôle (thread message / UI), jamais appelée depuis le thread audio
  RouteTable::Result applyTopology(const std::vector<RouteTable::Op>& ops);
  RouteTable::Result applyFmTopology(int index);
  std::vector<Route> currentRoutes() const;
  std::uint32_t currentNextRouteId() const;
  ModTxResult modAdd(const ModRoute& r);
  ModTxResult modUpdate(const ModRoute& r);
  ModTxResult modRemove(std::uint32_t id);
  // R2-O (O-1g, décision du propriétaire du 2026-12-03, verrou de plugin/ levé pour ce seul geste) : geste de la matrice.
  // Entre le début et la fin, modUpdateLive applique une liaison au moteur sans transaction (le son suit la souris) ; la
  // fin enregistre une seule transaction Undo (état d'avant le début -> état final) si la matrice a changé.
  void modGestureBegin();
  ModTxResult modUpdateLive(const ModRoute& r);
  void modGestureEnd();
  ModMatrixState currentMod() const;
  bool setBank(const std::string& id);
  // Import WAV (cycles de `cycleLength` échantillons) -> banque utilisateur immuable (id SHA-256), sélectionnée.
  bool importBankWav(const std::string& path, int cycleLength);
  bool exportBankWav(const std::string& path);  // contenu brut exact de la banque active (float32)
  // Banques utilisateur (ARCH-G4.1 §3) : génération procédurale, édition d'une forme, bibliothèque .sdwt portable.
  // Chaque opération crée une nouvelle banque immuable, sélectionnée par une transaction annulable.
  bool generateBank(WtProcedure p, int nx, int ny, std::uint64_t seed, double amount);
  bool editCurrentWave(int wave, const std::vector<float>& samples);
  bool saveBankToLibrary(const std::string& name);
  std::vector<BankFileInfo> bankLibrary() const;
  bool loadBankFromLibrary(const std::string& path);
  std::string currentBank() const;
  void setMacroName(int index, const std::string& name);
  std::array<std::string, 4> macroNames() const;
  void setLfoCurve(int index, const CurvePoints& c);
  std::array<CurvePoints, 4> lfoCurves() const;
  void setQuality(Quality q);
  Quality quality() const;
  void setDrone(bool on);
  bool drone() const;
  void setDroneRestore(bool allowed);
  bool droneRestore() const;
  // Captures créatives R2 (Glitch D2 / Freeze S2) : demande au thread audio, collecte, effacement.
  void requestCapture(int slot);
  // Autorisation locale d'activation autonome (AUT, ARCH-G4.2) : non persistée ; retirée par une restauration externe
  // (projet DAW, duplication, preset) portant un armement ou une capture, et par le Panic ; accordée par Autoriser.
  void authorizeAutonomy();
  // chargement d'un preset déjà décodé (chemin commun de loadPreset ; tests) : désarmement, captures retenues
  bool applyPresetState(PluginState s, const std::string& name);
  bool autonomyAuthorized() const noexcept { return engine_.autonomyAuthorized(); }
  bool autonomySuspended() const;  // armement configuré ou capture retenue, sans autorisation
  std::uint32_t collectCaptures(std::uint32_t mask);
  void clearCapture(int slot);
  std::vector<CaptureAsset> captures() const;
  std::vector<std::string> taRecentEvents() const;  // journal TRANSPORT AUTHORIZATION (Diagnostics)
  static std::string taLogPath();                    // écrit seulement si taFlagPath() existe
  static std::string taFlagPath();
  void requestCrossReset() noexcept { engine_.requestCrossReset(); }
  void requestManualExcite() noexcept { engine_.requestManualExcite(); }
  bool tensorEnabled() const noexcept { return bridge_.base(idx(ParamId::TensorEnabled)) >= .5f; }
  void requestTensorRun() noexcept { if (tensorEnabled()) engine_.postTensorRun(); }
  void requestTensorReset() noexcept { if (tensorEnabled()) engine_.postTensorReset(); }
  void requestTensorResync() noexcept { if (tensorEnabled()) engine_.postTensorResync(bridge_.base(idx(ParamId::TensorResyncMode)) >= .5f); }
  int tensorPlaying() const noexcept { return engine_.tensorPlaying(); }
  int tensorPending() const noexcept { return engine_.tensorPending(); }
  int tensorEditTarget() const;

  // Hors audio. Une action commencée avant un changement de PLAY garde sa
  // cible, ses données brutes et son état de composition jusqu'à la validation.
  class TensorEdit {
   public:
    int target() const noexcept { return target_; }
    std::uint64_t revision() const noexcept { return revision_; }
    // Vue de la copie détenue par cette édition, sans accès à l'état vivant.
    const PluginState& projection() const noexcept { return before_; }
    bool read(tensor::Pattern& pattern) const {
      return validTensorMemory(target_) && before_.tensor.memories[static_cast<std::size_t>(target_)].decode(pattern);
    }

   private:
    friend class SubdestrucktProcessor;
    const SubdestrucktProcessor* owner_ = nullptr;
    std::uint64_t revision_ = 0;
    int playing_ = 0, target_ = -1;
    PluginState before_;  // projection TENSOR seule
    TensorClipboard clipboard_;
  };
  TensorEdit beginTensorEdit() const;
  bool selectTensorMemory(int index);
  bool setTensorFollow(bool follow);
  bool setTensorParameter(ParamId id, float value);
  bool setTensorParameter(const TensorEdit& edit, ParamId id, float value);
  bool setTensorSeed(std::uint32_t seed);
  bool setTensorSeed(const TensorEdit& edit, std::uint32_t seed);
  TensorCompositionOptions tensorComposition() const;
  bool setTensorComposition(const TensorCompositionOptions& options);
  bool setTensorComposition(const TensorEdit& edit, const TensorCompositionOptions& options);
  TensorResult editTensor(const TensorEdit& edit, const tensor::Pattern& pattern);
  TensorResult composeTensor(const TensorEdit& edit, TensorAction action);
  TensorResult copyTensor();
  TensorResult copyTensor(const TensorEdit& edit);
  TensorResult pasteTensor(const TensorEdit& edit);
  void requestPanic() noexcept { panicRequested_.store(true); }
  std::string lastMessage() const;
  bool applyState(const PluginState& state, bool fromPreset = false);
  void loadDefaultPreset();
  PluginState snapshotState() const;
  ScenePaths scenePaths(std::uint64_t& revision) const;
  // Confirmation du bloc publié, distincte de la copie en cours d’édition.
  struct ScenePlayback { std::uint64_t revision; unsigned mask; };
  ScenePlayback scenePlayback() const noexcept {
    return {engine_.pathRevision(), engine_.activePaths()};
  }
  std::uint64_t sceneProjectRevision() const noexcept { return engine_.tensorRevision(); }
  bool editPaths(const ScenePaths&, std::uint64_t expectedRevision, bool preview = false);
  std::string encodeCurrentState(StateScope scope = StateScope::Daw) const;
  // Transaction unique sur l'état (Undo/Redo, Randomize...) : fonction appliquée à une copie, validée, appliquée.
  bool transact(const std::function<bool(PluginState&)>& edit, const std::string& cause);
  bool setMidiLearnTarget(int paramIndex);  // refus (message) si la cible n'est pas apprenable ; -1 annule
  int midiLearnTarget() const noexcept { return learnTarget_.load(); }
  MidiLearnMap midiLearn() const;
  void clearMidiLearn(int cc);
  // service du thread message (appelé par le timer ; appelable par les tests) : libérations hors RT, MIDI Learn
  // (capture, contrôleurs appris, relecture du profil modifié par une autre instance), Evolve, latence
  void serviceMessageThread();
  void setStateListener(std::function<void()> f);  // notifié (thread message) après tout changement d'état non-hôte

  // ---- Undo/Redo (pile d'instance, non sauvegardée), Randomizer, presets
  bool undo();
  bool redo();
  bool canUndo() const;
  bool canRedo() const;
  std::string undoLabel() const;
  std::string redoLabel() const;
  bool randomize(const RandomOptions& o);
  bool mutate(const RandomOptions& o);
  int randomSkippedInactive() const noexcept { return randomSkippedInactive_.load(std::memory_order_relaxed); }
  int randomResetInactive() const noexcept { return randomResetInactive_.load(std::memory_order_relaxed); }
  void evolveStart(const RandomOptions& o, EvolveMode m, float rateHz);
  void evolveStop();
  void evolveReset();
  bool evolveCommit();
  bool evolveRunning() const;
  std::vector<PresetInfo> presets() const;
  bool loadPreset(const PresetInfo& info);
  bool savePreset(const std::string& name, const std::vector<std::string>& tags);
  bool setPresetFavorite(const PresetInfo& info, bool fav);
  bool importPreset(const std::string& sourcePath, PresetInfo* imported = nullptr);
  std::string currentPresetIdentity() const;
  std::string presetName() const;
  // Q-1 (2026-12-03) : preset modifié = une transaction de l'utilisateur depuis le chargement, ou une valeur de paramètre
  // différente de celles du preset chargé ou enregistré (un hôte qui renvoie les valeurs à l'identique ne compte pas)
  bool dirty() const;
  std::string presetDirectory() const { return library_.directory(); }

  Telemetry& telemetry() noexcept { return engine_.telemetry(); }
  ParameterBridge& parameters() noexcept { return bridge_; }
  const Engine& engine() const noexcept { return engine_; }

 private:
  friend struct TensorTestAccess;
  void timerCallback() override;          // libération hors RT, latence, MIDI Learn
  void publishTopologyLocked();           // compile + publication lock-free vers le moteur
  void publishModLocked();
  void publishBankLocked();
  bool adoptBank(std::shared_ptr<const WtBank> bank, const std::string& err, const char* what);
  void publishCurvesLocked();
  void reprepareLocked();                 // Quality : reconstruction hors RT (traitement suspendu)
  void updateLatency();
  void notifyState();
  void record(const PluginState& before, const std::string& cause);  // transaction Undo (hors application d'historique)
  void quietStateLoaded();  // R2-O : une modification (transaction, Annuler, Rétablir) n'annonce pas « Etat charge »

  // gestes hôte/UI : un geste continu = une transaction Undo (arbitrage 5B)
  struct GestureListener : juce::AudioProcessorParameter::Listener {
    SubdestrucktProcessor* owner = nullptr;
    void parameterValueChanged(int index, float) override {
      if (index >= 0 && index < kNumSoundParams) owner->paramTouched_.store(true, std::memory_order_relaxed);
    }
    void parameterGestureChanged(int index, bool starting) override;
  } gestures_;
  UndoStack undo_;
  bool applyHistory(bool redo);
  ScenePaths paths_;
  std::uint64_t pathRevision_ = 0;
  bool pathPreview_ = false;
  void publishPathsLocked(const ScenePaths&);
  TensorState tensorState_;
  TensorClipboard tensorClipboard_;
  std::uint64_t tensorProject_ = 0;
  // Protégé par controlMutex_ durant les rappels synchrones de JUCE.
  const ParamValues* publishingTensor_ = nullptr;
  bool applyTensorChange(const PluginState& before, const PluginState& after, const std::string& cause,
                         const TensorEdit* edit = nullptr);
  TensorResult finishTensorEdit(const TensorEdit& edit, const PluginState& after,
                                TensorResult result, const char* cause);
  void finishTensorChange(std::unique_ptr<TensorImage> image, const ParamValues* before, const ParamValues& after);
  bool applyingHistory_ = false;
  bool restoringFromHost_ = false;  // INC-22 : restauration par l'hôte en cours, le morceau ne doit pas être marqué modifié
  void markHostDirty();             // INC-22 : signale à l'hôte que l'état du plugin a changé (setDirty en VST3)
  std::unique_ptr<PluginState> gestureBefore_;
  std::unique_ptr<PluginState> modGestureBefore_;  // R2-O (O-1g) : état d'avant le geste de la matrice en cours
  int gestureDepth_ = 0;
  std::string gestureCause_;
  Evolver evolver_;
  std::array<std::atomic<float>, kNumSoundParams> evolved_{};
  std::array<std::atomic<bool>, kNumSoundParams> evolvedOn_{};
  std::atomic<bool> evolveActive_{false};
  std::atomic<int> randomSkippedInactive_{-1};  // last completed draw, UI feedback only
  std::atomic<int> randomResetInactive_{-1};    // -1: no Randomize result, or last operation was Mutate
  double lastTimer_ = 0.0;
  PresetLibrary library_;
  std::string presetName_ = "Init (0.1.0-b5)";
  std::string presetIdentity_ = "factory:Init (0.1.0-b5)";
  std::atomic<bool> dirty_{false};
  std::atomic<bool> paramTouched_{false};  // Q-1 : un paramètre a été signalé changé depuis le chargement
  std::vector<float> presetParams_;        // Q-1 : valeurs normalisées du preset chargé ou enregistré (fil message)
  void rememberPresetParams();

  ParameterBridge bridge_;
  Engine engine_;
  mutable std::mutex controlMutex_;       // protège l'état éditable (jamais pris par le thread audio)
  RouteTable routes_;
  ModMatrixState mod_;
  std::string bank_ = "factory:saw";
  std::array<std::string, 4> macroNames_{"Macro 1", "Macro 2", "Macro 3", "Macro 4"};
  std::array<CurvePoints, 4> lfoCurves_{};
  std::uint64_t seed_ = 0x5B0D5EEDULL;
  std::array<std::uint64_t, 3> streamCounters_{};
  InstanceState instance_;
  std::vector<CaptureAsset> captures_;
  void publishCapturesLocked(bool apply);  // captures -> moteur (retenues ; appliquées sous autorisation si apply)
  // journal TRANSPORT AUTHORIZATION (diagnostic de recette) : derniers événements, fichier si activé
  std::vector<std::string> taRecent_;
  int taFlagPoll_ = 0;
  bool taFileOn_ = false;
  std::uint32_t lastPanics_ = 0;
  void drainTaLogLocked();
  std::string lastMessage_;
  std::uint64_t serial_ = 0, modSerial_ = 0;
  double sampleRate_ = 0.0;
  int blockSize_ = 512;
  std::atomic<bool> panicRequested_{false};
  std::array<MidiEvent, 1024> midi_{};
  std::function<void()> stateListener_;
  // MIDI Learn (audio -> message : file sans verrou de taille fixe)
  MidiLearnMap learn_;
  std::array<std::atomic<std::int16_t>, 128> learnRt_{};
  std::atomic<int> learnTarget_{-1};
  std::atomic<int> learnCaptured_{-1};
  int learnPoll_ = 0;
  void updateLearnLocked(const std::function<void(MidiLearnMap&)>& change);  // lecture-modification-écriture du profil
  void adoptLearnLocked(const MidiLearnMap& m);
  struct CcEvent {
    std::int16_t param;
    float value;
  };
  std::array<CcEvent, 256> ccFifo_{};
  std::atomic<std::uint32_t> ccWrite_{0}, ccRead_{0};

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SubdestrucktProcessor)
};

}  // namespace sbd
