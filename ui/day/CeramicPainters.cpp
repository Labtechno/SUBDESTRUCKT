#include "CeramicPainters.h"
#include <cmath>
#include <stdexcept>

namespace day
{
namespace
{
const auto white = juce::Colours::white;
using Point = juce::Point<float>;
constexpr float dialRadius = 15.5f;
constexpr std::array<int,10> grainSizes{48,64,80,96,120,128,144,160,192,256};
Colour rgb(juce::uint32 hex) { return Colour(0xff000000u | hex); }

juce::Typeface::Ptr loadFont(const juce::File& directory, const char* name)
{
    juce::MemoryBlock data;
    if (directory.getChildFile(name).loadFileAsData(data))
        if (auto font = juce::Typeface::createSystemTypefaceFor(data.getData(), data.getSize()))
            return font;
    throw std::runtime_error(std::string("Police introuvable ou invalide : ") + name);
}

void gradient(Graphics& g, Rect b, Colour top, Colour bottom, Colour middle = {})
{
    juce::ColourGradient fill(top, b.getTopLeft(), bottom, b.getBottomLeft(), false);
    if (!middle.isTransparent()) fill.addColour(0.5, middle);
    g.setGradientFill(fill);
}

juce::Path bevel(Rect b, float cut)
{
    const auto x = b.getX(), y = b.getY(), r = b.getRight(), d = b.getBottom();
    juce::Path p;
    p.startNewSubPath(x + cut, y);
    p.lineTo(r, y); p.lineTo(r, d - cut); p.lineTo(r - cut, d);
    p.lineTo(x, d); p.lineTo(x, y + cut); p.closeSubPath();
    return p;
}

void drawShadow(Graphics& g, const juce::Path& p, Colour colour, int radius, juce::Point<int> offset)
{
    // Éviter que le rendu transformé du masque flou parcoure toute la surface.
    // La marge couvre l'intégralité du masque JUCE, y compris le lissage.
    const auto area = (p.getBounds().getSmallestIntegerContainer() + offset).expanded(radius + 2);
    Graphics::ScopedSaveState restore(g);
    if (g.reduceClipRegion(area))
        juce::DropShadow(colour, radius, offset).drawForPath(g, p);
}

void edge(Graphics& g, const juce::Path& p, Colour colour, float width = 0.8f)
{
    g.setColour(colour);
    g.strokePath(p, juce::PathStrokeType(width));
}

void line(Graphics& g, Point a, Point b, float width, Colour c)
{
    g.setColour(c);
    g.drawLine({a, b}, width);
}

void circle(Graphics& g, Point p, float r)
{
    g.fillEllipse(p.x - r, p.y - r, 2 * r, 2 * r);
}

float angle(float norm) { return juce::degreesToRadians(-135.0f + 270.0f * norm); }

void arc(Graphics& g, Point p, float r, float start, float end, float width)
{
    if (std::abs(start - end) < 0.001f) return;
    juce::Path path;
    path.addCentredArc(p.x, p.y, r, r, 0, angle(std::min(start, end)), angle(std::max(start, end)), true);
    g.strokePath(path, {width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded});
}

void chevron(Graphics& g, Point centre)
{
    juce::Path p;
    p.startNewSubPath(centre.translated(-3, -1.35f)); p.lineTo(centre.translated(0, 1.65f));
    p.lineTo(centre.translated(3, -1.35f));
    edge(g, p, graphite.withAlpha(0.8f), 1.3f);
}

Rect withTopHeight(Rect b, float dy, float h) { return b.translated(0, dy).withHeight(h); }
Rect xyGrid(Rect b) { return b.reduced(24, 0).withTrimmedTop(47).withTrimmedBottom(40); }

juce::Image materialForDisplay(const juce::Image& image)
{
    // CoreGraphics doit recréer et copier un CGImage à chaque dessin d'une
    // SoftwareImageType. Une image native immuable garde ce CGImage en cache.
    // Le peintre crée toujours les pixels avec le même rasteriseur logiciel.
#if JUCE_MAC
    return juce::NativeImageType{}.convert(image);
#else
    return image;
#endif
}
}

Paint::Paint(const juce::File& fonts)
    : Paint(loadFont(fonts, "Inter-SemiBold.ttf"), loadFont(fonts, "Exo2-wght.ttf"), loadFont(fonts, "Inter-Bold.ttf"))
{
}

Paint::Paint(juce::Typeface::Ptr labels, juce::Typeface::Ptr titles, juce::Typeface::Ptr heavy, bool prepareMaterials)
    : inter(std::move(labels)), exo(std::move(titles)), bold(std::move(heavy)),
      texture(juce::Image::ARGB, 64, 64, true, juce::SoftwareImageType{})
{
    juce::Random random(4);
    {
        juce::Image::BitmapData pixels(texture, juce::Image::BitmapData::writeOnly);
        for (int y = 0; y < pixels.height; ++y)
            for (int x = 0; x < pixels.width; ++x)
                pixels.setPixelColour(x, y, (random.nextBool() ? white : graphite).withAlpha(juce::uint8(random.nextInt(4))));
    }
    if (prepareMaterials)
    {
        for (size_t i=0;i<grainSizes.size();++i)
            scaledGrain[i] = materialForDisplay(texture.rescaled(grainSizes[i],grainSizes[i],juce::Graphics::mediumResamplingQuality));
        // Le flou d'une plaque biseautée est constant le long des quatre côtés.
        // Les huit morceaux du bord sont dérivés d'un masque du peintre original.
        juce::Image panelShadow(juce::Image::ARGB,96,96,true,juce::SoftwareImageType{});
        {
            Graphics g(panelShadow);
            drawShadow(g,bevel({8,8,80,80},11),graphite.withAlpha(0.20f),5,{1,2});
        }
        constexpr int cuts[4]={0,24,72,96};
        for (int j=0;j<3;++j)
            for (int i=0;i<3;++i)
                if (i!=1 || j!=1)
                    panelShadowTiles[static_cast<size_t>(j*3+i)] =
                        materialForDisplay(panelShadow.getClippedImage({cuts[i],cuts[j],cuts[i+1]-cuts[i],cuts[j+1]-cuts[j]}));
        // Corps des deux gabarits Micro de PERFORMANCE, immuables et partagés.
        // Une grosse plaque ou une valeur de paramètre n'entre jamais dans ce cache.
        for (float scale : {0.75f,1.0f,1.25f,1.5f,2.0f,2.5f,3.0f})
            for (float radius : {14.5f,15.5f})
                for (auto state : {State::rest,State::hover,State::pressed,State::inactive,State::disabled})
                {
                    constexpr float logicalSize=40.0f;
                    const auto size=juce::roundToInt(logicalSize*scale);
                    juce::Image image(juce::Image::ARGB,size,size,true,juce::SoftwareImageType{});
                    {
                        Graphics g(image);
                        g.addTransform(juce::AffineTransform::scale(scale));
                        dialShell(g,{logicalSize/2,logicalSize/2},radius,radius-4.5f,state);
                    }
                    dialTiles.push_back({scale,radius,logicalSize,state,materialForDisplay(image)});
                }
        texture=materialForDisplay(texture);
    }
}

juce::Font Paint::font(float em, Face face, float tracking) const
{
    auto opts = juce::FontOptions(face == Face::title ? exo : face == Face::bold ? bold : inter)
                    .withPointHeight(em).withKerningFactor(tracking).withFeatureEnabled("tnum");
    if (face == Face::title) opts = opts.withVariableSetting({"wght", 600});
    return juce::Font(opts);
}

void Paint::text(Graphics& g, Rect b, const String& s, float em, Colour colour, Face face,
                 juce::Justification alignment, float tracking) const
{
    if (s.isEmpty() || b.isEmpty()) return;
    auto font = this->font(em, face, tracking);
    const auto width = juce::GlyphArrangement::getStringWidth(font, s);
    if (width > b.getWidth()) font.setHorizontalScale(b.getWidth() / width);
    g.setFont(font); g.setColour(colour);
    g.drawText(s, b, alignment, false);
}

void Paint::paintPanelShadow(Graphics& g, Rect b) const
{
    if (!panelShadowTiles[0].isValid() || b.getWidth()<40 || b.getHeight()<40)
    {
        drawShadow(g,bevel(b,11),graphite.withAlpha(0.20f),5,{1,2});
        return;
    }
    constexpr int margin=8, corner=24;
    const auto dest=b.expanded(float(margin));
    // Les tuiles d'angle conservent leur géométrie, les côtés étirent seulement
    // la zone constante du flou. Le milieu sera couvert par la plaque.
    const float x[4]={dest.getX(),dest.getX()+corner,dest.getRight()-corner,dest.getRight()};
    const float y[4]={dest.getY(),dest.getY()+corner,dest.getBottom()-corner,dest.getBottom()};
    for (int j=0;j<3;++j)
        for (int i=0;i<3;++i)
        {
            if (i==1 && j==1) continue;
            const auto& tile=panelShadowTiles[static_cast<size_t>(j*3+i)];
            const Rect box(x[i],y[j],x[i+1]-x[i],y[j+1]-y[j]);
            Graphics::ScopedSaveState restore(g);
            if (g.reduceClipRegion(box.getSmallestIntegerContainer()))
                g.drawImage(tile,box);
        }
}

void Paint::panel(Graphics& g, Rect b, const String& title, Colour accent) const
{
    const auto frame = bevel(b, 11), plate = bevel(b.reduced(3.5f), 8.8f);
    paintPanelShadow(g,b);
    gradient(g, b, rgb(0xc3ccd4), rgb(0xb4bec7), titanium);
    if (panelShadowTiles[0].isValid() && b.getWidth()>40 && b.getHeight()>40)
    {
        // Zone opaque qui sera recouverte par la plaque : ne colorer que le bord.
        auto visible = frame;
        visible.addPath(bevel(b.reduced(5.5f),7.8f));
        visible.setUsingNonZeroWinding(false);
        g.fillPath(visible);
    }
    else g.fillPath(frame);
    edge(g, frame, graphite.withAlpha(0.40f));
    gradient(g,b,rgb(0xe9edf0),rgb(0xd2d9de),ceramic);
    g.fillPath(plate);
    // Échantillonner le grain une fois à la densité physique, puis répéter le motif.
    const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
    const int size = juce::roundToInt(scale*64);
    const auto it = std::find(grainSizes.begin(),grainSizes.end(),size);
    if (it != grainSizes.end() && std::abs(size-scale*64) < 0.01f
        && scaledGrain[static_cast<size_t>(it-grainSizes.begin())].isValid())
        g.setFillType(juce::FillType(scaledGrain[static_cast<size_t>(it-grainSizes.begin())],juce::AffineTransform::scale(64.0f/size)));
    else
        g.setTiledImageFill(texture, 0, 0, 1.0f);
    g.fillPath(plate);
    edge(g, plate, graphite.withAlpha(0.3f)); edge(g, bevel(b.reduced(4.5f), 8.3f), white.withAlpha(0.75f));
    const auto marker = [&](float x, float y, float w, float h, float slant, Colour c)
    {
        juce::Path m; m.addQuadrilateral(x + slant, y, x + w, y, x + w - slant, y + h, x, y + h);
        g.setColour(c); g.fillPath(m);
    };
    marker(b.getX()+12, b.getY()+10, 16, 11, 4.6f, smoke);
    marker(b.getX()+15, b.getY()+11.7f, 10, 7.6f, 3.1f, accent);
    text(g, withTopHeight(b.withTrimmedLeft(35).withTrimmedRight(8), 6, 18),
         title.replace("  ", " "), 12.5f, graphite, Face::title, juce::Justification::centredLeft, 0.08f);
    for (int i = 0; i < 2; ++i)
        line(g, {b.getX()+11, b.getY()+26+i}, {b.getRight()-11, b.getY()+26+i}, 1,
             i == 0 ? graphite.withAlpha(0.18f) : white.withAlpha(0.85f));
}

void Paint::value(Graphics& g, Rect b, const String& s, bool dim) const
{
    gradient(g, b, graphite.withAlpha(0.38f), white.withAlpha(0.95f));
    g.fillRoundedRectangle(b.expanded(0.6f, 0.7f), 3.5f);
    gradient(g, b, rgb(0xe9eef1), rgb(0xf6f8fa)); g.fillRoundedRectangle(b, 3);
    text(g, b.reduced(1, 0), s, b.getHeight() >= 21 ? 13.f : 10.5f, graphite.withMultipliedAlpha(dim ? 0.4f : 1.0f));
}

void Paint::dialShell(Graphics& g, Point p, float r, float cap, State state) const
{
    const bool disabled = state == State::disabled, off = state == State::inactive;
    const Rect dialBounds(p.x-r-4, p.y-r-4, 2*r+8, 2*r+8);
    gradient(g, dialBounds, graphite.withAlpha(0.36f), white);
    arc(g, p, r, 0, 1, 6.4f);
    g.setColour(disabled ? rgb(0x88949e) : smoke);
    arc(g, p, r, 0, 1, 4.6f);
    if (!disabled)
    {
        juce::Path shadow;
        shadow.addEllipse(p.x-cap, p.y-cap, 2*cap, 2*cap);
        const int lift = state == State::hover ? 3 : state == State::pressed ? 1 : 2;
        drawShadow(g, shadow, graphite.withAlpha(state == State::pressed ? 0.16f : 0.30f), 2*lift, {0, lift});
    }
    gradient(g, {p.x-cap,p.y-cap,2*cap,2*cap}, rgb(0xc9d1d8), rgb(0x8794a0), titanium);
    circle(g, p, cap);
    const float inner = std::max(1.0f, cap-1.5f);
    if (off) gradient(g, {p.x-inner,p.y-inner,2*inner,2*inner}, rgb(0x6a7b89), rgb(0x55656f));
    else if (disabled) g.setColour(rgb(0xd4dade));
    else
    {
        const auto light = p.translated(-inner*0.35f, -inner*0.45f);
        juce::ColourGradient fill(state == State::hover ? white : rgb(0xf4f6f8), light,
                                  rgb(0xc3ccd3), light.translated(inner*1.7f, 0), true);
        fill.addColour(0.6, ceramic);
        g.setGradientFill(fill);
    }
    circle(g, p, inner);
    if (state == State::pressed) { g.setColour(graphite.withAlpha(0.10f)); circle(g, p, inner); }
    g.setColour(graphite.withAlpha(disabled ? 0.18f : 0.4f));
    for (float radius : {inner, cap})
        g.drawEllipse(p.x-radius,p.y-radius,2*radius,2*radius,0.6f);
}

void Paint::dial(Graphics& g, Point p, float r, float cap, float norm, float zero, Colour accent, State state,
                 DialStyle style) const
{
    const bool disabled=state==State::disabled, off=state==State::inactive;
    const auto shellState=state==State::focus || state==State::modulated ? State::rest : state;
    const float scale=g.getInternalContext().getPhysicalPixelScaleFactor();
    const auto tile=std::find_if(dialTiles.begin(),dialTiles.end(),[&](const DialTile& t) {
        return std::abs(t.scale-scale)<0.001f && std::abs(t.radius-r)<0.001f
            && std::abs(cap-(r-4.5f))<0.001f && t.state==shellState;
    });
    if (tile != dialTiles.end())
    {
        const auto side=tile->logicalSize;
        g.drawImage(tile->image,{p.x-side/2,p.y-side/2,side,side});
    }
    else dialShell(g,p,r,cap,shellState);
    if (!disabled && !off)
    {
        g.setColour(accent);
        arc(g,p,r,zero,norm,style == DialStyle::tensor ? 3.1f : 2.2f);
    }
    const float inner=std::max(1.0f,cap-1.5f);
    const float shownAngle=angle(off ? 0.0f : norm);
    line(g, p.getPointOnCircumference(inner*0.36f,shownAngle),
         p.getPointOnCircumference(inner*0.85f,shownAngle),1.8f,
         off ? ceramic : graphite.withMultipliedAlpha(disabled ? 0.35f : 1.0f));
}

void Paint::bezel(Graphics& g, Rect b) const
{
    gradient(g, b, rgb(0x8b98a4), rgb(0xd5dce1), titanium);
    g.fillRoundedRectangle(b, 6);
    const auto glass = b.reduced(3);
    g.setColour(rgb(0x455664));
    g.fillRoundedRectangle(glass, 4);
    g.setColour(rgb(0x738693));
    g.drawRoundedRectangle(glass.reduced(1.5f), 3, 1.2f);
    auto inner = glass.reduced(3);
    juce::ColourGradient reflection(white.withAlpha(0.045f), glass.getTopLeft(),
                                    white.withAlpha(0.0f), glass.getCentre(), false);
    g.setGradientFill(reflection);
    g.fillRect(inner.withHeight(inner.getHeight()*0.38f));
}

void Paint::knob(Graphics& g, Rect b, const String& label, const String& reading, float norm, Colour c,
                 State state, bool bipolar, bool fixedOnly) const
{
    Point p{b.getCentreX(), b.getY()+22};
    const bool disabled = state == State::disabled, off = state == State::inactive;
    gradient(g, withTopHeight(b, 3, 38), graphite.withAlpha(0.36f), white); arc(g, p, dialRadius, 0, 1, 6.4f);
    g.setColour(disabled ? rgb(0x88949e) : smoke); arc(g, p, dialRadius, 0, 1, 4.6f);
    constexpr float cap = 10.6f, inner = 9.1f;
    if (!disabled)
    {
        juce::Path shadow; shadow.addEllipse(p.x-cap, p.y-cap, 2*cap, 2*cap);
        const int lift = state == State::hover ? 3 : state == State::pressed ? 1 : 2;
        drawShadow(g, shadow, graphite.withAlpha(state == State::pressed ? 0.16f : 0.30f), 2*lift, {0, lift});
    }
    gradient(g, withTopHeight(b, 11, 22), rgb(0xc9d1d8), rgb(0x8794a0), titanium); circle(g, p, cap);
    if (off) gradient(g, withTopHeight(b, 13, 18), rgb(0x6a7b89), rgb(0x55656f));
    else if (disabled) g.setColour(rgb(0xd4dade));
    else
    {
        const auto light = p.translated(-3.2f, -4.1f);
        juce::ColourGradient fill(state == State::hover ? white : rgb(0xf4f6f8), light,
                                  rgb(0xc3ccd3), light.translated(15.5f, 0), true);
        fill.addColour(0.6, ceramic); g.setGradientFill(fill);
    }
    circle(g, p, inner);
    if (state == State::pressed) { g.setColour(graphite.withAlpha(0.10f)); circle(g, p, inner); }
    g.setColour(graphite.withAlpha(disabled ? 0.18f : 0.4f));
    for (float r : {inner, cap}) g.drawEllipse(p.x-r, p.y-r, 2*r, 2*r, 0.6f);
    if (state == State::focus) { g.setColour(graphite); g.drawRoundedRectangle(b.reduced(1), 4, 1.4f); }
    text(g, withTopHeight(b, 40, 16), label, 9.6f, graphite.withMultipliedAlpha(disabled ? 0.45f : 1.0f));
    value(g, withTopHeight(b.reduced(7, 0), 56.5f, 14.5f), {});
    if (!fixedOnly) indicator(g, b, reading, norm, c, state, bipolar);
}

void Paint::indicator(Graphics& g, Rect b, const String& s, float norm, Colour c, State state, bool bipolar) const
{
    Point p{b.getCentreX(), b.getY()+22};
    const bool disabled = state == State::disabled, off = state == State::inactive;
    if (!disabled && !off) { g.setColour(c); arc(g, p, dialRadius, bipolar ? 0.5f : 0, norm, 2.2f); }
    if (state == State::modulated)
    {
        g.setColour(graphite); arc(g, p, 20.7f, 0.25f, 0.8f, 1.6f);
        for (float n : {0.25f, 0.8f}) line(g, p.getPointOnCircumference(19.1f, angle(n)), p.getPointOnCircumference(22.3f, angle(n)), 1.6f, graphite);
        g.setColour(rgb(0xf2f5f7)); circle(g, p.getPointOnCircumference(dialRadius, angle(0.68f)), 1.9f);
    }
    const float shownAngle=angle(off ? 0.0f : norm);
    line(g, p.getPointOnCircumference(3.4f, shownAngle), p.getPointOnCircumference(7.7f, shownAngle), 1.8f,
         off ? ceramic : graphite.withMultipliedAlpha(disabled ? 0.35f : 1.0f));
    text(g, withTopHeight(b.reduced(8, 0), 56.5f, 14.5f), off ? "OFF" : s, 10.5f,
         graphite.withMultipliedAlpha(disabled ? 0.40f : 1.0f));
}

void Paint::key(Graphics& g, Rect b, const String& s, State state, Colour accent, bool toggle, bool on, const String& toggleText) const
{
    const bool panic = s == "PANIC", down = state == State::pressed, disabled = state == State::disabled;
    auto p = bevel(b, panic ? 5 : 3);
    if (!down && !disabled)
        drawShadow(g, p, graphite.withAlpha(0.26f), state == State::hover ? 6 : 4, {0, state == State::hover ? 3 : 2});
    if (panic) gradient(g, b, rgb(down ? 0xc91f2e : 0xee3b4a), rgb(0xc81f2e), rgb(0xe32636));
    else if (down || disabled) g.setColour(rgb(down ? 0xc9d1d7 : 0xd5dbdf));
    else gradient(g, b, state == State::hover ? white : rgb(0xf1f4f6), rgb(0xcdd5da), ceramic);
    g.fillPath(p); edge(g, p, panic ? rgb(0x7e0f1a) : graphite.withAlpha(disabled ? 0.22f : 0.38f));
    if (!disabled && !down)
        line(g, {b.getX()+6,b.getY()+1}, {b.getRight()-1,b.getY()+1}, 0.9f, white.withAlpha(panic ? 0.45f : 0.95f));
    if (state == State::focus) edge(g, bevel(b.expanded(2), 4.5f), graphite, 1.4f);
    Rect label = b.reduced(3, 0);
    if (toggle)
    {
        auto lamp = Point{b.getX()+11, b.getCentreY()};
        g.setColour(smoke); circle(g, lamp, 3.1f);
        if (on) { g.setColour(white); circle(g, lamp, 1.7f); }
        if (toggleText.isEmpty())
        {
            text(g, b.withTrimmedLeft(20).withTrimmedRight(27), s, 10.5f, graphite, Face::label, juce::Justification::centredLeft);
            text(g, b.removeFromRight(32).reduced(3, 0), on ? "ON" : "OFF", 9, on ? graphite : rgb(0x55626d));
        }
        else
        {
            const float statusWidth = juce::GlyphArrangement::getStringWidth(font(9),toggleText)+8;
            auto statusArea = b.removeFromRight(statusWidth);
            text(g, b.withTrimmedLeft(20), s, 10.5f, graphite, Face::label, juce::Justification::centredLeft);
            text(g, statusArea.reduced(3,0), toggleText,9,on ? graphite : rgb(0x55626d));
        }
        return;
    }
    if (!accent.isTransparent())
    {
        auto slot = withTopHeight(b.reduced(6, 0), b.getHeight()-5.4f, 3);
        g.setColour(smoke); g.fillRoundedRectangle(slot, 1.5f);
        if (!disabled) { g.setColour(accent); g.fillRoundedRectangle(slot.reduced(1.2f, 0.8f), 0.7f); }
        label = label.withTrimmedBottom(4);
    }
    text(g, label, s, b.getHeight() >= 34 ? 14.f : panic ? 13.f : accent.isTransparent() ? 11.f : 10.f,
         panic ? white : graphite.withMultipliedAlpha(disabled ? 0.38f : 1.0f),
         panic ? Face::bold : Face::label, juce::Justification::centred, panic ? 0.085f : 0.035f);
}

void Paint::choice(Graphics& g, Rect b, const String& label, const String& option, Colour c, State state) const
{
    text(g, withTopHeight(b, 0, 16), label, 9.6f, graphite);
    key(g, withTopHeight(b.reduced(1, 0), 24, 26), option, state, c);
    if (b.getHeight() >= 64) chevron(g, {b.getCentreX(), b.getY() + 60});
}

void Paint::field(Graphics& g, Rect b, const String& label, const String& counter, Colour accent, State state) const
{
    gradient(g, b, graphite.withAlpha(0.40f), white);
    g.fillRoundedRectangle(b.expanded(0.6f, 0.7f), 3.5f);
    g.setColour(state == State::hover ? white : rgb(0xf5f7f9)); g.fillRoundedRectangle(b, 3);
    if (!accent.isTransparent())
    {
        auto slot = b.reduced(0, 4).translated(3, 0).withWidth(3);
        g.setColour(smoke); g.fillRoundedRectangle(slot, 1.5f);
        g.setColour(accent); g.fillRoundedRectangle(slot.reduced(0.8f, 1), 0.7f);
    }
    if (state == State::focus) { g.setColour(graphite); g.drawRoundedRectangle(b.expanded(2), 5, 1.4f); }
    text(g, b.withTrimmedLeft(9).withTrimmedRight(counter.isEmpty() ? 18 : 48), label, 11, graphite, Face::label,
         juce::Justification::centredLeft);
    text(g, b.withTrimmedRight(22), counter, 9.5f, rgb(0x55626d), Face::label, juce::Justification::centredRight);
    chevron(g, {b.getRight()-11, b.getCentreY()});
}

void Paint::tabs(Graphics& g, Rect b, const juce::StringArray& names, int selected) const
{
    if (names.isEmpty()) return;
    g.setColour(rgb(0xc5cdd3)); g.fillRoundedRectangle(b, 4);
    const float w = b.getWidth() / names.size();
    for (int i = 0; i < names.size(); ++i)
    {
        auto cell = b.withX(b.getX()+i*w).withWidth(w).reduced(2);
        if (i == selected)
        {
            auto path = bevel(cell, 3);
            drawShadow(g, path, graphite.withAlpha(0.32f), 3, {0, 1});
            gradient(g, cell, white, rgb(0xe3e8ec)); g.fillPath(path); edge(g, path, graphite.withAlpha(0.45f));
            g.setColour(graphite); g.fillRoundedRectangle(withTopHeight(cell.reduced(8, 0), cell.getHeight()-4.2f, 2.4f), 1.2f);
        }
        text(g, cell.withTrimmedBottom(i == selected ? 3 : 0), names[i], 9.8f,
             graphite.withMultipliedAlpha(i == selected ? 1.0f : 0.78f), i == selected ? Face::bold : Face::label);
    }
}

void Paint::screen(Graphics& g, Rect b, const String& title, Colour accent, bool xy) const
{
    gradient(g, b, rgb(0x8b98a4), rgb(0xd5dce1), titanium); g.fillRoundedRectangle(b.expanded(3), 7);
    g.setColour(rgb(0x455664)); g.fillRoundedRectangle(b, 4);
    g.setColour(rgb(0x738693)); g.drawRoundedRectangle(b.reduced(2.5f), 3, 1.2f);
    auto inner = b.reduced(9);
    juce::ColourGradient reflection(white.withAlpha(0.045f), b.getTopLeft(),
                                    white.withAlpha(0.0f), b.getCentre(), false);
    g.setGradientFill(reflection); g.fillRect(inner.withHeight(inner.getHeight()*0.38f));
    line(g, {inner.getX(), inner.getY()+24}, {inner.getRight(), inner.getY()+24}, 0.7f, titanium.withAlpha(0.5f));
    g.setColour(accent); g.fillRect(withTopHeight(inner.translated(4, 0), 6, 8).withWidth(5));
    text(g, withTopHeight(inner.withTrimmedLeft(17), 3, 16), title, 9.6f, ceramic,
         Face::label, juce::Justification::centredLeft, 0.10f);
    if (title == "SCOPE")
    {
        auto plot = b.reduced(29, 0).withTrimmedTop(39).withTrimmedBottom(30);
        g.setColour(titanium.withAlpha(0.35f)); g.drawRect(plot, 0.8f);
        for (int i = 1; i < 10; ++i)
        {
            float x = plot.getX() + i*plot.getWidth()/10;
            line(g, {x,plot.getY()}, {x,plot.getBottom()}, 0.6f, titanium.withAlpha(0.25f));
        }
        line(g, {plot.getX(), plot.getCentreY()}, {plot.getRight(), plot.getCentreY()}, 0.8f, titanium.withAlpha(0.5f));
        text(g, inner.withTop(b.getBottom()-22), String::fromUTF8("SRC     final output, mono, every 2nd sample, ±1 = 0 dBFS"),
             8.0f, ceramic, Face::label, juce::Justification::centredLeft);
    }
    else if (!xy)
        text(g, inner.withTrimmedTop(30), "NO DATA", 10, ceramic.withAlpha(0.78f));
    if (xy)
    {
        auto grid = xyGrid(b); g.setColour(ceramic.withAlpha(0.48f)); g.drawRect(grid, 1);
        line(g, {grid.getCentreX(), grid.getY()}, {grid.getCentreX(), grid.getBottom()}, 0.7f, titanium);
        line(g, {grid.getX(), grid.getCentreY()}, {grid.getRight(), grid.getCentreY()}, 0.7f, titanium);
        text(g, inner.withHeight(18), "BASE   EFF", 8.0f, ceramic, Face::label, juce::Justification::centredRight);
        text(g, inner.withTop(b.getBottom()-24), String::fromUTF8("SRC     bank 1x1   ○ set"), 8, ceramic, Face::label, juce::Justification::centredLeft);
    }
}

void Paint::xyPosition(Graphics& g, Rect b, float norm) const
{
    auto grid = xyGrid(b);
    Point pos{grid.getX()+grid.getWidth()*norm, grid.getBottom()};
    g.setColour(cyan); g.drawEllipse(pos.x-6, pos.y-6, 12, 12, 1.3f);
    line(g, pos.translated(-10, 0), pos.translated(-3, 0), 1, cyan);
    line(g, pos.translated(3, 0), pos.translated(10, 0), 1, cyan);
    line(g, pos.translated(0, -10), pos.translated(0, -3), 1, cyan);
    line(g, pos.translated(0, 3), pos.translated(0, 10), 1, cyan);
}
}
