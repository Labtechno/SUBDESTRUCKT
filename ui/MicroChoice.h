// SUBDESTRUCKT — sélecteur compact NEXUS Micro (R2-K), partagé par la nouvelle PERFORMANCE et le nouveau SOUND DESIGN
// (R2-M) ; R2-M : accepte aussi un interrupteur du registre (Bool : OFF / ON), même gabarit.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>

#include "core/Parameters.h"
#include "ui/Components.h"
#include "ui/day/DayStyle.h"
#include "ui/r2/Labels.h"
#include "ui/r2/R2Style.h"

namespace sbd::ui {

// Sélecteur compact d'un paramètre à choix, dans une cellule NEXUS Micro (64 x 74) : libellé, option courante, liste au
// clic. Composant NOUVEAU du lot (maquette n° 8 : « forme d'un LFO en petit sélecteur ») ; un geste hôte complet par choix.
class MicroChoice : public juce::Component, public juce::SettableTooltipClient, public BoundControl {
 public:
  MicroChoice(UiContext& c, ParamId id, juce::String caption, juce::Colour accent)
      : BoundControl(c), id_(id), caption_(nomenclatureCaption(id, "MICRO CHOICE", caption)), accent_(accent), link_(c.proc, id, [this] { repaint(); }) {
    if (paramSpec(id).type == ParamType::Bool) {  // R2-M : interrupteur du registre dans le même gabarit (OFF / ON)
      options_.add("OFF");
      options_.add("ON");
    } else {
      const int n = std::max(1, choiceCount(id));
      for (int k = 0; k < n; ++k) options_.add(nomenclatureCaption(id, "SYNAPTIC TRACK", juce::String(choiceLabel(id, k)), k));
    }
    const auto& s = paramSpec(id);
    setTitle(s.name);
    setHelpText(s.stableId);
    setTooltip(juce::String(s.name) + "\n" + s.stableId);
    setWantsKeyboardFocus(true);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
  }
  ParamId boundId() const override { return id_; }
  juce::Component& asComponent() override { return *this; }
  void userSet(float base) override {
    if (link_.isTensor() && (!isEnabled() || link_.pending())) return;
    link_.complete(base);
  }
  float shownBase() const override { return link_.base(); }
  const char* labelFamily() const override { return "MICRO CHOICE"; }
  juce::String labelShown() const override { return caption_; }
  // interrupteur (R2-M) : OFF / ON sont des états, comme sur une NEURAL CELL, pas des options du registre (un Bool n'en a
  // aucune : choiceCount = 0) ; un choix montre exactement les options du registre (P1-APPLY, nombre d'options)
  juce::StringArray optionsShown() const override { return paramSpec(id_).type == ParamType::Bool ? juce::StringArray() : options_; }
  int index() const { return juce::jlimit(0, options_.size() - 1, static_cast<int>(link_.base() + 0.5f)); }
  juce::String shownOption() const { return options_[index()]; }  // option peinte (accessibilité, AX-01)
  juce::String fullOption() const { return juce::String(choiceLabel(id_, index())); }
  juce::String getTooltip() override {
    if (link_.isTensor()) return juce::String(paramSpec(id_).name) + juce::newLine + fullOption();
    return juce::SettableTooltipClient::getTooltip();
  }
  juce::Rectangle<float> box() const {
    if (link_.isTensor()) {
      auto r = getLocalBounds().toFloat().reduced(2);
      if (getHeight() >= 42) r.removeFromTop(15);
      return r.withSizeKeepingCentre(r.getWidth(), std::min(r.getHeight(), 35.f));
    }
    return juce::Rectangle<float>(1.0f, 24.0f, static_cast<float>(getWidth()) - 2.0f, 26.0f);
  }
  juce::Rectangle<float> textBox() const {
    return link_.isTensor() ? box().withTrimmedLeft(9).withTrimmedRight(18) : box().reduced(2.0f, 1.0f);
  }
  bool textFits() const override {
    if (link_.isTensor()) {
      const auto& paint = day::painter();
      if (getHeight() >= 42 && juce::GlyphArrangement::getStringWidth(paint.font(9.6f), caption_) > getWidth()) return false;
      const auto line = paint.font(10.f);
      const auto width = textBox().getWidth();
      for (const auto& option : options_) {
        if (juce::GlyphArrangement::getStringWidth(paint.font(11.f), option) <= width) continue;
        if (!option.containsChar(' ') || box().getHeight() < 26 ||
            juce::GlyphArrangement::getStringWidth(line, option.upToLastOccurrenceOf(" ", false, false)) > width ||
            juce::GlyphArrangement::getStringWidth(line, option.fromLastOccurrenceOf(" ", false, false)) > width) return false;
      }
      return textBox().getHeight() >= 13;
    }
    // option : une ligne, sinon deux lignes coupées à l'espace (règle du Design System pour les libellés, fittedText)
    const auto f = uiFont(9.5f, true);
    for (const auto& o : options_)
      if (!sbd::r2::draw::fitsText(f, o, textBox().getWidth(), true)) return false;
    return juce::GlyphArrangement::getStringWidth(uiFont(10.0f), caption_) <= static_cast<float>(getWidth()) - 2.0f;
  }
  void paint(juce::Graphics& g) override {
    if (link_.isTensor()) {
      const auto& paint = day::painter();
      if (getHeight() >= 42)
        paint.text(g, getLocalBounds().toFloat().withHeight(16.f), caption_, 9.6f, day::smoke);
      const auto field = box();
      const auto state = day::state(!isEnabled(), link_.pending(), isMouseOver(), sbd::ui::focusShown(*this, false));
      const auto option = shownOption();
      if (option.containsChar(' ') && field.getHeight() >= 26 &&
          juce::GlyphArrangement::getStringWidth(paint.font(11.f), option) > textBox().getWidth()) {
        paint.field(g, field, {}, {}, {}, state);
        auto text = textBox();
        const auto top = text.removeFromTop(text.getHeight() * .5f);
        paint.text(g, top, option.upToLastOccurrenceOf(" ", false, false), 10.f, day::graphite);
        paint.text(g, text, option.fromLastOccurrenceOf(" ", false, false), 10.f, day::graphite);
      } else {
        paint.field(g, field, option, {}, {}, state);
      }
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
    if (link_.isTensor()) {
      if (!isEnabled() || link_.pending()) return;
      link_.begin();
      if (!link_.pending()) return;
      const auto ticket = ++ticket_;
      juce::Component::SafePointer<MicroChoice> self(this);
      if (ctx_.select) ctx_.select(id_);
      if (!self || !link_.pending()) return;
      juce::PopupMenu menu;
      for (int k = 0; k < options_.size(); ++k)
        menu.addItem(k + 1, juce::String(choiceLabel(id_, k)), true, k == index());
      const auto options = juce::PopupMenu::Options().withTargetComponent(this).withDeletionCheck(*this);
      menu.showMenuAsync(options, [self, ticket](int result) {
        if (!self || ticket != self->ticket_ || !self->link_.pending()) return;
        if (result > 0 && result <= self->options_.size() && self->isEnabled())
          self->link_.complete(static_cast<float>(result - 1));
        else self->cancelGesture();
        if (self) self->repaint();
      });
      repaint();
      return;
    }
    if (ctx_.select) ctx_.select(id_);
    juce::PopupMenu m;
    for (int k = 0; k < options_.size(); ++k) m.addItem(k + 1, options_[k], true, k == index());
    juce::Component::SafePointer<MicroChoice> self(this);
    m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this), [self](int r) {
      if (self != nullptr && r > 0) self->link_.complete(static_cast<float>(r - 1));
    });
  }
  void cancelGesture() {
    if (!link_.pending()) return;
    ++ticket_;  // un ancien rappel JUCE ne valide pas une liste rouverte
    link_.cancel();
    repaint();
  }
  void visibilityChanged() override { if (link_.isTensor() && !isVisible()) cancelGesture(); }
  void mouseDown(const juce::MouseEvent&) override {
    grabKeyboardFocus();
    openList();
  }
  // clavier : mêmes touches que SYNAPTIC TRACK (AX-03)
  bool keyPressed(const juce::KeyPress& k) override {
    const int n = options_.size(), code = k.getKeyCode();
    if (link_.pending()) {
      if (code == juce::KeyPress::escapeKey) return cancelGesture(), true;
      return false;
    }
    if (code == juce::KeyPress::upKey || code == juce::KeyPress::leftKey) return link_.complete(static_cast<float>(std::max(0, index() - 1))), true;
    if (code == juce::KeyPress::downKey || code == juce::KeyPress::rightKey) return link_.complete(static_cast<float>(std::min(n - 1, index() + 1))), true;
    if (code == juce::KeyPress::homeKey) return link_.complete(0.0f), true;
    if (code == juce::KeyPress::endKey) return link_.complete(static_cast<float>(n - 1)), true;
    if (code == juce::KeyPress::returnKey || code == juce::KeyPress::spaceKey) return openList(), true;
    if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return openList(), true;
    if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return link_.complete(paramSpec(id_).defaultValue), true;
    return false;
  }
  // accessibilité : liste déroulante, valeur = option affichée (modifiable par son nom)
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override {
    struct Value : juce::AccessibilityTextValueInterface {
      explicit Value(MicroChoice& c) : c_(c) {}
      bool isReadOnly() const override { return false; }
      juce::String getCurrentValueAsString() const override { return c_.shownOption(); }
      void setValueAsString(const juce::String& v) override {
        const int k = c_.options_.indexOf(v, true);
        if (k >= 0) c_.userSet(static_cast<float>(k));
      }
      MicroChoice& c_;
    };
    return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::comboBox, juce::AccessibilityActions().addAction(
                                                                                                        juce::AccessibilityActionType::press, [this] { openList(); }),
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
  ParamLink link_;
  std::uint64_t ticket_ = 0;
};

}  // namespace sbd::ui
