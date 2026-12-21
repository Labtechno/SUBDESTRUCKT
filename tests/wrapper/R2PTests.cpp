// SUBDESTRUCKT — ARCH-UI-04-R2-P : bulles d'aide (étape 5 du plan d'action, INC-11 b). Échantillon à valider par le
// propriétaire : captures seules (SBD_R2P_CAPTURES=<dossier>), aucun critère. La bulle proposée a trois lignes : nom
// (gras), une phrase (ce que fait le réglage pour le son), les gestes (texte secondaire). Mêmes fond, bord, marges et
// largeur maximale que la bulle de production (SymbioticLook::drawTooltip, R2-I) ; textes en français et en anglais
// (noms des commandes en anglais dans les deux langues). Cahier des charges : docs/ARCH-UI-04-R2/P-BULLES-AIDE/.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cxxabi.h>

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <regex>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "S7Compat.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/DesignTokens.h"
#include "ui/DisplayPrefs.h"
#include "ui/FlowPanel.h"
#include "ui/FmInteractionPanel.h"
#include "ui/HelpBubbles.h"
#include "ui/PerfScreens.h"
#include "ui/MainEditor.h"
#include "ui/MatrixPage.h"
#include "ui/MicroChoice.h"
#include "ui/ModEditors.h"
#include "ui/Monitors.h"
#include "ui/SymbioticLook.h"
#include "ui/TensorView.h"
#include "SoundTabs.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

struct Bubble {
  const char* control;   // commande et famille (légende de la capture)
  const char* nameEn;    // nom (gras)
  const char* textEn;    // phrase
  const char* gestEn;    // gestes
  const char* nameFr;
  const char* textFr;
  const char* gestFr;
};

// gestes vérifiés dans le code (ContinuousControl, MicroChoice, NeuralCell)
#define KNOB_EN "Drag \xc2\xb7 Shift+drag: fine \xc2\xb7 Wheel \xc2\xb7 Double-click: default \xc2\xb7 Double-click the value: type it \xc2\xb7 Right-click: menu"
#define KNOB_FR "Glisser \xc2\xb7 Maj+glisser : fin \xc2\xb7 Molette \xc2\xb7 Double-clic : valeur par d\xc3\xa9" "faut \xc2\xb7 Double-clic sur la valeur : la saisir \xc2\xb7 Clic droit : menu"
#define CHOICE_EN "Click: list \xc2\xb7 Arrows: previous / next \xc2\xb7 Delete: default \xc2\xb7 Right-click: list"
#define CHOICE_FR "Clic : liste \xc2\xb7 Fl\xc3\xa8" "ches : pr\xc3\xa9" "c\xc3\xa9" "dent / suivant \xc2\xb7 Suppr : valeur par d\xc3\xa9" "faut \xc2\xb7 Clic droit : liste"

const std::vector<Bubble>& samples() {
  static const std::vector<Bubble> v{
      {"WT X (NEXUS Micro, ENGINES)", "WT X \xe2\x80\x94 wavetable position X",
       "Moves through the waveforms of the bank along the X axis: the main source of timbre motion.", KNOB_EN,
       "WT X \xe2\x80\x94 position X dans la table d'ondes",
       "Fait d\xc3\xa9" "filer les formes d'onde de la banque sur l'axe X : la principale source de mouvement du timbre.", KNOB_FR},
      {"CUTOFF (NEXUS Micro, PROCESS)", "CUTOFF \xe2\x80\x94 WT chain filter cutoff", "Sets where the filter acts: in low-pass, lower values make the sound darker.",
       KNOB_EN, "CUTOFF \xe2\x80\x94 coupure du filtre de la cha\xc3\xae" "ne WT", "R\xc3\xa8" "gle o\xc3\xb9 le filtre agit : en passe-bas, plus bas = son plus sombre.",
       KNOB_FR},
      {"ATK (NEXUS Micro, MODULATION)", "ATK \xe2\x80\x94 amp envelope attack", "How long the volume takes to rise at the start of each note, from 1 ms to 5 s.",
       KNOB_EN, "ATK \xe2\x80\x94 attaque de l'enveloppe de volume", "Temps de mont\xc3\xa9" "e du volume au d\xc3\xa9" "but de chaque note, de 1 ms \xc3\xa0 5 s.",
       KNOB_FR},
      {"RATE (NEXUS Micro, MODULATION)", "RATE \xe2\x80\x94 LFO1 speed",
       "Speed of the LFO1 cycle, from 0.01 Hz to 1 kHz. With SYNC on, DIV sets the speed in note values at the host tempo.", KNOB_EN,
       "RATE \xe2\x80\x94 vitesse du LFO1",
       "Vitesse du cycle du LFO1, de 0,01 Hz \xc3\xa0 1 kHz. Avec SYNC, c'est DIV qui la r\xc3\xa8" "gle, en valeurs de note au tempo de l'h\xc3\xb4" "te.", KNOB_FR},
      {"RATIO (NEXUS Micro, ENGINES)", "RATIO \xe2\x80\x94 operator 1 frequency ratio",
       "Frequency of operator 1 relative to the played note when TUNING is RATIO: 1.00 = same pitch, 2.00 = one octave up.", KNOB_EN,
       "RATIO \xe2\x80\x94 rapport de fr\xc3\xa9quence de l'op\xc3\xa9rateur 1",
       "Fr\xc3\xa9quence de l'op\xc3\xa9rateur 1 par rapport \xc3\xa0 la note jou\xc3\xa9" "e, quand TUNING est sur RATIO : 1.00 = m\xc3\xaame hauteur, 2.00 = une octave au-dessus.",
       KNOB_FR},
      {"CROSS LVL (NEXUS Micro, CROSS)", "CROSS LVL \xe2\x80\x94 cross-modulation master",
       "Overall level of the direct WT \xe2\x86\x92 FM and FM \xe2\x86\x92 WT links; at 0 they are off.", KNOB_EN,
       "CROSS LVL \xe2\x80\x94 niveau g\xc3\xa9n\xc3\xa9ral du CROSS",
       "Niveau g\xc3\xa9n\xc3\xa9ral des liaisons directes WT \xe2\x86\x92 FM et FM \xe2\x86\x92 WT ; \xc3\xa0 0, elles sont coup\xc3\xa9" "es.", KNOB_FR},
      {"LIMITER (MICRO CHOICE, PROCESS)", "LIMITER \xe2\x80\x94 musical limiter", "Keeps the output under CEILING, at the very end of the chain.", CHOICE_EN,
       "LIMITER \xe2\x80\x94 limiteur musical", "Emp\xc3\xaa" "che la sortie de d\xc3\xa9passer CEILING, tout au bout de la cha\xc3\xae" "ne.", CHOICE_FR},
      {"TYPE (MICRO CHOICE, ENGINES)", "TYPE \xe2\x80\x94 ZA transform",
       "Transformation applied to the wavetable in slot A (Harmonic Fold, Phase Warp\xe2\x80\xa6); OFF bypasses it.", CHOICE_EN,
       "TYPE \xe2\x80\x94 transformation ZA",
       "Transformation appliqu\xc3\xa9" "e \xc3\xa0 la table d'ondes dans l'emplacement A (Harmonic Fold, Phase Warp\xe2\x80\xa6) ; OFF la coupe.", CHOICE_FR},
      {"ARM (NEURAL CELL, PROCESS)", "ARM \xe2\x80\x94 autonomous arming",
       "Lets this module run its autonomous actions, only while autonomy is authorized in the top bar (AUTHORIZE).",
       "Click: arm / disarm \xc2\xb7 Space or Enter: same", "ARM \xe2\x80\x94 armement autonome",
       "Permet \xc3\xa0 ce module ses actions autonomes, seulement quand l'autonomie est autoris\xc3\xa9" "e dans la barre du haut (AUTHORIZE).",
       "Clic : armer / d\xc3\xa9sarmer \xc2\xb7 Espace ou Entr\xc3\xa9" "e : idem"},
  };
  return v;
}

// bulle proposée : nom en gras, phrase, gestes en texte secondaire ; mise en page équilibrée sur la largeur maximale
juce::TextLayout bubbleLayout(const juce::String& name, const juce::String& text, const juce::String& gest) {
  juce::AttributedString s;
  s.append(name + "\n", uiFont(tok::fontLabel, true), tok::text);
  s.append(text + "\n", uiFont(tok::fontLabel), tok::text);
  s.append(gest, uiFont(tok::fontMicro + 0.5f), tok::textDim);
  s.setLineSpacing(2.0f);
  juce::TextLayout tl;
  tl.createLayoutWithBalancedLineLengths(s, SymbioticLook::kTooltipTextMaxW);
  return tl;
}

juce::Rectangle<int> paintBubble(juce::Graphics& g, juce::Point<int> at, const juce::TextLayout& tl) {
  const int w = static_cast<int>(std::ceil(tl.getWidth())) + 2 * SymbioticLook::kTooltipPadX;
  const int h = static_cast<int>(std::ceil(tl.getHeight())) + 2 * SymbioticLook::kTooltipPadY;
  const auto r = juce::Rectangle<int>(at.x, at.y, w, h);
  g.setColour(tok::carbon);
  g.fillRoundedRectangle(r.toFloat(), tok::radiusSmall);
  g.setColour(tok::glassEdge);
  g.drawRoundedRectangle(r.toFloat().reduced(0.5f), tok::radiusSmall, 1.0f);
  tl.draw(g, r.toFloat().reduced(static_cast<float>(SymbioticLook::kTooltipPadX), static_cast<float>(SymbioticLook::kTooltipPadY)));
  return r;
}

}  // namespace

void captureR2P(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  SymbioticLook look;
  // planche : colonne de gauche en français, de droite en anglais ; en tête, la bulle d'aujourd'hui pour comparer
  const int colW = 420, x0 = 24, x1 = x0 + colW + 40, W = x1 + colW + 24;
  std::vector<std::pair<juce::TextLayout, juce::TextLayout>> lays;
  int H = 150;
  for (const auto& b : samples()) {
    lays.push_back({bubbleLayout(juce::String::fromUTF8(b.nameFr), juce::String::fromUTF8(b.textFr), juce::String::fromUTF8(b.gestFr)),
                    bubbleLayout(juce::String::fromUTF8(b.nameEn), juce::String::fromUTF8(b.textEn), juce::String::fromUTF8(b.gestEn))});
    H += 26 + static_cast<int>(std::ceil(std::max(lays.back().first.getHeight(), lays.back().second.getHeight()))) + 2 * SymbioticLook::kTooltipPadY + 18;
  }
  juce::Image img(juce::Image::RGB, W, H, true);
  {
    juce::Graphics g(img);
    g.fillAll(tok::chassis);
    g.setColour(tok::text);
    g.setFont(uiFont(15.0f, true));
    g.drawText(juce::String::fromUTF8("Bulles d'aide \xe2\x80\x94 \xc3\xa9" "chantillon (\xc3\xa9tape 5, INC-11 b)"), x0, 14, W - 48, 22, juce::Justification::centredLeft);
    g.setFont(uiFont(tok::fontLabel));
    g.setColour(tok::textDim);
    g.drawText(juce::String::fromUTF8("Aujourd'hui :"), x0, 50, 100, 18, juce::Justification::centredLeft);
    // bulle de production actuelle (nom hôte et StableID), dessinée par le vrai SymbioticLook
    {
      const juce::String cur = "WT X\nwt.x";
      const auto bounds = look.getTooltipBounds(cur, {0, 0}, {0, 0, 4000, 4000});
      juce::Graphics::ScopedSaveState s(g);
      g.setOrigin(x0 + 104, 44);
      look.drawTooltip(g, cur, bounds.getWidth(), bounds.getHeight());
    }
    g.setColour(tok::text);
    g.setFont(uiFont(13.0f, true));
    g.drawText(juce::String::fromUTF8("Fran\xc3\xa7" "ais"), x0, 104, colW, 20, juce::Justification::centredLeft);
    g.drawText("English", x1, 104, colW, 20, juce::Justification::centredLeft);
    int y = 136;
    for (size_t k = 0; k < samples().size(); ++k) {
      g.setColour(tok::textDim);
      g.setFont(uiFont(tok::fontMicro + 0.5f, true));
      g.drawText(juce::String::fromUTF8(samples()[k].control), x0, y, W - 48, 16, juce::Justification::centredLeft);
      y += 22;
      const auto a = paintBubble(g, {x0, y}, lays[k].first);
      const auto b = paintBubble(g, {x1, y}, lays[k].second);
      y += std::max(a.getHeight(), b.getHeight()) + 22;
    }
  }
  const auto f = out.getChildFile("r2p-bulles-echantillon.png");
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

// ======================================================================================================================
// R2-P, phase de code (décision du propriétaire du 2026-12-05 à 1 h 08, « Oui, lancer le code (Recommandé) ») : bulles en
// service derrière l'interrupteur UiContext::helpBubbles (ui/HelpBubbles.h). Critères du cahier des charges §4, enregistrés
// le 2026-12-03 avant toute mesure : RP-TXT-01, RP-FIT-01, RP-LANG-01, RP-GEST-01. Ajoutés à la phase de code (§14) :
// RP-TOPO-01 (flèches de TOPOLOGY… sans effet, décision du 2026-12-05 à 0 h 04) et RP-OFF-01 (interrupteur éteint :
// infobulles actuelles, rien d'autre ne change).
namespace {

struct PRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  sbd::testsupport::TestPeer* peer = nullptr;
  juce::int64 t = 0;
  explicit PRig(bool bubbles = true, int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, w, h);
    host.setVisible(true);
    host.addToDesktop(0);
    peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    m->context().helpBubbles = bubbles;
    m->setBounds(0, 0, w, h);
    host.addAndMakeVisible(*m);
    m->refreshLayout();
    m->refreshNow();
    t = juce::Time::currentTimeMillis();
  }
  ~PRig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  bool ok() const { return m != nullptr && peer != nullptr; }
  void go(int space, int tab) {
    m->showSubTab(space, tab);
    m->refreshLayout();
    m->refreshNow();
  }
  juce::Point<float> toPeer(juce::Component& c, juce::Point<float> local) const { return peer->globalToLocal(c.localPointToGlobal(local)); }
  void at(juce::Point<float> peerPos, juce::ModifierKeys mods, int dtMs = 40) {
    t += dtMs;
    juce::ModifierKeys::currentModifiers = mods.withoutMouseButtons();
    peer->handleMouseEvent(juce::MouseInputSource::InputSourceType::mouse, peerPos, mods, juce::MouseInputSource::defaultPressure,
                           juce::MouseInputSource::defaultOrientation, t);
  }
  void mouse(juce::Component& c, juce::Point<float> l, juce::ModifierKeys mods, int dtMs = 40) { at(toPeer(c, l), mods, dtMs); }
  void move(juce::Component& c, juce::Point<float> l) { mouse(c, l, juce::ModifierKeys()); }
  void down(juce::Component& c, juce::Point<float> l, int extra = 0) { mouse(c, l, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | extra)); }
  void rdown(juce::Component& c, juce::Point<float> l) { mouse(c, l, juce::ModifierKeys(juce::ModifierKeys::rightButtonModifier)); }
  void up(juce::Component& c, juce::Point<float> l, int extra = 0) { mouse(c, l, juce::ModifierKeys(extra)); }
  void click(juce::Component& c, juce::Point<float> l) {
    move(c, l);
    down(c, l);
    up(c, l);
    pause();
  }
  void rclick(juce::Component& c, juce::Point<float> l) {
    move(c, l);
    rdown(c, l);
    up(c, l);
    pause();
  }
  void dragBy(juce::Component& c, juce::Point<float> from, juce::Point<float> by, int extra = 0, int steps = 8) {
    move(c, from);
    down(c, from, extra);
    for (int k = 1; k <= steps; ++k) down(c, from + by * (static_cast<float>(k) / static_cast<float>(steps)), extra);
    up(c, from + by, extra);
    juce::ModifierKeys::currentModifiers = juce::ModifierKeys();
    pause();
  }
  void doubleClick(juce::Component& c, juce::Point<float> l) {
    move(c, l);
    down(c, l);
    up(c, l);
    down(c, l);
    up(c, l);
    pause();
  }
  void wheel(juce::Component& c, juce::Point<float> l, float dy) {
    t += 20;
    juce::MouseWheelDetails w{};
    w.deltaY = dy;
    peer->handleMouseWheel(juce::MouseInputSource::InputSourceType::mouse, toPeer(c, l), t, w);
  }
  void pause() { t += 900; }
  float base(ParamId id) const { return p->parameters().base(idx(id)); }
  void hostSet(ParamId id, float plain) {  // valeur posée par l'hôte, hors geste (aucune transaction Undo)
    if (auto* rp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) rp->setValueNotifyingHost(rp->convertTo0to1(plain));
    m->refreshNow();
  }
  float plainDefault(ParamId id) const { return paramSpec(id).defaultValue; }
};

void walkP(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walkP(*ch, f);
}

std::string classOf(const juce::Component& c) {
  int st = 0;
  char* d = abi::__cxa_demangle(typeid(c).name(), nullptr, nullptr, &st);
  std::string r = (st == 0 && d != nullptr) ? d : typeid(c).name();
  std::free(d);
  return r;
}

struct PCtx {
  int space, tab;
  std::string name;
  int sub = 0;
};

// périmètre de la phase de code (décisions du 2026-12-05) : PERFORMANCE, les onglets du SOUND DESIGN, ENGINEERING › VOICE /
// TUNING, et la barre du haut (présente dans chacun). Le reste d'ENGINEERING et l'INSPECTOR suivront les étapes 6 et 7.
std::vector<PCtx> scopeContexts(MainEditor& m) {
  std::vector<PCtx> v{{0, 0, "PERFORMANCE"}};
  for (int t = 0; t < m.numTabs(1); ++t)
    for (int k = 0; k < (t <= 2 ? 3 : 1); ++k) {
      const int ctx = t == 1 && k ? 15 + k : t==2 && k==2 ? 36 : k;
      v.push_back({1, t, ("SOUND DESIGN / " + m.contextName(1, t, ctx)).toStdString(), ctx});
    }
  v.push_back({2, 4, ("ENGINEERING / " + m.contextName(2, 4, 0)).toStdString()});
  for (int sub = 0; sub < 4; ++sub)
    v.push_back({3, 0, std::string("TENSOR / DRIFT ") + "ABCD"[sub], sub});
  return v;
}

struct PProbe {
  juce::Component* c;
  juce::Point<int> at;
  bool spot = false;  // point propre d'un composant à plusieurs bulles (onglet, cellule, en-têtes) : bulle exigée
};

// points sondés : le centre de chaque composant montré ; chaque onglet ; chaque cellule et les en-têtes du tableau MATRIX
std::vector<PProbe> probesOf(juce::Component& root) {
  std::vector<PProbe> out;
  walkP(root, [&out, &root](juce::Component& c) {
    if (&c == &root || !c.isShowing() || c.getBounds().isEmpty()) return;
    if (auto* ts = dynamic_cast<TabStrip*>(&c)) {
      for (int k = 0; k < ts->count(); ++k) out.push_back({&c, ts->tabBox(k).getCentre().toInt(), true});
      return;
    }
    if (auto* view = dynamic_cast<TensorView*>(&c)) {
      for (auto b : {view->memoryBox(), view->transportBox()}) {
        const int n = b == view->memoryBox() ? 2 : 3;
        for (int i = 0; i < n; ++i)
          out.push_back({&c, {b.getX() + (2 * i + 1) * b.getWidth() / (2 * n), b.getCentreY()}, true});
      }
      for (auto b : {view->statusBox(), view->lengthBox(), view->seedBox(), view->keyboardBox()})
        out.push_back({&c, b.getCentre(), true});
      return;
    }
    if (auto* grid = dynamic_cast<TensorGrid*>(&c)) {
      using Z = TensorGrid::Zone;
      for (int i = 0; i < static_cast<int>(Z::OutputA); ++i) {
        const auto z = static_cast<Z>(i);
        if (z == Z::Policy) continue;  // commande liée, sondée directement
        out.push_back({&c, grid->box(z).getCentre(), true});
      }
      const auto x = grid->box(Z::FieldMenu).getCentreX();
      const auto draw = grid->box(Z::Draw);
      for (int i = 0; i < 3; ++i)
        out.push_back({&c, {x, draw.getY() + (2 * i + 1) * draw.getHeight() / 6}, true});
      return;
    }
    if (auto* strip = dynamic_cast<TensorTrackChoice*>(&c)) {
      for (int i = 0; i < 4; ++i)
        if (const auto box = strip->keyBox(i); !box.isEmpty()) out.push_back({&c, box.getCentre(), true});
      return;
    }
    if (auto* keys = dynamic_cast<TensorKeys*>(&c); keys && keys->boundId() == ParamId::TensorPattern) {
      for (int i = 0; i < 16; ++i)
        if (const auto key = keys->keyBox(i); !key.isEmpty()) out.push_back({&c, key.getCentre(), true});
      return;
    }
    if (auto* mp = dynamic_cast<MatrixPage*>(&c)) {
      auto& tbl = mp->tableComponent();
      for (int r = 0; r <= mp->rowCount(); ++r)
        for (int col = 0; col < (r == mp->rowCount() ? 1 : 8); ++col) out.push_back({&tbl, mp->cellBounds(r, col).getCentre(), true});
      if (!mp->headerBounds().isEmpty()) out.push_back({&c, mp->headerBounds().getCentre(), true});
    }
    out.push_back({&c, c.getLocalBounds().getCentre()});
  });
  return out;
}

juce::String legacyTip(juce::Component& c) {
  if (auto* tc = dynamic_cast<juce::TooltipClient*>(&c)) return tc->getTooltip();
  return {};
}

// une commande doit avoir sa bulle : réglage lié, bouton, liste, étiquette, onglets, ou toute infobulle actuelle
bool needsBubble(juce::Component& c) {
  if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && b->boundId() != ParamId::Count) return true;
  if (dynamic_cast<juce::Button*>(&c) != nullptr || dynamic_cast<juce::ComboBox*>(&c) != nullptr) return true;
  if (help::tagged(c)) return true;
  if (dynamic_cast<help::Provider*>(&c) != nullptr) return false;  // onglets, tableau : sondés à leurs points propres
  if (c.getWantsKeyboardFocus()) return true;                       // commande (AX-03 : toute commande prend le focus)
  return legacyTip(c).isNotEmpty();
}

// identifiant interne dans un texte : jeton à point (« wt.x », « ui.bar.peak ») qui est un StableID ou une référence ui.*
bool holdsInternalId(const juce::String& t, std::string& which) {
  static const std::set<std::string> ids = [] {
    std::set<std::string> v;
    for (int i = 0; i < kNumParams; ++i) v.insert(paramSpec(static_cast<ParamId>(i)).stableId);
    return v;
  }();
  static const std::regex tok("[A-Za-z0-9_]+(\\.[A-Za-z0-9_]+)+");
  const std::string s = t.toStdString();
  for (auto it = std::sregex_iterator(s.begin(), s.end(), tok); it != std::sregex_iterator(); ++it) {
    const auto w = it->str();
    if (ids.count(w) != 0 || w.rfind("ui.", 0) == 0) {
      which = w;
      return true;
    }
  }
  return false;
}

}  // namespace

// relevé de la couverture (mise au point, aucun critère) : SBD_R2P_PROBE=<fichier TSV>
void probeR2P(const char* path) {
  PRig rig;
  if (!rig.ok()) return;
  std::ofstream f(path);
  f << "contexte\tclasse\tinfobulle actuelle\tbulle (fr)\n";
  for (const auto& cx : scopeContexts(*rig.m)) {
    rig.go(cx.space, cx.tab);
    std::set<std::string> seen;
    for (const auto& pr : probesOf(*rig.m)) {
      if (!pr.spot && !needsBubble(*pr.c)) continue;
      const auto fr = help::plainText(help::bubbleFor(rig.m->context(), *pr.c, pr.at, help::Lang::Fr));
      const auto leg = legacyTip(*pr.c).replaceCharacters("\n\t", "  ");
      const auto line = cx.name + "\t" + classOf(*pr.c) + "\t" + leg.substring(0, 90).toStdString() + "\t" + fr.replace("\n", " | ").toStdString();
      if (seen.insert(line).second) f << line << "\n";
    }
  }
}

// R2-S (phase S-4) : parcours d'ENGINEERING et de l'INSPECTOR : une affectation MIDI (CC 20 -> WT X) et une liaison de
// modulation (LFO1 -> WT X) ; les six pages, la vue TABLE des trois outils réseau, une liaison choisie (cartes) ;
// l'INSPECTOR d'un réglage modulé. `fn` reçoit chaque état montré (nom, racine à sonder).
void engScope(PRig& rig, const std::function<void(const std::string&, juce::Component&)>& fn) {
  rig.p->setMidiLearnTarget(idx(ParamId::WtX));
  {
    juce::AudioBuffer<float> buf(2, 256);
    buf.clear();
    juce::MidiBuffer mb;
    mb.addEvent(juce::MidiMessage::controllerEvent(1, 20, 64), 0);
    rig.p->processBlock(buf, mb);
    rig.p->serviceMessageThread();
  }
  if (modLinkedId(rig.p->currentMod(), ModSource::Lfo1, ParamId::WtX) == 0) {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.3f;
    rig.p->modAdd(r);
  }
  rig.m->refreshNow();
  for (const int t : {0, 1, 2, 3, 4, 6}) {
    rig.go(2, t);
    rig.m->refreshLayout();
    walkP(*rig.m->currentView(), [&rig, t](juce::Component& c) {
      if (auto* nt = dynamic_cast<NetworkTool*>(&c); nt != nullptr && t < 2 && c.isShowing()) {
        for (int k = 0; k < 64; ++k)
          if (nt->hostLinkPresent(k)) {
            nt->hostSelectLink(k, false);
            break;
          }
      }
      if (auto* mt = dynamic_cast<MatrixToolApi*>(&c); mt != nullptr && t == 2 && c.isShowing() && !rig.p->currentMod().routes.empty())
        mt->selectLink(rig.p->currentMod().routes.front().id, false);
    });
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    rig.m->refreshLayout();
    fn(("ENGINEERING / " + rig.m->contextName(2, t, 0).fromLastOccurrenceOf("ENGINEERING / ", false, false)).toStdString(), *rig.m->currentView());
    if (t < 3) {  // vue TABLE des outils réseau
      rig.m->showSubContext(2, t, 1);
      rig.m->refreshLayout();
      for (int k = 0; k < 4; ++k) rig.m->refreshNow();
      rig.m->refreshLayout();
      fn(("ENGINEERING / " + rig.m->contextName(2, t, 1).fromLastOccurrenceOf("ENGINEERING / ", false, false)).toStdString(), *rig.m->currentView());
      rig.m->showSubContext(2, t, 0);
    }
  }
  rig.go(0, 0);
  rig.m->setInspectorOpen(true);
  rig.m->refreshLayout();
  rig.m->inspector().show(ParamId::WtX);
  rig.m->refreshNow();
  fn("INSPECTOR", rig.m->inspector());
  rig.m->setInspectorOpen(false);
  rig.m->refreshLayout();
  rig.p->clearMidiLearn(20);  // l'affectation est une préférence de l'ordinateur : retirée après le parcours
}

// R2-S (phase S-4) : relevé des commandes d'ENGINEERING et de l'INSPECTOR (mise au point, aucun critère) :
// SBD_R2P_PROBE_ENG=<fichier TSV> ; une ligne par commande : contexte, classe, identifiant, texte, réglage lié, infobulle
// actuelle, bulle (fr) si elle existe déjà
void probeR2PEng(const char* path) {
  PRig rig;
  if (!rig.ok()) return;
  std::ofstream f(path);
  f << "contexte\tclasse\tidentifiant\ttexte\treglage\tinfobulle actuelle\tbulle (fr)\n";
  auto dump = [&](const std::string& ctxName, juce::Component& root) {
    std::set<std::string> seen;
    for (const auto& pr : probesOf(root)) {
      if (!pr.spot && !needsBubble(*pr.c)) continue;
      juce::String text;
      if (auto* b = dynamic_cast<juce::Button*>(pr.c)) text = b->getButtonText();
      else if (auto* cb = dynamic_cast<juce::ComboBox*>(pr.c)) text = "[" + cb->getText() + "] " + cb->getTitle();
      else if (auto* lb = dynamic_cast<juce::Label*>(pr.c)) text = lb->getText();
      else if (auto* te = dynamic_cast<juce::TextEditor*>(pr.c)) text = "{" + te->getTextToShowWhenEmpty() + "}";
      else if (auto* ts = dynamic_cast<TabStrip*>(pr.c)) {
        for (int k = 0; k < ts->count(); ++k)
          if (ts->tabBox(k).contains(pr.at.toFloat())) text = ts->name(k);
      }
      if (text.isEmpty()) text = pr.c->getTitle();
      juce::String reg;
      if (auto* bc = dynamic_cast<BoundControl*>(pr.c); bc != nullptr && bc->boundId() != ParamId::Count) reg = paramSpec(bc->boundId()).stableId;
      const auto fr = help::plainText(help::bubbleFor(rig.m->context(), *pr.c, pr.at, help::Lang::Fr));
      const auto clean = [](juce::String x) { return x.replaceCharacters("\n\t", "  "); };
      const auto line = ctxName + "\t" + classOf(*pr.c) + "\t" + pr.c->getComponentID().toStdString() + "\t" + clean(text).substring(0, 60).toStdString() + "\t" +
                        reg.toStdString() + "\t" + clean(legacyTip(*pr.c)).substring(0, 120).toStdString() + "\t" + fr.replace("\n", " | ").substring(0, 160).toStdString();
      if (seen.insert(line).second) f << line << "\n";
    }
  };
  engScope(rig, dump);
}

namespace {

std::string firstOf(const std::vector<std::string>& v, size_t n = 3) {
  std::string s;
  for (size_t k = 0; k < v.size() && k < n; ++k) s += (k ? " ; " : "") + v[k];
  return s.empty() ? std::string() : " (" + s + (v.size() > n ? " ; …" : "") + ")";
}

// une ligne CSV « ; » avec champs entre guillemets (« "" » pour un guillemet), comme l'écrit tools/r2p_gen_texts.py
std::vector<juce::String> csvRow(const juce::String& line) {
  std::vector<juce::String> out;
  juce::String cur;
  bool q = false;
  for (int i = 0; i < line.length(); ++i) {
    const auto c = line[i];
    if (q) {
      if (c == '"' && i + 1 < line.length() && line[i + 1] == '"') cur << '"', ++i;
      else if (c == '"') q = false;
      else cur << juce::String::charToString(c);
    } else if (c == '"') q = true;
    else if (c == ';') out.push_back(cur), cur.clear();
    else cur << juce::String::charToString(c);
  }
  out.push_back(cur);
  return out;
}

// famille du CSV -> ligne des gestes (pire cas pour la mise en page : la ligne la plus longue de la famille)
help::Gest gestOfFamily(const juce::String& f) {
  using G = help::Gest;
  static const std::map<juce::String, G> m{{juce::String::fromUTF8("NEXUS Micro"), G::Knob},
                                           {juce::String::fromUTF8("MICRO CHOICE"), G::Choice},
                                           {juce::String::fromUTF8("SÉLECTEUR"), G::Choice},
                                           {juce::String::fromUTF8("INTERRUPTEUR"), G::Switch},
                                           {juce::String::fromUTF8("BOUTON D'ACTION"), G::Action},
                                           {juce::String::fromUTF8("LISTE"), G::BankList},
                                           {juce::String::fromUTF8("LISTE (action)"), G::TopologyList},
                                           {juce::String::fromUTF8("POIGNÉE"), G::Grip},
                                           {juce::String::fromUTF8("POIGNÉE DE COURBE"), G::CurveHandle},
                                           {juce::String::fromUTF8("ÉCRAN D'ENVELOPPE"), G::EnvScreen},
                                           {juce::String::fromUTF8("ÉCRAN DE LFO"), G::LfoScreen},
                                           {juce::String::fromUTF8("CELLULE DE MATRICE"), G::MxAmount},
                                           {juce::String::fromUTF8("ONGLET"), G::Tabs},
                                           {juce::String::fromUTF8("AFFICHEUR"), G::Peak},
                                           {juce::String::fromUTF8("PAVÉ XY"), G::XyPad},
                                           {juce::String::fromUTF8("CASE INACTIVE"), G::None},
                                           {juce::String::fromUTF8("NOM DE MACRO"), G::MacroName},
                                           {juce::String::fromUTF8("SCHÉMA"), G::Flow},
                                           {juce::String::fromUTF8("ÉCRAN TOURNANT"), G::Rotate},
                                           {juce::String::fromUTF8("PAVÉ CROSS"), G::CrossPad},
                                           {juce::String::fromUTF8("ÉCRAN"), G::None},
                                           {juce::String::fromUTF8("SÉLECTEUR À SEGMENTS"), G::Modes}};
  const auto it = m.find(f);
  return it == m.end() ? G::Knob : it->second;
}

// exclusions du périmètre (décisions du propriétaire) : conteneurs de défilement ; réseaux (étiquettes au survol validées
// avec O-3). R2-S (phase S-4) : les onglets et les sections d'ENGINEERING ne sont plus exclus
juce::String excludedWhy(juce::Component& c) {
  if (dynamic_cast<juce::Viewport*>(&c) != nullptr) return "defilement";
  const auto cls = classOf(c);
  if (cls == "sbd::ui::NeuralView" || cls == "sbd::ui::NetworkView") return "reseau (etiquettes au survol, O-3)";
  return {};
}

ContinuousControl* knobOf(juce::Component& root, ParamId id) {
  ContinuousControl* f = nullptr;
  walkP(root, [&f, id](juce::Component& c) {
    if (auto* k = dynamic_cast<ContinuousControl*>(&c); k != nullptr && f == nullptr && k->boundId() == id && k->isShowing()) f = k;
  });
  return f;
}

template <class T>
T* firstShowingP(juce::Component& root, const std::function<bool(T&)>& pred = {}) {
  T* f = nullptr;
  walkP(root, [&f, &pred](juce::Component& c) {
    if (auto* x = dynamic_cast<T*>(&c); x != nullptr && f == nullptr && c.isShowing() && !c.getBounds().isEmpty() && (!pred || pred(*x))) f = x;
  });
  return f;
}

juce::Component* byId(juce::Component& root, const juce::String& id) {
  juce::Component* f = nullptr;
  walkP(root, [&f, &id](juce::Component& c) {
    if (f == nullptr && c.getComponentID() == id) f = &c;
  });
  return f;
}

}  // namespace

// T2 : contrôle séparé de ui.mx.source, sans dépendance aux écarts antérieurs du catalogue.
static bool tensorHelpText() {
  const auto* t = help::find("ui.mx.source");
  if (!t) return false;
  const auto fr = juce::String::fromUTF8("Les sources de modulation comprennent le MIDI, les enveloppes, les LFO, les signaux aléatoires, le chaos, les macros, les suiveurs, les enveloppes Y2 et TENSOR A à D.");
  const juce::String en = "Modulation sources include MIDI, envelopes, LFOs, random signals, chaos, macros, followers, Y2 envelopes and TENSOR A to D.";
  if (juce::String::fromUTF8(t->phraseFr) != fr || juce::String::fromUTF8(t->phraseEn) != en) return false;
  juce::StringArray lines;
  juce::File::getCurrentWorkingDirectory().getChildFile("docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv").readLines(lines);
  int matches = 0;
  for (const auto& line : lines) {
    const auto r = csvRow(line);
    if (r.size() < 10 || r[0] != "ui.mx.source") continue;
    if (r[5] != juce::String::fromUTF8(t->nameFr) || r[6] != fr || r[7] != juce::String::fromUTF8(t->nameEn) ||
        r[8] != en || !r[9].startsWith(juce::String::fromUTF8("validé"))) return false;
    ++matches;
  }
  PRig rig;
  if (matches != 1 || !rig.ok()) return false;
  ModRoute route;
  route.dest = ParamId::WtX;
  route.depth = 0.25f;
  route.source = ModSource::TensorA;
  route.via = ModSource::TensorD;
  if (!rig.p->modAdd(route).ok) return false;
  const int matrix = sbd::testsupport::soundTab(*rig.m, "MATRIX");
  if (matrix < 0) return false;
  rig.go(1, matrix);
  auto* page = firstShowingP<MatrixPage>(*rig.m);
  if (!page) return false;
  for (int i = 0; i < 4; ++i) rig.m->refreshNow();
  page->refresh();
  if (page->rowCount() != 1) return false;
  for (auto lang : {help::Lang::Fr, help::Lang::En})
    for (int col : {1, 6, 0}) {
      auto& table = page->tableComponent();
      const auto at = page->cellBounds(col == 0 ? 1 : 0, col).getCentre();
      const auto bubble = help::bubbleFor(rig.m->context(), table, at, lang);
      const auto* text = help::find(col == 0 ? "ui.mx.add" : col == 6 ? "ui.mx.via" : "ui.mx.source");
      if (!text || !help::isComposed(bubble) || help::lines(bubble).phrase != juce::String::fromUTF8(lang == help::Lang::Fr ? text->phraseFr : text->phraseEn))
        return false;
    }
  return true;
}

// ---- RP-TXT-01 : chaque commande visible a sa bulle dans les deux langues ; aucun identifiant interne, aucun nom de l'hôte
// non traduit ; la table compilée est celle des lignes validées du CSV
void testR2PText() {
  // (a) table compilée = lignes validées de R2P-TEXTES.csv (identité des quatre textes)
  int rows = 0, valid = 0, mismatch = 0, internal = 0;
  std::vector<std::string> bad;
  const auto csv = juce::File::getCurrentWorkingDirectory().getChildFile("docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv");
  juce::StringArray lines;
  csv.readLines(lines);
  for (int i = 1; i < lines.size(); ++i) {
    if (lines[i].trim().isEmpty()) continue;
    const auto r = csvRow(lines[i]);
    if (r.size() < 10) continue;
    ++rows;
    if (!r[9].startsWith(juce::String::fromUTF8("validé"))) continue;
    ++valid;
    const auto* t = help::find(r[0]);
    if (t == nullptr || juce::String::fromUTF8(t->nameFr) != r[5] || juce::String::fromUTF8(t->phraseFr) != r[6] || juce::String::fromUTF8(t->nameEn) != r[7] ||
        juce::String::fromUTF8(t->phraseEn) != r[8]) {
      ++mismatch;
      bad.push_back(("table " + r[0]).toStdString());
    }
    std::string w;
    for (int k = 5; k <= 8; ++k)
      if (holdsInternalId(r[static_cast<size_t>(k)], w)) ++internal, bad.push_back("identifiant " + w + " dans " + r[0].toStdString());
  }
  const char* additional[][5]{
    {"flt.wt.vowel","Voyelle du filtre WT","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","WT filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
    {"flt.wt.shift","Décalage des formants WT","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","WT formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."},
    {"flt.fm.vowel","Voyelle du filtre FM","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","FM filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
    {"flt.fm.shift","Décalage des formants FM","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","FM formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."},
    {"flt.gl.vowel","Voyelle du filtre GLOBAL","Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son.","GLOBAL filter vowel","Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."},
    {"flt.gl.shift","Décalage des formants GLOBAL","Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée.","GLOBAL formant shift","Move all three resonances together. At +12 their frequencies double while the played note stays the same."}
  };
  int added=0;
  for(const auto& row:additional) {
    auto* entry=help::find(row[0]);
    if(entry && std::string(entry->family)=="NEXUS Micro" && std::string(entry->nameFr)==row[1] &&
       std::string(entry->phraseFr)==row[2] && std::string(entry->nameEn)==row[3] && std::string(entry->phraseEn)==row[4]) ++added;
  }
  tk::info("RP-TXT-01 Formant %d/6, table historique %d",added,int(help::texts().size())-6);
  const bool tableOk = added==6 && help::texts().size()==1303 && rows > 800 && valid == 1109 + 135 + 17 && valid == static_cast<int>(help::texts().size())-6 && mismatch == 0 && internal == 0;
  // (b) les réglages du registre ont tous un texte
  int noText = 0;
  for (int i = 0; i < kNumParams; ++i)
    if (help::find(paramSpec(static_cast<ParamId>(i)).stableId) == nullptr) ++noText, bad.push_back(std::string("sans texte ") + paramSpec(static_cast<ParamId>(i)).stableId);
  // (c) relevé de l'interface : PERFORMANCE, SOUND DESIGN (une liaison dans la matrice : ses cellules sont sondées),
  // VOICE / TUNING, barre du haut ; chaque commande montre sa bulle composée en français et en anglais, traduite
  PRig rig;
  int probed = 0, covered = 0, uncovered = 0, notTranslated = 0, idInBubble = 0;
  int enabledProbes = 0, enabledCovered = 0;
  std::array<int,3> wtTitles{}, fmTitles{};
  int previews = 0;
  int tensorProbes = 0, tensorCovered = 0, commonProbes = 0, commonCovered = 0;
  std::set<std::string> excluded, holes;
  if (rig.ok()) {
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = ParamId::WtX;
    r.depth = 0.3f;
    rig.p->modAdd(r);
    rig.m->refreshNow();
    auto probeAll = [&](const std::string& name, juce::Component& root) {
      for (const auto& pr : probesOf(root)) {
        if (!pr.spot && !needsBubble(*pr.c)) continue;
        if (const auto why = excludedWhy(*pr.c); why.isNotEmpty()) {
          excluded.insert(why.toStdString());
          continue;
        }
        ++probed;
        const auto* strip = dynamic_cast<TabStrip*>(pr.c);
        const bool fourth = strip && strip->getParentComponent() == &rig.m->barComponent() &&
                            strip->count() == 4 && strip->tabBox(3).contains(pr.at.toFloat());
        const bool tensor = fourth || dynamic_cast<TensorView*>(pr.c) || pr.c->findParentComponentOfClass<TensorView>();
        const bool common = !tensor && rig.m->space() == 3;
        const auto* key = dynamic_cast<TensorKeys*>(pr.c);
        const bool enabled = tensor && key && key->boundId() == ParamId::TensorEnabled;
        enabledProbes += enabled;
        tensorProbes += tensor;
        commonProbes += common;
        const auto fr = help::bubbleFor(rig.m->context(), *pr.c, pr.at, help::Lang::Fr), en = help::bubbleFor(rig.m->context(), *pr.c, pr.at, help::Lang::En);
        if (fr.isEmpty() || en.isEmpty()) {
          ++uncovered;
          holes.insert(name + " : " + classOf(*pr.c) + " " + legacyTip(*pr.c).substring(0, 40).toStdString());
          continue;
        }
        ++covered;
        enabledCovered += enabled;
        tensorCovered += tensor;
        commonCovered += common;
        if (auto* panel = dynamic_cast<FmInteractionPanel*>(pr.c->getParentComponent());
            panel && pr.c == &panel->previewComponent() && help::tagged(*pr.c)) ++previews;
        const auto lf = help::lines(fr), le = help::lines(en);
        const bool fmTabs = strip && strip->getComponentID() == "u1.fm.tabs";
        if (fmTabs || (strip && strip->getComponentID() == "u1.wt.tabs")) {
          // A2 : titres inchangés dans les deux langues, seule ligne traduite = geste.
          const char* wt[] = {"TABLE & POSITION", "TRANSFORM", "TUNE & LEVEL"};
          const char* fm[] = {"NETWORK", "TUNING & SOURCE", "PLAY & MIX"};
          const auto* titles = fmTabs ? fm : wt;
          int index = -1;
          for (int k = 0; k < strip->count(); ++k)
            if (strip->tabBox(k).contains(pr.at.toFloat())) index = k;
          if (index >= 0 && index < 3 && lf.name == titles[index] && le.name == titles[index] &&
              lf.phrase.isEmpty() && le.phrase.isEmpty() &&
              lf.gestures == juce::String::fromUTF8("Clic : ouvrir · Flèches gauche / droite : onglet voisin") &&
              le.gestures == juce::String::fromUTF8("Click: open · Left / Right arrows: next tab"))
            ++(fmTabs ? fmTitles : wtTitles)[static_cast<size_t>(index)];
          else ++notTranslated, holes.insert(name + " : sous-onglet local " + lf.name.toStdString());
        } else if (lf.phrase == le.phrase || lf.name.isEmpty() || le.name.isEmpty()) ++notTranslated, holes.insert(name + " : non traduit " + lf.name.toStdString());
        std::string w;
        if (holdsInternalId(help::plainText(fr), w) || holdsInternalId(help::plainText(en), w)) ++idInBubble, holes.insert(name + " : identifiant " + w);
      }
    };
    for (const auto& cx : scopeContexts(*rig.m)) {
      rig.go(cx.space, cx.tab);
      if (cx.space==1 && cx.tab<=2) { rig.m->showSubContext(1,cx.tab,cx.sub); rig.m->refreshLayout(); rig.m->refreshNow(); }
      if (cx.space == 3) {
        auto* v = firstShowingP<TensorView>(*rig.m);
        if (!v) { ++uncovered; holes.insert("TENSOR absent"); continue; }
        rig.m->showSubContext(3, 0, cx.sub);
        const juce::KeyPress activate(juce::KeyPress::returnKey);
        if (!v->readout().help) v->button(TensorCommand::Help).keyPressed(activate);
        if (v->tracks().selected() != cx.sub || !v->readout().help) ++uncovered;
        using Zone = TensorCompose::Zone;
        v->compose().control(Zone::Random).keyPressed(activate);
        probeAll(cx.name + " / RANDOM", *rig.m);
        v->compose().control(Zone::Alter).keyPressed(activate);
        if (!v->compose().altering()) ++uncovered;
      }
      probeAll(cx.name, *rig.m);
    }
    // R2-S (phase S-4, textes validés par le propriétaire) : reste d'ENGINEERING et INSPECTOR, même exigence
    engScope(rig, probeAll);
  }
  for (const auto& h : holes) bad.push_back(h);
  std::string ex;
  for (const auto& e : excluded) ex += (ex.empty() ? "" : ", ") + e;
  tk::info("RP-TXT-01 : bulles FR et EN historiques %d/%d, TENSOR et quatrieme onglet %d/%d, commandes communes revisitees %d/%d",
           covered - tensorCovered - commonCovered, probed - tensorProbes - commonProbes, tensorCovered, tensorProbes, commonCovered, commonProbes);
  tk::info("RP-TXT-01 : TENSOR On/Off %d/%d bulles FR et EN", enabledCovered, enabledProbes);
  const bool enabledOk = enabledProbes == 8 && enabledCovered == 8;
  TK_CHECK(enabledOk);
  const bool tabsOk = fmTitles == std::array<int,3>{3,3,3} && wtTitles == std::array<int, 3>{3, 3, 3};
  tk::info("RP-TXT-01 : titres et gestes WAVETABLE FR et EN %d/%d/%d", wtTitles[0], wtTitles[1], wtTitles[2]);
  TK_CHECK(tabsOk);
  const bool ok = tabsOk && tensorHelpText() && rig.ok() && tableOk && kNumParams == 788 && noText == 0 && enabledOk &&
                  previews == 1 && probed - enabledProbes == 2167 + 4 * (20 + 6) + 6 * 6 + 1 + 2 * (20 + 6) + 3 * 6 + 4 + 4 + 1 - 34 && uncovered == 0 && notTranslated == 0 && idInBubble == 0;
  TK_CHECK(ok);
  tk::result("RP-TXT-01", ok,
             "table : %d lignes du CSV, %d validees = %d textes compiles, ecarts %d, identifiants internes %d ; registre sans texte %d / %d ; interface : %d "
             "commandes sondees (PERFORMANCE, SOUND DESIGN, ENGINEERING, TENSOR, INSPECTOR, barre), bulle FR et EN %d, sans bulle %d, non traduites %d, identifiant interne %d ; "
             "hors perimetre : %s%s",
             rows, valid, static_cast<int>(help::texts().size()), mismatch, internal, noText, kNumParams, probed, covered, uncovered, notTranslated, idInBubble, ex.c_str(),
             firstOf(bad).c_str());
}

// ---- RP-FIT-01 : aucune bulle coupée (bornes = mise en page, rendu réel sans encre hors de la bulle) ; largeur tenue
static bool checkBubbleFit(bool sourceOnly) {
  SymbioticLook look;
  const juce::Rectangle<int> huge(0, 0, 4000, 4000);
  int bubbles = 0, boundsBad = 0, cut = 0, wide = 0, maxLines = 0;
  std::string first, worst;
  const auto ink = [](const juce::Image& img, int w) {
    const auto bg = tok::carbon;
    for (int y = img.getHeight() - 4; y >= 3; --y)
      for (int x = 4; x < w - 4; ++x) {
        const auto c = img.getPixelAt(x, y);
        if (std::abs(static_cast<int>(c.getRed()) - bg.getRed()) + std::abs(static_cast<int>(c.getGreen()) - bg.getGreen()) + std::abs(static_cast<int>(c.getBlue()) - bg.getBlue()) > 60)
          return y;
      }
    return -1;
  };
  int formantBubbles=0;
  int sourceBubbles = 0, tensorBubbles = 0, enabledBubbles = 0, wtBubbles = 0, fmBubbles = 0, crossBubbles = 0, processBubbles = 0, modBubbles = 0, mxBubbles = 0;
  for (const auto& t : help::texts()) {
    const bool source = juce::String(t.ref) == "ui.mx.source";
    const bool t5 = juce::String(t.ref).startsWith("ui.t5.") || juce::String(t.ref) == "ui.bar.tab.tensor";
    const bool enabled = juce::String(t.ref) == "tensor.enabled";
    if (sourceOnly && !source) continue;
    for (auto lang : {help::Lang::Fr, help::Lang::En})
      for (int variant = 0; variant < 2; ++variant) {
        help::Spot s;
        s.ref = t.ref;
        if (!t5) s.caption = "CAPTION";
        if (variant == 0) {
          s.gest = gestOfFamily(juce::String::fromUTF8(t.family));
          if (t5) {
            const auto family = juce::String::fromUTF8(t.family);
            s.gest = family == "ONGLET" ? help::Gest::Tabs : family == "TENSOR MICRO" ? help::Gest::TensorMicro :
                     family == "TENSOR ACTION" ? help::Gest::TensorAction : family == "TENSOR TRAIT" ? help::Gest::TensorStroke :
                     help::Gest::None;
          }
        } else {  // pire cas : ligne de gestes la plus longue, bouton modulé, deux lignes d'état
          s.gest = help::Gest::Knob;
          s.modulated = true;
          s.states = {help::inactiveLine("no route: depth kept, no effect", lang), help::learnLine(127, lang)};
        }
        const auto tip = help::compose(s, lang);
        if (tip.isEmpty()) continue;
        ++bubbles;
        ParamId param;
        if(findParam(t.ref,param) && isFormantParam(param)) ++formantBubbles;
        const auto b = look.getTooltipBounds(tip, {2000, 2000}, huge);
        const auto tl = SymbioticLook::tooltipLayout(tip);
        if (b.getWidth() != static_cast<int>(std::ceil(tl.getWidth())) + 2 * SymbioticLook::kTooltipPadX ||
            b.getHeight() != static_cast<int>(std::ceil(tl.getHeight())) + 2 * SymbioticLook::kTooltipPadY)
          ++boundsBad;
        if (source) ++sourceBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.wt.")) ++wtBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.fm.")) ++fmBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.cross.")) ++crossBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.process.")) ++processBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.mod.")) ++modBubbles;
        if (juce::String(t.ref).startsWith("ui.u1.mx.")) ++mxBubbles;
        if (t5) ++tensorBubbles;
        if (enabled) ++enabledBubbles;
        if (tl.getWidth() > (source || t5 || enabled ? 360.0f : SymbioticLook::kTooltipTextMaxW + 0.5f)) ++wide;
        if (tl.getNumLines() > maxLines) maxLines = tl.getNumLines(), worst = t.ref;
        juce::Image img(juce::Image::ARGB, b.getWidth(), b.getHeight() + 60, true);
        {
          juce::Graphics g(img);
          look.drawTooltip(g, tip, b.getWidth(), b.getHeight() + 60);
        }
        const int last = ink(img, b.getWidth());
        if (last < 0 || last > b.getHeight() - 2) {
          ++cut;
          if (first.empty()) first = t.ref;
        }
      }
  }
  const bool ok = sourceBubbles == 4 && SymbioticLook::kTooltipTextMaxW == 360.0f &&
                  boundsBad == 0 && cut == 0 && wide == 0 &&
                  (sourceOnly || (formantBubbles==24 && bubbles - formantBubbles - tensorBubbles - enabledBubbles - wtBubbles - fmBubbles - crossBubbles - processBubbles - modBubbles - mxBubbles == 3916 && tensorBubbles == 95 * 4 &&
                                  enabledBubbles == 4 && wtBubbles == 34 * 4 && fmBubbles == 135 * 4 && crossBubbles == 17 * 4 && processBubbles == 10 * 4 && modBubbles == 12 * 4 && mxBubbles == 14 * 4 && bubbles == 4300 + 24 + 14 * 4 + 12 * 4 + 34 * 4 + 135 * 4 + 17 * 4 + 10 * 4));
  if (sourceOnly) return ok;
  TK_CHECK(ok);
  tk::result("RP-FIT-01", ok,
             "%d bulles composees (%d textes x FR / EN x ligne de la famille et pire cas : bouton module, deux lignes d'etat) : bornes differentes de la mise "
             "en page %d, texte rendu hors de la bulle %d%s, largeur au-dela de %.0f px %d ; plus haute : %d lignes (%s)",
             bubbles, static_cast<int>(help::texts().size()), boundsBad, cut, first.empty() ? "" : (" (premier : " + first + ")").c_str(), static_cast<double>(SymbioticLook::kTooltipTextMaxW), wide, maxLines,
             worst.c_str());
  return ok;
}

void testR2PFit() { checkBubbleFit(false); }

bool testTensorHelp() {
  const bool text = tensorHelpText();
  const bool fit = checkBubbleFit(true);
  tk::info("T2-UI-01 RP-TXT-01=%d RP-FIT-01=%d (FR/EN, famille et pire cas)", text, fit);
  return text && fit;
}

// ---- RP-LANG-01 : la langue choisie (installateur ou ENGINEERING) s'applique à toutes les bulles des éditeurs ouverts ;
// sans préférence, anglais ; un preset ou un projet ne la change jamais
void testR2PLang() {
  const auto file = juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("sbd_test_help_language.txt");
  file.deleteFile();
  help::Prefs::setPathOverride(file.getFullPathName().toStdString());
  help::TooltipWindow::setForegroundCheck([] { return true; });  // banc : aucune fenêtre au premier plan
  std::vector<std::string> bad;
  const auto check = [&bad](bool c, const char* what) {
    if (!c) bad.push_back(what);
  };
  const auto tipOf = [](MainEditor& m, juce::Component& c) {
    for (auto* ch : m.getChildren())
      if (auto* w = dynamic_cast<help::TooltipWindow*>(ch)) return w->getTipFor(c);
    return juce::String();
  };
  {
    PRig a, b;
    check(a.ok() && b.ok(), "editeurs indisponibles");
    if (a.ok() && b.ok()) {
      auto* ka = knobOf(*a.m, ParamId::WtX);
      auto* kb = knobOf(*b.m, ParamId::WtX);
      check(ka != nullptr && kb != nullptr, "WT X introuvable");
      if (ka != nullptr && kb != nullptr) {
        const auto* t = help::find("wt.x");
        // (a) sans préférence : anglais, par la vraie fenêtre des bulles de l'éditeur
        check(help::Prefs::language() == help::Lang::En, "(a) langue sans fichier");
        check(help::lines(tipOf(*a.m, *ka)).phrase == juce::String::fromUTF8(t->phraseEn), "(a) bulle anglaise sans preference");
        // (b) ENGINEERING › DIAGNOSTICS de l'éditeur B : Français, toutes les bulles des éditeurs ouverts suivent
        b.go(2, 8);
        auto* sel = dynamic_cast<juce::ComboBox*>(byId(*b.m, "action:eng.diag.help_language"));
        check(sel != nullptr && sel->isShowing(), "(b) selecteur HELP LANGUAGE absent de DIAGNOSTICS");
        if (sel != nullptr) sel->setSelectedId(2, juce::sendNotificationSync);
        check(help::Prefs::language() == help::Lang::Fr, "(b) langue apres le choix");
        check(file.loadFileAsString().contains("language fr"), "(b) fichier de preference");
        check(help::lines(tipOf(*a.m, *ka)).phrase == juce::String::fromUTF8(t->phraseFr), "(b) bulle de l'editeur A en francais");
        b.go(0, 0);
        check(help::lines(tipOf(*b.m, *kb)).phrase == juce::String::fromUTF8(t->phraseFr), "(b) bulle de l'editeur B en francais");
        // (c) un état (projet) ou un preset ne porte pas la langue et ne la change pas
        juce::MemoryBlock st;
        a.p->getStateInformation(st);
        const auto raw = st.toString();
        check(!raw.contains("help_language") && !raw.contains("language fr"), "(c) la langue est dans l'etat");
        b.p->setStateInformation(st.getData(), static_cast<int>(st.getSize()));
        b.m->refreshNow();
        check(help::Prefs::language() == help::Lang::Fr, "(c) etat recharge : langue changee");
        check(help::lines(tipOf(*b.m, *kb)).phrase == juce::String::fromUTF8(t->phraseFr), "(c) bulle apres rechargement de l'etat");
        const auto presets = a.p->presets();
        if (!presets.empty()) a.p->loadPreset(presets.front());
        a.m->refreshNow();
        check(help::Prefs::language() == help::Lang::Fr, "(c) preset charge : langue changee");
        // le sélecteur d'un autre éditeur montre la préférence courante
        a.go(2, 8);
        auto* selA = dynamic_cast<juce::ComboBox*>(byId(*a.m, "action:eng.diag.help_language"));
        check(selA != nullptr && selA->getSelectedId() == 2, "(b) selecteur de l'editeur A");
      }
    }
  }
  // (d) fichier écrit par l'installateur (même forme) relu à l'ouverture d'un éditeur ; contenu invalide : anglais
  file.replaceWithText("# ecrit par l'installateur\nlanguage en\n");
  { PRig c; }
  check(help::Prefs::language() == help::Lang::En, "(d) fichier de l'installateur (en)");
  file.replaceWithText("language fr\n");
  { PRig c; }
  check(help::Prefs::language() == help::Lang::Fr, "(d) fichier de l'installateur (fr)");
  file.replaceWithText("langue = francais\n");
  help::Prefs::reload();
  check(help::Prefs::language() == help::Lang::En, "(d) contenu invalide");
  file.deleteFile();
  help::Prefs::reload();
  check(help::Prefs::language() == help::Lang::En, "(a) fichier supprime");
  const bool sibling = juce::File(help::Prefs::defaultPath()).getParentDirectory() == juce::File(DisplayPrefs::defaultPath()).getParentDirectory() &&
                       juce::File(help::Prefs::defaultPath()).getFileName() == "help_language.txt";
  check(sibling, "(d) emplacement : a cote de display.txt");
  help::TooltipWindow::setForegroundCheck({});
  const bool ok = bad.empty();
  TK_CHECK(ok);
  tk::result("RP-LANG-01", ok,
             "sans preference : anglais ; HELP LANGUAGE (DIAGNOSTICS) d'un editeur -> bulles des deux editeurs ouverts en francais, fichier ecrit ; etat recharge "
             "et preset charge : langue inchangee, absente de l'etat ; fichier de l'installateur relu (en, fr), contenu invalide : anglais ; fichier %s%s",
             help::Prefs::defaultPath().c_str(), firstOf(bad, 4).c_str());
}

namespace {

struct GestLog {
  int measured = 0;
  std::vector<std::string> bad;
  std::set<std::string> families;
  void ok(const char* family, bool c, const std::string& what) {
    ++measured;
    families.insert(family);
    if (!c) bad.push_back(std::string(family) + " : " + what);
  }
};

juce::KeyPress keyP(int code, int mods = 0) { return juce::KeyPress(code, juce::ModifierKeys(mods), 0); }
bool menuWasOpen() { return juce::PopupMenu::dismissAllActiveMenus(); }

int soundTabNamed(MainEditor& m, const char* n) { return sbd::testsupport::soundTab(m, n); }

juce::Component* taggedAs(juce::Component& root, const char* ref) {
  juce::Component* f = nullptr;
  walkP(root, [&f, ref](juce::Component& c) {
    if (f == nullptr && c.getProperties()["sbdHelpRef"].toString() == ref) f = &c;
  });
  return f;
}

template <class T>
bool hasShowingChild(juce::Component& c) {
  bool f = false;
  walkP(c, [&f, &c](juce::Component& x) {
    if (&x != &c && dynamic_cast<T*>(&x) != nullptr && x.isVisible()) f = true;
  });
  return f;
}

}  // namespace

// ---- RP-GEST-01 : chaque élément de chaque ligne de gestes correspond au comportement réel, mesuré par le dispatch de JUCE
// (glisser, Maj, molette, double-clic, clic droit, clavier) sur les commandes de l'éditeur
void testR2PGestures() {
  GestLog g;
  PRig rig;
  if (!rig.ok()) {
    tk::result("RP-GEST-01", false, "editeur indisponible");
    return;
  }
  using P = ParamId;
  const auto near = [](float a, float b) { return std::abs(a - b) < 1e-4f; };
  // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off doivent
  // etre dans cette position avec impossibilite de tourner le potard ») : les gestes du bouton rotatif se mesurent sur WT X,
  // OFF avec la table Saw par defaut ; ils se font sur la table Harmonic (axes X et Y disponibles). Critere inchange.
  TK_CHECK(rig.p->setBank("factory:harmonic"));
  // ---------------------------------------------------------------------------- bouton rotatif (PERFORMANCE, WT X)
  rig.go(0, 0);
  if (auto* k = knobOf(*rig.m, P::WtX)) {
    const auto c = k->knobBox().getCentre();
    const float mid = 0.5f * (paramSpec(P::WtX).minValue + paramSpec(P::WtX).maxValue);
    rig.hostSet(P::WtX, mid);
    rig.dragBy(*k, c, {0.0f, -40.0f});
    const float d1 = rig.base(P::WtX) - mid;
    g.ok("bouton", d1 > 0.0f, "Glisser");
    rig.hostSet(P::WtX, mid);
    rig.dragBy(*k, c, {0.0f, -40.0f}, juce::ModifierKeys::shiftModifier);
    const float d2 = rig.base(P::WtX) - mid;
    g.ok("bouton", d2 > 0.0f && d2 < 0.5f * d1, "Maj+glisser : fin");
    rig.hostSet(P::WtX, mid);
    rig.wheel(*k, c, 0.25f);
    rig.pause();
    rig.m->refreshNow();
    g.ok("bouton", !near(rig.base(P::WtX), mid), "Molette");
    rig.hostSet(P::WtX, paramSpec(P::WtX).maxValue);
    rig.doubleClick(*k, c);
    g.ok("bouton", near(rig.base(P::WtX), paramSpec(P::WtX).defaultValue), "Double-clic : valeur par defaut");
    rig.doubleClick(*k, k->valueBox().getCentre());
    g.ok("bouton", hasShowingChild<juce::TextEditor>(*k), "Double-clic sur la valeur : la saisir");
    walkP(*k, [](juce::Component& x) {
      if (auto* te = dynamic_cast<juce::TextEditor*>(&x)) te->keyPressed(keyP(juce::KeyPress::escapeKey));
    });
    rig.pause();
    menuWasOpen();
    rig.rclick(*k, c);
    g.ok("bouton", menuWasOpen(), "Clic droit : menu");
    // bouton modulé : Alt+glisser (profondeur), Maj+Alt+clic (Bipolar / Unipolar)
    ModRoute r;
    r.source = ModSource::Lfo1;
    r.dest = P::WtX;
    r.depth = 0.3f;
    const auto added = rig.p->modAdd(r);
    rig.m->refreshNow();
    k->tick();
    const auto route = [&rig, &added]() -> ModRoute {
      for (const auto& x : rig.p->currentMod().routes)
        if (x.id == added.id) return x;
      return {};
    };
    const float dep0 = route().depth;
    rig.dragBy(*k, c, {0.0f, -30.0f}, juce::ModifierKeys::altModifier);
    rig.m->refreshNow();
    g.ok("bouton module", !near(route().depth, dep0), "Alt+glisser : profondeur de la modulation");
    const auto pol0 = route().polarity;
    rig.move(*k, c);
    rig.down(*k, c, juce::ModifierKeys::shiftModifier | juce::ModifierKeys::altModifier);
    rig.up(*k, c, juce::ModifierKeys::shiftModifier | juce::ModifierKeys::altModifier);
    juce::ModifierKeys::currentModifiers = juce::ModifierKeys();
    rig.pause();
    rig.m->refreshNow();
    g.ok("bouton module", route().polarity != pol0, "Maj+Alt+clic : Bipolar / Unipolar");
    rig.p->modRemove(added.id);
    rig.m->refreshNow();
  } else {
    g.ok("bouton", false, "WT X introuvable");
  }
  // ---------------------------------------------------------------------------- sélecteur compact (PERFORMANCE)
  if (auto* mc = firstShowingP<MicroChoice>(*rig.m, [](MicroChoice& x) { return x.optionsShown().size() > 2; })) {
    const auto c = mc->getLocalBounds().getCentre().toFloat();
    menuWasOpen();
    rig.click(*mc, c);
    g.ok("selecteur compact", menuWasOpen(), "Clic : liste");
    rig.rclick(*mc, c);
    g.ok("selecteur compact", menuWasOpen(), "Clic droit : liste");
    const int i0 = mc->index();
    mc->keyPressed(keyP(i0 > 0 ? juce::KeyPress::upKey : juce::KeyPress::downKey));
    g.ok("selecteur compact", mc->index() != i0, "Fleches : precedent / suivant");
    mc->keyPressed(keyP(juce::KeyPress::deleteKey));
    g.ok("selecteur compact", near(mc->shownBase(), paramSpec(mc->boundId()).defaultValue), "Suppr : valeur par defaut");
  } else {
    g.ok("selecteur compact", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- pavé XY (PERFORMANCE, WAVETABLE)
  if (auto* xy = firstShowingP<XyScope>(*rig.m)) {
    const auto a = xy->plotBox();
    rig.click(*xy, {a.getX() + a.getWidth() * 0.25f, a.getBottom() - a.getHeight() * 0.75f});
    const float x1 = rig.base(P::WtX), y1 = rig.base(P::WtY);
    const auto nx = (x1 - paramSpec(P::WtX).minValue) / (paramSpec(P::WtX).maxValue - paramSpec(P::WtX).minValue);
    const auto ny = (y1 - paramSpec(P::WtY).minValue) / (paramSpec(P::WtY).maxValue - paramSpec(P::WtY).minValue);
    g.ok("pave XY", std::abs(nx - 0.25f) < 0.05f && std::abs(ny - 0.75f) < 0.05f, "Clic ou glisser : placer");
    rig.dragBy(*xy, a.getCentre(), {40.0f, 0.0f}, juce::ModifierKeys::shiftModifier);
    const float fx = rig.base(P::WtX) - x1;
    const float plainPerPx = (paramSpec(P::WtX).maxValue - paramSpec(P::WtX).minValue) / a.getWidth();
    g.ok("pave XY", fx > 0.0f && fx < 0.5f * 40.0f * plainPerPx, "Maj+glisser : fin");
    rig.doubleClick(*xy, a.getCentre());
    g.ok("pave XY", near(rig.base(P::WtX), paramSpec(P::WtX).defaultValue) && near(rig.base(P::WtY), paramSpec(P::WtY).defaultValue), "Double-clic : X et Y par defaut");
  } else {
    g.ok("pave XY", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- nom de macro
  if (auto* nm = dynamic_cast<juce::Label*>(taggedAs(*rig.m, "ui.perf.macro_name"))) {
    rig.doubleClick(*nm, nm->getLocalBounds().getCentre().toFloat());
    g.ok("nom de macro", nm->isBeingEdited(), "Double-clic : renommer");
    nm->hideEditor(true);
  } else {
    g.ok("nom de macro", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- poignée
  // R2-T (remontée n° 10) : plus de poignées dans PERFORMANCE ; la poignée est mesurée dans SOUND DESIGN › MODULATION
  // (première poignée visible), puis retour à PERFORMANCE (T-REPRISES-DES-BANCS.csv)
  // Remise en ordre, phase 3 (adaptation déclarée) : décision du propriétaire du 2026-12-07 (« je trouve que tous les
  // "DRAG" ne sont pas utile éant donné qu'on peut assigner avec le menu du clic droit » puis « je valide ») : les poignées
  // de MODULATION sont retirées ; restent celles des sources Y2 de PROCESS. La poignée est mesurée dans PROCESS, DST WT1 en
  // Y2 (posé par l'hôte), comme pour MO-DND-01.
  rig.hostSet(P::DstWt1Type, 7.0f);  // Y2
  rig.go(1, soundTabNamed(*rig.m, "PROCESS"));
  for (int k = 0; k < 3; ++k) rig.m->refreshNow();
  if (auto* grip = firstShowingP<ModGrip>(*rig.m)) {
    const auto c = grip->getLocalBounds().getCentre().toFloat();
    rig.move(*grip, c);
    rig.down(*grip, c);
    for (int k = 1; k <= 6; ++k) rig.down(*grip, c + juce::Point<float>(6.0f * static_cast<float>(k), 0.0f));
    const bool dragging = rig.m->isDragAndDropActive();
    rig.up(*grip, c + juce::Point<float>(36.0f, 0.0f));
    rig.pause();
    g.ok("poignee", dragging, "Glisser sur un bouton : le relier (glisser-deposer ouvert)");
  } else {
    g.ok("poignee", false, "introuvable");
  }
  rig.go(0, 0);
  // ---------------------------------------------------------------------------- écran en 3D (PRISM, R2-T : ligne gest.orbit3d)
  if (auto* pr = firstShowingP<PrismScreen>(*rig.m)) {
    const auto c = pr->getLocalBounds().getCentre().toFloat();
    const float a0 = pr->angleDegrees(), p0 = pr->pitchDegrees();
    rig.dragBy(*pr, c, {40.0f, -20.0f});
    g.ok("ecran 3D", !near(pr->angleDegrees(), a0) && !near(pr->pitchDegrees(), p0), "Glisser : tourner (PRISM)");
    const float d0 = pr->distance();
    rig.wheel(*pr, c, 0.25f);
    rig.pause();
    g.ok("ecran 3D", !near(pr->distance(), d0), "Molette : zoom (PRISM)");
    rig.doubleClick(*pr, c);
    g.ok("ecran 3D", near(pr->angleDegrees(), 0.0f) && near(pr->pitchDegrees(), 0.0f), "Double-clic : vue de face (PRISM)");
  } else {
    g.ok("ecran 3D", false, "PRISM introuvable");
  }
  // ---------------------------------------------------------------------------- écran tournant (FM WAVE)
  if (auto* fw = firstShowingP<FmWaveScreen>(*rig.m)) {
    rig.dragBy(*fw, fw->getLocalBounds().getCentre().toFloat(), {40.0f, 0.0f});
    g.ok("ecran tournant", !near(fw->pivotDegrees(), 0.0f), "Glisser de cote : tourner (FM WAVE)");
    rig.doubleClick(*fw, fw->getLocalBounds().getCentre().toFloat());
    g.ok("ecran tournant", near(fw->pivotDegrees(), 0.0f), "Double-clic : vue de face (FM WAVE)");
  } else {
    g.ok("ecran tournant", false, "FM WAVE introuvable");
  }
  // ---------------------------------------------------------------------------- figure CROSS
  if (auto* cf = firstShowingP<CrossFigure>(*rig.m)) {
    const auto a = cf->padBox();
    rig.click(*cf, {a.getX() + a.getWidth() * 0.3f, a.getBottom() - a.getHeight() * 0.6f});
    g.ok("figure CROSS", std::abs(cf->shownX() - 0.3f) < 0.06f && std::abs(cf->shownY() - 0.6f) < 0.06f, "Clic ou glisser : placer");
    const float x0 = cf->shownX();
    rig.dragBy(*cf, a.getCentre(), {40.0f, 0.0f}, juce::ModifierKeys::shiftModifier);
    const float fx = cf->shownX() - x0;
    g.ok("figure CROSS", fx > 0.0f && fx < 0.5f * 40.0f / a.getWidth(), "Maj+glisser : fin");
    rig.doubleClick(*cf, a.getCentre());
    rig.m->refreshNow();
    g.ok("figure CROSS", near(rig.base(P::CrossFwd), paramSpec(P::CrossFwd).defaultValue) && near(rig.base(P::CrossRev), paramSpec(P::CrossRev).defaultValue),
         "Double-clic : WT>FM et FM>WT par defaut");
  } else {
    g.ok("figure CROSS", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- sélecteur du moniteur
  if (auto* ms = firstShowingP<ModeSelector>(*rig.m)) {
    if (!ms->listMode()) {
      rig.click(*ms, ms->segmentBox(1).getCentre());
      g.ok("selecteur du moniteur", ms->index() == 1, "Clic sur une option : la choisir");
    } else {
      menuWasOpen();
      rig.click(*ms, ms->getLocalBounds().getCentre().toFloat());
      g.ok("selecteur du moniteur", menuWasOpen(), "Clic : liste");
    }
    const int i0 = ms->index();
    ms->keyPressed(keyP(juce::KeyPress::leftKey));
    g.ok("selecteur du moniteur", ms->index() != i0, "Fleches gauche / droite : option voisine");
  } else {
    g.ok("selecteur du moniteur", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- écran agrandi (MONITOR, R2-T : ligne gest.enlarge)
  if (auto* mp = firstShowingP<MonitorPanel>(*rig.m)) {
    auto& disp = mp->display();
    const auto c = disp.getLocalBounds().getCentre().toFloat();
    const int h0 = mp->getScreenBounds().getHeight();
    const auto* cf0 = firstShowingP<CrossFigure>(*rig.m);
    rig.doubleClick(disp, c);
    rig.m->refreshNow();
    const int h1 = mp->getScreenBounds().getHeight();
    g.ok("ecran agrandi", h1 >= 3 * h0 && cf0 != nullptr && firstShowingP<CrossFigure>(*rig.m) == nullptr, "Double-clic : agrandir a la place de SYMBIOTIC CORE");
    rig.doubleClick(mp->display(), mp->display().getLocalBounds().getCentre().toFloat());
    rig.m->refreshNow();
    g.ok("ecran agrandi", mp->getScreenBounds().getHeight() == h0 && firstShowingP<CrossFigure>(*rig.m) != nullptr, "Double-clic : revenir");
  } else {
    g.ok("ecran agrandi", false, "MONITOR introuvable");
  }
  // ---------------------------------------------------------------------------- barre : PEAK, liste QUALITY, onglets
  if (auto* pk = taggedAs(*rig.m, "ui.bar.peak")) {
    rig.m->context().peakHold.update(-3.0f, -3.0f, 1000u);
    const float before = rig.m->context().peakHold.value();
    rig.click(*pk, pk->getLocalBounds().getCentre().toFloat());
    g.ok("PEAK", before > -10.0f && rig.m->context().peakHold.value() < -60.0f, "Clic : remettre a zero");
  } else {
    g.ok("PEAK", false, "introuvable");
  }
  if (auto* q = dynamic_cast<juce::ComboBox*>(taggedAs(*rig.m, "ui.bar.quality"))) {
    menuWasOpen();
    rig.click(*q, q->getLocalBounds().getCentre().toFloat());
    g.ok("liste", menuWasOpen() || q->isPopupActive(), "Clic : liste");
    const int id0 = q->getSelectedId();
    q->keyPressed(keyP(id0 > 1 ? juce::KeyPress::upKey : juce::KeyPress::downKey));
    g.ok("liste", q->getSelectedId() != id0, "Fleches : precedent / suivant");
    q->setSelectedId(id0, juce::sendNotificationSync);
  } else {
    g.ok("liste", false, "QUALITY introuvable");
  }
  TabStrip* spaces = firstShowingP<TabStrip>(*rig.m, [](TabStrip& t) {
    help::Spot s;
    return t.count() == 4 && t.helpAt(t.tabBox(0).getCentre().toInt(), help::Lang::En, s) && s.ref == "ui.bar.tab.performance";
  });
  if (spaces != nullptr) {
    rig.click(*spaces, spaces->tabBox(1).getCentre());
    g.ok("onglets", rig.m->space() == 1, "Clic : ouvrir");
    spaces->keyPressed(keyP(juce::KeyPress::rightKey));
    g.ok("onglets", rig.m->space() == 2, "Fleches gauche / droite : onglet voisin");
    spaces->keyPressed(keyP(juce::KeyPress::leftKey));
  } else {
    g.ok("onglets", false, "onglets de page introuvables");
  }
  // ---------------------------------------------------------------------------- bouton d'action et interrupteur
  {
    ActionCell a("TEST", tok::text);
    int n = 0;
    a.onClick = [&n] { ++n; };
    a.setBounds(4, 4, 90, 30);
    rig.host.addAndMakeVisible(a);
    rig.click(a, a.getLocalBounds().getCentre().toFloat());
    g.ok("bouton d'action", n == 1, "Clic (gauche) : lancer");
    rig.rclick(a, a.getLocalBounds().getCentre().toFloat());
    g.ok("bouton d'action", n == 2, "Clic (droit) : lancer");
    a.keyPressed(keyP(juce::KeyPress::returnKey));
    a.keyPressed(keyP(juce::KeyPress::spaceKey));
    g.ok("bouton d'action", n == 4, "Entree ou Espace : lancer");
    rig.host.removeChildComponent(&a);
    NeuralCell s(rig.m->context(), "TEST", tok::mod);
    int t = 0;
    s.onUserToggle = [&t](bool) { ++t; };
    s.setBounds(4, 4, 120, 40);
    rig.host.addAndMakeVisible(s);
    const bool s0 = s.getToggleState();
    rig.click(s, s.getLocalBounds().getCentre().toFloat());
    g.ok("interrupteur", t == 1 && s.getToggleState() != s0, "Clic (gauche) : activer / desactiver");
    rig.rclick(s, s.getLocalBounds().getCentre().toFloat());
    g.ok("interrupteur", t == 2 && s.getToggleState() == s0, "Clic (droit) : activer / desactiver");
    s.keyPressed(keyP(juce::KeyPress::returnKey));
    s.keyPressed(keyP(juce::KeyPress::spaceKey));
    g.ok("interrupteur", t == 4 && s.getToggleState() == s0, "Entree ou Espace : activer / desactiver");
    rig.host.removeChildComponent(&s);
  }
  // ---------------------------------------------------------------------------- ENGINES : liste des banques, TOPOLOGY…
  rig.go(1, soundTabNamed(*rig.m, "ENGINES"));
  if (auto* bk = dynamic_cast<juce::ComboBox*>(taggedAs(*rig.m, "ui.sd.bank"))) {
    menuWasOpen();
    rig.click(*bk, bk->getLocalBounds().getCentre().toFloat());
    g.ok("liste des banques", menuWasOpen() || bk->isPopupActive(), "Clic : liste");
    const int id0 = bk->getSelectedId();
    bk->keyPressed(keyP(juce::KeyPress::downKey));
    g.ok("liste des banques", bk->getSelectedId() != id0, "Fleches : banque precedente / suivante");
    bk->setSelectedId(id0, juce::sendNotificationSync);
  } else {
    g.ok("liste des banques", false, "introuvable");
  }
  rig.go(1, soundTabNamed(*rig.m, "FM"));
  if (auto* tp = dynamic_cast<juce::ComboBox*>(taggedAs(*rig.m, "ui.u1.fm.preview"))) {
    menuWasOpen();
    rig.click(*tp, tp->getLocalBounds().getCentre().toFloat());
    g.ok("aperçu des structures FM", menuWasOpen() || tp->isPopupActive(), "Clic : liste d'aperçus");
    const auto before = rig.p->snapshotState();
    tp->setSelectedId(0, juce::dontSendNotification);
    tp->setSelectedId(2, juce::sendNotificationSync);
    g.ok("aperçu des structures FM", rig.p->snapshotState() == before, "Choisir : aperçu sans modification sonore");
    if (auto* apply = dynamic_cast<ActionCell*>(taggedAs(*rig.m, "ui.sd.fm.structure_apply"))) {
      apply->keyPressed(keyP(juce::KeyPress::returnKey));
      g.ok("appliquer la structure FM", rig.p->undoLabel() == "topologie" && !(rig.p->snapshotState() == before), "Entrée : appliquer la structure choisie");
      rig.p->undo();
      g.ok("appliquer la structure FM", rig.p->snapshotState() == before, "Une annulation restaure la structure précédente");
    } else g.ok("appliquer la structure FM", false, "bouton introuvable");
  } else {
    g.ok("aperçu des structures FM", false, "introuvable");
  }
  // PROCESS, FULL CHAIN
  rig.m->showSubContext(1,soundTabNamed(*rig.m,"PROCESS"),9);
  rig.m->refreshNow();
  if (auto* fl = firstShowingP<FlowPanel>(*rig.m)) {
    int stage = -1;
    for (int k = 0; k < 8 && stage < 0; ++k)
      if (!fl->stageBox(k).isEmpty()) stage = k;
    menuWasOpen();
    if (stage >= 0) rig.click(*fl, fl->stageBox(stage).getCentre());
    g.ok("SIGNAL FLOW", stage >= 0 && menuWasOpen(), "Clic sur FLT, DST1 ou DST2 : liste du module");
  } else {
    g.ok("SIGNAL FLOW", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- MODULATION : enveloppe, courbure, LFO
  rig.go(1, soundTabNamed(*rig.m, "MODULATION"));
  if (auto* ev = firstShowingP<TimeEnvelopeEditor>(*rig.m, [](TimeEnvelopeEditor& e) { return e.envelope() == 0; })) {
    rig.hostSet(P::AmpAttack, 0.2f);
    const float at0 = rig.base(P::AmpAttack);
    rig.dragBy(*ev, ev->handlePosition(1), {12.0f, 0.0f});
    g.ok("ecran d'enveloppe", rig.base(P::AmpAttack) > at0, "Glisser un point : temps et niveau");
    // phase 3 (adaptation déclarée) : zoom manuel des enveloppes (décision du 2026-12-07, « Tout voir » ponctuel) : la
    // décroissance peut être hors de la fenêtre par défaut ; « Tout voir » avant de saisir le segment, comme l'utilisateur
    walkP(*ev, [](juce::Component& x) {
      if (auto* b = dynamic_cast<juce::Button*>(&x); b != nullptr && b->getButtonText() == juce::String::fromUTF8("Tout voir") && b->onClick) b->onClick();
    });
    rig.m->refreshNow();
    const bool exp0 = ev->shape().exp;
    const auto p2 = ev->handlePosition(2), p3 = ev->handlePosition(3);
    // sur la décroissance, loin de sa poignée de courbure (posée au milieu du segment) et des points
    const auto onSeg = p2 + (p3 - p2) * 0.25f + juce::Point<float>(0.0f, 14.0f);
    rig.dragBy(*ev, onSeg, {0.0f, exp0 ? -30.0f : 30.0f});
    rig.m->refreshNow();
    g.ok("ecran d'enveloppe", ev->shape().exp != exp0, "Glisser un segment vers le haut ou le bas : LIN / EXP");
    const double w0 = ev->window();
    rig.wheel(*ev, ev->plotArea().getCentre(), 0.5f);
    rig.pause();
    g.ok("ecran d'enveloppe", !ev->autoZoom() && ev->window() != w0, "Molette : zoom");
    rig.doubleClick(*ev, {ev->plotArea().getRight() - 4.0f, ev->plotArea().getY() + 4.0f});
    g.ok("ecran d'enveloppe", !ev->autoZoom() && ev->window() > 0.0, "Double-clic : cadrage ponctuel, zoom manuel conserve");
    if (auto* ch = firstShowingP<CurveHandle>(*ev)) {
      const auto id = ch->boundId();
      rig.hostSet(id, 0.0f);
      const auto c = ch->getLocalBounds().getCentre().toFloat();
      rig.dragBy(*ch, c, {0.0f, -20.0f});
      const float b1 = rig.base(id);
      rig.hostSet(id, 0.0f);
      rig.dragBy(*ch, ch->getLocalBounds().getCentre().toFloat(), {0.0f, -20.0f}, juce::ModifierKeys::shiftModifier);
      const float b2 = rig.base(id);
      g.ok("poignee de courbure", std::abs(b1) > 0.05f, "Glisser vers le haut ou le bas : courber");
      g.ok("poignee de courbure", std::abs(b2) > 0.0f && std::abs(b2) < 0.5f * std::abs(b1), "Maj+glisser : fin");
      rig.doubleClick(*ch, ch->getLocalBounds().getCentre().toFloat());
      g.ok("poignee de courbure", near(rig.base(id), 0.0f), "Double-clic : droit");
    } else {
      g.ok("poignee de courbure", false, "introuvable");
    }
  } else {
    g.ok("ecran d'enveloppe", false, "introuvable");
  }
  rig.m->showSubContext(1,4,5);rig.m->refreshLayout();
  if (auto* lf = firstShowingP<LfoScreen>(*rig.m, [](LfoScreen& s) { return s.lfo() == 0; })) {
    const auto pa = lf->getLocalBounds().toFloat().reduced(20.0f);
    rig.dragBy(*lf, pa.getCentre(), {0.0f, -15.0f});
    rig.m->refreshNow();
    g.ok("ecran de LFO", lf->custom(), "Glisser l'onde : forme dessinee (CUSTOM)");
    auto& ed = lf->editor();
    if (lf->custom() && ed.isShowing() && ed.numPoints() >= 2) {
      const auto area = ed.plotArea();
      const auto pt = [&ed, &area](int i) { return juce::Point<float>(area.getX() + ed.pointX(i) * area.getWidth(), area.getBottom() - 0.5f * (ed.pointY(i) + 1.0f) * area.getHeight()); };
      const int n0 = ed.numPoints();
      const int mid = n0 / 2;
      const float y0 = ed.pointY(mid);
      rig.dragBy(ed, pt(mid), {0.0f, -12.0f});
      g.ok("ecran de LFO", !near(ed.pointY(mid), y0), "En CUSTOM : glisser un point");
      // point ajouté au milieu du plus grand intervalle, loin des points existants
      float gx = 0.5f;
      float gap = 0.0f;
      for (int i = 0; i + 1 < ed.numPoints(); ++i)
        if (ed.pointX(i + 1) - ed.pointX(i) > gap) gap = ed.pointX(i + 1) - ed.pointX(i), gx = 0.5f * (ed.pointX(i) + ed.pointX(i + 1));
      rig.doubleClick(ed, {area.getX() + gx * area.getWidth(), area.getY() + 6.0f});
      const int n1 = ed.numPoints();
      g.ok("ecran de LFO", n1 == n0 + 1 || (n0 == kMaxCurvePoints && n1 == n0), "double-clic : ajouter (8 au plus)");
      rig.doubleClick(ed, pt(1));
      g.ok("ecran de LFO", ed.numPoints() == n1 - 1, "double-clic : retirer");
      menuWasOpen();
      rig.rclick(ed, area.getCentre());
      g.ok("ecran de LFO", menuWasOpen(), "clic droit : menu");
    } else {
      g.ok("ecran de LFO", false, "editeur CUSTOM indisponible");
    }
  } else {
    g.ok("ecran de LFO", false, "introuvable");
  }
  // ---------------------------------------------------------------------------- MATRIX : une ligne par colonne
  {
    ModRoute r1, r2;
    // Leave room for both consecutive +30 px drags on the 58 px track.
    r1.source = ModSource::Lfo1, r1.dest = P::WtX, r1.depth = -0.3f;
    r2.source = ModSource::Lfo2, r2.dest = P::WtY, r2.depth = 0.2f;
    const auto a1 = rig.p->modAdd(r1);
    rig.p->modAdd(r2);
    rig.go(1, soundTabNamed(*rig.m, "MATRIX"));
    auto* mp = firstShowingP<MatrixPage>(*rig.m);
    for (int k = 0; k < 4 && mp != nullptr; ++k) {  // la page relit la matrice publiée à la cadence de la vue
      rig.m->refreshNow();
      mp->refresh();
    }
    const auto routeOf = [&rig](std::uint32_t id) -> ModRoute {
      for (const auto& x : rig.p->currentMod().routes)
        if (x.id == id) return x;
      return {};
    };
    if (mp != nullptr && mp->rowCount() >= 2) {
      mp->refresh();
      auto& tbl = mp->tableComponent();
      int row = -1;
      for (int k = 0; k < mp->rowCount(); ++k)
        if (mp->rowId(k) == a1.id) row = k;
      const auto cell = [mp, row](int col) { return mp->cellBounds(row, col).getCentre().toFloat(); };
      const bool on0 = routeOf(a1.id).enabled;
      rig.click(tbl, cell(0));
      mp->refresh();
      g.ok("MATRIX ON", routeOf(a1.id).enabled != on0, "Clic : marche / arret");
      tbl.keyPressed(keyP(juce::KeyPress::spaceKey));
      mp->refresh();
      g.ok("MATRIX ON", routeOf(a1.id).enabled == on0, "Espace : marche / arret");
      menuWasOpen();
      rig.click(tbl, cell(1));
      g.ok("MATRIX SOURCE", menuWasOpen(), "Clic : liste");
      tbl.keyPressed(keyP(juce::KeyPress::returnKey));  // cellule courante : SOURCE (dernier clic)
      g.ok("MATRIX SOURCE", menuWasOpen(), "Entree : liste");
      const float d0 = routeOf(a1.id).depth;
      rig.dragBy(tbl, cell(2), {30.0f, 0.0f});
      mp->refresh();
      const float dd = routeOf(a1.id).depth - d0;
      g.ok("MATRIX AMOUNT", dd > 0.0f, "Glisser a l'horizontale");
      const float d1 = routeOf(a1.id).depth;
      rig.dragBy(tbl, cell(2), {30.0f, 0.0f}, juce::ModifierKeys::shiftModifier);
      mp->refresh();
      const float df = routeOf(a1.id).depth - d1;
      g.ok("MATRIX AMOUNT", df > 0.0f && df < 0.5f * dd, "Maj+glisser : fin");
      rig.doubleClick(tbl, cell(2));
      g.ok("MATRIX AMOUNT", routeOf(a1.id).depth==0.f, "Double-clic : zero");
      tbl.keyPressed(keyP(juce::KeyPress::returnKey));
      g.ok("MATRIX AMOUNT", hasShowingChild<juce::TextEditor>(tbl), "Entree : saisir");
      walkP(tbl, [](juce::Component& x) {
        if (auto* te = dynamic_cast<juce::TextEditor*>(&x)) te->keyPressed(keyP(juce::KeyPress::escapeKey));
      });
      rig.pause();
      rig.click(tbl, cell(2));  // cellule courante : la quantité de cette rangée
      mp->refresh();
      const float d2 = routeOf(a1.id).depth;
      const bool upward = d2 < 0.5f;  // loin de la borne : un pas entier
      tbl.keyPressed(keyP(upward ? juce::KeyPress::rightKey : juce::KeyPress::leftKey));
      mp->refresh();
      g.ok("MATRIX AMOUNT", std::abs(routeOf(a1.id).depth - d2 - (upward ? 0.01f : -0.01f)) < 1e-3f, "Fleches gauche / droite : +-1 %");
      menuWasOpen();
      rig.click(tbl, {mp->cellBounds(row, 3).toFloat().getRight() - 8.0f, cell(3).y});
      g.ok("MATRIX DESTINATION", menuWasOpen(), "Clic sur la fleche : liste");
      const auto pol0 = routeOf(a1.id).polarity;
      rig.click(tbl, cell(4));
      mp->refresh();
      g.ok("MATRIX MODE", routeOf(a1.id).polarity != pol0, "Clic : Bipolar / Unipolar");
      menuWasOpen();
      rig.click(tbl, mp->cellBounds(mp->rowCount(), 1).getCentre().toFloat());
      g.ok("MATRIX + Add link", menuWasOpen(), "Clic : la source, puis la destination");
      // en-têtes : Haut / Bas, Tab, Suppr
      rig.click(tbl, cell(0));  // focus sur la rangée (et marche rétablie)
      mp->refresh();
      const int fr0 = mp->focusRow(), fc0 = mp->focusColumn();
      tbl.keyPressed(keyP(juce::KeyPress::tabKey));
      g.ok("MATRIX en-tetes", mp->focusColumn() != fc0, "Tab : colonne");
      tbl.keyPressed(keyP(fr0 > 0 ? juce::KeyPress::upKey : juce::KeyPress::downKey));
      g.ok("MATRIX en-tetes", mp->focusRow() != fr0, "Haut / Bas : rangee");
      tbl.keyPressed(keyP(fr0 > 0 ? juce::KeyPress::downKey : juce::KeyPress::upKey));
      const auto nRoutes = rig.p->currentMod().routes.size();
      tbl.keyPressed(keyP(juce::KeyPress::deleteKey));
      mp->refresh();
      g.ok("MATRIX en-tetes", rig.p->currentMod().routes.size() + 1 == nRoutes, "Suppr : supprimer la liaison");
      // destination : clic sur le nom -> page de la commande
      int row2 = 0;
      const auto dest = mp->cellBounds(row2, 3).toFloat();
      rig.click(tbl, {dest.getX() + 12.0f, dest.getCentreY()});
      g.ok("MATRIX DESTINATION", rig.m->space() == 0 || !mp->isShowing() || mp->rowNote(row2).isNotEmpty(), "Clic sur le nom : aller au reglage");
    } else {
      g.ok("MATRIX", false, "page ou liaisons indisponibles");
    }
    for (const auto& x : rig.p->currentMod().routes) rig.p->modRemove(x.id);
  }
  // ---------------------------------------------------------------------------- VOICE / TUNING : sélecteur à segments
  rig.go(2, 4);
  if (auto* tr = firstShowingP<SynapticTrack>(*rig.m, [](SynapticTrack& t) { return t.boundId() == ParamId::VoiceMode; })) {
    g.ok("selecteur a segments", tr->segmented(), "segments a 1440 x 900");
    rig.click(*tr, tr->segmentBox(1).getCentre());
    g.ok("selecteur a segments", tr->shownBase() == 1.0f, "Clic sur une option : la choisir");
    tr->keyPressed(keyP(juce::KeyPress::leftKey));
    g.ok("selecteur a segments", tr->shownBase() == 0.0f, "Fleches : precedent / suivant");
    const int l0 = tr->listsOpened();
    tr->keyPressed(keyP(juce::KeyPress::returnKey));
    menuWasOpen();
    tr->keyPressed(keyP(juce::KeyPress::spaceKey));
    menuWasOpen();
    g.ok("selecteur a segments", tr->listsOpened() == l0 + 2, "Entree ou Espace : liste");
    tr->keyPressed(keyP(juce::KeyPress::rightKey));
    tr->keyPressed(keyP(juce::KeyPress::deleteKey));
    g.ok("selecteur a segments", near(tr->shownBase(), paramSpec(ParamId::VoiceMode).defaultValue), "Suppr : valeur par defaut");
    rig.rclick(*tr, tr->segmentBox(0).getCentre());
    menuWasOpen();
    g.ok("selecteur a segments", tr->listsOpened() == l0 + 3, "Clic droit : liste");
  } else {
    g.ok("selecteur a segments", false, "MODE introuvable");
  }
  std::string fams;
  for (const auto& f : g.families) fams += (fams.empty() ? "" : ", ") + f;
  const bool ok = g.bad.empty() && g.measured > 60;
  TK_CHECK(ok);
  tk::result("RP-GEST-01", ok, "%d gestes mesures par le dispatch de JUCE (%d familles : %s) ; ecarts %d%s", g.measured, static_cast<int>(g.families.size()), fams.c_str(),
             static_cast<int>(g.bad.size()), firstOf(g.bad, 4).c_str());
}

// ---- RP-TOPO-01 : SOUND DESIGN previews before an explicit Apply; ENGINEERING keeps its direct-action list.
// In both cases, navigation with arrow keys must never mutate the sound state.
void testR2PTopology() {
  PRig rig;
  if (!rig.ok()) {
    tk::result("RP-TOPO-01", false, "editeur indisponible");
    return;
  }
  std::vector<std::string> bad;
  int lists = 0;
  rig.go(1, soundTabNamed(*rig.m, "FM"));
  if (auto* panel = firstShowingP<FmInteractionPanel>(*rig.m)) {
    ++lists;
    auto& preview = panel->structureSelector();
    const auto before = rig.p->snapshotState();
    const auto undo0 = rig.p->undoLabel();
    for (int code : {juce::KeyPress::downKey, juce::KeyPress::downKey, juce::KeyPress::upKey, juce::KeyPress::rightKey, juce::KeyPress::leftKey}) preview.keyPressed(keyP(code));
    rig.m->refreshNow();
    if (!(rig.p->snapshotState() == before) || rig.p->undoLabel() != undo0) bad.push_back("FM : une fleche a modifie le son");
    preview.setSelectedId(0, juce::dontSendNotification);
    preview.setSelectedId(2, juce::sendNotificationSync);
    if (!(rig.p->snapshotState() == before) || panel->structureIndex() != 1) bad.push_back("FM : choix d'apercu non neutre ou absent");
    RouteTable expected; std::string err;
    const bool expectedOk = expected.assign(before.routes, before.nextRouteId, err) && expected.apply(fmTopologyOps(expected, 1)).ok;
    panel->applyButton().keyPressed(keyP(juce::KeyPress::returnKey));
    rig.m->refreshNow();
    if (!expectedOk || rig.p->currentRoutes() != expected.routes() || rig.p->parameters().values() != before.params || rig.p->undoLabel() != "topologie")
      bad.push_back("FM : Appliquer n'a pas applique exactement l'apercu, ou a change les quantites");
    rig.p->undo(); rig.m->refreshNow();
    if (!(rig.p->snapshotState() == before)) bad.push_back("FM : une annulation n'a pas restaure l'etat entier");
  } else bad.push_back("FM : panneau d'interactions absent");
  rig.go(2, 0);
  juce::ComboBox* tp = nullptr;
  walkP(*rig.m, [&tp](juce::Component& c) {
    if (auto* cb = dynamic_cast<juce::ComboBox*>(&c); cb != nullptr && tp == nullptr && cb->isShowing() && cb->getTitle() == "Preset FM topology") tp = cb;
  });
  if (tp == nullptr) bad.push_back("FM NETWORK : liste absente");
  else {
    ++lists;
    const auto before = rig.p->snapshotState();
    const auto undo0 = rig.p->undoLabel();
    for (int code : {juce::KeyPress::downKey, juce::KeyPress::downKey, juce::KeyPress::upKey, juce::KeyPress::rightKey, juce::KeyPress::leftKey}) tp->keyPressed(keyP(code));
    rig.m->refreshNow();
    if (!(rig.p->snapshotState() == before) || rig.p->undoLabel() != undo0 || tp->getSelectedId() != 0) bad.push_back("FM NETWORK : une fleche a applique");
    tp->setSelectedId(2, juce::sendNotificationSync);
    rig.m->refreshNow();
    if (rig.p->undoLabel() != "topologie") bad.push_back("FM NETWORK : choix non applique");
    rig.p->undo(); rig.m->refreshNow();
    if (!(rig.p->snapshotState() == before)) bad.push_back("FM NETWORK : annulation incomplete");
  }
  const bool ok = lists == 2 && bad.empty();
  TK_CHECK(ok);
  tk::result("RP-TOPO-01", ok, "%d listes FM : fleches sans modification sonore ; SOUND DESIGN = apercu neutre puis Appliquer exact et un Undo ; ENGINEERING = choix direct conserve%s",
             lists, firstOf(bad).c_str());
}

// ---- RP-OFF-01 : interrupteur éteint (plugin avant la mise en service) : la fenêtre des bulles rend l'infobulle actuelle,
// rien d'autre ; le sélecteur HELP LANGUAGE n'est pas montré
void testR2POff() {
  PRig rig(false);
  if (!rig.ok()) {
    tk::result("RP-OFF-01", false, "editeur indisponible");
    return;
  }
  help::TooltipWindow* tw = nullptr;
  for (auto* ch : rig.m->getChildren())
    if (auto* w = dynamic_cast<help::TooltipWindow*>(ch)) tw = w;
  int checked = 0, differ = 0, composed = 0;
  int localOff = 0, unexpected = 0;
  std::string first;
  juce::TooltipWindow stock(nullptr, 700);  // fenêtre de JUCE d'origine : mêmes gardes, infobulles actuelles
  help::TooltipWindow::setForegroundCheck([] { return true; });
  for (const auto& cx : scopeContexts(*rig.m)) {
    rig.go(cx.space, cx.tab);
    if (cx.space==1 && cx.tab<=2) { rig.m->showSubContext(1,cx.tab,cx.sub); rig.m->refreshLayout(); rig.m->refreshNow(); }
    if (cx.space == 3 && tw) {
      rig.m->showSubContext(3, 0, cx.sub);
      auto* view = firstShowingP<TensorView>(*rig.m);
      if (!view) { ++unexpected; continue; }
      const juce::KeyPress activate(juce::KeyPress::returnKey);
      auto& toggle = view->button(TensorCommand::Help);
      if (view->readout().help) toggle.keyPressed(activate);
      for (const auto& p : probesOf(*view)) {
        ++localOff;
        if (tw->getTipFor(*p.c).isNotEmpty()) ++unexpected;
      }
      toggle.keyPressed(activate);  // avec HELP local ouvert, la garde historique JUCE reste exigée
      if (!view->readout().help) ++unexpected;
    }
    for (const auto& pr : probesOf(*rig.m)) {
      if (tw == nullptr) break;
      const auto legacy = stock.getTipFor(*pr.c);
      const auto tip = tw->getTipFor(*pr.c);
      ++checked;
      if (help::isComposed(tip)) ++composed;
      if (tip != legacy) {
        ++differ;
        if (first.empty()) first = classOf(*pr.c);
      }
    }
  }
  help::TooltipWindow::setForegroundCheck({});
  rig.go(2, 8);
  auto* sel = byId(*rig.m, "action:eng.diag.help_language");
  const bool hidden = sel != nullptr && !sel->isVisible();
  const bool ok = tw != nullptr && checked > 300 && differ == 0 && composed == 0 && hidden && localOff > 0 && unexpected == 0;
  TK_CHECK(ok);
  tk::result("RP-OFF-01", ok, "interrupteur eteint : %d composants sondes, bulle differente de l'infobulle actuelle %d, bulle composee %d%s ; HELP LANGUAGE %s ; HELP local, %d sondes, ecarts %d",
             checked, differ, composed, first.empty() ? "" : (" (premier : " + first + ")").c_str(), hidden ? "cache" : "MONTRE ou absent", localOff, unexpected);
}

// ---- captures de la phase de code (aucun critère) : bulles réelles dans l'éditeur, en français et en anglais.
// SBD_R2P_BUBBLES=<dossier> : r2p-bulles-fr.png et r2p-bulles-en.png (une bande par exemple : la commande dans son
// contexte et sa bulle, à la place que lui donne la fenêtre des bulles)
void captureR2PBubbles(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  help::TooltipWindow::setForegroundCheck([] { return true; });
  for (auto lang : {help::Lang::Fr, help::Lang::En}) {
    PRig rig;
    if (!rig.ok()) return;
    auto& ctx = rig.m->context();
    // états montrés : WT X modulé par LFO1 et appris en CC 12 ; une modification à annuler ; RES du filtre WT sans effet
    ModRoute r;
    r.source = ModSource::Lfo1, r.dest = ParamId::WtX, r.depth = 0.35f;
    rig.p->modAdd(r);
    ctx.learnCc[static_cast<size_t>(idx(ParamId::WtX))] = 12;
    rig.hostSet(ParamId::FltWtType, 0.0f);
    rig.m->refreshNow();
    struct Shot {
      int space, tab;
      const char* what;
      std::function<juce::Component*(MainEditor&)> find;
      std::function<juce::Point<int>(juce::Component&)> at;
    };
    const auto centre = [](juce::Component& c) { return c.getLocalBounds().getCentre(); };
    std::vector<Shot> shots{
        {0, 0, "PERFORMANCE : WT X, module, appris en MIDI", [](MainEditor& m) -> juce::Component* { return knobOf(m, ParamId::WtX); }, centre},
        {0, 0, "PERFORMANCE : RES, type de filtre OFF", [](MainEditor& m) -> juce::Component* { return knobOf(m, ParamId::FltWtRes); }, centre},
        {0, 0, "PERFORMANCE : selecteur compact", [](MainEditor& m) -> juce::Component* { return firstShowingP<MicroChoice>(m); }, centre},
        {0, 0, "PERFORMANCE : PRISM", [](MainEditor& m) -> juce::Component* { return firstShowingP<PrismScreen>(m); }, centre},
        {0, 0, "barre : UNDO", [](MainEditor& m) { return taggedAs(m, "ui.bar.undo"); }, centre},
        {0, 0, "barre : PEAK", [](MainEditor& m) { return taggedAs(m, "ui.bar.peak"); }, centre},
        {1, -1, "SOUND DESIGN / MATRIX : AMOUNT",
         [](MainEditor& m) -> juce::Component* {
           auto* mp = firstShowingP<MatrixPage>(m);
           return mp != nullptr ? &mp->tableComponent() : nullptr;
         },
         [](juce::Component& t) {
           auto* mp = t.findParentComponentOfClass<MatrixPage>();
           return mp != nullptr ? mp->cellBounds(0, 2).getCentre() : t.getLocalBounds().getCentre();
         }},
        {2, 4, "ENGINEERING / VOICE / TUNING : MODE",
         [](MainEditor& m) -> juce::Component* { return firstShowingP<SynapticTrack>(m, [](SynapticTrack& t) { return t.boundId() == ParamId::VoiceMode; }); }, centre},
    };
    // une modification annulable (son nom va sur la ligne d'état d'UNDO)
    rig.hostSet(ParamId::WtY, 0.3f);
    if (auto* k = knobOf(*rig.m, ParamId::WtY)) rig.dragBy(*k, k->knobBox().getCentre(), {0.0f, -20.0f});
    const int W = 620, H = 300;
    juce::Image sheet(juce::Image::RGB, W, static_cast<int>(shots.size()) * (H + 26) + 40, true);
    juce::Graphics gs(sheet);
    gs.fillAll(tok::chassis);
    gs.setColour(tok::text);
    gs.setFont(uiFont(14.0f, true));
    gs.drawText(lang == help::Lang::Fr ? juce::String::fromUTF8("Bulles d'aide en service \xe2\x80\x94 fran\xc3\xa7" "ais") : juce::String("Help bubbles in service \xe2\x80\x94 English"), 12, 8,
                W - 24, 24, juce::Justification::centredLeft);
    help::Prefs::setLanguage(lang);
    int y = 40;
    for (auto& s : shots) {
      if (s.space == 1) rig.go(1, soundTabNamed(*rig.m, "MATRIX"));
      else rig.go(s.space, s.tab);
      if (auto* mp = firstShowingP<MatrixPage>(*rig.m)) mp->refresh();
      auto* c = s.find(*rig.m);
      gs.setColour(tok::textDim);
      gs.setFont(uiFont(tok::fontMicro + 0.5f, true));
      gs.drawText(s.what, 12, y, W - 24, 16, juce::Justification::centredLeft);
      y += 20;
      if (c == nullptr) {
        y += H + 6;
        continue;
      }
      const auto at = s.at(*c);
      juce::String tip;
      for (auto* ch : rig.m->getChildren())
        if (auto* w = dynamic_cast<help::TooltipWindow*>(ch)) tip = w->getTipFor(*c);
      if (tip.isEmpty() || !help::isComposed(tip)) tip = help::bubbleFor(ctx, *c, at, lang);
      const auto pe = rig.m->getLocalPoint(c, at);
      // fenêtre de l'éditeur autour de la commande, bulle posée comme la fenêtre des bulles (bornes du SymbioticLook)
      auto area = juce::Rectangle<int>(W, H).withCentre(pe + juce::Point<int>(140, 40)).constrainedWithin(rig.m->getLocalBounds());
      auto img = rig.m->createComponentSnapshot(area, true, 1.0f);
      {
        juce::Graphics g(img);
        auto& lf = rig.m->getLookAndFeel();
        const auto b = lf.getTooltipBounds(tip, pe, rig.m->getLocalBounds());
        g.setOrigin(b.getPosition() - area.getPosition());
        lf.drawTooltip(g, tip, b.getWidth(), b.getHeight());
      }
      gs.drawImageAt(img, 0, y);
      y += H + 6;
    }
    const auto f = out.getChildFile(lang == help::Lang::Fr ? "r2p-bulles-fr.png" : "r2p-bulles-en.png");
    f.deleteFile();
    juce::FileOutputStream os(f);
    if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(sheet, os);
  }
  help::TooltipWindow::setForegroundCheck({});
}
