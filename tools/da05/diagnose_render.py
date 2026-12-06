#!/usr/bin/env python3
"""Instrument an exported source tree, never the working product, for attribution.

Each process selects one omitted layer or a drawing experiment with SBD_DA05_DIAG. The baseline uses
the same instrumented executable. This intentionally changes diagnostic images;
its results are not GC-01 acceptance results and its binary must not be delivered.
"""
import argparse
from pathlib import Path


def instrument(root):
    root = Path(root).resolve()
    if (root / '.git').exists() or root == Path(__file__).resolve().parents[2]:
        raise ValueError('An isolated exported tree is required')
    changes = {
        'ui/Components.cpp': [
            ('if (!daySurface_) daySurface_', 'if (!da05Skip("surface") && !daySurface_) daySurface_'),
            ('if (daySurface_) day::decor::ceramicEngineering', 'if (!da05Skip("surface") && daySurface_) day::decor::ceramicEngineering'),
        ],
        'ui/day/DayStyle.cpp': [
            ('bool active(const juce::Component& c)\n{', 'bool active(const juce::Component& c)\n{\n    if (da05Skip("legacy")) return false;'),
            *[(f'juce::Typeface::createSystemTypefaceFor(SbdDayFonts::{font}, SbdDayFonts::{font}Size)',
               f'(da05Skip("fonts") ? juce::Font(juce::FontOptions(12.0f)).getTypefacePtr() : juce::Typeface::createSystemTypefaceFor(SbdDayFonts::{font}, SbdDayFonts::{font}Size))')
              for font in ['InterSemiBold_ttf', 'Exo2wght_ttf', 'InterBold_ttf']],
            ('    using namespace sbd::r2;\n    const bool two', '    if (da05Skip("nexus")) return;\n    using namespace sbd::r2;\n    const bool two'),
            ('    g.drawImageTransformed(surface, juce::AffineTransform::scale(scale).translated(b.getCentreX()-w*.5f,b.getCentreY()-h*.5f));',
             '''    const auto transform = juce::AffineTransform::scale(scale).translated(b.getCentreX()-w*.5f,b.getCentreY()-h*.5f);
    if (da05Skip("crop")) {
        const auto visible = b.transformedBy(transform.inverted()).getSmallestIntegerContainer().expanded(8).getIntersection(surface.getBounds());
        g.drawImageTransformed(surface.getClippedImage(visible),
            juce::AffineTransform::translation(float(visible.getX()),float(visible.getY())).followedBy(transform));
    } else g.drawImageTransformed(surface, transform);'''),
        ],
        'ui/day/CeramicPainters.cpp': [
            ('    if (prepareMaterials)\n', '    if (prepareMaterials && !da05Skip("materials"))\n'),
            ('void Paint::panel(Graphics& g, Rect b, const String& title, Colour accent) const\n{',
             'void Paint::panel(Graphics& g, Rect b, const String& title, Colour accent) const\n{\n    if (da05Skip("panels")) return;'),
            ('    if (s.isEmpty() || b.isEmpty()) return;', '    if (da05Skip("text") || s.isEmpty() || b.isEmpty()) return;'),
            ('    paintPanelShadow(g,b);', '    if (!da05Skip("shadow")) paintPanelShadow(g,b);'),
            ('    g.fillPath(plate);\n    edge(g, plate,', '''    if (da05Skip("tiles")) {
        const bool prepared = it != grainSizes.end() && std::abs(size-scale*64) < 0.01f
            && scaledGrain[static_cast<size_t>(it-grainSizes.begin())].isValid();
        const auto& grain = prepared ? scaledGrain[static_cast<size_t>(it-grainSizes.begin())] : texture;
        Graphics::ScopedSaveState restore(g);
        if (g.reduceClipRegion(plate)) {
            const auto clip = g.getClipBounds();
            const int startX = int(std::floor(clip.getX()/64.0))*64;
            const int startY = int(std::floor(clip.getY()/64.0))*64;
            g.setOpacity(1.0f);
            for (int y=startY; y<clip.getBottom(); y+=64)
                for (int x=startX; x<clip.getRight(); x+=64)
                    g.drawImageTransformed(grain, juce::AffineTransform::scale(64.0f/grain.getWidth()).translated(float(x),float(y)));
        }
    } else if (!da05Skip("grain")) g.fillPath(plate);
    edge(g, plate,'''),
        ],
        'tests/perf/Gc01Bench.cpp': [
            ('        const double d = renderArea(r.host, r.host.getLocalBounds(), scale);',
             '''        const double d = renderArea(r.host, r.host.getLocalBounds(), scale);
        if (k == 0 && v.name == "PERF-0")
          std::printf("DA05-COLD %s zoom=%d first=%.3f ms\\n",label.c_str(),z,d);'''),
            ('  const double memBefore = rssMiB();', '''  const double memBefore = rssMiB();
  if (da05Skip("init")) {
    (void) day::painter();
    const auto after = rssMiB();
    std::printf("DA05-INIT %s before=%.3f after=%.3f delta=%.3f MiB\\n",label.c_str(),memBefore,after,after-memBefore);
    return 0;
  }'''),
        ],
    }
    helper = '''#include <cstdlib>
#include <cstring>
namespace {
bool da05Skip(const char* layer) {
    static const char* mode = std::getenv("SBD_DA05_DIAG");
    return mode != nullptr && std::strcmp(mode, layer) == 0;
}
}
'''
    # Validate all anchors before writing anything.
    output = {}
    for relative, replacements in changes.items():
        p = root / relative
        text = p.read_text()
        for before, after in replacements:
            if text.count(before) != 1:
                raise ValueError(f'{relative}: expected one anchor: {before}')
            text = text.replace(before, after)
        extra = '#include "ui/day/DayStyle.h"\n' if relative == 'tests/perf/Gc01Bench.cpp' else ''
        output[p] = extra + helper + text
    for p, text in output.items():
        p.write_text(text)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exported_tree', type=Path)
    instrument(parser.parse_args().exported_tree)
