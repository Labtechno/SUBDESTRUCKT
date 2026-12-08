#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "ui/day/CeramicPainters.h"
#include "ui/r2/R2Painters.h"

namespace day
{
// Propriété de la racine PERFORMANCE ou de la barre globale, résolue par ascendance.
void enable(juce::Component&, bool active = true);
bool active(const juce::Component&);
bool workflow(const juce::Component&);
struct WorkflowNexusAreas { Rect label, knob, value; };
WorkflowNexusAreas workflowNexusAreas(juce::Rectangle<int>, sbd::r2::NexusSize = sbd::r2::NexusSize::Micro, int rings = 0);
// Regions garanties opaques par les tests DA-05, en coordonnées de la plaque.
juce::RectangleList<int> coveredPlateRegions(const juce::Component&);
const Paint& painter();
Colour accent(sbd::r2::Domain);
Colour accent(Colour legacy);
Colour plateAccent(const String& title, Colour legacy);
Colour componentAccent(const juce::Component&, sbd::r2::Domain);
State state(bool disabled, bool pressed, bool hover, bool focus);
void nexus(Graphics&, juce::Rectangle<int>, const sbd::r2::NexusView&, Colour, bool workflow = false);
void tab(Graphics&, Rect, const String&, bool selected, bool hovered);
void track(Graphics&, juce::Rectangle<int>, const sbd::r2::TrackView&, Colour);
void cell(Graphics&, juce::Rectangle<int>, const sbd::r2::CellView&);
namespace decor {
void frameHardware(Graphics&, Rect);
std::shared_ptr<const juce::Image> acquireCeramicSurface();
void ceramicEngineering(Graphics&, Rect, const juce::Image&, float opacity = .62f);
}
}
