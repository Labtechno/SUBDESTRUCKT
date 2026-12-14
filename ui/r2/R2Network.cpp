// SUBDESTRUCKT — ARCH-UI-04-R2-F — vues NEURAL des trois réseaux : scènes et peintre partagé (prototype de F-02).
#include "ui/r2/R2Network.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <map>
#include <set>

#include "core/Parameters.h"

namespace sbd::r2::net {

namespace {

using P = juce::Point<float>;

float len(P v) { return std::sqrt(v.x * v.x + v.y * v.y); }
P unit(P v) {
  const float l = len(v);
  return l > 1e-6f ? P(v.x / l, v.y / l) : P(1.0f, 0.0f);
}
P perp(P v) { return {-v.y, v.x}; }

juce::String fmt2(float v) { return juce::String(v, 2); }
juce::String signed2(float v) { return (v >= 0.0f ? "+" : juce::String::fromUTF8("\xe2\x88\x92")) + juce::String(std::fabs(v), 2); }

// Tracé d'une liaison : courbe quadratique ou cubique, ou tracé orthogonal à couloir ; extrémité et tangente d'arrivée.
struct Trace {
  juce::Path path;
  P end, tangent;  // pointe de la flèche et direction d'arrivée (unitaire)
  P start;
};

// Courbe entre deux opérateurs (disques) : contrôle décalé à gauche du sens de parcours, extrémités sur les cercles.
Trace operatorCurve(P a, float ra, P b, float rb, float bend) {
  const P d = b - a, mid = (a + b) * 0.5f;
  const P ctrl = mid + perp(unit(d)) * (bend * len(d));
  const P s = a + unit(ctrl - a) * (ra + 3.0f);
  const P tip = b + unit(ctrl - b) * (rb + 3.0f);
  const P u = unit(tip - ctrl);
  Trace t;
  t.start = s;
  t.end = tip;
  t.tangent = u;
  t.path.startNewSubPath(s);
  t.path.quadraticTo(ctrl, tip);
  return t;
}

// Boucle de rétroaction : sort du disque vers l'extérieur et y revient.
Trace selfLoop(P c, float r, P outward) {
  const float a0 = std::atan2(outward.y, outward.x);
  auto at = [&](float ang, float rad) { return c + P(std::cos(ang), std::sin(ang)) * rad; };
  const P s = at(a0 - 0.55f, r + 2.0f), tip = at(a0 + 0.55f, r + 3.0f);
  const P c1 = at(a0 - 0.75f, r * 2.6f), c2 = at(a0 + 0.75f, r * 2.6f);
  Trace t;
  t.start = s;
  t.end = tip;
  t.tangent = unit(tip - c2);
  t.path.startNewSubPath(s);
  t.path.cubicTo(c1, c2, tip);
  return t;
}

// Liaison entre colonnes : courbe à tangentes horizontales (organique) ou tracé orthogonal à couloir.
Trace columnTrace(P a, P b, LinkStyle style, float lane) {
  Trace t;
  t.start = a;
  t.end = b;
  const float dir = b.x >= a.x ? 1.0f : -1.0f;
  t.tangent = {dir, 0.0f};
  t.path.startNewSubPath(a);
  if (style == LinkStyle::Organic || std::fabs(b.y - a.y) < 1.0f) {
    const float dx = std::fabs(b.x - a.x) * 0.48f;
    if (style == LinkStyle::Orthogonal) t.path.lineTo(b);
    else t.path.cubicTo(a + P(dir * dx, 0.0f), b - P(dir * dx, 0.0f), b);
    return t;
  }
  const float x = lane >= 0.0f ? lane : (a.x + b.x) * 0.5f;
  const float sy = b.y > a.y ? 1.0f : -1.0f;
  const float r = std::min({8.0f, std::fabs(b.y - a.y) * 0.5f, std::fabs(x - a.x), std::fabs(b.x - x)});
  const float d0 = x >= a.x ? 1.0f : -1.0f, d1 = b.x >= x ? 1.0f : -1.0f;
  t.path.lineTo(x - d0 * r, a.y);
  t.path.quadraticTo(x, a.y, x, a.y + sy * r);
  t.path.lineTo(x, b.y - sy * r);
  t.path.quadraticTo(x, b.y, x + d1 * r, b.y);
  t.path.lineTo(b);
  t.tangent = {d1, 0.0f};
  return t;
}

float strokeWidth(const Link& l) {
  if (l.ghost) return 1.0f;
  if (l.bundle > 1) return 2.2f + 1.5f * std::sqrt(static_cast<float>(l.bundle));
  if (l.amount <= 0.0f) return 1.0f;
  return 1.4f + 3.4f * std::sqrt(juce::jlimit(0.0f, 1.0f, l.amount));
}

void arrowHead(juce::Graphics& g, P tip, P u, float w, juce::Colour c, bool hollow) {
  const float l = 7.0f + 0.9f * w, hw = 3.6f + 0.55f * w;
  const P b = tip - u * l;
  juce::Path a;
  a.startNewSubPath(tip);
  a.lineTo(b + perp(u) * hw);
  a.lineTo(b - perp(u) * hw);
  a.closeSubPath();
  g.setColour(c);
  if (hollow) {
    g.setColour(t::carbon.withAlpha(c.getFloatAlpha()));
    g.fillPath(a);
    g.setColour(c);
    g.strokePath(a, juce::PathStrokeType(1.3f, juce::PathStrokeType::mitered));
  } else {
    g.fillPath(a);
  }
}

// Boîte du libellé d'un nœud (partagée par le dessin et par nodeLabels).
struct LabelGeom {
  juce::Rectangle<float> box;
  float size;
  bool bold;
  juce::Justification just;
};

LabelGeom labelOf(const Node& n) {
  switch (n.shape) {
    case Node::Shape::Operator: return {n.box.withSizeKeepingCentre(n.box.getWidth(), n.box.getWidth() > 70 ? 28.0f : 16.0f), n.box.getWidth() > 70 ? 21.0f : 14.0f, true, juce::Justification::centred};
    case Node::Shape::Port: return {n.box.reduced(10.0f, 0.0f).withTrimmedRight(8.0f), n.box.getHeight() > 46 ? 16.0f : 12.0f, true, juce::Justification::centredLeft};
    case Node::Shape::Source:
    case Node::Shape::Family: return {n.box.reduced(8.0f, 0.0f).withTrimmedRight(6.0f), 12.0f, false, juce::Justification::centredLeft};
    case Node::Shape::Domain: return {n.box.reduced(12.0f, 0.0f).withTrimmedRight(28.0f), 16.0f, true, juce::Justification::centredLeft};
    case Node::Shape::Destination: return {n.box.withTrimmedLeft(12.0f).withTrimmedRight(68.0f), 12.0f, false, juce::Justification::centredLeft};  // place de l'anneau Effective (F-03d-0)
  }
  return {n.box, 12.0f, false, juce::Justification::centred};
}

}  // namespace

// ============================================================================ matrice : familles et domaines
int sourceFamily(ModSource s) {
  const int k = static_cast<int>(s);
  if (k <= static_cast<int>(ModSource::Sustain)) return 0;
  if (k <= static_cast<int>(ModSource::EnvAux2)) return 1;
  if (k <= static_cast<int>(ModSource::Lfo4)) return 2;
  if (k <= static_cast<int>(ModSource::Chaos)) return 3;
  if (k <= static_cast<int>(ModSource::Macro4)) return 4;
  if (k <= static_cast<int>(ModSource::Follower3)) return 5;
  return isTensorSource(s) ? 7 : 6;
}

const char* sourceFamilyName(int f) {
  static const char* n[kSourceFamilies] = {"MIDI", "ENV", "LFO", "RANDOM / CHAOS", "MACRO", "FOLLOWER", "Y2", "TENSOR"};
  return n[juce::jlimit(0, kSourceFamilies - 1, f)];
}

int MatrixLayout::domainOf(ParamId id) {
  const juce::String g(paramSpec(id).group);
  if (g == "wt" || g.startsWith("wt.")) return 0;
  if (g.startsWith("fm") || g.startsWith("op")) return 1;
  if (g.startsWith("cross")) return 2;
  if (g.startsWith("dst")) return 3;
  if (g.startsWith("flt")) return 4;
  if (g.startsWith("env") || g.startsWith("lfo") || g.startsWith("follower") || g.startsWith("random") || g.startsWith("macro")) return 5;
  return 6;
}

const char* MatrixLayout::domainName(int d) {
  static const char* n[kDomains] = {"WT", "FM", "CROSS", "DST", "FLT", "ENV / LFO", "OUT"};
  return n[juce::jlimit(0, kDomains - 1, d)];
}

juce::Colour MatrixLayout::domainColour(int d) {
  switch (d) {
    case 0: return t::wt;
    case 1: return t::fm;
    case 2: return t::cross;
    default: return t::textDim;
  }
}

void MatrixLayout::sync(const ModMatrixState& m) {
  std::set<int> present;
  for (const auto& r : m.routes) present.insert(idx(r.dest));
  for (const auto& r : m.routes) {
    auto& v = order_[static_cast<size_t>(domainOf(r.dest))];
    if (std::find(v.begin(), v.end(), idx(r.dest)) == v.end()) v.push_back(idx(r.dest));  // fin de groupe (NN-10)
  }
  for (auto& v : order_)
    for (auto& k : v)
      if (k >= 0 && present.count(k) == 0) k = -1;  // place gardée, vide, jusqu'au compactage explicite
}

void MatrixLayout::compact() {
  for (auto& v : order_) v.erase(std::remove(v.begin(), v.end(), -1), v.end());
}

// ============================================================================ FM : losange
Scene fmScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v) {
  Scene s;
  s.network = Network::Fm;
  s.workflowNodes = v.workflowNodes;
  s.style = LinkStyle::Organic;
  s.area = area;
  s.fade = v.fade;
  s.showAvailable = v.showAvailable || v.stateFilter == 2;  // INACTIVE : les emplacements libres sont l'objet du filtre
  s.focusLink = v.focusRoute;
  s.focusSlot = v.focusSlot;
  const P c = area.getCentre();
  const float R = std::min(area.getWidth(), area.getHeight()) * 0.33f;
  const float rn = v.workflowNodes ? juce::jlimit(32.0f, 47.0f, R * 0.24f) : juce::jlimit(22.0f, 34.0f, R * 0.17f);
  const P pos[4] = {{c.x, c.y - R}, {c.x + R, c.y}, {c.x, c.y + R}, {c.x - R, c.y}};
  for (int k = 0; k < 4; ++k) {
    Node n;
    n.shape = Node::Shape::Operator;
    n.label = "OP" + juce::String(k + 1);
    n.colour = t::fm;
    n.box = juce::Rectangle<float>(rn * 2.0f, rn * 2.0f).withCentre(pos[k]);
    n.in = n.out = pos[k];
    n.key = k + 1;
    s.nodes.push_back(n);
    if (v.focusKey == k + 1) s.focusNode = k;
  }
  RouteTable table;
  {
    std::uint32_t next = 1;
    for (const auto& r : d.routes) next = std::max(next, r.id + 1);
    std::string err;
    table.assign(d.routes, next, err);
  }
  const juce::String f = v.filter.toLowerCase();
  for (int slot = 0; slot < kMaxRoutes; ++slot) {
    const auto& info = routeSlotInfo(slot);
    if (info.kind != RouteKind::Internal) continue;
    const Route* r = nullptr;
    for (const auto& x : d.routes)
      if (x.src == info.src && x.dst == info.dst) r = &x;
    const juce::String a = nodeName(info.src), b = nodeName(portNode(info.dst));
    if (f.isNotEmpty() && !(a + " " + b).toLowerCase().contains(f)) continue;
    // filtre d'état (F-03, NN-11 ; états du spec §2) : ACTIVE = présentes, INACTIVE = emplacements libres, D (T2) = retardées
    if ((v.stateFilter == 1 && (r == nullptr || !r->enabled)) || (v.stateFilter == 2 && r != nullptr && r->enabled) || (v.stateFilter == 3 && (r == nullptr || r->cls != CausalClass::Delayed))) continue;
    Link l;
    l.from = info.src - 1;
    l.to = portNode(info.dst) - 1;
    l.slot = slot;
    l.colour = t::fm;
    const float base = d.base[static_cast<size_t>(slot)];
    if (r != nullptr) {
      l.id = r->id;
      l.inactive = !r->enabled;
      l.delayed = r->cls == CausalClass::Delayed;
      l.amount = juce::jlimit(0.0f, 1.0f, std::fabs(base) / 8.0f);
      if (d.effective) {
        const float e = (*d.effective)[static_cast<size_t>(slot)];
        if (std::fabs(e - base) > 0.005f) l.effective = juce::jlimit(0.0f, 1.0f, std::fabs(e) / 8.0f);
      }
      if (d.gain) l.gain = juce::jlimit(0.0f, 1.0f, (*d.gain)[static_cast<size_t>(slot)]);
      l.text = a + juce::String::fromUTF8(" \xe2\x86\x92 ") + (l.from == l.to ? juce::String("FB") : b) + juce::String::fromUTF8(" \xc2\xb7 ") + fmt2(base) + " rad" +
               juce::String::fromUTF8(" \xc2\xb7 ") + (l.delayed ? "D (T2)" : "I") + juce::String::fromUTF8(" \xc2\xb7 #") + juce::String(static_cast<int>(r->id));
      if (l.inactive) { l.text += " · OFF"; l.amount = 0.f; l.gain = 1.f; l.effective.reset(); }
      ++s.visibleLinks;
    } else {
      l.ghost = true;
      l.delayed = table.classify(info.src, info.dst) == CausalClass::Delayed;
      l.text = a + juce::String::fromUTF8(" \xe2\x86\x92 ") + (l.from == l.to ? juce::String("FB") : b) + juce::String::fromUTF8(" \xc2\xb7 OFF \xc2\xb7 ADD: ") + (l.delayed ? "D (T2)" : "I");
    }
    l.touchesFocus = s.focusNode >= 0 && (l.from == s.focusNode || l.to == s.focusNode);
    s.links.push_back(l);
  }
  return s;
}

// ============================================================================ CROSS : colonnes WT et OP1..OP4, BUS
Scene crossScene(juce::Rectangle<float> area, const RouteData& d, const ViewState& v) {
  Scene s;
  s.network = Network::Cross;
  s.workflowNodes = v.workflowNodes;
  s.style = v.style;
  s.area = area;
  s.fade = v.fade;
  s.showAvailable = v.showAvailable || v.stateFilter == 2;  // INACTIVE : les emplacements libres sont l'objet du filtre
  s.focusLink = v.focusRoute;
  s.focusSlot = v.focusSlot;
  // colonne WT : sept ports d'entrée dans l'ordre de la spécification, puis la sortie de WT
  static const int kPorts[7] = {kPortWtPhase, kPortWtFreq, kPortWtX, kPortWtY, kPortWtZ, kPortWtLevel, kPortWtChar};
  static const char* kPortLabel[7] = {"PHASE", "FREQ", "X", "Y", "Z", "LVL", "CHAR"};
  const float blockW = v.workflowNodes ? juce::jlimit(160.0f, 205.0f, area.getWidth() * 0.27f) : juce::jlimit(150.0f, 210.0f, area.getWidth() * 0.18f);
  const float blockX = area.getX() + area.getWidth() * 0.08f;
  const float top = area.getY() + 30.0f, bottom = area.getBottom() - 8.0f;
  const float rowH = juce::jlimit(22.0f, v.workflowNodes ? 62.0f : 44.0f, (bottom - top) / 8.6f);
  const float span = rowH * 8.6f, y0 = top + std::max(0.0f, (bottom - top - span) * 0.5f);
  for (int k = 0; k < 8; ++k) {
    Node n;
    n.shape = Node::Shape::Port;
    n.label = k < 7 ? juce::String(kPortLabel[k]) : juce::String("OUT");
    n.colour = t::wt;
    const float y = y0 + rowH * (static_cast<float>(k) + (k == 7 ? 1.4f : 0.5f));
    n.box = {blockX, y - rowH * 0.5f + 2.0f, blockW, rowH - 4.0f};
    n.in = n.out = {blockX + blockW, y};
    n.key = k < 7 ? 100 + kPorts[k] : 120;  // ports : 100 + port ; sortie de WT : 120 (OP1..OP4 : 1..4 ; BUS : 5)
    s.nodes.push_back(n);
  }
  s.headers.push_back({"WT", {blockX - 6.0f, y0 - 26.0f, blockW + 12.0f, rowH * 7.0f + 30.0f}, t::wt});
  s.headers.push_back({"", {blockX - 6.0f, y0 + rowH * 7.4f - 2.0f, blockW + 12.0f, rowH + 4.0f}, t::wt});
  // colonne des sources et cibles : OP1..OP4, BUS
  const float colX = area.getX() + area.getWidth() * 0.80f;
  const float rOp = v.workflowNodes ? juce::jlimit(24.0f, 38.0f, rowH * 0.58f) : juce::jlimit(18.0f, 26.0f, rowH * 0.48f);
  for (int k = 0; k < 5; ++k) {
    Node n;
    n.shape = Node::Shape::Operator;
    n.label = k < 4 ? "OP" + juce::String(k + 1) : juce::String("BUS");
    n.colour = k < 4 ? t::fm : t::cross;
    const float y = y0 + span * (static_cast<float>(k) + 0.5f) / 5.0f;
    n.box = juce::Rectangle<float>(rOp * 2.0f, rOp * 2.0f).withCentre({colX, y});
    n.in = {colX - rOp - 3.0f, y - 7.0f};
    n.out = {colX - rOp - 3.0f, y + 7.0f};
    n.key = k < 4 ? kNodeOP1 + k : kNodeBUS;
    s.nodes.push_back(n);
  }
  auto portIndex = [&](int port) {
    for (int k = 0; k < 7; ++k)
      if (kPorts[k] == port) return k;
    return -1;
  };
  auto nodeOf = [&](int graphNode) { return graphNode == kNodeBUS ? 12 : 8 + (graphNode - kNodeOP1); };
  for (size_t k = 0; k < s.nodes.size(); ++k)
    if (s.nodes[k].key == v.focusKey && v.focusKey >= 0) s.focusNode = static_cast<int>(k);
  RouteTable table;
  {
    std::uint32_t next = 1;
    for (const auto& r : d.routes) next = std::max(next, r.id + 1);
    std::string err;
    table.assign(d.routes, next, err);
  }
  const juce::String f = v.filter.toLowerCase();
  std::vector<Link> all;
  for (int slot = 0; slot < kMaxRoutes; ++slot) {
    const auto& info = routeSlotInfo(slot);
    if (info.kind == RouteKind::Internal) continue;
    Link l;
    l.slot = slot;
    l.colour = t::cross;
    if (info.kind == RouteKind::CrossForward) {
      l.from = 7;
      l.to = nodeOf(info.dst);
    } else {
      l.from = nodeOf(info.src);
      l.to = portIndex(info.dst);
    }
    const juce::String a = nodeName(info.src), b = portName(info.dst);
    if (f.isNotEmpty() && !(a + " " + b).toLowerCase().contains(f)) continue;
    const auto& spec = paramSpec(info.depthParam);
    const bool bip = spec.minValue < 0.0f;
    const float range = std::max(std::fabs(spec.minValue), std::fabs(spec.maxValue));
    const float base = d.base[static_cast<size_t>(slot)];
    const Route* r = nullptr;
    for (const auto& x : d.routes)
      if (x.src == info.src && x.dst == info.dst) r = &x;
    // filtre d'état (F-03b, NN-11 ; états du spec §2) : ACTIVE = présentes, INACTIVE = emplacements libres, D (T2) = retardées
    if ((v.stateFilter == 1 && (r == nullptr || !r->enabled)) || (v.stateFilter == 2 && r != nullptr && r->enabled) || (v.stateFilter == 3 && (r == nullptr || r->cls != CausalClass::Delayed))) continue;
    const juce::String unitText = spec.unit[0] != 0 ? " " + juce::String(spec.unit) : juce::String();
    if (r != nullptr) {
      l.id = r->id;
      l.inactive = !r->enabled;
      l.delayed = r->cls == CausalClass::Delayed;
      l.amount = juce::jlimit(0.0f, 1.0f, std::fabs(base) / std::max(1e-6f, range));
      l.negative = bip && base < 0.0f;
      if (d.effective) {
        const float e = (*d.effective)[static_cast<size_t>(slot)];
        if (std::fabs(e - base) > 0.005f * range) l.effective = juce::jlimit(0.0f, 1.0f, std::fabs(e) / std::max(1e-6f, range));
      }
      if (d.gain) l.gain = juce::jlimit(0.0f, 1.0f, (*d.gain)[static_cast<size_t>(slot)]);
      l.text = a + juce::String::fromUTF8(" \xe2\x86\x92 ") + b + juce::String::fromUTF8(" \xc2\xb7 ") + (bip ? signed2(base) : fmt2(base)) + unitText + juce::String::fromUTF8(" \xc2\xb7 ") +
               (l.delayed ? "D (T2)" : "I") + juce::String::fromUTF8(" \xc2\xb7 #") + juce::String(static_cast<int>(r->id));
      if (l.inactive) { l.text += " · OFF"; l.amount = 0.f; l.gain = 1.f; l.effective.reset(); }
      ++s.visibleLinks;
    } else {
      l.ghost = true;
      l.delayed = table.classify(info.src, info.dst) == CausalClass::Delayed;
      l.text = a + juce::String::fromUTF8(" \xe2\x86\x92 ") + b + juce::String::fromUTF8(" \xc2\xb7 OFF \xc2\xb7 ADD: ") + (l.delayed ? "D (T2)" : "I");
    }
    l.touchesFocus = s.focusNode >= 0 && (l.from == s.focusNode || l.to == s.focusNode);
    all.push_back(l);
  }
  // faisceaux (NN-13) : au-delà du seuil, liaisons d'une même source vers un même groupe (ports de WT ; opérateurs),
  // sauf celles du nœud au focus, dépliées
  s.bundled = s.visibleLinks > v.bundleAbove;
  if (!s.bundled) {
    s.links = all;
  } else {
    Node hubWt;
    hubWt.shape = Node::Shape::Port;
    hubWt.colour = t::cross;
    hubWt.in = hubWt.out = {blockX + blockW + 74.0f, y0 + rowH * 3.5f};
    hubWt.key = 200;
    Node hubOp = hubWt;
    hubOp.in = hubOp.out = {colX - rOp - 78.0f, y0 + span * 2.0f / 5.0f};
    hubOp.key = 201;
    const int iWt = static_cast<int>(s.nodes.size());
    s.nodes.push_back(hubWt);
    const int iOp = static_cast<int>(s.nodes.size());
    s.nodes.push_back(hubOp);
    std::map<int, Link> bundles;  // clé : nœud source (faisceau vers les ports de WT) ; 7 : WT vers les opérateurs
    std::map<int, int> counts;
    for (const auto& l : all) {
      if (l.ghost || l.inactive || l.touchesFocus) {
        s.links.push_back(l);
        continue;
      }
      auto it = bundles.find(l.from);
      if (it == bundles.end()) {
        Link b = l;
        b.id = 0;
        b.slot = -1;
        b.to = l.from == 7 ? iOp : iWt;
        b.effective.reset();
        b.mixedSign = false;
        bundles[l.from] = b;
        counts[l.from] = 1;
      } else {
        auto& b = it->second;
        b.amount = std::max(b.amount, l.amount);
        b.mixedSign = b.mixedSign || b.negative != l.negative;
        b.delayed = b.delayed && l.delayed;
        ++counts[l.from];
      }
    }
    for (auto& [src, b] : bundles) {
      b.bundle = counts[src];
      if (b.bundle == 1) {  // un seul membre : liaison ordinaire
        for (const auto& l : all)
          if (!l.ghost && !l.touchesFocus && l.from == src) s.links.push_back(l);
        continue;
      }
      b.text = s.nodes[static_cast<size_t>(src)].label + juce::String::fromUTF8(" \xe2\x86\x92 ") + (src == 7 ? "OP1..OP4" : "WT") + juce::String::fromUTF8(" \xc2\xb7 ") +
               juce::String(b.bundle) + " routes";
      s.links.push_back(b);
    }
    // éventails : du moyeu vers chaque membre atteint par un faisceau (ports de WT ; entrées des opérateurs)
    Scene::Fan fw{s.nodes[static_cast<size_t>(iWt)].in, {}, t::cross}, fo{s.nodes[static_cast<size_t>(iOp)].in, {}, t::cross};
    std::set<int> toPorts, toOps;
    for (const auto& l : all)
      if (!l.ghost && !l.touchesFocus && counts.count(l.from) != 0 && counts[l.from] > 1) (l.from == 7 ? toOps : toPorts).insert(l.to);
    for (int k : toPorts) fw.ends.push_back(s.nodes[static_cast<size_t>(k)].in);
    for (int k : toOps) fo.ends.push_back(s.nodes[static_cast<size_t>(k)].in);
    if (!fw.ends.empty()) s.fans.push_back(fw);
    if (!fo.ends.empty()) s.fans.push_back(fo);
  }
  // tracé orthogonal : couloirs répartis entre les colonnes, par ordre d'arrivée
  if (s.style == LinkStyle::Orthogonal) {
    std::vector<size_t> order;
    for (size_t k = 0; k < s.links.size(); ++k) order.push_back(k);
    auto yOf = [&](const Link& l) { return s.nodes[static_cast<size_t>(l.to)].in.y * 4.0f + s.nodes[static_cast<size_t>(l.from)].out.y; };
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return yOf(s.links[a]) < yOf(s.links[b]); });
    const float x0 = blockX + blockW + 40.0f, x1 = colX - rOp - 44.0f;
    for (size_t k = 0; k < order.size(); ++k) s.links[order[k]].lane = x0 + (x1 - x0) * (static_cast<float>(k) + 0.5f) / static_cast<float>(order.size());
  }
  for (auto& n : s.nodes)
    for (const auto& l : s.links)
      if (!l.ghost && (&s.nodes[static_cast<size_t>(l.from)] == &n || &s.nodes[static_cast<size_t>(l.to)] == &n)) n.linked = true;
  return s;
}

// ============================================================================ matrice globale : sources | domaines | destinations
Scene matrixScene(juce::Rectangle<float> area, const MatrixData& d, MatrixLayout& layout, const ViewState& v) {
  Scene s;
  s.chipAvoid = v.plainWords;
  s.network = Network::Matrix;
  s.style = v.style;
  s.area = area;
  s.fade = v.fade;
  s.focusLink = v.focusRoute;
  layout.sync(d.state);
  const juce::String f = v.filter.toLowerCase();
  std::vector<size_t> vis;  // liens visibles (filtre texte, NN-11)
  for (size_t k = 0; k < d.state.routes.size(); ++k) {
    const auto& r = d.state.routes[k];
    const juce::String hay = (juce::String(modSourceLabel(r.source)) + " " + paramSpec(r.dest).name + " " + paramSpec(r.dest).stableId).toLowerCase();
    const auto status = k < d.status.size() ? d.status[k] : ModInactive::Active;
    const bool match =
        v.stateFilter == 0 || (v.stateFilter == 1 && status == ModInactive::Active) || (v.stateFilter == 2 && status != ModInactive::Active) ||
        (v.stateFilter == 3 && status == ModInactive::Active && std::find(d.modulatedDest.begin(), d.modulatedDest.end(), r.dest) != d.modulatedDest.end());
    if (match && (f.isEmpty() || hay.contains(f))) vis.push_back(k);
  }
  s.visibleLinks = static_cast<int>(vis.size());
  s.bundled = s.visibleLinks > v.bundleAbove;
  // ---- colonne des sources, par famille (positions fixes, liées ou non)
  // page MATRIX (MX-NET-01) : bandeau de 26 px réservé en bas pour le libellé de la liaison choisie, s'il ne tient pas près du tracé
  const float top = area.getY() + 10.0f, bottom = area.getBottom() - (v.plainWords ? 32.0f : 6.0f);
  const float units = static_cast<float>(kNumModSources - 1) + kSourceFamilies * 1.0f;
  float rowH = (bottom - top) / units;
  s.compact = rowH < 14.0f;  // libellé de 12 px logiques dans une rangée de 14 px au moins (NN-16) ; sinon familles repliées
  const float srcX = area.getX() + 14.0f, srcW = juce::jlimit(112.0f, 150.0f, area.getWidth() * 0.12f) + (rowH < 14.0f ? 40.0f : 0.0f);
  std::array<int, kNumModSources> srcNode{};
  srcNode.fill(-1);
  std::array<int, kSourceFamilies> famNode{};
  famNode.fill(-1);
  if (!s.compact) {
    float y = top;
    for (int fam = 0; fam < kSourceFamilies; ++fam) {
      s.headers.push_back({sourceFamilyName(fam), {srcX, y, srcW, rowH}, t::mod});
      y += rowH;
      for (int src = 1; src < kNumModSources; ++src) {
        if (sourceFamily(static_cast<ModSource>(src)) != fam) continue;
        Node n;
        n.shape = Node::Shape::Source;
        n.label = modSourceLabel(static_cast<ModSource>(src));
        n.colour = t::mod;
        n.box = {srcX, y + 1.0f, srcW, rowH - 2.0f};
        n.out = {srcX + srcW, y + rowH * 0.5f};
        n.in = n.out;
        n.key = src;
        n.group = fam;
        srcNode[static_cast<size_t>(src)] = static_cast<int>(s.nodes.size());
        s.nodes.push_back(n);
        y += rowH;
      }
    }
  } else {
    rowH = std::min(30.0f, (bottom - top) / static_cast<float>(kSourceFamilies));
    for (int fam = 0; fam < kSourceFamilies; ++fam) {
      Node n;
      n.shape = Node::Shape::Family;
      int count = 0;
      for (int src = 1; src < kNumModSources; ++src) count += sourceFamily(static_cast<ModSource>(src)) == fam ? 1 : 0;
      n.label = sourceFamilyName(fam);
      n.detail = juce::String(count);
      n.colour = t::mod;
      const float y = top + rowH * static_cast<float>(fam);
      n.box = {srcX, y + 3.0f, srcW, rowH - 6.0f};
      n.out = n.in = {srcX + srcW, y + rowH * 0.5f};
      n.key = 1000 + fam;
      n.group = fam;
      famNode[static_cast<size_t>(fam)] = static_cast<int>(s.nodes.size());
      s.nodes.push_back(n);
    }
  }
  auto sourceNodeOf = [&](ModSource src) {
    const int n = srcNode[static_cast<size_t>(src)];
    return n >= 0 ? n : famNode[static_cast<size_t>(sourceFamily(src))];
  };
  for (size_t k = 0; k < s.nodes.size(); ++k)
    if (v.focusKey >= 0 && s.nodes[k].key == v.focusKey) s.focusNode = static_cast<int>(k);
  // ---- liens individuels
  auto makeLink = [&](size_t k, int to) {
    const auto& r = d.state.routes[k];
    Link l;
    l.from = sourceNodeOf(r.source);
    l.to = to;
    l.id = r.id;
    l.amount = juce::jlimit(0.0f, 1.0f, std::fabs(r.depth));
    l.negative = r.depth < 0.0f;
    l.polarity = static_cast<int>(r.polarity);
    l.invert = r.invert;
    const ModInactive st = k < d.status.size() ? d.status[k] : ModInactive::Active;
    l.inactive = st != ModInactive::Active;
    l.colour = t::mod;
    if (v.plainWords) {  // page MATRIX (O-2e, MX-NET-01) : mêmes mots que le tableau
      const int pct = juce::roundToInt(r.depth * 100.0f);
      const auto amount = (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
      l.text = juce::String(modSourceLabel(r.source)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + paramSpec(r.dest).name + juce::String::fromUTF8(" \xc2\xb7 ") + amount +
               juce::String::fromUTF8(" \xc2\xb7 ") + modCurveName(r.curve) +
               (l.inactive ? juce::String::fromUTF8(" \xc2\xb7 ") + (st == ModInactive::Disabled ? "off" : "inactive") : juce::String());
      return l;
    }
    l.text = juce::String(modSourceLabel(r.source)) + juce::String::fromUTF8(" \xe2\x86\x92 ") + paramSpec(r.dest).name + juce::String::fromUTF8(" \xc2\xb7 ") + signed2(r.depth) +
             juce::String::fromUTF8(" \xc2\xb7 ") + modCurveName(r.curve) + juce::String::fromUTF8(" \xc2\xb7 ") + (r.rate == ModRate::Audio ? "audio" : "control") +
             juce::String::fromUTF8(" \xc2\xb7 #") + juce::String(static_cast<int>(r.id)) + (l.inactive ? juce::String::fromUTF8(" \xc2\xb7 ") + modInactiveText(st) : juce::String());
    return l;
  };
  const float domX = area.getX() + area.getWidth() * 0.47f, domW = juce::jlimit(120.0f, 150.0f, area.getWidth() * 0.11f);
  const float drawX = area.getX() + area.getWidth() * 0.66f, drawW = area.getRight() - drawX - 10.0f;
  auto destRows = [&](const std::vector<std::pair<int, std::vector<int>>>& groups, float x, float w, float anchorY, const std::set<int>& shown) {
    // groupes (domaine, toutes ses destinations dans l'ordre stable) -> nœuds des destinations montrées, en-têtes ; renvoie
    // ParamId -> nœud. F-03c (NN-10) : une destination sans lien garde sa rangée vide (aucun nœud), de sorte qu'un retrait ne
    // déplace rien ; anchorY >= 0 : tiroir ancré en haut sur cette ordonnée (son domaine), indépendant du nombre de rangées
    std::map<int, int> out;
    int rows = 0;
    for (const auto& gp : groups) rows += 1 + static_cast<int>(gp.second.size());
    const float rh = anchorY >= 0.0f ? 22.0f : juce::jlimit(14.0f, 22.0f, (bottom - top) / std::max(1.0f, static_cast<float>(rows)));
    float y = top;
    if (anchorY >= 0.0f) y = juce::jlimit(top, std::max(top, bottom - rh * static_cast<float>(rows)), anchorY - rh * 1.5f);
    for (const auto& [dom, ids] : groups) {
      s.headers.push_back({MatrixLayout::domainName(dom), {x, y, w, rh}, MatrixLayout::domainColour(dom)});
      y += rh;
      for (int id : ids) {
        if (shown.count(id) == 0) {  // place gardée (aucun lien visible)
          y += rh;
          continue;
        }
        Node n;
        n.shape = Node::Shape::Destination;
        n.label = paramSpec(id).name;
        n.colour = MatrixLayout::domainColour(dom);
        n.box = {x, y + 1.0f, w, rh - 2.0f};
        n.in = n.out = {x, y + rh * 0.5f};
        n.key = 10000 + id;
        n.group = dom;
        out[id] = static_cast<int>(s.nodes.size());
        s.nodes.push_back(n);
        y += rh;
      }
    }
    return out;
  };
  if (v.domainCards && !s.bundled) {
    // The domains are readable landmarks, not bundles: retain each route's ID, destination,
    // selection, telemetry and hit target. Sparse cards use available height; dense cards
    // overflow in scene coordinates and are framed by the existing MATRIX-only zoom.
    std::set<int> visDest;
    std::array<int, MatrixLayout::kDomains> counts{};
    for (size_t k : vis) {
      visDest.insert(idx(d.state.routes[k].dest));
      ++counts[size_t(MatrixLayout::domainOf(d.state.routes[k].dest))];
    }
    float required = 0;
    for (int dom = 0; dom < MatrixLayout::kDomains; ++dom)
      required += 48.0f + 24.0f * float(layout.order()[size_t(dom)].size());
    const float extra = std::max(0.0f, bottom - top - required) / MatrixLayout::kDomains;
    const float cardX = area.getX() + area.getWidth() * 0.59f;
    const float cardW = area.getRight() - cardX - 10.0f;
    std::map<int, int> rowsOf;
    float y = top;
    for (int dom = 0; dom < MatrixLayout::kDomains; ++dom) {
      Node header;
      header.shape = Node::Shape::Domain;
      header.label = MatrixLayout::domainName(dom);
      header.detail = juce::String(counts[size_t(dom)]);
      header.colour = MatrixLayout::domainColour(dom);
      header.box = {cardX, y + 3, cardW, 36};
      header.in = {cardX, y + 21};
      header.out = {cardX + cardW, y + 21};
      header.key = 20000 + dom;
      header.group = dom;
      header.linked = counts[size_t(dom)] != 0;
      if (v.focusDomain == dom) s.focusNode = int(s.nodes.size());
      s.nodes.push_back(header);
      y += 42;
      for (int id : layout.order()[size_t(dom)]) {
        if (id >= 0 && visDest.count(id)) {
          Node n;
          n.shape = Node::Shape::Destination;
          n.label = paramSpec(id).name;
          n.colour = MatrixLayout::domainColour(dom);
          n.box = {cardX, y, cardW, 22};
          n.in = n.out = {cardX, y + 11};
          n.key = 10000 + id;
          n.group = dom;
          rowsOf[id] = int(s.nodes.size());
          s.nodes.push_back(n);
        }
        y += 24; // retain the established positions of removed destinations
      }
      y += 6 + extra;
    }
    for (size_t k : vis) {
      Link l = makeLink(k, rowsOf.at(idx(d.state.routes[k].dest)));
      l.touchesFocus = (s.focusNode >= 0 && (l.from == s.focusNode || l.to == s.focusNode)) ||
                        (v.focusDomain >= 0 && MatrixLayout::domainOf(d.state.routes[k].dest) == v.focusDomain);
      s.links.push_back(l);
    }
  } else if (!s.bundled) {
    // liste des destinations liées, par domaine, dans l'ordre stable (places vides gardées)
    std::vector<std::pair<int, std::vector<int>>> groups;
    std::set<int> visDest;
    for (size_t k : vis) visDest.insert(idx(d.state.routes[k].dest));
    for (int dom = 0; dom < MatrixLayout::kDomains; ++dom) {
      std::vector<int> ids, any;
      for (int id : layout.order()[static_cast<size_t>(dom)])
        {
          ids.push_back(id);  // -1 : place d'une destination retirée, gardée vide jusqu'au compactage
          if (id >= 0 && visDest.count(id) != 0) any.push_back(id);
        }
      if (!any.empty()) groups.emplace_back(dom, ids);
    }
    const auto rowsOf = destRows(groups, domX, area.getRight() - domX - 10.0f, -1.0f, visDest);
    for (size_t k : vis) {
      Link l = makeLink(k, rowsOf.at(idx(d.state.routes[k].dest)));
      l.touchesFocus = s.focusNode >= 0 && (l.from == s.focusNode || l.to == s.focusNode);
      s.links.push_back(l);
    }
  } else {
    // domaines (positions fixes, les sept) ; faisceaux source -> domaine ; dépliage du focus dans le tiroir
    std::array<int, MatrixLayout::kDomains> domNode{};
    std::array<int, MatrixLayout::kDomains> domCount{};
    domCount.fill(0);
    for (size_t k : vis) ++domCount[static_cast<size_t>(MatrixLayout::domainOf(d.state.routes[k].dest))];
    const float dh = (bottom - top) / static_cast<float>(MatrixLayout::kDomains);
    for (int dom = 0; dom < MatrixLayout::kDomains; ++dom) {
      Node n;
      n.shape = Node::Shape::Domain;
      n.label = MatrixLayout::domainName(dom);
      n.detail = juce::String(domCount[static_cast<size_t>(dom)]);
      n.colour = MatrixLayout::domainColour(dom);
      const float y = top + dh * static_cast<float>(dom);
      n.box = {domX, y + dh * 0.5f - 15.0f, domW, 30.0f};
      n.in = {domX, y + dh * 0.5f};
      n.out = {domX + domW, y + dh * 0.5f};
      n.key = 20000 + dom;
      n.group = dom;
      n.linked = domCount[static_cast<size_t>(dom)] > 0;
      domNode[static_cast<size_t>(dom)] = static_cast<int>(s.nodes.size());
      s.nodes.push_back(n);
      if (v.focusDomain == dom) s.focusNode = static_cast<int>(s.nodes.size()) - 1;
    }
    // liens dépliés : ceux du nœud source au focus, ou ceux du domaine au focus
    std::vector<size_t> unfold;
    for (size_t k : vis) {
      const auto& r = d.state.routes[k];
      const bool bySource = v.focusKey >= 0 && (static_cast<int>(r.source) == v.focusKey || (s.compact && 1000 + sourceFamily(r.source) == v.focusKey));
      const bool byDomain = v.focusDomain >= 0 && MatrixLayout::domainOf(r.dest) == v.focusDomain;
      const bool chosen = v.plainWords && v.focusRoute != 0 && r.id == v.focusRoute;  // page MATRIX (MX-NET-01) : rangée choisie dépliée
      if (bySource || byDomain || chosen) unfold.push_back(k);
    }
    std::map<int, int> rowsOf;
    if (!unfold.empty()) {
      std::vector<std::pair<int, std::vector<int>>> groups, compact;
      std::set<int> ud;
      for (size_t k : unfold) ud.insert(idx(d.state.routes[k].dest));
      for (int dom = 0; dom < MatrixLayout::kDomains; ++dom) {
        std::vector<int> ids, any;
        for (int id : layout.order()[static_cast<size_t>(dom)]) {
          ids.push_back(id);
          if (id >= 0 && ud.count(id) != 0) any.push_back(id);
        }
        if (!any.empty()) {
          groups.emplace_back(dom, ids);
          compact.emplace_back(dom, any);
        }
      }
      // tiroir d'un seul domaine : ancré sur lui, toutes ses places gardées (NN-10) ; tiroir de plusieurs domaines (source au
      // focus) : destinations du nœud seules, dans l'ordre stable, depuis le haut de la zone
      if (groups.size() == 1) rowsOf = destRows(groups, drawX, drawW, s.nodes[static_cast<size_t>(domNode[static_cast<size_t>(groups[0].first)])].in.y, ud);
      else rowsOf = destRows(compact, drawX, drawW, -1.0f, ud);
    }
    std::map<std::pair<int, int>, Link> bundles;
    std::map<std::pair<int, int>, int> counts;
    std::set<size_t> unfolded(unfold.begin(), unfold.end());
    for (size_t k : vis) {
      const auto& r = d.state.routes[k];
      const int dom = MatrixLayout::domainOf(r.dest);
      if (unfolded.count(k) != 0) {
        Link l = makeLink(k, rowsOf.at(idx(r.dest)));
        l.touchesFocus = true;
        s.links.push_back(l);
        continue;
      }
      const std::pair<int, int> key{sourceNodeOf(r.source), dom};
      Link l = makeLink(k, domNode[static_cast<size_t>(dom)]);
      auto it = bundles.find(key);
      if (it == bundles.end()) {
        bundles[key] = l;
        counts[key] = 1;
      } else {
        auto& b = it->second;
        b.amount = std::max(b.amount, l.amount);
        b.mixedSign = b.mixedSign || b.negative != l.negative;
        b.inactive = b.inactive && l.inactive;
        ++counts[key];
      }
    }
    for (auto& [key, b] : bundles) {
      b.bundle = counts[key];
      if (b.bundle > 1) {
        b.id = 0;
        b.polarity = -1;
        b.invert = false;
        b.text = s.nodes[static_cast<size_t>(key.first)].label + juce::String::fromUTF8(" \xe2\x86\x92 ") + MatrixLayout::domainName(key.second) + juce::String::fromUTF8(" \xc2\xb7 ") +
                 juce::String(b.bundle) + " links";
      }
      b.touchesFocus = false;
      s.links.push_back(b);
    }
    // nœuds hors focus estompés (matrice dense) : sources sans lien déplié
    if (!unfold.empty()) {
      std::set<int> keep;
      for (const auto& l : s.links)
        if (l.touchesFocus) keep.insert(l.from);
      for (size_t k = 0; k < s.nodes.size(); ++k)
        if ((s.nodes[k].shape == Node::Shape::Source || s.nodes[k].shape == Node::Shape::Family) && keep.count(static_cast<int>(k)) == 0) s.nodes[k].dimmed = true;
    }
  }
  // couloirs du tracé orthogonal
  if (s.style == LinkStyle::Orthogonal) {
    std::vector<size_t> order;
    for (size_t k = 0; k < s.links.size(); ++k) order.push_back(k);
    auto keyOf = [&](const Link& l) { return s.nodes[static_cast<size_t>(l.to)].in.y * 4.0f + s.nodes[static_cast<size_t>(l.from)].out.y; };
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return keyOf(s.links[a]) < keyOf(s.links[b]); });
    for (size_t k = 0; k < order.size(); ++k) {
      auto& l = s.links[order[k]];
      const float x0 = s.nodes[static_cast<size_t>(l.from)].out.x + 26.0f, x1 = s.nodes[static_cast<size_t>(l.to)].in.x - 26.0f;
      l.lane = x0 + (x1 - x0) * (static_cast<float>(k) + 0.5f) / static_cast<float>(order.size());
    }
  }
  for (const auto& l : s.links) {
    if (l.ghost) continue;
    s.nodes[static_cast<size_t>(l.from)].linked = true;
    s.nodes[static_cast<size_t>(l.to)].linked = true;
  }
  // détail d'une destination : profondeur signée de son lien, ou nombre de liens
  for (size_t k = 0; k < s.nodes.size(); ++k) {
    if (s.nodes[k].shape != Node::Shape::Destination) continue;
    int n = 0;
    float depth = 0.0f;
    for (const auto& l : s.links)
      if (l.to == static_cast<int>(k)) {
        ++n;
        depth = l.negative ? -l.amount : l.amount;
      }
    s.nodes[k].detail = n == 1 ? signed2(depth) : juce::String::fromUTF8("\xc3\x97") + juce::String(n);
  }
  // F-03d-0 (NN-02) : activité publiée des sources (famille repliée : maximum de ses sources) et anneau Effective des
  // destinations publiées modulées ; rien sans donnée publiée, aucune valeur déduite de la profondeur (NN-06)
  auto level = [](float x) { return std::isfinite(x) ? juce::jlimit(0.0f, 1.0f, std::fabs(x)) : 0.0f; };
  if (d.sources) {
    std::array<float, kSourceFamilies> famMax{};
    famMax.fill(0.0f);
    for (int src = 1; src < kNumModSources; ++src) {
      auto& m = famMax[static_cast<size_t>(sourceFamily(static_cast<ModSource>(src)))];
      m = std::max(m, level((*d.sources)[static_cast<size_t>(src)]));
    }
    for (auto& n : s.nodes) {
      if (n.shape == Node::Shape::Source && n.key > 0 && n.key < kNumModSources) n.activity = level((*d.sources)[static_cast<size_t>(n.key)]);
      else if (n.shape == Node::Shape::Family && n.group >= 0 && n.group < kSourceFamilies) n.activity = famMax[static_cast<size_t>(n.group)];
    }
  }
  for (auto& n : s.nodes)
    if (n.shape == Node::Shape::Destination)
      if (const auto it = d.destEffective.find(n.key - 10000); it != d.destEffective.end()) n.ring = level(it->second);
  return s;
}

// ============================================================================ dessin
namespace {

Trace traceOf(const Scene& s, const Link& l) {
  const Node& a = s.nodes[static_cast<size_t>(l.from)];
  const Node& b = s.nodes[static_cast<size_t>(l.to)];
  if (s.network == Network::Fm) {
    const float ra = a.box.getWidth() * 0.5f, rb = b.box.getWidth() * 0.5f;
    if (l.from == l.to) return selfLoop(a.box.getCentre(), ra, unit(a.box.getCentre() - s.area.getCentre()));
    return operatorCurve(a.box.getCentre(), ra, b.box.getCentre(), rb, 0.17f);
  }
  return columnTrace(a.out, b.in, s.style, l.lane);
}

void paintLink(juce::Graphics& g, const Scene& s, const Link& l, float alpha, bool selected, std::vector<juce::Rectangle<float>>& taken) {
  Trace tr = traceOf(s, l);
  const LinkLook look = linkLook(l);  // F-03b (FB-STATES) : même règle que la lecture des tests
  const float w = look.width + (selected ? 1.0f : 0.0f);
  juce::Colour c = l.ghost ? t::textMute : (l.inactive ? tok2::inactive : l.colour);
  c = c.withMultipliedAlpha(look.alpha * alpha);
  // tracé raccourci sous la pointe (flèche creuse lisible)
  const bool hollow = look.hollowArrow;
  juce::Path body = tr.path;
  if (selected) {
    g.setColour(c.withMultipliedAlpha(0.22f));
    g.strokePath(body, juce::PathStrokeType(w + 6.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  }
  const juce::PathStrokeType st(w, juce::PathStrokeType::curved, juce::PathStrokeType::butt);
  if (look.dotted || look.longDash) {
    const float dotted[2] = {1.6f, 3.4f}, longDash[2] = {9.0f, 5.0f};
    juce::Path dashed;
    st.createDashedStroke(dashed, body, look.dotted ? dotted : longDash, 2);
    g.setColour(c);
    g.fillPath(dashed);
  } else {
    g.setColour(c);
    g.strokePath(body, st);
  }
  // Effective publiée : second trait intérieur (NN-02)
  if (l.effective && !l.ghost) {
    g.setColour(tok2::effective.withMultipliedAlpha(0.95f * l.gain * alpha));
    g.strokePath(body, juce::PathStrokeType(1.0f + 2.4f * std::sqrt(*l.effective), juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
  }
  // pointe
  if (l.ghost) {
    const P b = tr.end - tr.tangent * 6.0f;
    juce::Path ch;
    ch.startNewSubPath(b + perp(tr.tangent) * 3.5f);
    ch.lineTo(tr.end);
    ch.lineTo(b - perp(tr.tangent) * 3.5f);
    g.setColour(c);
    g.strokePath(ch, juce::PathStrokeType(1.1f));
  } else if (!(s.nodes[static_cast<size_t>(l.to)].label.isEmpty() && s.nodes[static_cast<size_t>(l.to)].shape == Node::Shape::Port)) {
    arrowHead(g, tr.end, tr.tangent, w, c, hollow);  // un faisceau finit sur un moyeu : pas de pointe (l'éventail la porte)
  }
  // origine : polarité (losange plein Centered, creux Free) et INV (matrice)
  if (look.origin != 0) {
    juce::Path dmd;
    const P o = tr.start + P(5.0f * (tr.end.x >= tr.start.x ? 1.0f : -1.0f), 0.0f);
    dmd.startNewSubPath(o + P(0.0f, -4.0f));
    dmd.lineTo(o + P(4.0f, 0.0f));
    dmd.lineTo(o + P(0.0f, 4.0f));
    dmd.lineTo(o + P(-4.0f, 0.0f));
    dmd.closeSubPath();
    g.setColour(c);
    if (look.origin == 1) g.fillPath(dmd);
    else g.strokePath(dmd, juce::PathStrokeType(1.1f));
    if (look.inv) {
      g.setFont(valueFont(9.0f, true));
      g.drawText("INV", juce::Rectangle<float>(o.x + 6.0f, o.y - 12.0f, 24.0f, 10.0f), juce::Justification::centredLeft, false);
    }
  }
  // D (T2) : marque sur la liaison et pastille de retard au port d'arrivée (NN-01, NN-24)
  if (l.delayed && l.bundle == 1) {
    const float L = tr.path.getLength();
    const P m = tr.path.getPointAlongPath(L * 0.70f);
    const juce::Rectangle<float> badge(m.x - 7.0f, m.y - 7.0f, 14.0f, 14.0f);
    g.setColour(t::carbon.withMultipliedAlpha(alpha * (l.ghost ? 0.8f : 1.0f)));
    g.fillEllipse(badge);
    g.setColour(c);
    g.drawEllipse(badge, 1.0f);
    g.setFont(valueFont(9.5f, true));
    g.drawText(s.plainLoop ? juce::String::fromUTF8("\xe2\x86\xba") : juce::String("D"), badge, juce::Justification::centred, false);  // O-3 : « ↺ »
    if (!l.ghost) {
      const P pip = tr.end - tr.tangent * (9.0f + 0.9f * w) - perp(tr.tangent) * (5.0f + w * 0.5f);
      g.drawEllipse(pip.x - 2.6f, pip.y - 2.6f, 5.2f, 5.2f, 1.2f);
    }
  }
  // faisceau : compteur près de l'arrivée
  if (l.bundle > 1) {
    // compteur sur le faisceau, à la première position libre (aucun compteur sur un autre, NN-14)
    const float L = tr.path.getLength();
    const juce::String txt = juce::String::fromUTF8("\xc3\x97") + juce::String(l.bundle);
    const auto f = valueFont(10.5f, true);
    const float tw = draw::textWidth(f, txt) + 8.0f;
    const float t0 = s.network == Network::Cross ? 0.30f : 0.58f;
    juce::Rectangle<float> chip;
    bool placed = false;
    for (float dt : {0.0f, 0.08f, -0.08f, 0.16f, -0.16f, 0.24f, -0.24f, 0.32f}) {
      const P m = tr.path.getPointAlongPath(L * juce::jlimit(0.08f, 0.92f, t0 + dt));
      chip = {m.x - tw * 0.5f, m.y - 8.0f, tw, 16.0f};
      bool clash = false;
      for (const auto& r : taken) clash = clash || r.expanded(2.0f).intersects(chip);
      if (!clash) {
        placed = true;
        break;
      }
    }
    if (!placed) return;
    taken.push_back(chip);
    g.setColour(t::carbon.withMultipliedAlpha(0.92f * alpha));
    g.fillRoundedRectangle(chip, 4.0f);
    g.setColour(c);
    g.drawRoundedRectangle(chip, 4.0f, 1.0f);
    g.setFont(f);
    g.drawText(txt, chip, juce::Justification::centred, false);
  }
}

void paintNode(juce::Graphics& g, const Node& n, bool focused, bool workflow) {
  const float a = n.dimmed ? 0.45f : 1.0f;
  const auto lab = labelOf(n);
  switch (n.shape) {
    case Node::Shape::Operator: {
      const auto c = n.box.getCentre();
      const float r = n.box.getWidth() * 0.5f;
      if (focused) {
        g.setColour(n.colour.withAlpha(0.18f));
        g.fillEllipse(n.box.expanded(9.0f));
      }
      if(workflow) g.setGradientFill(juce::ColourGradient(juce::Colour(0xff536673),n.box.getTopLeft(),juce::Colour(0xff344651),n.box.getBottomRight(),false));
      else g.setColour(t::carbon);
      g.fillEllipse(n.box);
      g.setColour(tok2::relief2);
      g.drawEllipse(n.box.reduced(4.0f), 1.0f);
      g.setColour(n.colour.withAlpha(n.linked ? 1.0f : 0.5f));
      g.drawEllipse(n.box.reduced(1.0f), workflow ? 3.4f : 2.2f);
      g.setColour(t::text.withMultipliedAlpha(a));
      g.setFont(labelFont(lab.size, lab.bold));
      g.drawText(n.label, lab.box, lab.just, false);
      if (focused) {
        g.setColour(t::focus);
        g.drawEllipse(juce::Rectangle<float>(c.x - r - 5.0f, c.y - r - 5.0f, (r + 5.0f) * 2.0f, (r + 5.0f) * 2.0f), 1.6f);
      }
      break;
    }
    case Node::Shape::Port: {
      if (n.label.isEmpty()) {  // moyeu de faisceau
        g.setColour(n.colour.withAlpha(0.85f));
        g.fillEllipse(n.in.x - 3.0f, n.in.y - 3.0f, 6.0f, 6.0f);
        break;
      }
      g.setColour(workflow ? juce::Colour(focused ? 0xff526975 : 0xff3d505c) : (focused ? tok2::relief2 : tok2::relief1.withAlpha(0.9f)));
      g.fillRoundedRectangle(n.box, 4.0f);
      g.setColour(n.colour.withAlpha(n.linked ? 0.55f : 0.25f));
      g.drawRoundedRectangle(n.box.reduced(0.5f), 4.0f, 1.0f);
      g.setColour(t::text.withMultipliedAlpha(n.linked ? 1.0f : 0.7f));
      g.setFont(labelFont(lab.size, lab.bold));
      g.drawText(n.label, lab.box, lab.just, false);
      const P p = n.in;
      g.setColour(n.colour);
      if (n.linked) g.fillEllipse(p.x - 4.0f, p.y - 4.0f, 8.0f, 8.0f);
      else g.drawEllipse(p.x - 3.5f, p.y - 3.5f, 7.0f, 7.0f, 1.2f);
      if (focused) draw::focusRing(g, n.box.expanded(2.0f), 5.0f);
      break;
    }
    case Node::Shape::Source:
    case Node::Shape::Family: {
      // F-03d-0 (NN-02) : activité publiée ; la longueur et le rayon portent la valeur (INV-12). Remplissage derrière le
      // libellé (lisible dans une rangée de 14 px), trait de niveau au bas de la case quand elle est assez haute, halo du port
      const auto act = nodeLook(n);
      g.setColour((focused ? tok2::relief2 : tok2::relief1).withMultipliedAlpha(a));
      g.fillRoundedRectangle(n.box, 3.0f);
      if (act.bar > 0.0f) {
        g.setColour(n.colour.withMultipliedAlpha(0.24f * a));
        g.fillRoundedRectangle(n.box.withWidth(n.box.getWidth() * act.bar), 3.0f);
        if (n.box.getHeight() >= 20.0f) {
          g.setColour(n.colour.withMultipliedAlpha(0.95f * a));
          g.fillRect(juce::Rectangle<float>(n.box.getX() + 4.0f, n.box.getBottom() - 3.0f, (n.box.getWidth() - 8.0f) * act.bar, 1.5f));
        }
      }
      g.setColour(n.colour.withAlpha((n.linked ? 0.55f : 0.18f) * a));
      g.drawRoundedRectangle(n.box.reduced(0.5f), 3.0f, 1.0f);
      g.setColour((n.linked ? t::text : t::textDim).withMultipliedAlpha(a));
      g.setFont(labelFont(lab.size, lab.bold));
      g.drawText(n.label, lab.box, lab.just, true);
      if (n.detail.isNotEmpty()) {
        g.setFont(valueFont(10.5f));
        g.setColour(t::textDim.withMultipliedAlpha(a));
        g.drawText(n.detail, n.box.reduced(8.0f, 0.0f), juce::Justification::centredRight, false);
      }
      if (act.halo > 0.0f) {
        const float r = 4.0f + 5.0f * act.halo;
        g.setColour(n.colour.withMultipliedAlpha(0.45f * act.halo * a));
        g.fillEllipse(n.out.x - r, n.out.y - r, 2.0f * r, 2.0f * r);
      }
      g.setColour(n.colour.withMultipliedAlpha(a));
      if (n.linked) g.fillEllipse(n.out.x - 3.5f, n.out.y - 3.5f, 7.0f, 7.0f);
      else g.drawEllipse(n.out.x - 3.0f, n.out.y - 3.0f, 6.0f, 6.0f, 1.0f);
      if (focused) draw::focusRing(g, n.box.expanded(2.0f), 4.0f);
      break;
    }
    case Node::Shape::Domain: {
      g.setColour(focused ? tok2::relief2 : tok2::relief1);
      g.fillRoundedRectangle(n.box, 4.0f);
      g.setColour(n.colour.withAlpha(n.linked ? 0.9f : 0.35f));
      g.fillRoundedRectangle(n.box.withWidth(4.0f), 2.0f);
      g.setColour(t::glassEdge);
      g.drawRoundedRectangle(n.box.reduced(0.5f), 4.0f, 1.0f);
      g.setColour(n.linked ? t::text : t::textDim);
      g.setFont(labelFont(lab.size, lab.bold));
      g.drawText(n.label, lab.box, lab.just, false);
      g.setFont(valueFont(10.5f));
      g.setColour(t::textDim);
      g.drawText(n.detail, n.box.reduced(10.0f, 0.0f), juce::Justification::centredRight, false);
      g.setColour(t::mod);
      if (n.linked) g.fillEllipse(n.in.x - 3.5f, n.in.y - 3.5f, 7.0f, 7.0f);
      if (focused) draw::focusRing(g, n.box.expanded(2.0f), 5.0f);
      break;
    }
    case Node::Shape::Destination: {
      g.setColour(tok2::relief1.withAlpha(0.75f));
      g.fillRoundedRectangle(n.box, 3.0f);
      g.setColour(n.colour.withAlpha(0.8f));
      g.fillRect(n.box.withWidth(3.0f).reduced(0.0f, 2.0f));
      g.setColour(t::text);
      g.setFont(labelFont(lab.size, lab.bold));
      g.drawText(n.label, lab.box, lab.just, true);
      if (n.detail.isNotEmpty()) {
        g.setFont(valueFont(10.5f));
        g.setColour(t::textDim);
        g.drawText(n.detail, n.box.reduced(6.0f, 0.0f), juce::Justification::centredRight, false);
      }
      g.setColour(t::mod);
      g.fillEllipse(n.in.x - 3.0f, n.in.y - 3.0f, 6.0f, 6.0f);
      if (const auto act = nodeLook(n); act.ring >= 0.0f) {
        // F-03d-0 (NN-02) : anneau Effective dans la case, avant la valeur (au point d'arrivée, la pointe le cachait) ;
        // arc de 270° comme l'anneau des commandes
        constexpr float kStart = juce::MathConstants<float>::pi * 1.25f, kSweep = juce::MathConstants<float>::pi * 1.5f;
        const P c(n.box.getRight() - 60.0f, n.box.getCentreY());
        const float rr = std::min(6.0f, n.box.getHeight() * 0.5f - 1.0f);
        juce::Path track, value;
        track.addCentredArc(c.x, c.y, rr, rr, 0.0f, kStart, kStart + kSweep, true);
        g.setColour(tok2::effective.withMultipliedAlpha(0.30f));
        g.strokePath(track, juce::PathStrokeType(1.4f));
        if (act.ring > 0.0f) {
          value.addCentredArc(c.x, c.y, rr, rr, 0.0f, kStart, kStart + kSweep * act.ring, true);
          g.setColour(tok2::effective);
          g.strokePath(value, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
      }
      break;
    }
  }
}

}  // namespace

std::vector<LabelBox> nodeLabels(const Scene& s) {
  std::vector<LabelBox> out;
  for (const auto& n : s.nodes) {
    if (n.label.isEmpty()) continue;
    const auto l = labelOf(n);
    const auto f = labelFont(l.size, l.bold);
    const float w = std::min(l.box.getWidth(), draw::textWidth(f, n.label));
    juce::Rectangle<float> r = l.box.withSizeKeepingCentre(w, l.size * 1.2f);
    if (l.just.testFlags(juce::Justification::left)) r = r.withX(l.box.getX());
    out.push_back({r, l.size});
  }
  return out;
}

void paintScene(juce::Graphics& g, const Scene& s, Layer layer) {
  const bool all = layer == Layer::All;
  // en-têtes de groupe (bloc WT de CROSS ; familles et domaines de la matrice)
  for (const auto& h : s.headers) {
    if (!all && layer != Layer::Static) break;
    if (s.network == Network::Cross) {
      g.setColour(tok2::relief0.withAlpha(0.6f));
      g.fillRoundedRectangle(h.box, 6.0f);
      g.setColour(h.colour.withAlpha(0.35f));
      g.drawRoundedRectangle(h.box.reduced(0.5f), 6.0f, 1.0f);
      if (h.text.isNotEmpty()) {
        g.setColour(h.colour);
        g.setFont(draw::hudTitleFont(13.0f));
        g.drawText(h.text, h.box.withHeight(24.0f).reduced(10.0f, 0.0f), juce::Justification::centredLeft, false);
        g.setColour(t::textDim);
        g.setFont(labelFont(11.0f));
        g.drawText("INPUTS", h.box.withHeight(24.0f).reduced(10.0f, 0.0f), juce::Justification::centredRight, false);
      }
      continue;
    }
    g.setColour(h.colour.withAlpha(0.9f));
    g.setFont(labelFont(11.0f, true));
    g.drawText(h.text, h.box.withTrimmedLeft(2.0f), juce::Justification::centredLeft, false);
    g.setColour(t::glassEdge);
    const float tw = draw::textWidth(labelFont(11.0f, true), h.text) + 8.0f;
    g.drawHorizontalLine(static_cast<int>(h.box.getCentreY()), h.box.getX() + tw, h.box.getRight());
  }
  // éventails des moyeux (faisceaux) : fins, vers chaque membre du groupe d'arrivée
  for (const auto& f : s.fans)
    for (const auto& e : f.ends) {
      if (!all && layer != Layer::Static) break;
      juce::Path p;
      if (s.style == LinkStyle::Orthogonal) {
        p = columnTrace(f.hub, e, LinkStyle::Orthogonal, f.hub.x + (e.x - f.hub.x) * 0.5f).path;
      } else {
        p.startNewSubPath(f.hub);
        const float dx = (e.x - f.hub.x) * 0.55f;
        p.cubicTo(f.hub + P(dx, 0.0f), e - P(dx, 0.0f), e);
      }
      const float fa = s.focusNode >= 0 ? s.fade : 1.0f;
      g.setColour(f.colour.withAlpha(0.55f * fa));
      g.strokePath(p, juce::PathStrokeType(1.3f));
      arrowHead(g, e, P(e.x >= f.hub.x ? 1.0f : -1.0f, 0.0f), 1.0f, f.colour.withAlpha(0.8f * fa), false);
    }
  const bool focusOn = s.focusNode >= 0;
  auto alphaOf = [&](const Link& l) { return (!focusOn || l.touchesFocus) ? 1.0f : s.fade; };
  const int selIndex = selectedLink(s);
  const Link* sel = selIndex >= 0 ? &s.links[static_cast<size_t>(selIndex)] : nullptr;
  if (all || layer == Layer::Links) {
    // liaisons fantômes : SHOW AVAILABLE, celles du nœud au focus, la liaison sélectionnée (NN-27) ; hors focus : estompées
    std::vector<juce::Rectangle<float>> taken;
    for (const auto& l : s.links)
      if (l.ghost && linkDrawn(s, l)) paintLink(g, s, l, alphaOf(l), false, taken);
    // liaisons hors focus, puis celles du focus, puis la liaison sélectionnée
    for (int pass = 0; pass < 2; ++pass)
      for (const auto& l : s.links) {
        if (l.ghost || &l == sel) continue;
        const bool front = !focusOn || l.touchesFocus;
        if ((pass == 0) == front) continue;
        paintLink(g, s, l, alphaOf(l), false, taken);
      }
    if (sel != nullptr) paintLink(g, s, *sel, 1.0f, true, taken);
  }
  if (!all && layer != Layer::Nodes) return;
  // nœuds
  for (size_t k = 0; k < s.nodes.size(); ++k) paintNode(g, s.nodes[k], static_cast<int>(k) == s.focusNode, s.workflowNodes);
  // libellés de liaison (NN-14) : liaison sélectionnée (focus) et liaison survolée seulement
  auto chipOf = [&](const Link& l) {
    const auto f = valueFont(11.0f);
    const auto chip = linkChipRect(s, l);
    g.setColour(t::carbon.withAlpha(0.94f));
    g.fillRoundedRectangle(chip, 4.0f);
    g.setColour(l.ghost ? t::textMute : l.colour);
    g.drawRoundedRectangle(chip.reduced(0.5f), 4.0f, 1.0f);
    g.setColour(t::text);
    g.setFont(f);
    g.drawText(l.text, chip, juce::Justification::centred, false);
  };
  // O-3 : profondeur écrite au milieu de chaque liaison présente (pastille à tirer), sous les libellés de focus
  if (s.valueChips)
    for (size_t k = 0; k < s.links.size(); ++k) {
      const auto r = valueChipRect(s, static_cast<int>(k));
      if (r.isEmpty()) continue;
      const auto& l = s.links[k];
      const bool hot = static_cast<int>(k) == s.hotValue;
      const float fa = (!focusOn || l.touchesFocus || hot) ? 1.0f : s.fade;
      g.setColour((s.workflowNodes ? juce::Colour(0xff354854) : t::carbon).withAlpha(0.94f * fa));
      g.fillRoundedRectangle(r, r.getHeight() * 0.5f);
      g.setColour(l.colour.withAlpha((hot ? 1.0f : 0.75f) * fa));
      g.drawRoundedRectangle(r.reduced(0.5f), r.getHeight() * 0.5f, hot ? 1.6f : 1.0f);
      g.setColour(t::text.withAlpha(fa));
      g.setFont(valueFont(s.workflowNodes ? 16.0f : 11.0f, hot));
      g.drawText(l.value, r.withTrimmedLeft(8.0f).withTrimmedRight(16.0f), juce::Justification::centred, false);
      g.setColour(l.colour.withAlpha(fa));
      g.setFont(labelFont(11.0f));
      g.drawText(juce::String::fromUTF8("\xe2\x86\x95"), r.withLeft(r.getRight() - 18.0f), juce::Justification::centred, false);
    }
  if (s.hoverLink >= 0 && s.hoverLink < static_cast<int>(s.links.size()) && s.hoverLink != selIndex && linkDrawn(s, s.links[static_cast<size_t>(s.hoverLink)]))
    chipOf(s.links[static_cast<size_t>(s.hoverLink)]);
  if (sel != nullptr) chipOf(*sel);
}

juce::Rectangle<float> valueChipRect(const Scene& s, int index) {
  if (!s.valueChips || index < 0 || index >= static_cast<int>(s.links.size())) return {};
  return s.links[static_cast<size_t>(index)].valueBox;
}

void placeValueChips(Scene& s) {
  std::vector<juce::Rectangle<float>> placed;
  const auto free = [&](const juce::Rectangle<float>& r) {
    if (!s.area.reduced(2.0f).contains(r)) return false;
    for (const auto& n : s.nodes)
      if (r.intersects(n.box.expanded(2.0f))) return false;
    for (const auto& h : s.headers)
      if (r.intersects(h.box)) return false;
    for (const auto& p : placed)
      if (r.intersects(p.expanded(2.0f))) return false;
    return true;
  };
  for (size_t k = 0; k < s.links.size(); ++k) {
    auto& l = s.links[k];
    l.valueBox = {};
    if (!s.valueChips || l.value.isEmpty() || l.id == 0 || l.ghost || l.bundle > 1 || !linkDrawn(s, l)) continue;
    const float w = draw::textWidth(valueFont(s.workflowNodes ? 16.0f : 11.0f, true), l.value) + 28.0f, h = s.workflowNodes ? 28.0f : 19.0f;
    bool done = false;
    for (float t : {0.5f, 0.42f, 0.58f, 0.34f, 0.66f, 0.26f, 0.74f, 0.18f, 0.82f})
      for (float dy : {0.0f, -16.0f, 16.0f, -30.0f, 30.0f}) {
        if (done) break;
        const auto c = linkPoint(s, static_cast<int>(k), t) + juce::Point<float>(0.0f, dy);
        const auto r = juce::Rectangle<float>(w, h).withCentre(c);
        if (free(r)) {
          l.valueBox = r;
          placed.push_back(r);
          done = true;
        }
      }
  }
}

int hitValueChip(const Scene& s, juce::Point<float> p) {
  for (int k = static_cast<int>(s.links.size()) - 1; k >= 0; --k)
    if (valueChipRect(s, k).expanded(2.0f).contains(p)) return k;
  return -1;
}

juce::Rectangle<float> linkChipRect(const Scene& s, const Link& l) {
  const Trace tr = traceOf(s, l);
  const float len = tr.path.getLength();
  const auto f = valueFont(11.0f);
  const float tw = draw::textWidth(f, l.text) + 16.0f;
  const auto box = [&](P m, float dx, float dy) {
    return juce::Rectangle<float>(m.x - tw * 0.5f + dx, m.y + dy, tw, 20.0f).constrainedWithin(s.area.reduced(4.0f));
  };
  const auto at = [&](float frac, float dy) { return box(tr.path.getPointAlongPath(len * frac), 0.0f, dy); };
  const auto band = [&] {  // bandeau réservé en bas de la vue (matrixScene, plainWords), sous les nœuds
    return juce::Rectangle<float>(s.area.getCentreX() - tw * 0.5f, s.area.getBottom() - 26.0f, tw, 20.0f).constrainedWithin(s.area.reduced(4.0f));
  };
  const auto offNodes = [&](const juce::Rectangle<float>& c) {
    for (const auto& n : s.nodes)
      if (c.intersects(n.box)) return false;
    for (const auto& h : s.headers)
      if (c.intersects(h.box)) return false;
    return true;
  };
  if (s.valueChips) {
    // O-3 (essai dans Reason du 2026-12-04) : le libellé touchait la pastille de profondeur de sa liaison (au milieu du
    // tracé, juste dessous). Il ne touche jamais sa pastille ni un nœud ou un en-tête ; il évite aussi les autres pastilles
    // quand une place le permet (sinon il les couvre, dessiné au-dessus, le temps du choix ou du survol). Au plus près du
    // milieu : au-dessus, au-dessous, puis à côté du tracé ; points du tracé calculés à la demande (coût du dessin, MO3-COST-01)
    static const float kFr[] = {0.5f, 0.42f, 0.58f, 0.34f, 0.66f, 0.26f, 0.74f, 0.18f, 0.82f, 0.1f, 0.9f};
    static const float kDy[] = {-26.0f, -34.0f, 14.0f, -48.0f, 28.0f, -62.0f, 42.0f};
    P pts[std::size(kFr)];
    bool have[std::size(kFr)] = {};
    const auto pt = [&](size_t i) {  // calculé à la première demande : le premier essai suffit d'ordinaire
      if (!have[i]) {
        pts[i] = tr.path.getPointAlongPath(len * kFr[i]);
        have[i] = true;
      }
      return pts[i];
    };
    const auto clear = [&](const juce::Rectangle<float>& c, bool others) {
      if (!offNodes(c)) return false;
      for (const auto& o : s.links) {
        const bool own = &o == &l || (o.slot >= 0 && o.slot == l.slot);
        if ((own || others) && !o.valueBox.isEmpty() && c.intersects(o.valueBox.expanded(kLabelChipGap))) return false;
      }
      return true;
    };
    for (int pass = 0; pass < 2; ++pass)
      for (size_t i = 0; i < std::size(kFr); ++i)
        for (float dy : kDy)
          for (float side : {0.0f, -1.0f, 1.0f})
            if (const auto c = box(pt(i), side * (tw * 0.5f + 14.0f), dy); clear(c, pass == 0)) return c;
    // aucune place nette (vue minuscule) : la place la moins chargée (nœuds et sa pastille d'abord, puis les autres)
    const auto cost = [&](const juce::Rectangle<float>& c) {
      float k = 0.0f;
      const auto over = [&](const juce::Rectangle<float>& r) {
        const auto i = c.getIntersection(r);
        return i.getWidth() * i.getHeight();
      };
      for (const auto& n : s.nodes) k += 4.0f * over(n.box);
      for (const auto& h : s.headers) k += 4.0f * over(h.box);
      for (const auto& o : s.links)
        if (!o.valueBox.isEmpty()) k += ((&o == &l || (o.slot >= 0 && o.slot == l.slot)) ? 4.0f : 1.0f) * over(o.valueBox.expanded(kLabelChipGap));
      return k;
    };
    auto best = band();
    float bestCost = cost(best);
    for (size_t i = 0; i < std::size(kFr) && bestCost > 0.0f; ++i)
      for (float dy : kDy)
        for (float side : {0.0f, -1.0f, 1.0f})
          if (const auto c = box(pt(i), side * (tw * 0.5f + 14.0f), dy); cost(c) < bestCost) {
            best = c;
            bestCost = cost(c);
          }
    return best;
  }
  const auto first = at(0.5f, -26.0f);
  if (!s.chipAvoid) return first;
  // O-2e (MX-NET-01) : premier emplacement le long du tracé, au-dessus puis au-dessous, qui ne touche ni nœud ni en-tête
  for (float frac : {0.5f, 0.4f, 0.6f, 0.3f, 0.7f, 0.2f, 0.8f, 0.1f, 0.9f})
    for (float dy : {-26.0f, 6.0f, -48.0f, 28.0f}) {
      const auto c = at(frac, dy);
      if (offNodes(c)) return c;
    }
  // aucun emplacement libre le long du tracé
  return band();
}

// ============================================================================ lecture (F-03)
LinkLook linkLook(const Link& l) {
  LinkLook k;
  k.width = strokeWidth(l);
  k.alpha = (l.ghost ? 0.75f : (l.amount <= 0.0f && l.bundle == 1 ? 0.30f : 0.92f)) * l.gain;
  k.dotted = l.ghost || l.inactive;
  k.longDash = !k.dotted && l.negative && !l.mixedSign;
  k.hollowArrow = l.negative && !l.mixedSign && !l.ghost;
  k.chevron = l.ghost;
  k.badgeD = l.delayed && l.bundle == 1;
  k.origin = l.polarity >= 0 && l.bundle == 1 ? (l.polarity == 0 ? 1 : 2) : 0;
  k.inv = k.origin != 0 && l.invert;
  return k;
}

NodeLook nodeLook(const Node& n) {
  NodeLook k;
  if ((n.shape == Node::Shape::Source || n.shape == Node::Shape::Family) && n.activity) k.bar = k.halo = *n.activity;
  if (n.shape == Node::Shape::Destination && n.ring) k.ring = *n.ring;
  return k;
}

bool linkDrawn(const Scene& s, const Link& l) {
  if (!l.ghost) return true;
  return s.showAvailable || l.touchesFocus || (s.focusSlot >= 0 && l.slot == s.focusSlot);
}

int selectedLink(const Scene& s) {
  for (size_t k = 0; k < s.links.size(); ++k) {
    const auto& l = s.links[k];
    if (s.focusSlot >= 0 ? l.slot == s.focusSlot : (s.focusLink != 0 && l.id == s.focusLink)) return static_cast<int>(k);
  }
  return -1;
}

float linkOpacity(const Scene& s, int index) {
  if (index < 0 || index >= static_cast<int>(s.links.size())) return 0.0f;
  if (index == selectedLink(s)) return 1.0f;
  return (s.focusNode < 0 || s.links[static_cast<size_t>(index)].touchesFocus) ? 1.0f : s.fade;
}

int labelChips(const Scene& s) {
  const int sel = selectedLink(s);
  int n = sel >= 0 ? 1 : 0;
  if (s.hoverLink >= 0 && s.hoverLink < static_cast<int>(s.links.size()) && s.hoverLink != sel && linkDrawn(s, s.links[static_cast<size_t>(s.hoverLink)])) ++n;
  return n;
}

int hitNode(const Scene& s, juce::Point<float> p) {
  int hit = -1;
  for (size_t k = 0; k < s.nodes.size(); ++k) {
    const auto& n = s.nodes[k];
    // O-3 (essai dans Reason du 2026-12-04) : le point d'une rangée de WT est posé sur le bord droit du cadre et en dépasse
    // de moitié ; lâcher (ou partir) sur ce point compte pour la rangée, sinon un tirage lâché sur le point visible était perdu
    const bool dot = n.shape == Node::Shape::Port && n.label.isNotEmpty() && p.getDistanceFrom(n.in) <= kPortDotHit;
    const bool in = n.shape == Node::Shape::Operator ? p.getDistanceFrom(n.box.getCentre()) <= n.box.getWidth() * 0.5f + 3.0f : (n.box.contains(p) || dot);
    if (in) hit = static_cast<int>(k);
  }
  return hit;
}

int hitLink(const Scene& s, juce::Point<float> p, float tolerance) {
  int best = -1;
  float bestD = tolerance;
  for (size_t k = 0; k < s.links.size(); ++k) {
    const auto& l = s.links[k];
    if (!linkDrawn(s, l) || l.from < 0 || l.to < 0) continue;
    const Trace tr = traceOf(s, l);
    juce::Point<float> np;
    tr.path.getNearestPoint(p, np);
    const float d = p.getDistanceFrom(np);
    if (d <= bestD) {
      bestD = d;
      best = static_cast<int>(k);
    }
  }
  return best;
}

juce::Point<float> linkPoint(const Scene& s, int index, float t) {
  if (index < 0 || index >= static_cast<int>(s.links.size())) return {};
  const Trace tr = traceOf(s, s.links[static_cast<size_t>(index)]);
  return tr.path.getPointAlongPath(tr.path.getLength() * juce::jlimit(0.0f, 1.0f, t));
}

std::vector<int> nodeLinkOrder(const Scene& s, int node) {
  std::vector<int> out;
  if (node < 0 || node >= static_cast<int>(s.nodes.size())) return out;
  const auto& focus = s.nodes[static_cast<size_t>(node)];
  for (size_t k = 0; k < s.links.size(); ++k) {
    const auto& l = s.links[k];
    // MATRIX domain cards own the destination rows below them. Their routes
    // remain individual, so keyboard traversal must include those children.
    const bool child = focus.shape == Node::Shape::Domain && l.to >= 0 && l.to < static_cast<int>(s.nodes.size()) &&
                       s.nodes[static_cast<size_t>(l.to)].shape == Node::Shape::Destination &&
                       s.nodes[static_cast<size_t>(l.to)].group == focus.group;
    if ((l.from == node || l.to == node || child) && linkDrawn(s, l)) out.push_back(static_cast<int>(k));
  }
  std::stable_sort(out.begin(), out.end(), [&](int a, int b) { return s.links[static_cast<size_t>(a)].slot < s.links[static_cast<size_t>(b)].slot; });
  return out;
}

}  // namespace sbd::r2::net
