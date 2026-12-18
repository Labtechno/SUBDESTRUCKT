#include "ui/day/DayStyle.h"
#include "CurveEditors.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include "ui/r2/R2Hud.h"

namespace sbd::ui {

// ================================================================ EnvelopeEditor
std::vector<ParamId> EnvelopeEditor::paramsOf(int env) {
  if (env == 0) return {ParamId::AmpDelay, ParamId::AmpAttack, ParamId::AmpHold, ParamId::AmpDecay, ParamId::AmpSustain, ParamId::AmpRelease};
  const int base = idx(ParamId::EnvWtDelay) + (env - 1) * (idx(ParamId::EnvFmDelay) - idx(ParamId::EnvWtDelay));
  std::vector<ParamId> v;
  for (int o = 0; o < 6; ++o) v.push_back(static_cast<ParamId>(base + o));
  return v;
}

EnvelopeEditor::EnvelopeEditor(UiContext& ctx) : ctx_(ctx) {
  setEnvelope(0);
  setTitle("Envelope editor");
  setTooltip(juce::String::fromUTF8("Drag the handles: Attack, Decay/Sustain, Release, Delay, Hold (host gestures, one Undo per gesture)"));
}

void EnvelopeEditor::closeGesture() {
  if (drag_ < 0) return;
  const int lx = drag_ == 0 ? 0 : drag_ == 1 ? 1 : drag_ == 2 ? 2 : drag_ == 3 ? 3 : 5;
  const bool both = drag_ == 3;
  drag_ = -1;  // avant les fins : une fin ne doit pas pouvoir rouvrir ce chemin
  links_[static_cast<size_t>(lx)]->end();
  if (both) links_[4]->end();
  repaint();
}

void EnvelopeEditor::setEnvelope(int k) {
  closeGesture();  // ENV-11 : les liens de l'ancienne enveloppe sont remplacés ci-dessous
  env_ = juce::jlimit(0, 4, k);
  const auto ids = paramsOf(env_);
  for (size_t i = 0; i < 6; ++i) links_[i] = std::make_unique<ParamLink>(ctx_.proc, ids[i], [this] { repaint(); });
  repaint();
}

juce::Point<float> EnvelopeEditor::handlePosition(int handle) const {
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  return p[static_cast<size_t>(juce::jlimit(0, 5, handle))];
}

juce::Rectangle<float> EnvelopeEditor::plotArea() const {
  // haut : bande d'en-tête (19 px), puis une étiquette (11 px) au-dessus d'une poignée haute ;
  // bas : une étiquette sous une poignée de la ligne de base, au-dessus du pied de l'encadrement de la monture
  const auto b = getLocalBounds().toFloat();
  const float top = kHeaderBottom + 1.0f + kLabelH + 1.5f + kHandleRadius, bottom = b.getBottom() - kFrameInset - 1.5f - kLabelH - 1.5f - kHandleRadius;
  return {b.getX() + 10.0f, top, std::max(0.0f, b.getWidth() - 20.0f), std::max(0.0f, bottom - top)};
}

std::array<juce::Point<float>, 7> EnvelopeEditor::tracePoints() const {
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  const auto a = plotArea();
  return {juce::Point<float>(a.getX(), a.getBottom()), p[0], p[1], p[2], p[3], p[4], p[5]};
}

std::vector<EnvelopeEditor::HandleLabel> EnvelopeEditor::handleLabels() const {
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  static const char* hn[6] = {"D", "A", "H", "D/S", "", "R"};
  const auto font = numFont(kLabelPx);
  const float gap = kHandleRadius + 1.5f;
  std::vector<HandleLabel> v;
  for (int i : {0, 1, 2, 3, 5}) {
    const auto q = p[static_cast<size_t>(i)];
    const float w = std::ceil(juce::GlyphArrangement::getStringWidth(font, hn[i])) + 4.0f;
    juce::Rectangle<float> b;
    if (i == 0 || i == 5) b = {q.x - w * 0.5f, q.y + gap, w, kLabelH};            // ligne de base : au-dessous
    else if (i == 3) b = {q.x + kHandleRadius + 1.5f, q.y - 4.0f - kLabelH, w, kLabelH};  // Decay / Sustain : en haut à droite, au-dessus du palier
    else b = {q.x - w * 0.5f, q.y - gap - kLabelH, w, kLabelH};                   // crête et fin du Hold : au-dessus
    v.push_back({i, hn[i], b});
  }
  // entre les côtés de l'encadrement de la monture ; puis de gauche à droite : une étiquette qui toucherait une
  // précédente est poussée à sa droite
  const float minX = kFrameInset + 2.0f, maxX = static_cast<float>(getWidth()) - kFrameInset - 2.0f;
  for (auto& l : v) l.box.setX(juce::jlimit(minX, std::max(minX, maxX - l.box.getWidth()), l.box.getX()));
  const auto touches = [](const juce::Rectangle<float>& a, const juce::Rectangle<float>& b) { return a.expanded(1.0f).intersects(b); };
  for (size_t i = 1; i < v.size(); ++i)
    for (int pass = 0; pass < 4; ++pass)
      for (size_t j = 0; j < i; ++j)
        if (touches(v[j].box, v[i].box)) v[i].box.setX(v[j].box.getRight() + 2.0f);
  // butée à droite : l'étiquette revient dans l'éditeur et repousse ses précédentes vers la gauche
  for (size_t i = v.size(); i-- > 0;) {
    if (v[i].box.getRight() > maxX) v[i].box.setX(maxX - v[i].box.getWidth());
    for (size_t j = i; j-- > 0;)
      if (touches(v[j].box, v[i].box)) v[j].box.setX(v[i].box.getX() - 2.0f - v[j].box.getWidth());
  }
  return v;
}

void EnvelopeEditor::geometry(std::array<juce::Point<float>, 6>& p) const {
  auto a = plotArea();
  const float seg = a.getWidth() / 5.6f;
  const float n[6] = {links_[0]->norm(), links_[1]->norm(), links_[2]->norm(), links_[3]->norm(), links_[4]->norm(), links_[5]->norm()};
  const float sus = n[4];
  float x = a.getX();
  p[0] = {x += seg * 0.6f * n[0], a.getBottom()};      // fin du Delay
  p[1] = {x += seg * (0.15f + n[1]), a.getY()};         // crête (Attack)
  p[2] = {x += seg * 0.6f * n[2], a.getY()};            // fin du Hold
  p[3] = {x += seg * (0.15f + n[3]), a.getBottom() - sus * a.getHeight()};  // Decay -> Sustain
  p[4] = {x += seg * 0.9f, p[3].y};                     // tenue (illustrative, durée de note)
  p[5] = {x += seg * (0.15f + n[5]), a.getBottom()};    // Release
}

void EnvelopeEditor::paint(juce::Graphics& g) {
  auto r = getLocalBounds().toFloat().reduced(1.0f);
  static const char* names[5] = {"AMP", "ENV 1", "ENV 2", "ENV 3", "ENV 4"};
  {  // monture Cybernetic HUD R1 à géométrie conservée (DB2-05) : poignées, gestes et zone d'édition inchangés
    sbd::r2::HudMount m;
    m.day = day::active(*this);
    m.domain = sbd::r2::Domain::Mod;
    m.title = juce::String("ENVELOPE ") + names[env_];
    m.source = juce::String::fromUTF8("DAHDSR (positions = parameter range)");
    m.natures = {sbd::r2::HudNature::Base};
    sbd::r2::paintHudBezel(g, getLocalBounds(), m, &mount_);
  }
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  auto a = plotArea();
  juce::Path path;
  path.startNewSubPath(a.getX(), a.getBottom());
  for (auto& q : p) path.lineTo(q);
  juce::Path fill(path);
  fill.lineTo(p[5].x, a.getBottom());
  fill.closeSubPath();
  g.setColour(tok::mod.withAlpha(0.12f));
  g.fillPath(fill);
  g.setColour(tok::mod);
  g.strokePath(path, juce::PathStrokeType(2.0f));
  for (int i = 0; i < 6; ++i) {
    if (i == 4) continue;
    g.setColour(drag_ == i ? tok::text : tok::mod);
    g.fillEllipse(p[static_cast<size_t>(i)].x - kHandleRadius, p[static_cast<size_t>(i)].y - kHandleRadius, 2.0f * kHandleRadius, 2.0f * kHandleRadius);
  }
  // R2-I (INC-16 a) : étiquettes hors du tracé, hors de la bande de titre, sans chevauchement (handleLabels)
  g.setColour(tok::textDim);
  g.setFont(numFont(kLabelPx));
  for (const auto& l : handleLabels()) g.drawText(l.text, l.box, juce::Justification::centred, false);
}

void EnvelopeEditor::mouseDown(const juce::MouseEvent& e) {
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  drag_ = -1;
  float best = 14.0f;
  for (int i = 0; i < 6; ++i) {
    if (i == 4) continue;
    const float d = p[static_cast<size_t>(i)].getDistanceFrom(e.position);
    if (d < best) best = d, drag_ = i;
  }
  if (drag_ < 0) return;
  start_ = e.position;
  const int lx = drag_ == 0 ? 0 : drag_ == 1 ? 1 : drag_ == 2 ? 2 : drag_ == 3 ? 3 : 5;
  startNx_ = links_[static_cast<size_t>(lx)]->norm();
  startNy_ = links_[4]->norm();
  links_[static_cast<size_t>(lx)]->begin();
  if (drag_ == 3) links_[4]->begin();
  if (ctx_.select) ctx_.select(paramsOf(env_)[static_cast<size_t>(lx)]);
  repaint();
}

void EnvelopeEditor::mouseDrag(const juce::MouseEvent& e) {
  if (drag_ < 0) return;
  const auto a = plotArea();
  const float seg = a.getWidth() / 5.6f * (drag_ == 0 || drag_ == 2 ? 0.6f : 1.0f);
  const float fine = e.mods.isShiftDown() ? 0.1f : 1.0f;
  const int lx = drag_ == 0 ? 0 : drag_ == 1 ? 1 : drag_ == 2 ? 2 : drag_ == 3 ? 3 : 5;
  auto& L = *links_[static_cast<size_t>(lx)];
  L.during(L.fromNorm(startNx_ + (e.position.x - start_.x) / seg * fine));
  if (drag_ == 3) links_[4]->during(links_[4]->fromNorm(startNy_ - (e.position.y - start_.y) / a.getHeight() * fine));
}

void EnvelopeEditor::mouseUp(const juce::MouseEvent&) { closeGesture(); }

// ================================================================ PointCurveEditor
PointCurveEditor::PointCurveEditor(juce::String title, juce::Colour accent, bool bipolarY) : title_(std::move(title)), accent_(accent), bipolar_(bipolarY) {
  setTitle(title_);
  setTooltip(juce::String::fromUTF8("Drag a point; double-click: add (empty area) or remove (on a point); committed on release (not recorded in Undo)"));
  // R2-D (D-07, EC-31) : équivalent clavier
  setWantsKeyboardFocus(true);
  setHelpText(juce::String::fromUTF8("Left / Right: select a point. Up / Down: value, 1 % steps (Shift: 10 %). Cmd or Ctrl + Left / Right: position, 1 % steps. "
                                     "Insert or +: add a point after the selected one. Delete or Backspace: remove the selected point."));
  describeSelection();
}

void PointCurveEditor::describeSelection() {
  sel_ = juce::jlimit(0, n_ - 1, sel_);
  setDescription("Point " + juce::String(sel_ + 1) + " of " + juce::String(n_) + ": position " + juce::String(x_[static_cast<size_t>(sel_)], 2) + ", value " +
                 juce::String(y_[static_cast<size_t>(sel_)], 2) + (selectedCount() > 1 ? ". " + juce::String(selectedCount()) + " points selected" : juce::String()));
}

void PointCurveEditor::commit() {
  describeSelection();
  if (onCommit) onCommit(n_, x_.data(), y_.data());
  repaint();
}

bool PointCurveEditor::keyPressed(const juce::KeyPress& key) {
  if (drag_ >= 0) return false;
  sel_ = juce::jlimit(0, n_ - 1, sel_);
  const auto s = static_cast<size_t>(sel_);
  const bool cmd = key.getModifiers().isCommandDown() || key.getModifiers().isCtrlDown();
  const int code = key.getKeyCode();
  // R2-E (E-08) : retournements, sélection de tous les points, déplacement du groupe
  if (cmd && (code == 'a' || code == 'A')) {
    selectAll();
    return true;
  }
  if (!cmd && (code == 'v' || code == 'V')) {
    flip(true);
    return true;
  }
  if (!cmd && (code == 'h' || code == 'H')) {
    flip(false);
    return true;
  }
  if (code == juce::KeyPress::escapeKey && selectedCount() > 0) {
    clearMultiSelection();
    return true;
  }
  if (selectedCount() > 1) {
    const float big = key.getModifiers().isShiftDown() ? 0.10f : 0.01f;
    const bool arrowY = code == juce::KeyPress::upKey || code == juce::KeyPress::downKey;
    const bool arrowX = cmd && (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey);
    if (arrowY || arrowX) {
      x0_ = x_;
      y0_ = y_;
      const auto before = std::make_pair(x_, y_);
      if (arrowY) moveGroup(0.0f, (bipolar_ ? 2.0f : 1.0f) * big * (code == juce::KeyPress::upKey ? 1.0f : -1.0f));
      else moveGroup(0.01f * (code == juce::KeyPress::rightKey ? 1.0f : -1.0f), 0.0f);
      if (before.first != x_ || before.second != y_) commit();
      return true;
    }
  }
  if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) {
    const int dir = code == juce::KeyPress::leftKey ? -1 : 1;
    if (!cmd) {  // sélection du point précédent / suivant
      const int to = juce::jlimit(0, n_ - 1, sel_ + dir);
      if (to != sel_) {
        sel_ = to;
        describeSelection();
        repaint();
      }
      return true;
    }
    if (sel_ == 0 || sel_ == n_ - 1) return true;  // extrémités fixes en x
    const float x = juce::jlimit(x_[s - 1] + 0.01f, x_[s + 1] - 0.01f, x_[s] + 0.01f * static_cast<float>(dir));
    if (std::abs(x - x_[s]) > 1.0e-6f) {
      x_[s] = x;
      commit();
    }
    return true;
  }
  if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey) {
    const float span = bipolar_ ? 2.0f : 1.0f, lo = bipolar_ ? -1.0f : 0.0f;
    const float step = span * (key.getModifiers().isShiftDown() ? 0.10f : 0.01f) * (code == juce::KeyPress::upKey ? 1.0f : -1.0f);
    const float y = juce::jlimit(lo, 1.0f, y_[s] + step);
    if (std::abs(y - y_[s]) > 1.0e-6f) {
      y_[s] = y;
      commit();
    }
    return true;
  }
  if (code == juce::KeyPress::insertKey || key.getTextCharacter() == '+') {
    if (n_ >= 8) return true;
    const int a = sel_ < n_ - 1 ? sel_ : sel_ - 1;  // nouveau point entre a et a + 1
    const auto ia = static_cast<size_t>(a);
    if (x_[ia + 1] - x_[ia] < 0.02f) return true;  // pas la place (écart minimal de 0,01 de chaque côté)
    const float nx = 0.5f * (x_[ia] + x_[ia + 1]), ny = 0.5f * (y_[ia] + y_[ia + 1]);
    for (int k = n_; k > a + 1; --k) x_[static_cast<size_t>(k)] = x_[static_cast<size_t>(k - 1)], y_[static_cast<size_t>(k)] = y_[static_cast<size_t>(k - 1)];
    x_[ia + 1] = nx;
    y_[ia + 1] = ny;
    ++n_;
    sel_ = a + 1;
    commit();
    return true;
  }
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) {
    if (sel_ == 0 || sel_ == n_ - 1 || n_ <= 2) return true;  // extrémités non retirables
    for (int k = sel_; k < n_ - 1; ++k) x_[static_cast<size_t>(k)] = x_[static_cast<size_t>(k + 1)], y_[static_cast<size_t>(k)] = y_[static_cast<size_t>(k + 1)];
    --n_;
    commit();
    return true;
  }
  return false;
}

void PointCurveEditor::setPoints(int n, const float* x, const float* y) {
  if (drag_ >= 0) return;
  if (juce::jlimit(2, 8, n) != n_) multi_.fill(false);
  n_ = juce::jlimit(2, 8, n);
  for (int i = 0; i < n_; ++i) x_[static_cast<size_t>(i)] = x[i], y_[static_cast<size_t>(i)] = y[i];
  describeSelection();
  repaint();
}

juce::Point<float> PointCurveEditor::toScreen(float x, float y) const {
  const auto a = area();
  const float ny = bipolar_ ? (y + 1.0f) * 0.5f : y;
  return {a.getX() + x * a.getWidth(), a.getBottom() - ny * a.getHeight()};
}

void PointCurveEditor::paint(juce::Graphics& g) {
  auto r = getLocalBounds().toFloat().reduced(1.0f);
  if (plain_) {  // R2-M (M-2) : verre simple, même zone d'édition
    g.setColour(day::active(*this) ? day::smoke : tok::glass);
    g.fillRoundedRectangle(r.reduced(-0.5f), tok::radiusSmall);
    g.setColour(tok::glassEdge);
    g.drawRoundedRectangle(r.reduced(-0.5f), tok::radiusSmall, 1.0f);
    g.setColour(accent_);
    g.setFont(uiFont(tok::fontMicro, true));
    g.drawText("CUSTOM", r.reduced(5.0f, 2.0f).removeFromTop(12.0f), juce::Justification::centredRight, false);
  } else {  // monture Cybernetic HUD R1 à géométrie conservée (DB2-05) : points, gestes et zone d'édition inchangés
    sbd::r2::HudMount m;
    m.day = day::active(*this);
    m.domain = sbd::r2::Domain::Mod;
    m.title = title_;
    m.source = juce::String(n_) + " points";
    m.natures = {sbd::r2::HudNature::Base};
    sbd::r2::paintHudBezel(g, getLocalBounds(), m, &mount_);
  }
  const auto a = area();
  g.setColour(tok::glassEdge.withAlpha(0.35f));  // E-08 : grille 8 x 8 (repère d'Alt + glisser)
  for (int k = 1; k < kGrid; ++k) {
    g.drawVerticalLine(juce::roundToInt(a.getX() + a.getWidth() * static_cast<float>(k) / kGrid), a.getY(), a.getBottom());
    g.drawHorizontalLine(juce::roundToInt(a.getY() + a.getHeight() * static_cast<float>(k) / kGrid), a.getX(), a.getRight());
  }
  g.setColour(tok::glassEdge);
  if (bipolar_) g.drawHorizontalLine(static_cast<int>(a.getCentreY()), a.getX(), a.getRight());
  juce::Path p;
  for (int i = 0; i < n_; ++i) {
    const auto q = toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]);
    i == 0 ? p.startNewSubPath(q) : p.lineTo(q);
  }
  g.setColour(accent_);
  g.strokePath(p, juce::PathStrokeType(2.0f));
  for (int i = 0; i < n_; ++i) {
    const auto q = toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]);
    g.setColour(i == drag_ ? tok::text : accent_);
    g.fillEllipse(q.x - 4.0f, q.y - 4.0f, 8.0f, 8.0f);
    if (multi_[static_cast<size_t>(i)]) {  // E-08 : point de la sélection multiple
      g.setColour(tok::text);
      g.drawRect(juce::Rectangle<float>(q.x - 6.0f, q.y - 6.0f, 12.0f, 12.0f), 1.0f);
    }
    if (sbd::ui::focusShown(*this, false) && i == sel_) {  // point sélectionné au clavier (EC-31, proposé)
      g.setColour(tok::focus);
      g.drawEllipse(q.x - 6.5f, q.y - 6.5f, 13.0f, 13.0f, 1.5f);
    }
  }
  if (banding_) {  // E-08 : cadre de sélection
    const juce::Rectangle<float> band(bandStart_, bandEnd_);
    g.setColour(tok::text.withAlpha(0.10f));
    g.fillRect(band);
    g.setColour(tok::text.withAlpha(0.6f));
    g.drawRect(band, 1.0f);
  }
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.5f), tok::radiusSmall, 1.0f);
  }
}

int PointCurveEditor::selectedCount() const {
  int c = 0;
  for (int i = 0; i < n_; ++i) c += multi_[static_cast<size_t>(i)] ? 1 : 0;
  return c;
}
void PointCurveEditor::selectAll() {
  for (int i = 0; i < 8; ++i) multi_[static_cast<size_t>(i)] = i < n_;
  describeSelection();
  repaint();
}
void PointCurveEditor::clearMultiSelection() {
  multi_.fill(false);
  describeSelection();
  repaint();
}
void PointCurveEditor::flip(bool vertical) {
  if (drag_ >= 0) return;
  if (vertical) {
    for (int i = 0; i < n_; ++i) y_[static_cast<size_t>(i)] = bipolar_ ? -y_[static_cast<size_t>(i)] : 1.0f - y_[static_cast<size_t>(i)];
  } else {
    for (int i = 0; i < n_ / 2; ++i) {
      std::swap(x_[static_cast<size_t>(i)], x_[static_cast<size_t>(n_ - 1 - i)]);
      std::swap(y_[static_cast<size_t>(i)], y_[static_cast<size_t>(n_ - 1 - i)]);
      std::swap(multi_[static_cast<size_t>(i)], multi_[static_cast<size_t>(n_ - 1 - i)]);
    }
    for (int i = 0; i < n_; ++i) x_[static_cast<size_t>(i)] = 1.0f - x_[static_cast<size_t>(i)];
    x_[0] = 0.0f;
    x_[static_cast<size_t>(n_ - 1)] = 1.0f;
    sel_ = n_ - 1 - sel_;
  }
  commit();
}
juce::PopupMenu PointCurveEditor::contextMenu() {
  juce::PopupMenu m;
  m.addItem(1, "Flip Vertical");
  m.addItem(2, "Flip Horizontal");
  m.addSeparator();
  m.addItem(3, "Select All Points");
  return m;
}
// écart commun appliqué depuis les positions de départ (x0_, y0_) ; butées communes : aucun point sélectionné ne passe à
// moins de 0,01 d'un voisin non sélectionné, les extrémités ne bougent pas en x, les valeurs restent dans leur plage
void PointCurveEditor::moveGroup(float dx, float dy) {
  const float lo = bipolar_ ? -1.0f : 0.0f;
  float dxMin = -1.0f, dxMax = 1.0f, dyMin = -2.0f, dyMax = 2.0f;
  for (int i = 0; i < n_; ++i) {
    const auto s = static_cast<size_t>(i);
    if (!multi_[s]) continue;
    dyMin = std::max(dyMin, lo - y0_[s]);
    dyMax = std::min(dyMax, 1.0f - y0_[s]);
    if (i == 0 || i == n_ - 1) continue;
    const bool leftFixed = !multi_[s - 1] || i - 1 == 0, rightFixed = !multi_[s + 1] || i + 1 == n_ - 1;
    if (leftFixed) dxMin = std::max(dxMin, x0_[s - 1] + 0.01f - x0_[s]);
    if (rightFixed) dxMax = std::min(dxMax, x0_[s + 1] - 0.01f - x0_[s]);
  }
  dx = dxMin <= dxMax ? juce::jlimit(dxMin, dxMax, dx) : 0.0f;
  dy = dyMin <= dyMax ? juce::jlimit(dyMin, dyMax, dy) : 0.0f;
  for (int i = 0; i < n_; ++i) {
    const auto s = static_cast<size_t>(i);
    if (!multi_[s]) continue;
    y_[s] = y0_[s] + dy;
    if (i != 0 && i != n_ - 1) x_[s] = x0_[s] + dx;
  }
}

void PointCurveEditor::mouseDown(const juce::MouseEvent& e) {
  if (e.mods.isPopupMenu()) {  // E-08 : menu du graphe (convention Serum)
    juce::Component::SafePointer<PointCurveEditor> self(this);
    contextMenu().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this), [self](int id) {
      if (self == nullptr) return;
      if (id == 1) self->flip(true);
      else if (id == 2) self->flip(false);
      else if (id == 3) self->selectAll();
    });
    return;
  }
  drag_ = -1;
  moved_ = false;
  float best = 12.0f;
  for (int i = 0; i < n_; ++i) {
    const float d = toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]).getDistanceFrom(e.position);
    if (d < best) best = d, drag_ = i;
  }
  if (drag_ >= 0) {
    sel_ = drag_;
    if (!multi_[static_cast<size_t>(drag_)]) multi_.fill(false);  // un point hors sélection : geste sur ce seul point
    dragStart_ = e.position;
    x0_ = x_;
    y0_ = y_;
    describeSelection();
  } else {  // dans le vide : cadre de sélection (un simple clic vide la sélection)
    multi_.fill(false);
    banding_ = true;
    bandStart_ = bandEnd_ = e.position;
    describeSelection();
    repaint();
  }
}

void PointCurveEditor::mouseDrag(const juce::MouseEvent& e) {
  if (banding_) {
    bandEnd_ = e.position;
    const juce::Rectangle<float> band(bandStart_, bandEnd_);
    for (int i = 0; i < n_; ++i) multi_[static_cast<size_t>(i)] = band.contains(toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]));
    repaint();
    return;
  }
  if (drag_ < 0) return;
  moved_ = true;
  const auto a = area();
  const auto i = static_cast<size_t>(drag_);
  float x = (e.position.x - a.getX()) / a.getWidth();
  float ny = (a.getBottom() - e.position.y) / a.getHeight();
  ny = juce::jlimit(0.0f, 1.0f, ny);
  if (e.mods.isAltDown()) {  // E-08 : Alt = calé sur la grille 8 x 8 (convention Serum)
    ny = std::round(ny * kGrid) / kGrid;
    if (selectedCount() <= 1 && drag_ > 0 && drag_ < n_ - 1) {
      // ligne de grille la plus proche strictement entre les voisins ; s'il n'y en a aucune, la butée habituelle s'applique
      float bestX = -1.0f;
      for (int k = 0; k <= kGrid; ++k) {
        const float gx = static_cast<float>(k) / kGrid;
        if (gx > x_[i - 1] + 0.01f - 1.0e-6f && gx < x_[i + 1] - 0.01f + 1.0e-6f && (bestX < 0.0f || std::abs(gx - x) < std::abs(bestX - x))) bestX = gx;
      }
      if (bestX >= 0.0f) x = bestX;
    } else {
      x = std::round(x * kGrid) / kGrid;
    }
  }
  if (selectedCount() > 1) {  // glisser de groupe : écart du point saisi appliqué à toute la sélection
    const float tx = drag_ == 0 || drag_ == n_ - 1 ? x0_[i] : x;
    moveGroup(tx - x0_[i], (bipolar_ ? ny * 2.0f - 1.0f : ny) - y0_[i]);
    repaint();
    return;
  }
  // extrémités fixes en x ; points intérieurs strictement entre leurs voisins (x croissants)
  if (drag_ == 0) x = 0.0f;
  else if (drag_ == n_ - 1) x = 1.0f;
  else x = juce::jlimit(x_[i - 1] + 0.01f, x_[i + 1] - 0.01f, x);
  x_[i] = x;
  y_[i] = bipolar_ ? ny * 2.0f - 1.0f : ny;
  repaint();
}

void PointCurveEditor::mouseUp(const juce::MouseEvent&) {
  if (banding_) {  // fin du cadre : sélection seule, aucune validation
    banding_ = false;
    describeSelection();
    repaint();
    return;
  }
  if (drag_ < 0) return;
  drag_ = -1;
  describeSelection();
  if (onCommit) onCommit(n_, x_.data(), y_.data());
  repaint();
}

void PointCurveEditor::mouseDoubleClick(const juce::MouseEvent& e) {
  for (int i = 1; i < n_ - 1; ++i)
    if (toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]).getDistanceFrom(e.position) < 10.0f) {
      for (int k = i; k < n_ - 1; ++k) x_[static_cast<size_t>(k)] = x_[static_cast<size_t>(k + 1)], y_[static_cast<size_t>(k)] = y_[static_cast<size_t>(k + 1)];
      --n_;
      if (onCommit) onCommit(n_, x_.data(), y_.data());
      repaint();
      return;
    }
  if (n_ >= 8) return;
  const auto a = area();
  const float x = juce::jlimit(0.01f, 0.99f, (e.position.x - a.getX()) / a.getWidth());
  float ny = juce::jlimit(0.0f, 1.0f, (a.getBottom() - e.position.y) / a.getHeight());
  int at = 1;
  while (at < n_ && x_[static_cast<size_t>(at)] < x) ++at;
  if (x - x_[static_cast<size_t>(at - 1)] < 0.01f || x_[static_cast<size_t>(at)] - x < 0.01f) return;
  for (int k = n_; k > at; --k) x_[static_cast<size_t>(k)] = x_[static_cast<size_t>(k - 1)], y_[static_cast<size_t>(k)] = y_[static_cast<size_t>(k - 1)];
  x_[static_cast<size_t>(at)] = x;
  y_[static_cast<size_t>(at)] = bipolar_ ? ny * 2.0f - 1.0f : ny;
  ++n_;
  if (onCommit) onCommit(n_, x_.data(), y_.data());
  repaint();
}

}  // namespace sbd::ui
