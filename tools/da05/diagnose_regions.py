#!/usr/bin/env python3
"""Diagnostic only: partition Plate paint only at unit component scale.

Run on an exported tree BEFORE diagnose_render.py (supplies da05Skip).
No cache or transform manipulation. Fractional zooms keep the current renderer.
"""
from pathlib import Path
import argparse


def instrument(root):
    root = Path(root).resolve()
    if (root / '.git').exists() or root == Path(__file__).resolve().parents[2]:
        raise ValueError('An isolated exported tree is required')
    target = root / 'ui/Components.cpp'
    s = target.read_text()
    if '// DA-05: bounded native plate partition at unit zoom.' in s:
        anchor = '    if (splitPlate) {'
        if s.count(anchor) != 1:
            raise ValueError('Expected exactly one integrated plate partition')
        target.write_text(s.replace(anchor, '    if (da05Skip("regions") && splitPlate) {'))
        return
    a=s.index('  if (day::active(*this)) {',s.index('void Plate::paint('));b=s.index('\n  auto r = getLocalBounds()',a);old=s[a:b]
    body=old[old.index('    day::painter().panel'):old.rindex('    return;')]
    new='''  if (day::active(*this)) {
        const auto r = getLocalBounds().toFloat().reduced(1);
        const auto c = day::plateAccent(title_, accent_);
        const auto covered = day::coveredPlateRegions(*this);
        const auto draw = [&](juce::Graphics& g) {
    BODY
        };
        // Conservative scope: unit component scale, integer translations and backing scale.
        // Never reconstruct a physical pixel origin or round-trip the graphics transform.
        bool aligned = true;
        for (juce::Component* node = this; node != nullptr; node = node->getParentComponent()) {
          const auto t = node->getTransform();
          aligned = aligned && t.mat00 == 1.0f && t.mat11 == 1.0f
              && t.mat01 == 0.0f && t.mat10 == 0.0f
              && t.mat02 == std::round(t.mat02) && t.mat12 == std::round(t.mat12)
              && node->getAlpha() == 1.0f && node->getComponentEffect() == nullptr;
        }
        const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
        aligned = aligned && std::isfinite(scale) && scale >= 1.0f && scale == std::round(scale);
        if (!da05Skip("regions") || covered.isEmpty() || !aligned) {
          juce::Graphics::ScopedSaveState restore(g);
          for (const auto& region : covered) g.excludeClipRegion(region);
          draw(g);
          return;
        }
        juce::RectangleList<int> visible(g.getClipBounds().getIntersection(getLocalBounds()));
        for (const auto& region : covered) visible.subtract(region);
        for (const auto& area : visible) {
          juce::Graphics::ScopedSaveState restore(g);
          if (g.reduceClipRegion(area)) draw(g);
        }
        return;
      }'''.replace('BODY',body)
    (root/'ui/Components.cpp').write_text(s[:a]+new+s[b:])

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exported_tree', type=Path)
    instrument(parser.parse_args().exported_tree)
