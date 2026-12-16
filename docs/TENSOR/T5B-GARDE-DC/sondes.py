"""Produit deux unités d'observation autonomes dans build sans écrire dans copie.
Toutes les lignes d'origine restent présentes, dans le même ordre.
"""
from pathlib import Path
import hashlib

def observe(file, sha, insertions):
    path = Path("copie", file)
    original = path.read_bytes()
    assert hashlib.sha256(original).hexdigest() == sha
    lines = original.decode().splitlines(keepends=True)
    offsets = {ln for ln in insertions}
    generated = ['#include "observations.h"\n']
    for i, line in enumerate(lines, start=1):
        if i not in offsets:
            generated.append(line)
            continue
        anchor, before, after = insertions[i]
        assert line.strip() == anchor, line
        offsets.remove(i)
        generated += [before+'\n', line, after+'\n']
    assert not offsets
    target = Path("build", "observation-" + path.name)
    target.write_text(''.join(generated))
    assert path.read_bytes() == original

observe("source/engine/Engine.cpp", "dfb9ad5549567a52d9be35a2bc182bc23f83d6478c8b1a4db488a78be62008a4", {
  1100: ("y[c] = dc_[static_cast<size_t>(c)].process(y[c]);",
    "const auto prior = report_dc::read(dc_[static_cast<size_t>(c)]); const double inputDC = y[c];",
    "report_dc::record(c,{prior,inputDC,y[c],report_dc::read(dc_[static_cast<size_t>(c)])});")
})
observe("tests/t5b/Audio.cpp", "c699c24c52ada8e167a509d9f1015929a2595f0e3e421b83183821a81a5fbc9e", {
  354: ("a.play(lot, &msg, events, true, tap[k]);",
    "report_dc::setPath(k);",
    "report_dc::capture(k,tap[k],a.l.data(),a.r.data());"),
  377: ("const float sample = static_cast<float>(dc.process(expected));",
    "const auto prior = report_dc::read(dc);",
    "const auto after = report_dc::read(dc); report_dc::frame(action.c_str(),name.c_str(),hz,time,j,{prior,expected,after.y1,after},sample,gain(base),gain(db));"),
  431: ("summary.close();", "report_dc::finish();", "")
})
