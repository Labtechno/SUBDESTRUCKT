#pragma once
#include <juce_graphics/juce_graphics.h>
#include <array>
#include <vector>

namespace day
{
using Rect = juce::Rectangle<float>;
using Graphics = juce::Graphics;
using Colour = juce::Colour;
using String = juce::String;

enum class State { rest, hover, pressed, modulated, inactive, disabled, focus };
enum class DialStyle { standard, tensor };
inline const Colour tensorArc{0xffd5e6f0};
enum class Face { label, title, bold };
inline const Colour graphite{0xff202c36}, ceramic{0xffdce2e6}, titanium{0xffa2afba}, smoke{0xff3e4e5b},
                    cyan{0xff00d9cf}, orange{0xffff8a32}, violet{0xffa88aff}, modulation{0xffff00d4};

class Paint
{
public:
    explicit Paint(const juce::File& fonts);
    Paint(juce::Typeface::Ptr labels, juce::Typeface::Ptr titles, juce::Typeface::Ptr heavy, bool prepareMaterials = false);
    juce::Font font(float em, Face = Face::label, float tracking = 0.025f) const;
    void dial(Graphics&, juce::Point<float>, float radius, float faceRadius, float norm, float zero,
              Colour, State, DialStyle = DialStyle::standard) const;
    void bezel(Graphics&, Rect) const;
    const juce::Image& grainTile() const { return texture; }
    void text(Graphics&, Rect, const String&, float em, Colour, Face = Face::label,
              juce::Justification = juce::Justification::centred, float tracking = 0.025f) const;
    void panel(Graphics&, Rect, const String&, Colour) const;
    void value(Graphics&, Rect, const String&, bool dim = false) const;
    void knob(Graphics&, Rect, const String& label, const String& reading, float norm, Colour,
              State = State::rest, bool bipolar = false, bool fixedOnly = false) const;
    void indicator(Graphics&, Rect, const String& reading, float norm, Colour, State, bool bipolar) const;
    void key(Graphics&, Rect, const String&, State = State::rest, Colour accent = {}, bool toggle = false, bool on = false, const String& toggleText = {}) const;
    void choice(Graphics&, Rect, const String& label, const String& option, Colour, State = State::rest) const;
    void field(Graphics&, Rect, const String&, const String& counter = {}, Colour = {}, State = State::rest) const;
    void tabs(Graphics&, Rect, const juce::StringArray&, int selected) const;
    void screen(Graphics&, Rect, const String& title, Colour, bool xy = false) const;
    void xyPosition(Graphics&, Rect, float norm) const;
private:
    void dialShell(Graphics&, juce::Point<float>, float radius, float faceRadius, State) const;
    struct DialTile {
        float scale, radius, logicalSize;
        State state;
        juce::Image image;
    };
    juce::Typeface::Ptr inter, exo, bold;
    juce::Image texture;
    std::array<juce::Image, 10> scaledGrain;
    std::vector<DialTile> dialTiles;
    std::array<juce::Image,9> panelShadowTiles;
    void paintPanelShadow(Graphics&, Rect) const;
};
}
