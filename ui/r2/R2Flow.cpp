// SUBDESTRUCKT — ARCH-UI-04-R2-G — flux du signal réactif : scène et peintre (prototype de G-02). Contrat : R2Flow.h.
#include "ui/r2/R2Flow.h"

#include <juce_audio_basics/juce_audio_basics.h>

#include <algorithm>
#include <cmath>
#include <unordered_map>

#include "core/Parameters.h"

namespace sbd::r2::flow {

namespace {

constexpr float kText = 12.0f;   // corps unique des textes du flux (plancher RG-MOCK : 12 px logiques)
constexpr float kRow = 13.0f;    // hauteur d'une ligne de texte
constexpr float kPad = 4.0f;     // marge intérieure des blocs
constexpr float kRingR = 5.0f;   // anneau Effective
constexpr float kRingW = 12.0f;  // place réservée à l'anneau
constexpr float kGapIn = 3.0f;   // espace entre un libellé et son indicateur
constexpr float kChain = 6.0f;   // espace entre deux étages d'une chaîne
constexpr float kZoneH = 65.0f;  // hauteur de la zone du flux (deux voies)

const juce::Colour kBoxFill{0xff151d22};

juce::Font font(bool bold, bool mono) { return mono ? valueFont(kText, bold) : labelFont(kText, bold); }
// G-03b : largeurs de texte gardées (fil message ; police fixe de 12 px), la mesure était l'essentiel de la construction de
// la scène (PT-04 : environ 1 ms) ; table bornée
float tw(const juce::String& s, bool bold, bool mono) {
  static std::unordered_map<std::string, float> cache;
  std::string key = s.toStdString();
  key.push_back(bold ? 'b' : 'r');
  key.push_back(mono ? 'm' : 's');
  if (const auto it = cache.find(key); it != cache.end()) return it->second;
  if (cache.size() > 4096) cache.clear();
  const float w = draw::textWidth(font(bold, mono), s) + 1.0f;
  cache.emplace(std::move(key), w);
  return w;
}
float chipW(const juce::String& s) { return tw(s, false, false) + 6.0f; }

juce::String modeWord(int m, bool amWtToFm) {
  switch (m) {
    case 1: return "XFADE";
    case 2: return "RING";
    case 3: return amWtToFm ? juce::String::fromUTF8("AM W\xe2\x80\xba" "F") : juce::String::fromUTF8("AM F\xe2\x80\xba" "W");
    default: return "MIX";
  }
}

juce::String pct(float x) { return juce::String(juce::roundToInt(x * 100.0f)) + "%"; }
juce::String peakText(float db) { return db <= -99.95f ? juce::String("-inf dBFS") : juce::String(db, 1) + " dBFS"; }
float peakNorm(float db) { return juce::jlimit(0.0f, 1.0f, (db + 60.0f) / 60.0f); }

enum class Al { Left, Centre };

struct Builder {
  Scene& s;
  std::vector<Item> links, glows, boxes, fg;  // ordre de dessin : liaisons, lueurs, blocs, puis le reste

  explicit Builder(Scene& sc) : s(sc) {}

  void box(juce::Rectangle<float> r, juce::Colour edge, bool hatched = false, int stage = -1) {
    Item it;
    it.kind = Item::Kind::Box;
    it.box = r;
    it.colour = edge;
    it.stage = stage;
    boxes.push_back(it);
    if (hatched) {  // étage sans effet (type Off)
      Item h;
      h.kind = Item::Kind::Hatch;
      h.box = r.reduced(1.5f);
      h.colour = t::textMute.withAlpha(0.22f);
      boxes.push_back(h);
    }
  }
  void link(juce::Point<float> a, juce::Point<float> b) {
    Item it;
    it.kind = Item::Kind::Link;
    it.pts = {a, b};
    it.colour = t::textMute;
    links.push_back(it);
  }
  void glow(juce::Point<float> a, juce::Point<float> b, juce::Colour c, float v, const char* src) {
    Item it;
    it.kind = Item::Kind::Glow;
    it.layer = Layer::Activity;
    it.pts = {a, b};
    it.colour = c;
    it.value = juce::jlimit(0.0f, 1.0f, v);
    it.source = src;
    glows.push_back(it);
  }
  // texte à gauche (x donné) ou centré dans son bloc ; renvoie son emprise
  juce::Rectangle<float> textAt(juce::Rectangle<float> clip, float x, float cy, const juce::String& str, bool bold, bool mono, juce::Colour col,
                                Layer layer, const char* src) {
    Item it;
    it.kind = Item::Kind::Text;
    it.layer = layer;
    it.text = str;
    it.size = kText;
    it.bold = bold;
    it.mono = mono;
    it.colour = col;
    it.source = src;
    it.clip = clip;
    it.box = {x, cy - kRow * 0.5f, tw(str, bold, mono), kRow};
    fg.push_back(it);
    return it.box;
  }
  juce::Rectangle<float> text(juce::Rectangle<float> clip, float cy, const juce::String& str, bool bold, bool mono, juce::Colour col, Al al,
                              Layer layer = Layer::Structure, const char* src = "registry") {
    const float w = tw(str, bold, mono);
    const float x = al == Al::Left ? clip.getX() + kPad : clip.getCentreX() - w * 0.5f;
    return textAt(clip, x, cy, str, bold, mono, col, layer, src);
  }
  void bar(juce::Rectangle<float> r, float v, juce::Colour c, const char* src) {
    Item it;
    it.kind = Item::Kind::Bar;
    it.layer = Layer::Activity;
    it.box = r;
    it.value = juce::jlimit(0.0f, 1.0f, std::isfinite(v) ? v : 0.0f);
    it.colour = c;
    it.source = src;
    fg.push_back(it);
  }
  void fade(juce::Rectangle<float> r) {  // T-15 : route en fondu, barre hachurée
    Item it;
    it.kind = Item::Kind::Hatch;
    it.layer = Layer::Activity;
    it.box = r.expanded(1.0f, 2.0f);
    it.colour = t::text.withAlpha(0.55f);
    it.source = "T-15 edgeGain";
    fg.push_back(it);
  }
  void ring(juce::Point<float> c, float v, int param, const char* src) {
    Item it;
    it.kind = Item::Kind::Ring;
    it.layer = Layer::Activity;
    it.box = juce::Rectangle<float>(2.0f * kRingR, 2.0f * kRingR).withCentre(c);
    it.value = juce::jlimit(0.0f, 1.0f, std::isfinite(v) ? v : 0.0f);
    it.param = param;
    it.colour = tok2::effective;
    it.source = src;
    fg.push_back(it);
  }
  juce::Rectangle<float> chip(juce::Rectangle<float> clip, float x, float cy, const juce::String& str, bool on, juce::Colour c, const char* src) {
    Item it;
    it.kind = Item::Kind::Chip;
    it.layer = Layer::Activity;
    it.text = str;
    it.size = kText;
    it.on = on;
    it.colour = c;
    it.source = src;
    it.clip = clip;
    it.box = {x, cy - kRow * 0.5f, chipW(str), kRow};
    fg.push_back(it);
    return it.box;
  }
  void finish() {
    auto& v = s.items;
    v.clear();
    for (auto* part : {&links, &glows, &boxes, &fg}) v.insert(v.end(), part->begin(), part->end());
  }
};

}  // namespace

juce::Font fontOf(const Item& it) { return it.mono ? valueFont(it.size, it.bold) : labelFont(it.size, it.bold); }

Scene flowScene(juce::Rectangle<float> area, const Data& d, Mode mode) {
  Scene s;
  s.mode = mode;
  s.area = area;
  Builder b(s);
  const bool act = mode == Mode::Reactive && d.live;  // couches d'activité : REACTIVE et mesure courante (bloc récent)

  // ---- largeurs : besoin de chaque bloc d'après ses textes les plus longs (identique dans les deux modes : rien ne bouge
  // quand on change de mode) ; l'excédent de largeur allonge les blocs et les liaisons, puis le flux est centré
  const float ringNeed = kGapIn + kRingW, barNeed = kGapIn + 14.0f, bars3Need = kGapIn + 16.0f;
  const float needVoice = std::max({tw("VOICE", true, false), 9.0f + kGapIn + tw("C#-2", false, true), tw("AMP", false, false) + barNeed}) + 2.0f * kPad;
  const float needEng = std::max({tw("WT", true, false) + bars3Need, tw("CROSS", false, false) + barNeed, tw("FM", true, false) + barNeed}) + 2.0f * kPad;
  const float needBal = std::max(tw("100%", false, true), tw("BAL", true, false) + ringNeed) + 2.0f * kPad;
  float cell = std::max({tw("FLT", false, false), tw("DST1", false, false), tw("DST2", false, false), tw("OFF", true, false)});
  for (const char* x : {"F1", "F2", "F3", "F4", "N1", "D1", "Y1", "S1", "N2", "D2", "Y2", "S2"}) cell = std::max(cell, tw(x, true, false) + ringNeed);
  cell += 2.0f * kPad;
  const float needChain = 3.0f * cell + 2.0f * kChain;
  const float needXa = std::max({tw("CROSS", true, false) + ringNeed, tw("AUDIO", false, false), tw(modeWord(3, true), false, false)}) + 2.0f * kPad;
  const float needOut = std::max({tw("GAIN", true, false) + ringNeed, tw("-48 dB", false, true), tw("LIM OFF", false, false)}) + 2.0f * kPad;
  // R2-I (INC-10) : la ligne du titre porte aussi la mention HOLD de la crête tenue
  const float needPeak = std::max({tw("OUTPUT", true, false) + kGapIn + tw("HOLD", false, false), tw("-99.9 dBFS", false, true),
                                   chipW("LIM") + chipW("ELP") + chipW("CLIP") + 6.0f}) + 2.0f * kPad;
  enum { cVoice, gVE, cEng, gEB, cBal, gBC, cChain, gCX, cXa, gXG, cGlob, gGO, cOut, gOP, cPeak, kCols };
  const std::array<float, kCols> mn{needVoice, 6.0f, needEng, 8.0f, needBal, 6.0f, needChain, 8.0f, needXa, 6.0f, needChain, 6.0f, needOut, 8.0f, needPeak};
  std::array<float, kCols> mx{}, w{}, xs{};
  float sumMin = 0.0f, sumMax = 0.0f;
  for (int c = 0; c < kCols; ++c) {
    const bool gap = c % 2 == 1;
    mx[static_cast<size_t>(c)] = gap ? 44.0f : (c == cChain || c == cGlob ? mn[static_cast<size_t>(c)] * 1.9f : mn[static_cast<size_t>(c)] * 1.45f + 8.0f);
    sumMin += mn[static_cast<size_t>(c)];
    sumMax += mx[static_cast<size_t>(c)];
  }
  const float W = area.getWidth();
  const float tt = juce::jlimit(0.0f, 1.0f, (W - sumMin) / std::max(1.0f, sumMax - sumMin));
  const float squeeze = W < sumMin ? W / sumMin : 1.0f;  // repli sous la largeur minimale : compression (débordements contrôlés par RG-MOCK)
  float total = 0.0f;
  for (size_t c = 0; c < kCols; ++c) {
    w[c] = (mn[c] + tt * (mx[c] - mn[c])) * squeeze;
    total += w[c];
  }
  float x = area.getX() + std::max(0.0f, (W - total) * 0.5f);
  for (size_t c = 0; c < kCols; ++c) {
    xs[c] = x;
    x += w[c];
  }
  const float y0 = area.getY();
  const float c1 = y0 + 14.0f, cm = y0 + 32.5f, c2 = y0 + 51.0f;  // voie WT, médiane, voie FM
  const auto tall = [&](int c) { return juce::Rectangle<float>(xs[static_cast<size_t>(c)], y0, w[static_cast<size_t>(c)], kZoneH); };
  const auto right = [&](int c) { return xs[static_cast<size_t>(c)] + w[static_cast<size_t>(c)]; };
  const auto ringAt = [&](juce::Rectangle<float> r, float cy) { return juce::Point<float>(r.getRight() - kPad - kRingR - 1.0f, cy); };

  // ---- VOICE : note et gate (T-03), niveau de l'enveloppe AMP (T-06)
  const auto vb = tall(cVoice);
  b.box(vb, t::textDim);
  b.text(vb, c1, "VOICE", true, false, t::text, Al::Left);
  if (act) {
    Item led;
    led.kind = Item::Kind::Led;
    led.layer = Layer::Activity;
    led.box = {vb.getX() + kPad, cm - 4.5f, 9.0f, 9.0f};
    led.on = d.gate;
    led.colour = t::mod;
    led.source = "T-03 gate";
    b.fg.push_back(led);
    if (d.note >= 0)
      b.textAt(vb, vb.getX() + kPad + 9.0f + kGapIn, cm, juce::MidiMessage::getMidiNoteName(d.note, true, true, 3), false, true, t::text, Layer::Activity, "T-03 currentNote");
    const auto al = b.textAt(vb, vb.getX() + kPad, c2, "AMP", false, false, t::textDim, Layer::Activity, "T-06 envelope");
    b.bar({al.getRight() + kGapIn, c2 - 2.0f, vb.getRight() - kPad - (al.getRight() + kGapIn), 4.0f}, d.env, tok2::measure, "T-06 envelope");
  }

  // ---- moteurs WT et FM, modulation CROSS entre eux (routes CROSS : T-13, fondus T-15)
  const auto eb = tall(cEng);
  b.box(eb, t::textDim);
  b.text(eb, c1, "WT", true, false, t::wt, Al::Left);
  const auto cr = b.text(eb, cm, "CROSS", false, false, d.crossRoutes ? t::cross : t::textMute, Al::Left);
  const auto fl = b.text(eb, c2, "FM", true, false, t::fm, Al::Left);
  if (act) {
    Item b3;
    b3.kind = Item::Kind::Bars3;
    b3.layer = Layer::Activity;
    b3.box = {eb.getRight() - kPad - 16.0f, c1 - 6.0f, 16.0f, 12.0f};
    b3.values = d.wtPos;
    b3.colour = t::wt;
    b3.source = "T-12 wtX wtY wtZ";
    b.fg.push_back(b3);
    if (d.crossRoutes) {
      const juce::Rectangle<float> r{cr.getRight() + kGapIn, cm - 2.0f, eb.getRight() - kPad - (cr.getRight() + kGapIn), 4.0f};
      b.bar(r, d.crossDepth, t::cross, "T-13 effectiveDepth CROSS");
      if (d.crossFade) b.fade(r);
    }
    if (d.fmRoutes) {
      const juce::Rectangle<float> r{fl.getRight() + kGapIn, c2 - 2.0f, eb.getRight() - kPad - (fl.getRight() + kGapIn), 4.0f};
      b.bar(r, d.fmDepth, t::fm, "T-13 effectiveDepth FM");
      if (d.fmFade) b.fade(r);
    }
  }
  for (const float cy : {c1, c2}) {
    b.link({vb.getRight(), cy}, {eb.getX(), cy});
    if (act) b.glow({vb.getRight(), cy}, {eb.getX(), cy}, t::text, d.gate ? 1.0f : 0.0f, "T-03 gate");
  }

  // ---- balance (base : gains des deux moteurs ; Effective : T-11) ; le gain de l'enveloppe AMP est appliqué juste avant
  const auto bb = tall(cBal);
  b.box(bb, t::textDim);
  const float wtGain = d.balance > 0.0f ? 1.0f - d.balance : 1.0f, fmGain = d.balance < 0.0f ? 1.0f + d.balance : 1.0f;
  b.text(bb, c1, pct(wtGain), false, true, t::wt, Al::Centre);
  b.text(bb, cm, "BAL", true, false, t::text, Al::Left);
  b.text(bb, c2, pct(fmGain), false, true, t::fm, Al::Centre);
  if (act && d.balanceEff) b.ring(ringAt(bb, cm), *d.balanceEff, idx(ParamId::PerfBalance), "T-11 effective");
  b.link({eb.getRight(), c1}, {bb.getX(), c1});
  b.link({eb.getRight(), c2}, {bb.getX(), c2});
  if (act) {
    b.glow({eb.getRight(), c1}, {bb.getX(), c1}, t::wt, d.env, "T-06 envelope");
    b.glow({eb.getRight(), c2}, {bb.getX(), c2}, t::fm, d.env, "T-06 envelope");
  }

  // ---- chaînes : étages dans l'ordre réel, type chargé, Effective du premier paramètre modulé (T-11)
  const auto chain = [&](const std::array<Stage, 3>& st, int col, float cy, juce::Colour lane, int chainIdx) {
    const float cw = (w[static_cast<size_t>(col)] - 2.0f * kChain) / 3.0f;
    float cx = xs[static_cast<size_t>(col)];
    for (size_t k = 0; k < 3; ++k) {
      const juce::Rectangle<float> cb{cx, cy - 14.0f, cw, 28.0f};
      const int slot = st[k].slot == "FLT" ? 0 : (st[k].slot == "DST1" ? 1 : 2);  // ordre réel : la place dépend de Pre / Post
      b.box(cb, st[k].off ? t::textMute : lane, st[k].off, chainIdx * 3 + slot);
      b.text(cb, cy - 6.5f, st[k].slot, false, false, t::textDim, Al::Left);
      b.text(cb, cy + 6.5f, st[k].type, true, false, st[k].off ? t::textMute : lane, Al::Left);
      if (act && !st[k].off && st[k].eff) b.ring(ringAt(cb, cy + 6.5f), *st[k].eff, st[k].effParam, "T-11 effective");
      if (k < 2) b.link({cb.getRight(), cy}, {cb.getRight() + kChain, cy});
      cx += cw + kChain;
    }
  };
  chain(d.wt, cChain, c1, t::wt, 0);
  chain(d.fm, cChain, c2, t::fm, 1);
  b.link({bb.getRight(), c1}, {xs[cChain], c1});
  b.link({bb.getRight(), c2}, {xs[cChain], c2});

  // ---- Cross Audio (après les chaînes locales alignées) : mode et montant de base ; Effective du montant (T-11)
  const auto xb = tall(cXa);
  b.box(xb, t::cross);
  b.text(xb, c1, "CROSS", true, false, t::cross, Al::Left);
  b.text(xb, cm, "AUDIO", false, false, t::cross, Al::Left);
  {
    const juce::String word = modeWord(d.crossMode, d.amWtToFm);
    const juce::String full = d.crossMode == 0 ? word : word + " " + pct(d.crossAmount);  // Mix : montant sans effet (Engine.cpp)
    b.text(xb, c2, tw(full, false, false) + 2.0f * kPad <= xb.getWidth() ? full : word, false, false, t::text, Al::Left);
  }
  if (act && d.crossMode != 0 && d.crossAmountEff) b.ring(ringAt(xb, c1), *d.crossAmountEff, idx(ParamId::CrossAudioAmount), "T-11 effective");
  b.link({right(cChain), c1}, {xb.getX(), c1});
  b.link({right(cChain), c2}, {xb.getX(), c2});

  // ---- chaîne globale, gain de sortie et limiteur, sortie
  chain(d.gl, cGlob, cm, t::text, 2);
  b.link({xb.getRight(), cm}, {xs[cGlob], cm});
  const auto ob = tall(cOut);
  b.box(ob, t::textDim);
  b.text(ob, c1, "GAIN", true, false, t::text, Al::Left);
  {
    const juce::String g1 = juce::String(d.outGainDb, 1) + " dB", g0 = juce::String(juce::roundToInt(d.outGainDb)) + " dB";
    b.text(ob, cm, tw(g1, false, true) + 2.0f * kPad <= ob.getWidth() ? g1 : g0, false, true, t::text, Al::Left);
  }
  b.text(ob, c2, d.limiter ? "LIM ON" : "LIM OFF", false, false, d.limiter ? t::warn : t::textMute, Al::Left);
  if (act && d.outGainEff) b.ring(ringAt(ob, c1), *d.outGainEff, idx(ParamId::OutGain), "T-11 effective");
  b.link({right(cGlob), cm}, {ob.getX(), cm});
  const auto pb = tall(cPeak);
  b.box(pb, t::textDim);
  const auto outTitle = b.text(pb, c1, "OUTPUT", true, false, t::text, Al::Left);
  b.link({ob.getRight(), cm}, {pb.getX(), cm});
  if (mode == Mode::Reactive) {
    if (act) {
      // R2-I (INC-10, RI-HOLD-04) : le chiffre est la crête tenue (lisible), la barre et la lueur suivent le dernier bloc ;
      // rouge au-delà de 0 dBFS seulement (CD-05), chacun d'après sa propre valeur
      const float shown = d.peakHoldDb.value_or(d.peakDb);
      const juce::Colour pc = d.peakDb > 0.0f ? t::alert : tok2::measure, tc = shown > 0.0f ? t::alert : tok2::measure;
      b.text(pb, cm - 2.0f, peakText(shown), false, true, tc, Al::Left, Layer::Activity, "T-17 peak");
      if (d.peakHoldDb) b.textAt(pb, outTitle.getRight() + kGapIn, c1, "HOLD", false, false, t::textMute, Layer::Activity, "T-17 peak");
      b.bar({pb.getX() + kPad, cm + 6.0f, pb.getWidth() - 2.0f * kPad, 3.0f}, peakNorm(d.peakDb), pc, "T-17 peak");
      b.glow({ob.getRight(), cm}, {pb.getX(), cm}, t::text, peakNorm(d.peakDb), "T-17 peak");
      float cx = pb.getX() + kPad;
      cx = b.chip(pb, cx, c2, "LIM", d.limHit, t::warn, "T-20 limiterHits").getRight() + 3.0f;
      cx = b.chip(pb, cx, c2, "ELP", d.elpHit, t::alert, "T-20 elpHits").getRight() + 3.0f;
      b.chip(pb, cx, c2, "CLIP", d.clipHit, t::alert, "T-20 outputClampHits");
    } else {
      b.text(pb, cm, "NO DATA", false, false, t::textMute, Al::Left, Layer::Source, "B2-06 availability");
    }
  }

  // ---- états (TEL-05) : trois éléments distincts, chacun de sa seule source
  {
    const float cs = y0 + 74.0f;
    const juce::Rectangle<float> row{area.getX(), cs - kRow * 0.5f, area.getWidth(), kRow};
    float sx = area.getX() + 2.0f;
    const auto seg = [&](const juce::String& key, const juce::String& value, juce::Colour col, const char* src) {
      sx = b.textAt(row, sx, cs, key, false, false, t::textMute, Layer::States, src).getRight() + 5.0f;
      sx = b.textAt(row, sx, cs, value, true, false, col, Layer::States, src).getRight() + 18.0f;
    };
    seg(d.transportKey, d.transport, t::text, "T-05 transportState");
    seg(d.executionKey, d.execution, d.authorized ? t::warn : t::textDim, "T-05 autonomyAuthorized");
    seg(d.outputKey, d.output, d.output == "SIGNAL" ? t::text : t::textMute, "T-17 peak");
  }

  // ---- SRC (TEL-06) : point de prélèvement, et ce qui n'est pas publié
  {
    const float cs = y0 + 89.0f;
    const juce::Rectangle<float> row{area.getX(), cs - kRow * 0.5f, area.getWidth(), kRow};
    const juce::String sep = juce::String::fromUTF8("  \xc2\xb7  ");
    juce::StringArray cand;
    if (mode == Mode::Off) {
      cand.add("SRC  registry (structure, types, base values) and published states" + sep + "REACTIVE OFF");
      cand.add("SRC  registry and published states" + sep + "REACTIVE OFF");
    } else if (!d.live) {
      cand.add("SRC  engine telemetry" + sep + "NO DATA (" + d.unavailable + ")");
      cand.add("SRC  engine telemetry" + sep + "NO DATA");
    } else {
      cand.add("SRC  engine telemetry" + sep + "peak: final output, block peak" + sep + "no per-stage signal level (not published)");
      cand.add("SRC  engine telemetry" + sep + "peak at final output" + sep + "no per-stage level (not published)");
      cand.add("SRC  telemetry" + sep + "peak at final output" + sep + "no per-stage level");
    }
    // départ décalé : le repère d'angle bas gauche de la monture occupe les premiers pixels de la ligne
    constexpr float kSrcX = 12.0f;
    juce::String chosen = cand[cand.size() - 1];
    for (const auto& c : cand)
      if (kSrcX + tw(c, false, false) + 4.0f <= area.getWidth()) {
        chosen = c;
        break;
      }
    b.textAt(row, area.getX() + kSrcX, cs, chosen, false, false, t::textMute, Layer::Source, "source");
  }
  b.finish();
  return s;
}

void paintFlow(juce::Graphics& g, const Scene& s, Pass pass) {
  const auto clip = g.getClipBounds().toFloat();
  const auto pathOf = [](const Item& it) {
    juce::Path p;
    p.startNewSubPath(it.pts.front());
    for (size_t k = 1; k < it.pts.size(); ++k) p.lineTo(it.pts[k]);
    return p;
  };
  for (const auto& it : s.items) {
    const bool activity = it.layer == Layer::Activity;
    if ((pass == Pass::Static && activity) || (pass == Pass::Activity && !activity)) continue;
    if (pass != Pass::All) {  // hors de la zone de rognage : rien à dessiner
      auto b = it.box;
      if (!it.pts.empty()) {
        b = juce::Rectangle<float>(it.pts.front(), it.pts.front());
        for (const auto& p : it.pts) b = b.getUnion(juce::Rectangle<float>(p, p));
      }
      if (!b.expanded(6.0f).intersects(clip)) continue;
    }
    switch (it.kind) {
      case Item::Kind::Box:
        g.setColour(kBoxFill);
        g.fillRoundedRectangle(it.box, 3.0f);
        g.setColour(it.colour.withAlpha(0.55f));
        g.drawRoundedRectangle(it.box.reduced(0.5f), 3.0f, 1.0f);
        break;
      case Item::Kind::Hatch:
        draw::hatch(g, it.box, it.colour, 5.0f);
        break;
      case Item::Kind::Link: {
        if (it.pts.size() < 2) break;
        g.setColour(it.colour);
        g.strokePath(pathOf(it), juce::PathStrokeType(1.2f));
        const auto a = it.pts[it.pts.size() - 2], e = it.pts.back();
        const float len = a.getDistanceFrom(e);
        if (len < 1.0f) break;
        const juce::Point<float> u = (e - a) / len, n{-u.y, u.x};
        juce::Path h;
        h.addTriangle(e, e - u * 4.0f + n * 2.5f, e - u * 4.0f - n * 2.5f);
        g.fillPath(h);
        break;
      }
      case Item::Kind::Glow: {
        if (it.pts.size() < 2 || it.value <= 0.001f) break;
        const auto p = pathOf(it);
        juce::Graphics::ScopedSaveState keep(g);
        if (pass == Pass::Activity)  // dessinée par-dessus l'image de la structure : jamais sur les blocs (ordre de la scène)
          for (const auto& other : s.items)
            if (other.kind == Item::Kind::Box) g.excludeClipRegion(other.box.getSmallestIntegerContainer());
        g.setColour(it.colour.withAlpha(0.10f + 0.25f * it.value));
        g.strokePath(p, juce::PathStrokeType(2.0f + 4.0f * it.value, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour(it.colour.withAlpha(0.30f + 0.65f * it.value));
        g.strokePath(p, juce::PathStrokeType(1.4f));
        break;
      }
      case Item::Kind::Text:
        g.setFont(fontOf(it));
        g.setColour(it.colour);
        g.drawText(it.text, it.box, juce::Justification::centredLeft, false);
        break;
      case Item::Kind::Bar:
        g.setColour(t::track);
        g.fillRoundedRectangle(it.box, 1.0f);
        if (it.value > 0.0f) {
          g.setColour(it.colour);
          g.fillRoundedRectangle(it.box.withWidth(std::max(1.0f, it.box.getWidth() * it.value)), 1.0f);
        }
        break;
      case Item::Kind::Bars3: {
        const float bw = (it.box.getWidth() - 4.0f) / 3.0f;
        for (size_t k = 0; k < 3; ++k) {
          const juce::Rectangle<float> r{it.box.getX() + static_cast<float>(k) * (bw + 2.0f), it.box.getY(), bw, it.box.getHeight()};
          g.setColour(t::track);
          g.fillRect(r);
          const float v = juce::jlimit(0.0f, 1.0f, std::isfinite(it.values[k]) ? it.values[k] : 0.0f);
          g.setColour(it.colour);
          g.fillRect(r.withTop(r.getBottom() - std::max(1.0f, r.getHeight() * v)));
        }
        break;
      }
      case Item::Kind::Ring: {
        const auto c = it.box.getCentre();
        const float r = it.box.getWidth() * 0.5f - 0.5f;
        const float a0 = -0.75f * juce::MathConstants<float>::pi, a1 = 0.75f * juce::MathConstants<float>::pi;
        draw::arc(g, c, r, a0, a1, 1.4f, t::track);
        if (it.value > 0.0f) draw::arc(g, c, r, a0, a0 + (a1 - a0) * it.value, 2.0f, it.colour);
        break;
      }
      case Item::Kind::Chip:
        if (it.on) {
          g.setColour(it.colour.withAlpha(0.9f));
          g.fillRoundedRectangle(it.box, 2.0f);
          g.setColour(t::carbon);
        } else {
          g.setColour(t::textMute.withAlpha(0.55f));
          g.drawRoundedRectangle(it.box.reduced(0.5f), 2.0f, 1.0f);
          g.setColour(t::textMute);
        }
        g.setFont(fontOf(it));
        g.drawText(it.text, it.box, juce::Justification::centred, false);
        break;
      case Item::Kind::Led:
        draw::recessedLed(g, it.box.getCentre(), it.box.getWidth() * 0.5f, it.on ? 2 : 1, it.colour);
        break;
    }
  }
}

std::uint64_t staticSignature(const Scene& s) {
  std::uint64_t h = 1469598103934665603ull;  // FNV-1a
  const auto mix = [&h](std::uint64_t v) {
    for (int k = 0; k < 8; ++k) {
      h ^= (v >> (8 * k)) & 0xffu;
      h *= 1099511628211ull;
    }
  };
  mix(static_cast<std::uint64_t>(s.mode));
  mix(static_cast<std::uint64_t>(juce::roundToInt(s.area.getWidth() * 4.0f)));
  mix(static_cast<std::uint64_t>(juce::roundToInt(s.area.getHeight() * 4.0f)));
  for (const auto& it : s.items) {
    if (it.layer == Layer::Activity) continue;
    mix(static_cast<std::uint64_t>(it.kind));
    mix(static_cast<std::uint64_t>(juce::roundToInt(it.box.getX() * 4.0f)) ^ (static_cast<std::uint64_t>(juce::roundToInt(it.box.getWidth() * 4.0f)) << 32));
    mix(static_cast<std::uint64_t>(juce::roundToInt(it.box.getY() * 4.0f)) ^ (static_cast<std::uint64_t>(juce::roundToInt(it.box.getHeight() * 4.0f)) << 32));
    mix(it.colour.getARGB());
    mix(static_cast<std::uint64_t>(it.text.hashCode64()));
    mix((it.bold ? 1u : 0u) | (it.mono ? 2u : 0u));
  }
  return h;
}

std::vector<juce::Rectangle<float>> changingZones(const Scene& s) {
  std::vector<juce::Rectangle<float>> z;
  for (const auto& it : s.items) {
    if (it.layer != Layer::Activity) continue;
    juce::Rectangle<float> r = it.box;
    if (!it.pts.empty()) {
      r = juce::Rectangle<float>(it.pts.front(), it.pts.front());
      for (const auto& p : it.pts) r = r.getUnion(juce::Rectangle<float>(p, p));
    }
    z.push_back(r.expanded(it.kind == Item::Kind::Glow ? 4.0f : 1.5f));
  }
  return z;
}

}  // namespace sbd::r2::flow
