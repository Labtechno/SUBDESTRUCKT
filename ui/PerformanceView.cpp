// SUBDESTRUCKT — UI — espace PERFORMANCE (ARCH-UI-04) et SYMBIOTIC CORE (périmètre ARCH-UI-04 uniquement : commande
// directe X = cross.fwd, Y = cross.rev, Z = cross.master ; rendu statique provisoire identifié ; aucun renderer 3D,
// aucun morphing, aucun mapping multiparamétrique persistant, aucun nouveau paramètre — ARCH-UI-05).
#include "PerformanceLayout.h"
#include "core/StateCodec.h"
#include "Views.h"
#include "ui/DisplayPrefs.h"
#include "ui/EngineText.h"
#include "ui/r2/Labels.h"

namespace sbd::ui {

namespace {

// ================================================================ SYMBIOTIC CORE (commande directe)
class SymbioticCore : public juce::Component, public juce::SettableTooltipClient, public CorePad {
 public:
  explicit SymbioticCore(UiContext& c)
      : ctx_(c),
        fwd_(c.proc, ParamId::CrossFwd, [this] { repaintPad(); }),
        rev_(c.proc, ParamId::CrossRev, [this] { repaintPad(); }),
        z_(c, ParamId::CrossMaster, Form::LinearV, Density::S),
        // ligne numérique (R2-C, VALUE FIELD validé) : les trois occurrences « NEXUS S » du référentiel pour le Core gardent
        // leur libellé validé (EC-37 : portées par un VALUE FIELD)
        nx_(c, ParamId::CrossFwd, nomenclatureCaption(ParamId::CrossFwd, "NEXUS S", "X  WT>FM"), sbd::r2::Domain::Cross),
        ny_(c, ParamId::CrossRev, nomenclatureCaption(ParamId::CrossRev, "NEXUS S", "Y  FM>WT"), sbd::r2::Domain::Cross),
        nz_(c, ParamId::CrossMaster, nomenclatureCaption(ParamId::CrossMaster, "NEXUS S", "Z  Master"), sbd::r2::Domain::Cross) {
    z_.setCaption("Z  Master");
    // repères critiques (OD-06, INT-08) : libellés des axes et du niveau CROSS au corps critique
    for (auto* f : {&nx_, &ny_, &nz_}) f->setCritical(true);
    z_.setCritical(true);
    nx_.setReferentialFamily("NEXUS S");
    ny_.setReferentialFamily("NEXUS S");
    nz_.setReferentialFamily("NEXUS S");
    addAndMakeVisible(z_);
    for (auto* k : {&nx_, &ny_, &nz_}) addAndMakeVisible(*k);
    setTitle("Symbiotic Core: X = cross.fwd, Y = cross.rev");
    setDescription(juce::String::fromUTF8("Direct X/Y control of CROSS; Z = CROSS Master (vertical channel and numeric entry)"));
    setWantsKeyboardFocus(true);
    setTooltip(juce::String::fromUTF8("SYMBIOTIC CORE — direct control: X = CROSS WT>FM (cross.fwd), Y = CROSS FM>WT (cross.rev), Z = CROSS Master.\n"
               "Drag: X and Y in one gesture; Shift: fine; double-click: defaults; arrow keys: 1 % steps.\n"
               "Page Up / Page Down: Z in 10 % steps.\n"
               "Provisional static rendering, illustrative: the shape does not measure route activity."));
  }
  // CORE-11 (PB-02a) : un glisser du pad ouvre deux gestes hôte ; ils sont refermés au relâchement, au masquage de la vue
  // et à la destruction de l'éditeur (sinon l'hôte garde deux gestes ouverts et l'Undo de la session se bloque)
  ~SymbioticCore() override { closeGesture(); }
  void closeGesture() {
    if (!dragging_) return;
    dragging_ = false;
    fwd_.end();
    rev_.end();
  }
  float shownX() const override { return fwd_.base(); }
  float shownY() const override { return rev_.base(); }
  // geste utilisateur simulé (tests) : même chemin que le glisser
  void userMove(float x, float y) override {
    fwd_.begin();
    rev_.begin();
    fwd_.during(juce::jlimit(0.0f, 1.0f, x));
    rev_.during(juce::jlimit(0.0f, 1.0f, y));
    fwd_.end();
    rev_.end();
  }
  void tick() {
    auto& t = ctx_.proc.telemetry();
    const auto ix = static_cast<size_t>(idx(ParamId::CrossFwd)), iy = static_cast<size_t>(idx(ParamId::CrossRev));
    // G-03a (mode OFF, groupe 2) : point Effective du plan CROSS seulement en REACTIVE ; OFF : base seule
    const bool m = DisplayPrefs::reactive() && (t.modulated[ix].load() || t.modulated[iy].load());
    const float ex = m ? t.effective[ix].load() : -1.0f, ey = m ? t.effective[iy].load() : -1.0f;
    // C-07 (GC-01) : le rendu dépend de X, Y, Z et de l'Effective ; il est rogné au plan (CORE-06) : seul le plan est
    // invalidé, pas le canal Z, les libellés ni les cases de valeur (ils se repeignent eux-mêmes)
    const float zNow = ctx_.proc.parameters().base(idx(ParamId::CrossMaster));
    if (ex != effX_ || ey != effY_ || zNow != zShown_) {
      effX_ = ex;
      effY_ = ey;
      zShown_ = zNow;
      repaintPad();
    }
  }
  // R2-C (C-03) : géométrie fixée par la disposition de PERFORMANCE (ui/PerformanceLayout.h), en coordonnées locales.
  // Le titre et le statut STATIC PREVIEW sont portés par la plaque (statut secondaire, à droite : WS-P12).
  void setGeometry(juce::Rectangle<int> pad, juce::Rectangle<int> zCell, juce::Rectangle<int> xLabel, juce::Rectangle<int> yLabel, juce::Rectangle<int> strip, bool compact) {
    pad_ = pad.toFloat();
    xLabel_ = xLabel;
    yLabel_ = yLabel;
    strip_ = strip;
    compact_ = compact;
    z_.setBounds(zCell);
    ValueField* f[3] = {&nx_, &ny_, &nz_};
    if (compact) {  // ligne numérique : largeur du libellé de chaque axe plus une part égale du reste (aucun libellé tronqué)
      float lw[3], total = 0.0f;
      for (int k = 0; k < 3; ++k)
        total += lw[k] = std::ceil(juce::GlyphArrangement::getStringWidth(sbd::r2::labelFont(f[k]->labelPx(), true), f[k]->labelShown()));
      const float share = (static_cast<float>(strip.getWidth()) - total) / 3.0f;
      float x = static_cast<float>(strip.getX());
      for (int k = 0; k < 3; ++k) {
        const float w = lw[k] + share;
        const int x0 = juce::roundToInt(x), x1 = k == 2 ? strip.getRight() : juce::roundToInt(x + w);
        f[k]->setBounds(x0, strip.getY(), x1 - x0, strip.getHeight());
        x += w;
      }
    } else {
      const int w = strip.getWidth() / 3;
      for (int k = 0; k < 3; ++k) f[k]->setBounds(strip.getX() + k * w, strip.getY(), w, strip.getHeight());
    }
    repaint();
  }
  juce::Rectangle<float> padBox() const override { return pad_; }
  bool effectiveShown() const override { return effX_ >= 0.0f || effY_ >= 0.0f; }
  void repaintPad() { repaint(pad_.getSmallestIntegerContainer()); }
  void focusGained(FocusChangeType) override { repaint(); }  // cadre de focus autour du plan
  void focusLost(FocusChangeType) override { repaint(); }
  ContinuousControl& zControl() { return z_; }
  static juce::Font axisFont() { return uiFont(sbd::r2::tok2::fontCritical, true); }
  float axisFontHeight() const { return compact_ ? 0.0f : sbd::r2::tok2::fontCritical; }  // COMPACT : libellés portés par la ligne numérique
  bool axisLabelsFit() const {
    if (compact_) return true;
    const auto f = axisFont();
    return juce::GlyphArrangement::getStringWidth(f, nomenclatureText("perf.core.x-axis", nomen::kOut, "X  cross.fwd  WT>FM")) <= static_cast<float>(xLabel_.getWidth()) &&
           juce::GlyphArrangement::getStringWidth(f, nomenclatureText("perf.core.y-axis", nomen::kOut, "Y  cross.rev  FM>WT")) <= static_cast<float>(yLabel_.getHeight()) &&
           f.getHeight() <= static_cast<float>(xLabel_.getHeight()) + 2.0f && f.getHeight() <= static_cast<float>(yLabel_.getWidth()) + 0.5f &&
           !xLabel_.toFloat().intersects(pad_) && !yLabel_.toFloat().intersects(pad_);
  }
  ValueField& field(int axis) { return axis == 0 ? nx_ : (axis == 1 ? ny_ : nz_); }
  bool inGesture() const { return dragging_ || nx_.inGesture() || ny_.inGesture() || nz_.inGesture() || z_.inGesture(); }
  void paint(juce::Graphics& g) override {
    // libellés d'axe à côté de l'axe (CORE-03), hors de la zone de rendu ; en COMPACT ils sont portés par la ligne numérique
    if (!compact_) {
      g.setFont(axisFont());  // CORE-03 : corps critique (OD-06)
      g.setColour(tok::text);
      g.drawText(nomenclatureText("perf.core.x-axis", nomen::kOut, "X  cross.fwd  WT>FM"), xLabel_, juce::Justification::centred, false);
      juce::Graphics::ScopedSaveState save(g);
      g.addTransform(juce::AffineTransform::rotation(-juce::MathConstants<float>::halfPi, static_cast<float>(yLabel_.getCentreX()), static_cast<float>(yLabel_.getCentreY())));
      g.drawText(nomenclatureText("perf.core.y-axis", nomen::kOut, "Y  cross.rev  FM>WT"),
                 juce::Rectangle<int>(0, 0, yLabel_.getHeight(), yLabel_.getWidth()).withCentre(yLabel_.getCentre()), juce::Justification::centred, false);
    }
    // bandeau CROSS : liaison du Core vers ses trois valeurs (couleur du domaine, sans donnée)
    if (!strip_.isEmpty()) {
      g.setColour(tok::cross.withAlpha(0.07f));
      g.fillRoundedRectangle(strip_.toFloat().expanded(2.0f, 1.0f), tok::radiusSmall);
      g.setColour(tok::cross.withAlpha(0.30f));
      g.drawRoundedRectangle(strip_.toFloat().expanded(2.0f, 1.0f).reduced(0.5f), tok::radiusSmall, 1.0f);
    }
    // verre optique
    g.setColour(tok::glass);
    g.fillRoundedRectangle(pad_, tok::radius);
    g.setColour(tok::glassEdge);
    g.drawRoundedRectangle(pad_.reduced(0.5f), tok::radius, 1.2f);
    // CORE-06 : le plan XY est la seule zone de rendu ; tout ce qui dépend des valeurs est rogné à son carré
    juce::Graphics::ScopedSaveState renderClip(g);
    const bool focusRing = hasKeyboardFocus(false);
    if (focusRing) {  // cadre de focus : hors du rendu, autour du plan (peint avant le rognage)
      g.setColour(tok::focus);
      g.drawRoundedRectangle(pad_.expanded(2.0f), tok::radius, 1.0f);
    }
    g.reduceClipRegion(pad_.getSmallestIntegerContainer());
    const float x = fwd_.base(), y = rev_.base();
    const float z = ctx_.proc.parameters().base(idx(ParamId::CrossMaster));
    const auto p = toScreen(x, y);
    // membranes statiques : anneaux déformés déterministes (aucune animation, aucune mesure simulée)
    const auto c = pad_.getCentre();
    for (int k = 7; k >= 1; --k) {
      const float rr = pad_.getWidth() * 0.06f * static_cast<float>(k) * (0.55f + 0.45f * z);
      juce::Path ring;
      for (int a = 0; a <= 96; ++a) {
        const float th = juce::MathConstants<float>::twoPi * static_cast<float>(a) / 96.0f;
        const float wob = 1.0f + 0.07f * std::sin(3.0f * th + static_cast<float>(k)) + 0.04f * std::sin(5.0f * th - 0.7f * static_cast<float>(k));
        const float px = c.x + (p.x - c.x) * (1.0f - static_cast<float>(k) / 8.0f) + rr * wob * std::cos(th);
        const float py = c.y + (p.y - c.y) * (1.0f - static_cast<float>(k) / 8.0f) + rr * wob * std::sin(th);
        a == 0 ? ring.startNewSubPath(px, py) : ring.lineTo(px, py);
      }
      ring.closeSubPath();
      const auto col = tok::wt.interpolatedWith(tok::fm, static_cast<float>(k) / 8.0f).interpolatedWith(tok::cross, 0.35f);
      g.setColour(col.withAlpha(0.05f + 0.05f * z));
      g.fillPath(ring);
      g.setColour(col.withAlpha(0.22f + 0.25f * z));
      g.strokePath(ring, juce::PathStrokeType(1.0f));
    }
    // axes et graduations
    g.setColour(tok::glassEdge);
    for (int k = 1; k < 4; ++k) {
      const float gx = pad_.getX() + pad_.getWidth() * static_cast<float>(k) / 4.0f;
      const float gy = pad_.getY() + pad_.getHeight() * static_cast<float>(k) / 4.0f;
      g.drawVerticalLine(static_cast<int>(gx), pad_.getY() + 4.0f, pad_.getBottom() - 4.0f);
      g.drawHorizontalLine(static_cast<int>(gy), pad_.getX() + 4.0f, pad_.getRight() - 4.0f);
    }
    // Effective (télémétrie réelle agrégée) : distinct de la Base
    if (effX_ >= 0.0f) {
      const auto e = toScreen(effX_, effY_);
      g.setColour(tok::mod);
      g.drawEllipse(e.x - 7.0f, e.y - 7.0f, 14.0f, 14.0f, 1.5f);
      g.drawLine(p.x, p.y, e.x, e.y, 1.0f);
    }
    // position Base
    g.setColour(tok::text);
    g.drawLine(p.x - 10.0f, p.y, p.x + 10.0f, p.y, 1.4f);
    g.drawLine(p.x, p.y - 10.0f, p.x, p.y + 10.0f, 1.4f);
    g.fillEllipse(p.x - 3.5f, p.y - 3.5f, 7.0f, 7.0f);
    if (z <= 0.0f) {
      g.setColour(tok::textDim);
      g.setFont(uiFont(tok::fontLabel));
      g.drawText(juce::String::fromUTF8("Master = 0: continuous contributions cancelled (sync, Cross Audio and tails unaffected)"),
                 pad_.reduced(10.0f).removeFromBottom(34.0f), juce::Justification::centredLeft, false);
    }
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if (!pad_.contains(e.position)) return;
    if (ctx_.select) ctx_.select(ParamId::CrossFwd);
    dragging_ = true;
    start_ = e.position;
    sx_ = fwd_.base();
    sy_ = rev_.base();
    fwd_.begin();
    rev_.begin();
    if (!e.mods.isShiftDown()) {  // clic = position absolue
      const auto v = fromScreen(e.position);
      sx_ = v.x;
      sy_ = v.y;
      fwd_.during(sx_);
      rev_.during(sy_);
    }
  }
  void mouseDrag(const juce::MouseEvent& e) override {
    if (!dragging_ || pad_.getWidth() < 1.0f || pad_.getHeight() < 1.0f) return;  // plan vide (fenêtre réduite pendant le geste) : aucune écriture
    const float f = e.mods.isShiftDown() ? 0.1f : 1.0f;
    const auto a = plot();
    const float nx = juce::jlimit(0.0f, 1.0f, sx_ + (e.position.x - start_.x) / a.getWidth() * f);
    const float ny = juce::jlimit(0.0f, 1.0f, sy_ - (e.position.y - start_.y) / a.getHeight() * f);
    fwd_.during(nx);
    rev_.during(ny);
  }
  void mouseUp(const juce::MouseEvent&) override { closeGesture(); }
  void mouseDoubleClick(const juce::MouseEvent& e) override {
    if (!pad_.contains(e.position)) return;
    userMove(paramSpec(ParamId::CrossFwd).defaultValue, paramSpec(ParamId::CrossRev).defaultValue);
  }
  bool keyPressed(const juce::KeyPress& k) override {
    const float s = k.getModifiers().isShiftDown() ? 0.001f : 0.01f;
    float dx = 0.0f, dy = 0.0f;
    if (k.getKeyCode() == juce::KeyPress::leftKey) dx = -s;
    else if (k.getKeyCode() == juce::KeyPress::rightKey) dx = s;
    else if (k.getKeyCode() == juce::KeyPress::upKey) dy = s;
    else if (k.getKeyCode() == juce::KeyPress::downKey) dy = -s;
    else if (k.getKeyCode() == juce::KeyPress::pageUpKey || k.getKeyCode() == juce::KeyPress::pageDownKey) {  // CORE-09 : Z par pas de 10 %
      const float z = ctx_.proc.parameters().base(idx(ParamId::CrossMaster));
      z_.userSet(juce::jlimit(0.0f, 1.0f, z + (k.getKeyCode() == juce::KeyPress::pageUpKey ? 0.1f : -0.1f)));
      return true;
    } else return false;
    if (dx != 0.0f) fwd_.complete(juce::jlimit(0.0f, 1.0f, fwd_.base() + dx));
    if (dy != 0.0f) rev_.complete(juce::jlimit(0.0f, 1.0f, rev_.base() + dy));
    return true;
  }

 private:
  // Zone utile du plan (C-05) : le plan réduit de 8 px, pour que le réticule Base reste entier aux valeurs extrêmes alors
  // que le rendu est rogné au plan (CORE-06). Le clic et le tracé utilisent la même zone ; un clic dans la marge donne 0 ou 1.
  juce::Rectangle<float> plot() const { return pad_.reduced(std::min(8.0f, pad_.getWidth() * 0.25f)); }
  juce::Point<float> toScreen(float x, float y) const {
    const auto a = plot();
    return {a.getX() + x * a.getWidth(), a.getBottom() - y * a.getHeight()};
  }
  juce::Point<float> fromScreen(juce::Point<float> p) const {
    const auto a = plot();
    return {juce::jlimit(0.0f, 1.0f, (p.x - a.getX()) / a.getWidth()), juce::jlimit(0.0f, 1.0f, (a.getBottom() - p.y) / a.getHeight())};
  }
  UiContext& ctx_;
  ParamLink fwd_, rev_;
  ContinuousControl z_;
  ValueField nx_, ny_, nz_;
  juce::Rectangle<float> pad_;
  juce::Rectangle<int> xLabel_, yLabel_, strip_;
  bool compact_ = false;
  bool dragging_ = false;
  juce::Point<float> start_;
  float sx_ = 0.0f, sy_ = 0.0f, effX_ = -1.0f, effY_ = -1.0f, zShown_ = -1.0f;
};

// ================================================================ PERFORMANCE
class PerformanceView : public SpaceView, public PerfProbe {
 public:
  explicit PerformanceView(UiContext& c)
      : SpaceView(c),
        wtPlate_("WAVETABLE  //  X Y Z", tok::wt),
        fmPlate_("FM  //  contextual controls", tok::fm),
        corePlate_("SYMBIOTIC CORE", tok::cross),
        monitorPlate_("MONITOR", tok::textDim),
        autoPlate_(juce::String::fromUTF8("AUTONOMOUS STATES"), tok::warn),
        macroPlate_("MACROS  M1 - M4", tok::mod),
        balPlate_(juce::String::fromUTF8("BALANCE  //  pre-chain"), tok::cross),
        outPlate_("OUTPUT", tok::text),
        wx_(c, ParamId::WtX, Form::Rotary, Density::XL),
        wy_(c, ParamId::WtY, Form::Rotary, Density::XL),
        wz_(c, ParamId::WtZ, Form::Rotary, Density::XL),
        core_(c),
        monitor_(c.proc),
        bal_(c, ParamId::PerfBalance, Form::LinearH, Density::S),
        out_(c, ParamId::OutGain, Form::LinearV, Density::S),
        wxS_(c, ParamId::WtX, Form::Rotary, Density::S),
        wyS_(c, ParamId::WtY, Form::Rotary, Density::S),
        wzS_(c, ParamId::WtZ, Form::Rotary, Density::S),
        balS_(c, ParamId::PerfBalance, Form::Rotary, Density::S),
        outS_(c, ParamId::OutGain, Form::Rotary, Density::S),
        wtPos_(c.proc),
        fmNet_(c.proc),
        authorize_(nomenclatureText("bar.authorize", nomen::kOut, "Autoriser"), tok::warn) {  // même action que la barre (référentiel : bar.authorize)
    wtTitle_ = wtPlate_.title();  // titres complets (ceux de la construction), pour l'ajustement à la largeur
    fmTitle_ = fmPlate_.title();
    balTitle_ = balPlate_.title();
    wx_.setCaption("X  position");
    wy_.setCaption("Y  position");
    wz_.setCaption("Z  Master");
    wxS_.setCaption("X");  // occurrences « NEXUS S » de PERFORMANCE dans le référentiel (libellé actuel : X, Y, Z Master)
    wyS_.setCaption("Y");
    wzS_.setCaption("Z Master");
    balS_.setCaption(juce::String::fromUTF8("WT ‹ › FM"));
    outS_.setCaption("Output Gain");
    // statut du rendu provisoire : secondaire, à droite du titre de la plaque (WS-P12)
    corePlate_.setTitle2("SYMBIOTIC CORE", nomenclatureText("perf.core.status", nomen::kOut, juce::String::fromUTF8("RENDU STATIQUE PROVISOIRE · illustratif · moteur 3D : ARCH-UI-05")));
    for (int k = 0; k < 4; ++k) {
      macro_[k] = std::make_unique<ContinuousControl>(c, static_cast<ParamId>(idx(ParamId::Macro1) + k), Form::Rotary, Density::S);
      macro_[k]->setCaption("M" + juce::String(k + 1));
      macro_[k]->setCritical(true);  // repère critique (OD-06, INT-08)
      macroPlate_.addAndMakeVisible(*macro_[k]);
      names_[k].setEditable(false, true);
      names_[k].setFont(uiFont(tok::fontLabel, true));
      names_[k].setJustificationType(juce::Justification::centred);
      names_[k].setColour(juce::Label::textColourId, tok::mod);
      names_[k].setColour(juce::Label::backgroundColourId, tok::carbon);
      names_[k].setTooltip(juce::String::fromUTF8("Macro name (double-click to rename; saved with the preset)"));
      names_[k].setTitle("Macro name " + juce::String(k + 1));
      names_[k].onTextChange = [this, k] { ctx_.proc.setMacroName(k, names_[k].getText().toStdString()); };
      macroPlate_.addAndMakeVisible(names_[k]);
    }
    bal_.setCaption(juce::String::fromUTF8("WT ‹ › FM"));
    out_.setCaption("Output Gain");
    // EC-03 (CE-B2-05) : la mesure de crête n'est plus dessinée dans le canal du paramètre OUT GAIN ; elle est affichée
    // par l'afficheur PEAK (MEAS) adjacent, dans la même plaque (aucune réorganisation)
    peak_.onClick = [this] {  // R2-I (INC-10) : un clic sur la lecture remet le maintien à zéro, pour toutes les lectures
      if (ctx_.resetPeakHold) ctx_.resetPeakHold();
    };
    // textes M-1 validés conservés tels quels ; R2-I (INC-10) : phrase ajoutée sur la lecture tenue et le clic
    peak_.setTooltip(juce::String::fromUTF8("Sample peak of the final output (L and R), per block; 1.5 s hold computed by the interface. "
                                            "Red above 0 dBFS. A measurement, distinct from the Output Gain parameter.") +
                     " The number shows the held peak, the bars the last block; click to reset the hold." +
                     " Read 30 times per second: the peak of a block between two reads is not shown. NO DATA when no audio block is processed.");
    monitor_.setWatch(&c.watch);  // B2-06 : disponibilité des mesures de l'oscilloscope et du spectre
    auto_.setTooltip((juce::String::fromUTF8("States published by the engine: Drone, armings, execution authorization, transport.") + " Output: SIGNAL or SILENCE from the measured peak only."));
    wtPlate_.addAndMakeVisible(wx_);
    wtPlate_.addAndMakeVisible(wy_);
    wtPlate_.addAndMakeVisible(wz_);
    for (auto* k : {&wxS_, &wyS_, &wzS_}) {
      k->setCritical(true);  // repère critique (OD-06, INT-08)
      wtPlate_.addChildComponent(*k);
    }
    wtPlate_.addChildComponent(wtPos_);
    fmPlate_.addChildComponent(fmNet_);
    balPlate_.addChildComponent(balS_);
    outPlate_.addChildComponent(outS_);
    corePlate_.addAndMakeVisible(core_);
    monitorPlate_.addAndMakeVisible(monitor_);
    balPlate_.addAndMakeVisible(bal_);
    outPlate_.addAndMakeVisible(out_);
    outPlate_.addAndMakeVisible(peak_);
    autoPlate_.addAndMakeVisible(auto_);
    for (auto* l : {&fmInfo_, &autoInfo_, &outInfo_, &balInfo_}) {
      l->setFont(numFont(10.0f));
      l->setColour(juce::Label::textColourId, tok::textDim);
      l->setJustificationType(juce::Justification::topLeft);
    }
    fmPlate_.addAndMakeVisible(fmInfo_);
    autoPlate_.addAndMakeVisible(autoInfo_);
    outPlate_.addAndMakeVisible(outInfo_);
    balPlate_.addAndMakeVisible(balInfo_);
    // perf.balance.note (P1) : PRE-CHAIN ; le nom complet validé du référentiel passe dans l'infobulle
    balInfo_.setText(nomenclatureText("perf.balance.note", nomen::kOut, juce::String::fromUTF8("Balance audio post-Amp…")), juce::dontSendNotification);
    balInfo_.setTooltip(juce::String::fromUTF8(labels::fullName("perf.balance.note", nomen::kOut)));
    authorize_.onClick = [this] { ctx_.proc.authorizeAutonomy(); };
    // WS-P04 : quand l'afficheur de la plaque masque des lignes (« +N »), un clic ouvre le panneau complet au-dessus de la
    // composition ; un clic sur le panneau le referme
    auto_.onClick = [this] {
      if (statesPanel_.isVisible() || auto_.hiddenRows() > 0 || auto_.compactRows()) showStatesPanel(!statesPanel_.isVisible());
    };
    statesPanel_.onClick = [this] { showStatesPanel(false); };
    statesPanel_.setTooltip("All autonomous states. Click to close.");
    addChildComponent(statesPanel_);
    authorize_.setIcon(ActionCell::Icon::Authorize);  // icône R1 (LAB-A02)
    authorize_.setTooltip(juce::String::fromUTF8("Autonomous states suspended: authorize their execution in this instance (explicit action)"));
    autoPlate_.addChildComponent(authorize_);
    for (auto* p : std::initializer_list<juce::Component*>{&wtPlate_, &fmPlate_, &corePlate_, &monitorPlate_, &autoPlate_, &macroPlate_, &balPlate_, &outPlate_})
      addAndMakeVisible(*p);
    refreshState();
  }
  int numTabs() const override { return 1; }
  juce::String tabName(int) const override { return "PERFORMANCE"; }
  void showTab(int) override {}
  void cancelGestures() override {
    core_.closeGesture();
    showStatesPanel(false);
  }
  void showStatesPanel(bool show) {
    if (show) {
      const auto& L = layout_;
      const int w = std::min(300, std::max(1, getWidth() - 16)), h = std::min(212, std::max(1, getHeight() - 16));
      auto r = juce::Rectangle<int>(L.states.getX(), L.states.getBottom() - h, w, h);
      statesPanel_.setBounds(r.constrainedWithin(getLocalBounds().reduced(8)));
      statesPanel_.setData(auto_.data());
      statesPanel_.toFront(false);
    }
    statesPanel_.setVisible(show);
  }
  int currentTab() const override { return 0; }
  // OD-04 : sous le plus petit canvas de la disposition COMPACT, la vue garde cette taille et défile (CONSTRAINED)
  juce::Point<int> minimumSize() const override { return {kPerfThresholdsMirror.compactW, kPerfThresholdsMirror.compactH}; }
  const PerfLayout& perfLayout() const override { return layout_; }
  bool perfLayoutPending() const override { return pendingLayout_; }
  juce::Component& perfCore() override { return core_; }
  float perfAxisFontHeight() const override { return core_.axisFontHeight(); }
  bool perfAxisLabelsFit() const override { return core_.axisLabelsFit(); }
  int perfTitlesTruncated() const override {
    int n = 0;
    for (const auto* p : {&wtPlate_, &fmPlate_, &corePlate_, &monitorPlate_, &autoPlate_, &macroPlate_, &balPlate_, &outPlate_}) n += p->titleFits() ? 0 : 1;
    return n;
  }
  int perfStatesHidden() const override { return auto_.hiddenRows(); }
  juce::Component* perfStatesPanel() override { return statesPanel_.isVisible() ? &statesPanel_ : nullptr; }
  std::vector<CriticalMark> perfCriticalMarks() override {  // INT-08 : corps lus sur les composants visibles
    const bool compact = !layout_.hudColumn, xl = layout_.xl;
    std::vector<CriticalMark> v;
    const auto cc = [&v](const char* name, const ContinuousControl& c) { v.push_back({name, c.labelPxUsed(), c.labelPxRequested(), true}); };
    cc("WT X", xl ? wx_ : wxS_);
    cc("WT Y", xl ? wy_ : wyS_);
    cc("WT Z", xl ? wz_ : wzS_);
    cc("Z CROSS LVL", core_.zControl());
    for (int k = 0; k < 4; ++k) cc(k == 0 ? "M1" : (k == 1 ? "M2" : (k == 2 ? "M3" : "M4")), *macro_[k]);
    if (compact) {  // libellés d'axe portés par la ligne numérique
      v.push_back({"Core axis X", core_.field(0).labelPx(), sbd::r2::tok2::fontCritical, true});
      v.push_back({"Core axis Y", core_.field(1).labelPx(), sbd::r2::tok2::fontCritical, true});
    } else {
      v.push_back({"Core axis X", core_.axisFontHeight(), sbd::r2::tok2::fontCritical, true});
      v.push_back({"Core axis Y", core_.axisFontHeight(), sbd::r2::tok2::fontCritical, true});
    }
    return v;
  }
  std::vector<Part> perfParts() override {
    const bool compact = !layout_.hudColumn, xl = layout_.xl;
    std::vector<Part> v = {{"WT", &wtPlate_},          {"FM", &fmPlate_},           {"Core", &corePlate_},        {"Monitor", &monitorPlate_},
                           {"States", &autoPlate_},    {"Macros", &macroPlate_},    {"Balance", &balPlate_},      {"Output", &outPlate_},
                           {"WT X", xl ? &wx_ : &wxS_}, {"WT Y", xl ? &wy_ : &wyS_}, {"WT Z", xl ? &wz_ : &wzS_},  {"Z CROSS LVL", &core_.zControl()},
                           {"X field", &core_.field(0)}, {"Y field", &core_.field(1)}, {"Z field", &core_.field(2)}, {"M1", macro_[0].get()},
                           {"M2", macro_[1].get()},    {"M3", macro_[2].get()},     {"M4", macro_[3].get()},      {"BALANCE", compact ? &balS_ : &bal_},
                           {"OUT GAIN", compact ? &outS_ : &out_}, {"PEAK", &peak_}, {"Monitor panel", &monitor_}, {"States display", &auto_}};
    if (fmIndex_) v.push_back({"FM INDEX", xl ? fmIndex_.get() : fmIndexS_.get()});
    if (fmFb_) v.push_back({"FM FDBK", xl ? fmFb_.get() : fmFbS_.get()});
    for (auto& n : names_) v.push_back({"macro name", &n});
    if (wtPos_.isVisible()) v.push_back({"WT display", &wtPos_});
    if (fmNet_.isVisible()) v.push_back({"FM display", &fmNet_});
    return v;
  }
  bool gestureActive() const {
    if (core_.inGesture()) return true;
    for (const auto* k : {&wx_, &wy_, &wz_, &wxS_, &wyS_, &wzS_, &bal_, &out_, &balS_, &outS_})
      if (k->inGesture()) return true;
    for (const auto* k : {fmIndex_.get(), fmFb_.get(), fmIndexS_.get(), fmFbS_.get(), macro_[0].get(), macro_[1].get(), macro_[2].get(), macro_[3].get()})
      if (k != nullptr && k->inGesture()) return true;
    return false;
  }

  // Deux commandes FM contextuelles : profondeur de la route interne principale vers une porteuse (« FM INDEX ») et
  // auto-boucle de cette porteuse (« FM FEEDBACK »). Paramètres existants uniquement (arbitrage UI 1C) ; libellés
  // définitifs à arbitrer (ARCH-UI-03 §8).
  void refreshState() override {
    const auto routes = ctx_.proc.currentRoutes();
    const auto pv = ctx_.proc.parameters().values();
    int best = -1;
    std::uint32_t bestId = 0;
    bool carrierFound = false;
    static constexpr ParamId kLevel[4] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
    for (const auto& r : routes) {
      if (r.src < kNodeOP1 || r.src > kNodeOP4 || r.dst < kNodeOP1 || r.dst > kNodeOP4 || r.src == r.dst) continue;
      const bool carrier = pv[kLevel[r.dst - 1]] > 0.0f;
      if (best < 0 || (carrier && !carrierFound) || (carrier == carrierFound && r.id < bestId)) {
        best = routeSlot(r.src, r.dst);
        bestId = r.id;
        carrierFound = carrier;
      }
    }
    ParamId index = ParamId::Count, feedback = ParamId::Count;
    if (best >= 0) {
      index = routeSlotInfo(best).depthParam;
      const int dst = routeSlotInfo(best).dst;
      for (const auto& r : routes)
        if (r.src == dst && r.dst == dst) feedback = routeSlotInfo(routeSlot(dst, dst)).depthParam;
    }
    if (index != idxTarget_ || feedback != fbTarget_) {
      idxTarget_ = index;
      fbTarget_ = feedback;
      fmIndexS_.reset();
      fmFbS_.reset();
      fmIndex_.reset();
      fmFb_.reset();
      if (index != ParamId::Count) {
        fmIndex_ = std::make_unique<ContinuousControl>(ctx_, index, Form::Rotary, Density::XL);
        fmIndexS_ = std::make_unique<ContinuousControl>(ctx_, index, Form::Rotary, Density::S);
        for (auto* k : {fmIndex_.get(), fmIndexS_.get()}) {
          k->setCaption(nomenclatureText("perf.fm.index", nomen::kOut, "FM INDEX"));
          fmPlate_.addChildComponent(*k);
        }
      }
      if (feedback != ParamId::Count) {
        fmFb_ = std::make_unique<ContinuousControl>(ctx_, feedback, Form::Rotary, Density::XL);
        fmFbS_ = std::make_unique<ContinuousControl>(ctx_, feedback, Form::Rotary, Density::S);
        for (auto* k : {fmFb_.get(), fmFbS_.get()}) {
          k->setCaption(nomenclatureText("perf.fm.feedback", nomen::kOut, "FM FEEDBACK"));
          fmPlate_.addChildComponent(*k);
        }
      }
      juce::String t = "INDEX    -> ";
      t << (index != ParamId::Count ? juce::String(paramSpec(index).stableId) : juce::String::fromUTF8("no internal FM route (Engineering › FM Network)"));
      t << "\nFEEDBACK -> " << (feedback != ParamId::Count ? juce::String(paramSpec(feedback).stableId) : juce::String::fromUTF8("no self-loop on the carrier"));
      fmInfo_.setText(t, juce::dontSendNotification);
      applyLayout();
    }
    if (const bool susp = ctx_.proc.autonomySuspended(); susp != authorize_.isVisible()) {  // état courant dès la construction / restauration
      authorize_.setVisible(susp);
      applyLayout();
    }
    const auto names = ctx_.proc.macroNames();
    for (int k = 0; k < 4; ++k)
      if (!names_[k].isBeingEdited()) names_[k].setText(names[static_cast<size_t>(k)], juce::dontSendNotification);
  }

  void tick() override {
    if (pendingLayout_ && !gestureActive()) resized();  // WS-P05 : disposition appliquée à la fin du geste
    core_.tick();
    monitor_.refresh();
    if (wtPos_.isVisible()) wtPos_.refresh();
    if (fmNet_.isVisible()) fmNet_.refresh();
    if (++n_ % 15 == 0) refreshState();
    const auto pv = ctx_.proc.parameters().values();
    auto& t = ctx_.proc.telemetry();
    static const struct {
      ParamId id;
      const char* name;
    } arms[9] = {{ParamId::FltWtArm, "FLT WT"}, {ParamId::FltFmArm, "FLT FM"}, {ParamId::FltGlArm, "FLT GL"},
                 {ParamId::DstWt1Arm, "DST WT1"}, {ParamId::DstWt2Arm, "DST WT2"}, {ParamId::DstFm1Arm, "DST FM1"},
                 {ParamId::DstFm2Arm, "DST FM2"}, {ParamId::DstGl1Arm, "DST GL1"}, {ParamId::DstGl2Arm, "DST GL2"}};
    juce::String armed;
    int na = 0;
    for (const auto& a : arms)
      if (pv.flag(a.id)) armed << (na++ ? ", " : "") << a.name;
    const bool auth = t.autonomyAuthorized.load();
    // libellés et états P1 du référentiel (perf.auth.*, state.* ; B2-04) ; Drone, Source, Transport et les états du
    // transport suivent les étapes P2 / P3 et M-1
    const juce::String droneState = ctx_.proc.drone() ? (auth ? nomenclatureText("state.active", nomen::kState, "ACTIF")
                                                             : nomenclatureText("state.configured", nomen::kState, juce::String::fromUTF8("CONFIGURÉ · SUSPENDU")))
                                                      : nomenclatureText("state.off", nomen::kState, "OFF");
    const juce::String execState = auth ? nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autorisée"))
                                        : (t.autonomyLatched.load() ? nomenclatureText("state.revoked", nomen::kState, juce::String::fromUTF8("révoquée (Panic)"))
                                                                    : nomenclatureText("state.suspended", nomen::kState, "suspendue"));
    const juce::String renderState = t.offline.load() ? "  " + nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps réel (transport)")) : juce::String();
    const juce::String armedKey = nomenclatureText("perf.auth.armed", nomen::kOut, "Armements"), execKey = nomenclatureText("perf.auth.exec", nomen::kOut, juce::String::fromUTF8("Exécution"));
    juce::String s;
    s << "Drone        " << droneState << "\n";
    s << armedKey.paddedRight(' ', 13) << na << (na ? "  (" + armed + ")" : juce::String()) << "\n";
    s << execKey.paddedRight(' ', 13) << execState << "  (source " << engineText(authSourceName(static_cast<AuthSource>(t.autonomySource.load()))) << ")\n";
    static const char* tn[] = {"never observed", "STOPPED", "PLAYING"};
    const juce::String transportKey = nomenclatureText("perf.auth.transport", nomen::kOut, "Transport");
    s << transportKey.paddedRight(' ', 13) << juce::String::fromUTF8(tn[juce::jlimit(0, 2, t.transportState.load())]) << renderState;
    autoInfo_.setText(s, juce::dontSendNotification);  // texte conservé pour l'accessibilité (afficheur masqué)
    if (const bool susp = ctx_.proc.autonomySuspended(); susp != authorize_.isVisible()) {
      authorize_.setVisible(susp);
      applyLayout();  // la place du bouton n'est réservée que lorsqu'il est affiché
    }
    {  // Cybernetic HUD Autonomy (STATE) : mêmes données publiées que le texte 0.4.1, lignes séparées (TEL-05)
      sbd::r2::DisplayData a;
      a.title = juce::String::fromUTF8("AUTONOMOUS STATES");
      a.source = juce::String::fromUTF8("engine telemetry and registry (published states)");
      const bool drone = ctx_.proc.drone();
      a.rows.push_back({"Drone", droneState, 0, drone ? (auth ? 2 : 1) : 0, tok::warn});
      a.rows.push_back({armedKey, juce::String(na), 0, na > 0 ? (auth ? 2 : 1) : 0, tok::warn});
      if (na > 0) a.rows.push_back({"Modules", armed, 1, -1, {}});
      auto_.setTooltip((juce::String::fromUTF8("States published by the engine: Drone, armings, execution authorization, transport.") + " Output: SIGNAL or SILENCE from the measured peak only.") +
                       (na > 0 ? juce::String::fromUTF8("\nArmed modules: ") + armed : juce::String()));
      a.rows.push_back({execKey, execState, 0, auth ? 2 : 0, auth ? tok::warn : tok::textDim});
      a.rows.push_back({"Source", engineText(authSourceName(static_cast<AuthSource>(t.autonomySource.load()))), 1, -1, {}});
      a.rows.push_back({transportKey, juce::String::fromUTF8(tn[juce::jlimit(0, 2, t.transportState.load())]) + renderState, 1, -1, {}});
      // TEL-05 (B2-06) : la sortie est une troisième ligne, déduite de la seule crête mesurée (jamais du transport ni de
      // l'autorisation) ; sans bloc traité : indisponible (libellés validés, DB2-15 = A)
      a.rows.push_back({"Output", outputState(), 0, -1, {}});
      if (statesPanel_.isVisible()) statesPanel_.setData(a);
      auto_.setData(std::move(a));
      if (const int hidden = auto_.hiddenRows(); hidden > 0)
        auto_.setTooltip(auto_.getTooltip() + "\n" + juce::String(hidden) + " more line(s): click to show all states.");
      else if (auto_.compactRows()) auto_.setTooltip(auto_.getTooltip() + "\nSource: engine telemetry and registry (published states). Click to show the full panel.");
      else if (statesPanel_.isVisible()) showStatesPanel(false);  // tout est de nouveau visible dans la plaque
    }
    if (!ctx_.watch.live()) {  // B2-06 (INT-10) : aucune mesure courante, état d'indisponibilité explicite
      sbd::r2::DisplayData p;
      p.title = "PEAK";
      p.measure = true;
      p.value = kTelNoData;
      p.unavailable = kTelNoData;
      p.source = "final output";
      peak_.setData(std::move(p));
      juce::String o;
      o << "ELP " << static_cast<int>(t.elpHits.load()) << "  guard " << static_cast<int>(t.outputClampHits.load()) << "  lim. " << static_cast<int>(t.limiterHits.load());
      outInfo_.setText(o, juce::dontSendNotification);
      outInfo_.setColour(juce::Label::textColourId, t.elpHits.load() > 0 ? tok::alert : tok::textDim);
    } else {  // Cybernetic HUD Meter (MEAS) : crête échantillon de la sortie finale ; maintien côté interface (CD-05)
      const float l = t.peakL.load(), r = t.peakR.load();
      auto toDb = [](float v) { return v > 1e-6f ? 20.0f * std::log10(v) : -120.0f; };
      const float dl = toDb(l), dr = toDb(r);
      // R2-I (INC-10) : crête tenue commune à toutes les lectures (ctx_.peakHold, mise à jour par l'éditeur avant ce
      // rafraîchissement) ; les barres L et R gardent la crête du dernier bloc
      const auto& hold = ctx_.peakHold;
      sbd::r2::DisplayData p;
      p.title = "PEAK";
      p.measure = true;
      const float held = hold.value();  // crête maintenue (CD-05), rouge au-delà de 0 dBFS
      p.value = displayDbfs(held);  // nomenclature §6 : dBFS (mesure)
      p.unit = "dBFS";
      p.alert = held > 0.0f;
      p.held = true;
      p.source = "final output";  // détail dans l'infobulle
      p.peakL = dl;
      p.peakR = dr;
      p.holdL = hold.held[0];
      p.holdR = hold.held[1];
      peak_.setData(std::move(p));
      juce::String o;  // compteurs de sûreté (mêmes données que 0.4.1)
      o << "ELP " << static_cast<int>(t.elpHits.load()) << "  guard " << static_cast<int>(t.outputClampHits.load()) << "  lim. " << static_cast<int>(t.limiterHits.load());
      outInfo_.setText(o, juce::dontSendNotification);
      outInfo_.setColour(juce::Label::textColourId, t.elpHits.load() > 0 ? tok::alert : tok::textDim);
    }
  }

  // R2-C (C-03) : composition en miroir PT-06, géométrie de ui/PerformanceLayout.h (seuils OD-04).
  void resized() override {
    const auto d = perfDisposition(getWidth(), getHeight(), kPerfThresholdsMirror);
    // WS-P05, CORE-07 : pendant un geste, la disposition ne change pas ; elle est appliquée à la fin du geste (tick)
    const bool known = !layout_.view.isEmpty();
    if (known && d != layout_.disposition && gestureActive()) {
      pendingLayout_ = true;
      layout_ = perfLayoutFor(layout_.disposition, getWidth(), getHeight());
    } else {
      pendingLayout_ = false;
      if (known && d != layout_.disposition) showStatesPanel(false);
      layout_ = perfLayoutFor(d, getWidth(), getHeight());
    }
    applyLayout();
  }
  void applyLayout() {
    const auto& L = layout_;
    if (L.view.isEmpty()) return;
    const bool compact = !L.hudColumn;
    const auto in = [](const Plate& plate, juce::Rectangle<int> r) { return r - plate.getPosition(); };
    // WS-P06 : la variante de gabarit affichée reprend le focus clavier de celle qu'elle remplace (même paramètre)
    const auto swap = [](juce::Component* show, juce::Component* hide, juce::Rectangle<int> bounds) {
      const bool focus = hide != nullptr && hide->isVisible() && hide->hasKeyboardFocus(true);
      if (hide != nullptr) hide->setVisible(false);
      if (show == nullptr) return;
      show->setBounds(bounds);
      show->setVisible(true);
      if (focus) show->grabKeyboardFocus();
    };
    wtPlate_.setBounds(L.wt);
    fmPlate_.setBounds(L.fm);
    corePlate_.setBounds(L.core);
    monitorPlate_.setBounds(L.monitor);
    autoPlate_.setBounds(L.states);
    macroPlate_.setBounds(L.macros);
    balPlate_.setBounds(L.balance);
    outPlate_.setBounds(L.output);
    // titres : complets s'ils tiennent, sinon leur partie avant « // » (plaques étroites en COMPACT)
    wtPlate_.setTitleFitted(wtTitle_);
    fmPlate_.setTitleFitted(fmTitle_);
    balPlate_.setTitleFitted(balTitle_);
    // WT : X, Y, WT Z au gabarit de la disposition ; afficheur de position au-dessus
    ContinuousControl* big[3] = {&wx_, &wy_, &wz_};
    ContinuousControl* small[3] = {&wxS_, &wyS_, &wzS_};
    for (int k = 0; k < 3; ++k) swap(L.xl ? big[k] : small[k], L.xl ? small[k] : big[k], in(wtPlate_, L.wtKnobs[static_cast<size_t>(k)]));
    wtPos_.setVisible(!L.wtDisplay.isEmpty());
    if (!L.wtDisplay.isEmpty()) wtPos_.setBounds(in(wtPlate_, L.wtDisplay));
    // FM : graphe compilé, FM INDEX et FM FDBK, texte contextuel
    fmNet_.setVisible(!L.fmDisplay.isEmpty());
    if (!L.fmDisplay.isEmpty()) fmNet_.setBounds(in(fmPlate_, L.fmDisplay));
    swap(L.xl ? fmIndex_.get() : fmIndexS_.get(), L.xl ? fmIndexS_.get() : fmIndex_.get(), in(fmPlate_, L.fmKnobs[0]));
    swap(L.xl ? fmFb_.get() : fmFbS_.get(), L.xl ? fmFbS_.get() : fmFb_.get(), in(fmPlate_, L.fmKnobs[1]));
    {
      auto c = fmPlate_.content();
      c.setTop(in(fmPlate_, L.fmKnobs[0]).getBottom() + 4);
      fmInfo_.setBounds(c);
      fmInfo_.setVisible(c.getHeight() >= 24);
    }
    // Core : le composant occupe la plaque sous son titre ; géométrie interne en coordonnées locales
    core_.setBounds(corePlate_.content().expanded(perfgeo::kP - 2, 0));  // la ligne numérique COMPACT prend la largeur de la plaque
    {
      const auto o = L.core.getPosition() + core_.getPosition();
      core_.setGeometry(L.pad - o, L.zChannel - o, L.xLabel - o, L.yLabel - o, L.crossStrip - o, compact);
    }
    monitor_.setBounds(monitorPlate_.content());
    {
      auto c = autoPlate_.content();
      if (authorize_.isVisible()) {
        if (c.getHeight() >= 150) authorize_.setBounds(c.removeFromBottom(30).removeFromLeft(130));
        else authorize_.setBounds(c.removeFromBottom(22).removeFromLeft(110));
      }
      autoInfo_.setBounds(c);
      auto_.setBounds(c);
      autoInfo_.setVisible(false);  // remplacé à l'écran par l'afficheur Autonomy (même texte pour l'accessibilité)
    }
    // bandeau : macros, balance, sortie
    for (int k = 0; k < 4; ++k) {
      names_[k].setBounds(in(macroPlate_, L.macroNames[static_cast<size_t>(k)]));
      macro_[k]->setBounds(in(macroPlate_, L.macroKnobs[static_cast<size_t>(k)]));
    }
    swap(compact ? &balS_ : &bal_, compact ? &bal_ : &balS_, in(balPlate_, L.balanceControl));
    {
      auto c = balPlate_.content();
      c.setTop(in(balPlate_, L.balanceControl).getBottom() + 6);
      balInfo_.setBounds(c);
      balInfo_.setVisible(!compact && c.getHeight() >= 12);
    }
    swap(compact ? &outS_ : &out_, compact ? &out_ : &outS_, in(outPlate_, L.outGain));
    {
      // gabarit par surface utile : variante Meter R1 (barres L / R, échelle) si la hauteur le permet ; sinon variante
      // Numeric R1 en lecture compacte (même nature MEAS, crête maintenue)
      auto c = in(outPlate_, L.peak);
      const bool full = c.getHeight() >= 194;  // l'échelle Meter se chevauche sous 194 px
      peak_.setVariant(full ? sbd::r2::HudVariant::Meter : sbd::r2::HudVariant::Numeric);
      peak_.setBounds(full ? c.withTrimmedBottom(14).reduced(2, 0) : c.removeFromTop(std::min(90, c.getHeight())).reduced(2, 0));
      outInfo_.setBounds((full ? c.removeFromBottom(14) : c.removeFromTop(16)).reduced(6, 0));
    }
  }

 private:
  Plate wtPlate_, fmPlate_, corePlate_, monitorPlate_, autoPlate_, macroPlate_, balPlate_, outPlate_;
  ContinuousControl wx_, wy_, wz_;
  std::unique_ptr<ContinuousControl> fmIndex_, fmFb_, macro_[4];
  std::unique_ptr<ContinuousControl> fmIndexS_, fmFbS_;  // variantes NEXUS S (STANDARD, COMPACT) : créées avec les XL, jamais détruites par la disposition
  SymbioticCore core_;
  MonitorPanel monitor_;
  ContinuousControl bal_, out_;
  // R2-C (C-03) : variantes de gabarit selon la disposition (NEXUS S pour WT en STANDARD / COMPACT ; BALANCE et OUT GAIN en
  // NEXUS S en COMPACT) et afficheurs ajoutés par PT-06 (position WT X / Y, graphe FM compilé), sur données publiées
  ContinuousControl wxS_, wyS_, wzS_, balS_, outS_;
  XYView wtPos_;
  NetworkView fmNet_;
  PerfLayout layout_;
  bool pendingLayout_ = false;
  juce::String wtTitle_, fmTitle_, balTitle_;
  juce::Label names_[4], fmInfo_, autoInfo_, outInfo_, balInfo_;
  HudDisplay peak_{sbd::r2::HudVariant::Meter, sbd::r2::Domain::Neutral}, auto_{sbd::r2::HudVariant::Autonomy, sbd::r2::Domain::Neutral};
  HudDisplay statesPanel_{sbd::r2::HudVariant::Autonomy, sbd::r2::Domain::Neutral};  // panneau complet des états (WS-P04)
  // TEL-05 : état de la sortie déduit de la seule crête mesurée du dernier bloc (−120 dBFS : seuil d'affichage « −inf »)
  juce::String outputState() const {
    if (!ctx_.watch.live()) return kTelNoData;  // motif : infobulle de la barre et texte de l'oscilloscope (aucune troncature)
    auto& t = ctx_.proc.telemetry();
    return std::max(t.peakL.load(), t.peakR.load()) > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE");
  }
  ActionCell authorize_;
  ParamId idxTarget_ = ParamId::Count, fbTarget_ = ParamId::Count;
  int n_ = 0;
};

}  // namespace

std::unique_ptr<SpaceView> makePerformanceView(UiContext& c) { return std::make_unique<PerformanceView>(c); }

}  // namespace sbd::ui
