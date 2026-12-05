// SUBDESTRUCKT — UI — écrans de la PERFORMANCE (lot ARCH-UI-04-R2-K) : données réelles uniquement, calcul et dessin hors
// thread audio, cadence de l'éditeur, aucun repeint quand rien de ce qui est affiché ne change.
//  - Prisme (K-4) : la forme d'onde à la position jouée, décomposée en ses premières harmoniques. Les amplitudes et les
//    phases sont celles que la banque stocke (WtBank::specMag, specPhase), combinées par la règle du moteur pour la
//    position (bord, fondu Linear, Stepped ou Spectral ; Engine::spectralUpdate). De face : la forme ; de profil : le
//    spectre. La rotation est un état d'affichage : aucun paramètre, aucun geste hôte. WT Z n'est pas représenté.
//  - Onde FM (K-5) : signal du moteur FM MESURÉ à la sortie du réseau (mission M-K5 : Telemetry::fmScope, avant
//    enveloppe, filtres et distorsions), découpé en fenêtres de deux périodes de la note jouée et calées sur elle ; les
//    fenêtres successives forment un nuage qui tourne autour de l'axe du temps (« tambour ») : chaque trace naît de face,
//    bascule vers l'arrière et s'efface en 2 s. Repère fixe : sinusoïde à la hauteur de la note. Pivot à la souris.
//  - Figure croisée (K-6, SYMBIOTIC CORE) : courbe X-Y des deux moteurs MESURÉS (mission M-K5 : WT à l'horizontale, FM à
//    la verticale, même indice d'échantillon), fenêtres de deux périodes de la note, traîne courte ; glisser règle
//    CROSS WT>FM (horizontale) et FM>WT (verticale), un geste hôte chacun.
#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include <array>
#include <functional>
#include <vector>

#include "dsp/WtBank.h"
#include "plugin/PluginProcessor.h"
#include "ui/Views.h"
#include "ui/r2/R2Hud.h"

namespace sbd::ui {

// Modèle du prisme : fonction pure de la banque, de la position et des modes (aucun composant, lue par les tests).
struct PrismModel {
  static constexpr int kHarmonics = 16;                                  // harmoniques 1 à 16
  static constexpr int kStep = 16;                                       // un point tous les 16 échantillons de la forme
  static constexpr int kPoints = 3 * WtBank::kLength / (2 * kStep) + 1;  // 1,5 cycle : 193 points
  int nx = 1, ny = 1;
  int waves[4] = {0, 0, 0, 0};                 // formes combinées (ordre du moteur)
  float weights[4] = {1.0f, 0.0f, 0.0f, 0.0f};  // poids de chacune (somme 1)
  bool spectral = false;                       // fondu Spectral actif entre des formes différentes
  bool exact = true;                           // la position tombe sur une forme stockée
  std::array<float, kHarmonics> mag{}, phase{};
  std::array<float, kPoints> front{};  // la forme à la position, aux échantillons 0, 16, 32, ... (1,5 cycle)
  float peak = 1.0f;                   // plus grande valeur absolue affichée (échelle verticale commune)
  // valeur de l'harmonique h (1..kHarmonics) au point p (0..kPoints-1) : mag cos(2 pi h n / 2048 + phase), n = 16 p
  float harmonic(int h, int p) const noexcept;
};
// xBound, yBound : 0 Clamp, 1 Wrap, 2 Mirror ; xMorph, yMorph : 0 Linear, 1 Stepped, 2 Spectral (registre des paramètres)
PrismModel buildPrism(const WtBank& bank, float x, float y, int xBound, int yBound, int xMorph, int yMorph);

class PrismScreen : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  // R2-T (maquette n° 2, validée le 2026-12-05 à 21 h 35) : vue de modélisation 3D. Caméra en perspective : lacet (glisser
  // à l'horizontale), tangage (glisser à la verticale), distance (molette) ; double-clic : vue de face.
  static constexpr float kDefaultAngle = 30.0f;  // lacet, degrés ; 0 = de face
  static constexpr float kDefaultPitch = 20.0f;  // tangage, degrés ; 0 = à hauteur de la forme
  static constexpr float kMaxYaw = 80.0f, kMaxPitch = 60.0f;
  static constexpr float kDefaultDist = 5.6f, kMinDist = 3.4f, kMaxDist = 12.0f;  // distance de la caméra (unités de la scène)
  explicit PrismScreen(SubdestrucktProcessor& p);
  void releaseMountCache() override { mount_.release(); }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  void refresh();  // cadence de l'éditeur
  const PrismModel& model() const { return model_; }
  float angleDegrees() const { return angle_; }   // lacet
  float pitchDegrees() const { return pitch_; }   // tangage
  float distance() const { return dist_; }        // distance de la caméra
  float positionShown() const { return x_; }      // position X jouée (ou réglée), marquée par le plan de la scène
  bool playedShown() const { return eff_; }        // vrai : position jouée (Effective publiée) ; faux : réglage (REACTIVE OFF)
  int repaintsAsked() const { return repaints_; }  // demandes de repeint (RK-PRISM-01, RT-PRISM-01, RK-COST-01)
  juce::Rectangle<float> plotBox() const;
  juce::String sourceText() const;
  // position à l'écran du point p de la profondeur z (0 = la forme, h = l'harmonique h) pour la valeur v
  juce::Point<float> project(int p, float depth, float v) const;
  // point de la scène (x : 0 à 1 le long des 1,5 cycle ; y : -1 à 1, amplitude rapportée au plus grand pic ; z : 0 la
  // forme, 1 la seizième harmonique) vu par la caméra ; profondeur en retour (plus grande = plus loin)
  juce::Point<float> project3(float x, float y, float z, float* depth = nullptr) const;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
  void paint(juce::Graphics&) override;

 private:
  void setView(float yaw, float pitch, float dist);
  SubdestrucktProcessor& proc_;
  sbd::r2::HudMountCache mount_;
  PrismModel model_;
  const WtBank* bank_ = nullptr;  // identité de la banque du dernier calcul (jamais déréférencée)
  float x_ = -1.0f, y_ = -1.0f, angle_ = kDefaultAngle, pitch_ = kDefaultPitch, dist_ = kDefaultDist, startAngle_ = 0.0f, startPitch_ = 0.0f;
  int modes_ = -1, repaints_ = 0;
  bool eff_ = true, fresh_ = false;
};

// Demande de captures des moteurs partagée entre écrans (fil message) : le drapeau du moteur est posé tant qu'au moins un
// écran la tient, et retiré quand le dernier la rend.
void setNetScopeDemand(SubdestrucktProcessor& p, const void* who, bool on);

class FmWaveScreen : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner {
 public:
  static constexpr double kLifeMs = 2000.0;    // durée de vie d'une trace (décision du propriétaire : 2 s)
  static constexpr double kBirthMs = 2000.0 / 12.0;  // une trace nouvelle toutes les 167 ms : 12 traces visibles
  static constexpr double kFrameMs = 50.0;     // 20 images par seconde tant que le tambour tourne
  static constexpr int kPoints = 161;          // points par trace (deux périodes de la note)
  static constexpr float kDefaultPivot = 25.0f;  // degrés ; 0 = de face
  // R2-T (correctif validé le 2026-12-05, 21 h 53) : sans effet stroboscopique. Une trace naît en fondu (opacité qui monte
  // en kFadeInMs : moins de 0,15 par image), l'échelle du dessin suit les traces en douceur (montée en quelques images,
  // descente avec une constante de temps kScaleReleaseMs : moins de 5 % par image) et la fenêtre est calée sur un passage
  // à zéro montant du signal mesuré (repli : calage sur la période de la note).
  static constexpr double kFadeInMs = 250.0;
  static constexpr double kScaleReleaseMs = 1000.0;
  struct Trace {
    std::array<float, kPoints> v{};
    double born = 0.0;  // ms (horloge de l'écran)
    double start = 0.0;  // début de la fenêtre dans le compteur d'échantillons du moteur (diagnostic, RT-CAR-01)
    bool zeroLocked = false;  // fenêtre calée sur un passage à zéro montant du signal
  };
  explicit FmWaveScreen(SubdestrucktProcessor& p);
  ~FmWaveScreen() override;
  // espace quitté ou éditeur masqué (l'éditeur rend alors les montures) : plus aucune capture demandée au moteur
  void releaseMountCache() override {
    mount_.release();
    want(false);
  }
  bool captureWanted() const { return wanted_; }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  void refresh();                                // cadence de l'éditeur
  void setClock(std::function<double()> nowMs);  // horloge injectée (tests) ; par défaut l'horloge système
  const std::vector<Trace>& traces() const { return traces_; }
  float pivotDegrees() const { return pivot_; }
  bool running() const { return running_; }        // le tambour tourne (REACTIVE, note jouée, signal présent)
  int repaintsAsked() const { return repaints_; }  // demandes de repeint (RK-FM-01, RK-COST-01)
  juce::String sourceText() const;
  juce::Rectangle<float> plotBox() const;
  double ageFraction(const Trace& t) const;  // 0 à la naissance, 1 à l'effacement
  float traceAlpha(const Trace& t) const;    // opacité dessinée de la trace
  float scale() const { return scale_; }      // échelle courante du dessin (RT-CAR-01)
  float scaleTarget() const { return scaleTarget_; }
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void visibilityChanged() override;
  void paint(juce::Graphics&) override;

 private:
  void want(bool on);
  bool capture(Trace& out) const;  // dernière fenêtre complète de deux périodes, calée sur la note
  SubdestrucktProcessor& proc_;
  std::function<double()> clock_;
  sbd::r2::HudMountCache mount_;
  std::vector<Trace> traces_;
  double lastBirth_ = -1e9, lastFrame_ = -1e9, now_ = 0.0;
  float pivot_ = kDefaultPivot, startPivot_ = 0.0f, scale_ = 1.0f, scaleTarget_ = 1.0f, noteHz_ = 0.0f;
  double lastScaleMs_ = -1e9;
  int repaints_ = 0;
  bool running_ = false, eff_ = true, wanted_ = false;
};

class CrossFigure : public juce::Component, public juce::SettableTooltipClient, public sbd::r2::HudMountOwner, public CorePad {
 public:
  // CorePad (pad X/Y du SYMBIOTIC CORE, interface commune aux tests UI04-UNDO, UI04-CORE, RG-OFF) : un déplacement complet =
  // une transaction pour cross.fwd et cross.rev ; repère Effective dessiné seulement si l'un des deux est modulé et publié
  void userMove(float x, float y) override;
  float shownX() const override { return fwd_; }
  float shownY() const override { return rev_; }
  juce::Rectangle<float> padBox() const override { return plotBox(); }
  bool effectiveShown() const override { return effShown_; }
  float axisLabelPx() const;  // corps des libellés d'axe WT et FM (repère critique, OD-06)
  static constexpr int kPoints = 241;         // points par fenêtre (deux périodes de la note)
  static constexpr int kTrail = 6;            // fenêtres gardées (la plus récente pleine, les autres s'estompent)
  static constexpr double kEveryMs = 100.0;   // une fenêtre nouvelle toutes les 100 ms : 10 images par seconde au plus
  struct Window {
    std::array<float, kPoints> x{}, y{};
    std::uint32_t start = 0;  // indice d'échantillon du début (compteur des anneaux)
  };
  explicit CrossFigure(SubdestrucktProcessor& p);
  ~CrossFigure() override;
  void releaseMountCache() override {
    mount_.release();
    setNetScopeDemand(proc_, this, false);
  }
  bool holdsMountCache() const override { return mount_.holdsImage(); }
  void refresh();
  void setClock(std::function<double()> nowMs);
  const std::vector<Window>& windows() const { return windows_; }
  int repaintsAsked() const { return repaints_; }
  bool inGesture() const { return dragging_; }
  void closeGesture();
  juce::Rectangle<float> plotBox() const;
  juce::String sourceText() const;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseDoubleClick(const juce::MouseEvent&) override;
  void visibilityChanged() override;
  void paint(juce::Graphics&) override;

 private:
  struct Pilot;
  bool capture(Window& w) const;
  SubdestrucktProcessor& proc_;
  std::unique_ptr<Pilot> pilot_;
  std::function<double()> clock_;
  sbd::r2::HudMountCache mount_;
  std::vector<Window> windows_;
  double lastTake_ = -1e9;
  float fwd_ = -1.0f, rev_ = -1.0f, scale_ = 1.0f, noteHz_ = 0.0f, sx_ = 0.0f, sy_ = 0.0f;
  juce::Point<float> start_;
  float effX_ = -1.0f, effY_ = -1.0f;  // réglage Effective publié (normalisé), -1 si aucun des deux n'est modulé
  int repaints_ = 0;
  bool eff_ = true, dragging_ = false, effShown_ = false;
};

}  // namespace sbd::ui
