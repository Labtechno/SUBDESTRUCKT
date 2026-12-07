// SUBDESTRUCKT — R2-R (étape 6, INC-21) : page BANK LAB d'ENGINEERING (docs/ARCH-UI-04-R2/R-BANK-LAB/, maquettes n° 1 et
// n° 2 validées par le propriétaire le 2026-12-05 à 7 h 55 : « Oui, on code ça (Recommandé) »).
//   - SHAPES : toutes les formes de la banque en vignettes (rangée = table, WT Y ; colonne = place, WT X), choix, glisser
//     (déplacer dans la table, échanger avec une autre table, Alt : copier sur), COPY, PASTE, INSERT (copie), DELETE, clic
//     droit, clavier ; point jaune = forme changée ; ▶ = forme lue à la valeur de base de WT X et WT Y.
//   - DRAFT : les changements restent un brouillon (le son ne change pas) jusqu'à APPLY, qui fabrique la banque (en
//     arrière-plan au-delà de 64 formes) et la rend active en un seul pas d'Undo ; REVERT abandonne.
//   - DRAW : la forme choisie en grand (PENCIL, LINE, GRID, SNAP, SINE, CLEAR, INVERT, REVERSE) ; le trait ne change que
//     les points qu'il traverse (D-1).
//   - nouvelles banques (CREATE, IMPORT, OPEN) fabriquées en arrière-plan au-delà de 64 formes (D-3) ; banques
//     abandonnées rendues à la mémoire (R-4, D-2).
// `plugin/` n'est pas touché : la page passe par l'API de contrôle (setBank, exportBankWav, saveBankToLibrary,
// bankLibrary) et par les fonctions pures du cœur (fabrication, identifiant, import, recettes, registre des banques).
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

#include <array>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ui/BankDraft.h"
#include "ui/HelpBubbles.h"

namespace sbd::ui {

struct UiContext;
class ActionCell;
class NeuralCell;

// ---------------------------------------------------------------- grille des vignettes (SHAPES)
class ShapeGrid : public juce::Component, public juce::TooltipClient, public help::Provider, private juce::ScrollBar::Listener {
 public:
  enum class Preview { None, Insert, Delete };
  struct Callbacks {
    std::function<void()> selectionChanged;                    // sélection ou forme dessinée changée
    std::function<void(bank::Cell from, bank::Cell to, bool alt)> dropShape;  // fin d'un glisser de vignette
    std::function<void(int from, int to)> dropColumn;
    std::function<void(int from, int to)> dropTable;
    std::function<void(int op)> command;                       // 0 COPY, 1 PASTE, 2 INSERT, 3 DELETE
    std::function<void()> enter;                               // Entrée : aller dans DRAW
  };
  ShapeGrid(const bank::Draft& draft, Callbacks cb);
  ~ShapeGrid() override;

  // état d'interface (jamais dans le preset ni dans le projet)
  const bank::Selection& selection() const noexcept { return sel_; }
  bank::Cell current() const noexcept { return cur_; }  // forme montrée dans DRAW
  void select(const bank::Selection& s, bank::Cell current);
  void selectCell(bank::Cell c);
  void setPreview(Preview p);
  Preview preview() const noexcept { return preview_; }
  void setPlaying(std::optional<bank::Cell> c);
  std::optional<bank::Cell> playing() const noexcept { return playing_; }
  void draftChanged();  // dimensions ou formes changées : sélection ramenée dans la banque, caches, défilement

  // géométrie (bancs) : rectangle d'une vignette, d'un numéro de colonne, d'un nom de table (coordonnées locales)
  juce::Rectangle<int> cellBounds(bank::Cell c) const;
  juce::Rectangle<int> columnHeaderBounds(int c) const;
  juce::Rectangle<int> tableLabelBounds(int t) const;
  juce::Point<int> vignetteSize() const noexcept { return {vw_, vh_}; }
  void scrollTo(bank::Cell c);  // rend la vignette visible
  int thumbnailsRendered() const noexcept { return rendered_; }  // vignettes dessinées depuis la création (cache)
  bool canScroll() const noexcept { return hbar_.isVisible() || vbar_.isVisible(); }

  // R2-P / R2-R : bulle de la zone sous la souris (vignette, numéro de colonne, nom de table) ; infobulle anglaise par zone
  bool helpAt(juce::Point<int> local, help::Lang lang, help::Spot& out) const override;
  juce::String getTooltip() override;

  void paint(juce::Graphics&) override;
  void resized() override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  enum class Hit { None, Cell, Column, Table };
  struct HitInfo {
    Hit kind = Hit::None;
    bank::Cell cell;
  };
  HitInfo hitAt(juce::Point<int> p) const;
  void layoutGrid();
  void scrollBarMoved(juce::ScrollBar*, double) override;
  const juce::Image& thumb(bank::Cell c, float scale);  // vignette rendue à l'échelle des pixels de l'écran
  void describe();
  juce::Rectangle<int> gridArea() const;

  const bank::Draft& draft_;
  Callbacks cb_;
  bank::Selection sel_;
  bank::Cell cur_, anchor_;
  Preview preview_ = Preview::None;
  std::optional<bank::Cell> playing_;
  juce::ScrollBar hbar_{false}, vbar_{true};
  int vw_ = 76, vh_ = 50, gx_ = 6, gy_ = 8, offX_ = 0, offY_ = 0, contentW_ = 0, contentH_ = 0;
  // glisser en cours
  HitInfo press_;
  juce::Point<int> pressPos_, dragPos_;
  bool dragging_ = false, alt_ = false;
  // cache des vignettes : par contenu (empreinte des 2048 échantillons) et par taille
  std::uint64_t hashVersion_ = 0;
  std::vector<std::uint64_t> hashes_;
  std::map<std::uint64_t, juce::Image> cache_;
  juce::Point<int> cacheSize_;
  float cacheScale_ = 1.0f;
  int rendered_ = 0;
};

// ---------------------------------------------------------------- dessin d'une forme (DRAW)
// Nom de classe gardé (relevé de couverture « hud:bank-editor », CoverageTests) ; titre accessible « Wave shape drawing ».
class WaveEditor : public juce::Component, public juce::SettableTooltipClient {
 public:
  static constexpr int kPoints = 64;  // positions du clavier (EC31-BANK)
  enum class Tool { Pencil, Line };
  explicit WaveEditor(std::function<void(const std::vector<float>&)> commit);
  // forme du brouillon et forme d'origine à la même place (nullptr : aucune)
  void setShape(const float* draft, const float* origin);
  const std::vector<float>& shape() const noexcept { return wave_; }
  void setTool(Tool t) { tool_ = t; }
  Tool tool() const noexcept { return tool_; }
  void setGrid(int gx, int gy);  // 0 : pas de grille
  void setSnap(bool on) { snap_ = on; }
  bool snap() const noexcept { return snap_; }
  int gridX() const noexcept { return gx_; }
  int gridY() const noexcept { return gy_; }
  int selectedPoint() const noexcept { return sel_; }
  double range() const noexcept { return range_; }
  // Actual waveform plot, excluding the scale axes; shared by drawing and gesture tests.
  juce::Rectangle<float> plotArea() const { return area(); }
  void setHint(juce::String hint);

  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  void mouseDrag(const juce::MouseEvent&) override;
  void mouseUp(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  // Axes are part of the editor, so drawing and pointer coordinates share the same plot bounds.
  juce::Rectangle<float> area() const {
    auto r = getLocalBounds().toFloat();
    return getWidth() >= 240 && getHeight() >= 140 ? r.withTrimmedLeft(48.0f).withTrimmedRight(16.0f).withTrimmedTop(28.0f).withTrimmedBottom(30.0f)
                                                 : r.reduced(1.0f);
  }
  int sampleAt(float x) const;
  double valueAt(float y) const;
  float xOf(double sample) const;
  float yOf(double v) const;
  double snapV(double v) const;
  void writeSpan(int i0, double v0, int i1, double v1);
  void describe();
  void commitNow();
  void paintBack(juce::Graphics&) const;  // verre, grille, ligne du zéro, aide
  void paintFront(juce::Graphics&);       // ligne en cours (LINE), focus et point choisi

  std::function<void(const std::vector<float>&)> commit_;
  std::vector<float> wave_ = std::vector<float>(bank::kLen, 0.0f), origin_;
  Tool tool_ = Tool::Pencil;
  int gx_ = 16, gy_ = 8, sel_ = 0, last_ = -1;
  double range_ = 1.0;  // échelle d'affichage : ±1, ou la crête de la forme si elle dépasse (formes brutes importées)
  bool snap_ = false, dragging_ = false, changedInGesture_ = false;
  double lastV_ = 0.0, flatV_ = 0.0;
  juce::Point<float> lineFrom_, lineTo_;
  bool lineShown_ = false;
  juce::String hint_;
  // couche fixe (verre, grille, forme d'origine) gardée en image : refaite quand la taille, la grille ou l'origine changent
  juce::Image backLayer_;
  bool backDirty_ = true;
  void resized() override { backDirty_ = true; }
};

// ---------------------------------------------------------------- sélecteur à segments (TOOL : PENCIL / LINE)
class Segmented : public juce::Component, public juce::TooltipClient, public help::Provider {
 public:
  Segmented(juce::StringArray items, juce::Colour accent);
  void setIndex(int i, bool notify);
  int index() const noexcept { return index_; }
  std::function<void(int)> onChange;
  void setHelpRefs(juce::StringArray refs) { refs_ = std::move(refs); }
  bool helpAt(juce::Point<int> local, help::Lang lang, help::Spot& out) const override;
  juce::String getTooltip() override;  // phrase anglaise de l'option sous la souris
  void paint(juce::Graphics&) override;
  void mouseDown(const juce::MouseEvent&) override;
  bool keyPressed(const juce::KeyPress&) override;
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  int indexAt(int x) const;
  juce::StringArray items_, refs_;
  juce::Colour accent_;
  int index_ = 0;
};

// ---------------------------------------------------------------- page entière
class BankLabPage : public juce::Component {
 public:
  explicit BankLabPage(UiContext& ctx);
  ~BankLabPage() override;
  void refresh();                         // tick de l'éditeur quand l'onglet est ouvert
  int minimumHeight(int width) const;     // hauteur nécessaire (règle « Défilement »)
  void paint(juce::Graphics&) override;
  void resized() override;
  void mouseEnter(const juce::MouseEvent&) override;  // aperçu d'INSERT et de DELETE (écoute des deux boutons)
  void mouseExit(const juce::MouseEvent&) override;

  // ---- accès des bancs (BL-*)
  bank::Draft& draft() noexcept { return draft_; }
  ShapeGrid& grid() noexcept { return *grid_; }
  WaveEditor& editor() noexcept { return *editor_; }
  // opérations de la barre et du menu (mêmes chemins que les boutons) ; renvoient faux si refusées
  bool copySelection();
  bool pasteAtSelection();
  bool insertAtSelection();
  bool deleteSelection();
  bool dropShape(bank::Cell from, bank::Cell to, bool alt);
  bool dropColumn(int from, int to);
  bool dropTable(int from, int to);
  void quickAction(int k);                // 0 SINE, 1 CLEAR, 2 INVERT, 3 REVERSE (forme dessinée)
  void revert();
  void apply();
  // fabrication en cours, ou mémoire de banques laissées en train d'être rendue (hors du fil de l'interface)
  bool applyPending() const noexcept { return pendingJobs_ > 0 || pendingReleases_ > 0; }
  // mise au point (bancs) : durées des étapes de la dernière banque livrée au fil de l'interface, en ms
  const juce::String& lastFinishTimes() const noexcept { return lastFinish_; }
  // CREATE (recette), IMPORT (fichier WAV), OPEN (bibliothèque) : même chemin que les boutons, sans boîte de dialogue
  void createFromRecipe(int procedure, int nx, int ny, std::uint64_t seed, double amount);
  void importWav(const juce::File& f, int cycleLength);
  void openLibraryFile(const juce::File& f);
  juce::String statusText() const;        // ligne DRAFT
  int syncLimit() const noexcept { return kSyncWaves; }
  std::vector<std::string> createdIds() const;  // banques fabriquées par la page, encore tenues par elle (R-4)
  int releasedCount() const noexcept { return released_; }

 private:
  static constexpr int kSyncWaves = 64;  // au-delà : fabrication en arrière-plan (D-3)
  enum class Origin { Apply, Create, Import, Open };
  struct Created {
    std::string id;
    std::size_t bytes = 0;
    Origin origin = Origin::Apply;
  };
  void layoutRows(juce::Rectangle<int> r, bool apply, int* height) const;
  void syncFromProcessor(bool force);
  void loadEditor();
  void afterEdit(const bank::Result& r);
  void refreshButtons();
  void refreshBankList();
  void refreshLibrary();
  void showRefusal(bank::Refusal why);
  void startBuild(std::vector<float> raw, int nx, int ny, std::string name, Origin origin);
  void startJob(std::function<std::shared_ptr<const WtBank>(std::string&)> make, Origin origin, int waves);
  void finishBuild(std::shared_ptr<const WtBank> b, const std::string& err, Origin origin);
  void releaseAbandoned();
  void contextMenu();
  std::optional<bank::Cell> playingCell() const;

  UiContext& ctx_;
  bank::Draft draft_;
  bank::Clip clip_;
  std::unique_ptr<ShapeGrid> grid_;
  std::unique_ptr<WaveEditor> editor_;
  // rangée de la banque
  juce::Label bankTitle_, draftTag_, draftBox_, shapesTitle_, shapesInfo_, playingInfo_, legend_, hint_, drawTitle_, drawInfo_, toolTitle_, gridTitle_,
      shapeTitle_, recipeTitle_, seedTitle_, amountTitle_, libraryTitle_;
  std::shared_ptr<const juce::Image> daySurface_;
  juce::Rectangle<int> shapesPlate_, drawPlate_;  // plaques peintes (disposition)
  juce::Rectangle<int> bankPlate_, preparePlate_, applyPlate_, libraryPlate_, editHeading_;
  juce::ComboBox bankList_, cycle_, gridSize_, recipe_, recipeSize_, libraryList_;
  juce::Slider seed_, amount_;
  juce::TextEditor libraryName_;
  std::unique_ptr<ActionCell> import_, export_, revert_, apply_, copy_, paste_, insert_, delete_, prev_, next_, create_, save_, open_;
  std::array<std::unique_ptr<ActionCell>, 4> quick_;
  std::unique_ptr<NeuralCell> snap_;
  Segmented tool_;
  std::unique_ptr<juce::FileChooser> chooser_;
  std::vector<std::string> bankIds_;
  std::vector<std::string> libraryPaths_;
  std::string activeId_, status_;
  bool statusError_ = false;
  int libraryCount_ = -1, pendingJobs_ = 0, pendingReleases_ = 0, released_ = 0, ticks_ = 0;
  juce::String lastFinish_;
  std::vector<Created> created_;
  std::unique_ptr<juce::ThreadPool> pool_;  // dernier membre détruit en premier : attend la fabrication en cours
};

}  // namespace sbd::ui
