#!/usr/bin/env python3
"""Instrument an exported source tree, never the working product, for attribution.

Each process selects one omitted layer with SBD_DA05_DIAG. The baseline uses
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
            ('    using namespace sbd::r2;\n    const bool two', '    if (da05Skip("nexus")) return;\n    using namespace sbd::r2;\n    const bool two'),
        ],
        'ui/day/CeramicPainters.cpp': [
            ('    if (s.isEmpty() || b.isEmpty()) return;', '    if (da05Skip("text") || s.isEmpty() || b.isEmpty()) return;'),
            ('    paintPanelShadow(g,b);', '    if (!da05Skip("shadow")) paintPanelShadow(g,b);'),
            ('    g.fillPath(plate);\n    edge(g, plate,', '    if (!da05Skip("grain")) g.fillPath(plate);\n    edge(g, plate,'),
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
        output[p] = helper + text
    for p, text in output.items():
        p.write_text(text)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exported_tree', type=Path)
    instrument(parser.parse_args().exported_tree)
