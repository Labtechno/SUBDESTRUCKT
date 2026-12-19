#pragma once
// R2-O (O-2) : page MATRIX du SOUND DESIGN. Cahier des charges validé par le propriétaire le 2026-12-03 (réponses lues à
// 17 h 46, docs/ARCH-UI-04-R2/O-MODULATION/CAHIER-DES-CHARGES.md §8) ; plan de réalisation O-2a à O-2e
// (O-MODULATION/README.md). Tableau des liaisons à gauche, une rangée par liaison dans l'ordre de la matrice ; réseau de
// la matrice à droite (vue NEURAL et scène de l'outil MODULATION d'ENGINEERING, avec un hôte propre à la page).
// Derrière l'interrupteur UiContext::matrixPage, éteint dans le plugin jusqu'à la mise en service.
//
// O-2a : lecture (le tableau montre la matrice publiée ; choisir une rangée allume sa liaison dans le réseau).
// O-2b : réglages dans les rangées, à la souris et au clavier (précisions de MX-EDIT-01, O-MODULATION/README.md).

#include <juce_gui_basics/juce_gui_basics.h>

#include <cstdint>
#include <functional>
#include <memory>

#include "ui/Components.h"
#include "ui/NeuralViews.h"

namespace sbd::ui {

class MatrixPage : public juce::Component, public NeuralHost, public help::Provider {
 public:
  // locate : nom lisible de la destination avec sa page (« ENGINES › WT X »), fourni par le SOUND DESIGN ; vide : nom hôte
  MatrixPage(UiContext& ctx, std::function<juce::String(ParamId)> locate);
  ~MatrixPage() override;

  void refresh();
  void showEffect(int index);
  int effectView() const;
  bool badgeClear(unsigned id) const;
  void setNetworkLift(int px);
  int networkLift() const;
  juce::Rectangle<int> badgeBounds(unsigned id) const;
  juce::Rectangle<int> sourceBounds(ModSource source) const;
  juce::Rectangle<int> targetBounds(ParamId dest) const;
  juce::Rectangle<int> moreBounds(int group) const;
  unsigned previewId() const;
  juce::String inactiveReason() const;
  void connectCable(ModSource source,int group,ParamId dest);
  juce::PopupMenu cableChoices(ModSource source,int group) const;
  void closeGestures();                         // cadence de la vue : relit la matrice publiée si elle a changé
  void resized() override;
  void paintOverChildren(juce::Graphics& g) override;  // en-têtes des colonnes, au-dessus de la plaque
  static bool sideBySide(int width);      // tableau et réseau côte à côte à partir de cette largeur
  int stackedHeight(int width) const;     // en pile (petites fenêtres) : tableau, puis réseau

  // ---- lecture (bancs MX-*) ; colonnes : 0 marche, 1 source, 2 quantité, 3 destination, 4 mode, 5 courbe, 6 via
  static constexpr int kColumns = 7;
  int rowCount() const;
  std::uint32_t rowId(int row) const;
  juce::String cell(int row, int column) const;
  bool cellFits(int row, int column) const;          // texte entier dans sa colonne, à la police dessinée
  bool headerFits(int column) const;                 // O-2e (MX-LAY-01) : en-tête entier dans sa colonne
  bool addLinkFits() const;                          // O-2e (MX-LAY-01) : « + Add link » (ou source en attente) entier
  juce::Rectangle<int> rowBounds(int row) const;     // coordonnées de la page
  juce::Rectangle<int> tableBounds() const;          // contenu de la plaque du tableau, coordonnées de la page
  juce::Rectangle<int> networkBounds() const;        // vue du réseau, coordonnées de la page
  juce::Rectangle<int> headerBounds() const;         // R2-P : en-têtes des colonnes, coordonnées de la page
  std::uint32_t selectedLink() const;
  void selectLink(std::uint32_t id);                 // choix d'une rangée (même effet qu'un clic sur elle)
  bool rowMarked(int row) const;                     // O-2c : rangée de la source choisie dans le réseau
  // O-2d (MX-NAV-01) : clic sur le nom d'une destination ; reveal ouvre la page de sa commande (faux : aucune commande
  // visible, et la rangée le dit pendant 3 s)
  void setReveal(std::function<bool(ParamId)> reveal);
  bool revealRow(int row);
  juce::String rowNote(int row) const;
  bool rowVisible(int row) const;                    // O-2c : rangée entière dans la vue du tableau (défilement)
  NeuralView& network();
  // R2-P (étape 5) : une bulle par colonne du tableau, une pour « + Add link », une pour les en-têtes (textes validés le
  // 2026-12-05 à 0 h 59) ; local : coordonnées de la page
  bool helpAt(juce::Point<int> local, help::Lang lang, help::Spot& out) const override;

  // ---- réglages (O-2b, MX-EDIT-01). Colonnes des menus : 1 source, 3 destination (« ▾ »), 5 courbe, 6 via, 7 « … » ;
  // la rangée rowCount() est « + Add link » (colonne 1 : source, puis colonne 3 : destination). Un clic sur la cellule
  // montre le même menu et applique le choix par cellMenuChosen : une transaction par choix.
  juce::PopupMenu cellMenu(int row, int column);
  void cellMenuChosen(int row, int column, int result);
  void toggleOn(int row);                            // marche / arrêt (clic sur l'interrupteur, Espace)
  void toggleMode(int row);                          // Unipolar <-> Bipolar (clic sur le mode)
  void setAmountText(int row, const juce::String& text);  // saisie de la quantité en pourcentage (double-clic, Entrée)
  juce::Component& tableComponent();                 // rangées (souris et clavier des bancs)
  juce::Rectangle<int> cellBounds(int row, int column) const;  // coordonnées du composant des rangées
  int focusRow() const;                              // cellule courante du clavier
  int focusColumn() const;

  // ---- hôte de la vue NEURAL
  UiContext& context() override { return ctx_; }
  int toolIndex() const override { return 2; }
  void hostFocusNode(int key) override;
  void hostSelectLink(int linkIndex, bool keepNode) override;
  void hostClearLink() override;
  void hostClearSelection() override;
  void hostSetHover(int linkIndex) override;
  bool hostLinkPresent(int linkIndex) const override;
  void hostActivate(int linkIndex) override;
  void hostRemove(int linkIndex) override;

 private:
  struct Impl;
  UiContext& ctx_;
  std::unique_ptr<Impl> d_;
};

}  // namespace sbd::ui
