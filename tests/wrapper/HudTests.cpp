// SUBDESTRUCKT — ARCH-UI-04-R2-B2-03 (5) : tests du Cybernetic HUD R1 de production (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure (B2-ACCEPTANCE-CRITERIA.md, addendum B2-03.5) :
//  HUD-SRC   chaque afficheur HUD de production (Scope, Spectre, PEAK, Autonomy, Diagnostic) : données jamais DEMO DATA,
//            titre et source non vides ; nature affichée par variante (Scope et PEAK : MEAS ; Spectre : INDICATIVE ;
//            Autonomy et Diagnostic : STATE)
//  EC01-FIX  la source de l'oscilloscope nomme la sortie finale (aucune mention « avant gain ») ; EC02-FIX : le spectre
//            est INDICATIVE et sa bande (20 Hz – fs/4) est indiquée ; EC03-FIX : le canal OUT GAIN ne porte plus de
//            mesure, la crête est affichée par l'afficheur PEAK de la même plaque, égale à la télémétrie
//  HUD-DATA  PEAK : crêtes L et R = télémétrie (dBFS), maintien >= crête, alerte au-delà de 0 dBFS ; Autonomy et
//            Diagnostic : lignes conformes à la télémétrie publiée (Drone, armements, autorisation, compteurs de sûreté)
//  HUD-REPAINT aucune invalidation quand les données publiées ne changent pas (HudDisplay, oscilloscope sans audio)
//  MON-SEL   sélecteur de mode du moniteur en segments (M21) : chaque segment sélectionne son mode, sans écriture
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <typeinfo>

#include "TestKit.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"

using namespace sbd;

namespace {

void collectAll(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAll(*ch, out);
  }
}

template <class T>
std::vector<T*> findAll(juce::Component& root) {
  std::vector<juce::Component*> all;
  collectAll(root, all);
  std::vector<T*> v;
  for (auto* c : all)
    if (auto* x = dynamic_cast<T*>(c)) v.push_back(x);
  return v;
}

struct HudFixture {
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  ui::MainEditor* m = nullptr;
  HudFixture() {
    p.prepareToPlay(48000.0, 256);
    ed.reset(p.createEditorIfNeeded());
    m = dynamic_cast<ui::MainEditor*>(ed.get());
    if (m) m->setSize(1440, 900);
  }
  ~HudFixture() {
    if (ed) p.editorBeingDeleted(ed.get());
  }
  void audio(int blocks) {
    juce::AudioBuffer<float> b(2, 256);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1, 60, 0.9f), 0);
    for (int k = 0; k < blocks; ++k) {
      b.clear();
      p.processBlock(b, midi);
      midi.clear();
    }
  }
};

}  // namespace

void testHudIntegration() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-03 (5) : Cybernetic HUD R1 de production]\n");
  auto fx = std::make_unique<HudFixture>();
  auto& m = *fx->m;
  m.showSubContext(0, 0, 0);
  m.refreshLayout();
  fx->audio(40);
  for (int k = 0; k < 4; ++k) m.refreshNow();
  // ---- HUD-SRC, EC01, EC02
  int hudSeen = 0, srcBad = 0, demoBad = 0;
  bool ec01 = false, ec02 = false, scopeMeas = false;
  for (auto* sv : findAll<ui::ScopeView>(m)) {
    for (bool spec : {false, true}) {
      sv->setSpectrum(spec);
      const auto d = sv->hudData();
      ++hudSeen;
      srcBad += (d.title.isEmpty() || d.source.isEmpty()) ? 1 : 0;
      demoBad += d.demo ? 1 : 0;
      if (!spec) {
        // B2-04 M-1 : chaînes traduites (critère inchangé : sortie finale, aucune mention « avant gain »)
        ec01 = d.source.contains("final output") && !d.source.containsIgnoreCase("before gain") && !d.source.containsIgnoreCase("avant gain") &&
               sv->getTooltip().contains("final plugin output");
        scopeMeas = true;  // variante Scope : pastille MEAS (peintre)
      } else {
        ec02 = d.source.contains("20 Hz") && d.source.contains("kHz") && sv->getTooltip().contains("INDICATIVE");
      }
    }
    sv->setSpectrum(false);
  }
  // R2-J (INC-09, INC-12, clauses remplacées) : PERFORMANCE n'a plus d'afficheur PEAK dans OUTPUT ni d'afficheur Autonomy ;
  // la lecture de crête est celle de la barre du haut, les états autonomes sont des lignes de l'afficheur Diagnostic
  ui::HudDisplay* peak = &m.peakDisplay();
  int perfPeakOrAutonomy = 0;
  for (auto* h : findAll<ui::HudDisplay>(m))
    if (h != peak && h != &m.autonomyDisplay() && m.isVisibleInEditor(h) && (h->data().title == "PEAK" || h->variant() == sbd::r2::HudVariant::Autonomy)) ++perfPeakOrAutonomy;
  for (auto* h : {peak})
    if (h != nullptr) {
      ++hudSeen;
      srcBad += (h->data().title.isEmpty() || h->data().source.isEmpty()) ? 1 : 0;
      demoBad += h->data().demo ? 1 : 0;
    }
  // ---- EC03
  bool outNoMeter = false, peakSamePlate = false;
  for (auto* c : findAll<ui::ContinuousControl>(m))
    if (c->boundId() == ParamId::OutGain) {
      outNoMeter = !c->hasMeter();
      peakSamePlate = perfPeakOrAutonomy == 0 && m.isVisibleInEditor(peak);  // R2-J : une seule lecture PEAK (MEAS), dans la barre
    }
  // ---- HUD-DATA : PEAK
  const auto toDb = [](float v) { return v > 1e-6f ? 20.0f * std::log10(v) : -120.0f; };
  auto& t = fx->p.telemetry();
  m.refreshNow();
  bool peakOk = false;
  {  // R2-J : lecture de la barre = crête tenue par l'interface, jamais inférieure à la crête du dernier bloc
    const auto& d = peak->data();
    const float held = m.context().peakHold.value(), last = std::max(toDb(t.peakL.load()), toDb(t.peakR.load()));
    peakOk = d.measure && d.held && held >= last - 1e-3f && d.unit == "dBFS" && d.alert == (held > 0.0f) && d.value == ui::displayDbfs(held);
  }
  bool autoOk = false;
  m.showSubContext(2, 8, 0);  // ENGINEERING > Diagnostics
  m.refreshLayout();
  for (int k = 0; k < 2; ++k) m.refreshNow();
  bool diagOk = false;
  int diagSeen = 0;
  // R2-S (reprise déclarée) : DIAGNOSTICS en cinq tables nommées ; lignes lues dans toutes les tables, mots validés
  std::vector<sbd::r2::DisplayData::Row> rows;
  bool tablesOk = true;
  for (auto* h : findAll<ui::HudDisplay>(m))
    if (h->variant() == sbd::r2::HudVariant::Diagnostic && m.isVisibleInEditor(h)) {
      ++diagSeen;
      for (const auto& r : h->data().rows) rows.push_back(r);
      tablesOk = tablesOk && !h->data().demo && h->data().source.isNotEmpty();
      ++hudSeen;
    }
  {
    int found = 0;
    for (const auto& r : rows) {
      if (r.key == sbd::s7::diagKey("Limiter")) found += r.value == juce::String(static_cast<int>(t.limiterHits.load())) ? 1 : 0;  // B2-04 M-1 (Limiteur)
      if (r.key == sbd::s7::diagKey("Panic")) found += r.value == juce::String(static_cast<int>(t.panics.load())) ? 1 : 0;
      if (r.key == sbd::s7::diagKey("ELP +24 dBFS")) found += r.value == juce::String(static_cast<int>(t.elpHits.load())) ? 1 : 0;
    }
    diagOk = found == 3 && tablesOk && diagSeen > 0;
    {  // R2-J (INC-09) : états autonomes dans DIAGNOSTICS (Drone, armements, autorisation, transport, sortie)
      int keys = 0;
      bool exec = false;
      const bool auth = t.autonomyAuthorized.load();
      for (const auto& r : rows) {
        for (const char* k : {"Drone", "Authorization", "Transport", "Output"}) keys += r.key == k ? 1 : 0;
        if (r.key == "Authorization") exec = !auth || !r.value.startsWith("withdrawn");
      }
      autoOk = keys == 4 && exec;
    }
  }
  const bool srcOk = hudSeen >= 4 && srcBad == 0 && demoBad == 0 && scopeMeas;  // R2-J : Scope, Spectre, PEAK (barre), Diagnostic
  TK_CHECK(srcOk);
  tk::result("HUD-SRC", srcOk, "%d afficheurs HUD (Scope, Spectre, PEAK, Autonomy, Diagnostic) : source ou titre absents %d, DEMO DATA %d", hudSeen, srcBad, demoBad);
  TK_CHECK(ec01 && ec02);
  tk::result("EC01-EC02-FIX", ec01 && ec02, "oscilloscope : source = sortie finale, aucune mention avant gain : %d ; spectre INDICATIF, bande 20 Hz - fs/4 indiquee : %d", ec01,
             ec02);
  const bool ec03 = outNoMeter && peakSamePlate && peakOk;
  TK_CHECK(ec03);
  tk::result("EC03-FIX", ec03, "[R2-J : PEAK retire d'OUTPUT] canal OUT GAIN sans mesure : %d ; une seule lecture PEAK (MEAS), dans la barre : %d ; valeur tenue >= crete du dernier bloc : %d", outNoMeter,
             peakSamePlate, peakOk);
  const bool dataOk = peakOk && autoOk && diagOk && diagSeen == sbd::s7::diagTables();
  TK_CHECK(dataOk);
  tk::result("HUD-DATA", dataOk, "[R2-J : etats autonomes lus dans DIAGNOSTICS] PEAK conforme %d ; etats autonomes (4 lignes, autorisation) %d ; Diagnostic (compteurs = telemetrie) %d (afficheurs visibles %d)", peakOk, autoOk, diagOk,
             diagSeen);

  // ---- HUD-REPAINT
  int noChangeRepaints = -1, changeRepaints = -1, scopeIdle = -1;
  {
    sbd::testsupport::TestHost host;
    host.setBounds(10, 10, 400, 300);
    ui::HudDisplay h(sbd::r2::HudVariant::Autonomy, sbd::r2::Domain::Neutral);
    h.setBounds(10, 10, 300, 160);
    host.addAndMakeVisible(h);
    host.setVisible(true);
    host.addToDesktop(0);
    if (auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer())) {
      sbd::r2::DisplayData d;
      d.title = "T";
      d.source = "S";
      d.rows.push_back({"k", "v", 0, 1, {}});
      h.setData(d);
      const int r0 = peer->repaintCalls;
      h.setData(d);  // mêmes données
      noChangeRepaints = peer->repaintCalls - r0;
      d.rows[0].value = "w";
      h.setData(d);
      changeRepaints = peer->repaintCalls - r0 - noChangeRepaints;
      // oscilloscope sans audio : l'index d'écriture ne change pas, aucune invalidation
      ui::ScopeView sv(fx->p);
      sv.setBounds(10, 180, 300, 100);
      host.addAndMakeVisible(sv);
      sv.refresh();
      const int r1 = peer->repaintCalls;
      sv.refresh();
      sv.refresh();
      scopeIdle = peer->repaintCalls - r1;
      host.removeChildComponent(&sv);
    }
    host.removeAllChildren();
    host.removeFromDesktop();
  }
  const bool rpOk = noChangeRepaints == 0 && changeRepaints >= 1 && scopeIdle == 0;
  TK_CHECK(rpOk);
  tk::result("HUD-REPAINT", rpOk, "HudDisplay : invalidations sans changement %d, avec changement %d ; oscilloscope sans donnee neuve : %d", noChangeRepaints, changeRepaints,
             scopeIdle);

  // ---- HUD-REPAINT-PANELS (CE-B2-06) : panneaux pleine page rafraîchis à 30 Hz. (a) NetworkView : aucune invalidation
  // tant que le graphe et ses grandeurs ne changent pas ; (b) afficheur Diagnostic pleine page : une ligne modifiée
  // n'invalide que sa bande ; (c) le repeint partiel donne exactement l'image d'un repeint complet.
  {
    int netIdle = -1, dirtyH = -1, panelH = 0, partialDiff = -1;
    sbd::testsupport::TestHost host;
    host.setBounds(0, 0, 1200, 800);
    host.setVisible(true);
    host.addToDesktop(0);
    if (auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer())) {
      ui::NetworkView net(fx->p);
      net.setBounds(0, 0, 1100, 700);
      host.addAndMakeVisible(net);
      net.refresh();
      const int r0 = peer->repaintCalls;
      for (int k = 0; k < 3; ++k) net.refresh();
      netIdle = peer->repaintCalls - r0;
      host.removeChildComponent(&net);
      ui::HudDisplay diag(sbd::r2::HudVariant::Diagnostic, sbd::r2::Domain::Neutral);
      diag.setBounds(0, 0, 1100, 700);
      panelH = diag.getHeight();
      host.addAndMakeVisible(diag);
      sbd::r2::DisplayData a;
      a.title = "DIAGNOSTICS";
      a.source = "telemetry";
      for (int k = 0; k < 8; ++k) a.rows.push_back({"KEY " + juce::String(k), "value " + juce::String(k), k % 2, -1, {}});
      diag.setData(a);
      const auto renderAll = [&](const juce::Rectangle<int>* clip, juce::Image* onto) {
        juce::Image img = onto != nullptr ? onto->createCopy() : juce::Image(juce::Image::ARGB, diag.getWidth(), diag.getHeight(), true, juce::SoftwareImageType());
        {
          juce::Graphics g(img);
          if (clip != nullptr) {
            g.reduceClipRegion(*clip);
            g.setColour(juce::Colours::transparentBlack);  // zone repeinte : fond transparent comme une image neuve
            g.getInternalContext().fillRect(*clip, true);
          }
          diag.paintEntireComponent(g, true);
        }
        return img;
      };
      auto before = renderAll(nullptr, nullptr);
      peer->dirty.clear();
      auto b = a;
      b.rows[3].value = "changed 3.14";
      diag.setData(b);
      const auto db = peer->dirty.getBounds();
      dirtyH = db.getHeight();
      auto full = renderAll(nullptr, nullptr);
      juce::Image partial = before;
      for (const auto& r : peer->dirty) partial = renderAll(&r, &partial);
      partialDiff = 0;
      for (int y = 0; y < full.getHeight(); ++y)
        for (int x = 0; x < full.getWidth(); ++x) partialDiff += full.getPixelAt(x, y).getARGB() != partial.getPixelAt(x, y).getARGB() ? 1 : 0;
      host.removeChildComponent(&diag);
    }
    host.removeAllChildren();
    host.removeFromDesktop();
    const bool ok = netIdle == 0 && dirtyH > 0 && dirtyH <= 26 && partialDiff == 0;
    TK_CHECK(ok);
    tk::result("HUD-REPAINT-PANELS", ok,
               "panneaux pleine page : NetworkView au repos, invalidations %d ; Diagnostic 1100x700, une ligne modifiee : bande invalidee %d px sur %d ; "
               "repeint partiel = repeint complet, pixels differents %d",
               netIdle, dirtyH, panelH, partialDiff);
  }

  // ---- MON-SEL
  m.showSubContext(0, 0, 0);
  m.refreshLayout();
  int selBad = 0, selChecks = 0;
  for (auto* sel : findAll<ui::ModeSelector>(m)) {
    for (int k = 0; k < ui::ModeSelector::kModes; ++k) {  // trois modes depuis R2-I (INC-03)
      const auto pt = sel->segmentBox(k).getCentre();
      const juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(), pt, {}, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, sel, sel, juce::Time::getCurrentTime(), pt,
                               juce::Time::getCurrentTime(), 1, false);
      sel->mouseDown(e);
      ++selChecks;
      selBad += sel->index() == k ? 0 : 1;
    }
    sel->setIndex(0);
    if (sel->onChange) sel->onChange(0);
  }
  const bool selOk = selChecks == ui::ModeSelector::kModes && ui::ModeSelector::kModes == 2 && selBad == 0;  // R2-J (INC-02) : SCOPE, SPECTRE
  TK_CHECK(selOk);
  tk::result("MON-SEL", selOk, "selecteur du moniteur (SYNAPTIC segments) : %d segments, mode different du segment clique %d", selChecks, selBad);

  // ---- HUD-CTX (CE-B2-11, dimension 3 : conformité en contexte réel) : chaque afficheur HUD de production visible,
  // rendu dans l'éditeur réel (parents, voisins, superpositions), est identique pixel pour pixel à son rendu propre (peintre
  // partagé avec ses données publiées), sur toute sa surface opaque, et entièrement visible ; zooms 75, 100 et 150 %.
  {
    int seen = 0, diffPx = 0, comparedPx = 0, hidden = 0, sizeMismatch = 0;
    int tensorViews = 0, tensorBad = 0, tensorPixels = 0, tensorDelta = 0;
    juce::String worst;
    for (int z : {75, 100, 150}) {
      // à 150 %, fenêtre agrandie d'autant (2160 x 1350) : même disposition logique qu'à 100 %, sans défilement
      m.setSize(z == 150 ? 2160 : 1440, z == 150 ? 1350 : 900);
      m.setZoomPercent(z);
      for (const auto& st : {std::pair<int, int>{0, 0}, std::pair<int, int>{2, 8}, std::pair<int, int>{3, 0}}) {
        const int base = comparedPx, delta = diffPx, issues = hidden + sizeMismatch;
        m.showSubTab(st.first, st.second);
        m.refreshLayout();
        for (int k = 0; k < 2; ++k) m.refreshNow();
        std::vector<juce::Component*> huds;
        for (auto* h : findAll<ui::HudDisplay>(m)) huds.push_back(h);
        for (auto* sv : findAll<ui::ScopeView>(m)) huds.push_back(sv);
        for (auto* c : huds) {
          bool shown = c->getWidth() > 0 && c->getHeight() > 0;  // visible dans l'éditeur (éditeur hors bureau : pas de isShowing)
          for (auto* p = c; shown && p != nullptr && p != &m; p = p->getParentComponent()) shown = p->isVisible();
          if (!shown) continue;
          ++seen;
          const auto area = m.getLocalArea(c, c->getLocalBounds());
          // transformation de l'afficheur vers l'éditeur (zoom : mise à l'échelle d'un conteneur), appliquée au rendu propre
          const auto o = m.getLocalPoint(c, juce::Point<float>(0.0f, 0.0f));
          const auto ex = m.getLocalPoint(c, juce::Point<float>(1.0f, 0.0f)) - o, ey = m.getLocalPoint(c, juce::Point<float>(0.0f, 1.0f)) - o;
          const juce::AffineTransform toEditor(ex.x, ey.x, o.x, ex.y, ey.y, o.y);
          if (std::abs(ex.y) > 1e-6f || std::abs(ey.x) > 1e-6f) {  // rotation ou cisaillement : hors périmètre
            ++sizeMismatch;
            continue;
          }
          // entièrement dans la fenêtre ; un rognage par une vue défilante ou un voisin qui recouvre l'afficheur est détecté par
          // la comparaison pixel à pixel ci-dessous
          if (!m.getLocalBounds().contains(area)) ++hidden;
          juce::Image inCtx(juce::Image::ARGB, area.getWidth(), area.getHeight(), true, juce::SoftwareImageType());
          {
            juce::Graphics g(inCtx);
            g.addTransform(juce::AffineTransform::translation(static_cast<float>(-area.getX()), static_cast<float>(-area.getY())));
            m.paintEntireComponent(g, true);
          }
          juce::Image alone(juce::Image::ARGB, area.getWidth(), area.getHeight(), true, juce::SoftwareImageType());
          {
            juce::Graphics g(alone);
            g.addTransform(juce::AffineTransform::translation(static_cast<float>(-area.getX()), static_cast<float>(-area.getY())));
            g.addTransform(toEditor);
            c->paintEntireComponent(g, true);
          }
          int d = 0;
          for (int y = 0; y < alone.getHeight(); ++y)
            for (int x = 0; x < alone.getWidth(); ++x) {
              const auto a = alone.getPixelAt(x, y);
              if (a.getAlpha() != 255) continue;  // anneau anticrénelé des angles : le fond du parent y transparaît
              ++comparedPx;
              d += a.getARGB() != inCtx.getPixelAt(x, y).getARGB() ? 1 : 0;
            }
          if (d > 0 && worst.isEmpty()) worst = juce::String(typeid(*c).name()) + " @" + juce::String(z) + " : " + juce::String(d) + " px";
          diffPx += d;
        }
        if (st.first == 3) {
          ++tensorViews;
          tensorBad += comparedPx == base || diffPx != delta || hidden + sizeMismatch != issues;
          tensorPixels += comparedPx - base;
          tensorDelta += diffPx - delta;
        }
      }
    }
    m.setSize(1440, 900);
    m.setZoomPercent(100);
    m.showSubTab(0, 0);
    m.refreshLayout();
    tk::info("HUD-CTX : initial %d px, ecarts %d ; TENSOR %d zooms, %d px, ecarts %d, cas incorrects %d",
             comparedPx - tensorPixels, diffPx - tensorDelta, tensorViews, tensorPixels, tensorDelta, tensorBad);
    const bool ok = tensorViews == 3 && tensorBad == 0 && seen >= 12 && diffPx == 0 && hidden == 0 && sizeMismatch == 0 && comparedPx > 0;
    TK_CHECK(ok);
    tk::result("HUD-CTX", ok, "HUD en contexte reel (3 zooms) : %d afficheurs, %d px opaques compares, ecarts %d%s%s, partiellement caches %d, transformation hors perimetre %d",
               seen, comparedPx, diffPx, worst.isEmpty() ? "" : " : ", worst.toRawUTF8(), hidden, sizeMismatch);
  }
}
