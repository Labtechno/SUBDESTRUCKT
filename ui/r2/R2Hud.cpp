// SUBDESTRUCKT — ARCH-UI-04-R2-B2 — Cybernetic HUD R1 (LAB-A04), peintre partagé des neuf variantes (extrait du Component Lab R1).
// Verre optique profond, monture usinée, repères d'angle, rails gradués, réticules fonctionnels, typographie technique,
// hiérarchie stricte. Nature de chaque donnée signalée par une pastille : BASE (valeur configurée, carré plein du domaine),
// EFF (valeur effective, losange MOD), MEAS (mesure, crochets), INDICATIVE (dérivé non fiable), STATE (état publié).
// Aucune donnée inventée, aucune animation, aucune nouvelle télémétrie ; DEMO DATA dans le laboratoire.
#include <cmath>

#include "ui/r2/R2Hud.h"

namespace sbd::r2 {

namespace {
juce::String minusSign() { return juce::String::fromUTF8("\xe2\x88\x92"); }
juce::String dbTextR1(float db) {
  if (db <= -119.0f) return "-inf";
  return (db < 0.0f ? minusSign() : juce::String("+")) + juce::String(std::abs(db), 1);
}
float meterNormR1(float db) { return juce::jlimit(0.0f, 1.0f, (db + 60.0f) / 66.0f); }

struct Chip {
  juce::String text;
  juce::Colour colour;
  int shape;
};

float chipWidth(const Chip& c) {
  if (c.text.isEmpty()) return 13.0f;  // pastille réduite à sa forme
  const auto f = labelFont(8.5f, true).withExtraKerningFactor(0.06f);
  return draw::textWidth(f, c.text) + (c.shape == 3 ? 8.0f : 15.0f);
}

// R2-E (E-07b, EC-46) : place du titre dans l'en-tête. Réduit les pastilles quand la place manque (règle d'origine),
// puis rend la largeur libre à gauche des pastilles et la largeur que demande le titre.
struct TitleFit {
  float available = 0.0f, needed = 0.0f;
};
TitleFit titleFit(float headWidth, const juce::String& title, std::vector<Chip>& chips) {
  float need = draw::textWidth(draw::hudTitleFont(10.5f), title) + 20.0f;
  for (const auto& c : chips) need += chipWidth(c) + 4.0f;
  if (need > headWidth)
    for (auto& c : chips) c.text = c.text == "DEMO DATA" ? juce::String("DEMO") : (c.shape == 3 ? c.text : juce::String());
  float used = 0.0f;
  for (const auto& c : chips) used += chipWidth(c) + 4.0f;
  return {headWidth - 12.0f - used - 2.0f, draw::textWidth(draw::hudTitleFont(10.5f), title)};
}
// graticule instrumental : grille mineure discrète, axes majeurs, graduations sur les axes
void hudGrid(juce::Graphics& g, juce::Rectangle<float> r, int nx, int ny, bool centreAxes, bool day = false) {
  g.setColour((day ? juce::Colour(0xff8397a5) : tok2::grid).withAlpha(day ? 0.35f : 0.7f));
  for (int i = 1; i < nx; ++i) g.drawVerticalLine(juce::roundToInt(r.getX() + r.getWidth() * static_cast<float>(i) / static_cast<float>(nx)), r.getY(), r.getBottom());
  for (int j = 1; j < ny; ++j) g.drawHorizontalLine(juce::roundToInt(r.getY() + r.getHeight() * static_cast<float>(j) / static_cast<float>(ny)), r.getX(), r.getRight());
  g.setColour(day ? juce::Colour(0xff8094a3) : tok2::gridStrong);
  g.drawRect(r, 1.0f);
  if (centreAxes) {
    const float cx = r.getCentreX(), cy = r.getCentreY();
    g.drawHorizontalLine(juce::roundToInt(cy), r.getX(), r.getRight());
    g.drawVerticalLine(juce::roundToInt(cx), r.getY(), r.getBottom());
    for (int i = 0; i <= nx * 5; ++i) {  // graduations mineures sur l'axe horizontal
      const float x = r.getX() + r.getWidth() * static_cast<float>(i) / static_cast<float>(nx * 5);
      g.drawLine(x, cy - (i % 5 == 0 ? 3.0f : 1.5f), x, cy + (i % 5 == 0 ? 3.0f : 1.5f), 0.8f);
    }
    for (int j = 0; j <= ny * 5; ++j) {
      const float y = r.getY() + r.getHeight() * static_cast<float>(j) / static_cast<float>(ny * 5);
      g.drawLine(cx - (j % 5 == 0 ? 3.0f : 1.5f), y, cx + (j % 5 == 0 ? 3.0f : 1.5f), y, 0.8f);
    }
  }
}

void glowPath(juce::Graphics& g, const juce::Path& p, juce::Colour c, float w) {
  g.setColour(c.withAlpha(tok2::glowMax * 0.35f));
  g.strokePath(p, juce::PathStrokeType(w * 3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  g.setColour(c);
  g.strokePath(p, juce::PathStrokeType(w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void diamond(juce::Graphics& g, juce::Point<float> p, float d, juce::Colour c) {
  juce::Path dia;
  dia.addQuadrilateral(p.x, p.y - d, p.x + d, p.y, p.x, p.y + d, p.x - d, p.y);
  g.setColour(c);
  g.fillPath(dia);
  g.setColour(t::carbon);
  g.strokePath(dia, juce::PathStrokeType(0.8f));
}

void scaleText(juce::Graphics& g, const juce::String& s, juce::Rectangle<float> r, juce::Justification j) {
  g.setFont(valueFont(8.5f));
  g.setColour(t::textMute);
  g.drawText(s, r, j, false);
}

// B2-06 (INT-10) : mesure indisponible, texte d'état au centre de la zone de mesure (aucune trace)
void unavailableText(juce::Graphics& g, const juce::String& s, juce::Rectangle<float> r) {
  g.setFont(valueFont(10.0f));
  g.setColour(t::textDim);
  g.drawFittedText(s, r.reduced(6.0f).toNearestInt(), juce::Justification::centred, 2, 1.0f);
}
}  // namespace

namespace {
// BASE d'un paramètre neutre : gris titane clair, jamais le blanc réservé à la mesure (MEAS)
juce::Colour baseColour(Domain d) { return d == Domain::Neutral ? t::textDim : domainColour(d); }
}  // namespace

void r1Numeric(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Scope(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Spectrum(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Wavetable(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Curve(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Envelope(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Meter(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r);
void r1Rows(juce::Graphics& g, const HudView& hv, const HudRowsLayout& rl);

Chip chipOf(HudNature n, Domain d) {
  switch (n) {
    case HudNature::Base: return {"BASE", baseColour(d), 0};
    case HudNature::Eff: return {"EFF", tok2::effective, 1};
    case HudNature::Meas: return {"MEAS", tok2::measure, 2};
    case HudNature::Indicative: return {"INDICATIVE", t::warn, 3};
    case HudNature::State: return {"STATE", t::textDim, 4};
    case HudNature::Lvl: break;
  }
  return {"LVL", tok2::measure, 4};
}

// en-tête (onglet, titre, pastilles), rail, pied SRC : r = zone du verre réduite (in) ; renvoie la zone de contenu
std::vector<Chip> chipsOf(const HudView& hv) {
  switch (hv.variant) {
    case HudVariant::Numeric:
      if (hv.data.measure) return {{"MEAS", tok2::measure, 2}};
      return {{"BASE", baseColour(hv.domain), 0}, {"EFF", tok2::effective, 1}};
    case HudVariant::Wavetable: return {{"BASE", baseColour(hv.domain), 0}, {"EFF", tok2::effective, 1}};
    case HudVariant::Scope:
    case HudVariant::Meter: return {{"MEAS", tok2::measure, 2}};
    case HudVariant::Spectrum: return {{"INDICATIVE", t::warn, 3}};
    case HudVariant::ModCurve: return {{"BASE", baseColour(hv.domain), 0}, {"EFF", tok2::effective, 1}};
    case HudVariant::Envelope: return {{"BASE", baseColour(hv.domain), 0}, {"LVL", tok2::measure, 4}};
    case HudVariant::Autonomy:
    case HudVariant::Diagnostic: return {{"STATE", t::textDim, 4}};
  }
  return {};
}

juce::Rectangle<float> mountChrome(juce::Graphics& g, juce::Rectangle<float> in, Domain domain, const juce::String& title, const juce::String& source,
                                   std::vector<Chip> chips, bool demo, bool day = false) {
  const auto accent = domainColour(domain);
  // en-tête : onglet du domaine, titre en capitales techniques, pastilles de nature de donnée, DEMO DATA
  auto head = in.removeFromTop(16.0f);
  juce::Path tabP;
  tabP.addQuadrilateral(head.getX(), head.getY() + 3.0f, head.getX() + 7.0f, head.getY() + 3.0f, head.getX() + 4.0f, head.getBottom() - 3.0f,
                        head.getX() - 3.0f, head.getBottom() - 3.0f);
  g.setColour(accent);
  g.fillPath(tabP);
  g.setFont(draw::hudTitleFont(10.5f));
  g.setColour(t::text);
  if (demo) chips.push_back({"DEMO DATA", t::warn, 3});
  // place insuffisante : pastilles de nature réduites à leur forme, DEMO DATA abrégé (jamais supprimé)
  const auto fit = titleFit(head.getWidth(), title, chips);
  if (fit.needed <= fit.available) {
    g.drawText(title, head.withTrimmedLeft(12.0f), juce::Justification::centredLeft, false);
  } else {  // E-07b (EC-46) : le titre ne passe jamais sous les pastilles ; resserré jusqu'à 80 %, sinon points de suspension
    const float scale = fit.available / fit.needed;
    if (scale >= 0.80f) g.setFont(draw::hudTitleFont(10.5f).withHorizontalScale(scale * 0.99f));
    g.drawText(title, head.withTrimmedLeft(12.0f).withWidth(std::max(0.0f, fit.available)), juce::Justification::centredLeft, scale < 0.80f);
  }
  if (day)
    for (auto& chip : chips)
      if (chip.text == "EFF" || chip.text == "STATE" || chip.text == "INDICATIVE")
        chip.colour = juce::Colour(0xffdce2e6);
  float x = head.getRight();
  for (auto it = chips.rbegin(); it != chips.rend(); ++it) {
    x -= chipWidth(*it);
    draw::hudChip(g, x, head.getY() + 2.0f, it->text, it->colour, it->shape, day);
    x -= 4.0f;
  }
  // rail sous l'en-tête
  in.removeFromTop(4.0f);
  g.setColour(day ? juce::Colour(0xff738693) : tok2::hudRail);
  g.drawHorizontalLine(juce::roundToInt(in.getY()), in.getX(), in.getRight());
  g.fillRect(in.getX(), in.getY() - 1.0f, 18.0f, 2.0f);
  in.removeFromTop(6.0f);
  // pied : source (secondaire, obligatoire)
  auto foot = in.removeFromBottom(12.0f);
  g.setColour(day ? juce::Colour(0xff738693) : tok2::hudRail);
  g.drawHorizontalLine(juce::roundToInt(foot.getY() - 3.0f), foot.getX(), foot.getRight());
  g.setFont(valueFont(8.5f, true));
  g.setColour(day ? t::text : t::textMute);
  g.drawText("SRC", foot.withWidth(24.0f), juce::Justification::centredLeft, false);
  g.setFont(labelFont(9.0f));
  g.setColour(day ? t::text : t::textDim);
  g.drawText(source, foot.withTrimmedLeft(26.0f), juce::Justification::centredLeft, true);
  in.removeFromBottom(6.0f);
  return in;
}

juce::Rectangle<float> HudMountCache::paint(juce::Graphics& g, juce::Rectangle<int> local, const juce::String& key,
                                           const std::function<juce::Rectangle<float>(juce::Graphics&)>& draw) {
  const float scale = juce::jlimit(0.25f, 4.0f, g.getInternalContext().getPhysicalPixelScaleFactor());
  if (local.isEmpty()) return {};
  // l'image n'est utilisée que si la monture tombe sur un nombre entier de pixels physiques (échelle 1, 2, 3, ou zoom et
  // taille compatibles) : sinon elle serait rééchantillonnée et perdrait sa netteté ; la monture est alors peinte directement
  const float fw = static_cast<float>(local.getWidth()) * scale, fh = static_cast<float>(local.getHeight()) * scale;
  if (std::abs(fw - std::round(fw)) > 0.01f || std::abs(fh - std::round(fh)) > 0.01f) return draw(g);
  if (!image_.isValid() || key != key_ || local != local_ || scale != scale_) {
    const int w = juce::jmax(1, juce::roundToInt(fw)), h = juce::jmax(1, juce::roundToInt(fh));
    if (!image_.isValid() || image_.getWidth() != w || image_.getHeight() != h) image_ = juce::Image(juce::Image::ARGB, w, h, true);
    else image_.clear(image_.getBounds());
    juce::Graphics ig(image_);
    ig.addTransform(juce::AffineTransform::translation(static_cast<float>(-local.getX()), static_cast<float>(-local.getY()))
                        .scaled(static_cast<float>(w) / static_cast<float>(local.getWidth()), static_cast<float>(h) / static_cast<float>(local.getHeight())));
    content_ = draw(ig);
    key_ = key;
    local_ = local;
    scale_ = scale;
  }
  juce::Graphics::ScopedSaveState save(g);
  g.setOpacity(1.0f);
  g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);  // un pixel d'image pour un pixel physique : aucun lissage
  g.drawImage(image_, local.toFloat());
  return content_;
}

void paintHud(juce::Graphics& g, const HudView& hv, HudMountCache* mount) {
  if (hv.flat) mount = nullptr;  // cadre plat (DB2-12 B) : peu coûteux à peindre, souvent pleine page : une image coûterait plus cher
  const auto accent = domainColour(hv.domain);
  auto r = hv.local.toFloat().reduced(1.0f);
  const bool primary = hv.variant == HudVariant::Scope || hv.variant == HudVariant::Meter || hv.variant == HudVariant::Wavetable || hv.variant == HudVariant::Numeric;
  const auto frame = [&](juce::Graphics& gg) {
    if (hv.flat) draw::hudFrameFlat(gg, r);
    else draw::hudFrame(gg, r, accent, primary, hv.day);
  };
  auto in = r.reduced(4.0f).reduced(11.0f, 8.0f);
  const bool rowsVariant = hv.variant == HudVariant::Autonomy || hv.variant == HudVariant::Diagnostic;
  const bool bare = (rowsVariant && r.getHeight() < kHudRowsCompactH) || (hv.variant == HudVariant::Numeric && r.getHeight() < 70.0f);
  if (bare) {  // lectures compactes : encadrement seul, gardé en image lui aussi
    if (mount != nullptr)
      mount->paint(g, hv.local, juce::String("bare|") + juce::String(static_cast<int>(hv.domain)) + (primary ? "|p" : "|s") + (hv.flat ? "|f" : "|r") + (hv.day ? "|day" : ""), [&](juce::Graphics& gg) {
        frame(gg);
        return in;
      });
    else frame(g);
  }
  if (rowsVariant && r.getHeight() < kHudRowsCompactH) {  // R2-C : lignes seules (titre porté par la plaque, source en infobulle)
    r1Rows(g, hv, hudRowsLayout(hv.local, hv.data));
    return;
  }
  if (hv.variant == HudVariant::Numeric && r.getHeight() < 70.0f) {  // afficheur de barre : titre, valeur, nature, DEMO DATA sur une ligne
    const auto f = draw::hudTitleFont(kHudBarTitlePx);
    g.setFont(f);
    g.setColour(t::textDim);
    if (hv.data.held && hv.data.unavailable.isEmpty()) {  // R2-I (INC-10) : crête tenue, mention HOLD sous le titre
      const auto two = hudBarTitleLines(hv.local);
      g.drawText(hv.data.title, two.first, juce::Justification::centredLeft, false);
      g.setColour(t::textMute);
      g.drawText("HOLD", two.second, juce::Justification::centredLeft, false);
    } else {
      g.drawText(hv.data.title, in.withWidth(48.0f), juce::Justification::centredLeft, false);
    }
    float x = in.getRight();
    if (hv.data.demo) {
      const Chip c{"DEMO", t::warn, 3};
      x -= chipWidth(c);
      draw::hudChip(g, x, in.getCentreY() - 6.0f, c.text, c.colour, c.shape, hv.day);
      x -= 4.0f;
    }
    const Chip n = hv.data.measure ? Chip{"MEAS", tok2::measure, 2} : Chip{"BASE", baseColour(hv.domain), 0};
    x -= chipWidth(n);
    draw::hudChip(g, x, in.getCentreY() - 6.0f, n.text, n.colour, n.shape, hv.day);
    auto v = juce::Rectangle<float>(in.getX() + 48.0f, in.getY(), x - in.getX() - 52.0f, in.getHeight());
    g.setFont(labelFont(10.0f));
    g.setColour(t::textDim);
    if (hv.data.unit.isNotEmpty()) g.drawText(hv.data.unit, v.removeFromRight(30.0f), juce::Justification::centredLeft, false);  // sans unité (NO DATA) : la valeur prend la place
    g.setFont(valueFont(kHudBarValuePx, true));
    // B2-06 : une mesure indisponible est un état, pas une mesure (même règle que r1Numeric)
    g.setColour(hv.data.unavailable.isNotEmpty() ? t::textDim : (hv.data.alert ? t::alert : (hv.data.measure ? tok2::measure : t::text)));
    g.drawText(hv.data.value, v, juce::Justification::centredRight, false);
    return;
  }

  std::vector<Chip> chips = chipsOf(hv);
  if (mount != nullptr) {
    juce::String key = juce::String(static_cast<int>(hv.variant)) + "|" + juce::String(static_cast<int>(hv.domain)) + (hv.flat ? "|f|" : "|r|") + (hv.data.demo ? "d|" : "-|") +
                       hv.data.title + "|" + hv.data.source + (hv.day ? "|day" : "");
    in = mount->paint(g, hv.local, key, [&](juce::Graphics& gg) {
      frame(gg);
      return mountChrome(gg, in, hv.domain, hv.data.title, hv.data.source, chips, hv.data.demo, hv.day);
    });
  } else {
    frame(g);
    in = mountChrome(g, in, hv.domain, hv.data.title, hv.data.source, chips, hv.data.demo, hv.day);
  }
  switch (hv.variant) {
    case HudVariant::Numeric: r1Numeric(g, hv, in); break;
    case HudVariant::Scope: r1Scope(g, hv, in); break;
    case HudVariant::Spectrum: r1Spectrum(g, hv, in); break;
    case HudVariant::Wavetable: r1Wavetable(g, hv, in); break;
    case HudVariant::ModCurve: r1Curve(g, hv, in); break;
    case HudVariant::Envelope: r1Envelope(g, hv, in); break;
    case HudVariant::Meter: r1Meter(g, hv, in); break;
    case HudVariant::Autonomy:
    case HudVariant::Diagnostic: r1Rows(g, hv, hudRowsLayout(hv.local, hv.data)); break;
  }
}

std::pair<juce::Rectangle<float>, juce::Rectangle<float>> hudBarTitleLines(juce::Rectangle<int> local) {
  // zone du titre de l'afficheur de barre (48 px), étendue de 2 px en haut et en bas : deux lignes de 11 px
  auto z = local.toFloat().reduced(1.0f).reduced(4.0f).reduced(11.0f, 8.0f).withWidth(48.0f).expanded(0.0f, 2.0f);
  const auto top = z.removeFromTop(z.getHeight() * 0.5f);
  return {top, z};
}

float hudBarValueWidth(juce::Rectangle<int> local, const DisplayData& d) {
  // même calcul que la branche « afficheur de barre » de paintHud : titre 48, pastilles à droite, unité 30
  const auto in = local.toFloat().reduced(1.0f).reduced(4.0f).reduced(11.0f, 8.0f);
  float x = in.getRight();
  if (d.demo) x -= chipWidth({"DEMO", t::warn, 3}) + 4.0f;
  x -= chipWidth(d.measure ? Chip{"MEAS", tok2::measure, 2} : Chip{"BASE", t::text, 0});
  return x - in.getX() - 52.0f - (d.unit.isNotEmpty() ? 30.0f : 0.0f);
}

HudRowsLayout hudRowsLayout(juce::Rectangle<int> local, const DisplayData& d) {
  HudRowsLayout L;
  const auto r = local.toFloat().reduced(1.0f);
  const size_t n = d.rows.size();
  L.compact = r.getHeight() < kHudRowsCompactH;
  float slack = 0.0f;
  if (L.compact) {
    L.area = r.reduced(4.0f).reduced(8.0f, 2.0f);
    L.rowH = 13.0f;
  } else {  // zone de contenu de mountChrome (en-tête 16 + 4 + 6, pied 12 + 6)
    L.area = r.reduced(4.0f).reduced(11.0f, 8.0f).withTrimmedTop(26.0f).withTrimmedBottom(18.0f);
    L.rowH = std::max(15.0f, std::min(20.0f, L.area.getHeight() / static_cast<float>(std::max<size_t>(1, n))));
    slack = 6.0f;  // espace libre au-dessus du pied
  }
  const size_t cap = static_cast<size_t>(std::max(0.0f, std::floor((L.area.getHeight() + slack + 0.5f) / L.rowH)));
  std::vector<bool> keep(n, true);
  size_t count = n;
  for (int level = 1; level >= 0 && count > cap; --level)  // les lignes secondaires cèdent d'abord, depuis la fin
    for (size_t i = n; i-- > 0 && count > cap;)
      if (keep[i] && (d.rows[i].level != 0) == (level == 1)) {
        keep[i] = false;
        --count;
      }
  for (size_t i = 0; i < n; ++i)
    if (keep[i]) L.shown.push_back(i);
  L.hidden = static_cast<int>(n - L.shown.size());
  return L;
}

// 1. valeur numérique : lecture principale, échelle instrumentale, repères BASE (triangle) et EFF (losange)
void r1Numeric(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = baseColour(hv.domain);
  const bool compact = r.getHeight() < 44.0f;
  const auto vf = valueFont(compact ? 17.0f : 27.0f, true);
  const float vw = draw::textWidth(vf, hv.data.value);
  if (compact) {
    g.setFont(vf);
    g.setColour(hv.data.unavailable.isNotEmpty() ? t::textDim : (hv.data.alert ? t::alert : tok2::measure));  // B2-06 : état, pas mesure
    g.drawText(hv.data.value, r.withTrimmedRight(34.0f), juce::Justification::centredRight, false);
    auto unit = r.withTrimmedLeft(r.getWidth() - 32.0f);
    if (hv.data.held && hv.data.unavailable.isEmpty()) {
      // R2-I (INC-10) : crête tenue : l'unité et la mention HOLD l'une sous l'autre, à droite de la lecture (la zone
      // de la valeur est inchangée)
      unit = unit.withSizeKeepingCentre(unit.getWidth(), std::max(unit.getHeight(), 21.0f));
      g.setFont(labelFont(10.0f));
      g.setColour(t::textDim);
      g.drawText(hv.data.unit, unit.removeFromTop(unit.getHeight() * 0.5f), juce::Justification::centredLeft, false);
      g.setFont(labelFont(kHudBarTitlePx, true));
      g.setColour(t::textMute);
      g.drawText("HOLD", unit, juce::Justification::centredLeft, false);
      return;
    }
    g.setFont(labelFont(10.0f));
    g.setColour(t::textDim);
    g.drawText(hv.data.unit, unit, juce::Justification::centredLeft, false);
    return;
  }
  auto top = r.removeFromTop(r.getHeight() * 0.52f);
  auto line = top.withSizeKeepingCentre(vw + 50.0f, 32.0f);
  g.setFont(vf);
  g.setColour(t::text);
  g.drawText(hv.data.value, line.removeFromLeft(vw), juce::Justification::centredLeft, false);
  g.setFont(labelFont(12.0f));
  g.setColour(t::textDim);
  g.drawText(hv.data.unit, line.withTrimmedLeft(6.0f), juce::Justification::centredLeft, false);
  // échelle : rail encastré, graduations, bornes
  auto scale = r.removeFromTop(30.0f).reduced(8.0f, 0.0f);
  const auto rail = juce::Rectangle<float>(scale.getX(), scale.getY() + 10.0f, scale.getWidth(), 5.0f);
  g.setColour(tok2::groove);
  g.fillRoundedRectangle(rail, 2.0f);
  g.setColour(tok2::hudRail);
  for (int k = 0; k <= 20; ++k) {
    const float xx = rail.getX() + rail.getWidth() * static_cast<float>(k) / 20.0f;
    g.drawLine(xx, rail.getBottom() + 1.0f, xx, rail.getBottom() + (k % 5 == 0 ? 5.0f : 2.5f), 0.8f);
  }
  if (hv.data.baseNorm >= 0.0f) {
    const float bx = rail.getX() + rail.getWidth() * hv.data.baseNorm;
    g.setColour(accent.withAlpha(0.85f));
    g.fillRoundedRectangle(rail.withRight(bx).reduced(0.0f, 1.0f), 1.5f);
    juce::Path tri;
    tri.addTriangle(bx - 4.0f, rail.getY() - 7.0f, bx + 4.0f, rail.getY() - 7.0f, bx, rail.getY() - 1.0f);
    g.setColour(accent);
    g.fillPath(tri);
  }
  if (hv.data.effNorm >= 0.0f) {
    const float ex = rail.getX() + rail.getWidth() * hv.data.effNorm;
    diamond(g, {ex, rail.getBottom() + 8.0f}, 3.6f, tok2::effective);
    g.setColour(tok2::effective.withAlpha(0.6f));
    g.drawLine(ex, rail.getY(), ex, rail.getBottom() + 4.0f, 1.0f);
  }
  scaleText(g, hv.data.minText, scale.withTrimmedTop(18.0f).withWidth(60.0f), juce::Justification::centredLeft);
  scaleText(g, hv.data.maxText, scale.withTrimmedTop(18.0f).withTrimmedLeft(scale.getWidth() - 60.0f), juce::Justification::centredRight);
  // lecture secondaire : BASE et EFF, chacun avec sa forme
  auto sec = r.withHeight(14.0f).translated(0.0f, 4.0f);
  float x = sec.getCentreX() - 110.0f;
  g.setColour(accent);
  g.fillRect(x, sec.getCentreY() - 2.5f, 5.0f, 5.0f);
  g.setFont(valueFont(10.0f));
  g.setColour(t::textDim);
  g.drawText("BASE " + hv.data.value + " " + hv.data.unit, juce::Rectangle<float>(x + 9.0f, sec.getY(), 110.0f, 14.0f), juce::Justification::centredLeft, false);
  if (hv.data.effText.isNotEmpty()) {
    x += 124.0f;
    diamond(g, {x + 2.5f, sec.getCentreY()}, 3.2f, tok2::effective);
    g.setColour(t::textDim);
    g.drawText("EFF " + hv.data.effText, juce::Rectangle<float>(x + 9.0f, sec.getY(), 110.0f, 14.0f), juce::Justification::centredLeft, false);
  }
}

// 2. oscilloscope : graticule instrumental, axes gradués, réticule central, trace mesurée
void r1Scope(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  auto lab = r.removeFromLeft(20.0f);
  hudGrid(g, r, 10, 4, true, hv.day);
  scaleText(g, "+1", lab.withHeight(10.0f).translated(0.0f, r.getY() - lab.getY()), juce::Justification::centredRight);
  scaleText(g, "0", lab.withHeight(10.0f).withCentre({lab.getCentreX(), r.getCentreY()}), juce::Justification::centredRight);
  scaleText(g, minusSign() + "1", lab.withHeight(10.0f).withY(r.getBottom() - 10.0f), juce::Justification::centredRight);
  // réticule central
  g.setColour(t::textDim.withAlpha(0.7f));
  g.drawEllipse(r.getCentreX() - 5.0f, r.getCentreY() - 5.0f, 10.0f, 10.0f, 0.9f);
  if (hv.data.unavailable.isNotEmpty()) unavailableText(g, hv.data.unavailable, r.withTrimmedTop(r.getHeight() * 0.6f));
  if (hv.data.samples.size() < 2) return;
  juce::Path p;
  const auto n = hv.data.samples.size();
  for (size_t k = 0; k < n; ++k) {
    const float x = r.getX() + r.getWidth() * static_cast<float>(k) / static_cast<float>(n - 1);
    const float y = r.getCentreY() - juce::jlimit(-1.0f, 1.0f, hv.data.samples[k]) * r.getHeight() * 0.46f;
    if (k == 0) p.startNewSubPath(x, y);
    else p.lineTo(x, y);
  }
  glowPath(g, p, accent, 1.3f);
}

// 3. spectre : INDICATIVE dans toute la bande affichée (décimation sans filtre anti-repliement, C03)
// dessin R1 d'origine (axe 20 Hz – fs/4) : planches de référence du Component Lab, inchangées
void r1SpectrumR1(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  auto lab = r.removeFromLeft(24.0f);
  auto fl = r.removeFromBottom(11.0f);
  const float fMax = hv.data.decimatedRate * 0.5f, fMin = 20.0f;
  if (fMax <= fMin) {  // B2-06 (CD-06) : fréquence hôte inconnue, aucune bande ni graduation inventée
    g.setColour(hv.day ? juce::Colour(0xff8094a3) : tok2::gridStrong);
    g.drawRect(r, 1.0f);
    unavailableText(g, hv.data.unavailable.isNotEmpty() ? hv.data.unavailable : juce::String("host rate unknown"), r);
    return;
  }
  const auto xOf = [&](float f) { return r.getX() + r.getWidth() * std::log(f / fMin) / std::log(fMax / fMin); };
  const auto yOf = [&](float db) { return r.getY() + r.getHeight() * juce::jlimit(0.0f, 1.0f, -db / 100.0f); };
  g.setColour(hv.day ? juce::Colour(0xff8094a3) : tok2::gridStrong);
  g.drawRect(r, 1.0f);
  for (float db = 0.0f; db >= -80.0f; db -= 20.0f) {
    g.setColour(tok2::grid.withAlpha(0.8f));
    g.drawHorizontalLine(juce::roundToInt(yOf(db)), r.getX(), r.getRight());
    scaleText(g, db == 0.0f ? juce::String("0") : minusSign() + juce::String(static_cast<int>(-db)), lab.withHeight(10.0f).withCentre({lab.getCentreX(), yOf(db)}),
              juce::Justification::centredRight);
  }
  for (float f : {50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f}) {
    if (f >= fMax) continue;
    const bool major = f == 100.0f || f == 1000.0f || f == 10000.0f;
    g.setColour(major ? tok2::gridStrong : tok2::grid.withAlpha(0.6f));
    g.drawVerticalLine(juce::roundToInt(xOf(f)), r.getY(), r.getBottom());
    if (major)
      scaleText(g, f >= 1000.0f ? juce::String(static_cast<int>(f / 1000.0f)) + "k" : juce::String(static_cast<int>(f)),
                fl.withWidth(30.0f).withCentre({xOf(f), fl.getCentreY()}), juce::Justification::centred);
  }
  if (fMax >= 10000.0f && xOf(fMax) - xOf(10000.0f) < 40.0f) {
  } else scaleText(g, juce::String(fMax / 1000.0f, 1) + "k", fl.withTrimmedLeft(fl.getWidth() - 34.0f), juce::Justification::centredRight);
  if (hv.data.unavailable.isNotEmpty()) unavailableText(g, hv.data.unavailable, r);
  const auto n = hv.data.spectrumDb.size();
  if (n > 2) {
    juce::Path line, fill;
    bool started = false;
    for (size_t k = 1; k < n; ++k) {
      const float f = fMax * static_cast<float>(k) / static_cast<float>(n - 1);
      if (f < fMin) continue;
      const float x = xOf(f), y = yOf(hv.data.spectrumDb[k]);
      if (!started) {
        line.startNewSubPath(x, y);
        fill.startNewSubPath(x, r.getBottom());
        fill.lineTo(x, y);
        started = true;
      } else {
        line.lineTo(x, y);
        fill.lineTo(x, y);
      }
    }
    fill.lineTo(r.getRight(), r.getBottom());
    fill.closeSubPath();
    g.setColour(accent.withAlpha(0.10f));
    g.fillPath(fill);
    g.setColour(accent.withAlpha(0.85f));
    g.strokePath(line, juce::PathStrokeType(1.1f));
  }
}

std::vector<SpectrumDbLabel> spectrumDbLabels(juce::Rectangle<float> r) {
  // mêmes retraits que r1SpectrumFixed : colonne des graduations (24 px) à gauche, fréquences (11 px) en bas ; pas le
  // plus fin parmi 20, 40 et 80 dB qui laisse au moins 1 px entre deux cadres de 10 px, sinon aucune graduation
  const auto lab = r.removeFromLeft(24.0f);
  r.removeFromBottom(11.0f);
  float step = 0.0f;
  for (float st : {20.0f, 40.0f, 80.0f})
    if (r.getHeight() * st / 100.0f >= 11.0f) {
      step = st;
      break;
    }
  std::vector<SpectrumDbLabel> v;
  if (step <= 0.0f) return v;
  for (float db = 0.0f; db >= -80.0f; db -= step) {
    const float y = r.getY() + r.getHeight() * juce::jlimit(0.0f, 1.0f, -db / 100.0f);
    v.push_back({db, lab.withHeight(10.0f).withCentre({lab.getCentreX(), y})});
  }
  return v;
}

void r1SpectrumFixed(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  const auto full = r;
  auto lab = r.removeFromLeft(24.0f);
  auto fl = r.removeFromBottom(11.0f);
  // Q-3 (SPEC-AX-01) : axe fixe 20 Hz – 20 kHz à toutes les fréquences d'hôte (auparavant 20 Hz – fs/4 : l'échelle
  // changeait avec la fréquence et une même note était dessinée ailleurs) ; la capture décimée s'arrête à fs/4 :
  // au-delà, aucune trace, zone grisée
  const float fData = hv.data.decimatedRate * 0.5f, fMin = 20.0f, fMax = 20000.0f;
  if (fData <= fMin) {  // B2-06 (CD-06) : fréquence hôte inconnue, aucune bande ni graduation inventée
    g.setColour(hv.day ? juce::Colour(0xff8094a3) : tok2::gridStrong);
    g.drawRect(r, 1.0f);
    unavailableText(g, hv.data.unavailable.isNotEmpty() ? hv.data.unavailable : juce::String("host rate unknown"), r);
    return;
  }
  const auto xOf = [&](float f) { return r.getX() + r.getWidth() * std::log(f / fMin) / std::log(fMax / fMin); };
  const auto yOf = [&](float db) { return r.getY() + r.getHeight() * juce::jlimit(0.0f, 1.0f, -db / 100.0f); };
  if (fData < fMax) {
    g.setColour(tok2::grid.withAlpha(0.30f));
    g.fillRect(juce::Rectangle<float>(xOf(fData), r.getY(), r.getRight() - xOf(fData), r.getHeight()));
  }
  g.setColour(hv.day ? juce::Colour(0xff8094a3) : tok2::gridStrong);
  g.drawRect(r, 1.0f);
  for (float db = 0.0f; db >= -80.0f; db -= 20.0f) {
    g.setColour(tok2::grid.withAlpha(0.8f));
    g.drawHorizontalLine(juce::roundToInt(yOf(db)), r.getX(), r.getRight());
  }
  for (const auto& l : spectrumDbLabels(full))  // Q-6 (SPEC-DB-01) : graduations qui ne se chevauchent pas
    scaleText(g, l.db == 0.0f ? juce::String("0") : minusSign() + juce::String(static_cast<int>(-l.db)), l.box, juce::Justification::centredRight);
  for (float f : {50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f}) {
    const bool major = f == 100.0f || f == 1000.0f || f == 10000.0f;
    g.setColour(major ? tok2::gridStrong : tok2::grid.withAlpha(0.6f));
    g.drawVerticalLine(juce::roundToInt(xOf(f)), r.getY(), r.getBottom());
    if (major)
      scaleText(g, f >= 1000.0f ? juce::String(static_cast<int>(f / 1000.0f)) + "k" : juce::String(static_cast<int>(f)),
                fl.withWidth(30.0f).withCentre({xOf(f), fl.getCentreY()}), juce::Justification::centred);
  }
  scaleText(g, "20k", fl.withTrimmedLeft(fl.getWidth() - 34.0f), juce::Justification::centredRight);
  if (hv.data.unavailable.isNotEmpty()) unavailableText(g, hv.data.unavailable, r);
  const auto n = hv.data.spectrumDb.size();
  if (n > 2) {
    juce::Path line, fill;
    bool started = false;
    float lastX = r.getX();
    for (size_t k = 1; k < n; ++k) {
      // bin k d'une FFT de 2n points : k · (fs décimée) / 2n = fData · k / n
      const float f = fData * static_cast<float>(k) / static_cast<float>(n);
      if (f < fMin) continue;
      if (f > fMax) break;
      const float x = xOf(f), y = yOf(hv.data.spectrumDb[k]);
      lastX = x;
      if (!started) {
        line.startNewSubPath(x, y);
        fill.startNewSubPath(x, r.getBottom());
        fill.lineTo(x, y);
        started = true;
      } else {
        line.lineTo(x, y);
        fill.lineTo(x, y);
      }
    }
    fill.lineTo(lastX, r.getBottom());
    fill.closeSubPath();
    g.setColour(accent.withAlpha(0.10f));
    g.fillPath(fill);
    g.setColour(accent.withAlpha(0.85f));
    g.strokePath(line, juce::PathStrokeType(1.1f));
  }
}

// Q-3 (SPEC-AX-01) : le moniteur du produit demande l'axe fixe (fixedFreqAxis) ; tout autre appelant garde le dessin R1
void r1Spectrum(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  if (hv.data.fixedFreqAxis) r1SpectrumFixed(g, hv, r);
  else r1SpectrumR1(g, hv, r);
}

// 4. wavetable : trames en perspective, rail de position X avec repères BASE (triangle) et EFF (losange)
void r1Wavetable(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  auto rail = r.removeFromBottom(22.0f).reduced(4.0f, 0.0f);
  const auto nf = hv.data.frames.size();
  if (nf > 0) {
    const float dx = r.getWidth() * 0.26f / static_cast<float>(nf), dy = r.getHeight() * 0.40f / static_cast<float>(nf);
    const float w = r.getWidth() * 0.70f, h = r.getHeight() * 0.40f;
    const int baseIdx = juce::jlimit(0, static_cast<int>(nf) - 1, static_cast<int>(std::lround(hv.data.posBase * static_cast<float>(nf - 1))));
    const int effIdx = hv.data.posEffective ? juce::jlimit(0, static_cast<int>(nf) - 1, static_cast<int>(std::lround(*hv.data.posEffective * static_cast<float>(nf - 1)))) : -1;
    for (int f = static_cast<int>(nf) - 1; f >= 0; --f) {
      const auto& fr = hv.data.frames[static_cast<size_t>(f)];
      const float ox = r.getX() + 6.0f + dx * static_cast<float>(f), oy = r.getBottom() - h * 0.5f - 4.0f - dy * static_cast<float>(f);
      juce::Path p;
      for (size_t k = 0; k < fr.size(); ++k) {
        const float px = ox + w * static_cast<float>(k) / static_cast<float>(fr.size() - 1), py = oy - fr[k] * h * 0.5f;
        if (k == 0) p.startNewSubPath(px, py);
        else p.lineTo(px, py);
      }
      if (f == baseIdx) glowPath(g, p, accent, 1.5f);
      else if (f == effIdx) {
        juce::Path dashed;
        const float dash[] = {4.0f, 3.0f};
        juce::PathStrokeType(1.2f).createDashedStroke(dashed, p, dash, 2);
        g.setColour(tok2::effective);
        g.fillPath(dashed);
      } else {
        g.setColour(t::textMute.withAlpha(0.16f + 0.24f * static_cast<float>(nf - 1 - static_cast<size_t>(f)) / static_cast<float>(nf)));
        g.strokePath(p, juce::PathStrokeType(0.75f));
      }
    }
  }
  const auto bar = juce::Rectangle<float>(rail.getX() + 26.0f, rail.getY() + 9.0f, rail.getWidth() - 30.0f, 4.0f);
  scaleText(g, "X", rail.withWidth(20.0f), juce::Justification::centredLeft);
  g.setColour(tok2::groove);
  g.fillRoundedRectangle(bar.expanded(1.0f), 2.0f);
  g.setColour(tok2::gridStrong);
  g.drawRoundedRectangle(bar.expanded(1.0f), 2.0f, 0.8f);
  g.setColour(tok2::hudRail);
  for (int k = 0; k <= 10; ++k) {
    const float xx = bar.getX() + bar.getWidth() * static_cast<float>(k) / 10.0f;
    g.drawLine(xx, bar.getBottom() + 1.0f, xx, bar.getBottom() + (k % 5 == 0 ? 4.5f : 2.5f), 0.8f);
  }
  const float bx = bar.getX() + bar.getWidth() * hv.data.posBase;
  juce::Path tri;
  tri.addTriangle(bx - 4.0f, bar.getY() - 7.0f, bx + 4.0f, bar.getY() - 7.0f, bx, bar.getY() - 1.0f);
  g.setColour(accent);
  g.fillPath(tri);
  g.setFont(valueFont(9.5f));
  g.drawText(juce::String(hv.data.posBase, 2), juce::Rectangle<float>(bx + 6.0f, bar.getY() - 12.0f, 40.0f, 10.0f), juce::Justification::centredLeft, false);
  if (hv.data.posEffective) {
    const float ex = bar.getX() + bar.getWidth() * *hv.data.posEffective;
    diamond(g, {ex, bar.getCentreY()}, 3.6f, tok2::effective);
    g.setColour(tok2::effective);
    g.drawText(juce::String(*hv.data.posEffective, 2), juce::Rectangle<float>(ex + 6.0f, bar.getBottom() - 1.0f, 40.0f, 10.0f), juce::Justification::centredLeft, false);
  }
}

// 5. courbe de modulation : axes IN / OUT gradués, référence linéaire, points, réticule d'entrée (EFF)
void r1Curve(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  auto sq = r.withSizeKeepingCentre(std::min(r.getWidth() - 30.0f, (r.getHeight() - 12.0f) * 1.5f), r.getHeight() - 12.0f).translated(8.0f, -4.0f);
  hudGrid(g, sq, 4, 4, false);
  for (int k = 0; k <= 20; ++k) {
    const float xx = sq.getX() + sq.getWidth() * static_cast<float>(k) / 20.0f, yy = sq.getBottom() - sq.getHeight() * static_cast<float>(k) / 20.0f;
    g.setColour(tok2::hudRail);
    g.drawLine(xx, sq.getBottom(), xx, sq.getBottom() + (k % 5 == 0 ? 4.0f : 2.0f), 0.8f);
    g.drawLine(sq.getX() - (k % 5 == 0 ? 4.0f : 2.0f), yy, sq.getX(), yy, 0.8f);
  }
  scaleText(g, "IN", juce::Rectangle<float>(sq.getRight() - 20.0f, sq.getBottom() + 3.0f, 20.0f, 10.0f), juce::Justification::centredRight);
  scaleText(g, "OUT", juce::Rectangle<float>(sq.getX() - 26.0f, sq.getY() - 2.0f, 20.0f, 10.0f), juce::Justification::centredRight);
  {
    juce::Path ref, dashed;
    ref.startNewSubPath(sq.getX(), sq.getBottom());
    ref.lineTo(sq.getRight(), sq.getY());
    const float dash[] = {3.0f, 3.0f};
    juce::PathStrokeType(0.8f).createDashedStroke(dashed, ref, dash, 2);
    g.setColour(tok2::gridStrong);
    g.fillPath(dashed);
  }
  if (hv.data.curve.size() < 2) return;
  juce::Path p;
  for (size_t k = 0; k < hv.data.curve.size(); ++k) {
    const auto& c = hv.data.curve[k];
    const float x = sq.getX() + c.x * sq.getWidth(), y = sq.getBottom() - c.y * sq.getHeight();
    if (k == 0) p.startNewSubPath(x, y);
    else p.lineTo(x, y);
  }
  glowPath(g, p, accent, 1.5f);
  for (const auto& c : hv.data.curve) {
    const float x = sq.getX() + c.x * sq.getWidth(), y = sq.getBottom() - c.y * sq.getHeight();
    g.setColour(t::carbon);
    g.fillRect(x - 3.0f, y - 3.0f, 6.0f, 6.0f);
    g.setColour(t::text);
    g.drawRect(x - 3.0f, y - 3.0f, 6.0f, 6.0f, 1.0f);
  }
  if (hv.data.curveInput >= 0.0f) {  // entrée courante de la source : réticule vers la sortie effective
    float yv = hv.data.curve.front().y;
    for (size_t k = 1; k < hv.data.curve.size(); ++k)
      if (hv.data.curveInput <= hv.data.curve[k].x) {
        const auto a = hv.data.curve[k - 1], b = hv.data.curve[k];
        yv = a.y + (b.y - a.y) * (hv.data.curveInput - a.x) / std::max(1.0e-6f, b.x - a.x);
        break;
      }
    const float x = sq.getX() + hv.data.curveInput * sq.getWidth(), y = sq.getBottom() - yv * sq.getHeight();
    g.setColour(tok2::effective.withAlpha(0.55f));
    g.drawLine(x, sq.getBottom(), x, y, 1.0f);
    g.drawLine(sq.getX(), y, x, y, 1.0f);
    diamond(g, {x, y}, 3.8f, tok2::effective);
  }
}

// 6. enveloppe : forme configurée (BASE), séparateurs d'étapes, niveau publié pour AMP seulement (aucun curseur d'étape)
void r1Envelope(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  const auto accent = domainColour(hv.domain);
  auto labels = r.removeFromTop(13.0f);
  auto level = r.removeFromRight(18.0f);
  r.removeFromRight(8.0f);
  hudGrid(g, r, 6, 4, false);
  const auto& e = hv.data.env;
  const float total = e[0] + e[1] + e[2] + e[3] + 0.35f + e[5];
  const auto X = [&](float tt) { return r.getX() + r.getWidth() * tt / total; };
  const auto Y = [&](float v) { return r.getBottom() - v * r.getHeight() * 0.9f; };
  std::array<float, 7> xs{};
  float tt = 0.0f;
  xs[0] = X(tt);
  const float seg[6] = {e[0], e[1], e[2], e[3], 0.35f, e[5]};
  for (int k = 0; k < 6; ++k) {
    tt += seg[k];
    xs[static_cast<size_t>(k + 1)] = X(tt);
  }
  juce::Path p;
  p.startNewSubPath(xs[0], Y(0.0f));
  p.lineTo(xs[1], Y(0.0f));
  p.quadraticTo((xs[1] + xs[2]) * 0.5f, Y(0.85f), xs[2], Y(1.0f));
  p.lineTo(xs[3], Y(1.0f));
  p.quadraticTo((xs[3] + xs[4]) * 0.5f, Y(e[4] * 0.9f), xs[4], Y(e[4]));
  p.lineTo(xs[5], Y(e[4]));
  p.quadraticTo((xs[5] + xs[6]) * 0.5f, Y(e[4] * 0.08f), xs[6], Y(0.0f));
  juce::Path fill(p);
  fill.lineTo(xs[0], Y(0.0f));
  fill.closeSubPath();
  g.setColour(accent.withAlpha(0.09f));
  g.fillPath(fill);
  glowPath(g, p, accent, 1.4f);
  const char* names[6] = {"DLY", "ATK", "HOLD", "DEC", "SUS", "REL"};
  for (int k = 0; k < 6; ++k) {
    const float a = xs[static_cast<size_t>(k)], b = xs[static_cast<size_t>(k + 1)];
    g.setColour(tok2::gridStrong);
    if (k > 0) g.drawVerticalLine(juce::roundToInt(a), labels.getY(), r.getBottom());
    g.setFont(valueFont(8.5f, true));
    g.setColour(t::textDim);
    g.drawText(names[k], juce::Rectangle<float>(a, labels.getY(), std::max(20.0f, b - a), labels.getHeight()), juce::Justification::centred, false);
  }
  {  // niveau de maintien configuré
    juce::Path sus, dashed;
    sus.startNewSubPath(r.getX(), Y(e[4]));
    sus.lineTo(r.getRight(), Y(e[4]));
    const float dash[] = {2.0f, 3.0f};
    juce::PathStrokeType(0.8f).createDashedStroke(dashed, sus, dash, 2);
    g.setColour(accent.withAlpha(0.45f));
    g.fillPath(dashed);
  }
  // niveau instantané publié (AMP) ; sinon logement hachuré
  g.setColour(tok2::groove);
  g.fillRoundedRectangle(level, 2.0f);
  for (int k = 0; k <= 4; ++k) {
    const float yy = level.getBottom() - level.getHeight() * static_cast<float>(k) / 4.0f;
    g.setColour(tok2::hudRail);
    g.drawLine(level.getX() - 3.0f, yy, level.getX(), yy, 0.8f);
  }
  if (hv.data.envLevel) {
    const float h = level.getHeight() * juce::jlimit(0.0f, 1.0f, *hv.data.envLevel);
    g.setColour(tok2::measure.withAlpha(0.85f));
    g.fillRoundedRectangle(level.withTop(level.getBottom() - h).reduced(4.0f, 1.0f), 1.5f);
  } else draw::hatch(g, level.reduced(2.0f), t::panelEdge, 4.0f);
}

// 7. crête et vumètre : MESURE, segments neutres, rouge seulement au-delà de 0 dBFS, maintien, lecture principale
void r1Meter(juce::Graphics& g, const HudView& hv, juce::Rectangle<float> r) {
  auto readout = r.removeFromBottom(24.0f);
  auto scale = r.removeFromLeft(26.0f);
  r.removeFromLeft(5.0f);
  const float bw = (r.getWidth() - 8.0f) * 0.5f;
  const juce::Rectangle<float> bars[2] = {r.withWidth(bw), r.withTrimmedLeft(bw + 8.0f)};
  const float peaks[2] = {hv.data.peakL, hv.data.peakR}, holds[2] = {hv.data.holdL, hv.data.holdR};
  for (float db : {6.0f, 0.0f, -6.0f, -12.0f, -18.0f, -24.0f, -36.0f, -48.0f}) {
    const float y = r.getBottom() - r.getHeight() * meterNormR1(db);
    scaleText(g, db == 0.0f ? juce::String("0") : (db > 0 ? "+" : minusSign()) + juce::String(static_cast<int>(std::abs(db))), scale.withY(y - 5.0f).withHeight(10.0f),
              juce::Justification::centredRight);
    g.setColour(db == 0.0f ? t::textDim : tok2::hudRail);
    g.drawLine(r.getX() - 3.0f, y, db == 0.0f ? r.getRight() : r.getX(), y, db == 0.0f ? 1.0f : 0.8f);
  }
  const bool na = hv.data.unavailable.isNotEmpty();  // B2-06 : aucune barre ni maintien sans mesure courante
  for (int k = 0; k < 2; ++k) {
    const auto b = bars[k];
    g.setColour(tok2::groove);
    g.fillRoundedRectangle(b, 1.5f);
    if (na) continue;
    const float top = b.getBottom() - b.getHeight() * meterNormR1(peaks[k]);
    const float zero = b.getBottom() - b.getHeight() * meterNormR1(0.0f);
    for (float y = b.getBottom() - 2.0f; y > top; y -= 3.0f) {
      g.setColour(y < zero ? t::alert : tok2::measure.withAlpha(0.62f + 0.33f * (1.0f - (y - b.getY()) / b.getHeight())));
      g.fillRect(b.getX() + 2.0f, y - 2.0f, b.getWidth() - 4.0f, 2.0f);
    }
    const float hy = b.getBottom() - b.getHeight() * meterNormR1(holds[k]);
    g.setColour(holds[k] > 0.0f ? t::alert : t::text);
    g.fillRect(b.getX() + 1.0f, hy - 1.0f, b.getWidth() - 2.0f, 2.0f);
    g.setFont(valueFont(8.5f, true));
    g.setColour(t::textDim);
    g.drawText(k == 0 ? "L" : "R", b.withHeight(11.0f).translated(0.0f, 2.0f), juce::Justification::centred, false);
  }
  // R2-I (INC-10) : lecture chiffrée = valeur tenue quand l'interface la fournit (held) ; barres : crête du dernier bloc
  const bool heldRead = hv.data.held && !na;
  const float pk = heldRead ? std::max(hv.data.holdL, hv.data.holdR) : std::max(hv.data.peakL, hv.data.peakR);
  g.setFont(draw::hudTitleFont(9.0f));
  g.setColour(t::textDim);
  {
    auto label = readout.removeFromLeft(40.0f);
    if (heldRead) {
      g.drawText("PEAK", label.removeFromTop(label.getHeight() * 0.5f), juce::Justification::centredLeft, false);
      g.setColour(t::textMute);
      g.drawText("HOLD", label, juce::Justification::centredLeft, false);
    } else {
      g.drawText("PEAK", label, juce::Justification::centredLeft, false);
    }
  }
  if (na) {
    g.setFont(valueFont(10.0f, true));
    g.setColour(t::textDim);
    g.drawFittedText(hv.data.unavailable, readout.toNearestInt(), juce::Justification::centredLeft, 2, 1.0f);
    return;
  }
  g.setFont(valueFont(17.0f, true));
  g.setColour(pk > 0.0f ? t::alert : tok2::measure);
  g.drawText(dbTextR1(pk), readout.removeFromLeft(64.0f), juce::Justification::centredLeft, false);
  g.setFont(labelFont(10.0f));
  g.setColour(t::textDim);
  g.drawText("dBFS", readout, juce::Justification::centredLeft, false);
}

float hudRowsKeyColumn(const DisplayData& d, const HudRowsLayout& rl) {
  // clé la plus longue + témoin et marge (22), plafonnée à 60 % ; hors lecture compacte, jamais moins que les 40 % du
  // gabarit R1 (E-07, EC-45 : sur une plaque étroite, 40 % coupaient les clés et la valeur les touchait)
  float longest = 0.0f;
  for (size_t i : rl.shown) longest = std::max(longest, draw::textWidth(d.rows[i].level == 0 ? draw::hudTitleFont(kHudRowKeyPx) : labelFont(9.5f), d.rows[i].key));
  const float fitted = std::min(longest + 22.0f, rl.area.getWidth() * 0.60f);
  return rl.compact ? fitted : std::max(rl.area.getWidth() * 0.40f, fitted);
}

// 8 et 9. autonomie et diagnostic : matrice d'états (clé, témoin, valeur) ; STOP, SUSPENDED et signal sur des lignes séparées
void r1Rows(juce::Graphics& g, const HudView& hv, const HudRowsLayout& rl) {
  auto r = rl.area;
  const float rh = rl.rowH;
  // colonne des clés : 40 % (R1) ; en lecture compacte, largeur de la clé la plus longue (aucune clé tronquée)
  const float keyW = hudRowsKeyColumn(hv.data, rl);
  for (size_t n = 0; n < rl.shown.size(); ++n) {
    const auto& row = hv.data.rows[rl.shown[n]];
    auto line = r.removeFromTop(rh);
    const bool primary = row.level == 0;
    if (rl.hidden > 0 && n + 1 == rl.shown.size()) {  // indicateur des lignes masquées, à droite de la dernière ligne
      g.setFont(valueFont(9.5f, true));
      g.setColour(t::text);
      g.drawText("+" + juce::String(rl.hidden), line.removeFromRight(24.0f), juce::Justification::centredRight, false);
    }
    auto key = line.removeFromLeft(keyW);
    if (row.led >= 0) draw::recessedLed(g, {key.getX() + 5.0f, key.getCentreY()}, 3.0f, row.led, row.colour);
    key.removeFromLeft(16.0f);
    g.setFont(primary ? draw::hudTitleFont(kHudRowKeyPx) : labelFont(9.5f));
    g.setColour(primary ? t::textDim : t::textMute);
    g.drawText(row.key, key, juce::Justification::centredLeft, false);
    g.setFont(valueFont(primary ? kHudRowPrimaryValuePx : 10.0f, primary));
    g.setColour(primary ? (row.colour.isTransparent() ? t::text : row.colour) : t::textDim);
    g.drawText(row.value, line, juce::Justification::centredLeft, true);
    if (!rl.compact || n + 1 < rl.shown.size()) {
      g.setColour(tok2::hudRail.withAlpha(0.7f));
      g.drawHorizontalLine(juce::roundToInt(line.getBottom()), r.getX(), r.getRight());
    }
  }
}

juce::Rectangle<float> paintHudMount(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m, HudMountCache* mount) {
  const auto draw = [&](juce::Graphics& gg) {
    auto r = local.toFloat().reduced(1.0f);
    if (m.flat) draw::hudFrameFlat(gg, r);
    else draw::hudFrame(gg, r, domainColour(m.domain), m.primary, m.day);
    std::vector<Chip> chips;
    for (auto n : m.natures) chips.push_back(chipOf(n, m.domain));
    return mountChrome(gg, r.reduced(4.0f).reduced(11.0f, 8.0f), m.domain, m.title, m.source, chips, m.demo, m.day);
  };
  if (mount == nullptr || m.flat) return draw(g);  // cadre plat : peint directement (voir paintHud)
  juce::String key = juce::String("mount|") + juce::String(static_cast<int>(m.domain)) + (m.flat ? "|f|" : "|r|") + (m.demo ? "d|" : "-|") + (m.primary ? "p|" : "s|") + m.title + "|" + m.source + (m.day ? "|day" : "");
  for (auto n : m.natures) key << "|" << static_cast<int>(n);
  return mount->paint(g, local, key, draw);
}

juce::Rectangle<float> hudMountContent(juce::Rectangle<int> local) {
  // mêmes retraits que mountChrome : verre (1 + 4), marges (11, 8), en-tête 16 + 4 + 6, pied 12 + 6
  return local.toFloat().reduced(1.0f).reduced(4.0f).reduced(11.0f, 8.0f).withTrimmedTop(26.0f).withTrimmedBottom(18.0f);
}

namespace {
void bezelDirect(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m);
}
void paintHudBezel(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m, HudMountCache* mount) {
  if (mount == nullptr || m.flat) return bezelDirect(g, local, m);
  juce::String key = juce::String("bezel|") + juce::String(static_cast<int>(m.domain)) + (m.demo ? "|d|" : "|-|") + (m.primary ? "p|" : "s|") + m.title + "|" + m.source + (m.day ? "|day" : "");
  for (auto n : m.natures) key << "|" << static_cast<int>(n);
  mount->paint(g, local, key, [&](juce::Graphics& gg) {
    bezelDirect(gg, local, m);
    return local.toFloat();
  });
}
namespace {
void bezelDirect(juce::Graphics& g, juce::Rectangle<int> local, const HudMount& m) {
  auto r = local.toFloat().reduced(1.0f);
  if (m.flat) draw::hudFrameFlat(g, r);
  else draw::hudFrame(g, r, domainColour(m.domain), m.primary, m.day);
  // bande d'en-tête 0.4.1 (r réduite de 8 x 2, 14 px) : onglet du domaine, titre, natures, source à droite
  auto head = r.reduced(8.0f, 2.0f).removeFromTop(14.0f).translated(0.0f, 2.0f);
  juce::Path tabP;
  tabP.addQuadrilateral(head.getX(), head.getY() + 3.0f, head.getX() + 6.0f, head.getY() + 3.0f, head.getX() + 3.5f, head.getBottom() - 3.0f,
                        head.getX() - 2.5f, head.getBottom() - 3.0f);
  g.setColour(domainColour(m.domain));
  g.fillPath(tabP);
  head.removeFromLeft(10.0f);
  const auto tf = draw::hudTitleFont(10.0f);
  std::vector<Chip> chips;
  for (auto n : m.natures) chips.push_back(chipOf(n, m.domain));
  if (m.demo) chips.push_back({"DEMO", t::warn, 3});
  float need = draw::textWidth(tf, m.title) + 8.0f + draw::textWidth(valueFont(9.0f), m.source) + 8.0f;
  for (const auto& c : chips) need += chipWidth(c) + 4.0f;
  if (need > head.getWidth())
    for (auto& c : chips) c.text = c.shape == 3 ? c.text : juce::String();
  g.setFont(tf);
  g.setColour(t::textDim);
  const float tw = draw::textWidth(tf, m.title);
  g.drawText(m.title, head.withWidth(tw + 2.0f), juce::Justification::centredLeft, false);
  float x = head.getX() + tw + 8.0f;
  for (const auto& c : chips) {
    draw::hudChip(g, x, head.getY() + 1.0f, c.text, c.colour, c.shape, m.day);
    x += chipWidth(c) + 4.0f;
  }
  g.setFont(valueFont(9.0f));
  g.setColour(t::textMute);
  g.drawText(m.source, head.withTrimmedLeft(x - head.getX()), juce::Justification::centredRight, true);
}
}  // namespace

}  // namespace sbd::r2

namespace sbd::r2 {
HudTitleFit hudTitleFit(const HudView& hv) {
  const auto r = hv.local.toFloat().reduced(1.0f);
  const bool rowsVariant = hv.variant == HudVariant::Autonomy || hv.variant == HudVariant::Diagnostic;
  if ((rowsVariant && r.getHeight() < kHudRowsCompactH) || (hv.variant == HudVariant::Numeric && r.getHeight() < 70.0f)) return {};
  auto chips = chipsOf(hv);
  if (hv.data.demo) chips.push_back({"DEMO DATA", t::warn, 3});
  const auto f = titleFit(r.reduced(4.0f).reduced(11.0f, 8.0f).getWidth(), hv.data.title, chips);
  return {true, f.available, f.needed};
}
}  // namespace sbd::r2
