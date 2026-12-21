// SUBDESTRUCKT — UI — espace SOUND DESIGN (ARCH-UI-04). WT et FM de poids comparable, CROSS au centre ; traitements
// contextuels à l'algorithme (valeurs inactives conservées) ; ordre effectif des transformations Z représenté tel que
// le moteur l'applique (restriction inter-domaines non arbitrée : signalée, jamais présentée comme résolue).
#include "SoundLayout.h"
#include <algorithm>
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "Views.h"
#include "ui/FlowPanel.h"
#include "ui/ZOrderDisplay.h"
#include "ui/day/DayStyle.h"
#include "ui/r2/Labels.h"

namespace sbd::ui {

using Groups = std::vector<std::pair<juce::String, std::vector<ParamId>>>;

// ================================================================ paramètres contextuels (exposés aux tests)
std::vector<ParamId> filterParamsFor(ParamId typeParam, int type) {
  using F = FltOff;
  auto o = [](F f) { return static_cast<int>(f); };
  std::vector<int> v{o(F::Type)};
  switch (type) {
    case 5: v.insert(v.end(), {idx(vowelFor(typeParam)) - idx(typeParam), idx(shiftFor(typeParam)) - idx(typeParam),
                               o(F::Res), o(F::Key)}); break;
    case 1: v.insert(v.end(), {o(F::F1Mode), o(F::Cutoff), o(F::Res), o(F::Key)}); break;
    case 2: v.insert(v.end(), {o(F::Cutoff), o(F::CombFb), o(F::CombDamp), o(F::Key), o(F::Detune)}); break;
    case 3: v.insert(v.end(), {o(F::F3Mode), o(F::Cutoff), o(F::Res), o(F::Key), o(F::Drive), o(F::Bias), o(F::Char)}); break;
    case 4: v.insert(v.end(), {o(F::Cutoff), o(F::Key), o(F::Modal), o(F::Modes), o(F::Decay), o(F::Damp), o(F::Bright), o(F::Inharm), o(F::Freeze)}); break;
    default: return filterOffsets(typeParam, v);
  }
  v.insert(v.end(), {o(F::Pos), o(F::Stereo), o(F::Spread), o(F::Exc), o(F::ExcLevel), o(F::Mix), o(F::Out), o(F::Arm)});
  return filterOffsets(typeParam, v);
}

std::vector<ParamId> destructionParamsFor(ParamId typeParam, int type) {
  std::vector<int> v{0};
  static const int first[9] = {0, 4, 10, 15, 23, 29, 35, 42, 49};
  static const int count[9] = {0, 6, 5, 8, 6, 6, 7, 7, 7};
  if (type > 0 && type <= 8) {
    for (int k = 0; k < count[type]; ++k) v.push_back(first[type] + k);
    v.push_back(static_cast<int>(DstOff::Mix));
    v.push_back(static_cast<int>(DstOff::Out));
    if (type == 5 || type == 6 || type == 8) v.push_back(static_cast<int>(DstOff::Arm));  // états autonomes possibles
  }
  auto ids = filterOffsets(typeParam, v);
  if (type == static_cast<int>(DstType::D2)) {  // mode de Feedback D2 (append-only, hors bloc contigu)
    const int slot = (idx(typeParam) - idx(ParamId::DstWt1Type)) / static_cast<int>(DstOff::Count);
    ids.push_back(static_cast<ParamId>(idx(ParamId::DstWt1D2FbMode) + slot));
  }
  return ids;
}

// ================================================================ Z : ordre effectif (moteur), jamais idéalisé
// (classe déclarée dans ui/ZOrderDisplay.h, partagée avec le nouveau SOUND DESIGN, R2-M ; textes gardés ici : nomenclature M-1)
int zDomain(int type) { return type == 0 ? -1 : type == 1 ? 3 : (type == 2 || type == 3) ? 1 : 0; }  // 0 spectral, 1 phase, 3 forme

ZOrderDisplay::ZOrderDisplay(UiContext& c)
    : OpticalDisplay(nomenclatureText("sound.wtz.order", nomen::kOut, "ORDRE EFFECTIF DES TRANSFORMATIONS Z"), juce::String::fromUTF8("computed from parameters: engine composition order (Z-CONTRACT §3)")), ctx_(c) {  // B2-06 : T-28 (B), EC-33
  setHud(sbd::r2::Domain::Wt, {sbd::r2::HudNature::State});  // ordre réel du moteur (T-28) ; restriction OD-16 signalée non arbitrée
}

void ZOrderDisplay::refresh() {
  const auto pv = ctx_.proc.parameters().values();
  const int a = pv.choice(ParamId::WtZAType), b = pv.choice(ParamId::WtZBType), ord = pv.choice(ParamId::WtZOrder);
  const juce::String na = juce::String(choiceLabel(ParamId::WtZAType, a)), nb = juce::String(choiceLabel(ParamId::WtZBType, b));
  // composition du moteur : spectral (table) -> phase (Warp, Mutation) -> lecture -> forme d'onde (Fold) ;
  // A>B / B>A ne s'applique qu'entre transformations d'un même domaine (Z-CONTRACT §3, §3 ter)
  juce::StringArray stages[4];
  const int da = zDomain(a), db = zDomain(b);
  auto put = [&](int d, const juce::String& s) {
    if (d >= 0) stages[d].add(s);
  };
  if (da == db && da >= 0) {
    if (ord == 0) put(da, "A " + na), put(db, "B " + nb);
    else put(db, "B " + nb), put(da, "A " + na);
  } else {
    put(da, "A " + na);
    put(db, "B " + nb);
  }
  juce::String t = juce::String::fromUTF8("spectral [") + stages[0].joinIntoString(" > ") + juce::String::fromUTF8("]  ›  phase [") +
                   stages[1].joinIntoString(" > ") + juce::String::fromUTF8("]  ›  read  ›  shape [") + stages[3].joinIntoString(" > ") + "]";
  juce::String note;
  if (da >= 0 && db >= 0 && da != db)
    note = juce::String::fromUTF8("A and B in different domains: the A>B / B>A order has NO EFFECT (fixed engine order). "
                                  "Restriction NOT arbitrated (Z-CONTRACT §3 ter).");
  else if (da >= 0 && db >= 0)
    note = juce::String::fromUTF8("Same domain: the order ") + (ord == 0 ? "A>B" : "B>A") + juce::String::fromUTF8(" is applied.");
  else
    note = juce::String::fromUTF8("Only one active slot: the A/B order does not apply.");
  note << juce::String::fromUTF8("  Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated).");
  for (int k = 0; k < 4; ++k) stageText_[k] = stages[k].joinIntoString(" > ");
  slotText_ = "ZA " + na + juce::String::fromUTF8("  ·  ZB ") + nb;
  orderText_ = da >= 0 && db >= 0 && da != db
      ? juce::String::fromUTF8("Domaines différents : ordre moteur fixe ; A/B sans effet.")
      : da >= 0 && db >= 0 ? "Ordre " + juce::String(ord == 0 ? "A > B" : "B > A") + " dans le meme domaine."
                           : juce::String::fromUTF8("Ordre A/B : uniquement entre deux transformations du même domaine.");
  if (t != text_ || note != note_) {
    text_ = t;
    note_ = note;
    setDescription(text_ + "  " + note_);  // B2-06 (CD-08) : ordre et restriction lisibles par l'accessibilité et les tests
    repaint();
  }
}

void ZOrderDisplay::paint(juce::Graphics& g) {
  OpticalDisplay::paint(g);
  auto r = content().toFloat();
  if (day::workflow(*this)) {
    const auto glassText = juce::Colour(0xffedf2f4);
    r = r.reduced(10.0f, 6.0f);
    g.setColour(glassText);
    g.setFont(uiFont(18.0f, true));
    g.drawText("EFFECTIVE Z ORDER", r.removeFromTop(26.0f), juce::Justification::centredLeft);
    r.removeFromTop(8.0f);
    const float gap = 14.0f, w = (r.getWidth() - gap * 3.0f) / 4.0f;
    auto chain = r.removeFromTop(std::clamp(r.getHeight() * 0.42f, 42.0f, 64.0f));
    const char* names[] = {"SPECTRAL", "PHASE", "READ", "SHAPE"};
    for (int k = 0; k < 4; ++k) {
      auto box = chain.withX(chain.getX() + float(k) * (w + gap)).withWidth(w);
      juce::Path arrow;
      arrow.startNewSubPath(box.getX(), box.getY());
      arrow.lineTo(box.getRight() - 9.0f, box.getY());
      arrow.lineTo(box.getRight(), box.getCentreY());
      arrow.lineTo(box.getRight() - 9.0f, box.getBottom());
      arrow.lineTo(box.getX(), box.getBottom());
      arrow.closeSubPath();
      g.setColour(glassText.withAlpha(0.06f));
      g.fillPath(arrow);
      g.setColour(glassText.withAlpha(0.85f));
      g.strokePath(arrow, juce::PathStrokeType(1.0f));
      g.setFont(uiFont(13.0f, true));
      g.drawFittedText(names[k], box.reduced(4.0f).withHeight(stageText_[k].isEmpty() ? box.getHeight() - 8.0f : 24.0f).toNearestInt(), juce::Justification::centred, 1);
      if (stageText_[k].isNotEmpty()) {
        g.setFont(uiFont(10.5f));
        g.drawFittedText(stageText_[k], box.reduced(5.0f).withTrimmedTop(24.0f).toNearestInt(), juce::Justification::centred, 2);
      }
      if (k < 3) {
        g.setFont(uiFont(19.0f));
        g.drawText(juce::String::fromUTF8("→"), box.withX(box.getRight()).withWidth(gap), juce::Justification::centred);
      }
    }
    r.removeFromTop(7.0f);
    g.setFont(uiFont(14.0f, true));
    g.drawFittedText(slotText_, r.removeFromTop(24.0f).toNearestInt(), juce::Justification::centred, 1);
    g.setFont(uiFont(12.0f));
    g.setColour(note_.contains("NO EFFECT") ? tok::warn : glassText);
    g.drawFittedText(orderText_, r.toNearestInt(), juce::Justification::centred, 3);
    return;
  }
  g.setFont(numFont(10.5f));
  g.setColour(tok::wt);
  g.drawFittedText(text_, r.removeFromTop(16.0f).toNearestInt(), juce::Justification::centredLeft, 1, 0.85f);
  g.setFont(uiFont(10.0f));
  g.setColour(note_.contains("NO EFFECT") ? tok::warn : tok::textDim);
  // R2-M : autant de lignes que la hauteur en offre (trois au moins, comme le bandeau de 78 px de l'ancienne vue)
  g.drawFittedText(note_, r.toNearestInt(), juce::Justification::topLeft, std::max(3, static_cast<int>(r.getHeight() / 12.0f)), 1.0f);
}

namespace {

// ================================================================ colonne contextuelle générique
class ContextColumn : public Plate {
 public:
  using GroupsFn = std::function<Groups(int tab, const ParamValues&)>;
  using DecorateFn = std::function<void(juce::Component&, const ParamValues&)>;
  // un panneau par volet local, conservé (visibilité seule) : changer de volet ne détruit aucune commande ; seul un
  // changement d'état (algorithme, mode) reconstruit le panneau du volet concerné
  ContextColumn(UiContext& c, juce::String title, juce::Colour accent, juce::StringArray tabs, GroupsFn fn, Density d = Density::S)
      : Plate(std::move(title), accent), ctx_(c), tabs_(accent), fn_(std::move(fn)) {
    tabs_.setTabs(tabs);
    tabs_.onChange = [this](int) { refresh(true); };
    for (int k = 0; k < std::max(1, tabs.size()); ++k) {
      panels_.push_back(std::make_unique<ScrollPanel>(c, d));
      panels_.back()->panel.setAccent(accent);
      addChildComponent(*panels_.back());
    }
    last_.resize(panels_.size());
    if (tabs.size() > 1) addAndMakeVisible(tabs_);
  }
  void setDecorate(DecorateFn f) { decorate_ = std::move(f); }
  void setHeader(juce::Component* h, int height) {
    header_ = h;
    headerH_ = height;
    if (h) addAndMakeVisible(*h);
  }
  void setBanner(juce::Component* b, int height) {
    banner_ = b;
    bannerH_ = height;
    if (b) addChildComponent(*b);
  }
  void setBannerVisible(bool v) {
    if (banner_ && banner_->isVisible() != v) {
      banner_->setVisible(v);
      resized();
    }
  }
  int numTabs() const { return tabs_.count(); }
  juce::String tabName(int k) const { return tabs_.name(k); }
  void setTab(int k) {
    tabs_.setCurrent(k);
    refresh(true);
  }
  int tab() const { return tabs_.current(); }
  void refresh(bool relayout = false) {
    const auto pv = ctx_.proc.parameters().values();
    const int t = juce::jlimit(0, static_cast<int>(panels_.size()) - 1, tabs_.current());
    const auto g = fn_(t, pv);
    auto& panel = panels_[static_cast<size_t>(t)]->panel;
    if (g != last_[static_cast<size_t>(t)] && panel.setGroups(g)) {  // différée tant qu'une commande du panneau est en geste (WS-S02)
      last_[static_cast<size_t>(t)] = g;
      relayout = true;
    }
    for (size_t k = 0; k < panels_.size(); ++k) {
      const bool v = static_cast<int>(k) == t;
      if (panels_[k]->isVisible() != v) {
        panels_[k]->setVisible(v);
        relayout = true;
      }
    }
    if (decorate_)
      for (auto& c : panel.controls()) decorate_(*c, pv);
    if (relayout) {
      resized();
      if (onContentChanged) onContentChanged();  // D-04 : la largeur utile de la colonne a pu changer
    }
  }
  std::function<void()> onContentChanged;
  void resized() override {
    auto r = content();
    if (header_) header_->setBounds(r.removeFromTop(headerH_));
    if (tabs_.count() > 1) {
      tabs_.setBounds(r.removeFromTop(tok::tabH));
      r.removeFromTop(4);
    }
    if (banner_ && banner_->isVisible()) {
      // largeur paire : au zoom de 75 % sur écran Retina (1,5 pixel physique par pixel logique), la monture de l'éditeur
      // tombe sur un nombre entier de pixels et son image gardée peut servir (D-07, EC-42)
      const auto b = r.removeFromTop(bannerH_);
      banner_->setBounds(b.withWidth(b.getWidth() & ~1));
      r.removeFromTop(4);
    }
    for (auto& p : panels_) {
      p->setBounds(r);
      p->resized();
    }
  }
  TabStrip& tabStrip() { return tabs_; }
  // D-03 : hauteur de plaque nécessaire à une largeur donnée (même calcul que resized, sans rien déplacer)
  int neededHeight(int plateW) const {
    int h = 2 * tok::pad + tok::sectionHead;
    if (header_) h += headerH_;
    if (tabs_.count() > 1) h += tok::tabH + 4;
    if (banner_ && banner_->isVisible()) h += bannerH_ + 4;
    const int t = juce::jlimit(0, static_cast<int>(panels_.size()) - 1, tabs_.current());
    return h + panels_[static_cast<size_t>(t)]->panel.preferredHeight(std::max(60, plateW - 2 * tok::pad - 10));
  }
  // plancher de largeur de la colonne : ses onglets locaux au rendu R1 (D-07, SD-R1)
  int tabsWidth() const { return tabs_.count() > 1 ? std::max(tabs_.preferredWidth(), tabs_.r1Width()) + 2 * tok::pad : 0; }

 private:
  UiContext& ctx_;
  TabStrip tabs_;
  std::vector<std::unique_ptr<ScrollPanel>> panels_;
  GroupsFn fn_;
  DecorateFn decorate_;
  std::vector<Groups> last_;
  juce::Component *header_ = nullptr, *banner_ = nullptr;
  int headerH_ = 0, bannerH_ = 0;
};

// ================================================================ chaînes de traitement
class SlotPlate : public Plate {
 public:
  SlotPlate(UiContext& c, juce::String title) : Plate(std::move(title), tok::textDim), panel(c, Density::S) { addAndMakeVisible(panel); }
  int preferredHeight(int w) const { return tok::sectionHead + 2 * tok::pad + panel.preferredHeight(w - 2 * tok::pad); }
  void resized() override { panel.setBounds(content()); }
  ParamPanel panel;
};

// titres validés des chaînes de traitement (sound.chain.*, B2-04) : CHAÎNE WT / FM / GLOBALE, FILTRE, DESTRUCTION k
juce::String chainTitle(int location) {
  return location == 0 ? nomenclatureText("sound.chain.wt", nomen::kTitle, juce::String::fromUTF8("CHAÎNE WT"))
                       : location == 1 ? nomenclatureText("sound.chain.fm", nomen::kTitle, juce::String::fromUTF8("CHAÎNE FM"))
                                       : nomenclatureText("sound.chain.gl", nomen::kTitle, juce::String::fromUTF8("CHAÎNE GLOBALE"));
}
juce::String filterTitle() { return nomenclatureText("sound.chain.filter", nomen::kTitle, "FILTRE"); }
// « DESTRUCT 1 / 2 » désigne les deux emplacements : DESTRUCT 1, DESTRUCT 2
juce::String dstTitle(int k) {
  const auto both = nomenclatureText("sound.chain.dst", nomen::kTitle, "DESTRUCTION 1 / DESTRUCTION 2");
  return both.upToFirstOccurrenceOf("1", false, false).trimEnd() + " " + juce::String(k);
}

class ChainColumn : public Plate {
 public:
  ChainColumn(UiContext& c, int location)
      : Plate(chainTitle(location), location == 0 ? tok::wt : location == 1 ? tok::fm : tok::text),
        ctx_(c), loc_(location), filter_(c, filterTitle()), d1_(c, dstTitle(1)), d2_(c, dstTitle(2)),
        out_(c, nomenclatureText("sound.chain.output", nomen::kTitle, juce::String::fromUTF8("SORTIE // sûreté"))) {
    setTitle2(chainTitle(loc_),
              loc_ == 2 ? juce::String::fromUTF8("after Cross Audio") : juce::String::fromUTF8("before Cross Audio"));
    static constexpr ParamId kF[3] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
    static constexpr ParamId kD[3][2] = {{ParamId::DstWt1Type, ParamId::DstWt2Type}, {ParamId::DstFm1Type, ParamId::DstFm2Type}, {ParamId::DstGl1Type, ParamId::DstGl2Type}};
    fBase_ = kF[location];
    dBase_[0] = kD[location][0];
    dBase_[1] = kD[location][1];
    content_.addAndMakeVisible(filter_);
    content_.addAndMakeVisible(d1_);
    content_.addAndMakeVisible(d2_);
    if (loc_ == 2) content_.addAndMakeVisible(out_);
    vp_.setViewedComponent(&content_, false);
    vp_.setScrollBarsShown(true, false);
    vp_.setScrollBarThickness(8);
    addAndMakeVisible(vp_);
    refresh();
  }
  // vrai si la disposition a changé (algorithme, ordre Pre/Post, limiteur)
  bool refresh() {
    const auto pv = ctx_.proc.parameters().values();
    const int tf = pv.choice(fBase_), t1 = pv.choice(dBase_[0]), t2 = pv.choice(dBase_[1]);
    const bool post = pv.flag(static_cast<ParamId>(idx(fBase_) + static_cast<int>(FltOff::Pos)));
    const bool lim = pv.flag(ParamId::OutLimiter);
    if (tf == tf_ && t1 == t1_ && t2 == t2_ && post == post_ && lim == lim_) return false;
    // WS-S02 : aucune recomposition de la chaîne (ni changement d'ordre Pre / Post) pendant un geste sur une de ses commandes
    if (filter_.panel.inGesture() || d1_.panel.inGesture() || d2_.panel.inGesture() || out_.panel.inGesture()) return false;
    tf_ = tf, t1_ = t1, t2_ = t2, post_ = post, lim_ = lim;
    filter_.panel.setParams(filterParamsFor(fBase_, tf));
    d1_.panel.setParams(destructionParamsFor(dBase_[0], t1));
    d2_.panel.setParams(destructionParamsFor(dBase_[1], t2));
    filter_.setTitle2(filterTitle(), tf == 0 ? juce::String("Off") : juce::String(post ? "Post" : "Pre") + juce::String::fromUTF8("  ·  ") + juce::String(choiceLabel(fBase_, tf)));
    d1_.setTitle2(dstTitle(1), juce::String(choiceLabel(dBase_[0], t1)));
    d2_.setTitle2(dstTitle(2), juce::String(choiceLabel(dBase_[1], t2)));
    for (auto* p : {&d1_, &d2_}) p->setAccent(tok::textDim);
    filter_.setAccent(accentOf(loc_ == 0 ? Domain3::Wt : loc_ == 1 ? Domain3::Fm : Domain3::Neutral));
    if (loc_ == 2) out_.panel.setParams(lim ? std::vector<ParamId>{ParamId::OutLimiter, ParamId::OutCeiling} : std::vector<ParamId>{ParamId::OutLimiter});
    resized();
    return true;
  }
  void resized() override {
    vp_.setBounds(content());
    const int w = std::max(60, vp_.getWidth() - 10);  // D-04 : jamais plus large que la zone visible (aucun défilement horizontal)
    // l'ordre affiché suit l'ordre effectif : filtre avant (Pre) ou après (Post) les deux emplacements
    std::vector<SlotPlate*> order = post_ ? std::vector<SlotPlate*>{&d1_, &d2_, &filter_} : std::vector<SlotPlate*>{&filter_, &d1_, &d2_};
    if (loc_ == 2) order.push_back(&out_);
    int y = 0;
    for (auto* p : order) {
      const int h = p->preferredHeight(w);
      p->setBounds(0, y, w, h);
      y += h + tok::gap / 2;
    }
    content_.setSize(w, std::max(y, vp_.getHeight()));
  }
  // D-03 : hauteur de plaque nécessaire à une largeur donnée (même calcul que resized)
  int neededHeight(int plateW) const {
    const int w = std::max(60, plateW - 2 * tok::pad - 10);
    int y = 0;
    for (const auto* p : {&filter_, &d1_, &d2_}) y += p->preferredHeight(w) + tok::gap / 2;
    if (loc_ == 2) y += out_.preferredHeight(w) + tok::gap / 2;
    return 2 * tok::pad + tok::sectionHead + y;
  }

 private:
  UiContext& ctx_;
  int loc_;
  SlotPlate filter_, d1_, d2_, out_;
  juce::Component content_;
  juce::Viewport vp_;
  ParamId fBase_, dBase_[2];
  int tf_ = -1, t1_ = -1, t2_ = -1;
  bool post_ = false, lim_ = false;
};

// ================================================================ SOUND DESIGN
std::vector<ParamId> opParams(int k, const ParamValues& pv) {
  static constexpr ParamId kTune[4] = {ParamId::Op1Tune, ParamId::Op2Tune, ParamId::Op3Tune, ParamId::Op4Tune};
  static constexpr ParamId kLevel[4] = {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
  static constexpr ParamId kRatio[4] = {ParamId::Op1Ratio, ParamId::Op2Ratio, ParamId::Op3Ratio, ParamId::Op4Ratio};
  auto o = [&](int off) { return static_cast<ParamId>(idx(kTune[k]) + off); };
  return {kLevel[k], kRatio[k], o(0), o(1), o(2), o(3), o(4), o(5), o(6), o(7), o(8), o(9), o(10), o(11), o(12), o(13), o(14), o(15)};
  juce::ignoreUnused(pv);
}

Groups opGroups(int k, const ParamValues& pv) {
  const auto all = opParams(k, pv);
  auto p = [&](int i) { return all[static_cast<size_t>(i)]; };  // 0 Level, 1 Ratio, 2 Tune, 3 Fixed, 4 Offset, 5 Coarse, 6 Fine, 7 Wave, 8 WtX, 9 WtY ...
  const bool fixed = pv.choice(p(2)) == 1;
  const bool wtWave = pv.choice(p(7)) == 8;
  std::vector<ParamId> pitch{p(2)};
  pitch.push_back(fixed ? p(3) : p(1));  // Ratio (mode Ratio) ou Fixed (mode Fixed) : l'autre est conservé
  for (int i : {5, 6, 4}) pitch.push_back(p(i));
  std::vector<ParamId> wave{p(7)};
  if (wtWave) wave.push_back(p(8)), wave.push_back(p(9));
  return {{"Pitch", pitch},
          {"Shape", wave},
          {juce::String::fromUTF8("Audio level  (≠ modulation)"), {p(0), p(10), p(11), p(12)}},
          {"Modulation", {p(16), p(15), p(13), p(14), p(17)}}};
}

class SoundDesignView : public SpaceView, public SoundProbe {
 public:
  explicit SoundDesignView(UiContext& c)
      : SpaceView(c),
        tabs_(tok::cross),
        wt_(c, "WAVETABLE", tok::wt,
            {"XYZ", nomenclatureText("sound.wt.tab.read", nomen::kTitle, "LECTURE"), nomenclatureText("sound.wt.tab.phase", nomen::kTitle, "PHASE / SYNC"), "Z",
             nomenclatureText("sound.wt.tab.char", nomen::kTitle, juce::String::fromUTF8("CARACTÈRE"))},
            wtGroups),
        cross_(c, "CROSS  //  engine interaction", tok::cross,
               {nomenclatureText("sound.cross.tab.direct", nomen::kTitle, "DIRECT"), nomenclatureText("sound.cross.tab.forward", nomen::kTitle, juce::String::fromUTF8("WT › FM")),
                nomenclatureText("sound.cross.tab.reverse", nomen::kTitle, juce::String::fromUTF8("FM › WT")), nomenclatureText("sound.cross.tab.bus", nomen::kTitle, "BUS / AUDIO")},
               crossGroups),
        fm_(c, "FM / PM", tok::fm, {"OP1", "OP2", "OP3", "OP4", "MATRIX", "COMMON"}, fmGroups),
        zDisp_(c),
        wtChain_(c, 0),
        fmChain_(c, 1),
        glChain_(c, 2),
        env_(c, nomenclatureText("sound.mod.env", nomen::kTitle, "ENVELOPPES"), tok::mod, {"AMP", "ENV 1", "ENV 2", "ENV 3", "ENV 4"}, envGroups),
        lfo_(c, "LFO", tok::mod, {"LFO1", "LFO2", "LFO3", "LFO4"}, lfoGroups),
        rnd_(c, nomenclatureText("sound.mod.rnd", nomen::kTitle, juce::String::fromUTF8("ALÉATOIRE · CHAOS · SUIVEURS")), tok::mod, {""}, rndGroups),
        envEd_(c),
        lfoEd_("LFO CUSTOM SHAPE", tok::mod, true),
        crossReset_(nomenclatureText("sound.cross.reset", nomen::kOut, "Cross Reset"), tok::cross),
        excite_(nomenclatureText("sound.chain.excite", nomen::kOut, "Excitation"), tok::text),
        capture_(nomenclatureText("sound.chain.capture", nomen::kOut, "Capturer gels"), tok::warn) {
    tabs_.setTabs({tabName(0), tabName(1), tabName(2)});
    tabs_.onChange = [this](int k) { showTab(k); };
    addAndMakeVisible(tabs_);
    // D-04 : sélecteur SOLO (un moteur à la fois) ; R2-I (INC-13) : colonne active au survol (écouteurs ci-dessous)
    anim_.v = this;
    solo_.setTitle("Column selector");
    solo_.onChange = [this](int k) { setSoundFocus(k); };
    addChildComponent(solo_);
    for (int t = 0; t < 3; ++t)
      for (int k = 0; k < 3; ++k) {
        auto& cl = clicks_[static_cast<size_t>(t * 3 + k)];
        cl.v = this;
        cl.tab = t;
        cl.k = k;
        col(t, k)->addMouseListener(&cl, true);
      }
    for (auto* cc : {&wt_, &cross_, &fm_, &env_, &lfo_, &rnd_}) cc->onContentChanged = [this] { widthsDirty_ = true; };
    // MOTEURS
    for (const auto& id : FactoryBanks::ids()) bankIds_.push_back(id), bank_.addItem(FactoryBanks::displayName(id), static_cast<int>(bankIds_.size()));
    bank_.setTitle("Wavetable bank");
    bank_.setTooltip(juce::String::fromUTF8("Active bank (immutable; editing: Engineering › Bank Laboratory)"));
    bank_.onChange = [this] {
      const int k = bank_.getSelectedId() - 1;
      if (k >= 0 && k < static_cast<int>(bankIds_.size()) && bankIds_[static_cast<size_t>(k)] != ctx_.proc.currentBank()) ctx_.proc.setBank(bankIds_[static_cast<size_t>(k)]);
    };
    wt_.setHeader(&bank_, 28);
    wt_.setBanner(&zDisp_, 78);
    wt_.setDecorate([](juce::Component& comp, const ParamValues& pv) {
      if (auto* cc = dynamic_cast<ContinuousControl*>(&comp)) {
        const auto id = cc->boundId();
        if (id == ParamId::WtZAShape || id == ParamId::WtZBShape) {
          const int t = pv.choice(id == ParamId::WtZAShape ? ParamId::WtZAType : ParamId::WtZBType);
          cc->setInactive(t >= 1 && t <= 3, juce::String::fromUTF8("Shape ignored by Fold, Warp, Mutation"));
        }
      }
    });
    crossReset_.setTooltip(juce::String::fromUTF8("Cross Reset: phases kept, CROSS history cleared (momentary action)"));
    crossReset_.onClick = [this] { ctx_.proc.requestCrossReset(); };
    cross_.setHeader(&crossReset_, 30);
    cross_.setDecorate([this](juce::Component& comp, const ParamValues& pv) {
      auto* cc = dynamic_cast<ContinuousControl*>(&comp);
      if (!cc) return;
      const int s = slotOf(cc->boundId());
      if (s < 0) return;
      const auto& info = routeSlotInfo(s);
      const int dir = pv.choice(ParamId::CrossDir);
      bool present = false;
      for (const auto& r : routes_) present = present || (r.src == info.src && r.dst == info.dst);
      if (!present) cc->setInactive(true, juce::String::fromUTF8("route not in the network (Engineering › Cross Network)"));
      else if ((dir == 2 && info.kind == RouteKind::CrossForward) || (dir == 1 && info.kind == RouteKind::CrossReverse))
        cc->setInactive(true, juce::String::fromUTF8("CROSS direction excluded (cross.dir)"));
      else cc->setInactive(false);
    });
    for (int k = 0; k < kNumFmTopologies; ++k) topo_.addItem(fmTopologyName(k), k + 1);
    topo_.setTextWhenNothingSelected(nomenclatureText("eng.fm.topology", nomen::kOut, juce::String::fromUTF8("Topologie FM préréglée…")));
    topo_.setTitle(juce::String::fromUTF8("Preset FM topology"));
    topo_.setTooltip(juce::String::fromUTF8("Applies a preset FM topology (committed transaction, undoable)"));
    topo_.onChange = [this] {
      if (topo_.getSelectedId() > 0) ctx_.proc.applyFmTopology(topo_.getSelectedId() - 1);
      topo_.setSelectedId(0, juce::dontSendNotification);
    };
    fm_.setHeader(&topo_, 28);
    fm_.setDecorate([this](juce::Component& comp, const ParamValues&) {
      auto* cc = dynamic_cast<ContinuousControl*>(&comp);
      if (!cc) return;
      const int s = slotOf(cc->boundId());
      if (s < 0 || routeSlotInfo(s).kind != RouteKind::Internal) return;
      const auto& info = routeSlotInfo(s);
      cc->setCaption(juce::String(nodeName(info.src)) + juce::String::fromUTF8(" › ") + (info.src == info.dst ? juce::String("self") : juce::String(portName(info.dst))));
      bool present = false;
      for (const auto& r : routes_) present = present || (r.src == info.src && r.dst == info.dst);
      cc->setInactive(!present, juce::String::fromUTF8("route absent (Engineering › FM Network)"));
    });
    for (auto* x : std::initializer_list<juce::Component*>{&wt_, &cross_, &fm_}) addAndMakeVisible(*x);
    // TRAITEMENTS
    excite_.setTooltip(juce::String::fromUTF8("Manual excitation of the F4 filters (momentary action)"));
    excite_.onClick = [this] { ctx_.proc.requestManualExcite(); };
    capture_.setTooltip(juce::String::fromUTF8("Captures the Glitch D2 content and the Freeze S2 spectrum of active slots (saved with preset/project)"));
    capture_.setIcon(ActionCell::Icon::Capture);  // icône R1 (LAB-A02)
    capture_.setComponentID("action:sound.chain.capture");  // identifiant R1 indépendant du texte visible (OD-01, ID-01)
    capture_.setTitle(juce::String::fromUTF8(labels::fullName("sound.chain.capture", nomen::kOut)));  // nom accessible : nom complet validé
    capture_.onClick = [this] {
      for (int k = 0; k < 6; ++k) ctx_.proc.requestCapture(k);
      capturePending_ = 20;  // collecte aux rafraîchissements suivants (un bloc audio est requis)
    };
    for (auto* x : std::initializer_list<juce::Component*>{&flow_, &wtChain_, &fmChain_, &glChain_, &excite_, &capture_}) addChildComponent(*x);
    // MODULATION
    env_.setBanner(&envEd_, 150);
    env_.setBannerVisible(true);
    env_.tabStrip().onChange = [this](int k) {
      envEd_.setEnvelope(k);
      env_.setTab(k);
    };
    lfo_.setBanner(&lfoEd_, 150);
    lfoEd_.onCommit = [this](int n, const float* x, const float* y) {
      CurvePoints cp;
      cp.n = static_cast<std::uint8_t>(n);
      for (int i = 0; i < n; ++i) cp.x[static_cast<size_t>(i)] = x[i], cp.y[static_cast<size_t>(i)] = y[i];
      ctx_.proc.setLfoCurve(lfo_.tab(), cp);
    };
    lfo_.tabStrip().onChange = [this](int k) {
      lfo_.setTab(k);
      syncLfoCurve();
    };
    for (auto* x : std::initializer_list<juce::Component*>{&env_, &lfo_, &rnd_}) addChildComponent(*x);
    showTab(0);
    refreshState();
  }

  int numTabs() const override { return 3; }
  juce::String tabName(int k) const override {
    return k == 0 ? nomenclatureText("sound.tab.engines", nomen::kTitle, "MOTEURS")
                  : k == 1 ? nomenclatureText("sound.tab.process", nomen::kTitle, "TRAITEMENTS") : nomenclatureText("sound.tab.mod", nomen::kTitle, "MODULATION");
  }
  int currentTab() const override { return tab_; }
  std::vector<SoundProbe::Column> soundColumns() override { return columnsOf(tab_); }
  std::vector<SoundProbe::Column> columnsOf(int tab) {
    const auto cc = [](ContextColumn& c) { return SoundProbe::Column{c.title(), [&c](int w) { return c.neededHeight(w); }, c.tabsWidth()}; };
    // plancher d'une chaîne : une liste de 168 px dans un emplacement (marges de la colonne, de l'emplacement, défilement)
    const auto ch = [](ChainColumn& c) { return SoundProbe::Column{c.title(), [&c](int w) { return c.neededHeight(w); }, tok::track1.w + 4 * tok::pad + 10 + 2}; };
    if (tab == 0) return {cc(wt_), cc(cross_), cc(fm_)};
    if (tab == 1) return {ch(wtChain_), ch(fmChain_), ch(glChain_)};
    return {cc(env_), cc(lfo_), cc(rnd_)};
  }
  // D-04 : colonnes d'un onglet, de gauche à droite
  Plate* col(int tab, int k) {
    Plate* c[3][3] = {{&wt_, &cross_, &fm_}, {&wtChain_, &fmChain_, &glChain_}, {&env_, &lfo_, &rnd_}};
    return c[juce::jlimit(0, 2, tab)][juce::jlimit(0, 2, k)];
  }
  bool soundSolo() const override { return soloMode_; }
  int soundFocus() const override { return focus_[tab_]; }
  bool soundPending() const override { return tr_.on || pendingActive_ >= 0 || widthsDirty_; }
  int soundActive() const override { return active_[tab_]; }
  bool soundTransition() const override { return tr_.on; }
  void setSoundClock(std::function<double()> clock) override { clock_ = std::move(clock); }
  double nowMs() const { return clock_ ? clock_() : juce::Time::getMillisecondCounterHiRes(); }
  juce::Component* soundColumn(int k) override { return col(tab_, k); }
  juce::Component* soundSelector() override { return &solo_; }
  juce::String soundFlowText() const override { return flowText_; }
  void setSoundFocus(int k) override {  // navigation explicite (sélecteur SOLO, tests) : colonne servie et active, sans transition
    focus_[tab_] = active_[tab_] = juce::jlimit(0, 2, k);
    pendingActive_ = -1;
    resized();
  }
  static constexpr int kThreeMinW = 1080;   // largeur logique de la vue : trois colonnes au-dessus, un moteur à la fois en dessous
  static constexpr int kTransitionMs = 120;  // R2-I (INC-13) : durée du passage d'une répartition à l'autre (animation courte)
  static constexpr int kTransitionDeadlineMs = 160;  // RI-COL-05 : largeurs finales au plus tard 160 ms après le départ
  juce::Point<int> minimumSize() const override { return {640, 300}; }  // 300 : 960 x 640 au zoom de 150 % avec la bande basse de l'Inspector (E-02c)

  // ---- R2-I (INC-13, décision du propriétaire du 2026-12-01). La colonne survolée, ou celle qui reçoit le focus
  // clavier, devient la colonne ACTIVE (contour) sans délai. Elle ne devient la colonne SERVIE (largeurs, règle NEED-T)
  // que si son contenu défile à sa largeur du moment et qu'une largeur plus grande en montre davantage : sinon rien ne
  // bouge. Pendant un geste rien ne change (WS-S02) : la demande est gardée, puis la colonne sous la souris est évaluée.
  void requestActive(int tab, int k) {
    if (tab != tab_ || soloMode_) return;
    if (active_[tab_] == k && pendingActive_ < 0) return;  // survol dans la même colonne : rien à faire
    if (gestureOpen()) {
      pendingActive_ = k;
      return;
    }
    activate(k);
  }
  void columnPressed(int tab, int k) {  // clic : contour tout de suite ; les largeurs attendent la fin du geste
    if (tab != tab_ || soloMode_) return;
    markActive(k);
    pendingActive_ = k;
  }
  void columnReleased() {
    if (pendingActive_ < 0 || soloMode_ || gestureOpen()) return;  // geste encore ouvert (molette, saisie) : tick
    const int h = hoveredColumn();
    activate(h >= 0 ? h : pendingActive_);
  }
  int hoveredColumn() {
    for (int k = 0; k < 3; ++k)
      if (col(tab_, k)->isMouseOver(true)) return k;
    return -1;
  }
  void markActive(int k) {
    if (active_[tab_] == k) return;
    active_[tab_] = k;
    for (int j = 0; j < 3; ++j) col(tab_, j)->setActive(j == k);
  }
  void activate(int k) {
    pendingActive_ = -1;
    const bool changed = active_[tab_] != k;
    markActive(k);
    if (changed || widthsDirty_) relayout();
  }
  std::array<SoundNeed, 3> needsOf(int tab) {
    const auto cols = columnsOf(tab);
    return {SoundNeed{cols[0].neededHeight, cols[0].tabsWidth}, SoundNeed{cols[1].neededHeight, cols[1].tabsWidth}, SoundNeed{cols[2].neededHeight, cols[2].tabsWidth}};
  }
  // la colonne k doit-elle être servie ? Oui si elle défile à sa largeur du moment (répartition de la colonne servie
  // actuelle) et si la répartition qui la sert réduit sa hauteur nécessaire
  bool wantsServing(int tab, int k, const std::array<SoundNeed, 3>& need, juce::Rectangle<int> a) const {
    if (k == focus_[tab]) return false;
    const auto cur = computeSoundColumnsNeedT(a.getWidth(), tok::gap, focus_[tab], a.getHeight(), need);
    const int hk = need[static_cast<size_t>(k)].neededHeight(cur.w[static_cast<size_t>(k)]);
    if (hk <= a.getHeight()) return false;
    const auto cand = computeSoundColumnsNeedT(a.getWidth(), tok::gap, k, a.getHeight(), need);
    return need[static_cast<size_t>(k)].neededHeight(cand.w[static_cast<size_t>(k)]) < hk;
  }
  // nouvelles largeurs de l'onglet affiché (colonne active évaluée, contenu changé), atteintes par une transition courte
  void relayout() {
    widthsDirty_ = false;
    if (soloMode_ || colsArea_[tab_].isEmpty()) {
      resized();
      return;
    }
    const auto a = colsArea_[tab_];
    const auto need = needsOf(tab_);
    if (wantsServing(tab_, active_[tab_], need, a)) focus_[tab_] = active_[tab_];
    startTransition(computeSoundColumnsNeedT(a.getWidth(), tok::gap, focus_[tab_], a.getHeight(), need).w);
  }
  void applyColumns(int tab, juce::Rectangle<int> a, const std::array<int, 3>& w) {
    int x = a.getX();
    for (int k = 0; k < 3; ++k) {
      col(tab, k)->setBounds(x, a.getY(), w[static_cast<size_t>(k)], a.getHeight());
      col(tab, k)->setActive(k == active_[tab]);
      x += w[static_cast<size_t>(k)] + tok::gap;
    }
  }
  void startTransition(const std::array<int, 3>& to) {
    const std::array<int, 3> from{col(tab_, 0)->getWidth(), col(tab_, 1)->getWidth(), col(tab_, 2)->getWidth()};
    if (from == to || from[0] + from[1] + from[2] != to[0] + to[1] + to[2]) {  // rien à animer, ou tailles incompatibles : direct
      stopTransition();
      applyColumns(tab_, colsArea_[tab_], to);
      return;
    }
    tr_.on = true;
    tr_.from = from;
    tr_.to = to;
    tr_.t0 = tr_.last = nowMs();
    anim_.startTimerHz(60);
  }
  void stopTransition() {
    tr_.on = false;
    anim_.stopTimer();
  }
  // une image de la transition ; suspendue pendant un geste (les colonnes ne bougent pas sous la main)
  void stepTransition() {
    if (!tr_.on) return;
    const double now = nowMs();
    if (gestureOpen()) {
      tr_.t0 += now - tr_.last;
      tr_.last = now;
      return;
    }
    const double gap = now - tr_.last;  // intervalle depuis l'image précédente (depuis le départ pour la première)
    tr_.last = now;
    const double el = now - tr_.t0;
    // Échéance (RI-COL-05) : largeurs finales au plus tard kTransitionDeadlineMs après le départ, même sur une machine
    // lente. Si l'image suivante (attendue dans `gap`) et son application (au plus `gap`) dépasseraient l'échéance, cette
    // image est la dernière : la transition se termine un peu plus tôt au lieu de se terminer en retard. À la cadence
    // normale (60 images par seconde) la règle ne joue pas avant la fin nominale.
    const bool lastFrame = el >= static_cast<double>(kTransitionMs) || el + 2.0 * gap > static_cast<double>(kTransitionDeadlineMs);
    const double p = lastFrame ? 1.0 : juce::jlimit(0.0, 1.0, el / static_cast<double>(kTransitionMs));
    const double e = 1.0 - (1.0 - p) * (1.0 - p) * (1.0 - p);  // départ franc, arrivée douce
    std::array<int, 3> w{};
    w[0] = tr_.from[0] + juce::roundToInt(static_cast<double>(tr_.to[0] - tr_.from[0]) * e);
    w[1] = tr_.from[1] + juce::roundToInt(static_cast<double>(tr_.to[1] - tr_.from[1]) * e);
    w[2] = tr_.to[0] + tr_.to[1] + tr_.to[2] - w[0] - w[1];  // somme constante : aucun défilement horizontal
    if (p >= 1.0) {
      w = tr_.to;
      stopTransition();
    }
    applyColumns(tab_, colsArea_[tab_], w);
  }
  bool gestureOpen() {
    auto& desk = juce::Desktop::getInstance();
    for (int i = 0; i < desk.getNumMouseSources(); ++i)
      if (auto* ms = desk.getMouseSource(i); ms != nullptr && ms->isDragging()) return true;
    if (envEd_.inGesture()) return true;
    bool open = false;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (open || !c.isVisible()) return;
      if (auto* cc = dynamic_cast<ContinuousControl*>(&c); cc != nullptr && cc->inGesture()) open = true;
      else if (auto* vf = dynamic_cast<ValueField*>(&c); vf != nullptr && vf->inGesture()) open = true;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    for (int k = 0; k < 3; ++k) walk(*col(tab_, k));
    return open;
  }
  void applyColumnVisibility() {
    for (int t = 0; t < 3; ++t)
      for (int k = 0; k < 3; ++k) col(t, k)->setVisible(t == tab_ && (!soloMode_ || k == focus_[t]));
    for (auto* x : std::initializer_list<juce::Component*>{&flow_, &excite_, &capture_}) x->setVisible(tab_ == 1);
  }
  int soundColumnsTop() const override { return colsTop_ + (tab_ == 1 ? kFlowRowH + tok::gap : 0); }  // G-03b : rangée du flux
  void cancelGestures() override { envEd_.closeGesture(); }  // ENV-11 (PB-02d) : masquage de l'espace = geste refermé
  void showTab(int k) override {
    envEd_.closeGesture();  // ENV-11 : changement de sous-onglet pendant un glisser
    tab_ = juce::jlimit(0, 2, k);
    pendingActive_ = -1;  // R2-I : une activation gardée pendant un geste ne suit pas un changement d'onglet
    tabs_.setCurrent(tab_);
    applyColumnVisibility();
    resized();  // D-04 : sélecteur SOLO et largeurs de l'onglet affiché
    refreshState();
  }
  int numSubContexts(int tab) const override { return tab == 0 ? 6 : tab == 2 ? 5 : 1; }
  void showSubContext(int tab, int sub) override {
    showTab(tab);
    if (tab == 0) {
      wt_.setTab(std::min(sub, wt_.numTabs() - 1));
      cross_.setTab(std::min(sub, cross_.numTabs() - 1));
      fm_.setTab(std::min(sub, fm_.numTabs() - 1));
    }
    if (tab == 2) {
      env_.setTab(std::min(sub, 4));
      envEd_.setEnvelope(std::min(sub, 4));
      lfo_.setTab(std::min(sub, 3));
      syncLfoCurve();
    }
    refreshState();
    resized();  // D-04 : navigation explicite, largeurs recalculées tout de suite
  }
  juce::String subContextName(int tab, int sub) const override {
    auto nm = [](const ContextColumn& c, int k) { return c.tabName(std::min(k, c.numTabs() - 1)); };
    if (tab == 0) return "WT " + nm(wt_, sub) + " | CROSS " + nm(cross_, sub) + " | FM " + nm(fm_, sub);
    if (tab == 2) return "ENV " + nm(env_, sub) + " | " + nm(lfo_, sub);
    return {};
  }

  void refreshState() override {
    routes_ = ctx_.proc.currentRoutes();
    if (tab_ == 0) {
      const auto cur = ctx_.proc.currentBank();
      for (const auto& u : UserBanks::ids())
        if (std::find(bankIds_.begin(), bankIds_.end(), u) == bankIds_.end()) {
          bankIds_.push_back(u);
          bank_.addItem(juce::String(resolveBank(u)->name()) + " [user]", static_cast<int>(bankIds_.size()));
        }
      for (size_t k = 0; k < bankIds_.size(); ++k)
        if (bankIds_[k] == cur) bank_.setSelectedId(static_cast<int>(k) + 1, juce::dontSendNotification);
      wt_.setBannerVisible(wt_.tab() == 3);
      zDisp_.refresh();
      wt_.refresh();
      cross_.refresh();
      fm_.refresh();
    }
    if (tab_ == 1) {
      const bool a = wtChain_.refresh(), b = fmChain_.refresh(), c = glChain_.refresh();
      if (a || b || c) widthsDirty_ = true;  // D-04 : la hauteur utile des chaînes a changé
      const auto pv = ctx_.proc.parameters().values();
      const juce::String text = juce::String::fromUTF8("( WT › balance › [WT chain] )  +  ( FM › balance › [FM chain] )  ›  Cross Audio (") +
                                juce::String(choiceLabel(ParamId::CrossAudioMode, pv.choice(ParamId::CrossAudioMode))) +
                                juce::String::fromUTF8(")  ›  [global chain]  ›  output\nWT/FM balance post-Amp before the chains  ·  latency reported to the host ") +
                                juce::String(ctx_.proc.getLatencySamples()) + juce::String::fromUTF8(" samples");
      if (text != flowText_) {  // G-03b : texte conservé pour l'accessibilité (description du panneau) ; le flux est dessiné
        flowText_ = text;
        flow_.setDescription(flowText_);
      }
    }
    if (tab_ == 2) {
      env_.refresh();
      lfo_.refresh();
      rnd_.refresh();
      syncLfoCurve();
    }
    // R2-I (INC-13) : un changement de contenu constaté hors du tick (navigation, préréglage, annulation, retour à
    // l'affichage) est mis en page tout de suite, sans transition : la vue paraît dans sa disposition finale. Constaté
    // par le tick (vue affichée, contenu changé sous les yeux) : transition courte, au même tick. Jamais pendant un geste.
    if (widthsDirty_ && !inTick_ && !gestureOpen()) resized();
  }

  // G-03a (TEL-04) : collecte des captures demandées, éditeur affiché ou masqué
  void background() override {
    if (capturePending_ > 0) {
      --capturePending_;
      ctx_.proc.collectCaptures(0x3Fu);
      const int n = static_cast<int>(ctx_.proc.captures().size());
      const auto label = nomenclatureText("sound.chain.capture", nomen::kOut, "Capturer gels");
      capture_.setButtonText(n > 0 ? label + " (" + juce::String(n) + ")" : label);
    }
  }
  void tick() override {
    if (++n_ % 6 == 0) {
      inTick_ = true;
      refreshState();
      inTick_ = false;
    }
    if (tab_ == 1 && flow_.isVisible()) flow_.tick();  // G-03b : SIGNAL FLOW de production (zones qui changent seulement)  // disposition contextuelle (algorithme changé par l'hôte, preset, Undo)
    {  // R2-I (INC-13) : colonne active et largeurs, jamais pendant un geste (WS-S02), sans délai
      if (auto* fc = juce::Component::getCurrentlyFocusedComponent(); fc != lastFocused_) {
        lastFocused_ = fc;
        if (fc != nullptr && !soloMode_)
          for (int k = 0; k < 3; ++k)
            if (col(tab_, k) == fc || col(tab_, k)->isParentOf(fc)) requestActive(tab_, k);  // focus clavier
      }
      if ((pendingActive_ >= 0 || widthsDirty_) && !gestureOpen()) {
        if (pendingActive_ >= 0 && !soloMode_) {  // fin de geste : la colonne sous la souris, sinon celle du geste
          const int h = hoveredColumn();
          activate(h >= 0 ? h : pendingActive_);
        } else {
          pendingActive_ = -1;
          relayout();  // contenu d'une colonne changé : nouvelles largeurs
        }
      }
      stepTransition();
    }
    if (tab_ == 2) envEd_.refresh();
  }

  void resized() override {
    auto r = getLocalBounds().reduced(tok::gap);
    auto row = r.removeFromTop(tok::tabH);
    tabs_.setBounds(row.removeFromLeft(std::min(row.getWidth(), std::max(360, tabs_.preferredWidth()))));
    // D-04 : trois colonnes (NEED-T) si la vue est assez large, sinon un moteur à la fois (SOLO) avec un sélecteur
    soloMode_ = getWidth() < kThreeMinW;
    if (soloMode_) {
      juce::StringArray names;
      for (int k = 0; k < 3; ++k) names.add(col(tab_, k)->title().upToFirstOccurrenceOf("//", false, false).trim());
      if (names != soloNames_) {
        soloNames_ = names;
        solo_.setTabs(names);
      }
      solo_.setCurrent(focus_[tab_]);
      const int w = solo_.preferredWidth() + 8;
      row.removeFromLeft(2 * tok::gap);
      if (row.getWidth() < w) {  // pas la place à droite des onglets : seconde rangée
        r.removeFromTop(tok::gap / 2);
        row = r.removeFromTop(tok::tabH);
      }
      solo_.setBounds(row.removeFromLeft(std::min(row.getWidth(), w)));
    }
    solo_.setVisible(soloMode_);
    r.removeFromTop(tok::gap);
    colsTop_ = r.getY();
    stopTransition();  // R2-I : une mise en page directe (taille, onglet, navigation) termine toute transition
    const auto place = [this](int tab, juce::Rectangle<int> a) {
      colsArea_[tab] = a;
      if (soloMode_) {
        for (int k = 0; k < 3; ++k) {
          col(tab, k)->setBounds(a);
          col(tab, k)->setActive(false);
        }
        return;
      }
      if (tab != tab_) return;  // largeurs calculées pour l'onglet affiché seulement (showTab relance la mise en page) : EC-42
      const auto need = needsOf(tab);
      // R2-I (INC-13) : même règle qu'au survol : la colonne active est servie si elle défile et y gagne
      if (wantsServing(tab, active_[tab], need, a)) focus_[tab] = active_[tab];
      applyColumns(tab, a, computeSoundColumnsNeedT(a.getWidth(), tok::gap, focus_[tab], a.getHeight(), need).w);
    };
    place(0, r);  // MOTEURS : WT | CROSS (central) | FM
    {  // TRAITEMENTS
      auto a = r;
      auto head = a.removeFromTop(kFlowRowH);
      auto act = head.removeFromRight(260);
      excite_.setBounds(act.removeFromTop(30).removeFromLeft(124));
      act.removeFromTop(4);
      capture_.setBounds(act.removeFromTop(30).removeFromLeft(160));
      flow_.setBounds(head.withTrimmedRight(tok::gap));
      a.removeFromTop(tok::gap);
      place(1, a);
    }
    place(2, r);  // MODULATION
    applyColumnVisibility();
    widthsDirty_ = false;
  }

 private:
  static constexpr int kFlowRowH = 124;  // G-03b (validé en G-02) : rangée du SIGNAL FLOW, 64 px auparavant
  static int slotOf(ParamId id) {
    for (int s = 0; s < kMaxRoutes; ++s)
      if (routeSlotInfo(s).depthParam == id) return s;
    return -1;
  }
  static Groups wtGroups(int tab, const ParamValues& pv) {
    switch (tab) {
      case 0: return {{"Position", {ParamId::WtX, ParamId::WtY, ParamId::WtZ}}, {"Level and pitch", {ParamId::WtLevel, ParamId::WtCoarse, ParamId::WtFine}}};
      case 1: return {{"Read", {ParamId::WtRender, ParamId::WtInterp}}, {"X axis", {ParamId::WtXBound, ParamId::WtXMorph}}, {"Y axis", {ParamId::WtYBound, ParamId::WtYMorph}}};
      case 2: {
        std::vector<ParamId> sync{ParamId::WtSync};
        if (pv.choice(ParamId::WtSync) != 0) sync.push_back(ParamId::WtSyncSrc);
        std::vector<ParamId> ph{ParamId::WtPhaseMode};
        if (pv.choice(ParamId::WtPhaseMode) == 2) ph.push_back(ParamId::WtPhase);  // phase de départ : mode Fixed
        return {{"Phase", ph}, {"Sync", sync}};
      }
      case 3: {
        auto slot = [&](ParamId type, ParamId depth, ParamId curve, ParamId shape) {
          std::vector<ParamId> v{type};
          const int t = pv.choice(type);
          if (t != 0) v.push_back(depth), v.push_back(curve), v.push_back(shape);
          return v;
        };
        return {{nomenclatureText("sound.wtz.slot-a", nomen::kTitle, "Emplacement A"), slot(ParamId::WtZAType, ParamId::WtZADepth, ParamId::WtZACurve, ParamId::WtZAShape)},
                {nomenclatureText("sound.wtz.slot-b", nomen::kTitle, "Emplacement B"), slot(ParamId::WtZBType, ParamId::WtZBDepth, ParamId::WtZBCurve, ParamId::WtZBShape)},
                {"Common", {ParamId::WtZOrder, ParamId::WtZFund, ParamId::WtZGain}}};
      }
      default: return {{juce::String::fromUTF8("Character"), {ParamId::WtCharMode, ParamId::WtChar}}};
    }
  }
  static Groups crossGroups(int tab, const ParamValues& pv) {
    if (tab == 0) return {{"Direct", {ParamId::CrossMaster, ParamId::CrossFwd, ParamId::CrossRev, ParamId::CrossDir}}};
    if (tab == 1) return {{juce::String::fromUTF8("WT › operators (phase)"), {ParamId::DepthWtOp1, ParamId::DepthWtOp2, ParamId::DepthWtOp3, ParamId::DepthWtOp4}}};
    if (tab == 2) {
      Groups g;
      for (int src : {kNodeOP1, kNodeOP2, kNodeOP3, kNodeOP4, kNodeBUS}) {
        std::vector<ParamId> v;
        for (int s = 0; s < kMaxRoutes; ++s)
          if (routeSlotInfo(s).kind == RouteKind::CrossReverse && routeSlotInfo(s).src == src) v.push_back(routeSlotInfo(s).depthParam);
        g.push_back({juce::String(nodeName(src)) + juce::String::fromUTF8(" › WT"), v});
      }
      return g;
    }
    std::vector<ParamId> audio{ParamId::CrossAudioMode, ParamId::CrossAudioAmount};
    if (pv.choice(ParamId::CrossAudioMode) == 3) audio.push_back(ParamId::CrossAmDir);  // direction : mode AM
    return {{juce::String::fromUTF8("Bus (sum of operators)"), {ParamId::CrossBusMode, ParamId::CrossBusW1, ParamId::CrossBusW2, ParamId::CrossBusW3, ParamId::CrossBusW4}},
            {juce::String::fromUTF8("WT frequency"), {ParamId::CrossWtFreqMode}},
            {nomenclatureText("sound.cross.section.audio", nomen::kTitle, juce::String::fromUTF8("Cross Audio  (post-chaînes)")), audio}};  // P1 : CROSS AUDIO
  }
  static Groups fmGroups(int tab, const ParamValues& pv) {
    if (tab < 4) return opGroups(tab, pv);
    if (tab == 4) {
      Groups g;
      for (int s = 1; s <= 4; ++s) {
        std::vector<ParamId> v;
        for (int d = 1; d <= 4; ++d) v.push_back(routeSlotInfo(routeSlot(s, d)).depthParam);
        g.push_back({"OP" + juce::String(s) + juce::String::fromUTF8(" › (rad)"), v});
      }
      return g;
    }
    return {{"Common", {ParamId::FmCharMaster, ParamId::FmFbMode}}};
  }
  static Groups envGroups(int tab, const ParamValues&) {
    std::vector<ParamId> v = EnvelopeEditor::paramsOf(tab);
    if (tab == 0) {
      v.push_back(ParamId::AmpVelocity);
      return {{"DAHDSR", v}, {juce::String::fromUTF8("Shape and trigger"), {ParamId::AmpCurve, ParamId::AmpTrigger, ParamId::AmpSync}}};
    }
    const int base = idx(v.front());
    const int tr = idx(ParamId::EnvWtTrigger) + (tab - 1) * 2;
    return {{"DAHDSR", v},
            {juce::String::fromUTF8("Shape and trigger"),
             {static_cast<ParamId>(base + 6), static_cast<ParamId>(base + 7), static_cast<ParamId>(tr), static_cast<ParamId>(tr + 1)}}};
  }
  static Groups lfoGroups(int tab, const ParamValues& pv) {
    const int b = idx(ParamId::Lfo1Shape) + tab * 6;  // Shape, Rate, Sync, Div, Phase, Retrig
    auto p = [b](int o) { return static_cast<ParamId>(b + o); };
    std::vector<ParamId> time{p(2)};
    time.push_back(pv.flag(p(2)) ? p(3) : p(1));  // Division (sync tempo) ou Rate (libre) : l'autre est conservé
    return {{"Shape", {p(0)}}, {"Time", time}, {"Phase", {p(4), p(5)}}};
  }
  static Groups rndGroups(int, const ParamValues&) {
    return {{juce::String::fromUTF8("Random"), {ParamId::RndHoldRate, ParamId::RndSmoothRate}},
            {"Chaos", {ParamId::ChaosRate}},
            {"Envelope followers", range(ParamId::Fol1Attack, ParamId::Fol3Release)}};
  }
  void syncLfoCurve() {
    const auto pv = ctx_.proc.parameters().values();
    const int k = lfo_.tab();
    const bool custom = pv.choice(static_cast<ParamId>(idx(ParamId::Lfo1Shape) + 6 * k)) == 7;
    lfo_.setBannerVisible(custom);
    const auto curves = ctx_.proc.lfoCurves();
    const auto& c = curves[static_cast<size_t>(k)];
    lfoEd_.setPoints(c.n, c.x.data(), c.y.data());
  }

  TabStrip tabs_;
  ContextColumn wt_, cross_, fm_;
  ZOrderDisplay zDisp_;
  juce::ComboBox bank_, topo_;
  std::vector<std::string> bankIds_;
  std::vector<Route> routes_;
  FlowPanel flow_{ctx_, nomenclatureText("sound.flow", nomen::kTitle, "FLUX DU SIGNAL"), juce::String::fromUTF8("actual engine order")};
  juce::String flowText_;
  ChainColumn wtChain_, fmChain_, glChain_;
  ContextColumn env_, lfo_, rnd_;
  EnvelopeEditor envEd_;
  PointCurveEditor lfoEd_;
  ActionCell crossReset_, excite_, capture_;
  int tab_ = 0, capturePending_ = 0, n_ = 0;
  // D-04 : répartition adaptative
  // R2-I (INC-13) : survol (entrée, déplacement), clic et relâchement dans une colonne, enfants compris
  struct ColumnClick : juce::MouseListener {
    SoundDesignView* v = nullptr;
    int tab = 0, k = 0;
    void hover(const juce::MouseEvent& e) {
      if (v != nullptr && !e.mods.isAnyMouseButtonDown()) v->requestActive(tab, k);
    }
    void mouseEnter(const juce::MouseEvent& e) override { hover(e); }
    void mouseMove(const juce::MouseEvent& e) override { hover(e); }
    void mouseDown(const juce::MouseEvent&) override {
      if (v != nullptr) v->columnPressed(tab, k);
    }
    void mouseUp(const juce::MouseEvent&) override {
      if (v != nullptr) v->columnReleased();
    }
  };
  std::array<ColumnClick, 9> clicks_;
  int focus_[3] = {0, 0, 0};   // colonne servie (largeurs NEED-T), par onglet
  int active_[3] = {0, 0, 0};  // R2-I (INC-13) : colonne active (contour : survol ou focus clavier), par onglet
  int pendingActive_ = -1;     // activation reçue pendant un geste, appliquée à sa fin
  bool soloMode_ = false, widthsDirty_ = false;
  bool inTick_ = false;        // refreshState appelé par le tick (contenu changé sous les yeux : transition)
  int colsTop_ = 0;
  juce::Rectangle<int> colsArea_[3];  // zone des trois colonnes de chaque onglet (dernière mise en page)
  struct Transition {
    bool on = false;
    std::array<int, 3> from{}, to{};
    double t0 = 0.0, last = 0.0;  // début (décalé pendant un geste) et dernière image, en ms
  } tr_;
  std::function<double()> clock_;  // horloge de la transition (tests : horloge injectée) ; vide : compteur du système
  struct Anim : juce::Timer {  // images de la transition entre deux rafraîchissements de l'éditeur
    SoundDesignView* v = nullptr;
    void timerCallback() override {
      if (v != nullptr) v->stepTransition();
    }
  } anim_;
  juce::Component* lastFocused_ = nullptr;
  juce::StringArray soloNames_;
  TabStrip solo_{tok::cross};
};

}  // namespace

std::unique_ptr<SpaceView> makeSoundDesignView(UiContext& c) { return std::make_unique<SoundDesignView>(c); }

}  // namespace sbd::ui
