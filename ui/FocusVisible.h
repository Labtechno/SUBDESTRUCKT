// SUBDESTRUCKT — UI — cadre de sélection visible au clavier seulement (R2-O, O-1k, UI-FOCUS-01).
// Décision du propriétaire du 2026-12-03 (21 h 04) : le cadre de sélection d'une commande n'apparaît qu'après une
// navigation au clavier (Tab), jamais après un clic souris ; le focus clavier lui-même reste en place après le clic
// (flèches, Entrée). État partagé par toutes les commandes : un clic souris le cache, un Tab le montre.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace sbd::ui {

namespace focusvis {
inline bool& shown() {
  static bool s = false;  // aucun cadre tant qu'aucune navigation au clavier n'a eu lieu
  return s;
}
inline void repaintFocused() {
  if (auto* f = juce::Component::getCurrentlyFocusedComponent()) f->repaint();
}
}  // namespace focusvis

// clic souris (où que ce soit dans une fenêtre JUCE du processus) : cadre caché
inline void focusNoteMouse() {
  if (!focusvis::shown()) return;
  focusvis::shown() = false;
  focusvis::repaintFocused();
}
// navigation au clavier (Tab, ou déplacement de sélection au clavier dans une table) : cadre montré
inline void focusNoteKeyboard() {
  if (focusvis::shown()) return;
  focusvis::shown() = true;
  focusvis::repaintFocused();
}
// à la place de hasKeyboardFocus pour PEINDRE le cadre de sélection (jamais pour décider du comportement)
inline bool focusShown(const juce::Component& c, bool trueIfChildIsFocused = false) {
  return focusvis::shown() && c.hasKeyboardFocus(trueIfChildIsFocused);
}

// Branchement : un objet par éditeur ; écoute globale de la souris (Desktop) et touches non consommées de l'éditeur (Tab
// arrive à l'éditeur avant que JUCE ne déplace le focus).
class FocusVisibility : public juce::MouseListener, public juce::KeyListener {
 public:
  explicit FocusVisibility(juce::Component& top) : top_(&top) {
    juce::Desktop::getInstance().addGlobalMouseListener(this);
    top.addKeyListener(this);
  }
  ~FocusVisibility() override {
    juce::Desktop::getInstance().removeGlobalMouseListener(this);
    if (top_ != nullptr) top_->removeKeyListener(this);
  }
  void mouseDown(const juce::MouseEvent&) override { focusNoteMouse(); }
  bool keyPressed(const juce::KeyPress& k, juce::Component*) override {
    if (k.getKeyCode() == juce::KeyPress::tabKey) focusNoteKeyboard();
    return false;  // jamais consommée : JUCE déplace ensuite le focus comme avant
  }

 private:
  juce::Component::SafePointer<juce::Component> top_;
};

}  // namespace sbd::ui
