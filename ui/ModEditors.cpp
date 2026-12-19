#include "ui/day/DayStyle.h"
#include "ModEditors.h"

#include <algorithm>
#include <cmath>

#include "DisplayPrefs.h"
#include "dsp/ModSources.h"

namespace sbd::ui {

namespace {
constexpr int kSimSteps = 2048;       // pas de simulation du moteur sur la fenêtre affichée
constexpr float kHandleHit = 9.0f;    // rayon de prise d'un point
constexpr float kCurveDragPx = 10.0f;  // course verticale qui choisit Linear / Exponential
const char* const kEnvNames[5] = {"AMP", "ENV 1", "ENV 2", "ENV 3", "ENV 4"};

ParamId curveOf(int e) {
  return e == 0 ? ParamId::AmpCurve : static_cast<ParamId>(idx(ParamId::EnvWtCurve) + (e - 1) * (idx(ParamId::EnvFmDelay) - idx(ParamId::EnvWtDelay)));
}
ParamId loopOf(int e) {
  return e == 0 ? ParamId::Count : static_cast<ParamId>(idx(ParamId::EnvWtLoop) + (e - 1) * (idx(ParamId::EnvFmDelay) - idx(ParamId::EnvWtDelay)));
}
ParamId syncOf(int e) {
  return e == 0 ? ParamId::AmpSync : static_cast<ParamId>(idx(ParamId::EnvWtSync) + (e - 1) * (idx(ParamId::EnvFmSync) - idx(ParamId::EnvWtSync)));
}

void paintScreen(juce::Graphics& g, juce::Rectangle<float> b, bool daytime) {
  g.setColour(daytime ? day::smoke : tok::glass);
  g.fillRoundedRectangle(b.reduced(0.5f), tok::radiusSmall);
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(b.reduced(0.5f), tok::radiusSmall, 1.0f);
}

// valeurs d'illustration des formes aléatoires (aucun tirage : l'aperçu montre le principe, pas le tirage du moteur)
constexpr float kRandomIllustration[8] = {0.6f, -0.3f, 0.9f, -0.8f, 0.2f, -0.55f, 0.75f, -0.1f};
}  // namespace

// ================================================================ CurveHandle (MM-3)
CurveHandle::CurveHandle(UiContext& ctx, ParamId id) : BoundControl(ctx), id_(id), link_(ctx.proc, id, [this] { repaint(); }) {
  setTitle(paramSpec(id).name);
  setTooltip(juce::String(paramSpec(id).name) + juce::String::fromUTF8(": drag up or down to bend the segment; double-click: straight."));
}

CurveHandle::~CurveHandle() {
  if (dragging_) link_.end();
}

juce::String CurveHandle::valueText() const {
  const int pct = juce::roundToInt(shownBase() * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}

void CurveHandle::paint(juce::Graphics& g) {
  const auto c = getLocalBounds().toFloat().getCentre();
  const float r = hover_ || dragging_ ? 5.5f : 4.5f;
  juce::Path d;  // losange : se distingue des points de temps et de niveau (ronds)
  d.addQuadrilateral(c.x, c.y - r, c.x + r, c.y, c.x, c.y + r, c.x - r, c.y);
  g.setColour(hover_ || dragging_ ? tok::mod : tok::glass);
  g.fillPath(d);
  g.setColour(tok::mod);
  g.strokePath(d, juce::PathStrokeType(1.2f));
}

bool CurveHandle::hitTest(int x, int y) {
  if (auto* ed = dynamic_cast<TimeEnvelopeEditor*>(getParentComponent()))
    if (ed->pointAt(juce::Point<float>(static_cast<float>(x + getX()), static_cast<float>(y + getY())))) return false;
  return juce::Component::hitTest(x, y);
}

void CurveHandle::mouseEnter(const juce::MouseEvent&) {
  hover_ = true;
  repaint();
}

void CurveHandle::mouseExit(const juce::MouseEvent&) {
  hover_ = false;
  repaint();
}

void CurveHandle::mouseDown(const juce::MouseEvent& e) {
  if (e.getNumberOfClicks() > 1) return;  // double-clic : mouseDoubleClick (une seule transaction)
  if (ctx_.select) ctx_.select(id_);
  startValue_ = link_.base();
  startY_ = e.position.y + static_cast<float>(getY());  // coordonnées du parent : la poignée suit le tracé pendant le geste
  dragging_ = true;
  link_.begin();
  repaint();
}

void CurveHandle::mouseDrag(const juce::MouseEvent& e) {
  if (!dragging_) return;
  const float y = e.position.y + static_cast<float>(getY());
  const float fine = e.mods.isShiftDown() ? 5.0f : 1.0f;
  link_.during(juce::jlimit(-1.0f, 1.0f, startValue_ + (startY_ - y) / (kPxPerUnit * fine)));
}

void CurveHandle::mouseUp(const juce::MouseEvent&) {
  if (!dragging_) return;
  dragging_ = false;
  link_.end();
  repaint();
}

void CurveHandle::mouseDoubleClick(const juce::MouseEvent&) {
  if (dragging_) {
    dragging_ = false;
    link_.end();
  }
  if (link_.base() != 0.0f) link_.complete(0.0f);
  repaint();
}

std::unique_ptr<juce::AccessibilityHandler> CurveHandle::createAccessibilityHandler() {
  struct Value : juce::AccessibilityValueInterface {
    explicit Value(CurveHandle& h) : h_(h) {}
    bool isReadOnly() const override { return false; }
    double getCurrentValue() const override { return h_.shownBase(); }
    void setValue(double v) override { h_.userSet(static_cast<float>(v)); }
    juce::String getCurrentValueAsString() const override { return h_.valueText(); }
    void setValueAsString(const juce::String& t) override {  // « +25 % », « −50 », « 0 »
      const auto clean = t.replace(juce::String::fromUTF8("\xe2\x88\x92"), "-").removeCharacters("%+ ");
      if (clean.containsOnly("-0123456789.") && clean.isNotEmpty()) h_.userSet(clean.getFloatValue() / 100.0f);
    }
    AccessibleValueRange getRange() const override { return {{-1.0, 1.0}, 0.01}; }
    CurveHandle& h_;
  };
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::slider, juce::AccessibilityActions(),
                                                      juce::AccessibilityHandler::Interfaces{std::make_unique<Value>(*this)});
}

// ================================================================ TimeEnvelopeEditor
TimeEnvelopeEditor::TimeEnvelopeEditor(UiContext& ctx) : ctx_(ctx) {
  setEnvelope(0);
  for (auto* b : {&zoomOut_, &zoomIn_, &fit_}) addAndMakeVisible(*b);
  zoomOut_.setTitle("Zoom out envelope");
  zoomIn_.setTitle("Zoom in envelope");
  fit_.setTitle("Fit envelope once");
  zoomOut_.onClick = [this] { setWindow(window() * 1.25); };
  zoomIn_.onClick = [this] { setWindow(window() / 1.25); };
  fit_.onClick = [this] { resetWindow(); };
  setTooltip(juce::String::fromUTF8("Real-time envelope. Drag a point: time and level (host gesture, one Undo per gesture). "
                                    "Drag a segment up or down: Linear / Exponential. Mouse wheel: zoom; double-click: fit."));
}

TimeEnvelopeEditor::~TimeEnvelopeEditor() { closeGesture(); }

void TimeEnvelopeEditor::visibilityChanged() {
  if (!isVisible()) closeGesture();
}

void TimeEnvelopeEditor::setEnvelope(int k) {
  closeGesture();
  env_ = juce::jlimit(0, 4, k);
  const auto ids = EnvelopeEditor::paramsOf(env_);
  // tout changement de la forme (temps, niveaux, LIN / EXP, rythme, boucle) replace aussi les poignées de courbure MM-3 :
  // sans cela, un point déplacé à la souris (fenêtre figée pendant le geste) les laissait hors du tracé (essai du 4 déc.)
  const auto shapeChanged = [this] {
    layoutHandles();
    repaint();
  };
  for (size_t i = 0; i < 6; ++i) links_[i] = std::make_unique<ParamLink>(ctx_.proc, ids[i], shapeChanged);
  curve_ = std::make_unique<ParamLink>(ctx_.proc, curveOf(env_), shapeChanged);
  sync_ = std::make_unique<ParamLink>(ctx_.proc, syncOf(env_), shapeChanged);
  loop_ = env_ == 0 ? nullptr : std::make_unique<ParamLink>(ctx_.proc, loopOf(env_), shapeChanged);
  // MM-3 : courbures (attaque, décroissance, relâchement : trois paramètres consécutifs par enveloppe) et leurs poignées
  for (size_t k = 0; k < 3; ++k) {
    const auto id = static_cast<ParamId>(idx(ParamId::AmpAttackCurve) + 3 * env_ + static_cast<int>(k));
    bend_[k] = std::make_unique<ParamLink>(ctx_.proc, id, [this] {
      layoutHandles();
      repaint();
    });
    if (bendHandles_[k] != nullptr) removeChildComponent(bendHandles_[k].get());
    bendHandles_[k] = std::make_unique<CurveHandle>(ctx_, id);
    addAndMakeVisible(*bendHandles_[k]);
  }
  layoutHandles();
  setTitle(juce::String("Envelope editor ") + kEnvNames[env_] + " (real time)");  // titre accessible : opération « Envelope editor » (M-1)
  repaint();
}

void TimeEnvelopeEditor::closeGesture() {
  if (drag_ == Drag::Handle && handle_ >= 0) {
    const int li = handle_;
    drag_ = Drag::None;  // avant les fins : une fin ne doit pas pouvoir rouvrir ce chemin
    links_[static_cast<size_t>(li)]->end();
    if (li == 3) links_[4]->end();
  }
  drag_ = Drag::None;
  handle_ = segment_ = -1;
  layoutHandles();  // fin de geste : la fenêtre figée pendant le geste redevient automatique, les poignées la suivent
  repaint();
}

TimeEnvelopeEditor::Shape TimeEnvelopeEditor::shapeFor(double w) const {
  Shape s;
  s.delay = std::max(0.0, static_cast<double>(links_[0]->base()));
  s.attack = static_cast<double>(links_[1]->base());
  s.hold = std::max(0.0, static_cast<double>(links_[2]->base()));
  s.decay = static_cast<double>(links_[3]->base());
  s.sustain = juce::jlimit(0.0, 1.0, static_cast<double>(links_[4]->base()));
  s.release = static_cast<double>(links_[5]->base());
  s.exp = curve_->base() >= 0.5f;
  for (size_t k = 0; k < 3; ++k) s.bend[k] = bend_[k] != nullptr ? static_cast<double>(bend_[k]->base()) : 0.0;
  s.sync = sync_->base() >= 0.5f;
  s.loop = loop_ != nullptr && loop_->base() >= 0.5f;
  finishTimes(s, w);
  return s;
}

void TimeEnvelopeEditor::finishTimes(Shape& s, double w) {
  s.t[0] = s.delay;
  s.t[1] = s.t[0] + (s.exp ? s.attack * std::log(6.0) / 2.0 : s.attack);  // Exponential : 1,2 - 1,2 e^(-2t/A) atteint 1
  s.t[2] = s.t[1] + s.hold;
  s.t[3] = s.t[2] + (s.exp ? s.decay : (1.0 - s.sustain) * s.decay);
  s.t[4] = s.t[3] + 0.25 * w;
  s.t[5] = s.t[4] + (s.exp ? s.release : s.sustain * s.release);
}

// Q-7 (ENV-EFF-01) : la télémétrie publie la valeur Effective de chaque destination modulée ; seuls les réglages
// modulés prennent leur valeur Effective, les autres gardent la Base ; REACTIVE coupé : aucune courbe jouée (G-03a)
void TimeEnvelopeEditor::tick() {
  if (links_[0] == nullptr) return;
  auto& t = ctx_.proc.telemetry();
  const bool reactive = DisplayPrefs::reactive();
  const auto ids = EnvelopeEditor::paramsOf(env_);
  std::array<double, 9> v{};
  bool any = false;
  const auto read = [&](ParamId id, double base) {
    const auto i = static_cast<size_t>(idx(id));
    const bool m = reactive && t.modulated[i].load(std::memory_order_relaxed) != 0;
    any = any || m;
    return m ? static_cast<double>(t.effective[i].load(std::memory_order_relaxed)) : base;
  };
  for (size_t i = 0; i < 6; ++i) v[i] = read(ids[i], static_cast<double>(links_[i]->base()));
  for (size_t k = 0; k < 3; ++k) {
    const auto id = static_cast<ParamId>(idx(ParamId::AmpAttackCurve) + 3 * env_ + static_cast<int>(k));
    v[6 + k] = read(id, bend_[k] != nullptr ? static_cast<double>(bend_[k]->base()) : 0.0);
  }
  bool changed = any != effShown_;
  if (any)
    for (size_t j = 0; j < v.size() && !changed; ++j) changed = std::abs(v[j] - effVals_[j]) > 1e-4 * std::max(1.0, std::abs(v[j]));
  effVals_ = v;
  if (changed) {
    effShown_ = any;
    ++effRepaints_;
    repaint();
  }
  // Q-9 : tête de lecture sur la courbe réglée. Étape publiée (Envelope::Stage : 1 délai, 2 attaque, 3 maintien,
  // 4 décroissance, 5 sustain, 6 relâchement) et temps passé (secondes, converti en noires si synchronisée) ; le point
  // part du début de l'étape sur la courbe réglée et s'arrête à sa fin (sustain : au trait de note relâchée)
  const auto e = static_cast<size_t>(env_);
  const int st = reactive ? static_cast<int>(t.envStage[e].load(std::memory_order_relaxed)) : 0;
  bool show = st >= 1 && st <= 6;
  juce::Point<float> pt;
  double tt = 0.0;
  if (show) {
    const double w = window();
    const auto s = shapeFor(w);
    double el = static_cast<double>(t.envStageTime[e].load(std::memory_order_relaxed));
    if (s.sync) el *= static_cast<double>(t.envBpm.load(std::memory_order_relaxed)) / 60.0;
    static constexpr int kFrom[7] = {0, -1, 0, 1, 2, 3, 4};  // indice de s.t au début de l'étape (-1 : origine)
    const double t0 = kFrom[st] < 0 ? 0.0 : s.t[static_cast<size_t>(kFrom[st])];
    const double t1 = std::max(t0, s.t[static_cast<size_t>(kFrom[st] + 1)]);
    tt = std::min(t0 + std::max(0.0, el), t1);
    const auto lv = simulate(s, w, kSimSteps);
    const auto j = static_cast<size_t>(juce::jlimit(0, kSimSteps, static_cast<int>(std::lround(tt / w * kSimSteps))));
    pt = {timeToX(tt), levelToY(lv[j])};
    show = tt <= w;  // au-delà de la fenêtre affichée : pas de point
  }
  if (show != playShown_ || (show && pt.getDistanceFrom(playPt_) > 0.25f)) {
    playShown_ = show;
    playPt_ = pt;
    playT_ = tt;
    ++playRepaints_;
    repaint();
  }
}

TimeEnvelopeEditor::Shape TimeEnvelopeEditor::effectiveShape() const {
  const double w = window();
  auto s = shapeFor(w);
  if (!effShown_) return s;
  s.delay = std::max(0.0, effVals_[0]);
  s.attack = effVals_[1];
  s.hold = std::max(0.0, effVals_[2]);
  s.decay = effVals_[3];
  s.sustain = juce::jlimit(0.0, 1.0, effVals_[4]);
  s.release = effVals_[5];
  for (size_t k = 0; k < 3; ++k) s.bend[k] = effVals_[6 + k];
  finishTimes(s, w);
  return s;
}

std::vector<float> TimeEnvelopeEditor::effectiveTraceLevels(int n) const { return simulate(effectiveShape(), window(), n); }

// plus petite fenêtre : 20 ms ; synchronisée, une double croche (0,25 noire), la plus petite qui garde des graduations
// musicales (pas de 1/16 de noire, au moins deux et demie par fenêtre : RI-ENV-01 remesuré, M-6)
double TimeEnvelopeEditor::minWindow() const { return sync_->base() >= 0.5f ? 0.25 : 0.02; }

double TimeEnvelopeEditor::autoWindowFor(const Shape& s) const {
  // 100 ms (synchronisée : une double croche) multiplié par 2 jusqu'à ce que les segments tenus en temps occupent au plus
  // les trois quarts de la fenêtre (le dernier quart montre le sustain)
  const double timed = s.t[3] + (s.t[5] - s.t[4]);
  double w = s.sync ? 0.25 : 0.1;
  while (w < timed / 0.75 && w < 51.2) w *= 2.0;
  return w;
}

double TimeEnvelopeEditor::window() const {
  if (drag_ != Drag::None) return dragWindow_;
  return manualWindows_[sync_->base() >= 0.5f ? 1 : 0];
}

TimeEnvelopeEditor::Shape TimeEnvelopeEditor::shape() const { return shapeFor(window()); }

void TimeEnvelopeEditor::setWindow(double w) {
  if (inGesture()) return;
  manualWindows_[sync_->base() >= 0.5f ? 1 : 0] = juce::jlimit(minWindow(), 60.0, w);
  layoutHandles();
  repaint();
}

void TimeEnvelopeEditor::resetWindow() { setWindow(autoWindowFor(shapeFor(0.0))); }

void TimeEnvelopeEditor::resized() {
  auto r = getLocalBounds().removeFromTop(day::workflow(*this) ? 26 : 20).reduced(3, 1);
  fit_.setBounds(r.removeFromRight(getProperties().contains("u1Envelope") ? 100 : 66));
  zoomIn_.setBounds(r.removeFromRight(24));
  zoomOut_.setBounds(r.removeFromRight(24));
  layoutHandles();
}

// MM-3 : point du tracé au milieu (en temps) de l'attaque (0), de la décroissance (1) ou du relâchement (2). La colonne
// de pixels est choisie d'abord (entière, dans l'éditeur), puis le niveau du tracé à cette colonne : sur un segment raide,
// un arrondi après coup écarterait la poignée du tracé de plusieurs pixels (MM3-04 c)
juce::Point<float> TimeEnvelopeEditor::curveHandleTarget(int k) const {
  const double w = window();
  const auto s = shapeFor(w);
  const double a = k == 0 ? s.t[0] : (k == 1 ? s.t[2] : s.t[4]), b = k == 0 ? s.t[1] : (k == 1 ? s.t[3] : s.t[5]);
  const double t = juce::jlimit(0.0, w, 0.5 * (a + b));
  const int half = CurveHandle::kSize / 2;
  const int x = juce::jlimit(half, std::max(half, getWidth() - half), juce::roundToInt(timeToX(t)));
  const auto lv = traceLevels(kSimSteps);
  const double tx = juce::jlimit(0.0, w, xToTime(static_cast<float>(x)));
  const float level = lv[static_cast<size_t>(juce::jlimit(0, kSimSteps, static_cast<int>(std::lround(tx / w * kSimSteps))))];
  return {static_cast<float>(x), levelToY(level)};
}

void TimeEnvelopeEditor::layoutHandles() {
  if (getWidth() <= 0 || getHeight() <= 0) return;
  const int half = CurveHandle::kSize / 2;
  for (int k = 0; k < 3; ++k) {
    auto* h = bendHandles_[static_cast<size_t>(k)].get();
    if (h == nullptr) continue;
    const auto c = curveHandleTarget(k);
    const int x = juce::roundToInt(c.x), y = juce::jlimit(half, std::max(half, getHeight() - half), juce::roundToInt(c.y));
    auto area = juce::Rectangle<int>(x - half, y - half, CurveHandle::kSize, CurveHandle::kSize);
    if (getProperties().contains("u1Envelope")) {
      const auto free = [&](juce::Rectangle<int> r) {
        for (int j=0; j<k; ++j) if (auto* previous=curveHandle(j))
          if (previous->getBounds().intersects(r)) return false;
        return true;
      };
      if (!free(area)) {
        // Find the closest free column on the same simulated contour, without moving any time point.
        const auto levels=traceLevels(kSimSteps);
        const auto w=window();
        for (int dx=1; dx<getWidth() && !free(area); ++dx) {
          for (int sign:{1,-1}) {
            const int column=x+sign*dx;
            if(column<half || column>getWidth()-half)continue;
            const int j=juce::jlimit(0,kSimSteps,juce::roundToInt(xToTime(float(column))*kSimSteps/w));
            const auto candidate=area.withCentre({column,juce::roundToInt(levelToY(levels[size_t(j)]))});
            if(free(candidate)){area=candidate;break;}
          }
        }
      }
    }
    h->setBounds(area);
  }
}

// tracé sous la bande d'en-tête (repères sur 3 à 15 px) avec la place d'un point survolé (4,5 px), et au-dessus des
// étiquettes du temps (5 px sous le tracé, 12 px de haut)
juce::Rectangle<float> TimeEnvelopeEditor::plotArea() const {
  const auto b = getLocalBounds().toFloat();
  return {b.getX() + 8.0f, b.getY() + (day::workflow(*this)?26.0f:20.0f), std::max(1.0f, b.getWidth() - 18.0f), std::max(1.0f, b.getHeight() - (day::workflow(*this)?44.0f:38.0f))};
}
juce::Rectangle<float> TimeEnvelopeEditor::headerBand() const {
  const auto b = getLocalBounds().toFloat();
  return {b.getX(), b.getY() + 3.0f, b.getWidth(), 12.0f};
}
std::vector<TimeEnvelopeEditor::TimeLabel> TimeEnvelopeEditor::timeLabels() const {
  const auto b = getLocalBounds().toFloat();
  const auto a = plotArea();
  const auto f = numFont(tok::fontMicro);
  const float ly = a.getBottom() + 5.0f;
  std::vector<TimeLabel> v;
  v.push_back({juce::Rectangle<float>(a.getX() - 3.0f, ly, juce::GlyphArrangement::getStringWidth(f, "0") + 2.0f, 12.0f), "0"});
  for (const auto& t : ticks()) {
    const float w = juce::GlyphArrangement::getStringWidth(f, t.label) + 2.0f;
    const juce::Rectangle<float> box(juce::jlimit(b.getX() + 2.0f, b.getRight() - 2.0f - w, t.x - w / 2.0f), ly, w, 12.0f);
    if (box.getX() < v.back().box.getRight() + 3.0f) continue;  // toucherait la précédente : trait seul
    v.push_back({box, t.label});
  }
  return v;
}
float TimeEnvelopeEditor::timeToX(double t) const {
  const auto a = plotArea();
  return a.getX() + static_cast<float>(t / window()) * a.getWidth();
}
double TimeEnvelopeEditor::xToTime(float x) const {
  const auto a = plotArea();
  return static_cast<double>((x - a.getX()) / a.getWidth()) * window();
}
float TimeEnvelopeEditor::levelToY(double v) const {
  const auto a = plotArea();
  return a.getBottom() - static_cast<float>(v) * a.getHeight();
}
double TimeEnvelopeEditor::yToLevel(float y) const {
  const auto a = plotArea();
  return static_cast<double>((a.getBottom() - y) / a.getHeight());
}

juce::String TimeEnvelopeEditor::timeLabel(double t, bool sync) {
  if (sync) {  // t en noires ; libellé en valeur de note (fraction de ronde) ou en mesures de 4/4
    const double whole = t / 4.0;
    if (whole >= 1.0 - 1e-9 && std::abs(whole - std::round(whole)) < 1e-9) {
      const int bars = static_cast<int>(std::lround(whole));
      return juce::String(bars) + (bars == 1 ? " bar" : " bars");
    }
    for (int den : {1, 2, 4, 8, 16, 32, 64, 128}) {
      const double num = whole * den;
      if (std::abs(num - std::round(num)) < 1e-9) return juce::String(static_cast<int>(std::lround(num))) + "/" + juce::String(den);
    }
    return juce::String(t, 3) + " q";
  }
  if (t < 1.0 - 1e-9) {
    const double ms = t * 1000.0;
    if (std::abs(ms - std::round(ms)) < 1e-6) return juce::String(static_cast<int>(std::lround(ms))) + " ms";
    return juce::String(ms, 1) + " ms";
  }
  if (std::abs(t - std::round(t)) < 1e-9) return juce::String(static_cast<int>(std::lround(t))) + " s";
  if (std::abs(t * 10.0 - std::round(t * 10.0)) < 1e-6) return juce::String(t, 1) + " s";
  return juce::String(t, 2) + " s";
}

double TimeEnvelopeEditor::parseTimeLabel(const juce::String& s) {
  const auto v = s.trim();
  if (v.endsWith(" ms")) return v.dropLastCharacters(3).getDoubleValue() / 1000.0;
  if (v.endsWith(" s")) return v.dropLastCharacters(2).getDoubleValue();
  if (v.endsWith(" bars") || v.endsWith(" bar")) return 4.0 * v.upToFirstOccurrenceOf(" ", false, false).getDoubleValue();
  if (v.endsWith(" q")) return v.dropLastCharacters(2).getDoubleValue();
  if (v.containsChar('/')) {
    const double num = v.upToFirstOccurrenceOf("/", false, false).getDoubleValue(), den = v.fromFirstOccurrenceOf("/", false, false).getDoubleValue();
    return den > 0.0 ? 4.0 * num / den : 0.0;
  }
  return v.getDoubleValue();
}

std::vector<TimeEnvelopeEditor::Tick> TimeEnvelopeEditor::ticks() const {
  const double w = window();
  const bool sync = sync_->base() >= 0.5f;
  // pas « rond » qui donne au plus près de quatre graduations (au moins deux et demie, au plus six et demie)
  double step = 0.0, best = 1e9;
  if (sync) {
    for (double c = 1.0 / 16.0; c <= 64.0; c *= 2.0) {
      const double n = w / c;
      if (n >= 2.5 && n <= 8.5 && std::abs(n - 4.0) < best) best = std::abs(n - 4.0), step = c;
    }
  } else {
    for (int e = -3; e <= 2; ++e)
      for (double c : {1.0, 2.0, 2.5, 4.0, 5.0, 8.0}) {
        const double st = c * std::pow(10.0, e);
        const double n = w / st;
        if (n >= 2.5 && n <= 6.5 && std::abs(n - 4.0) < best - 1e-9) best = std::abs(n - 4.0), step = st;
      }
  }
  std::vector<Tick> v;
  if (step <= 0.0) return v;
  for (int m = 1; m * step <= w * (1.0 + 1e-9); ++m) {
    const double t = m * step;
    v.push_back({t, timeToX(t), timeLabel(t, sync)});
  }
  return v;
}

juce::Point<float> TimeEnvelopeEditor::handlePosition(int h) const {
  const auto s = shape();
  const int k = juce::jlimit(0, 5, h);
  const double level = k == 0 || k == 5 ? 0.0 : (k == 1 || k == 2 ? 1.0 : s.sustain);
  return {timeToX(s.t[static_cast<size_t>(k)]), levelToY(level)};
}

std::vector<float> TimeEnvelopeEditor::traceLevels(int n) const {
  const double w = window();
  return simulate(shapeFor(w), w, n);
}

std::vector<float> TimeEnvelopeEditor::simulate(const Shape& s, double w, int n) const {
  // tracé du moteur : la classe Envelope du cœur, simulée sur la fenêtre (note relâchée à l'instant 4)
  const double fs = kSimSteps / w;
  Envelope env;
  env.setSampleRate(fs);
  env.setParameters(s.delay, s.attack, s.hold, s.decay, s.sustain, s.release, s.exp, s.loop);
  env.setCurves(s.bend[0], s.bend[1], s.bend[2]);  // MM-3 : dessin = moteur, courbures comprises
  env.reset();
  env.noteOn();
  const long long off = std::llround(s.t[4] * fs);
  std::vector<float> lv(static_cast<size_t>(kSimSteps) + 1);
  lv[0] = 0.0f;
  for (int i = 1; i <= kSimSteps; ++i) {
    if (i - 1 == off) env.noteOff();
    lv[static_cast<size_t>(i)] = static_cast<float>(env.next());
  }
  n = std::max(1, n);
  std::vector<float> out(static_cast<size_t>(n) + 1);
  for (int j = 0; j <= n; ++j) out[static_cast<size_t>(j)] = lv[static_cast<size_t>(std::lround(static_cast<double>(j) * kSimSteps / n))];
  return out;
}

int TimeEnvelopeEditor::handleAt(juce::Point<float> p) const {
  // le plus proche dans le rayon ; points confondus (maintien nul, délai nul…) : celui d'après si l'on prend à droite,
  // celui d'avant si l'on prend à gauche
  int best = -1;
  float bd = kHandleHit;
  for (int h : {0, 1, 2, 3, 5}) {
    const auto q = handlePosition(h);
    const float d = q.getDistanceFrom(p);
    if (d > kHandleHit) continue;
    if (best >= 0 && std::abs(q.x - handlePosition(best).x) < 2.0f && std::abs(q.y - handlePosition(best).y) < 2.0f) {
      if (p.x > q.x) best = h;  // h vient après best : prise à droite = le suivant
      continue;
    }
    if (d < bd) bd = d, best = h;
  }
  return best;
}

int TimeEnvelopeEditor::segmentAt(juce::Point<float> p) const {
  if (!plotArea().expanded(0.0f, 6.0f).contains(p)) return -1;
  const auto s = shape();
  const double t = xToTime(p.x);
  if (t >= s.t[0] && t <= s.t[1]) return 1;
  if (t >= s.t[2] && t <= s.t[3]) return 3;
  if (t >= s.t[4] && t <= s.t[5]) return 5;
  return -1;
}

void TimeEnvelopeEditor::setFromTime(int h, double t, double level) {
  const auto s = shapeFor(dragWindow_);
  const auto set = [this](int i, double v) {
    auto& L = *links_[static_cast<size_t>(i)];
    const auto& r = L.param().getNormalisableRange();
    L.during(static_cast<float>(juce::jlimit(static_cast<double>(r.start), static_cast<double>(r.end), v)));
  };
  t = std::max(0.0, t);
  switch (h) {
    case 0: set(0, t); break;
    case 1: {
      const double u = t - s.t[0];
      set(1, s.exp ? u * 2.0 / std::log(6.0) : u);
      break;
    }
    case 2: set(2, t - s.t[1]); break;
    case 3: {
      const double sus = juce::jlimit(0.0, 1.0, level);
      set(4, sus);
      const double u = t - s.t[2];
      if (s.exp) set(3, u);
      else if (1.0 - sus > 1e-3) set(3, u / (1.0 - sus));  // sustain plein : la décroissance n'a pas de longueur
      break;
    }
    case 5: {
      const double u = t - s.t[4];
      if (s.exp) set(5, u);
      else if (s.sustain > 1e-3) set(5, u / s.sustain);  // sustain nul : le relâchement n'a pas de longueur
      break;
    }
    default: break;
  }
}

void TimeEnvelopeEditor::mouseMove(const juce::MouseEvent& e) {
  const int h = handleAt(e.position);
  setMouseCursor(h >= 0 ? juce::MouseCursor::DraggingHandCursor
                        : (segmentAt(e.position) >= 0 ? juce::MouseCursor::UpDownResizeCursor : juce::MouseCursor::NormalCursor));
  if (h != hover_) {
    hover_ = h;
    repaint();
  }
}

void TimeEnvelopeEditor::mouseExit(const juce::MouseEvent&) {
  if (hover_ >= 0) {
    hover_ = -1;
    repaint();
  }
}

void TimeEnvelopeEditor::mouseDown(const juce::MouseEvent& e) {
  closeGesture();
  const double w = window();
  const int h = handleAt(e.position);
  if (h >= 0) {
    dragWindow_ = w;
    drag_ = Drag::Handle;
    handle_ = h;
    links_[static_cast<size_t>(h)]->begin();
    if (h == 3) links_[4]->begin();
    if (ctx_.select) ctx_.select(EnvelopeEditor::paramsOf(env_)[static_cast<size_t>(h)]);
    repaint();
    return;
  }
  const int seg = segmentAt(e.position);
  if (seg >= 0) {
    dragWindow_ = w;
    drag_ = Drag::Curve;
    segment_ = seg;
    curveDone_ = false;
    start_ = e.position;
    if (ctx_.select) ctx_.select(curveOf(env_));
  }
}

void TimeEnvelopeEditor::mouseDrag(const juce::MouseEvent& e) {
  if (drag_ == Drag::Handle) {
    setFromTime(handle_, xToTime(e.position.x), yToLevel(e.position.y));
    return;
  }
  if (drag_ == Drag::Curve && !curveDone_) {
    const float dy = e.position.y - start_.y;
    if (std::abs(dy) < kCurveDragPx) return;
    // Exponential : l'attaque monte vite (segment tiré vers le haut), les décroissances tombent vite (tirées vers le bas)
    const bool wantExp = segment_ == 1 ? dy < 0.0f : dy > 0.0f;
    if ((curve_->base() >= 0.5f) != wantExp) curve_->complete(wantExp ? 1.0f : 0.0f);
    curveDone_ = true;
  }
}

void TimeEnvelopeEditor::mouseUp(const juce::MouseEvent&) { closeGesture(); }

void TimeEnvelopeEditor::mouseDoubleClick(const juce::MouseEvent& e) {
  if (handleAt(e.position) < 0) resetWindow();
}

void TimeEnvelopeEditor::mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails& wheel) {
  if (wheel.deltaY == 0.0f || drag_ != Drag::None) return;
  setWindow(window() * (wheel.deltaY > 0.0f ? 1.0 / 1.25 : 1.25));
}

void TimeEnvelopeEditor::paint(juce::Graphics& g) {
  const auto b = getLocalBounds().toFloat();
  paintScreen(g, b, day::active(*this));
  const auto a = plotArea();
  const auto s = shape();
  const auto tk = ticks();
  // graduations et ligne de base
  g.setColour(tok::glassEdge);
  for (const auto& t : tk) g.drawVerticalLine(juce::roundToInt(t.x), a.getY(), a.getBottom());
  g.drawHorizontalLine(juce::roundToInt(a.getBottom()), a.getX(), a.getRight());
  // note relâchée (position d'affichage) : tirets
  {
    const float xo = timeToX(s.t[4]);
    if (xo <= a.getRight()) {
      const float dash[2] = {3.0f, 3.0f};
      g.setColour(tok::textMute.withAlpha(0.6f));
      g.drawDashedLine(juce::Line<float>(xo, a.getY(), xo, a.getBottom()), dash, 2, 1.0f);
    }
  }
  if(getProperties().contains("u1Envelope")){
    const auto x=timeToX(s.t[4]);
    g.setColour(tok::textMute);
    g.drawText("NOTE ON",a.withHeight(15),juce::Justification::centredLeft,false);
    if(x>=a.getX()+65 && x<a.getRight()-62)g.drawText("NOTE OFF",a.withX(x+3).withHeight(15),juce::Justification::centredLeft,false);
  }
  // tracé du moteur, aire pleine
  {
    const int n = std::max(16, static_cast<int>(a.getWidth() * 2.0f));
    const auto lv = traceLevels(n);
    juce::Path p;
    for (int j = 0; j <= n; ++j) {
      const float x = a.getX() + a.getWidth() * static_cast<float>(j) / static_cast<float>(n);
      const float y = levelToY(lv[static_cast<size_t>(j)]);
      j == 0 ? p.startNewSubPath(x, y) : p.lineTo(x, y);
    }
    juce::Path fillP(p);
    fillP.lineTo(a.getRight(), a.getBottom());
    fillP.lineTo(a.getX(), a.getBottom());
    fillP.closeSubPath();
    g.setColour(tok::mod.withAlpha(0.16f));
    g.fillPath(fillP);
    g.setColour(day::workflow(*this) ? juce::Colour(0xffe6edf2) : tok::mod);
    g.strokePath(p, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved));
    // Q-7 (ENV-EFF-01) : enveloppe jouée, trait fin magenta (couleur de la modulation, O-1k), sans aire
    if (effShown_) {
      const auto ev = effectiveTraceLevels(n);
      juce::Path pe;
      for (int j = 0; j <= n; ++j) {
        const float x = a.getX() + a.getWidth() * static_cast<float>(j) / static_cast<float>(n);
        const float y = levelToY(ev[static_cast<size_t>(j)]);
        j == 0 ? pe.startNewSubPath(x, y) : pe.lineTo(x, y);
      }
      g.setColour(tok::modRing);
      g.strokePath(pe, juce::PathStrokeType(1.2f, juce::PathStrokeType::curved));
    }
  }
  // points
  for (int h : {0, 1, 2, 3, 5}) {
    const auto q = handlePosition(h);
    if (q.x > a.getRight() + 1.0f) continue;
    const bool hot = h == hover_ || (drag_ == Drag::Handle && h == handle_);
    const float r = hot ? kHandleRadius : 3.5f;
    g.setColour(hot || day::workflow(*this) ? tok::text : tok::mod);
    g.fillEllipse(q.x - r, q.y - r, 2.0f * r, 2.0f * r);
    g.setColour(day::active(*this) ? day::smoke : tok::glass);
    g.drawEllipse(q.x - r, q.y - r, 2.0f * r, 2.0f * r, 1.0f);
  }
  // Q-9 : tête de lecture, point clair avec un halo, au-dessus des points de réglage
  if (playShown_) {
    g.setColour(tok::text.withAlpha(0.22f));
    g.fillEllipse(playPt_.x - 6.5f, playPt_.y - 6.5f, 13.0f, 13.0f);
    g.setColour(tok::text);
    g.fillEllipse(playPt_.x - 3.0f, playPt_.y - 3.0f, 6.0f, 6.0f);
  }
  // étiquettes du temps (plancher de 9,5 px du Design System)
  g.setFont(numFont(tok::fontMicro));
  g.setColour(tok::textDim);
  for (const auto& l : timeLabels()) g.drawText(l.text, l.box, juce::Justification::centred, false);
  // repères : zoom (manuel ou auto), synchronisation, boucle
  const auto hb = headerBand();
  g.setFont(uiFont(tok::fontMicro));
  g.drawText(timeLabel(window(), s.sync), hb.withTrimmedLeft(4.0f).withTrimmedRight(getProperties().contains("u1Envelope") ? 152.f : 118.f), juce::Justification::centredRight, false);
  juce::String tags;
  if (s.sync) tags << "SYNC";
  if (s.loop) tags << (tags.isEmpty() ? "" : "  ") << "LOOP";
  if (tags.isNotEmpty()) {
    g.setColour(day::workflow(*this) ? juce::Colour(0xffe6edf2) : tok::mod);
    g.setFont(uiFont(tok::fontMicro, true));
    g.drawText(tags, juce::Rectangle<float>(hb.getX() + 8.0f, hb.getY(), 90.0f, hb.getHeight()), juce::Justification::centredLeft, false);
  }
}

// ================================================================ LfoScreen
LfoScreen::LfoScreen(UiContext& ctx, int lfo)
    : ctx_(ctx),
      lfo_(juce::jlimit(0, 3, lfo)),
      shapeLink_(ctx.proc, static_cast<ParamId>(idx(ParamId::Lfo1Shape) + (idx(ParamId::Lfo2Shape) - idx(ParamId::Lfo1Shape)) * juce::jlimit(0, 3, lfo)),
                 [this] { shapeChanged(); }),
      editor_("LFO" + juce::String(juce::jlimit(0, 3, lfo) + 1) + " CUSTOM", tok::mod, true) {
  editor_.setPlain(true);
  editor_.onCommit = [this](int n, const float* x, const float* y) {
    CurvePoints cp;
    cp.n = static_cast<std::uint8_t>(n);
    for (int i = 0; i < n; ++i) cp.x[static_cast<size_t>(i)] = x[i], cp.y[static_cast<size_t>(i)] = y[i];
    ctx_.proc.setLfoCurve(lfo_, cp);
  };
  addChildComponent(editor_);
  setTitle("LFO CUSTOM SHAPE LFO" + juce::String(lfo_ + 1) + " (wave preview, drag = Custom)");  // titre accessible : opération « LFO CUSTOM SHAPE » (M-1)
  setTooltip(juce::String::fromUTF8("LFO wave preview. Drag the wave: it becomes Custom (points). Custom: drag the points; "
                                    "double-click: add or remove a point."));
  shapeChanged();
}

LfoScreen::~LfoScreen() = default;

int LfoScreen::shape() const { return juce::jlimit(0, kCustom, juce::roundToInt(shapeLink_.base())); }

void LfoScreen::shapeChanged() {
  editor_.setVisible(custom());
  repaint();
}

void LfoScreen::setCurve(const CurvePoints& c) {
  bool same = editor_.numPoints() == c.n;
  for (int i = 0; same && i < c.n; ++i) same = editor_.pointX(i) == c.x[static_cast<size_t>(i)] && editor_.pointY(i) == c.y[static_cast<size_t>(i)];
  if (!same) editor_.setPoints(c.n, c.x.data(), c.y.data());  // cadence lente de la vue : aucun repeint si rien ne change
}

void LfoScreen::resized() { editor_.setBounds(getLocalBounds()); }

double LfoScreen::shapeValue(int shape, double p) {
  p -= std::floor(p);
  switch (shape) {  // mêmes formules que Lfo::next du cœur
    case 0: return std::sin(2.0 * juce::MathConstants<double>::pi * p);
    case 1: return p < 0.25 ? 4.0 * p : (p < 0.75 ? 2.0 - 4.0 * p : 4.0 * p - 4.0);
    case 2: return 2.0 * p - 1.0;
    case 3: return 1.0 - 2.0 * p;
    case 4: return p < 0.5 ? 1.0 : -1.0;
    case 5: return kRandomIllustration[juce::jlimit(0, 7, static_cast<int>(p * 8.0))];
    case 6: {
      const int k = juce::jlimit(0, 7, static_cast<int>(p * 8.0));
      const double u = p * 8.0 - k, t = 0.5 - 0.5 * std::cos(juce::MathConstants<double>::pi * u);
      return kRandomIllustration[k] + t * (kRandomIllustration[(k + 1) % 8] - kRandomIllustration[k]);
    }
    default: return 0.0;
  }
}

CurvePoints LfoScreen::approximation(int shape) {
  CurvePoints c;
  const auto put = [&c](std::initializer_list<std::pair<float, float>> pts) {
    c.n = static_cast<std::uint8_t>(pts.size());
    size_t i = 0;
    for (const auto& [x, y] : pts) c.x[i] = x, c.y[i] = y, ++i;
  };
  switch (shape) {
    case 0: {  // sinus : huit points, crêtes comprises (le zéro du milieu tombe entre 3/8 et 5/8)
      const float xs[8] = {0.0f, 0.125f, 0.25f, 0.375f, 0.625f, 0.75f, 0.875f, 1.0f};
      c.n = 8;
      for (size_t i = 0; i < 8; ++i) c.x[i] = xs[i], c.y[i] = static_cast<float>(std::sin(2.0 * juce::MathConstants<double>::pi * xs[i]));
      c.y[0] = c.y[7] = 0.0f;
      break;
    }
    case 1: put({{0.0f, 0.0f}, {0.25f, 1.0f}, {0.75f, -1.0f}, {1.0f, 0.0f}}); break;
    case 2: put({{0.0f, -1.0f}, {1.0f, 1.0f}}); break;
    case 3: put({{0.0f, 1.0f}, {1.0f, -1.0f}}); break;
    case 4: put({{0.0f, 1.0f}, {0.49f, 1.0f}, {0.51f, -1.0f}, {1.0f, -1.0f}}); break;
    case 5:
    case 6:
      c.n = 8;
      for (size_t i = 0; i < 8; ++i) c.x[i] = static_cast<float>(i) / 7.0f, c.y[i] = kRandomIllustration[i];
      break;
    default: put({{0.0f, -1.0f}, {1.0f, 1.0f}}); break;
  }
  return c;
}

void LfoScreen::tick() {
  float x = -1.0f;
  if (phaseSource) {
    const double p = phaseSource();
    if (p >= 0.0) {
      const auto a = editor_.plotArea();
      x = a.getX() + static_cast<float>(p - std::floor(p)) * a.getWidth();
    }
  }
  if ((x < 0.0f) != (markerX_ < 0.0f) || std::abs(x - markerX_) >= 1.0f) {
    // écran animé (M-7) : seules les bandes de l'ancien et du nouveau repère sont repeintes
    const auto a = editor_.plotArea();
    const auto band = [&a](float mx) {
      return juce::Rectangle<int>(juce::roundToInt(mx) - 2, static_cast<int>(std::floor(a.getY())) - 3, 5, static_cast<int>(std::ceil(a.getHeight())) + 6);
    };
    if (markerX_ >= 0.0f) repaint(band(markerX_));
    markerX_ = x;
    if (markerX_ >= 0.0f) repaint(band(markerX_));
  }
}

void LfoScreen::paint(juce::Graphics& g) {
  if (custom()) return;  // l'éditeur Custom (visible) peint tout
  const auto b = getLocalBounds().toFloat();
  paintScreen(g, b, day::active(*this));
  const auto a = editor_.plotArea();
  g.setColour(tok::glassEdge.withAlpha(0.35f));  // même grille que l'éditeur Custom
  for (int k = 1; k < PointCurveEditor::kGrid; ++k) {
    g.drawVerticalLine(juce::roundToInt(a.getX() + a.getWidth() * static_cast<float>(k) / PointCurveEditor::kGrid), a.getY(), a.getBottom());
    g.drawHorizontalLine(juce::roundToInt(a.getY() + a.getHeight() * static_cast<float>(k) / PointCurveEditor::kGrid), a.getX(), a.getRight());
  }
  g.setColour(tok::glassEdge);
  g.drawHorizontalLine(static_cast<int>(a.getCentreY()), a.getX(), a.getRight());
  const int sh = shape();
  const int n = std::max(16, static_cast<int>(a.getWidth()));
  juce::Path p;
  for (int j = 0; j <= n; ++j) {
    const double ph = static_cast<double>(j) / n;
    const double v = shapeValue(sh, std::min(ph, 1.0 - 1e-9));
    const float x = a.getX() + a.getWidth() * static_cast<float>(ph);
    const float y = a.getCentreY() - static_cast<float>(v) * a.getHeight() * 0.5f;
    j == 0 ? p.startNewSubPath(x, y) : p.lineTo(x, y);
  }
  g.setColour(day::workflow(*this) ? juce::Colour(0xffe6edf2) : tok::mod);
  g.strokePath(p, juce::PathStrokeType(1.8f));
  g.setColour(tok::textDim);
  g.setFont(uiFont(tok::fontMicro));
  g.drawText(juce::String::fromUTF8(sh == 5 || sh == 6 ? "random (illustration)  \xc2\xb7  drag = Custom" : "drag = Custom"),
             juce::Rectangle<float>(b.getX() + 6.0f, b.getY() + 3.0f, b.getWidth() - 12.0f, 12.0f), juce::Justification::centredRight, false);
}

void LfoScreen::paintOverChildren(juce::Graphics& g) {
  if (markerX_ < 0.0f) return;
  const auto a = editor_.plotArea();
  g.setColour(tok::text.withAlpha(0.55f));
  g.drawVerticalLine(juce::roundToInt(markerX_), a.getY() - 2.0f, a.getBottom() + 2.0f);
}

void LfoScreen::mouseDown(const juce::MouseEvent& e) {
  down_ = e.position;
  converting_ = forwarding_ = false;
}

void LfoScreen::mouseDrag(const juce::MouseEvent& e) {
  if (!forwarding_ && !custom() && e.getDistanceFromDragStart() >= 3) {
    // une autre forme tirée devient Custom : la courbe approchée d'abord (aucun saut quand la forme bascule), puis la forme
    const auto cp = approximation(shape());
    ctx_.proc.setLfoCurve(lfo_, cp);
    editor_.setPoints(cp.n, cp.x.data(), cp.y.data());
    shapeLink_.complete(static_cast<float>(kCustom));
    editor_.setVisible(true);
    // le point approché le plus proche de la prise suit la souris
    const auto a = editor_.plotArea();
    juce::Point<float> grab;
    float bd = 1e9f;
    for (int i = 0; i < cp.n; ++i) {
      const juce::Point<float> q(a.getX() + cp.x[static_cast<size_t>(i)] * a.getWidth(), a.getBottom() - (cp.y[static_cast<size_t>(i)] + 1.0f) * 0.5f * a.getHeight());
      if (q.getDistanceFrom(down_) < bd) bd = q.getDistanceFrom(down_), grab = q;
    }
    editor_.mouseDown(e.withNewPosition(grab).getEventRelativeTo(&editor_));
    forwarding_ = converting_ = true;
  }
  if (forwarding_) editor_.mouseDrag(e.getEventRelativeTo(&editor_));
}

void LfoScreen::mouseUp(const juce::MouseEvent& e) {
  if (forwarding_) editor_.mouseUp(e.getEventRelativeTo(&editor_));
  forwarding_ = false;
}

}  // namespace sbd::ui
