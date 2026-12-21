#include "ui/day/DayStyle.h"
#include "Components.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)
#include "RouteLever.h"

#include <cmath>
#include <cstring>

#include "core/StateCodec.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/Labels.h"
#include "ui/r2/R2Painters.h"

namespace sbd::ui {

// ================================================================ tokens et typographie
juce::Colour accentOf(Domain3 d) {
  switch (d) {
    case Domain3::Wt: return tok::wt;
    case Domain3::Fm: return tok::fm;
    case Domain3::Cross: return tok::cross;
    case Domain3::Mod: return tok::mod;
    case Domain3::Alert: return tok::alert;
    case Domain3::Neutral: break;
  }
  return tok::text;
}

juce::Font uiFont(float h, bool bold) {
  return juce::Font(juce::FontOptions(juce::Font::getDefaultSansSerifFontName(), h, bold ? juce::Font::bold : juce::Font::plain));
}
juce::Font numFont(float h, bool bold) {
  return juce::Font(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), h, bold ? juce::Font::bold : juce::Font::plain));
}

// ================================================================ registre
Domain3 domainOf(ParamId id) {
  const char* g = paramSpec(id).group;
  auto starts = [g](const char* p) { return std::strncmp(g, p, std::strlen(p)) == 0; };
  if (std::strcmp(g, "wt") == 0) return Domain3::Wt;
  if (starts("op") || starts("fm")) return Domain3::Fm;
  if (std::strcmp(g, "cross") == 0 || std::strcmp(g, "perf") == 0) return Domain3::Cross;
  if (starts("env") || starts("lfo") || std::strcmp(g, "random") == 0 || std::strcmp(g, "follower") == 0 || std::strcmp(g, "macro") == 0)
    return Domain3::Mod;
  return Domain3::Neutral;
}

std::string shortLabel(ParamId id) {
  static const std::set<std::string> prefixes{"Amp", "ENV", "WT", "FM", "AUX1", "AUX2", "CROSS", "FLT", "GLOBAL", "DST", "WT1", "WT2",
                                              "FM1", "FM2", "GL1", "GL2", "N1", "D1", "Y1", "S1", "N2", "D2", "Y2", "S2", "OP1", "OP2",
                                              "OP3", "OP4", "LFO1", "LFO2", "LFO3", "LFO4", "Follower1", "Follower2", "Follower3"};
  juce::StringArray t;
  t.addTokens(paramSpec(id).name, " ", "");
  if (t.size() > 2 && t[0] == "ENV" && (t[1] == "1" || t[1] == "2" || t[1] == "3" || t[1] == "4"))
    t.removeRange(0, 2);
  while (t.size() > 1 && prefixes.count(t[0].toStdString()) > 0) t.remove(0);
  return t.joinIntoString(" ").toStdString();
}

juce::String nomenclatureCaption(ParamId id, const char* family, const juce::String& current, int option) {
  if (idx(id) < 0 || idx(id) >= kNumParams) return current;  // cellule hors registre (NeuralCell sans paramètre)
  return juce::String::fromUTF8(labels::display(paramSpec(id).stableId, family, option, current.toStdString(), false).c_str());
}

namespace {
std::set<std::string>* gNomenclatureTrace = nullptr;
}

void nomenclatureTrace(std::set<std::string>* sink) { gNomenclatureTrace = sink; }

juce::String nomenclatureText(const char* ref, const char* family, const juce::String& current) {
  const auto shown = labels::display(ref, family, -1, current.toStdString());
  if (gNomenclatureTrace != nullptr) gNomenclatureTrace->insert(std::string(ref) + '\x1f' + shown);  // référence, texte rendu
  return juce::String::fromUTF8(shown.c_str());
}

juce::String displayUnit(const char* unit) {
  const juce::String u(unit);
  if (u == "pos") return nomenclatureText("units.pos", nomen::kUnit, "pos");
  if (u == "lin") return nomenclatureText("units.lin", nomen::kUnit, "lin");
  if (u == "bip") return nomenclatureText("units.bip", nomen::kUnit, "bip");
  return u;
}

namespace {
// nombre à « dec » décimales, signe moins typographique (U+2212), « + » explicite pour les formats signés ; zéro sans signe
juce::String fmtNum(double x, int dec, bool plusSign) {
  const juce::String mag(std::fabs(x), dec);
  if (mag.getDoubleValue() == 0.0) return mag;
  if (x < 0.0) return juce::String::fromUTF8("\xe2\x88\x92") + mag;
  return plusSign ? "+" + mag : mag;
}
// trois chiffres significatifs (Hz, kHz)
juce::String fmtSig3(double x) {
  const double a = std::fabs(x);
  const int dec = a >= 100.0 ? 0 : a >= 10.0 ? 1 : a >= 1.0 ? 2 : a > 0.0 ? juce::jlimit(2, 6, 2 - static_cast<int>(std::floor(std::log10(a)))) : 2;
  return fmtNum(x, dec, false);
}
}  // namespace

juce::String displayDbfs(float db) { return db > -119.0f ? fmtNum(db, 1, false) : juce::String::fromUTF8("\xe2\x88\x92inf"); }

juce::String displayValue(ParamId id, float value) {
  // formats de valeur de la nomenclature §6 (D-5, validation groupée B2-04) : affichage seulement, la valeur transmise à
  // l'hôte et formatValue du registre (DSP FINAL LOCK) sont inchangés ; unités sans format §6 : texte du registre
  const auto& s = paramSpec(id);
  if (s.type != ParamType::Float) return juce::String(formatValue(id, value));
  const juce::String u(s.unit);
  const double v = value;
  if (u == "dB") return v < -120.0 ? juce::String::fromUTF8("\xe2\x88\x92inf dB") : fmtNum(v, 1, false) + " dB";
  if (u == "Hz") {
    const double r = fmtSig3(v).replace(juce::String::fromUTF8("\xe2\x88\x92"), "-").getDoubleValue();  // arrondi à 3 chiffres
    return std::fabs(r) >= 1000.0 ? fmtSig3(v / 1000.0) + " kHz" : fmtSig3(v) + " Hz";
  }
  if (u == "ms" || u == "s") {
    const double ms = u == "s" ? v * 1000.0 : v;
    return std::fabs(std::round(ms)) < 1000.0 ? fmtNum(std::round(ms), 0, false) + " ms" : fmtNum(ms / 1000.0, 2, false) + " s";
  }
  if (isVowel(id)) return fmtNum(v*100.0, 1, false) + " %";
  if (u == "rad") return fmtNum(v, 2, false) + " rad";
  if (u == "st" || u == "ct") return fmtNum(std::round(v), 0, true) + " " + u;
  if (u == "lin" || u == "pos" || u == "bip") {  // NAM-11 : sans unité en façade (units.*), domaine et plage dans l'Inspector
    const auto shown = displayUnit(s.unit);
    return fmtNum(v, 2, u == "bip") + (shown.isEmpty() ? juce::String() : " " + shown);
  }
  if (u == ":1") return fmtNum(v, 2, false) + " : 1";
  if (u == "dB/oct") return fmtNum(v, 1, true) + " dB/oct";  // R2-M (M-6, décision du propriétaire) : une décimale, vrai signe moins
  return juce::String(formatValue(id, value));
}

namespace {
// famille graphique de la nomenclature R1 d'une commande continue
const char* continuousFamily(Form f, Density d) {
  if (f == Form::LinearV) return "PLASMA V";
  if (f == Form::LinearH) return "PLASMA H";
  return d == Density::XL ? "NEXUS XL" : (d == Density::Micro ? "NEXUS Micro" : "NEXUS S");
}
}  // namespace

std::vector<ParamId> range(ParamId first, ParamId last) {
  std::vector<ParamId> v;
  for (int i = idx(first); i <= idx(last); ++i) v.push_back(static_cast<ParamId>(i));
  return v;
}

std::vector<ParamId> filterOffsets(ParamId base, const std::vector<int>& offsets) {
  std::vector<ParamId> v;
  for (int o : offsets) v.push_back(static_cast<ParamId>(idx(base) + o));
  return v;
}

bool parseValueText(ParamId id, const juce::String& text, float& out) {
  const auto& s = paramSpec(id);
  // signe moins typographique des valeurs affichées (nomenclature §6, B2-04) accepté comme « - »
  juce::String t = text.trim().replaceCharacter(',', '.').replace(juce::String::fromUTF8("\xe2\x88\x92"), "-");
  if (t.isEmpty()) return false;
  if (s.type == ParamType::Choice) {
    for (int k = 0; k < choiceCount(id); ++k)
      if (t.equalsIgnoreCase(juce::String(choiceLabel(id, k)))) {
        out = static_cast<float>(k);
        return true;
      }
  }
  if (s.type == ParamType::Bool) {
    if (t.equalsIgnoreCase("on") || t == "1") return out = 1.0f, true;
    if (t.equalsIgnoreCase("off") || t == "0") return out = 0.0f, true;
    return false;
  }
  const juce::String num = t.initialSectionContainingOnly("+-0123456789.eE");
  if (num.isEmpty() || num == "-" || num == "+" || num == ".") return false;
  double v = num.getDoubleValue();
  const juce::String rest = t.substring(num.length()).trim();
  if (isVowel(id)) {
    if (rest.isNotEmpty() && rest != "%") return false;
    v /= 100.0;
  }
  if (rest.startsWithIgnoreCase("k") && !juce::String(s.unit).startsWithIgnoreCase("k")) v *= 1000.0;
  if (std::strcmp(s.unit, "s") == 0 && rest.startsWithIgnoreCase("ms")) v *= 0.001;
  if (std::strcmp(s.unit, "ms") == 0 && rest.equalsIgnoreCase("s")) v *= 1000.0;
  if (!std::isfinite(v)) return false;
  out = sanitize(id, static_cast<float>(v));
  return true;
}

// ================================================================ libellés sans troncature
bool layoutLabel(const juce::String& text, float width, int maxLines, float preferredSize, juce::StringArray& lines, float& size) {
  juce::StringArray words;
  words.addTokens(text, " ", "");
  for (float sz = preferredSize; sz >= tok::fontMicro - 0.01f; sz -= 0.5f) {
    const auto f = uiFont(sz);
    lines.clear();
    juce::String cur;
    bool wordTooWide = false;
    for (const auto& w : words) {
      if (juce::GlyphArrangement::getStringWidth(f, w) > width) wordTooWide = true;
      const juce::String cand = cur.isEmpty() ? w : cur + " " + w;
      if (cur.isNotEmpty() && juce::GlyphArrangement::getStringWidth(f, cand) > width) {
        lines.add(cur);
        cur = w;
      } else {
        cur = cand;
      }
    }
    if (cur.isNotEmpty()) lines.add(cur);
    size = sz;
    if (!wordTooWide && lines.size() <= maxLines) return true;
  }
  return false;
}

void drawLabel(juce::Graphics& g, const juce::String& text, juce::Rectangle<float> area, int maxLines, float size, juce::Colour c,
               juce::Justification j) {
  juce::StringArray lines;
  float sz = size;
  layoutLabel(text, area.getWidth(), maxLines, size, lines, sz);
  g.setColour(c);
  g.setFont(uiFont(sz));
  const float lh = sz * 1.18f;
  float y = area.getY();
  if (j.testFlags(juce::Justification::verticallyCentred)) y = area.getCentreY() - lh * static_cast<float>(lines.size()) * 0.5f;
  const auto hj = j.getOnlyHorizontalFlags() | juce::Justification::verticallyCentred;
  for (int i = 0; i < lines.size() && i < maxLines; ++i) {
    g.drawText(lines[i], juce::Rectangle<float>(area.getX(), y, area.getWidth(), lh), hj, false);
    y += lh;
  }
}

// ================================================================ liaison
BoundControl::BoundControl(UiContext& ctx) : ctx_(ctx) { ctx_.registry.push_back(this); }
BoundControl::~BoundControl() {
  auto& r = ctx_.registry;
  r.erase(std::remove(r.begin(), r.end(), this), r.end());
}

ParamLink::ParamLink(SubdestrucktProcessor& p, ParamId id, std::function<void()> onChange)
    : proc_(p), id_(id), param_(*p.parameters().param(idx(id))) {
  att_ = std::make_unique<juce::ParameterAttachment>(param_, [cb = std::move(onChange)](float) {
    if (cb) cb();
  });
}

float ParamLink::base() const { return pending() ? preview_ : proc_.parameters().base(idx(id_)); }

void ParamLink::begin() {
  if (!isTensor()) return att_->beginGesture();
  auto edit = proc_.beginTensorEdit();
  if (!validTensorMemory(edit.target())) return cancel();
  preview_ = edit.projection().params[id_];
  edit_ = std::make_unique<SubdestrucktProcessor::TensorEdit>(std::move(edit));
}

void ParamLink::during(float v) {
  if (!isTensor()) return att_->setValueAsPartOfGesture(v);
  if (!std::isfinite(v)) return cancel();
  if (pending()) preview_ = sanitize(id_, v);
}

void ParamLink::end() {
  if (!isTensor()) return att_->endGesture();
  // Le processeur peut notifier l'éditeur et détruire cet alias pendant la
  // validation. Détacher la capture et ne plus consulter le composant ensuite.
  auto edit = std::move(edit_);
  if (!edit || edit->projection().params.choice(id_) == static_cast<int>(preview_)) return;
  const auto id = id_;
  const float value = preview_;
  auto& proc = proc_;
  auto& parameter = param_;
  if (id == ParamId::TensorMasterSeedHi || id == ParamId::TensorMasterSeedLo) {
    auto params = edit->projection().params;
    params[id] = value;
    proc.setTensorSeed(*edit, tensorSeed(params));
    return;
  }
  // L'attachement écoute seulement. T3 effectue l'unique notification de
  // valeur. Un refus tardif doit aussi refermer le geste d'automatisation.
  const bool automate = paramSpec(id).automatable;
  if (automate) parameter.beginChangeGesture();
  proc.setTensorParameter(*edit, id, value);
  if (automate) parameter.endChangeGesture();
}

void ParamLink::complete(float v) {
  if (!isTensor()) return att_->setValueAsCompleteGesture(v);
  if (!pending()) begin();
  during(v);
  end();
}

// ================================================================ NEXUS / PLASMA
namespace {
// correspondances vers le Design System R1 partagé (ui/r2)
sbd::r2::Domain r2Domain(Domain3 d) {
  switch (d) {
    case Domain3::Wt: return sbd::r2::Domain::Wt;
    case Domain3::Fm: return sbd::r2::Domain::Fm;
    case Domain3::Cross: return sbd::r2::Domain::Cross;
    case Domain3::Mod: return sbd::r2::Domain::Mod;
    case Domain3::Alert: return sbd::r2::Domain::Alert;
    case Domain3::Neutral: break;
  }
  return sbd::r2::Domain::Neutral;
}
sbd::r2::NexusSize nexusSize(Density d) {
  return d == Density::XL ? sbd::r2::NexusSize::XL : (d == Density::Micro ? sbd::r2::NexusSize::Micro : sbd::r2::NexusSize::S);
}
bool bipolar(ParamId id) {
  const auto& s = paramSpec(id);
  return s.minValue < 0.0f && s.maxValue > 0.0f;
}
float valueFont(Density d) { return d == Density::XL ? tok::fontXL : (d == Density::Micro ? 10.0f : tok::fontValue); }

juce::String tensorUnit(ParamId id) {
  return id == ParamId::TensorMutationRange ? " deg" : paramSpec(id).unit;
}

// Les dix-sept Micro TENSOR n'acceptent que des entiers dans leur plage.
// Accepter aussi la valeur telle que rendue à l'écran ou par le lecteur.
bool parseControlValue(ParamId id, const juce::String& text, float& value) {
  if (!isTensorParam(id)) return parseValueText(id, text, value);
  auto input = text.trim();
  const auto unit = tensorUnit(id).trim();
  if (unit.isNotEmpty() && input.endsWithIgnoreCase(unit))
    input = input.dropLastCharacters(unit.length()).trimEnd();
  if (input.isEmpty() || !input.containsOnly("0123456789")) return false;
  const double n = input.getDoubleValue();
  const auto& spec = paramSpec(id);
  if (!std::isfinite(n) || n < spec.minValue || n > spec.maxValue) return false;
  value = static_cast<float>(n);
  return true;
}
}  // namespace

// valeur accessible (AX-01, EC-11 ; B2-05) : la valeur numérique et la plage restent exposées ; le texte lu par le lecteur
// d'écran est celui de la fenêtre de valeur (format D-5, avec unité), et la saisie textuelle accepte ce format
class NexusAccessibleValue : public juce::AccessibilityValueInterface {
 public:
  explicit NexusAccessibleValue(ContinuousControl& c) : c_(c) {}
  bool isReadOnly() const override { return !c_.isValueEditable(); }
  double getCurrentValue() const override { return c_.shown_; }
  juce::String getCurrentValueAsString() const override { return c_.valueText(); }
  void setValue(double v) override {
    if (c_.link_.isTensor()) {
      const auto& spec = paramSpec(c_.id_);
      if (!std::isfinite(v) || v < spec.minValue || v > spec.maxValue || std::trunc(v) != v) return;
    }
    c_.userSet(static_cast<float>(v));
  }
  void setValueAsString(const juce::String& s) override {
    float v = 0.0f;
    if (parseControlValue(c_.id_, s, v)) c_.userSet(v);
  }
  AccessibleValueRange getRange() const override {
    const auto& s = paramSpec(c_.id_);
    return {{s.minValue, s.maxValue}, s.type == ParamType::Int ? 1.0 : (s.maxValue - s.minValue) * tok::keyStep};
  }

 private:
  ContinuousControl& c_;
};

ContinuousControl::ContinuousControl(UiContext& ctx, ParamId id, Form form, Density d)
    : BoundControl(ctx), id_(id), form_(form), density_(d), link_(ctx.proc, id, [this] {
        shown_ = link_.base();
        repaint();
      }) {
  const auto& s = paramSpec(id);
  caption_ = nomenclatureCaption(id, continuousFamily(form, d), juce::String(shortLabel(id)));
  shown_ = link_.base();
  setTitle(s.name);
  setHelpText(s.stableId);
  setDescription(juce::String(s.name) + " (" + s.stableId + ")");
  setWantsKeyboardFocus(true);
  setRepaintsOnMouseActivity(true);
  baseTooltip_ = juce::String(s.name) + "\n" + s.stableId +
                 (form == Form::Rotary ? juce::String::fromUTF8("  |  drag: adjust, Shift: fine, double-click: default, Enter: type a value")
                                       // PLASMA (DB2-08, DB2-09) : interactions réellement disponibles
                                       : juce::String::fromUTF8("  |  click or drag in the channel: adjust, Shift: fine, Alt+click, Delete or menu: default, "
                                                                "double-click the value or press Enter: type a value"));
  if (link_.isTensor()) baseTooltip_ = s.name;
  setTooltip(baseTooltip_);
}

ContinuousControl::~ContinuousControl() {
  if (link_.isTensor()) {
    if (entry_) entry_->onFocusLost = nullptr;
    link_.cancel();
  } else if (dragging_ || wheelGesture_) link_.end();
  if (heldRing_ >= 0) ctx_.proc.modGestureEnd();  // R2-O (O-1g) : geste de la matrice interrompu, fermé (une transaction)
}

void ContinuousControl::finishWavetableGesture() {
  pushArmed_ = false;
  closeWheelGesture();
  if (heldRing_ >= 0) {
    heldRing_ = -1;
    ctx_.proc.modGestureEnd();
    matrixChanged();
  }
  if (dragging_) {
    dragging_ = false;
    if (followDrag_) { shown_ = link_.base(); repaint(); }
    link_.end();
  }
  if (entry_) finishNumericEntry(false);
}

void ContinuousControl::cancelGesture() {
  ++tensorMenu_;
  if (!link_.isTensor() || (!dragging_ && !link_.pending() && !entry_)) return;
  dragging_ = false;
  link_.cancel();
  finishNumericEntry(false);
  shown_ = link_.base();
  repaint();
}

juce::String ContinuousControl::valueText() const {
  if (form_ == Form::Rotary && inactive_) return "OFF";
  auto text = displayValue(id_, shown_);
  return link_.isTensor() ? text + tensorUnit(id_) : text;
}

void ContinuousControl::enableRouteLever() {
  if (routeLever_ || form_ != Form::Rotary) return;
  for (int slot = 0; slot < kMaxRoutes; ++slot) {
    const auto& route = routeSlotInfo(slot);
    if (route.kind != RouteKind::Internal && route.depthParam == id_) { routeSlot_ = slot; break; }
  }
  if (routeSlot_ < 0) return;
  routeLever_ = std::make_unique<RouteLever>(juce::String(paramSpec(id_).name) + " connection");
  routeLever_->setComponentID("cross-route-lever:" + juce::String(paramSpec(id_).stableId));
  routeLever_->onClick = [this] { userSetRouteEnabled(routeLever_->getToggleState()); };
  addAndMakeVisible(*routeLever_);
  layoutNexus();
  layoutRouteLever();
}

bool ContinuousControl::routeLeverOn() const { return routeLever_ && routeLever_->getToggleState(); }
bool ContinuousControl::routeLeverAvailable() const { return routeLever_ && routeLever_->isEnabled(); }
juce::Rectangle<int> ContinuousControl::routeLeverBox() const { return routeLever_ ? routeLever_->getBounds() : juce::Rectangle<int>(); }
juce::Button* ContinuousControl::routeLeverButton() const { return routeLever_.get(); }

void ContinuousControl::updateRouteLever(bool on, bool available, const juce::String& why) {
  if (!routeLever_) return;
  const bool interactive = available && isEnabled();
  if (routeLeverStateValid_ && routeLever_->getToggleState() == on && routeLever_->isEnabled() == interactive && routeLeverReason_ == why) return;
  routeLeverStateValid_ = true;
  routeLeverReason_ = why;
  routeLever_->setToggleState(on, juce::dontSendNotification);
  routeLever_->setEnabled(interactive);
  routeLever_->setTooltip(juce::String(paramSpec(id_).name) + " — " + (on ? "ON" : "OFF") + "\n" +
      (available ? "Switch connection ON/OFF. Depth and assigned modulations are retained." : why));
}

bool ContinuousControl::userSetRouteEnabled(bool enabled) {
  if (!routeLever_ || !routeLeverAvailable() || !isEnabled() || routeSlot_ < 0) return false;
  routeLeverStateValid_ = false;
  closeWheelGesture();
  const auto& info = routeSlotInfo(routeSlot_);
  std::vector<RouteTable::Op> ops;
  const auto routes = ctx_.proc.currentRoutes();
  const auto found = std::find_if(routes.begin(), routes.end(), [&](const Route& route) {
    return route.src == info.src && route.dst == info.dst;
  });
  const bool wasOn = found != routes.end() && found->enabled;
  if (found != routes.end() && wasOn != enabled) ops.push_back(RouteTable::Op::setEnabled(found->id, enabled));
  else if (found == routes.end() && enabled) ops.push_back(RouteTable::Op::add(info.src, info.dst));
  if (!ops.empty()) {
    const auto result = ctx_.proc.applyTopology(ops);
    if (!result.ok) {
      routeLever_->setToggleState(wasOn, juce::dontSendNotification);
      routeLever_->setTooltip(juce::String(result.error));
      return false;
    }
  }
  routeLever_->setToggleState(enabled, juce::dontSendNotification);
  if (!enabled) setInactive(true, "Connection OFF. Use the adjacent lever to enable it.");
  if (ctx_.relayout) ctx_.relayout();
  return true;
}

juce::Rectangle<int> ContinuousControl::dialContentBounds() const {
  auto b = rotaryContentBounds();
  if (selectCrossSlot) return b.withSizeKeepingCentre(42,b.getHeight());
  if (bool(getProperties()["u1Cross"])) {
    if (id_==ParamId::CrossMaster) return b.withSizeKeepingCentre(35+6,b.getHeight());
    if (id_>=ParamId::CrossBusW1 && id_<=ParamId::CrossBusW4)
      return b.withSizeKeepingCentre(34+6,b.getHeight());
  }
  // FM Micro : DAY retire 3 px de chaque côté. Fixer la largeur utile
  // sans déplacer la verticale du centre, la valeur ou le cadre.
  if (bool(getProperties()["u1FmMicro"])) return b.withSizeKeepingCentre(32 + 6, b.getHeight());
  if (bool(getProperties()["u1Moog"]) &&
      (id_ == ParamId::Op1Ratio || id_ == ParamId::Op2Ratio || id_ == ParamId::Op3Ratio || id_ == ParamId::Op4Ratio)) {
    // DAY reserves 56 px vertically for the title, value and margins.
    return b.withSizeKeepingCentre(b.getWidth(), 103 + 56);
  }
  if ((id_ == ParamId::WtX || id_ == ParamId::WtY) && bool(getProperties()["u1Moog"])) {
    // Réserver 100 px au cadran entre le nom et la valeur, indépendamment des anneaux.
    const auto areas = day::workflowNexusAreas(b, nexusSize(density_));
    const int trim = juce::roundToInt((areas.value.getY() - areas.label.getBottom() - 100.f) * .5f);
    if (trim > 0) b = b.reduced(0, trim);
  }
  return b;
}

juce::Rectangle<int> ContinuousControl::rotaryContentBounds() const {
  if (!routeLever_ || selectCrossSlot) return getLocalBounds();
  auto b = getLocalBounds().withTrimmedLeft(22);
  // Dense CROSS cells keep a full-width name above the lever, dial and reading. Modulation
  // rings therefore never squeeze OPn→LEVEL/CHAR into a tiny column beside the dial.
  if (day::workflow(*this) && getHeight() <= 66) b.removeFromTop(std::min(16, b.getHeight()));
  return b;
}

void ContinuousControl::layoutRouteLever() {
  if (!routeLever_) return;
  if (selectCrossSlot) {
    routeLever_->setVisible(false);
    routeLever_->setBounds({});
    return;
  }
  const int h = std::min(34, std::max(24, getHeight() - 12));
  const int y = juce::jlimit(0, std::max(0, getHeight() - h), juce::roundToInt(nexus_.knob.getCentreY()) - h / 2);
  routeLever_->setBounds(0, y, 22, h);
}

void ContinuousControl::setInactive(bool inactive, const juce::String& why) {
  if (inactive == inactive_ && (inactive ? why : juce::String()) == inactiveWhy_) return;
  inactiveWhy_ = inactive ? why : juce::String();  // R2-P : raison courante, même si l'état ne change pas
  inactive_ = inactive;
  const auto& s = paramSpec(id_);
  const juce::String nl = juce::newLine;
  baseTooltip_ = link_.isTensor() ? juce::String(s.name)
                                 : juce::String(s.name) + nl + s.stableId + (inactive ? nl + "INACTIVE: " + why : juce::String());
  refreshTooltip();
  if (form_ == Form::Rotary && inactive_) {
    // Fermer chaque geste une seule fois, avant les notifications qui peuvent rappeler le contrôle.
    // La valeur déjà réglée est conservée ; ni l'inactivité ni la fermeture n'écrivent un défaut.
    const bool endValue = dragging_ || wheelGesture_;
    const bool endMod = heldRing_ >= 0;
    dragging_ = wheelGesture_ = false;
    heldRing_ = -1;
    stopTimer();
    finishNumericEntry(false);
    if (endValue) {
      if (link_.isTensor()) cancelGesture();
      else link_.end();
    }
    if (endMod) {
      ctx_.proc.modGestureEnd();
      matrixChanged();
    }
  }
  repaint();
}

void ContinuousControl::refreshTooltip() {
  // CE-B2-08 : le CC appris (donnée MIDI Learn de 0.4.1) est toujours lisible dans l'infobulle, quel que soit le gabarit
  setTooltip(learnShown_ >= 0 ? baseTooltip_ + juce::newLine + "MIDI Learn: CC" + juce::String(learnShown_) : baseTooltip_);
}

juce::Rectangle<float> ContinuousControl::ccTagBox() const {
  const auto cc = ctx_.learnCc[static_cast<size_t>(idx(id_))];
  if (form_ != Form::Rotary || cc < 0 || density_ == Density::Micro) return {};
  // place libre à gauche du libellé, mesurée selon la mise en page du peintre (une ligne, sinon deux lignes équilibrées)
  const auto size = nexusSize(density_);
  const auto lf = sbd::r2::labelFont(nexusLabelPx(), size == sbd::r2::NexusSize::XL);
  const float W = static_cast<float>(getWidth());
  float wl = sbd::r2::draw::textWidth(lf, caption_);
  if (wl > W - 4.0f && caption_.containsChar(' ')) {
    float best = 1.0e9f;
    for (int k = caption_.indexOfChar(' '); k >= 0; k = caption_.indexOfChar(k + 1, ' '))
      best = std::min(best, std::max(sbd::r2::draw::textWidth(lf, caption_.substring(0, k)), sbd::r2::draw::textWidth(lf, caption_.substring(k + 1))));
    wl = best;
  }
  const float tw = sbd::r2::draw::textWidth(sbd::r2::labelFont(8.5f, true), "CC" + juce::String(static_cast<int>(cc))) + 2.0f;
  const float freeLeft = (W - wl) * 0.5f - 3.0f;  // marge de 3 px avant le libellé centré
  if (2.0f + tw > freeLeft) return {};
  return {2.0f, 0.0f, tw, knobArea().getY()};
}

const char* ContinuousControl::labelFamily() const { return continuousFamily(form_, density_); }

void ContinuousControl::setCaption(const juce::String& c) {
  caption_ = nomenclatureCaption(id_, continuousFamily(form_, density_), c);
  if (form_ != Form::Rotary) layoutPlasma();
  else layoutNexus();
  repaint();
}

int ContinuousControl::labelLines() const { return form_ == Form::LinearH ? 1 : 2; }

// ---------------------------------------------------------------- PLASMA R1 (B2-03.2)
juce::Rectangle<float> ContinuousControl::channelArea() const {
  if (plasma_.r1)
    return sbd::r2::plasmaSlot(plasma_.tpl, form_ == Form::LinearV ? sbd::r2::PlasmaOrientation::Vertical : sbd::r2::PlasmaOrientation::Horizontal,
                               plasma_.compact);
  return knobArea();  // rendu 0.4.1 : correspondance historique sur la zone du rail
}

juce::Rectangle<float> ContinuousControl::manipulationArea() const {
  // DB2-08 : la zone active des gestes est la zone de manipulation du rendu
  if (form_ == Form::Rotary || plasma_.r1) return knobArea();  // R1 : canal élargi à l'empreinte du curseur
  // rendu 0.4.1 (gabarit R1 bloqué, CE-B2-02) : rail et empreinte de la poignée (28 x 8 vertical, 8 x 20 horizontal)
  // ... bornée par la sérigraphie et la fenêtre de valeur (DB2-08 : aucun recouvrement de ces zones)
  const auto a = knobArea();
  if (form_ == Form::LinearV) {
    auto z = a.withSizeKeepingCentre(std::min(28.0f, a.getWidth()), a.getHeight() + 8.0f);
    return z.withTop(std::max(z.getY(), labelArea().getBottom())).withBottom(std::min(z.getBottom(), valueArea().getY()));
  }
  auto z = a.withSizeKeepingCentre(a.getWidth() + 8.0f, std::min(20.0f, a.getHeight()));
  return z.withLeft(std::max(z.getX(), labelArea().getRight())).withRight(std::min(z.getRight(), valueArea().getX()));
}

void ContinuousControl::resized() {
  if (link_.isTensor()) cancelGesture();
  if (form_ != Form::Rotary) layoutPlasma();
  else layoutNexus();
  layoutRouteLever();
}

void ContinuousControl::layoutNexus() {
  // mise en page du libellé et zone du bouton : mesures de texte faites ici, une fois, et non à chaque peinture (GC-01)
  nexus_.bounds = getLocalBounds();
  nexus_.caption = caption_;
  if (link_.isTensor()) {
    nexus_.px = 9.6f;
    nexus_.knob = juce::Rectangle<float>(38.f, 38.f).withCentre({static_cast<float>(getWidth()) * .5f, 21.f});
    return;
  }
  const auto size = nexusSize(density_);
  const float family = bool(getProperties()["u1FmMicro"]) ? 9.6f : day::workflow(*this) ? (getHeight() >= 120 ? 16.f : 12.5f) : critical_ ? std::max(sbd::r2::nexusFamilyLabelPx(size), sbd::r2::tok2::fontCritical) : sbd::r2::nexusFamilyLabelPx(size);
  const auto content = rotaryContentBounds();
  const float w = routeLever_ && day::workflow(*this) ? static_cast<float>(getWidth()) - 6.f :
      day::workflow(*this) ? day::workflowNexusAreas(content, nexusSize(density_), ctx_.modRings ? int(routeRaw_.size()) : 0).label.getWidth() : static_cast<float>(content.getWidth()) - 4.0f;
  nexus_.px = tok::fontMicro;
  for (float px = family; px >= tok::fontMicro - 1.0e-3f; px -= 0.5f)
    if (sbd::r2::draw::fitsText(sbd::r2::labelFont(px, size == sbd::r2::NexusSize::XL), caption_, w, true)) {
      nexus_.px = px;
      break;
    }
  sbd::r2::nexusLabelLayout(content, size, caption_, nexus_.px, nexus_.lines, nexus_.split);
  if (day::workflow(*this)) { nexus_.lines = 1; nexus_.split = -1; }
  nexus_.knob = day::workflow(*this) ? day::workflowNexusAreas(dialContentBounds(), size, ctx_.modRings ? int(routeRaw_.size()) : 0).knob : sbd::r2::nexusKnobAreaLines(content, size, nexus_.lines == 2, nexus_.px, size == sbd::r2::NexusSize::Micro);  // Q-8
  if (day::workflow(*this) && bool(getProperties()["u1Cross"]) && dialContentBounds()!=content)
    nexus_.knob=nexus_.knob.withCentre(day::workflowNexusAreas(content,size).knob.getCentre());
  layoutRouteLever();
}

void ContinuousControl::layoutPlasma() {
  // CE-B2-02 : gabarit choisi par la surface utile réelle (la cellule de production), aux dimensions normatives R1, sans
  // déformation ; STANDARD si 64 x 180 tient, sinon COMPACT si 48 x 150 tient ; horizontal : hauteur 44, largeur de la
  // cellule. Le libellé et TOUTES les valeurs représentables doivent tenir dans les zones du gabarit, au même corps.
  plasma_ = {};
  const auto lb = getLocalBounds();
  if (form_ == Form::LinearV) {
    const bool standard = lb.getWidth() >= 64 && lb.getHeight() >= 180;
    const bool compact = !standard && lb.getWidth() >= 48 && lb.getHeight() >= 150;
    if (!standard && !compact) {
      plasma_.why = "cell " + juce::String(lb.getWidth()) + " x " + juce::String(lb.getHeight()) + ": neither STANDARD 64 x 180 nor COMPACT 48 x 150";
      return;
    }
    plasma_.compact = compact;
    plasma_.tpl = lb.withSizeKeepingCentre(compact ? 48 : 64, compact ? 150 : 180);
  } else {
    if (lb.getHeight() < 44) {
      plasma_.why = "cell height " + juce::String(lb.getHeight()) + " < 44";
      return;
    }
    plasma_.tpl = lb.withSizeKeepingCentre(lb.getWidth(), 44);
  }
  const auto vf = sbd::r2::valueFont(10.0f);
  const float vw = valueArea().getWidth();
  const auto& s = paramSpec(id_);
  float worst = 0.0f;
  juce::String worstText;
  for (int k = -3; k <= 400; ++k) {  // bornes, défaut, puis 401 valeurs régulières : toutes les formes d'affichage
    const float v = k == -3 ? s.minValue : (k == -2 ? s.maxValue : (k == -1 ? s.defaultValue : link_.fromNorm(static_cast<float>(k) / 400.0f)));
    const juce::String t(displayValue(id_, v));
    const float w = sbd::r2::draw::textWidth(vf, t);
    if (w > worst) {
      worst = w;
      worstText = t;
    }
  }
  const auto lf = sbd::r2::labelFont(labelSize());
  const float lw = form_ == Form::LinearV ? static_cast<float>(plasma_.tpl.getWidth()) - 2.0f : std::round(static_cast<float>(plasma_.tpl.getWidth()) * 0.30f) - 6.0f;
  const juce::String tplName = plasma_.compact ? "COMPACT 48 x 150" : (form_ == Form::LinearV ? "STANDARD 64 x 180" : "horizontal h44");
  if (worst > vw) {
    plasma_.tpl = {};
    plasma_.compact = false;
    plasma_.why = tplName + juce::String::fromUTF8(": value “") + worstText + juce::String::fromUTF8("” (") + juce::String(worst, 1) +
                  juce::String::fromUTF8(" px) > value window (") + juce::String(vw, 1) + " px)";
    return;
  }
  if (!sbd::r2::draw::fitsText(lf, caption_, lw, true)) {
    plasma_.tpl = {};
    plasma_.compact = false;
    plasma_.why = tplName + juce::String::fromUTF8(": label “") + caption_ + juce::String::fromUTF8("” > template legend");
    return;
  }
  plasma_.r1 = true;
}

juce::StringArray ContinuousControl::plasmaGraduations() const {
  // Graduations réparties régulièrement de la borne basse à la borne haute (contrat du peintre) : leur texte doit être la
  // valeur réelle à cette position. Contenu R1 des planches gelées quand il est exact pour la plage réelle (BALANCE :
  // WT / 0 / FM ; plages 0..1 : 0 / .5 / 1) ; sinon bornes et milieu réels, format compact.
  const juce::String sid(paramSpec(id_).stableId);
  if (sid == "perf.balance") return {"WT", "0", "FM"};
  juce::StringArray g;
  for (float n : {0.0f, 0.5f, 1.0f}) {
    const float v = link_.fromNorm(n);
    juce::String t = std::abs(v - std::round(v)) < 1.0e-4f ? juce::String(static_cast<int>(std::lround(v))) : juce::String(v, 2).trimCharactersAtEnd("0");
    if (t.startsWith("0.")) t = t.substring(1);
    if (t.startsWith("-0.")) t = "-" + t.substring(2);
    if (t.startsWith("-")) t = juce::String::fromUTF8("\xe2\x88\x92") + t.substring(1);
    else if (bipolar(id_) && v > 0.0f) t = "+" + t;
    g.add(t);
  }
  return g;
}
float ContinuousControl::labelSize() const {
  const float family = density_ == Density::XL ? tok::fontTitle : (density_ == Density::Micro ? 10.0f : tok::fontLabel);
  return critical_ ? std::max(family, sbd::r2::tok2::fontCritical) : family;
}
void ContinuousControl::setCritical(bool critical) {
  if (critical_ == critical) return;
  critical_ = critical;
  nexus_.bounds = {};  // mise en page à refaire
  resized();
  repaint();
}
float ContinuousControl::labelPxRequested() const {
  if (link_.isTensor()) return 9.6f;
  if (form_ == Form::Rotary) {
    const float family = sbd::r2::nexusFamilyLabelPx(nexusSize(density_));
    return critical_ ? std::max(family, sbd::r2::tok2::fontCritical) : family;
  }
  return labelSize();
}
float ContinuousControl::labelPxUsed() const { return form_ == Form::Rotary ? nexusLabelPx() : labelSize(); }

juce::Rectangle<float> ContinuousControl::labelArea() const {
  if (link_.isTensor()) return {0.f, 40.f, float(getWidth()), 16.f};
  if (routeLever_ && day::workflow(*this) && !getProperties().contains("u1Moog"))
    return getLocalBounds().toFloat().reduced(3.f).withHeight(getHeight() < 86 ? 15.f : 19.f);
  if (form_ == Form::Rotary && day::workflow(*this)) {
    const auto size = nexusSize(density_);
    auto label = day::workflowNexusAreas(rotaryContentBounds(), size, ctx_.modRings ? int(routeRaw_.size()) : 0).label;
    if (bool(getProperties()["u1FmMicro"]) || (getProperties().contains("u1Moog") && ctx_.modRings && !routeRaw_.empty() && isEnabled())) {
      // WAVETABLE : réserver dès le premier anneau le dégagement du troisième,
      // y compris pendant la prise. La géométrie des cadrans reste indépendante.
      const auto outer = sbd::r2::nexusRingGeo(knobArea(), size, sbd::r2::kNexusRingsShown - 1);
      const auto top = outer.centre.y - outer.radius - std::max(outer.dot, (outer.thickness + 1.f) * .5f);
      label = label.withTop(0.f).withBottom(std::floor(top));
      if (routeRaw_.size() > size_t(sbd::r2::kNexusRingsShown))
        label.setRight(sbd::r2::nexusPlusArea(label).getX());
    }
    return label;
  }
  if (form_ == Form::Rotary) return getLocalBounds().toFloat().withBottom(knobArea().getY());
  if (plasma_.r1) {  // sérigraphie du gabarit R1 (peintre : 30 px en vertical, 30 % de la largeur en horizontal)
    const auto t = plasma_.tpl.toFloat();
    return form_ == Form::LinearV ? t.withHeight(30.0f) : t.withWidth(std::round(t.getWidth() * 0.30f));
  }
  auto r = getLocalBounds().toFloat().reduced(2.0f);
  if (form_ == Form::LinearH) return r.removeFromLeft(r.getWidth() * 0.34f);
  const float lh = labelSize() * 1.18f * static_cast<float>(labelLines());
  return r.removeFromTop(lh);
}
juce::Rectangle<float> ContinuousControl::valueArea() const {
  if (link_.isTensor()) return {static_cast<float>(getWidth()) * .5f - 25.f, 56.5f, 50.f, 14.5f};
  if (form_ == Form::Rotary && day::workflow(*this)) return day::workflowNexusAreas(rotaryContentBounds(), nexusSize(density_), ctx_.modRings ? int(routeRaw_.size()) : 0).value;
  if (form_ == Form::Rotary) return sbd::r2::nexusValueArea(rotaryContentBounds(), nexusSize(density_));
  if (!plasma_.tpl.isEmpty()) {  // fenêtre de valeur du peintre PLASMA R1 (aussi pour vérifier si la valeur y tient)
    const auto t = plasma_.tpl.toFloat();
    if (form_ == Form::LinearV) return t.withTop(t.getBottom() - 17.0f).reduced(2.0f, 1.0f);
    return t.withLeft(t.getRight() - 52.0f).reduced(1.0f, 10.0f);
  }
  auto r = getLocalBounds().toFloat().reduced(2.0f);
  const float vh = valueFont(density_) + 5.0f;
  if (form_ == Form::LinearH) {
    r.removeFromLeft(r.getWidth() * 0.34f);
    return r.removeFromRight(r.getWidth() * 0.36f);
  }
  return r.removeFromBottom(vh);
}
juce::Rectangle<float> ContinuousControl::knobArea() const {
  if (form_ == Form::Rotary) {
    (void)nexusLabelPx();  // mise en page à jour
    return nexus_.knob;
  }
  if (plasma_.r1) {  // zone de manipulation (DB2-08) : le canal élargi à l'empreinte du curseur R1 (24 x 10)
    const auto s = channelArea();
    return form_ == Form::LinearV ? s.withSizeKeepingCentre(24.0f, s.getHeight() + 10.0f) : s.withSizeKeepingCentre(s.getWidth() + 10.0f, 24.0f);
  }
  auto r = getLocalBounds().toFloat().reduced(2.0f);
  if (form_ == Form::LinearH) {
    r.removeFromLeft(r.getWidth() * 0.34f);
    r.removeFromRight(r.getWidth() * 0.36f);
    return r.reduced(4.0f, 0.0f);
  }
  r.removeFromTop(labelArea().getHeight() + 1.0f);
  r.removeFromBottom(valueArea().getHeight() + 1.0f);
  return r;
}

float ContinuousControl::nexusLabelPx() const {
  if (nexus_.bounds != getLocalBounds() || nexus_.caption != caption_) const_cast<ContinuousControl*>(this)->layoutNexus();  // sûreté
  return nexus_.px;
}

bool ContinuousControl::textFits() const {
  if (link_.isTensor()) {
    const auto& paint = day::painter();
    const auto& s = paramSpec(id_);
    const auto value = valueArea();
    if (!getLocalBounds().toFloat().contains(value) || !getLocalBounds().toFloat().contains(knobArea())) return false;
    const auto font = paint.font(10.5f);
    for (float v : {s.minValue, s.maxValue, s.defaultValue, shown_})
      if (juce::GlyphArrangement::getStringWidth(font, displayValue(id_, v) + tensorUnit(id_)) > value.getWidth() - 2)
        return false;
    // Inter reste au corps 9,6. Le peintre resserre horizontalement le
    // libellé OUTPUT LEVEL dans sa cellule sans en retrancher un caractère.
    const auto label = paint.font(nexusLabelPx(), day::Face::label, 0.f);
    return juce::GlyphArrangement::getStringWidth(label, caption_) * .85f <= labelArea().getWidth();
  }
  if (plasma_.r1) {  // PLASMA R1 : libellé et valeurs vérifiés au choix du gabarit ; valeur courante revérifiée
    return sbd::r2::draw::textWidth(sbd::r2::valueFont(10.0f), displayValue(id_, shown_)) <= valueArea().getWidth();
  }
  if (form_ == Form::Rotary) {  // NEXUS R1 : sérigraphie sur deux lignes au plus, au-dessus du plancher ; valeurs extrêmes dans la fenêtre
    const auto size = nexusSize(density_);
    const float px = nexusLabelPx();
    if (!sbd::r2::draw::fitsText(sbd::r2::labelFont(px, size == sbd::r2::NexusSize::XL), caption_, static_cast<float>(getWidth()) - 4.0f, true))
      return false;
    const auto& s = paramSpec(id_);
    const auto f = sbd::r2::valueFont(sbd::r2::nexusValuePx(size));
    const float vw = valueArea().getWidth();
    for (float v : {s.minValue, s.maxValue, s.defaultValue, shown_})
      if (sbd::r2::draw::textWidth(f, displayValue(id_, v)) > vw) return false;
    return true;
  }
  juce::StringArray lines;
  float sz = 0.0f;
  const auto la = labelArea();
  if (!layoutLabel(caption_, la.getWidth(), labelLines(), labelSize(), lines, sz)) return false;
  const auto& s = paramSpec(id_);
  const auto f = numFont(valueFont(density_));
  const float vw = valueArea().getWidth();
  for (float v : {s.minValue, s.maxValue, s.defaultValue, shown_})
    if (juce::GlyphArrangement::getStringWidth(f, displayValue(id_, v)) > vw) return false;
  return true;
}

void ContinuousControl::paint(juce::Graphics& g) {
  if (link_.isTensor()) {
    const auto& paint = day::painter();
    const bool focus = sbd::ui::focusShown(*this, false);
    const auto state = inactive_ ? day::State::inactive : day::state(!isEnabled(), dragging_, isMouseOver(), focus);
    paint.dial(g, knobArea().getCentre(), 15.5f, 11.f, shownNorm(), 0.f, day::tensorArc, state, day::DialStyle::tensor);
    paint.text(g, labelArea(), caption_, nexusLabelPx(), day::graphite, day::Face::label, juce::Justification::centred, 0.f);
    paint.value(g, valueArea(), valueText(), !isEnabled());
    if (focus) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.f), 4.f, 1.4f);
    }
    return;
  }
  if (plasma_.r1) {  // PLASMA R1 (B2-03.2) : peintre partagé, gabarit normatif dans la cellule, données publiées seulement
    sbd::r2::PlasmaView v;
    v.orientation = form_ == Form::LinearV ? sbd::r2::PlasmaOrientation::Vertical : sbd::r2::PlasmaOrientation::Horizontal;
    v.domain = r2Domain(domainOf(id_));
    v.label = caption_;
    v.labelPx = labelSize();
    v.graduations = plasmaGraduations();
    v.compact = plasma_.compact;
    v.norm = link_.toNorm(shown_);
    if (effNorm_ >= 0.0f) v.effective = effNorm_;
    v.bipolar = bipolar(id_);
    v.zeroNorm = v.bipolar ? link_.toNorm(0.0f) : 0.0f;
    v.valueText = displayValue(id_, shown_);
    v.disabled = !isEnabled();
    v.hover = isMouseOverOrDragging();
    v.focus = sbd::ui::focusShown(*this, false);
    v.pressed = dragging_ || wheelGesture_;
    sbd::r2::paintPlasma(g, plasma_.tpl, v);
    return;
  }
  if (form_ == Form::Rotary) {
    sbd::r2::NexusView v;  // vue du peintre partagé : données publiées seulement (Base, Effective, routes configurées)
    v.size = nexusSize(density_);
    v.domain = r2Domain(domainOf(id_));
    v.vividArc = vivid_;
    v.inactiveRedCap = redCap_;
    v.label = caption_;
    v.labelPx = nexusLabelPx();
    v.labelBelow = v.size == sbd::r2::NexusSize::Micro;  // Q-8 (décision du 2026-12-04) : boutons du produit, nom dessous
    v.labelLines = nexus_.lines;  // mise en page calculée au redimensionnement (même règle que le peintre)
    v.labelSplit = nexus_.split;
    v.norm = needleNorm();
    if (effNorm_ >= 0.0f) v.effective = effNorm_;
    v.bipolar = bipolar(id_);
    v.zeroNorm = v.bipolar ? link_.toNorm(0.0f) : 0.0f;
    const auto& spec = paramSpec(id_);
    for (float off : routeOffsets_) v.routeDepths.push_back(link_.toNorm(juce::jlimit(spec.minValue, spec.maxValue, shown_ + off)) - v.norm);
    if (ctx_.modRings) {  // R2-O (O-1, O-1i) : un anneau par liaison, sur toute sa course ; point à la valeur atteinte
      v.modRings = true;
      for (size_t k = 0; k < routeRaw_.size(); ++k) {
        const float d = (heldRing_ == static_cast<int>(k)) ? heldRaw_ : routeRaw_[k];
        const auto& c = routeCourse_[k];
        sbd::r2::NexusView::Ring ring;
        ring.toNorm = link_.toNorm(modReach(id_, shown_, c.atMax * d));
        ring.colour = tok::modRing;  // O-1k (MO-COL-01) : une seule couleur, qui tranche avec les arcs de valeur
        ring.loNorm = link_.toNorm(modReach(id_, shown_, std::min(c.lo * d, c.hi * d)));
        ring.hiNorm = link_.toNorm(modReach(id_, shown_, std::max(c.lo * d, c.hi * d)));
        v.rings.push_back(ring);
      }
      v.heldRing = heldRing_;
    }
    v.valueText = displayValue(id_, shown_);
    v.inactive = inactive_;
    v.inactiveText = nomenclatureText("state.inactive", nomen::kState, "INACTIF");  // validé : INACTIVE (B2-04)
    v.entry = false;  // la saisie numérique est un champ de texte posé sur la fenêtre de valeur
    v.disabled = !isEnabled();
    v.hover = isMouseOverOrDragging();
    v.focus = sbd::ui::focusShown(*this, false);
    v.pressed = dragging_ || wheelGesture_;
    if (day::active(*this)) {
      // PERFORMANCE porte un champ de nom éditable distinct, aux mêmes coordonnées.
      // Il dessine seul le nom des quatre macros.
      if (id_ >= ParamId::Macro1 && id_ <= ParamId::Macro4) v.label.clear();
      const bool moog = bool(getProperties()["u1Moog"]);
      const bool fmMicro = bool(getProperties()["u1FmMicro"]);
      if (moog || fmMicro || (routeLever_ && day::workflow(*this))) v.label.clear();
      const auto accent = getProperties().contains("processInk") ? juce::Colour(juce::uint32(int(getProperties()["processInk"])))
                                                               : day::componentAccent(*this, v.domain);
      const auto dial = dialContentBounds();
      decltype(v.rings) waveRings;
      if (getProperties().contains("u1Moog") && !v.rings.empty() && !v.disabled) {
        // Peindre le nom dans sa bande et les anneaux au-dessus des graduations.
        waveRings.swap(v.rings);
        v.label.clear();
      }
      if (dial != rotaryContentBounds()) {
        // X/Y : seul le cadran change de diamètre. Conserver la valeur et le focus
        // dans leurs zones historiques, qui sont aussi celles de la saisie.
        const bool focused = v.focus;
        v.focus = false;
        {
          juce::Graphics::ScopedSaveState saved(g);
          const auto field = day::workflowNexusAreas(dial, v.size).value;
          g.excludeClipRegion(field.expanded(1.f).getSmallestIntegerContainer());
          if (bool(getProperties()["u1Cross"])) {
            const auto offset=knobArea().getCentre()-day::workflowNexusAreas(dial,v.size).knob.getCentre();
            g.addTransform(juce::AffineTransform::translation(offset.x,offset.y));
          }
          day::nexus(g, dial, v, accent, true);
        }
        day::painter().value(g, valueArea(), v.disabled ? juce::String::fromUTF8("—") :
                            sbd::r2::nexusShownValue(v, v.pressed), v.disabled);
        if (focused) {
          g.setColour(day::graphite);
          g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),4,1.4f);
        }
      } else {
        day::nexus(g, dial, v, accent, day::workflow(*this));
      }
      if (moog) {
        const auto geo = sbd::r2::nexusKnobGeo(knobArea(), v.size, v.vividArc);
        const auto c = geo.centre;
        const float radius = geo.faceR;
        const auto circle = [c](float r) { return juce::Rectangle<float>(2*r,2*r).withCentre(c); };
        const auto ray = [c](float r, float a) { return c.getPointOnCircumference(r,a); };
        g.setColour(juce::Colour(0xff14191c));
        g.fillEllipse(circle(radius));
        for (int i=0;i<36;++i) {
          const float angle = juce::MathConstants<float>::twoPi*i/36.f;
          g.setColour(juce::Colour(0xff41494e));
          g.drawLine({ray(radius*.69f,angle),ray(radius*.97f,angle)},1.6f);
        }
        // Même gris OFF que Paint::dialShell, sur le centre des seuls axes WAVETABLE.
        const bool axisOff = v.inactive && (bool(getProperties()["u1Cross"]) || id_==ParamId::WtX || id_==ParamId::WtY || id_==ParamId::WtZ);
        if (axisOff)
          g.setGradientFill(juce::ColourGradient(juce::Colour(0xff6a7b89),c.x,c.y-radius*.58f,
                                                  juce::Colour(0xff55656f),c.x,c.y+radius*.58f,false));
        else
          g.setGradientFill(juce::ColourGradient(day::titanium,c.x-radius*.5f,c.y-radius*.5f,
                                                  juce::Colours::white,c.x+radius*.4f,c.y+radius*.4f,false));
        g.fillEllipse(circle(radius*.58f));
        if (axisOff) {
          // Rétablir l’index OFF de Paint::dial recouvert par le capuchon.
          const float inner = std::max(1.f, radius - 1.5f);
          const auto angle = sbd::r2::nexusAngle(0.f);
          g.setColour(day::ceramic);
          g.drawLine({ray(inner*.36f,angle),ray(inner*.85f,angle)},1.8f);
        } else {
          const auto angle=sbd::r2::nexusAngle(v.norm);
          g.setColour(day::graphite);
          g.drawLine({ray(radius*.18f,angle),ray(radius*.57f,angle)},2.f);
          g.setColour(juce::Colours::white);
          g.drawLine({ray(radius*.61f,angle),ray(radius*.96f,angle)},2.f);
        }
        const int steps = id_ == ParamId::WtCoarse || id_ == ParamId::WtFine ? 8 : 10;
        g.setColour(day::smoke);
        for (int j=0;j<=steps;++j) {
          const float theta=sbd::r2::nexusAngle(float(j)/steps);
          g.drawLine({ray(geo.arcR+3,theta),ray(geo.arcR+6,theta)},1.f);
        }
      }
      if (!waveRings.empty()) {
        using namespace sbd::r2;
        const auto label = labelArea();
        if (int(waveRings.size()) > kNexusRingsShown) {
          const auto plus = label.withX(label.getRight()).withWidth(19.f);
          day::painter().text(g,plus,"+"+juce::String(int(waveRings.size())-kNexusRingsShown),9.5f,day::modulation);
        }
        g.setColour(day::ceramic);
        g.fillRoundedRectangle(label.reduced(2,0),2);
        if (!v.inactive) {
          for (int i=0; i<std::min(kNexusRingsShown,int(waveRings.size())); ++i) {
            const auto& ring = waveRings[size_t(i)];
            const auto r = nexusRingGeo(knobArea(),v.size,i);
            draw::arc(g,r.centre,r.radius,nexusAngle(ring.loNorm),nexusAngle(ring.hiNorm),
                      r.thickness+(v.heldRing==i ? 1.f : 0.f),day::modulation);
            const auto end = r.centre.getPointOnCircumference(r.radius,nexusAngle(ring.toNorm));
            g.setColour(day::modulation);
            g.fillEllipse(end.x-r.dot,end.y-r.dot,2*r.dot,2*r.dot);
          }
        }
      }
      if (selectCrossSlot && routeLeverOn()) {
        g.setColour(day::violet);
        g.drawEllipse(knobArea().reduced(1.f),2.f);
      }
      if (!selectCrossSlot && (moog || fmMicro || !waveRings.empty()))
        day::painter().text(g, labelArea(), caption_, nexusLabelPx(), day::graphite, moog ? day::Face::bold : day::Face::label);
      if (routeLever_ && !moog && !selectCrossSlot && day::workflow(*this))
        day::painter().text(g, labelArea(), caption_, nexusLabelPx(), day::graphite.withMultipliedAlpha(isEnabled() ? 1.f : .48f));
    } else
      sbd::r2::paintNexus(g, rotaryContentBounds(), v);
    // CE-B2-08 : indicateur MIDI Learn conservé (donnée de 0.4.1), corps 8,5 gras des marqueurs R1 (« +n », « INACTIVE »),
    // dans la sérigraphie à gauche du libellé quand la place est libre ; sinon infobulle seulement (arbitrage DB2-10) ;
    // masqué en Micro comme en 0.4.1 ; écart d'intégration mineur EC-21
    const auto tag = ccTagBox();
    if (!tag.isEmpty()) {
      g.setFont(sbd::r2::labelFont(8.5f, true));
      g.setColour(isEnabled() ? tok::textDim : tok::textMute);
      g.drawText("CC" + juce::String(static_cast<int>(ctx_.learnCc[static_cast<size_t>(idx(id_))])), tag, juce::Justification::centredLeft, false);
    }
    return;
  }
  const auto accent = accentOf(domainOf(id_));
  const bool on = isEnabled() && !inactive_;
  drawLabel(g, caption_, labelArea(), labelLines(), labelSize(), on ? tok::text : tok::textMute,
            form_ == Form::LinearH ? juce::Justification::centredLeft : juce::Justification::centredTop);
  if (form_ == Form::Rotary) paintRotary(g, knobArea());
  else paintLinear(g, knobArea());
  // valeur Base (texte + unité) ; Effective en second texte si modulée
  const auto va = valueArea();
  g.setColour(tok::glass);
  g.fillRoundedRectangle(va, tok::radiusSmall);
  g.setColour(sbd::ui::focusShown(*this, false) ? tok::focus : tok::glassEdge);
  g.drawRoundedRectangle(va.reduced(0.5f), tok::radiusSmall, sbd::ui::focusShown(*this, false) ? 1.4f : 1.0f);
  g.setColour(on ? tok::text : tok::textMute);
  g.setFont(numFont(valueFont(density_)));
  g.drawText(displayValue(id_, shown_), va, juce::Justification::centred, false);
  // marqueurs : modulations globales, MIDI Learn (texte, jamais seulement la couleur)
  const auto i = static_cast<size_t>(idx(id_));
  juce::String tag;
  if (ctx_.modCount[i] > 0) tag << "M" << static_cast<int>(ctx_.modCount[i]);
  if (ctx_.learnCc[i] >= 0) tag << (tag.isEmpty() ? "" : " ") << "CC" << ctx_.learnCc[i];
  if (inactive_) {
    const auto word = nomenclatureText("state.inactive", nomen::kState, "INACTIF");  // validé : INACTIVE (B2-04)
    tag = tag.isEmpty() ? word : tag + " " + word;
  }
  if (tag.isNotEmpty() && (density_ != Density::Micro || inactive_)) {
    g.setFont(uiFont(9.5f, true));
    g.setColour(inactive_ ? tok::textDim : tok::mod);
    auto kr = knobArea();
    g.drawText(tag, kr.removeFromTop(12.0f).removeFromRight(std::min(kr.getWidth(), 64.0f)), juce::Justification::topRight, false);
  }
  juce::ignoreUnused(accent);
}

void ContinuousControl::paintRotary(juce::Graphics& g, juce::Rectangle<float> a) {
  const auto accent = accentOf(domainOf(id_));
  const float r = std::max(6.0f, std::min(a.getWidth(), a.getHeight()) * 0.5f - 1.0f);
  const auto c = a.getCentre();
  const float a0 = juce::MathConstants<float>::pi * -0.75f, a1 = juce::MathConstants<float>::pi * 0.75f;
  const float n = link_.toNorm(shown_);
  const float ang = a0 + n * (a1 - a0);
  // cavité carbone + anneau de piste
  g.setColour(tok::carbon);
  g.fillEllipse(c.x - r, c.y - r, 2 * r, 2 * r);
  juce::Path trackP;
  trackP.addCentredArc(c.x, c.y, r * 0.86f, r * 0.86f, 0.0f, a0, a1, true);
  g.setColour(tok::track.brighter(0.25f));
  g.strokePath(trackP, juce::PathStrokeType(r * 0.13f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
  // arc Base (depuis le centre pour un paramètre bipolaire)
  const float from = bipolar(id_) ? a0 + link_.toNorm(0.0f) * (a1 - a0) : a0;
  juce::Path base;
  base.addCentredArc(c.x, c.y, r * 0.86f, r * 0.86f, 0.0f, std::min(from, ang), std::max(from, ang), true);
  g.setColour(isEnabled() && !inactive_ ? accent : tok::textMute);
  g.strokePath(base, juce::PathStrokeType(r * 0.13f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
  // corps titane usiné
  const float br = r * 0.64f;
  juce::ColourGradient grad(tok::titanium.brighter(0.18f), c.x, c.y - br, tok::titanium.darker(0.45f), c.x, c.y + br, false);
  g.setGradientFill(grad);
  g.fillEllipse(c.x - br, c.y - br, 2 * br, 2 * br);
  g.setColour(tok::panelEdge.brighter(0.3f));
  g.drawEllipse(c.x - br, c.y - br, 2 * br, 2 * br, 1.0f);
  // index
  g.setColour(tok::text);
  g.drawLine(c.x + br * 0.25f * std::sin(ang), c.y - br * 0.25f * std::cos(ang), c.x + br * 0.92f * std::sin(ang),
             c.y - br * 0.92f * std::cos(ang), density_ == Density::Micro ? 1.6f : 2.2f);
  // Effective : anneau extérieur fin + point, couleur modulation (distinct de la Base)
  if (effNorm_ >= 0.0f) {
    const float ea = a0 + effNorm_ * (a1 - a0);
    juce::Path e;
    e.addCentredArc(c.x, c.y, r, r, 0.0f, std::min(ang, ea), std::max(ang, ea), true);
    g.setColour(tok::mod.withAlpha(0.9f));
    g.strokePath(e, juce::PathStrokeType(1.6f));
    g.fillEllipse(c.x + r * std::sin(ea) - 2.6f, c.y - r * std::cos(ea) - 2.6f, 5.2f, 5.2f);
  }
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawEllipse(c.x - r - 1.5f, c.y - r - 1.5f, 2 * r + 3, 2 * r + 3, 1.0f);
  }
}

void ContinuousControl::paintLinear(juce::Graphics& g, juce::Rectangle<float> a) {
  const auto accent = accentOf(domainOf(id_));
  const bool vert = form_ == Form::LinearV;
  const float n = link_.toNorm(shown_);
  auto rail = vert ? a.withSizeKeepingCentre(std::min(16.0f, a.getWidth()), a.getHeight()) : a.withSizeKeepingCentre(a.getWidth(), std::min(14.0f, a.getHeight()));
  g.setColour(tok::carbon);
  g.fillRoundedRectangle(rail, 3.0f);
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(rail.reduced(0.5f), 3.0f, 1.0f);
  // mesure réelle (sortie) : colonne fine dans le rail, distincte de la membrane Base
  if (meter_) {
    const float m = juce::jlimit(0.0f, 1.0f, (meterDb_ + 60.0f) / 66.0f);
    auto mr = rail.reduced(3.0f);
    mr = vert ? mr.removeFromBottom(mr.getHeight() * m).removeFromLeft(3.0f) : mr.removeFromLeft(mr.getWidth() * m).removeFromTop(3.0f);
    g.setColour(meterDb_ > 0.0f ? tok::alert : tok::text.withAlpha(0.7f));
    g.fillRect(mr);
  }
  // membrane Base
  const float from = bipolar(id_) ? link_.toNorm(0.0f) : 0.0f;
  auto inner = rail.reduced(vert ? 5.0f : 2.0f, vert ? 2.0f : 4.0f);
  juce::Rectangle<float> mem;
  if (vert) {
    const float y0 = inner.getBottom() - inner.getHeight() * std::max(from, n), y1 = inner.getBottom() - inner.getHeight() * std::min(from, n);
    mem = {inner.getX(), y0, inner.getWidth(), y1 - y0};
  } else {
    const float x0 = inner.getX() + inner.getWidth() * std::min(from, n), x1 = inner.getX() + inner.getWidth() * std::max(from, n);
    mem = {x0, inner.getY(), x1 - x0, inner.getHeight()};
  }
  g.setColour((isEnabled() ? accent : tok::textMute).withAlpha(0.85f));
  g.fillRoundedRectangle(mem, 2.0f);
  // poignée titane
  const float p = vert ? inner.getBottom() - inner.getHeight() * n : inner.getX() + inner.getWidth() * n;
  auto h = vert ? juce::Rectangle<float>(a.getCentreX() - 14.0f, p - 4.0f, 28.0f, 8.0f) : juce::Rectangle<float>(p - 4.0f, a.getCentreY() - 10.0f, 8.0f, 20.0f);
  g.setColour(tok::titanium.brighter(0.2f));
  g.fillRoundedRectangle(h, 2.0f);
  g.setColour(tok::text);
  if (vert) g.drawLine(h.getX() + 3, p, h.getRight() - 3, p, 1.4f);
  else g.drawLine(p, h.getY() + 3, p, h.getBottom() - 3, 1.4f);
  if (effNorm_ >= 0.0f) {
    const float e = vert ? inner.getBottom() - inner.getHeight() * effNorm_ : inner.getX() + inner.getWidth() * effNorm_;
    g.setColour(tok::mod);
    if (vert) g.fillRect(rail.getRight() + 2.0f, e - 1.5f, 6.0f, 3.0f);
    else g.fillRect(e - 1.5f, rail.getBottom() + 2.0f, 3.0f, 6.0f);
  }
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(rail.expanded(2.0f), 3.0f, 1.0f);
  }
}

void ContinuousControl::refreshRouteDepths() {
  ringMask_ = ctx_.tensorMask;
  tensorSources_ = 0;
  const auto previousCount = routeRaw_.size();
  routeOffsets_.clear();
  routeCourse_.clear();
  routeSources_.clear();
  routeIds_.clear();
  routeRaw_.clear();
  const auto& spec = paramSpec(id_);
  for (const auto& r : ctx_.mod.routes)
    if (r.dest == id_ && r.enabled) {
      const float d = r.invert ? -r.depth : r.depth;
      routeOffsets_.push_back(d * spec.modScale);  // marques R1 (inchangées)
      // R2-O (O-1i) : course selon la règle du moteur (inversion, courbe, polarité, décalage), en facteurs de la profondeur
      tensorSources_ |= tensorSourceBit(r.source);
      routeCourse_.push_back(modCourse(r, ringMask_));
      routeRaw_.push_back(r.depth);
      routeSources_.push_back(r.source);
      routeIds_.push_back(r.id);
    }
  if (routeRaw_.size() != previousCount && form_ == Form::Rotary) layoutNexus();
}

void ContinuousControl::ringAngles(size_t k, float depth, float& aLo, float& aHi, float& aDot) const {
  const auto& c = routeCourse_[k];
  aLo = sbd::r2::nexusAngle(link_.toNorm(modReach(id_, shown_, std::min(c.lo * depth, c.hi * depth))));
  aHi = sbd::r2::nexusAngle(link_.toNorm(modReach(id_, shown_, std::max(c.lo * depth, c.hi * depth))));
  aDot = sbd::r2::nexusAngle(link_.toNorm(modReach(id_, shown_, c.atMax * depth)));
}

void ContinuousControl::matrixChanged() {
  ctx_.mod = ctx_.proc.currentMod();
  ++ctx_.modRevision;
  routeRevision_ = ctx_.modRevision;
  refreshRouteDepths();
  repaint();
}

void ContinuousControl::toggleSpan(int k) {
  if (!isValueEditable() || k < 0 || k >= static_cast<int>(routeIds_.size())) return;
  for (const auto& r : ctx_.mod.routes)
    if (r.id == routeIds_[static_cast<size_t>(k)]) {
      const auto mask = ctx_.tensorMask;
      if (ctx_.proc.modUpdate(modWithSpan(r, modSpan(r, mask) != ModSpan::Bipolar, mask)).ok) matrixChanged();
      return;
    }
}

namespace {
// R2-O (O-1i) : valeur de la liaison pour une valeur s de la source, en facteur de la profondeur ; même ordre que le
// moteur (Engine::evaluateModulation) : inversion, puis courbe selon la polarité, puis décalage en polarité libre
float courseFactor(const ModRoute& r, float s, bool bip) {
  if (r.invert) s = bip ? -s : 1.0f - s;
  if (r.polarity == ModPolarity::Centered) {
    const float c = modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), std::fabs(s));
    return s < 0.0f ? -c : c;
  }
  const float c = bip ? 2.0f * modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), 0.5f * (s + 1.0f)) - 1.0f
                      : modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), s);
  return c + r.offset;
}
}  // namespace

std::uint32_t modLinkedId(const ModMatrixState& m, ModSource src, ParamId dest) {
  for (const auto& r : m.routes)
    if (r.source == src && r.dest == dest) return r.id;
  return 0;
}

ModCourse modCourse(const ModRoute& r, unsigned tensorMask) {
  const bool bip = modSourceBipolar(r.source, tensorMask);
  const float s0 = bip ? -1.0f : 0.0f;
  ModCourse c;
  c.atMax = courseFactor(r, 1.0f, bip);
  c.lo = c.hi = c.atMax;
  constexpr int kSteps = 256;  // courbes non monotones (Fold, Custom, Stepped) : extrêmes cherchés sur toute la plage
  for (int i = 0; i <= kSteps; ++i) {
    const float v = courseFactor(r, s0 + (1.0f - s0) * static_cast<float>(i) / static_cast<float>(kSteps), bip);
    c.lo = std::min(c.lo, v);
    c.hi = std::max(c.hi, v);
  }
  return c;
}

ModSpan modSpan(const ModRoute& r, unsigned tensorMask) {
  ModRoute lin = r;
  lin.curve = ModCurve::Linear;
  const bool bip = modSourceBipolar(r.source, tensorMask);
  const float a = courseFactor(lin, bip ? -1.0f : 0.0f, bip), b = courseFactor(lin, 1.0f, bip);
  const float lo = std::min(a, b), hi = std::max(a, b);
  if (std::abs(lo + hi) < 1e-3f) return ModSpan::Bipolar;
  if (std::abs(lo) < 1e-3f || std::abs(hi) < 1e-3f) return ModSpan::Unipolar;
  return ModSpan::Other;
}

ModRoute modWithSpan(ModRoute r, bool bipolar, unsigned tensorMask) {
  const bool bipSrc = modSourceBipolar(r.source, tensorMask);
  if (bipolar == bipSrc) {  // mode naturel de la source
    r.polarity = ModPolarity::Centered;
    r.offset = 0.0f;
  } else {  // l'autre mode : même étendue, glissée de la moitié de son étendue
    r.polarity = ModPolarity::Free;
    r.offset = bipSrc ? 1.0f : -0.5f;
  }
  return r;
}

juce::Colour modSourceColour(ModSource s) {  // teintes de la maquette validée (LFO, enveloppes, aléatoires, macros) ; trois de plus
  if (isTensorSource(s)) return tok::mod;
  const int i = static_cast<int>(s);
  if (i >= static_cast<int>(ModSource::Velocity) && i <= static_cast<int>(ModSource::Sustain)) return juce::Colour(0xffb8c4d6);  // MIDI
  if (i >= static_cast<int>(ModSource::EnvAmp) && i <= static_cast<int>(ModSource::EnvAux2)) return juce::Colour(0xff9fd0ff);
  if (i >= static_cast<int>(ModSource::Lfo1) && i <= static_cast<int>(ModSource::Lfo4)) return tok::mod;
  if (i >= static_cast<int>(ModSource::RandomHold) && i <= static_cast<int>(ModSource::Chaos)) return juce::Colour(0xff5b7fd0);
  if (i >= static_cast<int>(ModSource::Macro1) && i <= static_cast<int>(ModSource::Macro4)) return juce::Colour(0xffc6b4ff);
  if (i >= static_cast<int>(ModSource::Follower1) && i <= static_cast<int>(ModSource::Follower3)) return juce::Colour(0xff86c5e0);
  return juce::Colour(0xffb0a0e8);  // Y2
}

void ModLinksCounter::refresh() {
  if (isVisible() != ctx_.modRings) setVisible(ctx_.modRings);
  const int n = static_cast<int>(ctx_.mod.routes.size());
  if (n != shown_) {
    shown_ = n;
    repaint();
  }
}

juce::String ModLinksCounter::text() const { return "Links " + juce::String(std::max(0, shown_)) + " / " + juce::String(kMaxModRoutes); }

void ModLinksCounter::paint(juce::Graphics& g) {
  g.setFont(uiFont(tok::fontMicro + 0.5f, true));
  g.setColour(shown_ >= kMaxModRoutes ? tok::alert
                                      : (day::active(*this) ? day::graphite : tok::textDim));  // limite atteinte : couleur d'alerte, le texte dit le nombre
  g.drawText(text(), getLocalBounds(), juce::Justification::centredRight, false);
}

juce::var modDragDescription(ModSource s) { return juce::var("sbd-mod:" + juce::String(static_cast<int>(s))); }

bool modDragSource(const juce::var& description, ModSource& out) {
  const auto t = description.toString();
  if (!t.startsWith("sbd-mod:")) return false;
  const int v = t.fromFirstOccurrenceOf(":", false, false).getIntValue();
  if (v <= static_cast<int>(ModSource::None) || v >= kNumModSources) return false;
  out = static_cast<ModSource>(v);
  return true;
}

ModGrip::ModGrip(UiContext& ctx, ModSource s, bool compact) : ctx_(ctx), src_(s), compact_(compact) {
  const auto t = juce::String("Drag ") + modSourceLabel(s) + " onto a knob to modulate it";
  setTitle(t);
  setTooltip(t);
  setMouseCursor(juce::MouseCursor::DraggingHandCursor);
}

void ModGrip::paint(juce::Graphics& g) {
  if (!ctx_.modRings) return;
  const auto r = getLocalBounds().toFloat().reduced(0.5f);
  const auto col = modSourceColour(src_);
  g.setColour(col.withAlpha(isMouseOverOrDragging() ? 0.34f : 0.22f));
  g.fillRoundedRectangle(r, 4.0f);
  g.setColour(col);
  g.drawRoundedRectangle(r, 4.0f, 1.2f);
  g.setFont(uiFont(tok::fontMicro + 0.5f, true));
  g.drawText(juce::String::fromUTF8(compact_ ? "\xe2\x9c\xa5" : "\xe2\x9c\xa5 drag"), r, juce::Justification::centred, false);
}

void ModGrip::mouseDrag(const juce::MouseEvent& e) {
  if (!ctx_.modRings || e.getDistanceFromDragStart() < 4 || !ctx_.startModDrag) return;
  ctx_.startModDrag(src_, this);
}

float modReach(ParamId dest, float base, float signedDepth) {
  const auto& sp = paramSpec(dest);
  const double acc = static_cast<double>(signedDepth) * sp.modScale;
  double v;
  switch (sp.domain) {
    case Domain::Oct: v = base * std::exp2(acc); break;
    case Domain::Time: v = sp.minValue <= 0.0f ? modulateZeroFloorTime(base, acc) : base * std::exp2(acc); break;  // MM-2 : règle du moteur
    default: v = base + acc; break;
  }
  return static_cast<float>(juce::jlimit(static_cast<double>(sp.minValue), static_cast<double>(sp.maxValue), v));
}

void ContinuousControl::tick() {
  if (link_.isTensor()) {
    const auto value = link_.base();
    if (static_cast<int>(shown_) != static_cast<int>(value)) {
      shown_ = value;
      repaint();
    }
    return;
  }
  auto& t = ctx_.proc.telemetry();
  if (form_ == Form::Rotary && (ctx_.modRevision != routeRevision_ || ((ringMask_ ^ ctx_.tensorMask) & tensorSources_) != 0)) {
    routeRevision_ = ctx_.modRevision;
    refreshRouteDepths();
    repaint();
  }
  const auto i = static_cast<size_t>(idx(id_));
  if (ctx_.learnCc[i] != learnShown_) {  // CC MIDI Learn publié par l'éditeur (10 Hz) : infobulle
    learnShown_ = ctx_.learnCc[i];
    refreshTooltip();
  }
  float n = -1.0f;
  // G-03a (mode OFF, groupe 2 validé en G-02) : repère Effective des NEXUS et PLASMA seulement en REACTIVE ; OFF : base seule
  if (DisplayPrefs::reactive() && t.modulated[i].load(std::memory_order_relaxed)) n = link_.toNorm(t.effective[i].load(std::memory_order_relaxed));
  bool dirty = std::abs(n - effNorm_) > 1e-4f;
  effNorm_ = n;
  if (meter_) {
    const float db = meter_();
    if (std::abs(db - meterDb_) > 0.2f) dirty = true;
    meterDb_ = db;
  }
  const float b = link_.base();
  if (b != shown_) {
    shown_ = b;
    dirty = true;
  }
  if (dirty) repaint();
}

void ContinuousControl::closeWheelGesture() {
  if (!wheelGesture_) return;
  stopTimer();
  wheelGesture_ = false;
  link_.end();
}

int ContinuousControl::ringAt(juce::Point<float> p) const {
  if (!ctx_.modRings || form_ != Form::Rotary || routeRaw_.empty()) return -1;
  const auto ka = knobArea();
  const auto size = nexusSize(density_);
  int best = -1;
  float bestD = 1e9f;
  for (int k = 0; k < std::min(sbd::r2::kNexusRingsShown, static_cast<int>(routeRaw_.size())); ++k) {
    const auto rg = sbd::r2::nexusRingGeo(ka, size, k);
    const float dr = std::abs(p.getDistanceFrom(rg.centre) - rg.radius);
    if (dr > std::max(2.5f, rg.thickness)) continue;
    float aLo = 0.0f, aHi = 0.0f, aDot = 0.0f;  // O-1i : toute la course de la liaison, point compris
    ringAngles(static_cast<size_t>(k), routeRaw_[static_cast<size_t>(k)], aLo, aHi, aDot);
    const float a = std::atan2(p.x - rg.centre.x, -(p.y - rg.centre.y));
    const float slack = (rg.dot + 2.0f) / rg.radius;
    if (a < std::min(aLo, aDot) - slack || a > std::max(aHi, aDot) + slack) continue;
    if (dr < bestD) bestD = dr, best = k;
  }
  return best;
}

int ContinuousControl::nearestRing(juce::Point<float> p) const {
  // R2-O (O-1k, MO-ALT-02, décision du propriétaire du 2026-12-03) : anneau dont le tracé (course et point) est le plus
  // proche du pointeur ; au centre du bouton, l'anneau intérieur
  if (!ctx_.modRings || form_ != Form::Rotary || routeRaw_.empty()) return -1;
  const auto ka = knobArea();
  const auto size = nexusSize(density_);
  int best = -1;
  float bestD = 1e9f;
  for (int k = 0; k < std::min(sbd::r2::kNexusRingsShown, static_cast<int>(routeRaw_.size())); ++k) {
    const auto rg = sbd::r2::nexusRingGeo(ka, size, k);
    float aLo = 0.0f, aHi = 0.0f, aDot = 0.0f;
    ringAngles(static_cast<size_t>(k), routeRaw_[static_cast<size_t>(k)], aLo, aHi, aDot);
    const float lo = std::min(aLo, aDot), hi = std::max(aHi, aDot);
    const float r = p.getDistanceFrom(rg.centre);
    const float a = r > 1e-3f ? std::atan2(p.x - rg.centre.x, -(p.y - rg.centre.y)) : 0.5f * (lo + hi);
    const float ac = juce::jlimit(lo, hi, a);
    const juce::Point<float> q(rg.centre.x + rg.radius * std::sin(ac), rg.centre.y - rg.radius * std::cos(ac));
    const float d = r > 1e-3f ? p.getDistanceFrom(q) : rg.radius;
    if (d < bestD - 1e-4f) bestD = d, best = k;
  }
  return best;
}

void ContinuousControl::mouseDown(const juce::MouseEvent& e) {
  if (link_.isTensor()) {
    if (!isValueEditable() || entry_ != nullptr) return;
    const bool reset = e.mods.isCommandDown() || e.mods.isCtrlDown();
    if (e.mods.isPopupMenu() && !reset) return showMenu();
    juce::Component::SafePointer<ContinuousControl> self(this);
    if (isShowing()) grabKeyboardFocus();
    if (!self) return;
    link_.begin();
    if (ctx_.select) ctx_.select(id_);
    if (!self || !link_.pending()) return;
    if (reset) return resetToDefault();
    if (!knobArea().contains(e.position)) return link_.cancel();
    dragging_ = true;
    dragStart_ = e.position;
    dragFine_ = e.mods.isShiftDown();
    tensorDragBase_ = link_.base();
    tick();
    repaint();
    return;
  }
  if (selectCrossSlot) {
    selectCrossSlot(routeSlot_);
    pushArmed_=false;
    if (!e.mods.isPopupMenu() && !e.mods.isAltDown() && ringAt(e.position)<0) {
      auto dial=knobArea();
      if (e.position.getDistanceFrom(dial.getCentre())>dial.getWidth()*.5f) return;
      pushArmed_=!e.mods.isCommandDown() && !e.mods.isCtrlDown();
    }
  }
  if (routeLeverBox().toFloat().contains(e.position)) return;  // the child lever owns this hit target
  closeWheelGesture();  // PB-01e
  if (ctx_.select) ctx_.select(id_);
  if (e.mods.isPopupMenu()) {
    showMenu();
    return;
  }
  if (!isValueEditable()) return;  // OFF : sélection/menu disponibles, aucun geste sur le bouton ni ses anneaux
  const int ring = ringAt(e.position);
  // O-1i (gestes de Serum, décision du propriétaire du 2026-12-03) : sur un bouton modulé, Maj + Alt + clic bascule la
  // liaison sous la souris (sinon la première) entre Bipolar et Unipolar ; Alt + glisser règle la profondeur de la
  // première liaison. Sans modulation, Alt + clic remet le défaut (inchangé) ; Cmd / Ctrl + clic le remet partout.
  const bool modulated = ctx_.modRings && form_ == Form::Rotary && !routeRaw_.empty();
  const bool alt = e.mods.isAltDown() && !e.mods.isCommandDown();
  if (modulated && alt && e.mods.isShiftDown()) {
    toggleSpan(ring >= 0 ? ring : std::max(0, nearestRing(e.position)));  // O-1k : même règle que Alt + glisser
    return;
  }
  // R2-O (O-1b) : un anneau pris à la souris règle la profondeur de sa liaison ; aucun geste sur la valeur de base.
  // O-1g (décision du propriétaire) : geste de la matrice, le son suit la souris, une transaction au relâchement.
  if (ring >= 0 || (modulated && alt)) {
    const int k = ring >= 0 ? ring : std::max(0, nearestRing(e.position));  // O-1k : l'anneau le plus proche du pointeur
    heldRing_ = k;
    heldStartRaw_ = heldRaw_ = routeRaw_[static_cast<size_t>(k)];
    heldStart_ = e.position;
    heldFine_ = e.mods.isShiftDown();
    ctx_.proc.modGestureBegin();
    repaint();
    return;
  }
  if (e.mods.isAltDown() || e.mods.isCommandDown()) {  // R2-E (E-06) : Cmd / Ctrl + clic = défaut (convention Serum), comme Alt + clic
    resetToDefault();
    return;
  }
  if (form_ != Form::Rotary) {
    // PLASMA (DB2-08) : seul un clic dans la zone de manipulation (canal et empreinte du curseur) devient un geste ;
    // libellé, valeur et hors canal : sélection et focus seulement, aucune écriture, aucun geste hôte
    if (!manipulationArea().contains(e.position)) return;
    dragging_ = true;
    dragStart_ = e.position;
    dragFine_ = e.mods.isShiftDown();
    link_.begin();
    // clic = position absolue (DB2-02), rapportée au canal ; aucune écriture si la valeur ne change pas
    const auto a = channelArea();
    const float n = form_ == Form::LinearV ? (a.getBottom() - e.position.y) / a.getHeight() : (e.position.x - a.getX()) / a.getWidth();
    dragStartNorm_ = juce::jlimit(0.0f, 1.0f, n);
    if (std::abs(link_.norm() - dragStartNorm_) > 1.0e-6f) link_.during(link_.fromNorm(dragStartNorm_));
    return;
  }
  if (valueArea().contains(e.position)) return;  // double-clic sur la valeur = saisie
  dragging_ = true;
  dragStart_ = e.position;
  dragFine_ = e.mods.isShiftDown();
  dragNorm_ = dragStartNorm_ = link_.norm();
  followDrag_ = false;
  if (form_ == Form::Rotary && paramSpec(id_).type == ParamType::Float)
    for (auto* p = getParentComponent(); p; p = p->getParentComponent())
      if (p->getComponentID().startsWith("u1.")) { followDrag_ = true; break; }
  link_.begin();
}

void ContinuousControl::mouseDrag(const juce::MouseEvent& e) {
  if (pushArmed_) {
    if (e.position==e.getMouseDownPosition().toFloat()) return;
    pushArmed_=false;
  }
  if (!isValueEditable()) return;
  if (link_.isTensor()) {
    if (!dragging_ || !link_.pending()) return;
    const auto& spec = paramSpec(id_);
    const double scale = (spec.maxValue - spec.minValue) / tok::dragPixelsFull;
    const double dy = dragStart_.y - e.position.y;
    const double value = juce::jlimit<double>(spec.minValue, spec.maxValue,
        tensorDragBase_ + dy * scale * (dragFine_ ? tok::fineFactor : 1.0));
    if (dragFine_ != e.mods.isShiftDown()) {
      dragFine_ = e.mods.isShiftDown();
      dragStart_ = e.position;
      tensorDragBase_ = value;
    }
    link_.during(static_cast<float>(std::round(value)));
    tick();
    return;
  }
  if (heldRing_ >= 0) {  // R2-O (O-1b, O-1g) : la profondeur suit la souris, dans le geste de la matrice (aucune transaction)
    // O-1j (GEST-FINE-01) : le déplacement jusqu'à cet événement compte au rythme d'avant ; si Maj change, on repart de la
    // position (aucun saut)
    const double fine = heldFine_ ? tok::fineFactor : 1.0;
    const auto k = static_cast<size_t>(heldRing_);
    const float raw = juce::jlimit(-1.0f, 1.0f, heldStartRaw_ + static_cast<float>(-(e.position.y - heldStart_.y) / tok::dragPixelsFull * fine));
    if (e.mods.isShiftDown() != heldFine_) {  // O-1i : Maj pris ou lâché pendant le geste : repartir de la position (pas de saut)
      heldFine_ = e.mods.isShiftDown();
      heldStart_ = e.position;
      heldStartRaw_ = raw;
    }
    if (raw != heldRaw_) {
      heldRaw_ = raw;
      for (auto r : ctx_.mod.routes)
        if (r.id == routeIds_[k]) {
          r.depth = heldRaw_;
          ctx_.proc.modUpdateLive(r);
          break;
        }
      repaint();
    }
    return;
  }
  if (!dragging_) return;
  // O-1j (GEST-FINE-01) : la règle ci-dessous ne s'appliquait jamais (Maj comparé à lui-même) et prendre Maj en cours de
  // geste faisait sauter la valeur ; le déplacement jusqu'à cet événement compte au rythme d'avant
  const double fine = dragFine_ ? tok::fineFactor : 1.0;
  const auto d = e.position - dragStart_;
  double delta = 0.0;
  if (form_ == Form::Rotary) delta = (-d.y + d.x * 0.5) / tok::dragPixelsFull;
  else if (form_ == Form::LinearV) delta = -d.y / std::max(20.0, static_cast<double>(channelArea().getHeight()));  // longueur utile du canal
  else delta = d.x / std::max(20.0, static_cast<double>(channelArea().getWidth()));
  const float n = juce::jlimit(0.0f, 1.0f, static_cast<float>(dragStartNorm_ + delta * fine));
  // The host may round several positions to one float near the lower bound.
  if (followDrag_ && dragNorm_ != n) { dragNorm_ = n; repaint(); }
  link_.during(link_.fromNorm(n));
  if (e.mods.isShiftDown() != dragFine_) {  // changement de mode fin en cours de geste : repartir de la position
    dragFine_ = e.mods.isShiftDown();
    dragStart_ = e.position;
    dragStartNorm_ = n;
  }
}

void ContinuousControl::mouseUp(const juce::MouseEvent& e) {
  if (pushArmed_) {
    pushArmed_=false;
    if (dragging_) { dragging_=false; if(followDrag_)repaint(); link_.end(); }
    if (!e.mouseWasDraggedSinceMouseDown() && knobArea().contains(e.position))
      userSetRouteEnabled(!routeLeverOn());
    return;
  }
  if (link_.isTensor()) {
    if (!dragging_) return;
    if (!isValueEditable()) return cancelGesture();
    dragging_ = false;
    juce::Component::SafePointer<ContinuousControl> self(this);
    link_.end();
    if (self) {
      tick();  // refus tardif ou valeur identique : relire sans attendre le prochain tick
      repaint();
    }
    return;
  }
  if (heldRing_ >= 0) {  // R2-O (O-1b, O-1g) : fin du geste de la matrice : une seule transaction si la profondeur a changé
    heldRing_ = -1;
    ctx_.proc.modGestureEnd();
    // copie de la matrice rafraîchie tout de suite (une seule source de vérité : une copie locale de la profondeur restait
    // périmée après un Undo fait avant le rafraîchissement suivant, défaut trouvé par MO-RING-02)
    matrixChanged();
    return;
  }
  if (!dragging_) return;
  dragging_ = false;
  if (followDrag_) { shown_ = link_.base(); repaint(); }
  link_.end();
}

void ContinuousControl::mouseDoubleClick(const juce::MouseEvent& e) {
  if (selectCrossSlot && !valueArea().contains(e.position)) return;
  if (routeLeverBox().toFloat().contains(e.position)) return;
  if (!isValueEditable()) return;
  if (link_.isTensor()) {
    if (valueArea().contains(e.position)) beginNumericEntry();
    else if (knobArea().contains(e.position)) {
      dragging_ = false;
      resetToDefault();
    }
    return;
  }
  if (valueArea().contains(e.position)) beginNumericEntry();
  else if (form_ == Form::Rotary) resetToDefault();
  // PLASMA (DB2-09) : aucun retour au défaut par double-clic ; dans le canal, les deux clics ont déjà posé la position
  // absolue (une seule transaction) ; sur le libellé ou hors canal : rien. Défaut : Alt+clic, Suppr, menu.
}

void ContinuousControl::mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& w) {
  if (link_.isTensor()) return juce::Component::mouseWheelMove(e, w);
  if (routeLeverBox().toFloat().contains(e.position)) return;
  if (!isValueEditable()) return;
  const float dy = (std::abs(w.deltaY) > std::abs(w.deltaX) ? w.deltaY : -w.deltaX) * (w.isReversed ? -1.0f : 1.0f);
  if (dy == 0.0f || dragging_) return;
  if (!wheelGesture_) {
    wheelGesture_ = true;
    link_.begin();
  }
  const double step = (e.mods.isShiftDown() ? tok::fineFactor : 1.0) * 0.05 * dy;
  const auto& s = paramSpec(id_);
  float n = juce::jlimit(0.0f, 1.0f, link_.norm() + static_cast<float>(step));
  if (s.type == ParamType::Int) n = link_.toNorm(std::round(link_.fromNorm(n)) + (dy > 0 ? 0.0f : 0.0f));
  link_.during(link_.fromNorm(n));
  startTimer(tok::wheelGestureMs);
}

void ContinuousControl::timerCallback() {
  stopTimer();
  if (wheelGesture_) {
    wheelGesture_ = false;
    link_.end();
  }
}

void ContinuousControl::stepNorm(double delta) {
  if (!isValueEditable()) return;
  const auto& s = paramSpec(id_);
  if (s.type == ParamType::Int) {
    const float v = std::round(shown_) + (delta > 0 ? 1.0f : -1.0f) * (std::abs(delta) >= tok::pageStep ? 10.0f : 1.0f);
    userSet(v);
    return;
  }
  userSet(link_.fromNorm(juce::jlimit(0.0f, 1.0f, link_.norm() + static_cast<float>(delta))));
}

bool ContinuousControl::keyPressed(const juce::KeyPress& k) {
  if (selectCrossSlot) {
    selectCrossSlot(routeSlot_);
    if (k.getKeyCode()==juce::KeyPress::spaceKey) {
      if (!inGesture()) userSetRouteEnabled(!routeLeverOn());
      return true;
    }
  }
  if (link_.isTensor()) {
    const auto code = k.getKeyCode();
    if (code == juce::KeyPress::escapeKey && inGesture()) return cancelGesture(), true;
    if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return showMenu(), true;
    if (inGesture()) return false;
    if (code == juce::KeyPress::upKey || code == juce::KeyPress::rightKey) return userSet(link_.base() + 1), true;
    if (code == juce::KeyPress::downKey || code == juce::KeyPress::leftKey) return userSet(link_.base() - 1), true;
    if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return resetToDefault(), true;
    if (code == juce::KeyPress::returnKey) {
      juce::Component::SafePointer<ContinuousControl> self(this);
      if (ctx_.select) ctx_.select(id_);
      if (self) beginNumericEntry();
      return true;
    }
    return false;
  }
  closeWheelGesture();  // PB-01e
  if (k.getKeyCode() == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return showMenu(), true;  // R2-O (O-1d) : menu au clavier
  const double f = k.getModifiers().isShiftDown() ? tok::fineFactor : 1.0;
  const int code = k.getKeyCode();
  if (code == juce::KeyPress::upKey || code == juce::KeyPress::rightKey) return stepNorm(tok::keyStep * f), true;
  if (code == juce::KeyPress::downKey || code == juce::KeyPress::leftKey) return stepNorm(-tok::keyStep * f), true;
  if (code == juce::KeyPress::pageUpKey) return stepNorm(tok::pageStep), true;
  if (code == juce::KeyPress::pageDownKey) return stepNorm(-tok::pageStep), true;
  if (code == juce::KeyPress::homeKey) return userSet(paramSpec(id_).minValue), true;
  if (code == juce::KeyPress::endKey) return userSet(paramSpec(id_).maxValue), true;
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return resetToDefault(), true;
  if (code == juce::KeyPress::returnKey) {
    if (ctx_.select) ctx_.select(id_);
    beginNumericEntry();
    return true;
  }
  if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return showMenu(), true;  // AX-MENU (B2-05)
  return false;
}

void ContinuousControl::resetToDefault() { userSet(paramSpec(id_).defaultValue); }

void ContinuousControl::beginNumericEntry() {
  if (!isValueEditable() || entry_ != nullptr) return;
  closeWheelGesture();
  if (!isValueEditable()) return;
  if (link_.isTensor()) {
    if (dragging_) return;
    if (!link_.pending()) link_.begin();
    if (!link_.pending()) return;
    tick();
  }
  entry_ = std::make_unique<juce::TextEditor>();
  auto* ed = entry_.get();
  // NEXUS R1 : le champ prend la typographie de la fenêtre de valeur R1 qu'il recouvre
  ed->setFont(form_ == Form::Rotary ? sbd::r2::valueFont(sbd::r2::nexusValuePx(nexusSize(density_)))
                                    : (plasma_.r1 ? sbd::r2::valueFont(10.0f) : numFont(valueFont(density_))));
  if (link_.isTensor()) ed->setFont(day::painter().font(10.5f));
  ed->setJustification(juce::Justification::centred);
  ed->setText(juce::String(formatValue(id_, shown_)).upToFirstOccurrenceOf(" ", false, false), false);
  ed->setTitle(juce::String("Entry: ") + paramSpec(id_).name);
  addAndMakeVisible(*ed);
  auto va = valueArea().toNearestInt();
  if (form_ == Form::LinearH && !plasma_.r1) va = va.withLeft(static_cast<int>(knobArea().getX()));
  ed->setBounds(va.expanded(0, 1));
  ed->selectAll();
  ed->grabKeyboardFocus();
  juce::Component::SafePointer<ContinuousControl> safe(this);
  juce::Component::SafePointer<juce::TextEditor> editor(ed);
  auto finish = [safe, editor](bool commit) {
    if (safe != nullptr && editor != nullptr && safe->entry_.get() == editor.getComponent()) safe->finishNumericEntry(commit);
  };
  ed->onReturnKey = [finish] { finish(true); };
  ed->onEscapeKey = [finish] { finish(false); };
  ed->onFocusLost = [finish, confirm = !link_.isTensor()] { finish(confirm); };
}

void ContinuousControl::finishNumericEntry(bool commit) {
  if (entry_ == nullptr || entryClosing_) return;
  entryClosing_ = true;  // avant setVisible/userSet : leurs callbacks ne doivent pas valider une seconde fois
  juce::Component::SafePointer<ContinuousControl> safe(this);
  juce::Component::SafePointer<juce::TextEditor> editor(entry_.get());
  float v = 0.0f;
  const bool tensorControl = link_.isTensor();
  const bool apply = commit && isValueEditable() && parseControlValue(id_, entry_->getText(), v);
  const bool returnFocus = !tensorControl || entry_->hasKeyboardFocus(false);
  entry_->setVisible(false);
  if (safe != nullptr && tensorControl) {
    if (apply && link_.pending()) link_.complete(v);
    else link_.cancel();
    if (safe) safe->tick();
  } else if (safe != nullptr && apply) safe->userSet(v);
  // Ne pas détruire le TextEditor pendant son propre callback (Return, Escape ou perte du focus).
  juce::MessageManager::callAsync([safe, editor, returnFocus] {
    if (safe == nullptr || editor == nullptr || safe->entry_.get() != editor.getComponent()) return;
    safe->entry_.reset();
    safe->entryClosing_ = false;
    if (returnFocus && (!safe->link_.isTensor() || safe->isShowing())) safe->grabKeyboardFocus();
  });
}

namespace {
// R2-O (O-1d) : identifiants du menu de modulation
constexpr int kMenuModBy = 100;          // + source
constexpr int kMenuRoute = 1000;         // + 16 x liaison + action
constexpr int kRouteDepth0 = 0;          // + préréglage de profondeur (0 à 5)
constexpr int kRouteInvert = 8, kRouteRemove = 9;
constexpr int kRouteUnipolar = 10, kRouteBipolar = 11;  // O-1i (textes validés le 2026-12-03 à 16 h 29)
constexpr float kDepthPresets[6] = {-1.0f, -0.5f, -0.25f, 0.25f, 0.5f, 1.0f};
// profondeur en pourcentage signé : « +25 % », vrai signe moins « −40 % » (règle des valeurs signées du produit)
juce::String signedPercent(float depth) {
  const int pct = juce::roundToInt(depth * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}
}  // namespace

juce::PopupMenu ContinuousControl::buildMenu() {
  const auto& s = paramSpec(id_);
  juce::PopupMenu m;
  m.addSectionHeader(juce::String(s.name));  // R2-T (validé le 2026-12-05, 21 h 53) : sans identifiant interne
  m.addItem(1, juce::String::fromUTF8("Type a value…"), isValueEditable());
  m.addItem(2, juce::String::fromUTF8("Reset (default ") + displayValue(id_, s.defaultValue) + ")", isValueEditable());
  if (link_.isTensor()) return m;
  if (MidiLearnMap::learnableParam(idx(id_))) m.addItem(3, "MIDI Learn");
  m.addItem(4, "Inspect / modulate");
  if (ctx_.modRings && paramModulatable(id_)) {  // R2-O (O-1d) : modulation au clic droit
    m.addSeparator();
    juce::PopupMenu by;
    for (int src = 1; src < kNumModSources; ++src)  // O-1k (MO-DUP-01) : sources déjà reliées à ce bouton cochées
      by.addItem(kMenuModBy + src, modSourceLabel(static_cast<ModSource>(src)), true, modLinkedId(ctx_.mod, static_cast<ModSource>(src), id_) != 0);
    m.addSubMenu("Modulate by", by);
    int k = 0;
    for (const auto& r : ctx_.mod.routes) {
      if (r.dest != id_) continue;
      juce::PopupMenu one;
      for (int d = 0; d < 6; ++d)
        one.addItem(kMenuRoute + 16 * k + kRouteDepth0 + d, "Depth " + signedPercent(kDepthPresets[d]), true, std::abs(r.depth - kDepthPresets[d]) < 1e-4f);
      one.addSeparator();
      const auto span = modSpan(r, ctx_.tensorMask);  // O-1i : mode de la liaison, coché (Maj + Alt + clic sur le bouton : le même changement)
      one.addItem(kMenuRoute + 16 * k + kRouteUnipolar, "Unipolar", true, span == ModSpan::Unipolar);
      one.addItem(kMenuRoute + 16 * k + kRouteBipolar, "Bipolar", true, span == ModSpan::Bipolar);
      one.addSeparator();
      one.addItem(kMenuRoute + 16 * k + kRouteInvert, "Invert", true, r.invert);
      one.addItem(kMenuRoute + 16 * k + kRouteRemove, "Remove");
      m.addSubMenu(juce::String(modSourceLabel(r.source)) + "  " + signedPercent(r.depth) + (r.invert ? "  (inverted)" : ""), one);
      ++k;
    }
  }
  return m;
}

void ContinuousControl::menuChosen(int r) {
  if (link_.isTensor() && r != 1 && r != 2) return cancelGesture();
  if (r == 1) beginNumericEntry();
  if (r == 2) resetToDefault();
  if (r == 3 && ctx_.requestLearn) ctx_.requestLearn(id_);
  // R2-I (INC-01) : demande explicite, l'Inspector (fermé par défaut) s'ouvre sur le paramètre
  if (r == 4) {
    if (ctx_.reveal) ctx_.reveal(id_);
    else if (ctx_.select) ctx_.select(id_);
  }
  // R2-O (O-1d) : chaque choix de modulation = une transaction de la matrice
  bool changed = false;
  if (r > kMenuModBy && r < kMenuModBy + kNumModSources) {
    ModRoute nr;
    nr.source = static_cast<ModSource>(r - kMenuModBy);
    nr.dest = id_;
    nr.depth = 0.25f;  // décision du propriétaire : 25 % (comme au dépôt)
    // O-1k (MO-DUP-01) : source déjà reliée : l'existante est reprise, aucune deuxième liaison
    if (modLinkedId(ctx_.proc.currentMod(), nr.source, id_) == 0) changed = ctx_.proc.modAdd(nr).ok;
  } else if (r >= kMenuRoute) {
    const int k = (r - kMenuRoute) / 16, a = (r - kMenuRoute) % 16;
    int i = 0;
    for (auto rt : ctx_.mod.routes) {
      if (rt.dest != id_) continue;
      if (i++ != k) continue;
      if (a >= kRouteDepth0 && a < kRouteDepth0 + 6) {
        rt.depth = kDepthPresets[a - kRouteDepth0];
        changed = ctx_.proc.modUpdate(rt).ok;
      } else if (a == kRouteInvert) {
        rt.invert = !rt.invert;
        changed = ctx_.proc.modUpdate(rt).ok;
      } else if (a == kRouteRemove) {
        changed = ctx_.proc.modRemove(rt.id).ok;
      } else if (a == kRouteUnipolar || a == kRouteBipolar) {  // O-1i : aucune transaction si la liaison est déjà dans ce mode
        const auto n = modWithSpan(rt, a == kRouteBipolar, ctx_.tensorMask);
        if (!(n == rt) && modSpan(rt, ctx_.tensorMask) != (a == kRouteBipolar ? ModSpan::Bipolar : ModSpan::Unipolar)) changed = ctx_.proc.modUpdate(n).ok;
      }
      break;
    }
  }
  if (changed) matrixChanged();  // copie de l'éditeur relue tout de suite (même règle qu'O-1b)
}

void ContinuousControl::showMenu() {
  if (link_.isTensor()) {
    if (inGesture() || !isValueEditable()) return;
    link_.begin();
    if (!link_.pending()) return;
    const auto ticket = ++tensorMenu_;
    ++menuOpens_;
    juce::Component::SafePointer<ContinuousControl> self(this);
    if (ctx_.select) ctx_.select(id_);
    if (!self || !link_.pending()) return;
    buildMenu().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this).withDeletionCheck(*this),
                             [self, ticket](int result) {
      if (self && self->tensorMenu_ == ticket && self->link_.pending()) self->menuChosen(result);
    });
    return;
  }
  ++menuOpens_;
  juce::Component::SafePointer<ContinuousControl> safe(this);
  buildMenu().showMenuAsync(juce::PopupMenu::Options().withTargetComponent(this), [safe](int r) {
    if (safe != nullptr) safe->menuChosen(r);
  });
}

std::unique_ptr<juce::AccessibilityHandler> ContinuousControl::createAccessibilityHandler() {
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::slider, juce::AccessibilityActions(),
                                                      juce::AccessibilityHandler::Interfaces{std::make_unique<NexusAccessibleValue>(*this)});
}

// ================================================================ SYNAPTIC TRACK
namespace {
class TrackAccessibleValue : public juce::AccessibilityTextValueInterface {
 public:
  TrackAccessibleValue(SynapticTrack& t, ParamId id) : t_(t), id_(id) {}
  bool isReadOnly() const override { return false; }
  juce::String getCurrentValueAsString() const override { return t_.shownLabel(); }  // libellé d'option peint (AX-01)
  void setValueAsString(const juce::String& s) override {
    float v = 0.0f;
    if (parseValueText(id_, s, v)) t_.userSet(v);
  }

 private:
  SynapticTrack& t_;
  ParamId id_;
};
}  // namespace

SynapticTrack::SynapticTrack(UiContext& ctx, ParamId id) : BoundControl(ctx), id_(id), link_(ctx.proc, id, [this] {
  index_ = static_cast<int>(link_.base() + 0.5f);
  repaint();
}) {
  const auto& s = paramSpec(id);
  count_ = std::max(1, choiceCount(id));
  for (int k = 0; k < count_; ++k) labels_.add(nomenclatureCaption(id, "SYNAPTIC TRACK", juce::String(choiceLabel(id, k)), k));
  caption_ = nomenclatureCaption(id, "SYNAPTIC", juce::String(shortLabel(id)));
  index_ = static_cast<int>(link_.base() + 0.5f);
  setTitle(s.name);
  setHelpText(s.stableId);
  setWantsKeyboardFocus(true);
  setTooltip(juce::String(s.name) + "\n" + s.stableId + (s.automatable ? "" : "  |  structural: not automatable"));
}
SynapticTrack::~SynapticTrack() { finishTurn(); }

void SynapticTrack::wavetableStyle(const juce::String& name, bool list) {
  wtList_ = list;
  detent_ = !list;
  caption_ = name;
  // KEEP F0 et GAIN CMP ont deux positions sans liste dans le registre.
  if (detent_ && (id_ == ParamId::WtZFund || id_ == ParamId::WtZGain || ((bool(getProperties()["u1Fm"]) || bool(getProperties()["u1Process"])) && paramSpec(id_).type == ParamType::Bool))) {
    labels_ = juce::StringArray{"OFF", "ON"};
    count_ = labels_.size();
    return;
  }
  for (int i = 0; i < count_; ++i) {
    const juce::String value(choiceLabel(id_, i));
    labels_.set(i, id_==ParamId::CrossAmDir && bool(getProperties()["u1Cross"]) ?
                      value.replace(">", " > ") : list ? value : value.toUpperCase());
  }
}

void SynapticTrack::mouseDrag(const juce::MouseEvent& e) {
  if (!armed_) return;
  const auto next = juce::jlimit(0, count_ - 1, startIndex_ - juce::roundToInt(e.getDistanceFromDragStartY() / 18.f));
  if (next == lastIndex_) return;
  if (!turning_) { link_.begin(); turning_ = true; }
  link_.during(float(next));
  lastIndex_ = next;
}

// ARM is also a global authorization. Neither intermediate positions nor
// closing a gesture on hide, rebuild or destruction express that consent.
void SynapticTrack::mouseUp(const juce::MouseEvent&) {
  const bool grant = armed_ && turning_ && isAutonomyArm(id_) && startIndex_ == 0 &&
                     lastIndex_ == 1 && link_.base() >= .5f;
  finishTurn();
  if (grant) ctx_.proc.authorizeAutonomy();
}

void SynapticTrack::confirmStep(float value) {
  const bool grant = isAutonomyArm(id_) && value == 1.f && link_.base() < .5f;
  userSet(value);
  if (grant && link_.base() >= .5f) ctx_.proc.authorizeAutonomy();
}

void SynapticTrack::finishTurn() {
  armed_ = false;
  if (!turning_) return;
  turning_ = false;
  link_.end();
  repaint();
}

bool SynapticTrack::segmented() const {
  if (detent_ || wtList_) return false;
  if (count_ > 5) return false;
  const auto f = uiFont(tok::fontLabel);
  const float w = bodyArea().getWidth() / static_cast<float>(count_);
  for (const auto& l : labels_)
    if (juce::GlyphArrangement::getStringWidth(f, l) > w - 6.0f) return false;
  // R2-D (D-07, EC-24) : en segments seulement si chaque libellé tient aussi dans le segment R1 (texte en gras) ; sinon
  // liste R1, au lieu d'un repli sur le rendu 0.4.1
  sbd::r2::TrackView v;
  v.mode = sbd::r2::TrackMode::Segments;
  v.label = caption_;
  v.options = labels_;
  const auto bold = sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true);
  for (int k = 0; k < count_; ++k)
    if (sbd::r2::draw::textWidth(bold, labels_[k]) > sbd::r2::trackSegment(getLocalBounds(), v, k).getWidth() - 6.0f) return false;
  return true;
}

juce::Rectangle<float> SynapticTrack::bodyArea() const { return getLocalBounds().toFloat().reduced(2.0f).withTrimmedTop(tok::fontLabel * 1.25f + 2.0f); }

sbd::r2::TrackView SynapticTrack::r1View() const {
  sbd::r2::TrackView v;
  v.mode = segmented() ? sbd::r2::TrackMode::Segments : sbd::r2::TrackMode::List;  // mode historique conservé
  v.domain = r2Domain(domainOf(id_));
  v.label = caption_;
  v.options = labels_;
  v.index = juce::jlimit(0, count_ - 1, index_);
  v.hover = v.mode == sbd::r2::TrackMode::Segments ? hover_ : (hover_ >= 0 ? 0 : -1);
  v.disabled = !isEnabled();
  v.focus = sbd::ui::focusShown(*this, false);
  return v;
}

juce::String SynapticTrack::r1BlockReason() const {
  const auto v = r1View();
  const auto plain = sbd::r2::labelFont(sbd::r2::tok2::fontLabel), bold = sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true);
  if (sbd::r2::draw::textWidth(plain, caption_) > static_cast<float>(getWidth()) - 6.0f)
    return juce::String::fromUTF8("label “") + caption_ + juce::String::fromUTF8("” > template line");
  const auto tr = sbd::r2::trackArea(getLocalBounds(), v.mode, caption_.isNotEmpty());
  if (tr.getHeight() < 18.0f) return "track height " + juce::String(tr.getHeight(), 1) + " < 18";
  if (v.mode == sbd::r2::TrackMode::Segments) {
    for (int k = 0; k < count_; ++k)  // segment : texte centré, réduit de 3 px de chaque côté ; sélection en gras
      if (sbd::r2::draw::textWidth(bold, labels_[k]) > sbd::r2::trackSegment(getLocalBounds(), v, k).getWidth() - 6.0f)
        return juce::String::fromUTF8("segment “") + labels_[k] + juce::String::fromUTF8("” > R1 width");
  } else {
    const float w = tr.getWidth() - 20.0f - 12.0f - 6.0f - 30.0f;  // champ : marges, chevron, cran, index k/n
    for (const auto& l : labels_)
      if (sbd::r2::draw::textWidth(plain, l) > w) return juce::String::fromUTF8("option “") + l + juce::String::fromUTF8("” > R1 field");
  }
  return {};
}
bool SynapticTrack::r1() const { return r1BlockReason().isEmpty(); }

juce::Rectangle<float> SynapticTrack::segmentBox(int k) const {
  if (r1()) return sbd::r2::trackSegment(getLocalBounds(), r1View(), k);
  const auto b = bodyArea();
  const float w = b.getWidth() / static_cast<float>(count_);
  return {b.getX() + w * static_cast<float>(k), b.getY(), w, b.getHeight()};
}

void SynapticTrack::mouseMove(const juce::MouseEvent& e) {
  int h = -1;
  if (r1()) {
    const auto v = r1View();
    if (v.mode == sbd::r2::TrackMode::Segments) {
      for (int k = 0; k < count_; ++k)
        if (sbd::r2::trackSegment(getLocalBounds(), v, k).contains(e.position)) h = k;
    } else if (sbd::r2::trackArea(getLocalBounds(), v.mode, caption_.isNotEmpty()).contains(e.position)) {
      h = 0;
    }
  }
  if (h != hover_) {
    hover_ = h;
    repaint();
  }
}
void SynapticTrack::mouseExit(const juce::MouseEvent&) {
  if (hover_ != -1) {
    hover_ = -1;
    repaint();
  }
}

// La colonne MOD est fixée à 108 px utiles sur les quatre cartes FM.
static float optionFontSize(const SynapticTrack& track) {
  if(bool(track.getProperties()["u1Process"])) return 10.f;
  return bool(track.getProperties()["u1Fm"]) && track.labelShown()=="MOD" ? 10.f : 11.5f;
}

bool SynapticTrack::textFits() const {
  if (detent_ || wtList_) {
    const auto& paint = day::painter();
    if (detent_ && (getHeight() < 22 + 15 * count_ ||
        juce::GlyphArrangement::getStringWidth(paint.font(12.f, day::Face::bold), caption_) > getWidth())) return false;
    for (const auto& option : labels_)
      if (juce::GlyphArrangement::getStringWidth(paint.font(wtList_ ? 14.f : optionFontSize(*this), day::Face::bold), option)
          > getWidth() - (wtList_ ? ((bool(getProperties()["u1Fm"]) || bool(getProperties()["u1Process"])) ? 36 : 146) : 52)) return false;
    if(wtList_ && bool(getProperties()["u1Process"])) {
      for(const auto& option:labels_)
        if(juce::GlyphArrangement::getStringWidth(paint.font(11.f,day::Face::label),option)>getWidth()-59)return false;
    }
    return true;
  }
  if (r1()) return true;  // vérifié au choix du rendu (aucune troncature dans le gabarit R1)
  juce::StringArray lines;
  float sz = 0.0f;
  if (!layoutLabel(caption_, getWidth() - 4.0f, 1, tok::fontLabel, lines, sz)) return false;
  if (segmented()) return true;
  const auto f = uiFont(tok::fontLabel);
  for (const auto& l : labels_)
    if (juce::GlyphArrangement::getStringWidth(f, l) > bodyArea().getWidth() - 28.0f) return false;
  return true;
}

void SynapticTrack::paint(juce::Graphics& g) {
  if (wtList_ || detent_) {
    const auto& paint = day::painter();
    const auto r = getLocalBounds().toFloat();
    const bool dotted = bool(getProperties()["u1Dotted"]);
    const bool fm = bool(getProperties()["u1Fm"]);
    const bool process=bool(getProperties()["u1Process"]);
    const auto colour=process?juce::Colour(juce::uint32(int(getProperties()["processInk"]))):day::cyan;
    if (wtList_) {
      if(process) {
        paint.text(g,r.withHeight(14).withTrimmedLeft(3),caption_,8.f,day::smoke,day::Face::bold,juce::Justification::centredLeft);
        const bool type=caption_=="TYPE";
        const auto counter=type && !index_ ? juce::String() :
          juce::String(index_+(type?0:1))+" / "+juce::String(count_-(type?1:0));
        paint.field(g,r.withTrimmedTop(14).reduced(1),shownLabel(),counter,colour,day::state(false,false,isMouseOver(),focusShown(*this,false)));
        return;
      }
      const auto domain = index_ == 0 ? "" : index_ == 1 ? "SHAPE" : index_ < 4 ? "PHASE" : "SPECTRAL";
      if (fm) {
        paint.field(g, r.withHeight(32).reduced(1), shownLabel(), {}, day::orange,
                    day::state(false, false, isMouseOver(), focusShown(*this, false)));
        paint.text(g, r.withTrimmedTop(33), caption_, 11.f, day::graphite, day::Face::bold);
      } else paint.field(g, r.reduced(1), caption_ + "   " + shownLabel(), domain, day::cyan,
                  day::state(false, false, isMouseOver(), focusShown(*this, false)));
    } else {
      auto body = r.withTrimmedTop(19);
      const auto ink = dotted ? day::smoke : day::graphite;
      paint.text(g, r.withHeight(18), caption_, 12.f, ink, day::Face::bold);
      const float cy = body.getCentreY(), step = 15.f;
      const juce::Point<float> c(20.f, cy);
      g.setColour(day::titanium);
      g.fillEllipse(3, cy-16, 34, 34);
      g.setGradientFill(juce::ColourGradient(juce::Colours::white, 8, cy-12, day::titanium, 32, cy+15, false));
      g.fillEllipse(4, cy-16, 32, 32);
      g.setColour(day::smoke);
      g.drawEllipse(4, cy-16, 32, 32, 1.f);
      for (int i = 0; i < count_; ++i) {
        const bool selected = i == index_;
        const float y = cy + step * (float(i) - .5f * (count_-1));
        const auto d = juce::Point<float>(48.f,y)-c;
        const auto u = d / d.getDistanceFromOrigin();
        if (selected) {
          g.setColour(ink);
          g.drawLine({c + u * 4.f, c + u * 15.f}, 2.5f);
        }
        g.setColour(selected && !dotted ? (bool(getProperties()["u1Cross"]) ? day::violet : fm ? day::orange : colour) : day::titanium);
        g.drawLine({c + u * 19.f, c + u * 25.f}, selected ? 2.f : 1.f);
        paint.text(g, {50.f,y-7.5f,r.getWidth()-51.f,15.f}, labels_[i],optionFontSize(*this),selected ? ink : day::smoke,
                   selected ? day::Face::bold : day::Face::label,juce::Justification::centredLeft,0.f);
      }
    }
    if (focusShown(*this, false)) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(r.reduced(1.f),4.f,1.5f);
    }
    return;
  }
  if (day::active(*this) && getHeight() < 32) {
    day::painter().field(g, getLocalBounds().toFloat().reduced(1), labels_[juce::jlimit(0, count_ - 1, index_)], {}, day::accent(r2Domain(domainOf(id_))),
                         day::state(!isEnabled(), false, isMouseOver(), focusShown(*this, false)));
    return;
  }
  if (r1()) {  // SYNAPTIC Machined Track (peintre partagé)
    const auto v = r1View();
    if (day::active(*this)) day::track(g, getLocalBounds(), v, day::componentAccent(*this, v.domain));
    else sbd::r2::paintTrack(g, getLocalBounds(), v);
    return;
  }
  const auto accent = accentOf(domainOf(id_));
  auto top = getLocalBounds().toFloat().reduced(2.0f).removeFromTop(tok::fontLabel * 1.25f);
  drawLabel(g, caption_, top, 1, tok::fontLabel, isEnabled() ? tok::text : tok::textMute, juce::Justification::centredLeft);
  const auto b = bodyArea();
  g.setColour(tok::carbon);
  g.fillRoundedRectangle(b, tok::radiusSmall);
  g.setColour(sbd::ui::focusShown(*this, false) ? tok::focus : tok::glassEdge);
  g.drawRoundedRectangle(b.reduced(0.5f), tok::radiusSmall, sbd::ui::focusShown(*this, false) ? 1.4f : 1.0f);
  g.setFont(uiFont(tok::fontLabel, false));
  if (segmented()) {
    const float w = b.getWidth() / static_cast<float>(count_);
    for (int k = 0; k < count_; ++k) {
      auto r = juce::Rectangle<float>(b.getX() + w * k, b.getY(), w, b.getHeight()).reduced(2.0f);
      if (k == index_) {
        g.setColour(accent.withAlpha(0.22f));
        g.fillRoundedRectangle(r, 2.0f);
        g.setColour(accent);
        g.fillRect(r.getX() + 3.0f, r.getBottom() - 2.0f, r.getWidth() - 6.0f, 2.0f);  // trait synaptique (forme + couleur)
      }
      g.setColour(k == index_ ? tok::text : tok::textDim);
      g.drawText(labels_[k], r, juce::Justification::centred, false);
      if (k > 0) {
        g.setColour(tok::glassEdge);
        g.drawVerticalLine(static_cast<int>(b.getX() + w * k), b.getY() + 4.0f, b.getBottom() - 4.0f);
      }
    }
  } else {
    auto r = b.reduced(6.0f, 0.0f);
    g.setColour(accent);
    g.fillRect(r.getX() - 2.0f, b.getCentreY() - 6.0f, 2.0f, 12.0f);
    g.setColour(tok::text);
    g.drawText(index_ >= 0 && index_ < count_ ? labels_[index_] : juce::String("?"), r.withTrimmedRight(16.0f), juce::Justification::centredLeft, false);
    g.setColour(tok::textDim);
    juce::Path tri;
    const float cx = r.getRight() - 6.0f, cy = b.getCentreY();
    tri.addTriangle(cx - 4.0f, cy - 2.0f, cx + 4.0f, cy - 2.0f, cx, cy + 3.0f);
    g.fillPath(tri);
    g.setFont(numFont(9.5f));
    g.drawText(juce::String(index_ + 1) + "/" + juce::String(count_), r.withTrimmedRight(18.0f), juce::Justification::centredRight, false);
  }
}

void SynapticTrack::mouseDown(const juce::MouseEvent& e) {
  finishTurn();
  if (detent_ && !e.mods.isPopupMenu()) {
    if (e.x >= 46 || e.y < 19 || !e.mods.isLeftButtonDown()) return;
    if (ctx_.select) ctx_.select(id_);
    grabKeyboardFocus();
    lastIndex_ = startIndex_ = index_;
    armed_ = true;
    return;
  }
  if (ctx_.select) ctx_.select(id_);
  grabKeyboardFocus();
  if (e.mods.isPopupMenu() || !segmented()) {
    openList();
    return;
  }
  // segment sous le pointeur, selon la géométrie du rendu (R1 ou 0.4.1) : segment affiché = valeur transmise
  for (int k = 0; k < count_; ++k)
    if (segmentBox(k).contains(e.position)) {
      userSet(static_cast<float>(k));
      return;
    }
}

void SynapticTrack::openList(juce::Rectangle<int> screenArea) {
  juce::PopupMenu m;
  m.addSectionHeader(juce::String(paramSpec(id_).name));
  for (int k = 0; k < count_; ++k) m.addItem(k + 1, labels_[k], true, k == index_);
  juce::Component::SafePointer<SynapticTrack> safe(this);
  auto opt = juce::PopupMenu::Options().withMinimumWidth(getWidth());
  opt = screenArea.isEmpty() ? opt.withTargetComponent(this) : opt.withTargetScreenArea(screenArea);
  ++listsOpened_;
  m.showMenuAsync(opt, [safe](int r) {
    if (safe != nullptr) safe->chooseFromList(r);
  });
}

void SynapticTrack::chooseFromList(int menuResult) {
  if (menuResult > 0) confirmStep(static_cast<float>(menuResult - 1));
}

bool SynapticTrack::keyPressed(const juce::KeyPress& k) {
  const int code = k.getKeyCode();
  if (code == juce::KeyPress::rightKey || code == juce::KeyPress::downKey) return confirmStep(static_cast<float>(std::min(count_ - 1, index_ + 1))), true;
  if (code == juce::KeyPress::leftKey || code == juce::KeyPress::upKey) return confirmStep(static_cast<float>(std::max(0, index_ - 1))), true;
  if (code == juce::KeyPress::homeKey) return confirmStep(0.0f), true;
  if (code == juce::KeyPress::endKey) return confirmStep(static_cast<float>(count_ - 1)), true;
  if (code == juce::KeyPress::returnKey || code == juce::KeyPress::spaceKey) return openList(), true;
  if (code == juce::KeyPress::F10Key && k.getModifiers().isShiftDown()) return openList(), true;  // AX-MENU : même liste qu'au clic droit
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return confirmStep(paramSpec(id_).defaultValue), true;
  return false;
}

std::unique_ptr<juce::AccessibilityHandler> SynapticTrack::createAccessibilityHandler() {
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::comboBox, juce::AccessibilityActions(),
                                                      juce::AccessibilityHandler::Interfaces{std::make_unique<TrackAccessibleValue>(*this, id_)});
}

// ================================================================ NEURAL CELL
NeuralCell::NeuralCell(UiContext& ctx, ParamId id) : juce::ToggleButton(paramSpec(id).name), BoundControl(ctx), id_(id) {
  const auto& s = paramSpec(id);
  caption_ = nomenclatureCaption(id, "NEURAL", juce::String(shortLabel(id)));
  accent_ = isAutonomyArm(id) ? tok::warn : accentOf(domainOf(id));
  link_ = std::make_unique<ParamLink>(ctx.proc, id, [this] {
    updating_ = true;
    setToggleState(link_->base() >= 0.5f, juce::dontSendNotification);
    updating_ = false;
    tick();
  });
  setToggleState(link_->base() >= 0.5f, juce::dontSendNotification);
  setTitle(s.name);
  setHelpText(s.stableId);
  setWantsKeyboardFocus(true);
  setTooltip(juce::String(s.name) + "\n" + s.stableId +
             (isAutonomyArm(id) ? "  |  autonomous arming: switching on by click counts as explicit authorization" : ""));
  onClick = [this] {
    if (updating_) return;
    if (ctx_.select) ctx_.select(id_);
    const bool on = getToggleState();
    link_->complete(on ? 1.0f : 0.0f);
    // armement mis en marche par un clic : intention explicite, qui vaut autorisation (ARCH-G4.3, TA-07w)
    if (on && isAutonomyArm(id_)) ctx_.proc.authorizeAutonomy();
    tick();
  };
  tick();
}

NeuralCell::NeuralCell(UiContext& ctx, const juce::String& text, juce::Colour accent) : juce::ToggleButton(text), BoundControl(ctx) {
  caption_ = text;
  accent_ = accent;
  setTitle(text);
  setWantsKeyboardFocus(true);
  onClick = [this] {
    if (onUserToggle) onUserToggle(getToggleState());
  };
  // un état hors registre n'est pas une commande de paramètre : retiré de l'inventaire de couverture
  auto& r = ctx_.registry;
  r.erase(std::remove(r.begin(), r.end(), static_cast<BoundControl*>(this)), r.end());
}

NeuralCell::~NeuralCell() = default;

void NeuralCell::setCellState(CellState s) {
  if (s != state_) {
    state_ = s;
    repaint();
  }
}

void NeuralCell::tick() {
  if (id_ == ParamId::Count) return;
  const bool on = link_->base() >= 0.5f;
  if (on != getToggleState()) {
    updating_ = true;
    setToggleState(on, juce::dontSendNotification);
    updating_ = false;
  }
  if (!on) setCellState(CellState::Off);
  else if (isAutonomyArm(id_) && !ctx_.proc.autonomyAuthorized()) setCellState(CellState::Armed);
  else setCellState(CellState::Active);
}

// zone du libellé : partagée par le dessin et par la mesure de troncature (UI04-CLIP)
static juce::Rectangle<float> cellTextArea(juce::Rectangle<int> b) {
  return b.toFloat().reduced(1.5f).withTrimmedLeft(22.0f).reduced(2.0f, 1.0f).withTrimmedRight(40.0f);
}

bool NeuralCell::textFits() const {
  if (r1()) return true;  // vérifié par le choix du rendu (une ligne dans la zone R1)
  juce::StringArray lines;
  float sz = 0.0f;
  return layoutLabel(caption_, cellTextArea(getLocalBounds()).getWidth(), 2, tok::fontLabel, lines, sz);
}

namespace {
// correspondance d'un accent 0.4.1 vers le domaine R1 (états et actions hors registre)
sbd::r2::Domain r2DomainOfColour(juce::Colour c) {
  if (c == tok::wt) return sbd::r2::Domain::Wt;
  if (c == tok::fm) return sbd::r2::Domain::Fm;
  if (c == tok::cross) return sbd::r2::Domain::Cross;
  if (c == tok::mod) return sbd::r2::Domain::Mod;
  if (c == tok::alert) return sbd::r2::Domain::Alert;
  return sbd::r2::Domain::Neutral;
}
// zones de texte du peintre NEURAL CELL (une ligne au corps 11 gras) : libellé et état
float r1CellLabelWidth(int w, sbd::r2::CellKind k, bool icon) {
  const float in = static_cast<float>(w) - 6.0f - 20.0f;  // r = lb.reduced(3, 4) ; in = r.reduced(10, 0)
  switch (k) {
    case sbd::r2::CellKind::Toggle: return in - 19.0f - 30.0f;
    case sbd::r2::CellKind::Arm: return in - 19.0f - 50.0f;
    case sbd::r2::CellKind::Action: return icon ? in - 23.0f : in;
    default: return in;
  }
}
juce::String cellStateText(CellState s, bool autonomyArm) {
  // texte d'état : libellés validés du référentiel (state.off, state.armed, state.active, state.on, state.refused ; B2-04)
  switch (s) {
    case CellState::Off: return nomenclatureText("state.off", nomen::kState, "OFF");
    case CellState::Armed: return nomenclatureText("state.armed", nomen::kState, juce::String::fromUTF8("ARMÉ"));
    case CellState::Refused: return nomenclatureText("state.refused", nomen::kState, "REFUS");
    case CellState::Disabled: return juce::String::fromUTF8("\xe2\x80\x94");
    case CellState::Active: break;
  }
  return autonomyArm ? nomenclatureText("state.active", nomen::kState, "ACTIF") : nomenclatureText("state.on", nomen::kState, "ON");
}
}  // namespace

juce::String NeuralCell::r1BlockReason() const {
  const bool arm = id_ != ParamId::Count && isAutonomyArm(id_);
  const float w = r1CellLabelWidth(getWidth(), arm ? sbd::r2::CellKind::Arm : sbd::r2::CellKind::Toggle, false);
  const float lw = sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), caption_);
  // même règle que les actions ; le témoin encastré (rayon 4) tient dans la face
  if (getHeight() < 24) return "height " + juce::String(getHeight()) + " < 24";
  if (lw > w) return juce::String::fromUTF8("label “") + caption_ + juce::String::fromUTF8("” (") + juce::String(lw, 1) + " px) > R1 zone (" + juce::String(w, 1) + " px)";
  return {};
}
bool NeuralCell::r1() const { return r1BlockReason().isEmpty(); }
int NeuralCell::r1Width() const { return r1WidthFor(caption_, id_ != ParamId::Count && isAutonomyArm(id_)); }
int NeuralCell::r1WidthFor(const juce::String& caption, bool autonomyArm) {
  const float lw = sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), caption);
  return static_cast<int>(std::ceil(lw)) + 26 + 19 + (autonomyArm ? 50 : 30) + 1;
}
juce::String NeuralCell::stateText() const { return cellStateText(state_, id_ != ParamId::Count && isAutonomyArm(id_)); }

// AX-03 (B2-05) : Espace et Entrée = même chemin qu'un clic, de façon synchrone (bascule puis onClick ; un armement mis en
// marche au clavier est aussi une intention explicite)
bool NeuralCell::keyPressed(const juce::KeyPress& k) {
  if (isEnabled() && (k.isKeyCode(juce::KeyPress::spaceKey) || k.isKeyCode(juce::KeyPress::returnKey))) {
    if (getClickingTogglesState()) setToggleState(!getToggleState(), juce::dontSendNotification);
    if (onClick) onClick();
    return true;
  }
  return juce::ToggleButton::keyPressed(k);
}

void NeuralCell::paintButton(juce::Graphics& g, bool over, bool down) {
  if (r1()) {  // NEURAL CELL Machined Titanium (peintre partagé) : Toggle, ou Arm pour les armements autonomes
    const bool arm = id_ != ParamId::Count && isAutonomyArm(id_);
    sbd::r2::CellView v;
    v.kind = arm ? sbd::r2::CellKind::Arm : sbd::r2::CellKind::Toggle;
    v.domain = id_ != ParamId::Count ? r2Domain(domainOf(id_)) : r2DomainOfColour(accent_);
    v.label = caption_;
    v.stateText = stateText();
    v.on = state_ == CellState::Active || (id_ == ParamId::Count && getToggleState());
    v.arm = state_ == CellState::Armed ? sbd::r2::CellArm::Armed
                                       : (state_ == CellState::Active ? sbd::r2::CellArm::Active
                                                                      : (state_ == CellState::Refused ? sbd::r2::CellArm::Denied : sbd::r2::CellArm::Off));
    v.disabled = !isEnabled() || state_ == CellState::Disabled;
    v.hover = over;
    v.pressed = down;
    v.focus = sbd::ui::focusShown(*this, false);
    if (day::active(*this)) day::cell(g, getLocalBounds(), v);
    else sbd::r2::paintCell(g, getLocalBounds(), v);
    return;
  }
  auto r = getLocalBounds().toFloat().reduced(1.5f);
  g.setColour(down ? tok::titanium : tok::carbon);
  g.fillRoundedRectangle(r, tok::radiusSmall);
  // contour partiellement lumineux selon l'état (forme + texte : jamais la seule couleur)
  const bool lit = state_ == CellState::Active || state_ == CellState::Armed;
  const juce::Colour c = state_ == CellState::Refused ? tok::alert : (state_ == CellState::Armed ? tok::warn : accent_);
  g.setColour(lit ? c : (over ? tok::titanium.brighter(0.3f) : tok::glassEdge));
  g.drawRoundedRectangle(r.reduced(0.5f), tok::radiusSmall, lit ? 1.6f : 1.0f);
  if (lit) {
    g.setColour(c.withAlpha(0.18f));
    g.fillRoundedRectangle(r.reduced(2.0f), tok::radiusSmall);
  }
  // diode d'état
  const float d = 8.0f;
  auto led = juce::Rectangle<float>(r.getX() + 8.0f, r.getCentreY() - d * 0.5f, d, d);
  g.setColour(lit ? c : tok::titanium);
  if (state_ == CellState::Armed) g.drawEllipse(led, 1.6f);  // ARMÉ : anneau ; ACTIF : disque plein
  else g.fillEllipse(led);
  auto text = cellTextArea(getLocalBounds());
  // même vocabulaire que le rendu R1 (libellés validés, B2-04) ; un état hors registre actif (Drone) reste ACTIVE comme en 0.4.1
  const auto st = cellStateText(state_, id_ == ParamId::Count || isAutonomyArm(id_));
  const float sw = 40.0f;
  g.setFont(numFont(9.5f, true));
  g.setColour(lit ? tok::text : tok::textDim);
  g.drawText(st, juce::Rectangle<float>(text.getRight(), text.getY(), sw, text.getHeight()), juce::Justification::centredRight, false);
  drawLabel(g, caption_, text, 2, tok::fontLabel, isEnabled() ? tok::text : tok::textMute, juce::Justification::centredLeft);
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(r.expanded(1.0f), tok::radiusSmall, 1.0f);
  }
}

// ================================================================ ActionCell
ActionCell::ActionCell(const juce::String& text, juce::Colour accent, bool danger) : juce::TextButton(text), accent_(accent), danger_(danger) {
  setTitle(text);
  setWantsKeyboardFocus(true);
}

juce::String ActionCell::r1BlockReason() const {
  if (danger_) {  // PANIC (B2-03.6) : touche de sûreté R1, libellé carbone centré au corps critique + 1
    if (getHeight() < 24) return "height " + juce::String(getHeight()) + " < 24";
    const float lw = sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontCritical + 1.0f, true), getButtonText());
    if (lw > static_cast<float>(getWidth()) - 6.0f - 8.0f) return juce::String::fromUTF8("safety label > R1 key face");
    return {};
  }
  const auto kind = getClickingTogglesState() ? sbd::r2::CellKind::Toggle : sbd::r2::CellKind::Action;
  const float w = r1CellLabelWidth(getWidth(), kind, kind == sbd::r2::CellKind::Action && icon_ != Icon::None);
  const float lw = sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), getButtonText());
  // face du gabarit (hauteur − 8) au moins égale à une ligne du libellé (11 gras × 1,2) + 2 : hauteur >= 24
  if (getHeight() < 24) return "height " + juce::String(getHeight()) + " < 24";
  if (lw > w) return juce::String::fromUTF8("label “") + getButtonText() + juce::String::fromUTF8("” (") + juce::String(lw, 1) + " px) > R1 zone (" + juce::String(w, 1) + " px)";
  return {};
}
bool ActionCell::r1() const { return r1BlockReason().isEmpty(); }
int ActionCell::r1Width() const {
  if (danger_) return static_cast<int>(std::ceil(sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontCritical + 1.0f, true), getButtonText()))) + 14 + 1;
  const bool toggle = getClickingTogglesState();
  const float lw = sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), getButtonText());
  // zone du libellé (r1CellLabelWidth) : largeur − 26, moins 49 pour une bascule, moins 23 pour une icône
  return static_cast<int>(std::ceil(lw)) + 26 + (toggle ? 49 : (icon_ != Icon::None ? 23 : 0)) + 1;
}
bool ActionCell::textFits() const {
  if (r1()) return true;
  juce::StringArray lines;
  float sz = 0.0f;
  return layoutLabel(getButtonText(), getLocalBounds().toFloat().reduced(1.5f).getWidth() - 8.0f, 2, tok::fontLabel + (danger_ ? 1.0f : 0.0f), lines, sz);
}

bool ActionCell::keyPressed(const juce::KeyPress& k) {  // AX-03 (B2-05) : Espace et Entrée = clic, synchrone
  if (isEnabled() && (k.isKeyCode(juce::KeyPress::spaceKey) || k.isKeyCode(juce::KeyPress::returnKey))) {
    if (getClickingTogglesState()) setToggleState(!getToggleState(), juce::dontSendNotification);
    if (onClick) onClick();
    return true;
  }
  return juce::TextButton::keyPressed(k);
}

void ActionCell::paintButton(juce::Graphics& g, bool over, bool down) {
  if (day::active(*this) && static_cast<bool>(getProperties().getWithDefault("daySelectedAction", false))) {
    auto b = getLocalBounds().toFloat().reduced(1, 2);
    day::painter().key(g, b, {}, day::State::rest);
    g.setColour(down ? day::graphite : over ? day::smoke.brighter(.12f) : day::smoke);
    g.fillRoundedRectangle(b.reduced(2), 3);
    g.setColour(day::violet);
    g.fillRoundedRectangle(b.withTrimmedTop(b.getHeight() - 3).reduced(7, 0), 1.4f);
    day::painter().text(g, b.reduced(4, 2), getButtonText(), 11, juce::Colours::white, day::Face::bold);
    if (focusShown(*this, false)) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(b, 3, 1.4f);
    }
    return;
  }
  if (day::active(*this) && !r1()) {
    day::painter().key(g, getLocalBounds().toFloat().reduced(1), getButtonText(), day::state(!isEnabled(), down, over, focusShown(*this, false)),
                       day::accent(accent_), getClickingTogglesState(), getToggleState());
    return;
  }
  if (r1()) {  // NEURAL CELL R1 : action momentanée = touche Action ; bascule = Toggle (témoin et ON / OFF)
    sbd::r2::CellView v;
    const bool toggle = getClickingTogglesState();
    v.kind = danger_ ? sbd::r2::CellKind::Safety : (toggle ? sbd::r2::CellKind::Toggle : sbd::r2::CellKind::Action);
    v.domain = danger_ ? sbd::r2::Domain::Alert : r2DomainOfColour(accent_);
    v.label = getButtonText();
    v.on = getToggleState();
    v.stateText = toggle ? (getToggleState() ? "ON" : "OFF") : juce::String();
    v.icon = (toggle || danger_) ? sbd::r2::CellIcon::None
                    : (icon_ == Icon::Capture ? sbd::r2::CellIcon::Capture
                                              : (icon_ == Icon::Authorize ? sbd::r2::CellIcon::Authorize
                                                                          : (icon_ == Icon::Pulse ? sbd::r2::CellIcon::Pulse : sbd::r2::CellIcon::None)));
    v.disabled = !isEnabled();
    v.hover = over;
    v.pressed = down;
    v.focus = sbd::ui::focusShown(*this, false);
    if (day::active(*this)) day::cell(g, getLocalBounds(), v);
    else sbd::r2::paintCell(g, getLocalBounds(), v);
    return;
  }
  auto r = getLocalBounds().toFloat().reduced(1.5f);
  const juce::Colour c = danger_ ? tok::alert : accent_;
  if (danger_) {
    g.setColour(down ? tok::alert.brighter(0.2f) : tok::alert.withAlpha(over ? 0.95f : 0.82f));
    g.fillRoundedRectangle(r, tok::radiusSmall);
  } else {
    juce::ColourGradient grad(tok::titanium.brighter(down ? 0.0f : 0.12f), r.getX(), r.getY(), tok::titanium.darker(0.35f), r.getX(), r.getBottom(), false);
    g.setGradientFill(grad);
    g.fillRoundedRectangle(r, tok::radiusSmall);
    g.setColour(getToggleState() ? c : (over ? c.withAlpha(0.7f) : tok::panelEdge.brighter(0.25f)));
    g.drawRoundedRectangle(r.reduced(0.5f), tok::radiusSmall, getToggleState() ? 1.6f : 1.0f);
    g.setColour(c.withAlpha(isEnabled() ? 0.95f : 0.35f));
    g.fillRect(r.getX() + 5.0f, r.getBottom() - 3.0f, 10.0f, 1.6f);  // repère d'action (momentané)
  }
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(r.expanded(1.0f), tok::radiusSmall, 1.0f);
  }
  g.setColour(danger_ ? juce::Colours::white : (isEnabled() ? (refused_ ? tok::alert : tok::text) : tok::textMute));
  juce::StringArray lines;
  float sz = 0.0f;
  layoutLabel(getButtonText(), r.getWidth() - 8.0f, 2, tok::fontLabel + (danger_ ? 1.0f : 0.0f), lines, sz);
  g.setFont(uiFont(sz, true));
  g.drawFittedText(lines.joinIntoString("\n"), r.reduced(4.0f, 1.0f).toNearestInt(), juce::Justification::centred, 2, 1.0f);
}

// ================================================================ TabStrip
void TabStrip::setTabs(const juce::StringArray& names) {
  names_ = names;
  setWantsKeyboardFocus(true);
  repaint();
}
void TabStrip::setCurrent(int k) {
  current_ = juce::jlimit(0, std::max(0, names_.size() - 1), k);
  repaint();
}
sbd::r2::TrackView TabStrip::r1View() const {
  sbd::r2::TrackView v;
  v.mode = sbd::r2::TrackMode::Tabs;
  v.domain = r2DomainOfColour(accent_);
  v.options = names_;
  v.index = juce::jlimit(0, std::max(0, names_.size() - 1), current_);
  v.hover = hover_;
  v.disabled = !isEnabled();
  v.focus = sbd::ui::focusShown(*this, false);
  return v;
}
bool TabStrip::r1() const {
  // onglets R1 : largeur = libellé (11 gras) + 24 ; rendu R1 seulement sans réduction d'échelle (aucune troncature)
  if (names_.isEmpty() || getHeight() < 16) return false;
  float total = 0.0f;
  for (const auto& n : names_) total += sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), n) + 24.0f;
  return total <= sbd::r2::trackArea(getLocalBounds(), sbd::r2::TrackMode::Tabs, false).getWidth();
}
void TabStrip::mouseMove(const juce::MouseEvent& e) {
  int h = -1;
  for (int k = 0; k < names_.size(); ++k)
    if (tabRect(k).contains(e.position)) h = k;
  if (h != hover_) {
    hover_ = h;
    repaint();
  }
}
void TabStrip::mouseExit(const juce::MouseEvent&) {
  if (hover_ != -1) {
    hover_ = -1;
    repaint();
  }
}

int TabStrip::r1Width() const {
  // plus petite largeur du composant qui garde le rendu R1 (même calcul que r1 : libellé gras + 24 par onglet, marges de la piste)
  float total = 0.0f;
  for (const auto& n : names_) total += sbd::r2::draw::textWidth(sbd::r2::labelFont(sbd::r2::tok2::fontLabel, true), n) + 24.0f;
  const juce::Rectangle<int> probe(0, 0, 400, tok::tabH);
  const float margin = 400.0f - sbd::r2::trackArea(probe, sbd::r2::TrackMode::Tabs, false).getWidth();
  return static_cast<int>(std::ceil(total + margin)) + 1;
}
namespace {
int spaceTextWidth(const juce::String& name, float height) {
  const auto font = day::painter().font(height, day::Face::bold, 0.f);
  return static_cast<int>(std::ceil(juce::GlyphArrangement::getStringWidth(font, name))) + 14;
}
}
int TabStrip::spaceWidth() const {
  int width = 0;
  for (const auto& name : names_) width += spaceTextWidth(name, spaceFont());
  return width;
}
int TabStrip::preferredWidth() const {
  if (spaceBar_) return std::max(r1Width(), spaceWidth());
  float w = 0.0f;
  for (const auto& n : names_) w += juce::GlyphArrangement::getStringWidth(uiFont(tok::fontLabel, true), n) + 22.0f;
  return static_cast<int>(std::ceil(w));
}
juce::Rectangle<float> TabStrip::tabRect(int k) const {
  if (spaceBar_ && juce::isPositiveAndBelow(k, names_.size())) {
    const int extra = getWidth() - spaceWidth();
    int x = extra * k / names_.size();
    for (int i = 0; i < k; ++i) x += spaceTextWidth(names_[i], spaceFont());
    const int w = spaceTextWidth(names_[k], spaceFont()) + extra * (k + 1) / names_.size() - extra * k / names_.size();
    return juce::Rectangle<int>(x, 0, w, getHeight()).toFloat();
  }
  if (day::workflow(*this) && getHeight() >= 32 && !names_.isEmpty()) {
    const float w = float(getWidth()) / names_.size();
    return {w*k, 0.f, w, float(getHeight())};
  }
  if (r1()) return sbd::r2::trackSegment(getLocalBounds(), r1View(), k);  // géométrie du rendu R1
  const float total = static_cast<float>(preferredWidth());
  const float scale = total > getWidth() ? getWidth() / total : 1.0f;
  float x = 0.0f;
  for (int i = 0; i < names_.size(); ++i) {
    const float w = (juce::GlyphArrangement::getStringWidth(uiFont(tok::fontLabel, true), names_[i]) + 22.0f) * scale;
    if (i == k) return {x, 0.0f, w, static_cast<float>(getHeight())};
    x += w;
  }
  return {};
}
bool TabStrip::textFits() const {
  if (spaceBar_) return spaceWidth() <= getWidth();
  return r1() || preferredWidth() <= getWidth();
}
void TabStrip::paint(juce::Graphics& g) {
  if (spaceBar_) {
    for (int i = 0; i < count(); ++i) {
      auto r = tabRect(i).reduced(2.f, 2.f);
      if (i == current_ || i == hover_) {
        g.setColour(juce::Colours::white.withAlpha(i == current_ ? .92f : .45f));
        g.fillRoundedRectangle(r, 4.f);
      }
      day::painter().text(g, r, names_[i], spaceFont(), day::graphite, day::Face::bold,
                          juce::Justification::centred, 0.f);
      if (i == current_) {
        g.setColour(day::graphite);
        g.fillRoundedRectangle(r.removeFromBottom(2.5f).reduced(6, 0), 1.25f);
        if (focusShown(*this, false)) g.drawRoundedRectangle(tabRect(i).reduced(1), 4, 1.3f);
      }
    }
    return;
  }
  if (day::active(*this) && !names_.isEmpty()) {
    if (day::workflow(*this) && getHeight() >= 32) {
      for (int k=0;k<names_.size();++k) {
        auto r=tabRect(k).reduced(3,3);
        const bool current=k==current_;
        if (current) { g.setColour(day::smoke); g.fillRoundedRectangle(r,4); }
        else if (k==hover_) { g.setColour(juce::Colours::white.withAlpha(.5f)); g.fillRoundedRectangle(r,4); }
        day::painter().text(g,r,names_[k],getHeight()>=44?17.f:getHeight()>=36?15.f:14.f,current?juce::Colours::white:day::graphite,day::Face::bold);
        if(current) {g.setColour(day::accent(accent_));g.fillRoundedRectangle(r.withTrimmedTop(r.getHeight()-3).reduced(8,0),1.5f);}
      }
      if (sbd::ui::focusShown(*this,false)) {g.setColour(day::graphite);g.drawRoundedRectangle(tabRect(current_).reduced(1),4,1.3f);}
      return;
    }
    g.setColour(juce::Colour(0xffc5cdd3));
    g.fillRoundedRectangle(getLocalBounds().toFloat(),4);
    for (int k=0;k<names_.size();++k)
      day::tab(g,tabRect(k),names_[k],k==current_,k==hover_);
    if (sbd::ui::focusShown(*this,false)) {
      g.setColour(day::graphite);
      g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1),4,1.4f);
    }
    return;
  }
  if (r1()) {  // SYNAPTIC Machined Track, onglets (peintre partagé)
    const auto v = r1View();
    if (day::active(*this)) day::track(g, getLocalBounds(), v, day::componentAccent(*this, v.domain));
    else sbd::r2::paintTrack(g, getLocalBounds(), v);
    return;
  }
  g.setColour(tok::carbon.withAlpha(0.6f));
  g.fillRoundedRectangle(getLocalBounds().toFloat(), tok::radiusSmall);
  for (int k = 0; k < names_.size(); ++k) {
    const auto r = tabRect(k).reduced(1.5f, 2.0f);
    const bool cur = k == current_;
    if (cur) {
      g.setColour(tok::panel.brighter(0.08f));
      g.fillRoundedRectangle(r, tok::radiusSmall);
      g.setColour(accent_);
      g.fillRect(r.getX() + 6.0f, r.getBottom() - 2.0f, r.getWidth() - 12.0f, 2.0f);
    }
    g.setColour(cur ? tok::text : tok::textDim);
    g.setFont(uiFont(tok::fontLabel, true));
    g.drawText(names_[k], r, juce::Justification::centred, false);
  }
  if (sbd::ui::focusShown(*this, false)) {
    g.setColour(tok::focus);
    g.drawRoundedRectangle(tabRect(current_).reduced(0.5f), tok::radiusSmall, 1.0f);
  }
}
void TabStrip::mouseDown(const juce::MouseEvent& e) {
  if (spaceBar_ && isShowing()) grabKeyboardFocus();
  for (int k = 0; k < names_.size(); ++k)
    if (tabRect(k).contains(e.position)) {
      setCurrent(k);
      if (onChange) onChange(k);
    }
}
bool TabStrip::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  for (int k = 0; k < names_.size(); ++k)
    // R2-S (phase S-4) : un onglet dont le texte n'est pas (encore) validé n'a pas de bulle : l'infobulle actuelle reste
    if (tabRect(k).contains(local.toFloat()) && k < helpRefs_.size() && helpRefs_[k].isNotEmpty() && help::find(helpRefs_[k]) != nullptr) {
      out.ref = helpRefs_[k];
      out.caption = names_[k];
      out.gest = help::Gest::Tabs;
      return true;
    }
  return false;
}

bool TabStrip::keyPressed(const juce::KeyPress& k) {
  int d = 0;
  if (k.getKeyCode() == juce::KeyPress::rightKey) d = 1;
  if (k.getKeyCode() == juce::KeyPress::leftKey) d = -1;
  if (d == 0) return false;
  setCurrent((current_ + d + names_.size()) % std::max(1, names_.size()));
  if (onChange) onChange(current_);
  return true;
}

// ================================================================ plaques / afficheurs
namespace {
float plateHeadWidth(const Plate& p) { return static_cast<float>(p.getWidth()) - 2.0f - 34.0f; }  // bandeau de titre de Plate::paint
}  // namespace

void Plate::setTitleFitted(const juce::String& full) {
  const bool fits = juce::GlyphArrangement::getStringWidth(uiFont(tok::fontTitle, true), full) <= plateHeadWidth(*this);
  const auto t = fits ? full : full.upToFirstOccurrenceOf("//", false, false).trimEnd();
  if (t != title_) {
    title_ = t;
    repaint();
  }
}

bool Plate::titleFits() const {
  float w = juce::GlyphArrangement::getStringWidth(uiFont(tok::fontTitle, true), title_);
  if (note_.isNotEmpty()) w += juce::GlyphArrangement::getStringWidth(uiFont(tok::fontLabel), note_) + 8.0f;
  return w <= plateHeadWidth(*this);
}

void Plate::paint(juce::Graphics& g) {
  if (day::active(*this) && day::workflow(*this)) {
    auto r=getLocalBounds().toFloat().reduced(1);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff0f2f3),r.getTopLeft(),juce::Colour(0xffdce1e4),r.getBottomLeft(),false));
    g.fillRoundedRectangle(r,8);
    g.setColour(day::graphite.withAlpha(.28f));g.drawRoundedRectangle(r,8,1);
    g.setColour(juce::Colours::white.withAlpha(.85f));g.drawRoundedRectangle(r.reduced(2),6,1);
    auto title=r.reduced(12,0).withHeight(34);
    g.setColour(day::plateAccent(title_,accent_));g.fillRoundedRectangle(title.withWidth(4).reduced(0,8),1.5f);
    day::painter().text(g,title.withTrimmedLeft(12),title_,17,day::graphite,day::Face::bold,juce::Justification::centredLeft);
    g.setColour(day::graphite.withAlpha(.18f));g.drawHorizontalLine(35,r.getX()+10,r.getRight()-10);
    if(active_) {g.setColour(day::graphite);g.drawRoundedRectangle(r.reduced(2),6,1.3f);}
    return;
  }
  if (day::active(*this)) {
    const auto r = getLocalBounds().toFloat().reduced(1);
    const auto c = day::plateAccent(title_, accent_);
    const auto covered = day::coveredPlateRegions(*this);
    const auto drawPlate = [&] {
      day::painter().panel(g,r,title_,c);
      if (!content().contains(g.getClipBounds())) {
        juce::Graphics::ScopedSaveState decorClip(g);
        g.excludeClipRegion(content());
        // Le parent du moniteur dépasse la grille intérieure : protéger aussi tous les enfants.
        for (auto* child : getChildren())
          if (child->isVisible()) g.excludeClipRegion(child->getBounds());
        if (auto* editor = findParentComponentOfClass<juce::AudioProcessorEditor>())
          for (auto* child : editor->getChildren())
            if (child->isVisible() && dynamic_cast<juce::ResizableCornerComponent*>(child) != nullptr)
              g.excludeClipRegion(getLocalArea(child,child->getLocalBounds()));
        if (!g.isClipEmpty()) day::decor::frameHardware(g,r);
      }
      // Gravure passive sur la céramique ; le bandeau de titre reste exclu.
      {
        juce::Graphics::ScopedSaveState save(g);
        const auto usable=getLocalBounds().reduced(7).withTrimmedTop(29).withTrimmedBottom(5);
        if (g.reduceClipRegion(usable)) {
          // La matière de plaque passe sous chaque composant : les contrôles conservent leur peinture,
          // aucun collage rectangulaire n'interrompt l'usinage autour des sélecteurs.
          if (auto* editor = findParentComponentOfClass<juce::AudioProcessorEditor>())
            for (auto* child : editor->getChildren()) if (child->isVisible() && dynamic_cast<juce::ResizableCornerComponent*>(child) != nullptr)
              g.excludeClipRegion(getLocalArea(child,child->getLocalBounds()).expanded(2));
          if (!g.isClipEmpty()) {
            if (!daySurface_) daySurface_ = day::decor::acquireCeramicSurface();
            if (daySurface_) day::decor::ceramicEngineering(g,usable.toFloat(),*daySurface_);
          }
        }
      }
      if (active_) {
        g.setColour(day::graphite);
        g.drawRoundedRectangle(r.reduced(3),3,1.2f);
      }
      if (note_.isNotEmpty()) day::painter().text(g,r.withHeight(24).withTrimmedRight(12),note_,10,day::graphite,
                                                   day::Face::label,juce::Justification::centredRight);
    };
    // DA-05: bounded native plate partition at unit zoom.
    bool splitPlate = false;
#if JUCE_MAC
    const float scale = g.getInternalContext().getPhysicalPixelScaleFactor();
    splitPlate = !covered.isEmpty() && std::isfinite(scale)
        && scale >= 1.0f && scale == std::round(scale);
    for (juce::Component* node = this; splitPlate && node != nullptr; node = node->getParentComponent()) {
      const auto t = node->getTransform();
      splitPlate = t.mat00 == 1.0f && t.mat11 == 1.0f
          && t.mat01 == 0.0f && t.mat10 == 0.0f
          && t.mat02 == std::round(t.mat02) && t.mat12 == std::round(t.mat12)
          && node->getAlpha() == 1.0f && node->getComponentEffect() == nullptr;
    }
#endif
    if (splitPlate) {
      juce::RectangleList<int> visible(g.getClipBounds().getIntersection(getLocalBounds()));
      for (const auto& region : covered) visible.subtract(region);
      for (const auto& area : visible) {
        juce::Graphics::ScopedSaveState restore(g);
        if (g.reduceClipRegion(area)) drawPlate();
      }
    } else {
      juce::Graphics::ScopedSaveState restore(g);
      for (const auto& region : covered) g.excludeClipRegion(region);
      drawPlate();
    }
    return;
  }
  auto r = getLocalBounds().toFloat().reduced(1.0f);
  juce::ColourGradient grad(tok::panel.brighter(0.04f), r.getX(), r.getY(), tok::panel.darker(0.12f), r.getX(), r.getBottom(), false);
  g.setGradientFill(grad);
  g.fillRoundedRectangle(r, tok::radius);
  g.setColour(active_ ? accent_.withAlpha(0.75f) : tok::panelEdge);
  g.drawRoundedRectangle(r.reduced(0.5f), tok::radius, 1.0f);
  // vis de plaque (usinage) et bandeau de titre
  g.setColour(tok::titanium);
  for (auto p : {r.getTopLeft() + juce::Point<float>(6, 6), r.getTopRight() + juce::Point<float>(-6, 6)}) g.fillEllipse(p.x - 1.5f, p.y - 1.5f, 3, 3);
  g.setColour(accent_);
  g.fillRoundedRectangle(r.getX() + 12.0f, r.getY() + 7.0f, 3.0f, 11.0f, 1.0f);
  g.setColour(tok::text);
  g.setFont(uiFont(tok::fontTitle, true));
  auto head = juce::Rectangle<float>(r.getX() + 20.0f, r.getY() + 3.0f, r.getWidth() - 34.0f, 18.0f);
  g.drawText(title_, head, juce::Justification::centredLeft, false);
  if (note_.isNotEmpty()) {
    g.setColour(tok::textDim);
    g.setFont(uiFont(tok::fontLabel));
    g.drawText(note_, head, juce::Justification::centredRight, false);
  }
}

void OpticalDisplay::paint(juce::Graphics& g) {
  // monture Cybernetic HUD R1 à géométrie conservée (DB2-05) : verre, encadrement, titre, nature, source (prise) ;
  // le reflet du verre est dans la monture (aucune trame CRT)
  sbd::r2::HudMount m;
  m.day = day::active(*this);
  m.domain = hudDomain_;
  m.title = title_;
  m.source = tap_;
  m.natures = hudNatures_;
  // peinte directement : une image gardée par afficheur large coûtait trop de mémoire (GS-05, run 53) pour un gain non demandé
  sbd::r2::paintHudBezel(g, getLocalBounds(), m);
}

// ================================================================ ValueField (R2-C, proposé)
class FieldAccessibleValue : public juce::AccessibilityValueInterface {
 public:
  explicit FieldAccessibleValue(ValueField& f) : f_(f) {}
  bool isReadOnly() const override { return false; }
  double getCurrentValue() const override { return f_.shown_; }
  juce::String getCurrentValueAsString() const override { return f_.valueText(); }
  void setValue(double v) override { f_.userSet(static_cast<float>(v)); }
  void setValueAsString(const juce::String& s) override {
    float v = 0.0f;
    if (parseValueText(f_.id_, s, v)) f_.userSet(v);
  }
  AccessibleValueRange getRange() const override {
    const auto& s = paramSpec(f_.id_);
    return {{s.minValue, s.maxValue}, (s.maxValue - s.minValue) * tok::keyStep};
  }

 private:
  ValueField& f_;
};

ValueField::ValueField(UiContext& ctx, ParamId id, juce::String caption, sbd::r2::Domain domain)
    : BoundControl(ctx), ctx_(ctx), id_(id), link_(ctx.proc, id, [this] {
        shown_ = link_.base();
        repaint();
      }),
      caption_(std::move(caption)), domain_(domain) {
  const auto& s = paramSpec(id);
  shown_ = link_.base();
  setTitle(s.name);
  setHelpText(s.stableId);
  setDescription(juce::String(s.name) + " (" + s.stableId + ")");
  setWantsKeyboardFocus(true);
  setTooltip(juce::String(s.name) + " (" + s.stableId + juce::String::fromUTF8(") — drag up/down, Shift: fine; double-click or Enter: type a value; Delete: default"));
}

ValueField::~ValueField() { closeGesture(); }

void ValueField::closeGesture() {
  if (!dragging_) return;
  dragging_ = false;
  link_.end();
  repaint();
}

void ValueField::userSet(float base) {
  closeGesture();
  link_.complete(sanitize(id_, base));
}

void ValueField::stepNorm(double delta) { userSet(link_.fromNorm(juce::jlimit(0.0f, 1.0f, link_.norm() + static_cast<float>(delta)))); }

void ValueField::tick() {
  const bool m = ctx_.proc.telemetry().modulated[static_cast<size_t>(idx(id_))].load(std::memory_order_relaxed) != 0 && ctx_.watch.published();
  if (m != modulated_) {
    modulated_ = m;
    repaint();
  }
}

bool ValueField::textFits() const {
  const auto lb = getLocalBounds();
  if (lb.isEmpty()) return true;
  const auto la = sbd::r2::fieldLabelArea(lb), va = sbd::r2::fieldValueArea(lb);
  const auto& s = paramSpec(id_);
  const auto vf = sbd::r2::valueFont(sbd::r2::tok2::fontLabel);
  const float vw = std::max(juce::GlyphArrangement::getStringWidth(vf, displayValue(id_, s.minValue)), juce::GlyphArrangement::getStringWidth(vf, displayValue(id_, s.maxValue)));
  return juce::GlyphArrangement::getStringWidth(sbd::r2::labelFont(labelPx(), true), caption_) <= la.getWidth() && vw <= va.getWidth() - 8.0f;
}
float ValueField::labelPx() const { return critical_ ? sbd::r2::tok2::fontCritical : sbd::r2::tok2::fontLabel; }

sbd::r2::FieldView ValueField::view() const {
  sbd::r2::FieldView v;
  v.domain = domain_;
  v.label = caption_;
  v.labelPx = labelPx();
  v.valueText = valueText();
  v.modulated = modulated_;
  v.entry = entry_ != nullptr;
  v.disabled = !isEnabled();
  v.hover = hover_;
  v.focus = sbd::ui::focusShown(*this, false);
  v.pressed = dragging_;
  return v;
}

void ValueField::paint(juce::Graphics& g) { sbd::r2::paintField(g, getLocalBounds(), view()); }

void ValueField::mouseDown(const juce::MouseEvent& e) {
  if (!isEnabled() || e.mods.isPopupMenu()) return;
  if (ctx_.select) ctx_.select(id_);
  dragging_ = true;
  startY_ = e.y;
  startNorm_ = link_.norm();
  dragFine_ = e.mods.isShiftDown();
  link_.begin();
  repaint();
}

void ValueField::mouseDrag(const juce::MouseEvent& e) {
  if (!dragging_) return;
  // O-1j (GEST-FINE-01) : rythme d'avant jusqu'à cet événement ; Maj pris ou lâché : repartir de la position (aucun saut)
  const float f = dragFine_ ? static_cast<float>(tok::fineFactor) : 1.0f;
  const float n = juce::jlimit(0.0f, 1.0f, startNorm_ + static_cast<float>(startY_ - e.y) / 160.0f * f);
  link_.during(sanitize(id_, link_.fromNorm(n)));
  if (e.mods.isShiftDown() != dragFine_) {
    dragFine_ = e.mods.isShiftDown();
    startY_ = e.y;
    startNorm_ = n;
  }
}

void ValueField::mouseUp(const juce::MouseEvent&) { closeGesture(); }

void ValueField::mouseDoubleClick(const juce::MouseEvent&) {
  if (isEnabled()) beginNumericEntry();
}

void ValueField::mouseEnter(const juce::MouseEvent&) {
  hover_ = true;
  repaint();
}
void ValueField::mouseExit(const juce::MouseEvent&) {
  hover_ = false;
  repaint();
}

bool ValueField::keyPressed(const juce::KeyPress& k) {
  const double f = k.getModifiers().isShiftDown() ? tok::fineFactor : 1.0;
  const int code = k.getKeyCode();
  if (code == juce::KeyPress::upKey || code == juce::KeyPress::rightKey) return stepNorm(tok::keyStep * f), true;
  if (code == juce::KeyPress::downKey || code == juce::KeyPress::leftKey) return stepNorm(-tok::keyStep * f), true;
  if (code == juce::KeyPress::pageUpKey) return stepNorm(tok::pageStep), true;
  if (code == juce::KeyPress::pageDownKey) return stepNorm(-tok::pageStep), true;
  if (code == juce::KeyPress::homeKey) return userSet(paramSpec(id_).minValue), true;
  if (code == juce::KeyPress::endKey) return userSet(paramSpec(id_).maxValue), true;
  if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return userSet(paramSpec(id_).defaultValue), true;
  if (code == juce::KeyPress::returnKey) {
    if (ctx_.select) ctx_.select(id_);
    beginNumericEntry();
    return true;
  }
  return false;
}

void ValueField::beginNumericEntry() {
  closeGesture();
  entry_ = std::make_unique<juce::TextEditor>();
  auto* ed = entry_.get();
  ed->setFont(sbd::r2::valueFont(sbd::r2::tok2::fontLabel));
  ed->setJustification(juce::Justification::centred);
  ed->setText(juce::String(formatValue(id_, shown_)).upToFirstOccurrenceOf(" ", false, false), false);
  ed->setTitle(juce::String("Entry: ") + paramSpec(id_).name);
  addAndMakeVisible(*ed);
  ed->setBounds(valueBox().toNearestInt().expanded(0, 1));
  ed->selectAll();
  ed->grabKeyboardFocus();
  juce::Component::SafePointer<ValueField> safe(this);
  auto finish = [safe](bool commit) {
    if (safe == nullptr || safe->entry_ == nullptr) return;
    float v = 0.0f;
    if (commit && parseValueText(safe->id_, safe->entry_->getText(), v)) safe->userSet(v);
    juce::MessageManager::callAsync([safe] {
      if (safe != nullptr) {
        safe->entry_.reset();
        safe->grabKeyboardFocus();
      }
    });
  };
  ed->onReturnKey = [finish] { finish(true); };
  ed->onEscapeKey = [finish] { finish(false); };
  ed->onFocusLost = [finish] { finish(true); };
}

void ValueField::resized() {
  if (entry_ != nullptr) entry_->setBounds(valueBox().toNearestInt().expanded(0, 1));
}

std::unique_ptr<juce::AccessibilityHandler> ValueField::createAccessibilityHandler() {
  return std::make_unique<juce::AccessibilityHandler>(*this, juce::AccessibilityRole::slider, juce::AccessibilityActions(),
                                                      juce::AccessibilityHandler::Interfaces{std::make_unique<FieldAccessibleValue>(*this)});
}

// ================================================================ HudDisplay
namespace {
bool sameRows(const std::vector<sbd::r2::DisplayData::Row>& a, const std::vector<sbd::r2::DisplayData::Row>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i)
    if (a[i].key != b[i].key || a[i].value != b[i].value || a[i].level != b[i].level || a[i].led != b[i].led || a[i].colour != b[i].colour) return false;
  return true;
}
bool sameRow(const sbd::r2::DisplayData::Row& a, const sbd::r2::DisplayData::Row& b) {
  return a.key == b.key && a.value == b.value && a.level == b.level && a.led == b.led && a.colour == b.colour;
}
}  // namespace

int HudDisplay::rowWidth(const juce::String& key, const juce::String& value) {
  // lecture compacte (hudRowsLayout) : zone = largeur − 2 − 8 − 16 ; colonne des clés = clé + 22 ; valeur ; marge 6
  return 26 + static_cast<int>(std::ceil(sbd::r2::draw::textWidth(sbd::r2::draw::hudTitleFont(9.5f), key))) + 22 +
         static_cast<int>(std::ceil(sbd::r2::draw::textWidth(sbd::r2::valueFont(11.0f, true), value))) + 6;
}

bool HudDisplay::rowsFitWidth() const {
  const auto rl = sbd::r2::hudRowsLayout(getLocalBounds(), data_);
  if (!rl.compact) return true;
  float keyW = 0.0f;
  for (size_t i : rl.shown)
    keyW = std::max(keyW, sbd::r2::draw::textWidth(data_.rows[i].level == 0 ? sbd::r2::draw::hudTitleFont(9.5f) : sbd::r2::labelFont(9.5f), data_.rows[i].key));
  if (keyW + 22.0f > rl.area.getWidth() * 0.60f) return false;
  for (size_t i : rl.shown) {
    const bool primary = data_.rows[i].level == 0;
    if (sbd::r2::draw::textWidth(sbd::r2::valueFont(primary ? 11.0f : 10.0f, primary), data_.rows[i].value) > rl.area.getWidth() - keyW - 22.0f) return false;
  }
  return true;
}

void HudDisplay::rowsCut(int& rows, int& keysCut, int& valuesCut) const {
  rows = keysCut = valuesCut = 0;
  if (variant_ != sbd::r2::HudVariant::Autonomy && variant_ != sbd::r2::HudVariant::Diagnostic) return;
  const auto rl = sbd::r2::hudRowsLayout(getLocalBounds(), data_);
  const float keyW = sbd::r2::hudRowsKeyColumn(data_, rl);
  for (size_t n = 0; n < rl.shown.size(); ++n) {
    const auto& row = data_.rows[rl.shown[n]];
    const bool primary = row.level == 0;
    const float more = rl.hidden > 0 && n + 1 == rl.shown.size() ? 24.0f : 0.0f;  // indicateur « +N »
    ++rows;
    if (sbd::r2::draw::textWidth(primary ? sbd::r2::draw::hudTitleFont(sbd::r2::kHudRowKeyPx) : sbd::r2::labelFont(9.5f), row.key) > keyW - 16.0f) ++keysCut;
    if (sbd::r2::draw::textWidth(sbd::r2::valueFont(primary ? sbd::r2::kHudRowPrimaryValuePx : 10.0f, primary), row.value) > rl.area.getWidth() - more - keyW) ++valuesCut;
  }
}

int HudDisplay::rowsNaturalWidth() const {
  // même mesure que rowsCut : colonne des clés = clé la plus longue + 22, entre 40 et 60 % de la zone des lignes
  float longest = 0.0f;
  std::vector<std::pair<float, float>> kv;
  for (const auto& row : data_.rows) {
    const bool primary = row.level == 0;
    const float k = sbd::r2::draw::textWidth(primary ? sbd::r2::draw::hudTitleFont(sbd::r2::kHudRowKeyPx) : sbd::r2::labelFont(9.5f), row.key);
    const float v = sbd::r2::draw::textWidth(sbd::r2::valueFont(primary ? sbd::r2::kHudRowPrimaryValuePx : 10.0f, primary), row.value);
    longest = std::max(longest, k);
    kv.emplace_back(k, v);
  }
  for (int w = 80; w < 4000; w += 2) {
    const float area = sbd::r2::hudMountContent({0, 0, w, 400}).getWidth();
    const float keyW = std::max(area * 0.40f, std::min(longest + 22.0f, area * 0.60f));
    bool ok = true;
    for (const auto& [k, v] : kv) ok = ok && k <= keyW - 16.0f && v <= area - keyW;
    if (ok) return w;
  }
  return 4000;
}

void HudDisplay::setData(sbd::r2::DisplayData d) {
  d.demo = false;  // production : jamais DEMO DATA
  const bool sameHead = d.title == data_.title && d.source == data_.source && d.value == data_.value && d.unit == data_.unit &&
                        d.measure == data_.measure && d.alert == data_.alert && d.peakL == data_.peakL && d.peakR == data_.peakR &&
                        d.holdL == data_.holdL && d.holdR == data_.holdR && d.samples == data_.samples && d.spectrumDb == data_.spectrumDb &&
                        d.unavailable == data_.unavailable &&  // B2-06 : l'état d'indisponibilité est une donnée affichée
                        d.held == data_.held;                  // R2-I (INC-10) : mention HOLD
  const bool same = sameHead && sameRows(d.rows, data_.rows);
  const bool rowsOnly = sameHead && !same && d.rows.size() == data_.rows.size() &&
                        (variant_ == sbd::r2::HudVariant::Diagnostic || variant_ == sbd::r2::HudVariant::Autonomy);
  if (rowsOnly) {
    // CE-B2-06 : seules les lignes modifiées sont invalidées (un panneau pleine page n'est pas repeint en entier à 30 Hz
    // quand une seule mesure change). Géométrie des lignes = celle du peintre (paintHud > mountChrome > r1Rows) ; la
    // bande invalidée couvre la ligne, son filet et l'anticrénelage : rendu identique à un repeint complet.
    const auto was = sbd::r2::hudRowsLayout(getLocalBounds(), data_), now = sbd::r2::hudRowsLayout(getLocalBounds(), d);
    if (was.shown != now.shown || was.rowH != now.rowH) {  // lignes affichées différentes (lignes masquées, « +N ») : repeint complet
      data_ = std::move(d);
      repaint();
      return;
    }
    juce::RectangleList<int> dirty;
    for (size_t n = 0; n < now.shown.size(); ++n)
      if (!sameRow(d.rows[now.shown[n]], data_.rows[now.shown[n]])) {
        const float y = now.area.getY() + now.rowH * static_cast<float>(n);
        dirty.add(juce::Rectangle<int>(0, static_cast<int>(std::floor(y)) - 2, getWidth(), static_cast<int>(std::ceil(now.rowH)) + 5));
      }
    data_ = std::move(d);
    for (const auto& r : dirty) repaint(r);
    return;
  }
  // C-04 (GC-01) : afficheur de barre (Numeric de moins de 70 px) dont seule la lecture change (valeur, unité, alerte,
  // indisponibilité) : seule la zone de la valeur est invalidée, pas la monture ni le titre ni la pastille de nature
  const bool barReading = !same && variant_ == sbd::r2::HudVariant::Numeric && getHeight() < 70 && d.title == data_.title && d.source == data_.source &&
                          d.measure == data_.measure && d.demo == data_.demo && sameRows(d.rows, data_.rows) &&
                          // R2-I (INC-10) : la mention HOLD est dans la zone du titre ; elle paraît et disparaît avec la mesure
                          (d.held && d.unavailable.isEmpty()) == (data_.held && data_.unavailable.isEmpty());
  if (barReading) {
    const auto in = getLocalBounds().toFloat().reduced(1.0f).reduced(4.0f).reduced(11.0f, 8.0f);
    sbd::r2::DisplayData withUnit = d;
    withUnit.unit = "dBFS";  // zone la plus large : valeur et unité
    const float w = sbd::r2::hudBarValueWidth(getLocalBounds(), withUnit) + 30.0f;
    data_ = std::move(d);
    repaint(juce::Rectangle<float>(in.getX() + 46.0f, 0.0f, w + 6.0f, static_cast<float>(getHeight())).getSmallestIntegerContainer());
    return;
  }
  data_ = std::move(d);
  if (!same) repaint();  // aucune invalidation quand les données publiées n'ont pas changé
}

// ================================================================ fabrique et disposition
BoundControl* asBound(juce::Component* c) { return dynamic_cast<BoundControl*>(c); }

juce::Rectangle<int> preferredCell(ParamId id, Density d) {
  const auto& s = paramSpec(id);
  // DB2-13 = A (2026-11-29) : listes de type Z élargies à 180 px (champ R1 de 110 px) pour les noms complets (SPECTRAL
  // MUTATION, addendum B2-04 §4.1) ; ajustement local de disposition, toutes densités
  if (id == ParamId::WtZAType || id == ParamId::WtZBType) return {0, 0, 180, tok::track1.h};
  if (s.type == ParamType::Choice) return {0, 0, d == Density::Micro ? 140 : tok::track1.w, tok::track1.h};
  if (s.type == ParamType::Bool) return {0, 0, tok::cell1.w + (isAutonomyArm(id) ? 40 : 0), tok::cell1.h};
  const auto c = d == Density::XL ? tok::nexusXL : (d == Density::Micro ? tok::nexusMicro : tok::nexusS);
  return {0, 0, c.w, c.h};
}

std::unique_ptr<juce::Component> makeControl(UiContext& ctx, ParamId id, Density d) {
  const auto& s = paramSpec(id);
  if (s.type == ParamType::Choice) return std::make_unique<SynapticTrack>(ctx, id);
  if (s.type == ParamType::Bool) return std::make_unique<NeuralCell>(ctx, id);
  return std::make_unique<ContinuousControl>(ctx, id, Form::Rotary, d);
}

bool ParamPanel::setParams(const std::vector<ParamId>& ids) { return setGroups({{juce::String(), ids}}); }

bool ParamPanel::inGesture() const {
  if (isMouseButtonDown(true)) return true;
  for (const auto& c : controls_)
    if (auto* cc = dynamic_cast<ContinuousControl*>(c.get()); cc != nullptr && cc->inGesture()) return true;
  return false;
}

bool ParamPanel::setGroups(const std::vector<std::pair<juce::String, std::vector<ParamId>>>& groups) {
  bool same = groups.size() == groups_.size();
  for (size_t k = 0; same && k < groups.size(); ++k) same = groups[k].first == groups_[k].first && groups[k].second == groups_[k].second;
  if (same) return true;
  if (inGesture()) return false;  // WS-S02 : aucune recomposition pendant un geste
  groups_ = groups;
  // WS-S05 : les commandes dont le paramètre reste sont réutilisées (même composant) ; seules celles qui quittent le
  // panneau sont détruites, seules celles qui arrivent sont créées
  auto old = std::move(controls_);
  controls_.clear();
  for (const auto& gr : groups_)
    for (auto id : gr.second) {
      std::unique_ptr<juce::Component> c;
      for (auto& o : old)
        if (o != nullptr)
          if (auto* b = asBound(o.get()); b != nullptr && b->boundId() == id) {
            c = std::move(o);
            break;
          }
      if (c == nullptr) {
        c = makeControl(ctx_, id, density_);
        addAndMakeVisible(*c);
      }
      controls_.push_back(std::move(c));
    }
  old.clear();
  resized();
  return true;
}

int ParamPanel::layout(int width, bool apply) {
  int y = 0;
  size_t k = 0;
  if (apply) heads_.clear();
  for (const auto& gr : groups_) {
    if (gr.first.isNotEmpty()) {
      if (apply) heads_.push_back({gr.first, {0, y, width, 18}});
      y += 20;
    }
    int x = 0, rowH = 0, column = 0;
    for (size_t n = 0; n < gr.second.size(); ++n, ++k) {
      auto cell = preferredCell(gr.second[n], density_);
      if (x > 0 && (x + cell.getWidth() > width || (maxColumns_ > 0 && column >= maxColumns_))) {
        x = 0;
        y += rowH + tok::gap / 2;
        rowH = 0;
        column = 0;
      }
      ++column;
      if (apply && k < controls_.size()) controls_[k]->setBounds(x, y, std::min(cell.getWidth(), width), cell.getHeight());
      x += cell.getWidth() + tok::gap / 2;
      rowH = std::max(rowH, cell.getHeight());
    }
    y += rowH + tok::gap;
  }
  return y;
}

int ParamPanel::preferredHeight(int width) const { return const_cast<ParamPanel*>(this)->layout(width, false); }
void ParamPanel::resized() { layout(getWidth(), true); }
void ParamPanel::paint(juce::Graphics& g) {
  for (const auto& h : heads_) {
    g.setColour(accent_.withAlpha(0.7f));
    g.fillRect(h.second.getX(), h.second.getY() + 8, 8, 2);
    g.setColour(day::active(*this) ? day::graphite : tok::textDim);
    g.setFont(uiFont(tok::fontLabel, true));
    g.drawText(h.first, h.second.withTrimmedLeft(12), juce::Justification::centredLeft, false);
    g.setColour(tok::panelEdge);
    const int tw = static_cast<int>(juce::GlyphArrangement::getStringWidth(uiFont(tok::fontLabel, true), h.first));
    g.drawHorizontalLine(h.second.getY() + 9, static_cast<float>(h.second.getX() + 20 + tw), static_cast<float>(h.second.getRight()));
  }
}

}  // namespace sbd::ui
