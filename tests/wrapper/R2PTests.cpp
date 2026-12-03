// SUBDESTRUCKT — ARCH-UI-04-R2-P : bulles d'aide (étape 5 du plan d'action, INC-11 b). Échantillon à valider par le
// propriétaire : captures seules (SBD_R2P_CAPTURES=<dossier>), aucun critère. La bulle proposée a trois lignes : nom
// (gras), une phrase (ce que fait le réglage pour le son), les gestes (texte secondaire). Mêmes fond, bord, marges et
// largeur maximale que la bulle de production (SymbioticLook::drawTooltip, R2-I) ; textes en français et en anglais
// (noms des commandes en anglais dans les deux langues). Cahier des charges : docs/ARCH-UI-04-R2/P-BULLES-AIDE/.
#include <juce_gui_basics/juce_gui_basics.h>

#include <vector>

#include "ui/DesignTokens.h"
#include "ui/SymbioticLook.h"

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
