#include "ui/PerfScreens.h"
#include "ui/Monitors.h"
#include <typeinfo>
#include "ui/day/DayStyle.h"
#include "ui/Components.h"
#include "DayFontsData.h"
#include <cmath>
#include <mutex>

namespace day
{
namespace
{
const juce::Identifier property("cyberneticDay");
}

void enable(juce::Component& c, bool on)
{
    c.getProperties().set(property, on);
    c.repaint();
}

bool active(const juce::Component& c)
{
    for (auto* p = &c; p != nullptr; p = p->getParentComponent())
        if (p->getProperties().contains(property))
            return bool(p->getProperties()[property]);
    return false;
}

bool workflow(const juce::Component& c)
{
    for (auto* p = &c; p; p = p->getParentComponent())
        if (p->getProperties().contains("dayWorkflow")) return bool(p->getProperties()["dayWorkflow"]);
    return false;
}

WorkflowNexusAreas workflowNexusAreas(juce::Rectangle<int> bounds, sbd::r2::NexusSize size, int rings)
{
    auto b = bounds.toFloat().reduced(3);
    if (bounds.getHeight() <= 66 && bounds.getWidth() >= 82) {
        if (rings > 0) {
            // Le mode horizontal doit réserver les anneaux, et pas seulement le disque.
            // Garder le diamètre existant dès qu'il tient ; le texte reste dans sa propre colonne.
            using namespace sbd::r2;
            const auto original = workflowNexusAreas(bounds, size, 0).knob;
            const auto kg = nexusKnobGeo(original, size, false);
            const auto rg = nexusRingGeo(original, size, std::min(rings, kNexusRingsShown)-1);
            const float pad = std::max(rg.dot, (rg.thickness+1.f)*.5f)+.5f;
            const float overhang = rg.radius-kg.arcR+pad;
            const auto available = bounds.toFloat().reduced(1);
            const float textWidth = std::min(42.f, available.getWidth()*.34f);
            constexpr float tail = .70710678f; // course de 270°, les extrémités sont à ±135°
            const float outer = std::min({kg.arcR+overhang, available.getHeight()/(1.f+tail),
                                          (available.getWidth()-textWidth-4.f)*.5f});
            const float arc = std::max(1.f, outer-overhang);
            const float diameter = std::min(original.getWidth(),original.getHeight())+2.f*(arc-kg.arcR);
            const juce::Point<float> centre(available.getX()+outer,
                available.getCentreY()+(1.f-tail)*outer*.5f);
            const auto knob = Rect(diameter,diameter).withCentre(centre);
            const auto text = b.withLeft(centre.x+outer+4.f);
            const float labelHeight = std::min(19.f,text.getHeight()*.43f);
            return {text.withHeight(labelHeight), knob,
                    text.withTop(text.getY()+labelHeight+2.f).withHeight(std::min(22.f,text.getHeight()-labelHeight-2.f))};
        }
        if (bounds.getHeight() > 52) {
            auto label = b.removeFromTop(15.f);
            auto knob = b.removeFromLeft(std::min(40.f,b.getHeight()));
            b.removeFromLeft(3);
            return {label,knob,b.withSizeKeepingCentre(b.getWidth(),std::min(22.f,b.getHeight()))};
        }
        auto knob = b.removeFromLeft(std::min(40.f, b.getHeight()));
        b.removeFromLeft(3);
        const float lh = std::min(19.f, b.getHeight()*.43f);
        return {b.withHeight(lh), knob, b.withTop(b.getY()+lh+2).withHeight(std::min(22.f,b.getHeight()-lh-2))};
    }
    auto label = b.removeFromTop(bounds.getHeight() >= 120 ? 23.f : bounds.getHeight() < 86 ? 15.f : 19.f);
    auto value = b.removeFromBottom(bounds.getHeight() >= 120 ? 27.f : bounds.getHeight() < 86 ? 18.f : 23.f);
    const float diameter = std::min({b.getWidth(), b.getHeight(), 112.f});
    return {label, b.withSizeKeepingCentre(diameter, diameter), value};
}

juce::RectangleList<int> coveredPlateRegions(const juce::Component& plate)
{
    // Contrat DA-05 : seuls les centres opaques des cinq classes exactes
    // sont couverts. Les douze unités de marge gardent cadres et antialiasing.
    using namespace sbd::ui;
    juce::RectangleList<int> covered;
    if (!active(plate)) return covered;
    const auto unmodified = [](const juce::Component& child) {
      return child.isVisible() && child.getAlpha() == 1.0f && !child.isTransformed()
          && child.getComponentEffect() == nullptr;
    };
    const auto exclude = [&](juce::Component& screen, juce::Rectangle<int> ancestorClip) {
      if (!unmodified(screen) || !day::active(screen)) return;
      const auto inner = screen.getLocalBounds().reduced(12);
      if (!inner.isEmpty()) covered.add(plate.getLocalArea(&screen,inner).getIntersection(ancestorClip));
    };
    if (plate.getComponentEffect() == nullptr && plate.getAlpha() == 1.0f && !plate.isTransformed()) {
      for (auto* child : plate.getChildren()) {
        if (!unmodified(*child)) continue;
        if (typeid(*child) == typeid(PrismScreen) || typeid(*child) == typeid(FmWaveScreen)
            || typeid(*child) == typeid(CrossFigure) || typeid(*child) == typeid(XyScope))
          exclude(*child,plate.getLocalBounds());
        else if (typeid(*child) == typeid(MonitorPanel)) {
          auto& screen = static_cast<MonitorPanel*>(child)->display();
          if (typeid(screen) == typeid(ScopeView) && screen.getParentComponent() == child)
            exclude(screen,plate.getLocalBounds().getIntersection(child->getBounds()));
        }
      }
    }
    return covered;
}

const Paint& painter()
{
    static const Paint paint(
        juce::Typeface::createSystemTypefaceFor(SbdDayFonts::InterSemiBold_ttf, SbdDayFonts::InterSemiBold_ttfSize),
        juce::Typeface::createSystemTypefaceFor(SbdDayFonts::Exo2wght_ttf, SbdDayFonts::Exo2wght_ttfSize),
        juce::Typeface::createSystemTypefaceFor(SbdDayFonts::InterBold_ttf, SbdDayFonts::InterBold_ttfSize),true);
    return paint;
}

Colour accent(sbd::r2::Domain domain)
{
    switch (domain)
    {
        case sbd::r2::Domain::Wt: return cyan;
        case sbd::r2::Domain::Fm: return orange;
        case sbd::r2::Domain::Cross: return violet;
        case sbd::r2::Domain::Alert: return Colour(0xffe32636);
        default: return titanium;
    }
}

Colour accent(Colour c)
{
    using namespace sbd::ui;
    if (c == tok::wt) return cyan;
    if (c == tok::fm) return orange;
    if (c == tok::cross) return violet;
    if (c == tok::alert) return Colour(0xffe32636);
    return titanium;
}

Colour plateAccent(const String& title, Colour legacy)
{
    if (title.startsWith("GLOBAL") || title.startsWith("MACROS") || title.startsWith("MONITOR") || title.startsWith("OUTPUT"))
        return titanium;
    return accent(legacy);
}

Colour componentAccent(const juce::Component& c, sbd::r2::Domain domain)
{
    if (domain == sbd::r2::Domain::Wt || domain == sbd::r2::Domain::Fm)
        return accent(domain);
    if (auto* plate = c.findParentComponentOfClass<sbd::ui::Plate>())
    {
        const auto title = plate->title();
        if (title.startsWith("WAVETABLE")) return cyan;
        if (title.startsWith("FM")) return orange;
        if (title.startsWith("SYMBIOTIC") || title.startsWith("MIX")) return violet;
        return titanium;
    }
    return accent(domain);
}

State state(bool disabled, bool pressed, bool hover, bool focus)
{
    if (disabled) return State::disabled;
    if (pressed) return State::pressed;
    if (hover) return State::hover;
    return focus ? State::focus : State::rest;
}

void nexus(Graphics& g, juce::Rectangle<int> b, const sbd::r2::NexusView& v, Colour colour, bool workflow)
{
    using namespace sbd::r2;
    const bool two = v.labelLines == 2;
    const auto areas = workflowNexusAreas(b,v.size,v.modRings?int(v.rings.size()):0);
    auto label = workflow ? areas.label : nexusLabelArea(b, v.size, two, v.labelPx, v.labelBelow);
    const auto ka = workflow ? areas.knob : nexusKnobAreaLines(b, v.size, two, v.labelPx, v.labelBelow);
    const auto geo = nexusKnobGeo(ka,v.size,v.vividArc);
    const auto st = v.disabled ? State::disabled : v.inactive ? State::inactive : state(false,v.pressed,v.hover,v.focus);
    auto& p = painter();
    p.dial(g,geo.centre,geo.arcR,geo.faceR,v.norm,v.bipolar?v.zeroNorm:0.0f,colour,st);
    if (!v.disabled)
    {
        // Les anneaux restent aux coordonnées de prise à la souris du produit.
        const auto point = [c=geo.centre](float r, float n) { return c.getPointOnCircumference(r,nexusAngle(n)); };
        if (v.modRings)
        {
            for (int k=0; k<std::min(kNexusRingsShown,int(v.rings.size())); ++k)
            {
                const auto& ring = v.rings[static_cast<size_t>(k)];
                const auto r = nexusRingGeo(ka,v.size,k);
                const bool held = v.heldRing == k;
                const float a = ring.loNorm >= 0 ? ring.loNorm : std::min(v.norm,ring.toNorm);
                const float z = ring.hiNorm >= 0 ? ring.hiNorm : std::max(v.norm,ring.toNorm);
                draw::arc(g,r.centre,r.radius,nexusAngle(a),nexusAngle(z),r.thickness+(held?1.0f:0.0f),modulation);
                const auto end = point(r.radius,ring.toNorm);
                const float dot = r.dot;
                g.setColour(modulation); g.fillEllipse(end.x-dot,end.y-dot,dot*2,dot*2);
            }
        }
        else
        {
            for (size_t k=0;k<std::min(size_t(4),v.routeDepths.size());++k)
            {
                const float n = juce::jlimit(0.0f,1.0f,v.norm+v.routeDepths[k]);
                g.setColour(graphite);
                g.drawLine({point(geo.arcR+2,n),point(geo.arcR+5,n)},1.3f);
            }
        }
        if (v.effective)
        {
            auto q=point(geo.arcR,*v.effective);
            juce::Path marker;
            marker.addQuadrilateral(q.x,q.y-2.2f,q.x+2.2f,q.y,q.x,q.y+2.2f,q.x-2.2f,q.y);
            g.setColour(juce::Colours::white);g.fillPath(marker);
            g.setColour(graphite);g.strokePath(marker,juce::PathStrokeType(0.7f));
        }
    }
    const auto ink=graphite.withMultipliedAlpha(v.disabled?0.48f:1.f);
    const float size = v.labelPx>0?v.labelPx:9.6f;
    if (v.modRings && v.rings.size()>size_t(kNexusRingsShown) && !v.disabled)
    {
        const auto plus=nexusPlusArea(label);
        label.setRight(plus.getX());
        p.text(g,plus,"+"+String(int(v.rings.size())-kNexusRingsShown),9.5f,modulation);
    }
    if (v.modRings && !v.rings.empty() && !v.disabled)
    {
        // Même isolation du nom que Q-8, adaptée à la céramique claire.
        g.setColour(ceramic);
        g.fillRoundedRectangle(label.reduced(2,1),2);
    }
    if (two && v.labelSplit>=0)
    {
        const auto top=label.removeFromTop(label.getHeight()/2);
        p.text(g,top,v.label.substring(0,v.labelSplit),size,ink);
        p.text(g,label,v.label.substring(v.labelSplit+1),size,ink);
    }
    else p.text(g,label,v.label,size,ink);
    const auto reading=v.disabled?String::fromUTF8("—"):v.inactive&&!v.pressed&&!v.entry?String("OFF"):nexusShownValue(v,v.pressed);
    p.value(g,workflow ? areas.value : nexusValueArea(b,v.size),reading,v.disabled);
    if (v.focus)
    {
        g.setColour(graphite);
        g.drawRoundedRectangle(b.toFloat().reduced(1),4,1.4f);
    }
}

void tab(Graphics& g, Rect r, const String& text, bool selected, bool hovered)
{
    auto b=r.reduced(2);
    if (selected)
    {
        painter().key(g,b,{},hovered?State::hover:State::rest);
        g.setColour(graphite);
        g.fillRoundedRectangle(b.withTrimmedTop(b.getHeight()-4).reduced(6,1),1.2f);
    }
    painter().text(g,b.withTrimmedBottom(selected?3:0),text,r.getHeight()>=36?14.f:9.8f,graphite,
                   selected?Face::bold:Face::label);
}

void track(Graphics& g, juce::Rectangle<int> b, const sbd::r2::TrackView& v, Colour colour)
{
    using namespace sbd::r2;
    const auto area=trackArea(b,v.mode,v.label.isNotEmpty());
    auto& p=painter();
    if (v.label.isNotEmpty())
        p.text(g,b.toFloat().withBottom(area.getY()),v.label,9.6f,graphite,Face::label,juce::Justification::centredLeft);
    if (v.mode==TrackMode::List)
        p.field(g,area,v.options[v.index],String(v.index+1)+"/"+String(v.options.size()),colour,
                state(v.disabled,false,v.hover>=0,v.focus));
    else
    {
        g.setColour(Colour(0xffc5cdd3));
        g.fillRoundedRectangle(area,4);
        for (int k=0;k<v.options.size();++k)
            tab(g,trackSegment(b,v,k),v.options[k],k==v.index,k==v.hover);
    }
    if (v.focus)
    {
        g.setColour(graphite);
        g.drawRoundedRectangle(b.toFloat().reduced(1),4,1.4f);
    }
}

void cell(Graphics& g, juce::Rectangle<int> b, const sbd::r2::CellView& v)
{
    using namespace sbd::r2;
    const auto st=state(v.disabled,v.pressed,v.hover,v.focus);
    const bool toggle=v.kind==CellKind::Toggle || v.kind==CellKind::Arm;
    const auto rect=b.toFloat().reduced(1,2);
    painter().key(g,rect,v.label,st,{},toggle,v.on,v.stateText);
    if (v.icon==CellIcon::Authorize || v.icon==CellIcon::Capture)
        paintCellIcon(g,v.icon,rect.withWidth(16).reduced(3),graphite);
    if (v.focus && toggle)
    {
        g.setColour(graphite);g.drawRoundedRectangle(rect,3,1.4f);
    }
}
namespace decor
{
namespace
{
using juce::Colour;
using juce::Graphics;
using juce::Path;
using R = juce::Rectangle<float>;
using P = juce::Point<float>;
inline const Colour ink(0xff425362), middle(0xff8596a3), metal(0xffb2bfc8), light(0xffe4e9ed);

void stroke(Graphics& g, const Path& p, Colour c, float w) {
    g.setColour(c); g.strokePath(p, {w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded});
}
void line(Graphics& g, P a, P b, Colour c, float w=1.0f) {
    g.setColour(c); g.drawLine({a,b},w);
}
void fillMetal(Graphics& g, const Path& p, R b) {
    juce::ColourGradient f(light,b.getTopLeft(),middle,b.getBottomLeft(),false);
    f.addColour(0.55,metal); g.setGradientFill(f); g.fillPath(p);
    stroke(g,p,ink.withAlpha(0.68f),0.65f);
}

// Agrafe de maintien : dans les 5 px de la bordure, hors texte et hors contenu.
void corner(Graphics& g, R b, bool reverse) {
    auto tr=[&](float x,float y) -> P { return reverse ? P{b.getRight()-x,b.getBottom()-y} : P{b.getX()+x,b.getY()+y}; };
    Path p; p.startNewSubPath(tr(11,0.8f));
    for(auto v : {P{35,0.8f},P{40,3.8f},P{14,3.8f},P{3.8f,14},P{3.8f,40},P{0.8f,35},P{0.8f,11}})
        p.lineTo(tr(v.x,v.y));
    p.closeSubPath(); fillMetal(g,p,p.getBounds());
    line(g,tr(12,1.6f),tr(34,1.6f),light,0.75f);
    line(g,tr(1.6f,12),tr(1.6f,34),light,0.7f);
    line(g,tr(6.5f,6.5f),tr(10.5f,10.5f),ink.withAlpha(0.75f),1.05f);
    line(g,tr(8.5f,4.5f),tr(12.5f,8.5f),light,0.85f);
}
void railRib(Graphics& g, R b, bool right, float yc) {
    const float x=right?b.getRight():b.getX(), s=right?-1.f:1.f;
    auto pt=[&](float u,float y){return P{x+s*u,yc+y};};
    Path shape; shape.startNewSubPath(pt(0.7f,-15));
    for(auto v : {P{3.9f,-10},P{3.9f,10},P{0.7f,15},P{0.7f,-15}}) shape.lineTo(pt(v.x,v.y));
    shape.closeSubPath();fillMetal(g,shape,shape.getBounds());
    for(int i=-6;i<=6;i+=4) line(g,pt(1.2f,float(i)),pt(3.3f,float(i+1)),ink.withAlpha(0.65f),0.65f);
}
} // namespace

void frameHardware(Graphics& g, R b) {
    if(b.getWidth()<90 || b.getHeight()<65) return;
    corner(g,b,false);corner(g,b,true);
    // Contre-biseaux et rainures inscrits dans la bordure existante.
    for (bool rev : {false,true}) {
      auto p=[&](float x,float y) -> P {return rev?P{b.getRight()-x,b.getBottom()-y}:P{b.getX()+x,b.getY()+y};};
      line(g,p(14,4.2f),p(45,4.2f),ink.withAlpha(.60f),0.8f);
      line(g,p(4.2f,14),p(4.2f,45),ink.withAlpha(.60f),0.8f);
      for(float a : {19.f,23.f,27.f,31.f}) {
        line(g,p(a,0.9f),p(a+2.f,3.8f),ink.withAlpha(.8f),0.8f);
        line(g,p(.9f,a),p(3.8f,a+2.f),ink.withAlpha(.8f),0.8f);
      }
    }
    if(b.getHeight()>150) {railRib(g,b,false,b.getY()+b.getHeight()*0.63f);railRib(g,b,true,b.getY()+b.getHeight()*0.37f);}
}


std::shared_ptr<const juce::Image> acquireCeramicSurface()
{
    // Seules les plaques des éditeurs ouverts gardent une référence forte. Pas de cache global
    // ni de timer ; la mémoire décodée est libérée à la destruction de la dernière plaque.
    static std::mutex guard;
    static std::weak_ptr<const juce::Image> shared;
    const std::lock_guard<std::mutex> lock(guard);
    if (auto existing = shared.lock()) return existing;
    auto decoded = juce::ImageFileFormat::loadFrom(SbdDayFonts::CeramicMachined_png, SbdDayFonts::CeramicMachined_pngSize);
    if (!decoded.isValid()) return {};
    auto result = std::make_shared<const juce::Image>(std::move(decoded));
    shared = result;
    return result;
}

void ceramicEngineering(Graphics& g, Rect b, const juce::Image& surface, float opacity)
{
    if (b.getWidth()<100 || b.getHeight()<35 || !g.clipRegionIntersects(b.getSmallestIntegerContainer()) || !surface.isValid()) return;
    Graphics::ScopedSaveState save(g);
    if (!g.reduceClipRegion(b.getSmallestIntegerContainer())) return;
    g.setOpacity(opacity);
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    const float scale = std::max(b.getWidth()/surface.getWidth(), b.getHeight()/surface.getHeight());
    const float w = surface.getWidth()*scale, h = surface.getHeight()*scale;
    g.drawImageTransformed(surface, juce::AffineTransform::scale(scale).translated(b.getCentreX()-w*.5f,b.getCentreY()-h*.5f));
}
} // namespace decor

}
