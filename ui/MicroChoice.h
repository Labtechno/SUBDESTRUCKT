// SUBDESTRUCKT — sélecteur compact NEXUS Micro (R2-K), partagé par la nouvelle PERFORMANCE et le nouveau SOUND DESIGN
// (R2-M) ; R2-M : accepte aussi un interrupteur du registre (Bool : OFF / ON), même gabarit.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>

#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/day/DayStyle.h"
#include "ui/MechanicalSelector.h"
#include "ui/r2/Labels.h"
#include "ui/r2/R2Style.h"

namespace sbd::ui {

// Sélecteur compact d'un paramètre à choix, dans une cellule NEXUS Micro (64 x 74) : libellé, option courante, liste au
// clic. Composant NOUVEAU du lot (maquette n° 8 : « forme d'un LFO en petit sélecteur ») ; un geste hôte complet par choix.
class MicroChoice : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  MicroChoice(UiContext& c, ParamId id, juce::String caption, juce::Colour accent)
      : BoundControl(c), id_(id), caption_(nomenclatureCaption(id, "MICRO CHOICE", caption)), accent_(accent), link_(c.proc, id, [this] { mechanicalBrowse_ = -1; repaint(); }) {
    if (paramSpec(id).type == ParamType::Bool) {  // R2-M : interrupteur du registre dans le même gabarit (OFF / ON)
      options_.add("OFF");
      options_.add("ON");
    } else {
      const int n = std::max(1, choiceCount(id));
      for (int k = 0; k < n; ++k) options_.add(nomenclatureCaption(id, "SYNAPTIC TRACK", juce::String(choiceLabel(id, k)), k));
    }
    mechanicalModel_ = mechanical::makeModel(options_, id);
    const auto& s = paramSpec(id);
    setTitle(s.name);
    setHelpText(s.stableId);
    setTooltip(juce::String(s.name) + "\n" + s.stableId);
    setWantsKeyboardFocus(true);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
  }
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override { if (isEnabled()) { mechanicalBrowse_ = -1; link_.complete(base); repaint(); } }
  float shownBase() const override { return link_.base(); }
  const char* labelFamily() const override { return "MICRO CHOICE"; }
  juce::String labelShown() const override { return caption_; }
  // interrupteur (R2-M) : OFF / ON sont des états, comme sur une NEURAL CELL, pas des options du registre (un Bool n'en a
  // aucune : choiceCount = 0) ; un choix montre exactement les options du registre (P1-APPLY, nombre d'options)
  juce::StringArray optionsShown() const override { return paramSpec(id_).type == ParamType::Bool ? juce::StringArray() : options_; }
  int index() const { return juce::jlimit(0, options_.size() - 1, static_cast<int>(link_.base() + 0.5f)); }
  juce::String shownOption() const { return options_[index()]; }  // option peinte (accessibilité, AX-01)
  juce::Rectangle<float> box() const { return juce::Rectangle<float>(1.0f, 24.0f, static_cast<float>(getWidth()) - 2.0f, 26.0f); }
  juce::Rectangle<float> textBox() const { return box().reduced(2.0f, 1.0f); }
  bool mechanicalMode() const { return mechanical::enabled(*this); }
  int mechanicalIndex() const { return mechanicalBrowse_ >= 0 ? mechanicalBrowse_ : index(); }
  int mechanicalGroupCount() const { return mechanical::levels(mechanicalModel_, mechanicalIndex()) > 1 ? mechanical::positionCount(mechanicalModel_, mechanicalIndex(), 0) : 0; }
  int mechanicalPositionCount() const { return mechanical::positionCount(mechanicalModel_, mechanicalIndex(), mechanical::levels(mechanicalModel_, mechanicalIndex()) - 1); }
  juce::Rectangle<float> mechanicalGroupBox(int k) const { return mechanical::positionBox(getLocalBounds().toFloat(), mechanicalModel_, mechanicalIndex(), 0, k); }
  juce::Rectangle<float> mechanicalPositionBox(int k) const { return mechanical::positionBox(getLocalBounds().toFloat(), mechanicalModel_, mechanicalIndex(), mechanical::levels(mechanicalModel_, mechanicalIndex()) - 1, k); }
  bool textFits() const override {
    // option : une ligne, sinon deux lignes coupées à l'espace (règle du Design System pour les libellés, fittedText)
    const auto f = uiFont(9.5f, true);
    for (const auto& o : options_)
      if (!sbd::r2::draw::fitsText(f, o, textBox().getWidth(), true)) return false;
    return juce::GlyphArrangement::getStringWidth(uiFont(10.0f), caption_) <= static_cast<float>(getWidth()) - 2.0f;
  }
  void paint(juce::Graphics& g) override {
    if (mechanicalMode()) {
      mechanical::paint(g, getLocalBounds().toFloat(), mechanicalModel_, options_, caption_, mechanicalIndex(), day::accent(accent_), isEnabled(), focusShown(*this, false), isMouseOver(), shownOption());
      return;
    }
    if (day::active(*this) && day::workflow(*this)) {
      auto b=getLocalBounds().toFloat().reduced(2);
      day::painter().text(g,b.removeFromTop(getHeight()<50?13.f:19.f),caption_,getHeight()<50?10.5f:12.f,day::graphite,day::Face::label);
      b.removeFromTop(3);
      auto key=b.withHeight(std::min(34.f,b.getHeight()));
      day::painter().key(g,key,options_[index()],day::state(!isEnabled(),isMouseButtonDown(),isMouseOver(),sbd::ui::focusShown(*this,false)),day::accent(accent_));
      return;
    }
    if (day::active(*this)) {
      day::painter().choice(g,getLocalBounds().toFloat(),caption_,options_[index()],day::accent(accent_),
          day::state(!isEnabled(),isMouseButtonDown(),isMouseOver(),sbd::ui::focusShown(*this,false)));
      return;
    }
    g.setColour(tok::text);
    g.setFont(uiFont(10.0f));
    g.drawText(caption_, getLocalBounds().removeFromTop(16), juce::Justification::centred, false);
    const auto b = box();
    g.setColour(tok::carbon);
    g.fillRoundedRectangle(b, 3.0f);
    g.setColour(sbd::ui::focusShown(*this, false) ? tok::focus : accent_.withAlpha(0.85f));
    g.drawRoundedRectangle(b.reduced(0.5f), 3.0f, 1.2f);
    sbd::r2::draw::fittedText(g, options_[index()], textBox(), uiFont(9.5f, true), tok::text, juce::Justification::centred, true);
    juce::Path tri;  // repère de liste
    const float cx = static_cast<float>(getWidth()) * 0.5f, y = b.getBottom() + 8.0f;
    tri.addTriangle(cx - 4.0f, y, cx + 4.0f, y, cx, y + 5.0f);
    g.setColour(tok::textDim);
    g.fillPath(tri);
  }
  // liste des options : clic (gauche ou droit), Entrée, Espace, Maj + F10 (même fonction, AX-MENU)
  void openList() {
    if (!isEnabled()) return;
    if (mechanicalMode()) { grabKeyboardFocus(); return; }
    if (ctx_.select) ctx_.select(id_);
    juce::PopupMenu m;
    for (int k = 0; k < options_.size(); ++k) m.addItem(k + 1, options_[k], true, k == index());
    juce::Component::SafePointer<MicroChoice> self(this);
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this), [self](int r) {
      if (self != nullptr && r > 0) self->link_.complete(static_cast<float>(r - 1));
    });
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if (!isEnabled()) return;
    grabKeyboardFocus();
    if (mechanicalMode()) {
      if (ctx_.select) ctx_.select(id_);
      if (!e.mods.isPopupMenu()) {
        const auto hit = mechanical::hitInfo(getLocalBounds().toFloat(), mechanicalModel_, mechanicalIndex(), e.position);
        if (hit.value >= 0) {
          if (hit.leaf) userSet(static_cast<float>(hit.value));
          else { mechanicalBrowse_ = hit.value; repaint(); }
        }
      }
      return;
    }
    openList();
  }
  void mouseMove(const juce::MouseEvent& e) override {
    if (!mechanicalMode()) return;
    const auto hovered = mechanical::hoverLabel(getLocalBounds().toFloat(), mechanicalModel_, mechanicalIndex(), e.position);
    setTooltip(juce::String(paramSpec(id_).name) + "\n" + (hovered.isNotEmpty() ? hovered : shownOption()) + "\n" + paramSpec(id_).stableId);
  }
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& w) override {
    if (!isEnabled() || !mechanicalMode() || w.deltaY == 0.f) return;
    userSet(static_cast<float>(juce::jlimit(0, options_.size()-1, index() + (w.deltaY > 0.f ? 1 : -1))));
  }
  // clavier : mêmes touches que SYNAPTIC TRACK (AX-03)
  bool keyPressed(const juce::KeyPress& k) override {
    if (!isEnabled()) return false;
    const int n = options_.size(), code = k.getKeyCode();
    if (code == juce::KeyPress::upKey || code == juce::KeyPress::leftKey) return link_.complete(static_cast<float>(std::max(0, index() - 1))), true;
    if (code == juce::KeyPress::downKey || code == juce::KeyPress::rightKey) return link_.complete(static_cast<float>(std::min(n - 1, index() + 1))), true;
    if (code == juce::KeyPress::homeKey) return link_.complete(0.0f), true;
    if (code == juce::KeyPress::endKey) return link_.complete(static_cast<float>(n - 1)), true;
    if (code == juce::KeyPress::returnKey || code == juce::KeyPress::spaceKey) {
      if (mechanicalMode()) userSet(static_cast<float>((index() + 1) % n)); else openList();
      return true;
    }
    if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return openList(), true;
    if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return link_.complete(paramSpec(id_).defaultValue), true;
    return false;
  }
  // accessibilité : liste déroulante, valeur = option affichée (modifiable par son nom)
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    struct Value : juce::AccessibilityTextValueInterface {
      explicit Value(MicroChoice& c) : c_(c) {}
      bool isReadOnly() const override { return !c_.isEnabled(); }
      juce::String getCurrentValueAsString() const override { return c_.shownOption(); }
      void setValueAsString(const juce::String& v) override {
        const int k = c_.options_.indexOf(v, true);
        if (k >= 0 && c_.isEnabled()) c_.userSet(static_cast<float>(k));
      }
      MicroChoice& c_;
    };
    return std::make_unique<juce::AccessibilityHandler>(*this, mechanicalMode() ? juce::AccessibilityRole::slider : juce::AccessibilityRole::comboBox, juce::AccessibilityActions().addAction(
                                                                                                        juce::AccessibilityActionType::press, [this] { if (mechanicalMode()) userSet(static_cast<float>((index()+1)%options_.size())); else openList(); }),
                                                        juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
  }
  void mouseEnter(const juce::MouseEvent&) override { if (day::active(*this)) repaint(); }
  void mouseExit(const juce::MouseEvent&) override { if (day::active(*this)) repaint(); }
  void focusGained(FocusChangeType) override { repaint(); }
  void focusLost(FocusChangeType) override { repaint(); }

 private:
  ParamId id_;
  juce::String caption_;
  juce::Colour accent_;
  juce::StringArray options_;
  mechanical::Model mechanicalModel_;
  int mechanicalBrowse_ = -1;
  ParamLink link_;
};

}  // namespace sbd::ui
