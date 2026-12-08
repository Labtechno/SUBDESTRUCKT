#include "ui/day/DayStyle.h"
// SUBDESTRUCKT — R2-R (étape 6, INC-21) : page BANK LAB (voir BankLab.h ; cahier des charges et maquettes :
// docs/ARCH-UI-04-R2/R-BANK-LAB/).
#include "ui/BankLab.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>
#include <map>

#include "FocusVisible.h"
#include "core/WtAssets.h"
#include "core/WtLibrary.h"
#include "ui/Components.h"
#include "ui/EngineText.h"
#include "ui/r2/Labels.h"

namespace sbd::ui {

namespace {

using bank::Cell;
using bank::Selection;

constexpr int kLabelW = 76;     // noms des tables
constexpr int kHeadH = 24;      // numéros des colonnes
constexpr int kBarW = 10;       // barres de défilement de la grille
constexpr int kGridH = 250;     // hauteur fixe de la grille (rien ne bouge quand la banque change de taille)
constexpr int kRowH = 28;       // rangée de commandes
constexpr int kGap = 6;
constexpr int kPlateHead = 30;  // en-tête d'une plaque (titre et commandes)
constexpr int kMinDrawH = 200;  // zone de dessin, au moins
constexpr std::size_t kKeepBytes = 64u << 20;  // R-4 : banques créées et laissées, gardées tant qu'elles tiennent ici

juce::String u8(const char* s) { return juce::String::fromUTF8(s); }

// R2-R (décision du 2026-12-05 à 8 h 54) : la phrase anglaise de la bulle validée sert d'infobulle tant que les bulles
// d'aide sont éteintes dans le plugin
juce::String tipOf(const char* ref) {
  const auto* t = help::find(ref);
  return t != nullptr ? juce::String::fromUTF8(t->phraseEn) : juce::String();
}

void styleLabel(juce::Label& l, float h, bool bold, juce::Colour c) {
  l.setFont(uiFont(h, bold));
  l.setColour(juce::Label::textColourId, c);
  l.setJustificationType(juce::Justification::centredLeft);
  l.setBorderSize({0, 0, 0, 0});
  l.setInterceptsMouseClicks(false, false);
}

// empreinte d'une forme (FNV-1a sur des mots de 64 bits) : clé du cache des vignettes
std::uint64_t shapeHash(const float* p) {
  std::uint64_t h = 1469598103934665603ull;
  const auto* w = reinterpret_cast<const unsigned char*>(p);
  for (std::size_t i = 0; i < static_cast<std::size_t>(bank::kLen) * sizeof(float); i += 8) {
    std::uint64_t v;
    std::memcpy(&v, w + i, 8);
    h = (h ^ v) * 1099511628211ull;
  }
  return h;
}

// rangée de commandes qui passe à la ligne quand la largeur manque ; renvoie la hauteur occupée
struct Item {
  juce::Component* c;
  int w;
};
int flow(juce::Rectangle<int> r, const std::vector<Item>& items, bool apply) {
  int x = r.getX(), y = r.getY(), rows = 1;
  for (const auto& it : items) {
    if (x > r.getX() && x + it.w > r.getRight()) {
      x = r.getX();
      y += kRowH;
      ++rows;
    }
    if (apply && it.c != nullptr) it.c->setBounds(x, y + 2, std::min(it.w, r.getWidth()), kRowH - 4);
    x += it.w + kGap;
  }
  return rows * kRowH;
}

// position lue à la valeur de base d'un axe, mêmes règles que le moteur (Engine::spectralUpdate) : forme dominante
int playAxis(double v, int n, int bound, bool stepped) {
  if (n <= 1) return 0;
  double p;
  int i0, i1;
  if (bound == 1) {
    p = (v - std::floor(v)) * n;
    i0 = std::min(static_cast<int>(p), n - 1);
    i1 = (i0 + 1) % n;
  } else {
    if (bound == 2) {
      const double u = std::fmod(std::fabs(v), 2.0);
      v = u <= 1.0 ? u : 2.0 - u;
    }
    p = std::clamp(v, 0.0, 1.0) * (n - 1);
    i0 = std::min(static_cast<int>(p), n - 1);
    i1 = std::min(i0 + 1, n - 1);
  }
  double f = p - i0;
  if (stepped) f = f >= 0.5 ? 1.0 : 0.0;
  return f > 0.5 ? i1 : i0;
}

juce::String sizeText(int nx, int ny) { return juce::String(nx) + u8(" \xc3\x97 ") + juce::String(ny); }

juce::String bankEntry(const WtBank& b) { return juce::String::fromUTF8(b.name().c_str()) + u8("   \xc2\xb7   ") + sizeText(b.nx(), b.ny()); }

// nom de la banque issue d'APPLY : une seule étoile (« nom * », jamais « nom * * »)
std::string appliedName(std::string base) {
  while (base.size() >= 2 && base.compare(base.size() - 2, 2, " *") == 0) base.resize(base.size() - 2);
  if (base.empty()) base = "User";
  return (base.substr(0, 62) + " *");
}

}  // namespace

// ================================================================ ShapeGrid
ShapeGrid::ShapeGrid(const bank::Draft& draft, Callbacks cb) : draft_(draft), cb_(std::move(cb)) {
  setOpaque(true);
  setWantsKeyboardFocus(true);
  setTitle("Bank shapes");
  for (auto* b : {&hbar_, &vbar_}) {
    b->addListener(this);
    b->setAutoHide(false);
    addChildComponent(*b);
  }
  describe();
}

ShapeGrid::~ShapeGrid() {
  hbar_.removeListener(this);
  vbar_.removeListener(this);
}

juce::Rectangle<int> ShapeGrid::gridArea() const {
  return {kLabelW, kHeadH, getWidth() - kLabelW - (vbar_.isVisible() ? kBarW : 0), getHeight() - kHeadH - (hbar_.isVisible() ? kBarW : 0)};
}

void ShapeGrid::layoutGrid() {
  const int nx = draft_.nx(), ny = draft_.ny();
  const int fullW = std::max(1, getWidth() - kLabelW), fullH = std::max(1, getHeight() - kHeadH);
  vw_ = std::clamp(fullW / std::max(1, nx) - 6, 64, 104);
  vh_ = std::max(34, juce::roundToInt(vw_ * 0.66));
  gx_ = 6;
  gy_ = 8;
  contentW_ = nx * (vw_ + gx_);
  contentH_ = ny * (vh_ + gy_);
  bool needV = contentH_ > fullH, needH = contentW_ > fullW - (needV ? kBarW : 0);
  needV = contentH_ > fullH - (needH ? kBarW : 0);
  hbar_.setVisible(needH);
  vbar_.setVisible(needV);
  const auto a = gridArea();
  offX_ = std::clamp(offX_, 0, std::max(0, contentW_ - a.getWidth()));
  offY_ = std::clamp(offY_, 0, std::max(0, contentH_ - a.getHeight()));
  if (needH) {
    hbar_.setBounds(kLabelW, getHeight() - kBarW, a.getWidth(), kBarW);
    hbar_.setRangeLimits(0.0, contentW_, juce::dontSendNotification);
    hbar_.setCurrentRange(offX_, a.getWidth(), juce::dontSendNotification);
  } else offX_ = 0;
  if (needV) {
    vbar_.setBounds(getWidth() - kBarW, kHeadH, kBarW, a.getHeight());
    vbar_.setRangeLimits(0.0, contentH_, juce::dontSendNotification);
    vbar_.setCurrentRange(offY_, a.getHeight(), juce::dontSendNotification);
  } else offY_ = 0;
}

void ShapeGrid::resized() { layoutGrid(); }

void ShapeGrid::scrollBarMoved(juce::ScrollBar* b, double start) {
  if (b == &hbar_) offX_ = juce::roundToInt(start);
  if (b == &vbar_) offY_ = juce::roundToInt(start);
  repaint();
}

juce::Rectangle<int> ShapeGrid::cellBounds(Cell c) const {
  return {kLabelW + c.c * (vw_ + gx_) - offX_, kHeadH + c.t * (vh_ + gy_) - offY_, vw_, vh_};
}

juce::Rectangle<int> ShapeGrid::columnHeaderBounds(int c) const { return {kLabelW + c * (vw_ + gx_) - offX_, 0, vw_, kHeadH - 2}; }

juce::Rectangle<int> ShapeGrid::tableLabelBounds(int t) const { return {0, kHeadH + t * (vh_ + gy_) - offY_, kLabelW - 4, vh_}; }

void ShapeGrid::scrollTo(Cell c) {
  const auto a = gridArea();
  const auto r = cellBounds(c).translated(offX_ - kLabelW, offY_ - kHeadH);  // position dans le contenu
  if (r.getX() < offX_) offX_ = r.getX();
  if (r.getRight() > offX_ + a.getWidth()) offX_ = r.getRight() - a.getWidth() + gx_;
  if (r.getY() < offY_) offY_ = r.getY();
  if (r.getBottom() > offY_ + a.getHeight()) offY_ = r.getBottom() - a.getHeight() + gy_;
  layoutGrid();
  repaint();
}

ShapeGrid::HitInfo ShapeGrid::hitAt(juce::Point<int> p) const {
  HitInfo h;
  const auto a = gridArea();
  if (p.y < kHeadH && p.x >= kLabelW && p.x < a.getRight()) {
    const int c = (p.x - kLabelW + offX_) / (vw_ + gx_);
    if (c >= 0 && c < draft_.nx()) h.kind = Hit::Column, h.cell = {0, c};
    return h;
  }
  if (p.x < kLabelW && p.y >= kHeadH && p.y < a.getBottom()) {
    const int t = (p.y - kHeadH + offY_) / (vh_ + gy_);
    if (t >= 0 && t < draft_.ny()) h.kind = Hit::Table, h.cell = {t, 0};
    return h;
  }
  if (a.contains(p)) {
    const int c = (p.x - kLabelW + offX_) / (vw_ + gx_), t = (p.y - kHeadH + offY_) / (vh_ + gy_);
    if (c >= 0 && c < draft_.nx() && t >= 0 && t < draft_.ny()) h.kind = Hit::Cell, h.cell = {t, c};
  }
  return h;
}

bool ShapeGrid::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  const auto h = hitAt(local);
  if (h.kind == Hit::Cell) {
    out.ref = "ui.eng.bank.shape";
    out.gest = help::Gest::BankGrid;
    return true;
  }
  if (h.kind == Hit::Column || h.kind == Hit::Table) {
    out.ref = h.kind == Hit::Column ? "ui.eng.bank.column" : "ui.eng.bank.table";
    out.caption = h.kind == Hit::Column ? juce::String(h.cell.c + 1) : "TABLE " + juce::String(h.cell.t + 1);
    out.gest = help::Gest::BankHeader;
    return true;
  }
  return false;
}

juce::String ShapeGrid::getTooltip() {
  const auto h = hitAt(getMouseXYRelative());
  if (h.kind == Hit::Cell) return tipOf("ui.eng.bank.shape");
  if (h.kind == Hit::Column) return tipOf("ui.eng.bank.column");
  if (h.kind == Hit::Table) return tipOf("ui.eng.bank.table");
  return {};
}

void ShapeGrid::select(const Selection& s, Cell current) {
  sel_ = s.clampedTo(draft_.nx(), draft_.ny());
  cur_ = {std::clamp(current.t, 0, draft_.ny() - 1), std::clamp(current.c, 0, draft_.nx() - 1)};
  anchor_ = cur_;
  scrollTo(cur_);
  describe();
  repaint();
  if (cb_.selectionChanged) cb_.selectionChanged();
}

void ShapeGrid::selectCell(Cell c) { select(Selection::shape(c), c); }

void ShapeGrid::setPreview(Preview p) {
  if (preview_ == p) return;
  preview_ = p;
  repaint();
}

void ShapeGrid::setPlaying(std::optional<Cell> c) {
  if (playing_ == c) return;
  playing_ = c;
  repaint();
}

void ShapeGrid::draftChanged() {
  sel_ = sel_.clampedTo(draft_.nx(), draft_.ny());
  cur_ = {std::clamp(cur_.t, 0, draft_.ny() - 1), std::clamp(cur_.c, 0, draft_.nx() - 1)};
  anchor_ = {std::clamp(anchor_.t, 0, draft_.ny() - 1), std::clamp(anchor_.c, 0, draft_.nx() - 1)};
  if (playing_ && !draft_.valid(*playing_)) playing_.reset();
  layoutGrid();
  describe();
  repaint();
}

void ShapeGrid::describe() {
  setDescription("Table " + juce::String(cur_.t + 1) + ", shape " + juce::String(cur_.c + 1) + " of " + sizeText(draft_.nx(), draft_.ny()) +
                 ". Arrows: choose. Shift: extend. Enter: draw. Delete: DELETE.");
}

const juce::Image& ShapeGrid::thumb(Cell c, float scale) {
  if (hashVersion_ != draft_.version()) {
    hashes_.resize(static_cast<std::size_t>(draft_.waves()));
    for (int t = 0; t < draft_.ny(); ++t)
      for (int x = 0; x < draft_.nx(); ++x) hashes_[static_cast<std::size_t>(t * draft_.nx() + x)] = shapeHash(draft_.shape({t, x}));
    hashVersion_ = draft_.version();
  }
  if (cacheSize_ != juce::Point<int>(vw_, vh_) || cacheScale_ != scale || cache_.size() > 1500) {
    cache_.clear();
    cacheSize_ = {vw_, vh_};
    cacheScale_ = scale;
  }
  const auto key = hashes_[static_cast<std::size_t>(c.t * draft_.nx() + c.c)];
  auto it = cache_.find(key);
  if (it != cache_.end()) return it->second;
  juce::Image img(juce::Image::ARGB, std::max(1, juce::roundToInt(vw_ * scale)), std::max(1, juce::roundToInt(vh_ * scale)), true);
  {
    juce::Graphics g(img);
    g.addTransform(juce::AffineTransform::scale(scale));
    const auto r = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(vw_), static_cast<float>(vh_));
    g.setColour(tok::glass);
    g.fillRoundedRectangle(r, tok::radiusSmall);
    g.setColour(tok::glassEdge);
    g.drawRoundedRectangle(r.reduced(0.5f), tok::radiusSmall, 1.0f);
    const float cy = r.getCentreY(), amp = 0.42f * (r.getHeight() - 6.0f) * 2.0f * 0.5f;
    g.setColour(tok::titanium);
    g.drawHorizontalLine(static_cast<int>(cy), 3.0f, r.getRight() - 3.0f);
    const float* s = draft_.shape(c);
    float peak = 1e-9f;
    for (int i = 0; i < bank::kLen; ++i) peak = std::max(peak, std::fabs(s[i]));
    const int w = vw_ - 6;
    juce::Path p;
    for (int px = 0; px < w; ++px) {  // aperçu : plus petit et plus grand échantillon de chaque colonne de pixels
      const int a = px * bank::kLen / w, b = std::max(a + 1, (px + 1) * bank::kLen / w);
      float lo = s[a], hi = s[a];
      for (int i = a; i < b; ++i) lo = std::min(lo, s[i]), hi = std::max(hi, s[i]);
      const float x = 3.0f + static_cast<float>(px) + 0.5f;
      const float y0 = cy - amp * hi / peak, y1 = cy - amp * lo / peak;
      if (px == 0) p.startNewSubPath(x, y0);
      p.lineTo(x, y0);
      if (y1 - y0 > 1.0f) p.lineTo(x, y1);
    }
    g.setColour(tok::wt);
    g.strokePath(p, juce::PathStrokeType(1.2f));
  }
  ++rendered_;
  return cache_.emplace(key, img).first->second;
}

void ShapeGrid::paint(juce::Graphics& g) {
  const auto a = gridArea();
  const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
  g.fillAll(day::active(*this) ? day::smoke : tok::panel);  // opaque (couleur de la plaque SHAPES) : rien n'est peint dessous
  const int nx = draft_.nx(), ny = draft_.ny();
  const bool colsSel = sel_.kind == Selection::Kind::Columns, tabsSel = sel_.kind == Selection::Kind::Tables;
  // numéros des colonnes et noms des tables (fixes au défilement)
  {
    juce::Graphics::ScopedSaveState s(g);
    g.reduceClipRegion(kLabelW, 0, a.getWidth(), kHeadH);
    g.setFont(uiFont(12.0f, true));
    for (int c = 0; c < nx; ++c) {
      const auto r = columnHeaderBounds(c);
      if (r.getRight() < kLabelW || r.getX() > a.getRight()) continue;
      const bool on = colsSel && c >= sel_.c0 && c <= sel_.c1;
      if (on) {
        g.setColour(tok::wt.withAlpha(0.18f));
        g.fillRoundedRectangle(r.toFloat(), 2.0f);
        g.setColour(tok::wt);
        g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 2.0f, 1.0f);
      }
      g.setColour(on || (c >= sel_.c0 && c <= sel_.c1 && !tabsSel) ? tok::wt : tok::textDim);
      g.drawText(juce::String(c + 1), r, juce::Justification::centred);
    }
  }
  {
    juce::Graphics::ScopedSaveState s(g);
    g.reduceClipRegion(0, kHeadH, kLabelW, a.getHeight());
    g.setFont(uiFont(12.0f, true));
    for (int t = 0; t < ny; ++t) {
      const auto r = tableLabelBounds(t);
      if (r.getBottom() < kHeadH || r.getY() > a.getBottom()) continue;
      const bool on = tabsSel && t >= sel_.t0 && t <= sel_.t1;
      if (on) {
        g.setColour(tok::wt.withAlpha(0.18f));
        g.fillRoundedRectangle(r.toFloat(), 2.0f);
        g.setColour(tok::wt);
        g.drawRoundedRectangle(r.toFloat().reduced(0.5f), 2.0f, 1.0f);
      }
      g.setColour(on ? tok::wt : tok::textDim);
      g.drawText("TABLE " + juce::String(t + 1), r.withTrimmedLeft(4), juce::Justification::centredLeft);
    }
  }
  // vignettes
  const auto previewHit = [&](Cell x) {
    if (preview_ == Preview::None) return false;
    if (sel_.kind == Selection::Kind::Tables) return x.t >= sel_.t0 && x.t <= sel_.t1;
    return x.c >= sel_.c0 && x.c <= sel_.c1;
  };
  {
    juce::Graphics::ScopedSaveState s(g);
    g.reduceClipRegion(a);
    const int c0 = std::max(0, offX_ / (vw_ + gx_)), c1 = std::min(nx - 1, (offX_ + a.getWidth()) / (vw_ + gx_));
    const int t0 = std::max(0, offY_ / (vh_ + gy_)), t1 = std::min(ny - 1, (offY_ + a.getHeight()) / (vh_ + gy_));
    for (int t = t0; t <= t1; ++t)
      for (int c = c0; c <= c1; ++c) {
        const Cell x{t, c};
        const auto r = cellBounds(x);
        if (scale == 1.0f) g.drawImageAt(thumb(x, scale), r.getX(), r.getY());
        else g.drawImage(thumb(x, scale), r.toFloat());
        const auto rf = r.toFloat();
        if (sel_.contains(x)) {
          g.setColour(tok::wt.withAlpha(0.14f));
          g.fillRoundedRectangle(rf, tok::radiusSmall);
          g.setColour(tok::wt);
          g.drawRoundedRectangle(rf.expanded(0.5f), tok::radiusSmall + 1.0f, 1.6f);
        }
        if (playing_ && *playing_ == x) {
          g.setColour(tok::mod);
          g.drawRoundedRectangle(rf.expanded(1.0f), tok::radiusSmall + 1.0f, 1.4f);
          juce::Path tri;
          tri.addTriangle(rf.getX() + 4.0f, rf.getY() + 4.0f, rf.getX() + 12.0f, rf.getY() + 8.5f, rf.getX() + 4.0f, rf.getY() + 13.0f);
          g.fillPath(tri);
        }
        if (x == cur_) {
          g.setColour(tok::focus);
          g.drawRoundedRectangle(rf.expanded(1.5f), tok::radiusSmall + 1.5f, 2.0f);
        }
        if (draft_.changed(x)) {
          g.setColour(tok::warn);
          g.fillEllipse(rf.getRight() - 10.0f, rf.getY() + 4.0f, 6.0f, 6.0f);
        }
        if (previewHit(x)) {
          g.setColour(preview_ == Preview::Delete ? tok::alert : tok::warn);
          g.drawRoundedRectangle(rf.expanded(2.5f), tok::radiusSmall + 2.0f, 2.0f);
        }
      }
    // glisser : repère de dépôt et vignette fantôme
    if (dragging_) {
      const auto h = hitAt(dragPos_);
      g.setColour(alt_ ? tok::warn : tok::wt);
      if (press_.kind == Hit::Cell && h.kind == Hit::Cell && h.cell != press_.cell) {
        const auto r = cellBounds(h.cell).toFloat();
        if (!alt_ && h.cell.t == press_.cell.t) {  // déplacer dans la table : barre d'insertion
          const float x = h.cell.c > press_.cell.c ? r.getRight() + gx_ * 0.5f : r.getX() - gx_ * 0.5f;
          g.fillRect(x - 1.5f, r.getY() - 2.0f, 3.0f, r.getHeight() + 4.0f);
        } else g.drawRoundedRectangle(r.expanded(2.0f), tok::radiusSmall + 2.0f, 2.4f);  // échanger, copier sur
      }
      if (press_.kind == Hit::Column) {
        const int c = std::clamp((dragPos_.x - kLabelW + offX_) / (vw_ + gx_), 0, nx - 1);
        const auto r = columnHeaderBounds(c);
        g.fillRect(static_cast<float>(c > press_.cell.c ? r.getRight() + gx_ / 2 : r.getX() - gx_ / 2) - 1.5f, static_cast<float>(kHeadH), 3.0f,
                   static_cast<float>(a.getHeight()));
      }
      if (press_.kind == Hit::Table) {
        const int t = std::clamp((dragPos_.y - kHeadH + offY_) / (vh_ + gy_), 0, ny - 1);
        const auto r = tableLabelBounds(t);
        g.fillRect(static_cast<float>(kLabelW), static_cast<float>(t > press_.cell.t ? r.getBottom() + gy_ / 2 : r.getY() - gy_ / 2) - 1.5f,
                   static_cast<float>(a.getWidth()), 3.0f);
      }
    }
  }
  if (dragging_ && press_.kind == Hit::Cell) {
    g.setOpacity(0.6f);
    g.drawImage(thumb(press_.cell, scale), juce::Rectangle<int>(dragPos_.x - vw_ / 2, dragPos_.y - vh_ / 2, vw_, vh_).toFloat());
    g.setOpacity(1.0f);
  }
  if (focusShown(*this)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), tok::radius, 2.0f);
  }
}

void ShapeGrid::mouseDown(const juce::MouseEvent& e) {
  grabKeyboardFocus();
  press_ = hitAt(e.getPosition());
  pressPos_ = dragPos_ = e.getPosition();
  dragging_ = false;
  alt_ = e.mods.isAltDown();
  const bool shift = e.mods.isShiftDown();
  const int nx = draft_.nx(), ny = draft_.ny();
  if (press_.kind == Hit::Cell) {
    const Cell x = press_.cell;
    if (e.mods.isPopupMenu()) {
      if (!sel_.contains(x)) select(Selection::shape(x), x);
      else if (cur_ != x) {
        cur_ = x;
        repaint();
        if (cb_.selectionChanged) cb_.selectionChanged();
      }
      juce::PopupMenu m;
      m.addItem(1, "COPY");
      m.addItem(2, "PASTE");
      m.addItem(3, "INSERT");
      m.addItem(4, "DELETE");
      juce::Component::SafePointer<ShapeGrid> safe(this);
      m.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withTargetScreenArea(localAreaToGlobal(cellBounds(x))), [safe](int r) {
        if (safe != nullptr && r > 0 && safe->cb_.command) safe->cb_.command(r - 1);
      });
      press_ = {};
      return;
    }
    if (shift) {
      sel_ = Selection::block(anchor_, x);
      cur_ = x;
    } else {
      sel_ = Selection::shape(x);
      cur_ = anchor_ = x;
    }
  } else if (press_.kind == Hit::Column) {
    const int c = press_.cell.c;
    sel_ = Selection::columns(shift ? anchor_.c : c, c, ny);
    if (!shift) anchor_.c = c;
    cur_ = {std::clamp(cur_.t, 0, ny - 1), c};
  } else if (press_.kind == Hit::Table) {
    const int t = press_.cell.t;
    sel_ = Selection::tables(shift ? anchor_.t : t, t, nx);
    if (!shift) anchor_.t = t;
    cur_ = {t, std::clamp(cur_.c, 0, nx - 1)};
  } else return;
  describe();
  repaint();
  if (cb_.selectionChanged) cb_.selectionChanged();
}

void ShapeGrid::mouseDrag(const juce::MouseEvent& e) {
  if (press_.kind == Hit::None) return;
  dragPos_ = e.getPosition();
  alt_ = e.mods.isAltDown();
  if (!dragging_ && dragPos_.getDistanceFrom(pressPos_) > 4) dragging_ = true;
  if (dragging_) {  // défilement au bord pendant le glisser
    const auto a = gridArea();
    int dx = 0, dy = 0;
    if (dragPos_.x > a.getRight() - 12) dx = 12;
    if (dragPos_.x < a.getX() + 12 && press_.kind != Hit::Table) dx = -12;
    if (dragPos_.y > a.getBottom() - 12) dy = 12;
    if (dragPos_.y < a.getY() + 12 && press_.kind != Hit::Column) dy = -12;
    if (dx != 0 || dy != 0) {
      offX_ += dx;
      offY_ += dy;
      layoutGrid();
    }
    repaint();
  }
}

void ShapeGrid::mouseUp(const juce::MouseEvent& e) {
  const bool was = dragging_;
  dragging_ = false;
  const auto from = press_;
  press_ = {};
  if (!was) return;
  repaint();
  const auto p = e.getPosition();
  if (from.kind == Hit::Cell) {
    const auto h = hitAt(p);
    if (h.kind == Hit::Cell && h.cell != from.cell && cb_.dropShape) cb_.dropShape(from.cell, h.cell, e.mods.isAltDown());
  } else if (from.kind == Hit::Column) {
    const int c = std::clamp((p.x - kLabelW + offX_) / (vw_ + gx_), 0, draft_.nx() - 1);
    if (c != from.cell.c && cb_.dropColumn) cb_.dropColumn(from.cell.c, c);
  } else if (from.kind == Hit::Table) {
    const int t = std::clamp((p.y - kHeadH + offY_) / (vh_ + gy_), 0, draft_.ny() - 1);
    if (t != from.cell.t && cb_.dropTable) cb_.dropTable(from.cell.t, t);
  }
}

void ShapeGrid::mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& w) {
  const float dy = w.deltaY, dx = w.deltaX;
  const bool side = e.mods.isShiftDown() || std::fabs(dx) > std::fabs(dy);
  const int step = juce::roundToInt((side ? (std::fabs(dx) > 0.0f ? dx : dy) : dy) * 240.0f);
  const int ox = offX_, oy = offY_;
  if (side) offX_ -= step;
  else offY_ -= step;
  layoutGrid();
  // essai dans Reason du 2026-12-05 : rien à faire défiler dans la grille (tout tient, ou bord atteint) -> la molette va à la
  // page, qui défile en petite fenêtre (décision ENG-VS de 9 h 10) ; avant, la grille gardait la molette pour rien
  if (offX_ == ox && offY_ == oy) {
    juce::Component::mouseWheelMove(e, w);
    return;
  }
  repaint();
}

bool ShapeGrid::keyPressed(const juce::KeyPress& k) {
  const int code = k.getKeyCode();
  const auto mods = k.getModifiers();
  if (mods.isCommandDown() && (code == 'c' || code == 'C')) {
    if (cb_.command) cb_.command(0);
    return true;
  }
  if (mods.isCommandDown() && (code == 'v' || code == 'V')) {
    if (cb_.command) cb_.command(1);
    return true;
  }
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) {
    if (cb_.command) cb_.command(3);
    return true;
  }
  if (code == juce::KeyPress::returnKey) {
    if (cb_.enter) cb_.enter();
    return true;
  }
  Cell n = cur_;
  if (code == juce::KeyPress::leftKey) n.c -= 1;
  else if (code == juce::KeyPress::rightKey) n.c += 1;
  else if (code == juce::KeyPress::upKey) n.t -= 1;
  else if (code == juce::KeyPress::downKey) n.t += 1;
  else if (code == juce::KeyPress::homeKey) n.c = 0;
  else if (code == juce::KeyPress::endKey) n.c = draft_.nx() - 1;
  else return false;
  n = {std::clamp(n.t, 0, draft_.ny() - 1), std::clamp(n.c, 0, draft_.nx() - 1)};
  if (mods.isShiftDown()) {
    sel_ = Selection::block(anchor_, n);
    cur_ = n;
  } else {
    sel_ = Selection::shape(n);
    cur_ = anchor_ = n;
  }
  scrollTo(cur_);
  describe();
  repaint();
  if (cb_.selectionChanged) cb_.selectionChanged();
  return true;
}

// ================================================================ WaveEditor (DRAW)
WaveEditor::WaveEditor(std::function<void(const std::vector<float>&)> commit) : commit_(std::move(commit)) {
  setOpaque(true);
  setWantsKeyboardFocus(true);
  setTitle("Wave shape drawing");
  describe();
}

void WaveEditor::setShape(const float* draft, const float* origin) {
  if (dragging_) return;  // jamais pendant un geste
  if (draft != nullptr) wave_.assign(draft, draft + bank::kLen);
  else std::fill(wave_.begin(), wave_.end(), 0.0f);
  std::vector<float> o = origin != nullptr ? std::vector<float>(origin, origin + bank::kLen) : std::vector<float>();
  double peak = 1.0;
  for (float v : o) peak = std::max(peak, static_cast<double>(std::fabs(v)));
  for (float v : wave_) peak = std::max(peak, static_cast<double>(std::fabs(v)));
  if (o != origin_ || peak != range_) {
    origin_ = std::move(o);
    range_ = peak;
    backDirty_ = true;
  }
  describe();
  repaint();
}

void WaveEditor::setGrid(int gx, int gy) {
  gx_ = std::max(0, gx);
  gy_ = std::max(0, gy);
  backDirty_ = true;
  repaint();
}

void WaveEditor::setHint(juce::String hint) {
  hint_ = std::move(hint);
  backDirty_ = true;
  repaint();
}

int WaveEditor::sampleAt(float x) const {
  const auto a = area();
  return std::clamp(static_cast<int>((x - a.getX()) / std::max(1.0f, a.getWidth()) * bank::kLen), 0, bank::kLen - 1);
}

double WaveEditor::valueAt(float y) const {
  const auto a = area();
  return std::clamp(static_cast<double>((a.getCentreY() - y) / (0.45f * std::max(1.0f, a.getHeight()))) * range_, -range_, range_);
}

float WaveEditor::xOf(double sample) const {
  const auto a = area();
  return a.getX() + a.getWidth() * static_cast<float>(sample / bank::kLen);
}

float WaveEditor::yOf(double v) const {
  const auto a = area();
  return a.getCentreY() - 0.45f * a.getHeight() * static_cast<float>(v / range_);
}

double WaveEditor::snapV(double v) const {
  if (!snap_ || gy_ <= 0) return v;
  const double step = 2.0 * range_ / gy_;
  return std::clamp(std::round(v / step) * step, -range_, range_);
}

void WaveEditor::writeSpan(int i0, double v0, int i1, double v1) {
  if (i0 > i1) std::swap(i0, i1), std::swap(v0, v1);
  for (int i = i0; i <= i1; ++i) {
    const double f = i1 == i0 ? 1.0 : static_cast<double>(i - i0) / (i1 - i0);
    wave_[static_cast<std::size_t>(i)] = static_cast<float>(std::clamp(v0 + (v1 - v0) * f, -range_, range_));
  }
  changedInGesture_ = true;
}

void WaveEditor::paint(juce::Graphics& g) {
  const auto a = area();
  auto trace = [&](juce::Graphics& gg, const std::vector<float>& s, juce::Colour c, float width) {
    if (s.size() != static_cast<std::size_t>(bank::kLen)) return;
    juce::Path p;
    const int w = std::max(2, static_cast<int>(a.getWidth()));
    for (int px = 0; px <= w; ++px) {
      const int i = std::min(bank::kLen - 1, px * bank::kLen / w);
      const float x = a.getX() + static_cast<float>(px), y = yOf(s[static_cast<std::size_t>(i)]);
      px == 0 ? p.startNewSubPath(x, y) : p.lineTo(x, y);
    }
    gg.setColour(c);
    gg.strokePath(p, juce::PathStrokeType(width));
  };
  const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
  const int iw = juce::roundToInt(static_cast<float>(getWidth()) * scale), ih = juce::roundToInt(static_cast<float>(getHeight()) * scale);
  if (backDirty_ || !backLayer_.isValid() || backLayer_.getWidth() != iw || backLayer_.getHeight() != ih) {
    backLayer_ = juce::Image(juce::Image::RGB, std::max(1, iw), std::max(1, ih), true);
    juce::Graphics bg(backLayer_);
    bg.addTransform(juce::AffineTransform::scale(scale));
    paintBack(bg);
    trace(bg, origin_, tok::textMute, 1.0f);
    backDirty_ = false;
  }
  g.drawImageTransformed(backLayer_, juce::AffineTransform::scale(1.0f / scale));
  trace(g, wave_, tok::wt, 2.0f);
  paintFront(g);
}

void WaveEditor::paintBack(juce::Graphics& g) const {
  const auto a = area();
  g.fillAll(day::active(*this) ? day::smoke : tok::panel);  // opaque (couleur de la plaque DRAW)
  g.setColour(day::active(*this) ? day::smoke : tok::glass);
  g.fillRoundedRectangle(a, tok::radius);
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(a.reduced(0.5f), tok::radius, 1.0f);
  // grille (GRID) : cases en largeur, niveaux en hauteur ; ligne du zéro
  const juce::Colour gridC = tok::titanium.brighter(0.15f);
  if (gx_ > 0) {
    g.setColour(gridC);
    for (int k = 1; k < gx_; ++k) {
      const float x = a.getX() + a.getWidth() * static_cast<float>(k) / static_cast<float>(gx_);
      const float dash[] = {3.0f, 4.0f};
      g.drawDashedLine(juce::Line<float>(x, a.getY() + 3.0f, x, a.getBottom() - 3.0f), dash, 2, 1.0f);
    }
  }
  if (gy_ > 0) {
    g.setColour(gridC);
    for (int k = 1; k < gy_; ++k) {
      const double v = range_ * (-1.0 + 2.0 * k / gy_);
      if (std::fabs(v) < 1e-9) continue;
      const float y = yOf(v), dash[] = {3.0f, 4.0f};
      g.drawDashedLine(juce::Line<float>(a.getX() + 3.0f, y, a.getRight() - 3.0f, y), dash, 2, 1.0f);
    }
  }
  g.setColour(tok::titanium.brighter(0.35f));
  g.drawHorizontalLine(static_cast<int>(a.getCentreY()), a.getX() + 2.0f, a.getRight() - 2.0f);
  const auto text = day::active(*this) ? juce::Colour(0xffe6edf2) : tok::text;
  g.setColour(text);
  g.setFont(uiFont(12.0f));
  if (getWidth() >= 240 && getHeight() >= 140) {
    g.drawFittedText(hint_, {12, 4, getWidth() - 24, 20}, juce::Justification::centredLeft, 1);
    for (int k = 0; k <= 4; ++k) {
      const double v = range_ * (1.0 - k * 0.5);
      const auto y = yOf(v);
      g.drawText(juce::String(v, 2), 2, juce::roundToInt(y) - 9, 40, 18, juce::Justification::centredRight);
      const float x = a.getX() + a.getWidth() * (static_cast<float>(k) / 4.0f);
      g.drawText(juce::String(k * 0.25, 2), juce::roundToInt(x) - 20, juce::roundToInt(a.getBottom()) + 6, 40, 18, juce::Justification::centred);
    }
  } else {
    g.drawText(hint_, a.reduced(10.0f, 6.0f).toNearestInt(), juce::Justification::topLeft);
  }
}

void WaveEditor::paintFront(juce::Graphics& g) {
  const auto a = area();
  if (lineShown_) {
    g.setColour(tok::wt.withAlpha(0.8f));
    const float dash[] = {5.0f, 4.0f};
    g.drawDashedLine(juce::Line<float>(lineFrom_, lineTo_), dash, 2, 1.6f);
  }
  if (sbd::ui::focusShown(*this, false)) {  // E-06 : focus visible, point choisi, aide clavier
    g.setColour(tok::focus);
    g.drawRoundedRectangle(a.reduced(1.0f), tok::radius, 2.0f);
    const int s0 = sel_ * (bank::kLen / kPoints);
    const float x = xOf(s0 + 0.5 * bank::kLen / kPoints), y = yOf(wave_[static_cast<std::size_t>(s0)]);
    g.drawVerticalLine(static_cast<int>(x), a.getY() + 2.0f, a.getBottom() - 2.0f);
    g.fillEllipse(x - 4.0f, y - 4.0f, 8.0f, 8.0f);
    g.setColour(tok::textDim);
    g.drawText(u8("keyboard: arrows select and change \xc2\xb7 Shift: larger step \xc2\xb7 Delete: zero"), a.reduced(10.0f, 6.0f).toNearestInt(),
               juce::Justification::bottomLeft);
  }
}

void WaveEditor::mouseDown(const juce::MouseEvent& e) {
  if (area().contains(e.position)) grabKeyboardFocus();
  dragging_ = true;
  changedInGesture_ = false;
  last_ = -1;
  if (tool_ == Tool::Line) {
    auto p = e.position;
    if (snap_ && gx_ > 0) p.x = xOf(std::round(static_cast<double>(sampleAt(p.x)) * gx_ / bank::kLen) * bank::kLen / gx_);
    if (snap_) p.y = yOf(snapV(valueAt(p.y)));
    lineFrom_ = lineTo_ = p;
    lineShown_ = true;
    repaint();
    return;
  }
  mouseDrag(e);
}

void WaveEditor::mouseDrag(const juce::MouseEvent& e) {
  if (!dragging_) return;
  if (tool_ == Tool::Line) {
    auto p = e.position;
    if (snap_ && gx_ > 0) p.x = xOf(std::round(static_cast<double>(sampleAt(p.x)) * gx_ / bank::kLen) * bank::kLen / gx_);
    if (snap_) p.y = yOf(snapV(valueAt(p.y)));
    lineTo_ = p;
    repaint();
    return;
  }
  const int i = sampleAt(e.position.x);
  double v = valueAt(e.position.y);
  if (last_ < 0) flatV_ = snapV(v);
  if (e.mods.isShiftDown() && last_ >= 0) v = flatV_;  // R2-E (E-06) : Maj + glisser = ligne plate à la hauteur du premier clic
  if (snap_ && gx_ > 0) {  // marches posées sur la grille : la case entière prend le niveau le plus proche
    v = snapV(v);
    const int k = std::min(gx_ - 1, i * gx_ / bank::kLen), k0 = last_ < 0 ? k : std::min(gx_ - 1, last_ * gx_ / bank::kLen);
    const int lo = std::min(k, k0), hi = std::max(k, k0);
    for (int q = lo; q <= hi; ++q) {
      const double f = hi == lo ? 1.0 : static_cast<double>(q - k0) / (k - k0);
      const double vq = snapV(last_ < 0 ? v : lastV_ + (v - lastV_) * f);
      writeSpan(q * bank::kLen / gx_, vq, (q + 1) * bank::kLen / gx_ - 1, vq);
    }
  } else {
    if (snap_) v = snapV(v);
    if (last_ < 0) writeSpan(i, v, i, v);
    else writeSpan(last_, lastV_, i, v);
  }
  last_ = i;
  lastV_ = v;
  sel_ = std::clamp(i / (bank::kLen / kPoints), 0, kPoints - 1);
  repaint();
}

void WaveEditor::mouseUp(const juce::MouseEvent&) {
  if (!dragging_) return;
  dragging_ = false;
  if (tool_ == Tool::Line && lineShown_) {
    lineShown_ = false;
    const auto a = area();
    const int i0 = std::clamp(static_cast<int>(std::round((lineFrom_.x - a.getX()) / std::max(1.0f, a.getWidth()) * bank::kLen)), 0, bank::kLen - 1);
    const int i1 = std::clamp(static_cast<int>(std::round((lineTo_.x - a.getX()) / std::max(1.0f, a.getWidth()) * bank::kLen)), 0, bank::kLen - 1);
    writeSpan(i0, valueAt(lineFrom_.y), i1, valueAt(lineTo_.y));
    sel_ = std::clamp(i1 / (bank::kLen / kPoints), 0, kPoints - 1);
  }
  if (changedInGesture_) commitNow();
  describe();
  repaint();
}

bool WaveEditor::keyPressed(const juce::KeyPress& key) {
  if (dragging_) return false;  // jamais pendant un glisser à la souris
  const int code = key.getKeyCode();
  constexpr int seg = bank::kLen / kPoints;
  const std::size_t s0 = static_cast<std::size_t>(sel_ * seg);
  bool edit = false;
  if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) sel_ = std::clamp(sel_ + (code == juce::KeyPress::leftKey ? -1 : 1), 0, kPoints - 1);
  else if (code == juce::KeyPress::homeKey) sel_ = 0;
  else if (code == juce::KeyPress::endKey) sel_ = kPoints - 1;
  else if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey) {
    // niveau de la portion : son premier point avance au pas de 0,01 (0,10 avec Maj) ; le reste suit (détail gardé)
    const double v0 = wave_[s0];
    const double target = std::clamp(std::round((v0 + (key.getModifiers().isShiftDown() ? 0.10 : 0.01) * (code == juce::KeyPress::upKey ? 1.0 : -1.0)) * 100.0) / 100.0, -range_, range_);
    for (std::size_t j = s0; j < s0 + seg; ++j) wave_[j] = static_cast<float>(std::clamp(wave_[j] + (target - v0), -range_, range_));
    wave_[s0] = static_cast<float>(target);
    edit = true;
  } else if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) {
    std::fill(wave_.begin() + static_cast<std::ptrdiff_t>(s0), wave_.begin() + static_cast<std::ptrdiff_t>(s0 + seg), 0.0f);
    edit = true;
  } else return false;
  if (edit) commitNow();
  describe();
  repaint();
  return true;
}

void WaveEditor::describe() {
  const double v = wave_[static_cast<std::size_t>(sel_ * (bank::kLen / kPoints))];
  setDescription("Point " + juce::String(sel_ + 1) + " of " + juce::String(kPoints) + ": value " + juce::String(v, 2) +
                 ". Arrows: select and change. Shift: larger step. Delete: zero. APPLY makes the changes heard.");
}

void WaveEditor::commitNow() {
  changedInGesture_ = false;
  if (commit_) commit_(wave_);
}

// ================================================================ Segmented (TOOL)
Segmented::Segmented(juce::StringArray items, juce::Colour accent) : items_(std::move(items)), accent_(accent) { setWantsKeyboardFocus(true); }

void Segmented::setIndex(int i, bool notify) {
  i = std::clamp(i, 0, std::max(0, items_.size() - 1));
  if (i == index_) return;
  index_ = i;
  repaint();
  if (notify && onChange) onChange(index_);
}

int Segmented::indexAt(int x) const { return std::clamp(x * items_.size() / std::max(1, getWidth()), 0, std::max(0, items_.size() - 1)); }

bool Segmented::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  if (items_.isEmpty() || refs_.isEmpty()) return false;
  const int k = indexAt(local.x);
  if (k >= refs_.size() || refs_[k].isEmpty()) return false;
  out.ref = refs_[k];
  out.caption = items_[k];
  out.gest = help::Gest::Modes;
  return true;
}

juce::String Segmented::getTooltip() {
  const int k = indexAt(getMouseXYRelative().x);
  return k < refs_.size() ? tipOf(refs_[k].toRawUTF8()) : juce::String();
}

void Segmented::paint(juce::Graphics& g) {
  const auto r = getLocalBounds().toFloat().reduced(0.5f);
  const float w = r.getWidth() / static_cast<float>(std::max(1, items_.size()));
  for (int k = 0; k < items_.size(); ++k) {
    const auto s = juce::Rectangle<float>(r.getX() + k * w, r.getY(), w, r.getHeight()).reduced(k == 0 ? 0.0f : 1.0f, 0.0f);
    const bool on = k == index_;
    g.setColour(on ? tok::titanium.brighter(0.2f) : tok::panel.brighter(0.08f));
    g.fillRoundedRectangle(s, tok::radiusSmall);
    g.setColour(on ? accent_ : tok::titanium);
    g.drawRoundedRectangle(s.reduced(0.5f), tok::radiusSmall, on ? 1.4f : 1.0f);
    g.setColour(on ? tok::text : tok::textDim);
    g.setFont(uiFont(tok::fontMicro + 0.5f, true));
    g.drawText(items_[k], s.toNearestInt(), juce::Justification::centred);
  }
  if (focusShown(*this)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(r, tok::radiusSmall, 2.0f);
  }
}

void Segmented::mouseDown(const juce::MouseEvent& e) {
  grabKeyboardFocus();
  setIndex(indexAt(e.x), true);
}

bool Segmented::keyPressed(const juce::KeyPress& k) {
  const int c = k.getKeyCode();
  if (c == juce::KeyPress::leftKey) setIndex(index_ - 1, true);
  else if (c == juce::KeyPress::rightKey) setIndex(index_ + 1, true);
  else if (c == juce::KeyPress::spaceKey || c == juce::KeyPress::returnKey) setIndex((index_ + 1) % std::max(1, items_.size()), true);
  else return false;
  return true;
}

// ================================================================ BankLabPage
namespace {
struct GridChoice {
  int gx, gy;
};
constexpr GridChoice kGrids[] = {{0, 0}, {4, 2}, {4, 4}, {8, 4}, {8, 8}, {16, 8}, {16, 16}, {32, 16}, {32, 32}, {64, 32}};
constexpr int kDefaultGrid = 5;  // 16 x 8 (maquette n° 1)
}  // namespace

BankLabPage::BankLabPage(UiContext& ctx)
    : ctx_(ctx), tool_({"PENCIL", "LINE"}, tok::wt), pool_(std::make_unique<juce::ThreadPool>(1)) {
  getProperties().set("dayWorkflow", true);
  grid_ = std::make_unique<ShapeGrid>(draft_, ShapeGrid::Callbacks{
                                                  [this] { loadEditor(); },
                                                  [this](Cell a, Cell b, bool alt) { dropShape(a, b, alt); },
                                                  [this](int a, int b) { dropColumn(a, b); },
                                                  [this](int a, int b) { dropTable(a, b); },
                                                  [this](int op) {
                                                    if (op == 0) copySelection();
                                                    if (op == 1) pasteAtSelection();
                                                    if (op == 2) insertAtSelection();
                                                    if (op == 3) deleteSelection();
                                                  },
                                                  [this] { editor_->grabKeyboardFocus(); },
                                              });
  editor_ = std::make_unique<WaveEditor>([this](const std::vector<float>& s) { afterEdit(draft_.setShape(grid_->current(), s)); });
  editor_->setHint(u8("draw with the mouse  \xc2\xb7  Shift: flat line  \xc2\xb7  grey: shape before your changes"));
  auto mk = [](const juce::String& t, juce::Colour c) { return std::make_unique<ActionCell>(t, c); };
  import_ = mk(nomenclatureText("eng.bank.import", nomen::kOut, "Importer WAV..."), tok::wt);
  export_ = mk(nomenclatureText("eng.bank.export", nomen::kOut, "Exporter WAV..."), tok::wt);
  revert_ = mk(nomenclatureText("eng.bank.revert", nomen::kOut, "Reprendre"), tok::textDim);
  apply_ = mk("APPLY", tok::wt);
  copy_ = mk("COPY", tok::wt);
  paste_ = mk("PASTE", tok::wt);
  insert_ = mk("INSERT", tok::wt);
  delete_ = mk("DELETE", tok::wt);
  prev_ = mk(u8("\xe2\x80\xb9"), tok::text);
  next_ = mk(u8("\xe2\x80\xba"), tok::text);
  create_ = mk("CREATE", tok::wt);
  save_ = mk("SAVE TO LIBRARY", tok::wt);
  open_ = mk("OPEN", tok::wt);
  const char* quick[4] = {"SINE", "CLEAR", "INVERT", "REVERSE"};
  for (int k = 0; k < 4; ++k) quick_[static_cast<std::size_t>(k)] = mk(quick[k], tok::wt);
  snap_ = std::make_unique<NeuralCell>(ctx_, "SNAP", tok::wt);
  for (auto* b : {prev_.get(), next_.get()}) b->setIcon(ActionCell::Icon::None);
  // identifiants stables (ID-02) : actions de la page
  import_->setComponentID("action:eng.bank.import");
  export_->setComponentID("action:eng.bank.export");
  revert_->setComponentID("action:eng.bank.revert");
  apply_->setComponentID("action:eng.bank.apply");
  copy_->setComponentID("action:eng.bank.copy");
  paste_->setComponentID("action:eng.bank.paste");
  insert_->setComponentID("action:eng.bank.insert");
  delete_->setComponentID("action:eng.bank.delete");
  prev_->setComponentID("action:eng.bank.previous");
  next_->setComponentID("action:eng.bank.next");
  create_->setComponentID("action:eng.bank.create");
  save_->setComponentID("action:eng.bank.save_library");
  open_->setComponentID("action:eng.bank.open");
  snap_->setComponentID("action:eng.bank.snap");
  tool_.setComponentID("action:eng.bank.tool");
  const char* qid[4] = {"action:eng.bank.sine", "action:eng.bank.clear", "action:eng.bank.invert", "action:eng.bank.reverse"};
  for (int k = 0; k < 4; ++k) quick_[static_cast<std::size_t>(k)]->setComponentID(qid[k]);
  bankList_.setComponentID("action:eng.bank.bank");
  gridSize_.setComponentID("action:eng.bank.grid");
  // textes
  styleLabel(bankTitle_, 14.0f, true, tok::text);
  bankTitle_.setText("BANK", juce::dontSendNotification);
  styleLabel(draftBox_, 13.0f, false, tok::text);
  styleLabel(draftTag_, 14.0f, true, tok::text);
  draftTag_.setText("DRAFT", juce::dontSendNotification);
  styleLabel(shapesTitle_, 18.0f, true, tok::text);
  shapesTitle_.setText("SHAPES", juce::dontSendNotification);
  styleLabel(shapesInfo_, 12.0f, false, tok::textDim);
  styleLabel(playingInfo_, 12.0f, false, tok::mod);
  styleLabel(hint_, tok::fontMicro, false, tok::textDim);
  hint_.setText(u8("Drag: move  \xc2\xb7  Alt-drag: copy"), juce::dontSendNotification);
  styleLabel(legend_, tok::fontMicro, false, tok::textDim);
  legend_.setText("changed", juce::dontSendNotification);
  hint_.setJustificationType(juce::Justification::centredRight);
  styleLabel(drawTitle_, 18.0f, true, tok::text);
  drawTitle_.setText("DRAW", juce::dontSendNotification);
  styleLabel(drawInfo_, 12.0f, false, tok::textDim);
  for (auto* l : {&toolTitle_, &gridTitle_, &shapeTitle_, &seedTitle_, &amountTitle_})
    styleLabel(*l, 13.0f, true, tok::text);
  toolTitle_.setText("TOOL", juce::dontSendNotification);
  gridTitle_.setText("GRID", juce::dontSendNotification);
  shapeTitle_.setText("SHAPE", juce::dontSendNotification);
  seedTitle_.setText("SEED", juce::dontSendNotification);
  amountTitle_.setText("INTENSITY", juce::dontSendNotification);
  for (auto* l : {&recipeTitle_, &libraryTitle_}) styleLabel(*l, 14.0f, true, tok::text);
  recipeTitle_.setText("NEW BANK FROM A RECIPE", juce::dontSendNotification);
  libraryTitle_.setText("LIBRARY", juce::dontSendNotification);
  // listes
  for (int cl : {256, 512, 1024, 2048, 4096}) cycle_.addItem("CYCLE " + juce::String(cl), cl);
  cycle_.setSelectedId(2048, juce::dontSendNotification);
  cycle_.setTitle("Cycle length on import");
  for (int k = 0; k < static_cast<int>(std::size(kGrids)); ++k)
    gridSize_.addItem(kGrids[k].gx == 0 ? juce::String("OFF") : sizeText(kGrids[k].gx, kGrids[k].gy), k + 1);
  gridSize_.setSelectedId(kDefaultGrid + 1, juce::dontSendNotification);
  gridSize_.setTitle("Drawing grid");
  editor_->setGrid(kGrids[kDefaultGrid].gx, kGrids[kDefaultGrid].gy);
  gridSize_.onChange = [this] {
    const int k = std::clamp(gridSize_.getSelectedId() - 1, 0, static_cast<int>(std::size(kGrids)) - 1);
    editor_->setGrid(kGrids[k].gx, kGrids[k].gy);
  };
  for (int k = 0; k < static_cast<int>(WtProcedure::Count); ++k) recipe_.addItem(procedureName(static_cast<WtProcedure>(k)), k + 1);
  recipe_.setSelectedId(1, juce::dontSendNotification);
  recipe_.setTitle("Recipe");
  recipeSize_.addItem(sizeText(16, 1), 1);
  recipeSize_.addItem(sizeText(16, 4), 2);
  recipeSize_.addItem(sizeText(64, 16), 3);
  recipeSize_.setSelectedId(2, juce::dontSendNotification);
  recipeSize_.setTitle("Size of the new bank");
  for (auto* s : {&seed_, &amount_}) {
    s->setSliderStyle(juce::Slider::LinearHorizontal);
    s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 18);
  }
  seed_.setRange(0, 999, 1);
  seed_.setTitle("Seed");
  amount_.setRange(0.0, 1.0, 0.01);
  amount_.setValue(0.6, juce::dontSendNotification);
  amount_.setTitle("Intensity");
  libraryName_.setTextToShowWhenEmpty("bank name", tok::textMute);
  libraryName_.setTitle("Name in the library");
  bankList_.setTitle("Active bank");
  libraryList_.setTitle("Banks in the library");
  libraryList_.setTextWhenNoChoicesAvailable("No bank saved yet");
  libraryList_.setTextWhenNothingSelected("No bank saved yet");
  // actions
  bankList_.onChange = [this] {
    const int k = bankList_.getSelectedId() - 1;
    if (k >= 0 && k < static_cast<int>(bankIds_.size()) && bankIds_[static_cast<std::size_t>(k)] != ctx_.proc.currentBank()) ctx_.proc.setBank(bankIds_[static_cast<std::size_t>(k)]);
    syncFromProcessor(false);
  };
  import_->onClick = [this] {
    chooser_ = std::make_unique<juce::FileChooser>("Import a WAV bank", juce::File(), "*.wav");
    juce::Component::SafePointer<BankLabPage> safe(this);
    chooser_->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [safe](const juce::FileChooser& fc) {
      if (safe != nullptr && fc.getResult() != juce::File()) safe->importWav(fc.getResult(), safe->cycle_.getSelectedId());
    });
  };
  export_->onClick = [this] {
    chooser_ = std::make_unique<juce::FileChooser>("Export the active bank", juce::File(), "*.wav");
    juce::Component::SafePointer<BankLabPage> safe(this);
    chooser_->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles, [safe](const juce::FileChooser& fc) {
      if (safe != nullptr && fc.getResult() != juce::File()) safe->ctx_.proc.exportBankWav(fc.getResult().withFileExtension("wav").getFullPathName().toStdString());
    });
  };
  revert_->onClick = [this] { revert(); };
  apply_->onClick = [this] { apply(); };
  copy_->onClick = [this] { copySelection(); };
  paste_->onClick = [this] { pasteAtSelection(); };
  insert_->onClick = [this] { insertAtSelection(); };
  delete_->onClick = [this] { deleteSelection(); };
  auto step = [this](int d) {
    const int n = draft_.waves(), k = grid_->current().t * draft_.nx() + grid_->current().c;
    const int j = ((k + d) % n + n) % n;
    grid_->selectCell({j / draft_.nx(), j % draft_.nx()});
  };
  prev_->onClick = [step] { step(-1); };
  next_->onClick = [step] { step(1); };
  tool_.onChange = [this](int i) { editor_->setTool(i == 1 ? WaveEditor::Tool::Line : WaveEditor::Tool::Pencil); };
  snap_->onUserToggle = [this](bool on) {  // état hors registre : texte d'état tenu ici (essai dans Reason : ON restait OFF)
    editor_->setSnap(on);
    snap_->setCellState(on ? CellState::Active : CellState::Off);
  };
  for (int k = 0; k < 4; ++k) quick_[static_cast<std::size_t>(k)]->onClick = [this, k] { quickAction(k); };
  create_->onClick = [this] {
    const int g = recipeSize_.getSelectedId();
    createFromRecipe(recipe_.getSelectedId() - 1, g == 3 ? 64 : 16, g == 1 ? 1 : (g == 2 ? 4 : 16), static_cast<std::uint64_t>(seed_.getValue()), amount_.getValue());
  };
  save_->onClick = [this] {
    ctx_.proc.saveBankToLibrary(libraryName_.getText().toStdString());
    libraryCount_ = -1;
    refreshLibrary();
  };
  open_->onClick = [this] {
    const int k = libraryList_.getSelectedId() - 1;
    if (k >= 0 && k < static_cast<int>(libraryPaths_.size())) openLibraryFile(juce::File(juce::String::fromUTF8(libraryPaths_[static_cast<std::size_t>(k)].c_str())));
  };
  // R2-P / R2-R : bulles d'aide (textes validés le 2026-12-05 à 8 h 54) et infobulles anglaises
  {
    const struct {
      juce::Component* c;
      const char* ref;
      help::Gest g;
      const char* caption;  // nullptr : texte affiché de la commande
    } tags[] = {{&bankList_, "ui.eng.bank.bank", help::Gest::BankList, "BANK"},
                {import_.get(), "ui.eng.bank.import", help::Gest::Action, nullptr},
                {&cycle_, "ui.eng.bank.cycle", help::Gest::List, "CYCLE"},
                {export_.get(), "ui.eng.bank.export", help::Gest::Action, nullptr},
                {revert_.get(), "ui.eng.bank.revert", help::Gest::Action, nullptr},
                {apply_.get(), "ui.eng.bank.apply", help::Gest::Action, nullptr},
                {copy_.get(), "ui.eng.bank.copy", help::Gest::Action, nullptr},
                {paste_.get(), "ui.eng.bank.paste", help::Gest::Action, nullptr},
                {insert_.get(), "ui.eng.bank.insert", help::Gest::Action, nullptr},
                {delete_.get(), "ui.eng.bank.delete", help::Gest::Action, nullptr},
                {editor_.get(), "ui.eng.bank.draw", help::Gest::BankDraw, "DRAW"},
                {prev_.get(), "ui.eng.bank.previous", help::Gest::Action, nullptr},
                {next_.get(), "ui.eng.bank.next", help::Gest::Action, nullptr},
                {&gridSize_, "ui.eng.bank.grid", help::Gest::List, "GRID"},
                {snap_.get(), "ui.eng.bank.snap", help::Gest::Switch, "SNAP"},
                {quick_[0].get(), "ui.eng.bank.sine", help::Gest::Action, nullptr},
                {quick_[1].get(), "ui.eng.bank.clear", help::Gest::Action, nullptr},
                {quick_[2].get(), "ui.eng.bank.invert", help::Gest::Action, nullptr},
                {quick_[3].get(), "ui.eng.bank.reverse", help::Gest::Action, nullptr},
                {&recipe_, "ui.eng.bank.recipe", help::Gest::List, nullptr},
                {&recipeSize_, "ui.eng.bank.recipe_size", help::Gest::List, nullptr},
                {&seed_, "ui.eng.bank.seed", help::Gest::Slider, "SEED"},
                {&amount_, "ui.eng.bank.intensity", help::Gest::Slider, "INTENSITY"},
                {create_.get(), "ui.eng.bank.create", help::Gest::Action, nullptr},
                {&libraryName_, "ui.eng.bank.library_name", help::Gest::TextField, ""},
                {save_.get(), "ui.eng.bank.save_library", help::Gest::Action, nullptr},
                {&libraryList_, "ui.eng.bank.library_list", help::Gest::List, "LIBRARY"},
                {open_.get(), "ui.eng.bank.open", help::Gest::Action, nullptr}};
    for (const auto& t : tags) {
      help::tag(*t.c, t.ref, t.g, t.caption != nullptr ? juce::String::fromUTF8(t.caption) : help::textCaption());
      if (auto* tc = dynamic_cast<juce::SettableTooltipClient*>(t.c)) tc->setTooltip(tipOf(t.ref));
    }
    tool_.setHelpRefs({"ui.eng.bank.tool.pencil", "ui.eng.bank.tool.line"});
  }
  // aperçu d'INSERT et de DELETE au survol
  insert_->addMouseListener(this, false);
  delete_->addMouseListener(this, false);
  for (juce::Component* c : std::initializer_list<juce::Component*>{
           &bankTitle_, &bankList_, import_.get(), &cycle_, export_.get(), &draftTag_, &draftBox_, revert_.get(), apply_.get(), &shapesTitle_, &shapesInfo_, &playingInfo_,
           &legend_, &hint_, copy_.get(), paste_.get(), insert_.get(), delete_.get(), grid_.get(), &drawTitle_, &drawInfo_, prev_.get(), next_.get(), &toolTitle_, &tool_,
           &gridTitle_, &gridSize_, snap_.get(), &shapeTitle_, editor_.get(), &recipeTitle_, &recipe_, &recipeSize_, &seedTitle_, &seed_, &amountTitle_,
           &amount_, create_.get(), &libraryTitle_, &libraryName_, save_.get(), &libraryList_, open_.get()})
    addAndMakeVisible(*c);
  for (auto& q : quick_) addAndMakeVisible(*q);
  // BL-COST-01 : chaque commande garde son rendu en image (JUCE) ; seule celle qui change se redessine
  for (auto* c : getChildren()) c->setBufferedToImage(true);
  syncFromProcessor(true);
  grid_->selectCell({0, 0});
}

BankLabPage::~BankLabPage() {
  insert_->removeMouseListener(this);
  delete_->removeMouseListener(this);
  pool_.reset();  // attend la fabrication en cours (le résultat n'est plus livré : SafePointer)
}

void BankLabPage::mouseEnter(const juce::MouseEvent& e) {
  if (e.eventComponent == insert_.get()) grid_->setPreview(ShapeGrid::Preview::Insert);
  if (e.eventComponent == delete_.get()) grid_->setPreview(ShapeGrid::Preview::Delete);
}

void BankLabPage::mouseExit(const juce::MouseEvent& e) {
  if (e.eventComponent == insert_.get() || e.eventComponent == delete_.get()) grid_->setPreview(ShapeGrid::Preview::None);
}

std::optional<Cell> BankLabPage::playingCell() const {
  auto& pr = ctx_.proc.parameters();
  const double x = pr.base(idx(ParamId::WtX)), y = pr.base(idx(ParamId::WtY));
  const int bx = static_cast<int>(std::lround(pr.base(idx(ParamId::WtXBound)))), by = static_cast<int>(std::lround(pr.base(idx(ParamId::WtYBound))));
  const bool sx = std::lround(pr.base(idx(ParamId::WtXMorph))) == 1, sy = std::lround(pr.base(idx(ParamId::WtYMorph))) == 1;
  if (draft_.base() == nullptr || draft_.base()->id() != ctx_.proc.currentBank()) return std::nullopt;
  const int nx = draft_.base()->nx(), ny = draft_.base()->ny();
  return Cell{playAxis(y, ny, by, sy), playAxis(x, nx, bx, sx)};
}

void BankLabPage::syncFromProcessor(bool force) {
  const auto id = ctx_.proc.currentBank();
  if (!force && id == activeId_) return;
  const bool dropped = !force && draft_.dirty();
  activeId_ = id;
  draft_.reset(resolveBank(id));
  grid_->draftChanged();
  loadEditor();
  if (dropped) {
    status_ = "Bank changed: unapplied changes were dropped";
    statusError_ = true;
  } else if (!force) {  // essai dans Reason du 2026-12-05 : après UNDO ou REDO, « Applied… » restait affiché
    status_.clear();
    statusError_ = false;
  }
  releaseAbandoned();
  refreshBankList();
  refreshButtons();
}

void BankLabPage::loadEditor() {
  const auto c = grid_->current();
  if (!draft_.valid(c)) return;
  editor_->setShape(draft_.shape(c), draft_.baseShape(c));
  drawInfo_.setText("table " + juce::String(c.t + 1) + u8(" \xc2\xb7 shape ") + juce::String(c.c + 1), juce::dontSendNotification);
}

void BankLabPage::afterEdit(const bank::Result& r) {
  if (!r.ok) {
    if (r.why != bank::Refusal::NoChange) showRefusal(r.why);
    return;
  }
  status_.clear();
  statusError_ = false;
  grid_->draftChanged();
  loadEditor();
  refreshButtons();
}

void BankLabPage::showRefusal(bank::Refusal why) {
  switch (why) {
    case bank::Refusal::MaxColumns: status_ = "64 shapes per table at most"; break;
    case bank::Refusal::MaxTables: status_ = "16 tables at most"; break;
    case bank::Refusal::MinColumns: status_ = "At least one shape per table stays"; break;
    case bank::Refusal::MinTables: status_ = "At least one table stays"; break;
    case bank::Refusal::NothingCopied: status_ = "Nothing copied yet: COPY first"; break;
    default: status_ = "Shape refused"; break;
  }
  statusError_ = true;
  refreshButtons();
}

juce::String BankLabPage::statusText() const {
  if (pendingJobs_ > 0) return u8("Building the bank\xe2\x80\xa6");
  if (!status_.empty()) return juce::String::fromUTF8(status_.c_str());
  const int n = draft_.changes();
  if (n == 0) return "No change waiting";
  return juce::String(n) + (n == 1 ? " change not heard yet: APPLY to hear it" : " changes not heard yet: APPLY to hear them");
}

void BankLabPage::refreshButtons() {
  const bool busy = pendingJobs_ > 0, dirty = draft_.dirty();
  apply_->setEnabled(dirty && !busy);
  revert_->setEnabled(dirty && !busy);
  paste_->setEnabled(!clip_.empty());
  for (auto* b : {create_.get(), import_.get(), open_.get()}) b->setEnabled(!busy);
  draftBox_.setText(statusText(), juce::dontSendNotification);
  draftBox_.setColour(juce::Label::textColourId, statusError_ ? tok::warn : tok::text);
  draftTag_.setColour(juce::Label::textColourId, draft_.dirty() || busy || statusError_ ? tok::warn : tok::textDim);
  shapesInfo_.setText(juce::String(draft_.nx()) + " per table " + u8("\xc3\x97 ") + juce::String(draft_.ny()) + (draft_.ny() == 1 ? " table" : " tables"),
                      juce::dontSendNotification);
  repaint();
}

void BankLabPage::refreshBankList() {
  std::vector<std::string> ids = FactoryBanks::ids();
  for (const auto& u : UserBanks::ids()) ids.push_back(u);
  const auto cur = ctx_.proc.currentBank();
  if (ids != bankIds_) {
    bankIds_ = ids;
    bankList_.clear(juce::dontSendNotification);
    for (std::size_t k = 0; k < ids.size(); ++k) {
      int nx = 0, ny = 0;
      // Listing factory names must not build/cache all thirty banks. Their
      // immutable geometry is available without allocating sample or mip data.
      if (FactoryBanks::dimensions(ids[k], nx, ny))
        bankList_.addItem(juce::String::fromUTF8(FactoryBanks::displayName(ids[k]).c_str()) + u8("   \xc2\xb7   ") + sizeText(nx, ny), static_cast<int>(k) + 1);
      else if (auto b = resolveBank(ids[k])) bankList_.addItem(bankEntry(*b), static_cast<int>(k) + 1);
    }
  }
  for (std::size_t k = 0; k < bankIds_.size(); ++k)
    if (bankIds_[k] == cur) bankList_.setSelectedId(static_cast<int>(k) + 1, juce::dontSendNotification);
}

void BankLabPage::refreshLibrary() {
  const auto files = ctx_.proc.bankLibrary();
  if (static_cast<int>(files.size()) == libraryCount_) return;
  libraryCount_ = static_cast<int>(files.size());
  libraryPaths_.clear();
  libraryList_.clear(juce::dontSendNotification);
  for (std::size_t k = 0; k < files.size(); ++k) {
    libraryPaths_.push_back(files[k].path);
    libraryList_.addItem(juce::String::fromUTF8(files[k].name.c_str()) + u8("   \xc2\xb7   ") + sizeText(files[k].nx, files[k].ny), static_cast<int>(k) + 1);
  }
  if (!files.empty()) libraryList_.setSelectedId(1, juce::dontSendNotification);
}

void BankLabPage::refresh() {
  syncFromProcessor(false);
  if (ticks_++ % 20 == 0) refreshLibrary();  // liste des fichiers : relue environ une fois par seconde
  grid_->setPlaying(playingCell());
  if (const auto p = grid_->playing())
    playingInfo_.setText("PLAYING  table " + juce::String(p->t + 1) + u8(" \xc2\xb7 shape ") + juce::String(p->c + 1) + "   (WT X " +
                             juce::String(ctx_.proc.parameters().base(idx(ParamId::WtX)), 2) + u8(" \xc2\xb7 WT Y ") +
                             juce::String(ctx_.proc.parameters().base(idx(ParamId::WtY)), 2) + ")",
                         juce::dontSendNotification);
  else playingInfo_.setText({}, juce::dontSendNotification);
}

// ---- opérations
bool BankLabPage::copySelection() {
  clip_ = draft_.copy(grid_->selection());
  status_ = std::string(juce::String(clip_.nt * clip_.nc).toStdString()) + (clip_.nt * clip_.nc == 1 ? " shape copied" : " shapes copied");
  statusError_ = false;
  refreshButtons();
  return !clip_.empty();
}

bool BankLabPage::pasteAtSelection() {
  const auto& s = grid_->selection();
  const auto r = draft_.paste(clip_, {s.t0, s.c0});
  afterEdit(r);
  if (r.ok) grid_->select(Selection::block({s.t0, s.c0}, {std::min(draft_.ny() - 1, s.t0 + clip_.nt - 1), std::min(draft_.nx() - 1, s.c0 + clip_.nc - 1)}), {s.t0, s.c0});
  return r.ok;
}

bool BankLabPage::insertAtSelection() {
  const auto s = grid_->selection();
  const auto r = draft_.insert(s);
  afterEdit(r);
  if (r.ok) {
    if (bank::Draft::tablesMode(s)) grid_->select(Selection::tables(s.t1 + 1, s.t1 + s.numTables(), draft_.nx()), {s.t1 + 1, grid_->current().c});
    else grid_->select(Selection::columns(s.c1 + 1, s.c1 + s.numColumns(), draft_.ny()), {grid_->current().t, s.c1 + 1});
  }
  return r.ok;
}

bool BankLabPage::deleteSelection() {
  const auto s = grid_->selection();
  const auto r = draft_.remove(s);
  afterEdit(r);
  if (r.ok) {
    if (bank::Draft::tablesMode(s)) grid_->selectCell({std::min(s.t0, draft_.ny() - 1), grid_->current().c});
    else grid_->selectCell({grid_->current().t, std::min(s.c0, draft_.nx() - 1)});
  }
  return r.ok;
}

bool BankLabPage::dropShape(Cell from, Cell to, bool alt) {
  bank::Result r;
  if (alt) r = draft_.copyOnto(from, to);
  else if (from.t == to.t) r = draft_.moveShape(from.t, from.c, to.c);
  else r = draft_.swapShapes(from, to);
  afterEdit(r);
  if (r.ok) grid_->selectCell(to);
  return r.ok;
}

bool BankLabPage::dropColumn(int from, int to) {
  const auto r = draft_.moveColumn(from, to);
  afterEdit(r);
  if (r.ok) grid_->select(Selection::columns(to, to, draft_.ny()), {grid_->current().t, to});
  return r.ok;
}

bool BankLabPage::dropTable(int from, int to) {
  const auto r = draft_.moveTable(from, to);
  afterEdit(r);
  if (r.ok) grid_->select(Selection::tables(to, to, draft_.nx()), {to, grid_->current().c});
  return r.ok;
}

void BankLabPage::quickAction(int k) {
  std::vector<float> s = editor_->shape();
  if (k == 0) s = bank::sineShape();
  else if (k == 1) std::fill(s.begin(), s.end(), 0.0f);
  else if (k == 2) bank::invertShape(s);
  else bank::reverseShape(s);
  afterEdit(draft_.setShape(grid_->current(), s));
}

void BankLabPage::revert() {
  if (pendingJobs_ > 0) return;
  draft_.reset(resolveBank(ctx_.proc.currentBank()));
  status_.clear();
  statusError_ = false;
  grid_->draftChanged();
  loadEditor();
  refreshButtons();
}

void BankLabPage::apply() {
  if (!draft_.dirty() || pendingJobs_ > 0) return;
  const std::string name = appliedName(draft_.base() ? draft_.base()->name() : std::string("User"));
  startBuild(draft_.raw(), draft_.nx(), draft_.ny(), name, Origin::Apply);
}

void BankLabPage::startBuild(std::vector<float> raw, int nx, int ny, std::string name, Origin origin) {
  const int waves = nx * ny;
  startJob(
      [raw = std::move(raw), nx, ny, name = std::move(name)](std::string& err) {
        return WtBank::build(userBankId(nx, ny, raw), name, nx, ny, raw, WtBank::Options{}, err);
      },
      origin, waves);
}

void BankLabPage::startJob(std::function<std::shared_ptr<const WtBank>(std::string&)> make, Origin origin, int waves) {
  if (waves <= kSyncWaves) {  // petite banque : tout de suite (≤ 64 formes, quelques dizaines de ms au plus)
    std::string err;
    auto b = make(err);
    finishBuild(std::move(b), err, origin);
    return;
  }
  ++pendingJobs_;
  status_.clear();
  statusError_ = false;
  refreshButtons();
  juce::Component::SafePointer<BankLabPage> safe(this);
  pool_->addJob([safe, make = std::move(make), origin] {
    std::string err;
    auto b = make(err);
    juce::MessageManager::callAsync([safe, b, err, origin] {
      if (auto* p = safe.getComponent()) {
        --p->pendingJobs_;
        p->finishBuild(b, err, origin);
      }
    });
  });
}

void BankLabPage::finishBuild(std::shared_ptr<const WtBank> b, const std::string& err, Origin origin) {
  if (!b) {
    status_ = (origin == Origin::Import ? "Import refused: " : origin == Origin::Open ? "Opening refused: " : "Bank refused: ") + engineText(err).toStdString();
    statusError_ = true;
    refreshButtons();
    return;
  }
  const auto clock = [] { return juce::Time::getMillisecondCounterHiRes(); };
  double t = clock();
  juce::String times;
  const auto lap = [&](const char* what) {
    const double now = clock();
    times << what << " " << juce::String(now - t, 1) << "  ";
    t = now;
  };
  UserBanks::add(b);
  lap("add");
  if (!ctx_.proc.setBank(b->id())) {
    status_ = "Bank refused";
    statusError_ = true;
    refreshButtons();
    return;
  }
  created_.erase(std::remove_if(created_.begin(), created_.end(), [&](const Created& c) { return c.id == b->id(); }), created_.end());
  created_.push_back({b->id(), b->memoryBytes(), origin});
  lap("setBank");
  activeId_ = b->id();
  draft_.reset(b);
  grid_->draftChanged();
  lap("grid");
  loadEditor();
  lap("editor");
  status_ = origin == Origin::Apply ? "Applied: UNDO goes back to the bank before" : "";
  statusError_ = false;
  releaseAbandoned();
  lap("release");
  refreshBankList();
  refreshButtons();
  lap("list");
  lastFinish_ = times.trimEnd();
}

// R-4 (D-2) : banques fabriquées par la page et abandonnées, rendues à la mémoire. APPLY : l'active et la précédente
// restent (UNDO immédiat) ; CREATE, IMPORT, OPEN : les plus récentes restent tant qu'elles tiennent dans 64 Mio (on peut y
// revenir par la liste). Une banque encore jouée par une instance ou affichée reste (UserBanks::release).
void BankLabPage::releaseAbandoned() {
  const auto active = ctx_.proc.currentBank();
  std::vector<std::string> rel;
  int keptApply = 0;
  std::size_t kept = 0;
  for (auto it = created_.rbegin(); it != created_.rend(); ++it) {
    if (it->id == active) continue;
    if (it->origin == Origin::Apply) {
      if (keptApply++ < 1) continue;
      rel.push_back(it->id);
    } else if (kept + it->bytes <= kKeepBytes) kept += it->bytes;
    else rel.push_back(it->id);
  }
  created_.erase(std::remove_if(created_.begin(), created_.end(), [](const Created& c) { return UserBanks::get(c.id) == nullptr; }), created_.end());
  if (rel.empty()) return;
  // mémoire rendue hors du fil de l'interface : une 64 x 16 pèse 96 Mio, la rendre arrêtait l'interface (BL-FLUID-01 :
  // arrêts de 56 à 127 ms pendant APPLY sur les machines virtuelles de la CI) ; même règle, même registre (UserBanks::release
  // ne rend que les banques que plus rien ne tient), liste mise à jour au retour
  ++pendingReleases_;
  juce::Component::SafePointer<BankLabPage> safe(this);
  pool_->addJob([safe, rel] {
    const auto n = UserBanks::release(rel);
    juce::MessageManager::callAsync([safe, n] {
      if (auto* p = safe.getComponent()) {
        --p->pendingReleases_;
        p->released_ += static_cast<int>(n);
        p->created_.erase(std::remove_if(p->created_.begin(), p->created_.end(), [](const Created& c) { return UserBanks::get(c.id) == nullptr; }), p->created_.end());
        p->refreshBankList();
      }
    });
  });
}

std::vector<std::string> BankLabPage::createdIds() const {
  std::vector<std::string> v;
  for (const auto& c : created_) v.push_back(c.id);
  return v;
}

void BankLabPage::createFromRecipe(int procedure, int nx, int ny, std::uint64_t seed, double amount) {
  const auto p = static_cast<WtProcedure>(std::clamp(procedure, 0, static_cast<int>(WtProcedure::Count) - 1));
  nx = std::clamp(nx, 1, bank::kMaxX);
  ny = std::clamp(ny, 1, bank::kMaxY);
  startJob(
      [p, nx, ny, seed, amount](std::string& err) {
        const auto raw = generateProcedural(p, nx, ny, seed, amount);
        return WtBank::build(userBankId(nx, ny, raw), std::string(procedureName(p)) + " " + std::to_string(seed), nx, ny, raw, WtBank::Options{}, err);
      },
      Origin::Create, nx * ny);
}

void BankLabPage::importWav(const juce::File& f, int cycleLength) {
  const std::string path = f.getFullPathName().toStdString(), name = f.getFileNameWithoutExtension().toStdString().substr(0, 64);
  startJob(
      [path, name, cycleLength](std::string& err) -> std::shared_ptr<const WtBank> {
        std::vector<float> mono;
        double sr = 0.0;
        if (!readWavMono(path, mono, sr, err)) return nullptr;
        return bankFromCycles(mono, cycleLength, name, err);
      },
      Origin::Import, kSyncWaves + 1);  // fichier : toujours en arrière-plan
}

void BankLabPage::openLibraryFile(const juce::File& f) {
  const std::string path = f.getFullPathName().toStdString();
  startJob([path](std::string& err) { return loadBankFile(path, err); }, Origin::Open, kSyncWaves + 1);
}

// ---- disposition (maquette n° 1)
void BankLabPage::layoutRows(juce::Rectangle<int> r, bool apply, int* height) const {
  const int top = r.getY();
  auto* self = const_cast<BankLabPage*>(this);
  if (r.getWidth() >= 1240) {
    // Approved workflow: bank-wide operations, then prepare / edit / apply and keep.
    const int gap = 12;
    const int leftW = juce::jlimit(238, 276, r.getWidth() * 18 / 100);
    const int rightW = juce::jlimit(276, 340, r.getWidth() * 23 / 100);
    const int mid = r.getWidth() - leftW - rightW - 2 * gap;
    const int h = std::max(720, r.getHeight());
    const int bodyY = top + 68, bodyH = h - 68;
    const int cx = r.getX() + leftW + gap;
    const auto put = [&](juce::Component& c, juce::Rectangle<int> b) { if (apply) c.setBounds(b); };
    if (apply) {
      self->bankPlate_ = {r.getX(), top, r.getWidth(), 56};
      self->preparePlate_ = {r.getX(), bodyY, leftW, bodyH};
      self->editHeading_ = {cx, bodyY, mid, 42};
      self->applyPlate_ = {r.getRight() - rightW, bodyY, rightW, 250};
      self->libraryPlate_ = {r.getRight() - rightW, bodyY + 262, rightW, bodyH - 262};
    }
    auto toolbar = juce::Rectangle<int>(r.getX() + 16, top + 10, r.getWidth() - 32, 36);
    put(self->bankTitle_, toolbar.removeFromLeft(60));
    put(self->bankList_, toolbar.removeFromLeft(std::max(240, r.getWidth() * 30 / 100)).reduced(3, 0));
    toolbar.removeFromLeft(16);
    put(*self->import_, toolbar.removeFromLeft(158).reduced(3, 0));
    put(self->cycle_, toolbar.removeFromLeft(150).reduced(3, 0));
    toolbar.removeFromLeft(16);
    put(*self->export_, toolbar.removeFromLeft(158).reduced(3, 0));

    auto left = juce::Rectangle<int>(r.getX() + 16, bodyY + 60, leftW - 32, bodyH - 76);
    put(self->recipeTitle_, left.removeFromTop(30));
    left.removeFromTop(30);  // RECIPE label
    put(self->recipe_, left.removeFromTop(38));
    left.removeFromTop(40);  // SIZE label
    put(self->recipeSize_, left.removeFromTop(38));
    left.removeFromTop(38);
    put(self->seedTitle_, left.removeFromTop(26));
    put(self->seed_, left.removeFromTop(38));
    left.removeFromTop(24);
    put(self->amountTitle_, left.removeFromTop(26));
    put(self->amount_, left.removeFromTop(38));
    left.removeFromTop(38);
    put(*self->create_, left.removeFromTop(40));

    auto right = juce::Rectangle<int>(r.getRight() - rightW + 16, bodyY + 66, rightW - 32, 170);
    auto draft = right.removeFromTop(46);
    put(self->draftTag_, draft.removeFromLeft(66));
    put(self->draftBox_, draft);
    right.removeFromTop(18);
    auto actions = right.removeFromTop(38);
    put(*self->revert_, actions.removeFromLeft((actions.getWidth() - 12) / 2));
    actions.removeFromLeft(12);
    put(*self->apply_, actions);
    auto library = juce::Rectangle<int>(r.getRight() - rightW + 16, bodyY + 262 + 142, rightW - 32, bodyH - 420);
    put(self->libraryTitle_, library.removeFromTop(28));
    put(self->libraryName_, library.removeFromTop(38));
    library.removeFromTop(18);
    put(*self->save_, library.removeFromTop(38));
    library.removeFromTop(24);
    put(self->libraryList_, library.removeFromTop(38));
    library.removeFromTop(20);
    put(*self->open_, library.removeFromTop(38));

    const int shapesY = bodyY + 42, shapesH = 224;
    auto shapeHead = juce::Rectangle<int>(cx + 16, shapesY + 6, mid - 32, 32);
    put(self->shapesTitle_, shapeHead.removeFromLeft(100));
    put(self->shapesInfo_, shapeHead.removeFromLeft(168));
    put(self->legend_, shapeHead.removeFromRight(76));
    shapeHead.removeFromRight(12);
    put(self->playingInfo_, shapeHead);
    auto shapeActions = juce::Rectangle<int>(cx + 16, shapesY + 46, mid - 32, 32);
    put(*self->insert_, shapeActions.removeFromLeft(104));
    shapeActions.removeFromLeft(10);
    put(*self->delete_, shapeActions.removeFromLeft(104));
    put(*self->paste_, shapeActions.removeFromRight(104));
    shapeActions.removeFromRight(10);
    put(*self->copy_, shapeActions.removeFromRight(104));
    put(self->hint_, {cx + 16, shapesY + shapesH - 24, mid - 32, 20});
    if (apply) {
      self->shapesPlate_ = {cx, shapesY, mid, shapesH};
      self->grid_->setBounds(cx + 12, shapesY + 88, mid - 24, shapesH - 116);
    }
    const int drawY = shapesY + shapesH + 12, drawH = top + h - drawY;
    if (apply) self->drawPlate_ = {cx, drawY, mid, drawH};
    auto drawHead = juce::Rectangle<int>(cx + 16, drawY + 8, mid - 32, 32);
    put(self->drawTitle_, drawHead.removeFromLeft(76));
    put(*self->prev_, drawHead.removeFromLeft(32));
    drawHead.removeFromLeft(6);
    put(*self->next_, drawHead.removeFromLeft(32));
    drawHead.removeFromLeft(12);
    put(self->toolTitle_, drawHead.removeFromLeft(40));
    put(self->tool_, drawHead.removeFromLeft(156));
    drawHead.removeFromLeft(10);
    put(self->gridTitle_, drawHead.removeFromLeft(38));
    put(self->gridSize_, drawHead.removeFromLeft(86));
    drawHead.removeFromLeft(8);
    put(*self->snap_, drawHead);
    put(self->drawInfo_, {cx + 16, drawY + 44, mid - 32, 22});
    put(self->shapeTitle_, {});
    put(*self->editor_, {cx + 12, drawY + 70, mid - 24, std::max(160, drawH - 130)});
    auto quick = juce::Rectangle<int>(cx + 22, top + h - 46, mid - 44, 34);
    const int qw = (quick.getWidth() - 30) / 4;
    for (auto& q : self->quick_) { put(*q, quick.removeFromLeft(qw)); quick.removeFromLeft(10); }
    if (height) *height = 720;
    return;
  }
  if (apply) self->bankPlate_ = self->preparePlate_ = self->applyPlate_ = self->libraryPlate_ = self->editHeading_ = {};
  // rangée de la banque : à gauche la banque et les fichiers, à droite le brouillon (passe dessous si la place manque)
  const std::vector<Item> left{{&self->bankTitle_, 40}, {&self->bankList_, 270}, {self->import_.get(), 116}, {&self->cycle_, 124}, {self->export_.get(), 116}};
  int leftW = 0;
  for (const auto& it : left) leftW += it.w + kGap;
  const int rightMin = 300 + 90 + 100 + 2 * kGap;
  int y = top;
  if (leftW + rightMin <= r.getWidth()) {
    flow({r.getX(), y, leftW, kRowH}, left, apply);
    const int rx = r.getX() + leftW + kGap * 2, rw = r.getRight() - rx;
    if (apply) {
      self->apply_->setBounds(r.getRight() - 100, y + 2, 100, kRowH - 4);
      self->revert_->setBounds(r.getRight() - 100 - kGap - 90, y + 2, 90, kRowH - 4);
      self->draftTag_.setBounds(rx + 10, y + 2, 44, kRowH - 4);
      self->draftBox_.setBounds(rx + 58, y + 2, rw - 100 - 90 - 2 * kGap - 68, kRowH - 4);
    }
    y += kRowH;
  } else {
    y += flow({r.getX(), y, r.getWidth(), 0}, left, apply);
    if (apply) {
      self->apply_->setBounds(r.getRight() - 100, y + 2, 100, kRowH - 4);
      self->revert_->setBounds(r.getRight() - 100 - kGap - 90, y + 2, 90, kRowH - 4);
      self->draftTag_.setBounds(r.getX() + 10, y + 2, 44, kRowH - 4);
      self->draftBox_.setBounds(r.getX() + 58, y + 2, std::max(60, r.getWidth() - 100 - 90 - 2 * kGap - 68), kRowH - 4);
    }
    y += kRowH;
  }
  y += kGap;
  // plaque SHAPES : en-tête (titre, taille, lecture, aide, opérations), grille de hauteur fixe
  {
    const auto plate = juce::Rectangle<int>(r.getX(), y, r.getWidth(), 0).reduced(10, 0);
    const std::vector<Item> head{{&self->shapesTitle_, 62}, {&self->shapesInfo_, 150}, {nullptr, 10}, {&self->playingInfo_, 350}, {nullptr, 8},
                                 {&self->legend_, 56}, {&self->hint_, 180},
                                 {self->copy_.get(), 96}, {self->paste_.get(), 96}, {self->insert_.get(), 96}, {self->delete_.get(), 96}};
    const int hh = flow({plate.getX() + 8, y + 2, plate.getWidth() - 8, 0}, head, apply);
    const int gridTop = y + 2 + hh + 2;
    if (apply) self->grid_->setBounds(plate.getX(), gridTop, plate.getWidth(), kGridH);
    y = gridTop + kGridH + 8;
    if (apply) self->shapesPlate_ = {r.getX(), self->grid_->getY() - hh - 4, r.getWidth(), y - (self->grid_->getY() - hh - 4)};
  }
  y += kGap + 2;
  // plaque DRAW : en-tête, zone de dessin (le reste, au moins 200)
  const int bottomRowsH = [&] {
    const std::vector<Item> rec{{&self->recipeTitle_, 170}, {&self->recipe_, 150}, {&self->recipeSize_, 96}, {&self->seedTitle_, 40}, {&self->seed_, 120},
                                {&self->amountTitle_, 70}, {&self->amount_, 170}, {self->create_.get(), 96}};
    const std::vector<Item> lib{{&self->libraryTitle_, 170}, {&self->libraryName_, 250}, {self->save_.get(), 150}, {&self->libraryList_, 300},
                                {self->open_.get(), 96}};
    return flow({r.getX(), 0, r.getWidth(), 0}, rec, false) + kGap + flow({r.getX(), 0, r.getWidth(), 0}, lib, false);
  }();
  {
    const auto plate = juce::Rectangle<int>(r.getX(), y, r.getWidth(), 0).reduced(10, 0);
    std::vector<Item> head{{&self->drawTitle_, 52}, {&self->drawInfo_, 120}, {self->prev_.get(), 30}, {self->next_.get(), 30}, {&self->toolTitle_, 36},
                           {&self->tool_, 170}, {&self->gridTitle_, 36}, {&self->gridSize_, 96}, {self->snap_.get(), 110}, {&self->shapeTitle_, 46}};
    for (auto& q : self->quick_) head.push_back({q.get(), 86});
    const int hh = flow({plate.getX() + 8, y + 2, plate.getWidth() - 8, 0}, head, apply);
    const int edTop = y + 2 + hh + 2;
    const int edH = std::max(kMinDrawH, r.getBottom() - edTop - 8 - kGap - bottomRowsH - kGap);
    if (apply) self->editor_->setBounds(plate.getX(), edTop, plate.getWidth(), edH);
    if (apply) self->drawPlate_ = {r.getX(), y, r.getWidth(), edTop + edH + 8 - y};
    y = edTop + edH + 8 + kGap;
  }
  {
    const std::vector<Item> rec{{&self->recipeTitle_, 170}, {&self->recipe_, 150}, {&self->recipeSize_, 96}, {&self->seedTitle_, 40}, {&self->seed_, 120},
                                {&self->amountTitle_, 70}, {&self->amount_, 170}, {self->create_.get(), 96}};
    y += flow({r.getX(), y, r.getWidth(), 0}, rec, apply) + kGap;
    const std::vector<Item> lib{{&self->libraryTitle_, 170}, {&self->libraryName_, 250}, {self->save_.get(), 150}, {&self->libraryList_, 300},
                                {self->open_.get(), 96}};
    y += flow({r.getX(), y, r.getWidth(), 0}, lib, apply);
  }
  if (height != nullptr) *height = y - top;
}

int BankLabPage::minimumHeight(int width) const {
  int h = 0;
  layoutRows({0, 0, width, 0}, false, &h);
  return h;
}

void BankLabPage::resized() { layoutRows(getLocalBounds(), true, nullptr); }

void BankLabPage::paint(juce::Graphics& g) {
  const bool daylight = day::active(*this);
  auto plate = [&](juce::Rectangle<int> bounds, const juce::String& title = {}) {
    if (bounds.isEmpty()) return;
    auto r = bounds.toFloat().reduced(0.5f);
    if (daylight) {
      g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff0f2f3), r.getX(), r.getY(), juce::Colour(0xffd9dfe3), r.getRight(), r.getBottom(), false));
      g.fillRoundedRectangle(r, 8.0f);
      g.setColour(juce::Colour(0xffa4afb7));
      g.drawRoundedRectangle(r, 8.0f, 1.0f);
      g.setColour(juce::Colours::white.withAlpha(0.85f));
      g.drawRoundedRectangle(r.reduced(2), 6.0f, 1.0f);
    } else {
      g.setColour(tok::panel);
      g.fillRoundedRectangle(r, tok::radius);
      g.setColour(tok::panelEdge);
      g.drawRoundedRectangle(r, tok::radius, 1.0f);
    }
    if (title.isNotEmpty()) {
      auto head = r.withHeight(42).reduced(6, 4);
      g.setColour(daylight ? juce::Colour(0xffcbd3d9) : tok::panelEdge);
      g.fillRoundedRectangle(head, 4.0f);
      g.setColour(daylight ? day::cyan : tok::wt);
      g.fillRoundedRectangle(head.getX() + 8, head.getY() + 7, 4, head.getHeight() - 14, 2);
      g.setColour(daylight ? juce::Colour(0xff25343e) : tok::text);
      g.setFont(uiFont(20.0f, true));
      g.drawText(title, head.withTrimmedLeft(22), juce::Justification::centredLeft);
    }
  };
  plate(bankPlate_);
  plate(preparePlate_, u8("PRÉPARER"));
  plate(applyPlate_, u8("APPLIQUER"));
  plate(libraryPlate_, u8("CONSERVER"));
  plate(editHeading_, u8("ÉDITER"));
  plate(shapesPlate_);
  plate(drawPlate_);
  if (!preparePlate_.isEmpty()) {
    const auto textColour = daylight ? juce::Colour(0xff25343e) : tok::text;
    g.setColour(textColour);
    g.setFont(uiFont(13.0f, true));
    g.drawText("RECIPE", recipe_.getBounds().translated(0, -26).withHeight(22), juce::Justification::centredLeft);
    g.drawText("SIZE", recipeSize_.getBounds().translated(0, -26).withHeight(22), juce::Justification::centredLeft);
    g.setFont(uiFont(13.0f));
    g.drawFittedText(u8("Les modifications restent dans le brouillon jusqu’à APPLY."),
                    applyPlate_.reduced(16).withTrimmedTop(170), juce::Justification::topLeft, 3);
    g.drawFittedText(u8("SAVE TO LIBRARY : banque réutilisable\nEXPORT WAV : fichier audio"),
                    libraryPlate_.reduced(16).withTrimmedTop(42).withHeight(76), juce::Justification::topLeft, 3);
    const auto current = grid_->current();
    g.drawFittedText("Selection : table " + juce::String(current.t + 1) + " / shape " + juce::String(current.c + 1),
                    preparePlate_.reduced(16).withTrimmedTop(610), juce::Justification::topLeft, 2);
  }
  // boîte du brouillon : jaune quand des changements attendent APPLY (ou qu'un refus est affiché)
  const auto b = draftBox_.getBounds().getUnion(draftTag_.getBounds()).expanded(10, 0).toFloat();
  const bool hot = draft_.dirty() || pendingJobs_ > 0 || statusError_;
  g.setColour(hot ? tok::warn.withAlpha(0.10f) : (day::active(*this) ? day::ceramic : tok::glass));
  g.fillRoundedRectangle(b, tok::radiusSmall);
  g.setColour(hot ? tok::warn : tok::glassEdge);
  g.drawRoundedRectangle(b.reduced(0.5f), tok::radiusSmall, 1.0f);
  // point jaune de la légende (« changed »)
  if (legend_.isVisible()) {
    const auto l = legend_.getBounds().toFloat();
    g.setColour(tok::warn);
    g.fillEllipse(l.getX() - 10.0f, l.getCentreY() - 3.0f, 6.0f, 6.0f);
  }
  // repère de la lecture devant le texte PLAYING
  if (grid_->playing()) {
    const auto p = playingInfo_.getBounds().toFloat();
    juce::Path tri;
    tri.addTriangle(p.getX() - 13.0f, p.getCentreY() - 5.0f, p.getX() - 4.0f, p.getCentreY(), p.getX() - 13.0f, p.getCentreY() + 5.0f);
    g.setColour(tok::mod);
    g.fillPath(tri);
  }
}

}  // namespace sbd::ui
