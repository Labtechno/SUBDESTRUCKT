#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "ui/FocusVisible.h"

namespace sbd::ui {

// Dedicated route switch: an ordinary accessible toggle button, never a modulation destination.
// The two positions are static. Only the tiny witness lamp changes colour.
class RouteLever final : public juce::Button {
 public:
  explicit RouteLever(const juce::String& name) : juce::Button(name) {
    setClickingTogglesState(true);
    setWantsKeyboardFocus(true);
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
    setTitle(name);
    setDescription("Connection switch. Space toggles ON or OFF; depth and modulation are retained.");
  }

  void paintButton(juce::Graphics& g, bool hover, bool down) override {
    const auto b = getLocalBounds().toFloat().reduced(1.f);
    const bool on = getToggleState();
    const float alpha = isEnabled() ? 1.f : .43f;
    const auto colour = [alpha](juce::Colour c) { return c.withMultipliedAlpha(alpha); };
    const float radius = std::min(b.getWidth() * .43f, b.getHeight() * .30f);
    const juce::Point<float> c(b.getCentreX(), b.getCentreY() + 1.f);
    const auto collar = juce::Rectangle<float>(radius * 2.f, radius * 2.f).withCentre(c);
    g.setColour(colour(juce::Colour(0xff6d7a83)));
    g.fillEllipse(collar.expanded(1.f).translated(0, .6f));
    g.setGradientFill({colour(juce::Colour(0xfff4f7f8)), collar.getTopLeft(),
                       colour(juce::Colour(0xff85949d)), collar.getBottomRight(), false});
    g.fillEllipse(collar);
    g.setColour(colour(juce::Colour(0xff52616d)));
    g.drawEllipse(collar.reduced(.4f), .8f);
    g.setColour(colour(juce::Colour(0xffdce4e8)));
    g.drawEllipse(collar.reduced(1.7f), .6f);
    const auto socket = collar.reduced(radius * .46f);
    g.setGradientFill({colour(juce::Colour(0xff1f2c34)), socket.getTopLeft(),
                       colour(juce::Colour(0xff697c86)), socket.getBottomRight(), false});
    g.fillEllipse(socket);

    const float tipRadius = std::max(2.f, radius * .35f);
    const auto tip = c + juce::Point<float>(on ? radius * .35f : -radius * .35f,
                                          (on ? -1.f : 1.f) * radius * .82f + (down ? .4f : 0.f));
    g.setColour(colour(juce::Colour(0xff263640)));
    g.drawLine({c.translated(.6f, .8f), tip.translated(.6f, .8f)}, tipRadius * 1.8f);
    g.setColour(colour(juce::Colour(0xffa4b2bb)));
    g.drawLine({c, tip}, tipRadius * 1.45f);
    g.setColour(colour(juce::Colour(0xfff5f8fa)));
    g.drawLine({c.translated(-.6f, -.3f), tip.translated(-.6f, -.3f)}, std::max(.8f, tipRadius * .4f));
    const auto cap = juce::Rectangle<float>(tipRadius * 2.f, tipRadius * 2.f).withCentre(tip);
    g.setGradientFill({colour(juce::Colour(0xfff9fafb)), cap.getTopLeft(),
                       colour(juce::Colour(0xff81929e)), cap.getBottomRight(), false});
    g.fillEllipse(cap);
    g.setColour(colour(juce::Colour(0xff53636e)));
    g.drawEllipse(cap, .7f);

    const juce::Point<float> lamp(c.x, b.getY() + 2.5f);
    g.setColour(colour(juce::Colour(0xff52616d)));
    g.fillEllipse(lamp.x - 2.4f, lamp.y - 2.4f, 4.8f, 4.8f);
    g.setColour(colour(on ? juce::Colour(0xffb18aff) : juce::Colour(0xffa4adb3)));
    g.fillEllipse(lamp.x - 1.65f, lamp.y - 1.65f, 3.3f, 3.3f);
    if (on && isEnabled()) {
      g.setColour(juce::Colour(0xffeee5ff));
      g.fillEllipse(lamp.x - .7f, lamp.y - 1.2f, 1.4f, 1.4f);
    }
    if ((hover && isEnabled()) || focusShown(*this, false)) {
      g.setColour(juce::Colour(0xffa77dff).withAlpha(focusShown(*this, false) ? .9f : .45f));
      g.drawRoundedRectangle(b, 3.f, 1.f);
    }
  }
};

}  // namespace sbd::ui
