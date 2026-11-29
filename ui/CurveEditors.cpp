#include "CurveEditors.h"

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

void EnvelopeEditor::geometry(std::array<juce::Point<float>, 6>& p) const {
  auto a = getLocalBounds().toFloat().reduced(10.0f).withTrimmedTop(14.0f);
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
  static const char* names[5] = {"AMP", "WT", "FM", "AUX1", "AUX2"};
  {  // monture Cybernetic HUD R1 à géométrie conservée (DB2-05) : poignées, gestes et zone d'édition inchangés
    sbd::r2::HudMount m;
    m.domain = sbd::r2::Domain::Mod;
    m.title = juce::String("ENVELOPE ") + names[env_];
    m.source = juce::String::fromUTF8("DAHDSR (positions = parameter range)");
    m.natures = {sbd::r2::HudNature::Base};
    sbd::r2::paintHudBezel(g, getLocalBounds(), m, &mount_);
  }
  std::array<juce::Point<float>, 6> p;
  geometry(p);
  auto a = getLocalBounds().toFloat().reduced(10.0f).withTrimmedTop(14.0f);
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
  static const char* hn[6] = {"D", "A", "H", "D/S", "", "R"};
  for (int i = 0; i < 6; ++i) {
    if (i == 4) continue;
    g.setColour(drag_ == i ? tok::text : tok::mod);
    g.fillEllipse(p[static_cast<size_t>(i)].x - 4.5f, p[static_cast<size_t>(i)].y - 4.5f, 9.0f, 9.0f);
    g.setColour(tok::textDim);
    g.setFont(numFont(9.5f));
    g.drawText(hn[i], juce::Rectangle<float>(p[static_cast<size_t>(i)].x - 14.0f, p[static_cast<size_t>(i)].y - 18.0f, 28.0f, 12.0f), juce::Justification::centred, false);
  }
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
  const auto a = getLocalBounds().toFloat().reduced(10.0f).withTrimmedTop(14.0f);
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
                 juce::String(y_[static_cast<size_t>(sel_)], 2));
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
  {  // monture Cybernetic HUD R1 à géométrie conservée (DB2-05) : points, gestes et zone d'édition inchangés
    sbd::r2::HudMount m;
    m.domain = sbd::r2::Domain::Mod;
    m.title = title_;
    m.source = juce::String(n_) + " points";
    m.natures = {sbd::r2::HudNature::Base};
    sbd::r2::paintHudBezel(g, getLocalBounds(), m, &mount_);
  }
  const auto a = area();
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
    if (hasKeyboardFocus(false) && i == sel_) {  // point sélectionné au clavier (EC-31, proposé)
      g.setColour(tok::focus);
      g.drawEllipse(q.x - 6.5f, q.y - 6.5f, 13.0f, 13.0f, 1.5f);
    }
  }
  if (hasKeyboardFocus(false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.5f), tok::radiusSmall, 1.0f);
  }
}

void PointCurveEditor::mouseDown(const juce::MouseEvent& e) {
  drag_ = -1;
  float best = 12.0f;
  for (int i = 0; i < n_; ++i) {
    const float d = toScreen(x_[static_cast<size_t>(i)], y_[static_cast<size_t>(i)]).getDistanceFrom(e.position);
    if (d < best) best = d, drag_ = i;
  }
  if (drag_ >= 0) {
    sel_ = drag_;
    describeSelection();
  }
}

void PointCurveEditor::mouseDrag(const juce::MouseEvent& e) {
  if (drag_ < 0) return;
  const auto a = area();
  const auto i = static_cast<size_t>(drag_);
  float x = (e.position.x - a.getX()) / a.getWidth();
  float ny = (a.getBottom() - e.position.y) / a.getHeight();
  ny = juce::jlimit(0.0f, 1.0f, ny);
  // extrémités fixes en x ; points intérieurs strictement entre leurs voisins (x croissants)
  if (drag_ == 0) x = 0.0f;
  else if (drag_ == n_ - 1) x = 1.0f;
  else x = juce::jlimit(x_[i - 1] + 0.01f, x_[i + 1] - 0.01f, x);
  x_[i] = x;
  y_[i] = bipolar_ ? ny * 2.0f - 1.0f : ny;
  repaint();
}

void PointCurveEditor::mouseUp(const juce::MouseEvent&) {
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
