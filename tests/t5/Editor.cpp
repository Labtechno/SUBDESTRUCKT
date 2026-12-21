// Éditeur de production, hôte JUCE de tests et vraie publication du processeur.
#define T5_EDITOR_FIXTURE
#include "Support.h"
#include "ui/HelpBubbles.h"
#include "ui/SymbioticLook.h"
#include "ui/day/DayStyle.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <filesystem>
#include <map>
#include <set>
#include <vector>
#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#else
namespace juce::detail { bool dispatchNextMessageOnSystemQueue(bool); }
#endif

namespace t5::editor {
namespace {
bool nonOverlapping(Rect surface, const std::vector<Rect>& cells) {
  T5_CHECK(!cells.empty());
  for (auto i = cells.begin(); i != cells.end(); ++i) {
    if (i->isEmpty() || !surface.contains(*i)) {
      std::fprintf(stderr, "Hors surface %s dans %s\n", i->toString().toRawUTF8(), surface.toString().toRawUTF8());
      return false;
    }
    for (auto j = cells.begin(); j != i; ++j) {
      if (!i->intersects(*j)) continue;
      std::fprintf(stderr, "Cibles superposées %s / %s\n", i->toString().toRawUTF8(), j->toString().toRawUTF8());
      return false;
    }
  }
  return true;
}

bool tabs(Fixture& f, bool suspended, int w) {
  auto& m = *f.m;
  TabStrip* strip = nullptr;
  std::vector<Rect> cells;
  bool undo = false, redo = false, quality = false, zoom = false;
  T5_CHECK(m.barHeight() == (w < 1280 ? 82 : 76));
  for (auto* child : m.barComponent().getChildren()) {
    if (!child->isVisible()) continue;
    cells.push_back(child->getBounds());
    if (auto* a = dynamic_cast<ActionCell*>(child)) {
      T5_CHECK(a->textFits());
      if (a->getButtonText().equalsIgnoreCase("Undo")) undo = a->getWidth() >= 50;
      if (a->getButtonText().equalsIgnoreCase("Redo")) redo = a->getWidth() >= 50;
    }
    if (auto* b = dynamic_cast<juce::ComboBox*>(child)) {
      if (b->getTitle() == "Zoom") zoom = b->getSelectedId() == m.zoomPercent();
      else quality = b->getNumItems() == 3;
      juce::Label* label = nullptr;
      for (auto* part : b->getChildren())
        if (auto* l = dynamic_cast<juce::Label*>(part)) label = l;
      T5_CHECK(label && label->isShowing() && label->getWidth() == b->getWidth() - 34);
      T5_CHECK(juce::GlyphArrangement::getStringWidth(label->getFont(), b->getText()) <= label->getWidth());
    }
    if (auto* t = dynamic_cast<TabStrip*>(child)) {
      T5_CHECK(!strip);
      strip = t;
    }
  }
  cells.push_back(m.brandBox());
  T5_CHECK(nonOverlapping(m.barComponent().getLocalBounds(), cells));
  T5_CHECK(undo && redo && zoom && quality && m.panicButton().getWidth() >= 60 && m.peakDisplay().getWidth() >= 180);
  T5_CHECK(m.peakDisplay().isShowing() && m.panicButton().isShowing() && m.peakDisplay().getHeight() >= 44);
  T5_CHECK(m.autonomyDisplay().isShowing() && m.autonomyDisplay().rowsFitWidth() && !m.autonomyDisplay().hiddenRows());
  T5_CHECK(m.authorizeButton().isVisible() == suspended && f.p.autonomySuspended() == suspended);
  m.note("TENSOR status");
  T5_CHECK(m.statusLabel().isShowing() && m.statusLabel().getText().contains("TENSOR status"));
  T5_CHECK(strip && strip->count() == 4 && strip->textFits() && strip->getWantsKeyboardFocus());
  const char* names[] = {"PERFORMANCE", "SOUND DESIGN", "ENGINEERING", "TENSOR"};
  const char* refs[] = {"ui.bar.tab.performance", "ui.bar.tab.sound", "ui.bar.tab.engineering", "ui.bar.tab.tensor"};
  const auto saved = f.p.encodeCurrentState();
  const auto u = f.p.undoLabel(), r = f.p.redoLabel();
  int x = 0;
  for (int i = 0; i < 4; ++i) {
    const auto box = strip->tabBox(i).toNearestInt();
    T5_CHECK(strip->name(i) == names[i] && box.getX() == x && box.getHeight() == strip->getHeight());
    x = box.getRight();
    T5_CHECK(juce::GlyphArrangement::getStringWidth(day::painter().font(strip->spaceFont(), day::Face::bold, 0), names[i]) <= box.getWidth() - 4);
    for (int edge : {box.getX(), x - 1}) {
      const auto pt = juce::Point<int>(edge, box.getCentreY());
      help::Spot spot;
      T5_CHECK(strip->helpAt(pt, help::Lang::En, spot) && spot.ref == refs[i] && spot.caption == names[i]);
      T5_CHECK(click(*strip, {edge, pt.y, 1, 1}));
      T5_CHECK(m.space() == i && strip->current() == i && strip->hasKeyboardFocus(false));
    }
    const auto image = strip->createComponentSnapshot(box);
    T5_CHECK(image.isValid());
    int graphite = 0;
    for (int y = 0; y < image.getHeight(); ++y)
      for (int j = 0; j < image.getWidth(); ++j) {
        const auto pixel = image.getPixelAt(j, y);
        T5_CHECK(pixel != day::orange && pixel != day::cyan && pixel != day::violet);
        if (y >= image.getHeight() - 5 && pixel == day::graphite) ++graphite;
      }
    T5_CHECK(graphite >= box.getWidth() / 2);
    T5_CHECK(strip->keyPressed(Key(Key::rightKey)) && m.space() == (i + 1) % 4);
    T5_CHECK(strip->keyPressed(Key(Key::leftKey)) && m.space() == i);
  }
  T5_CHECK(x == strip->getWidth() && m.currentView() == f.view && m.numTabs(3) == 1 && m.numSubContexts(3, 0) == 4);
  T5_CHECK(f.p.encodeCurrentState() == saved && f.p.undoLabel() == u && f.p.redoLabel() == r);
  return true;
}

bool allBars(bool suspended) {
  Fixture f(suspended ? "bar-armed" : "bar-open", suspended);
  T5_CHECK(f.ready());
  for (int width : {960, 1199, 1200, 1279, 1280, 1440, 1920}) {
    Rect peak, panic;
    for (int z : {75, 100, 125, 150}) {
      f.resize(width, 900, z, false);
      std::printf("BAR largeur %d zoom %d suspendu %d\n", width, z, suspended);
      T5_CHECK(tabs(f, suspended, width));
      const auto p = f.m->peakDisplay().getBounds(), b = f.m->panicButton().getBounds();
      if (z == 75) { peak = p; panic = b; }
      T5_CHECK(peak == p && panic == b);
    }
  }
  return true;
}

bool writeImage(MainEditor& m, const std::string& tag, int scale) {
  const auto image = m.createComponentSnapshot(m.getLocalBounds(), true, static_cast<float>(scale));
  const auto file = juce::File::getCurrentWorkingDirectory().getChildFile("preuves").getChildFile(
      juce::String(tag) + "-" + juce::String(scale) + "x.png");
  T5_CHECK(image.isValid() && image.getWidth() == m.getWidth() * scale && image.getHeight() == m.getHeight() * scale);
  {
    auto output = file.createOutputStream();
    T5_CHECK(output && output->openedOk() && juce::PNGImageFormat().writeImageToStream(image, *output));
    output->flush();
    T5_CHECK(output->getStatus().wasOk());
  }
  const auto decoded = juce::ImageFileFormat::loadFrom(file);
  T5_CHECK(decoded.getBounds() == image.getBounds());
  return true;
}

bool reference() {
  Fixture f("facade");
  T5_CHECK(f.ready() && f.scene() && f.pending());
  auto& v = *f.view;
  auto& g = v.grid();
  T5_CHECK(f.m->barHeight() == 76 && v.getBounds() == Rect(0, 0, 1440, 824));
  T5_CHECK(v.patternBox() == Rect(8, 8, 680, 112) && v.transportPlate() == Rect(696, 8, 736, 112));
  T5_CHECK(v.control(Id::TensorEnabled).getBounds() == Rect(821, 14, 110, 26));
  T5_CHECK(g.getBounds() == Rect(8, 128, 1024, 688) && g.sequencerHeight() == 431);
  T5_CHECK(g.getY() + 76 + g.sequencerHeight() + 8 == 643 && g.getBottom() + 76 == 892);
  T5_CHECK(v.pitchBox() == Rect(1040, 128, 392, 214) && v.driftBox() == Rect(1040, 350, 392, 175));
  T5_CHECK(v.compose().getBounds() == Rect(1040, 533, 392, 283));
  for (int n = 0; n < 32; ++n) {
    const auto b = g.cell(Z::Draw, n);
    T5_CHECK(b.getWidth() == 28 && b.getX() + g.getX() == 110 + 28 * n);
  }
  const auto& pattern = g.pattern();
  const auto& gate = pattern.articulation[6];
  T5_CHECK((pattern.steps[6] & 127) == 53 && gate.level == 103 && gate.lengthPercent == 68 && gate.probability == 85);
  T5_CHECK(v.compose().label(C::Execute) == "ALTER A3" && v.tracks().selected() == 0 && g.curve() == -1);
  T5_CHECK(v.seedText() == "0x89ABCDEF" && v.mode().selected() == 1 && !g.bipolar(0));
  for (int k : {1, 2}) T5_CHECK(writeImage(*f.m, "TENSOR-V1", k));
  T5_CHECK(click(g, g.box(Z::CvA)));
  for (int k : {1, 2}) T5_CHECK(writeImage(*f.m, "TENSOR-CV-A", k));
  f.m->showSpace(0);
  for (int k = 0; k < TelemetryWatch::kStalePolls; ++k) f.m->refreshNow();
  f.m->showSpace(3);
  T5_CHECK(!v.readout().live && g.head() < 0);
  f.advance(1);
  f.m->refreshNow();
  T5_CHECK(v.readout().live && g.head() == 12);
  return true;
}
}  // namespace
}  // namespace t5::editor

namespace t5::editor {
namespace {
bool targets(TensorView& v, juce::Viewport* viewport) {
  std::vector<Rect> cells;
  auto& grid = v.grid();
  auto& compose = v.compose();
  int visible = 0, micros = 0;
  auto add = [&](juce::Component& c, Rect rect) {
    cells.push_back(rect + c.getPosition());
  };
  for (auto* c : v.getChildren()) {
    if (!c->isVisible()) continue;
    if (c == &grid) {
      for (int n = 0; n < static_cast<int>(Z::Policy); ++n) {
        const auto z = static_cast<Z>(n);
        const auto box = grid.box(z);
        T5_CHECK(grid.getLocalBounds().contains(box) && grid.zoneAt(box.getCentre()) == z);
        add(grid, box);
      }
    } else if (c == &compose) {
      for (int n = 0; n < static_cast<int>(C::Count); ++n) {
        auto& control = compose.control(static_cast<C>(n));
        if (!control.isVisible()) continue;
        T5_CHECK(!control.getTitle().isEmpty() && compose.getLocalBounds().contains(control.getBounds()));
        add(compose, control.getBounds());
      }
    } else {
      auto* b = asBound(c);
      if (b) {
        ++visible;
        T5_CHECK(isTensorParam(b->boundId()) && c->getTitle() == paramSpec(b->boundId()).name);
        if (!b->textFits()) std::fprintf(stderr, "Texte T5 %s : %s\n", c->getTitle().toRawUTF8(), c->getBounds().toString().toRawUTF8());
        T5_CHECK(b->textFits());
        if (dynamic_cast<ContinuousControl*>(c)) {
          T5_CHECK(c->getWidth() == 64 && c->getHeight() == 74);
          ++micros;
        }
      }
      if (auto* keys = dynamic_cast<TensorKeys*>(c); keys && keys->boundId() == Id::TensorPattern) {
        int presented = 0;
        for (int i = 0; i < 16; ++i) {
          const auto r = keys->keyBox(i);
          if (r.isEmpty()) continue;
          T5_CHECK(r.getWidth() > 0 && keys->getLocalBounds().contains(r));
          ++presented;
          add(*keys, r);
        }
        T5_CHECK(presented == (keys->bank() < 0 ? 16 : 8));
        T5_CHECK((keys->bank() >= 0) == v.button(Cmd::BankA).isVisible());
      } else {
        cells.push_back(c->getBounds());
      }
    }
  }
  T5_CHECK(visible == 29 && micros == 8);
  const auto transport = v.transportPlate();
  auto& enabled = v.control(Id::TensorEnabled);
  T5_CHECK(enabled.isVisible() && enabled.getBounds() == Rect(transport.getX() + 125, transport.getY() + 6, 110, 26));
  T5_CHECK(v.button(Cmd::Help).getX() == transport.getX() + 239);
  T5_CHECK(nonOverlapping(v.getLocalBounds(), cells));
  const auto left = grid.cell(Z::Numbers, 0).getX();
  int x = left;
  for (int col = 0; col < 32; ++col) {
    const auto b = grid.cell(Z::Draw, col);
    T5_CHECK(b.getX() == x && b.getWidth() >= 16);
    for (auto z : {Z::Numbers, Z::Gate, Z::Rest, Z::Tie, Z::MiniA, Z::MiniB, Z::MiniC, Z::MiniD}) {
      const auto a = grid.cell(z, col);
      T5_CHECK(a.getX() == b.getX() && a.getWidth() == b.getWidth() && grid.box(z).contains(a));
    }
    x = b.getRight();
  }
  T5_CHECK(x == grid.box(Z::Draw).getRight());
  if (viewport) {
    auto& port = *viewport;
    T5_CHECK(!port.getHorizontalScrollBar().isVisible() && port.getViewWidth() >= v.getWidth());
    T5_CHECK(v.getWidth() == port.getWidth() - (port.getVerticalScrollBar().isVisible() ? 10 : 0));
    T5_CHECK(v.getHeight() == std::max(port.getViewHeight(), v.minimumHeightFor(v.getWidth())));
    for (auto target : cells) {
      port.setViewPosition(0, target.getY());
      // Une piste continue plus haute que la fenêtre se visite aux deux extrémités.
      T5_CHECK(port.getViewArea().contains(target.getTopLeft()));
      port.setViewPosition(0, target.getBottom() - port.getViewHeight());
      T5_CHECK(port.getViewArea().contains(target.getRight() - 1, target.getBottom() - 1));
    }
    port.setViewPosition(0, 0);
  }
  return true;
}

bool matrix(bool suspended) {
  Fixture f(suspended ? "sizes-paused" : "sizes", suspended);
  T5_CHECK(f.ready());
  auto& v = *f.view;
  auto& g = v.grid();
  auto& m = *f.m;
  const auto saved = f.p.encodeCurrentState();
  int count = 0;
  const auto check = [&](int w, int h, int zoom, bool open) {
    f.resize(w, h, zoom, open);
    auto& port = m.viewport();
    const bool band = w < 1200 || (w - 300) * 100 < 1080 * zoom;
    T5_CHECK(m.inspectorOpen() == open && (!open || m.inspectorBand() == band));
    T5_CHECK(m.authorizeButton().isShowing() == suspended && f.p.autonomySuspended() == suspended);
    T5_CHECK(port.getWidth() == (w - (open && !band ? 300 : 0)) * 100 / zoom);
    T5_CHECK(v.getWidth() >= 620 && v.getWidth() <= port.getWidth());
    T5_CHECK(v.patternBox().getTopLeft() == juce::Point<int>(8, 8));
    const bool wide = v.getWidth() >= 1180;
    T5_CHECK((v.transportPlate().getY() == 8) == wide);
    T5_CHECK(g.getY() == v.transportPlate().getBottom() + 8);
    T5_CHECK(v.pitchBox().getY() == (wide ? g.getY() : g.getBottom() + 8));
    T5_CHECK(v.driftBox().getY() == v.pitchBox().getBottom() + 8);
    T5_CHECK(v.compose().getY() == v.driftBox().getBottom() + 8);
    T5_CHECK(nonOverlapping(v.getLocalBounds(), {v.patternBox(), v.transportPlate(), g.getBounds(), v.pitchBox(),
                                                 v.driftBox(), v.compose().getBounds()}));
    T5_CHECK(targets(v, &port));
    T5_CHECK(click(g, g.box(Z::Page2)) && g.first() == 32 && click(g, g.box(Z::Page1)) && g.first() == 0);
    if (v.button(Cmd::BankA).isVisible()) {
      T5_CHECK(click(v.button(Cmd::BankB)) && v.readout().bank == 1);
      T5_CHECK(click(v.button(Cmd::BankA)) && v.readout().bank == 0);
    }
    T5_CHECK(saved == f.p.encodeCurrentState());
    return true;
  };
  for (auto size : {juce::Point<int>(960, 640), juce::Point<int>(1440, 900), juce::Point<int>(1920, 1200)})
    for (int zoom : {75, 100, 125, 150})
      for (bool open : {false, true}) {
        T5_CHECK(check(size.x, size.y, zoom, open));
        ++count;
        if (size.x != 960 || zoom != 150 || !open) continue;
        for (bool end : {false, true}) {
          m.viewport().setViewPosition(0, end ? v.getHeight() : 0);
          const auto name = std::string("TENSOR-960-150-") + (suspended ? "suspendu" : "autorise") + (end ? "-bas" : "-haut");
          for (int scale : {1, 2}) T5_CHECK(writeImage(m, name, scale));
        }
      }
  T5_CHECK(count == 24);
  for (int w : {1199, 1200, 1279, 1280, 1379, 1380, 1479, 1480, 1489, 1490})
    for (bool open : {false, true}) T5_CHECK(check(w, 900, 100, open));
  T5_CHECK(check(1199, 900, 75, true) && check(1200, 900, 75, true));
  UiContext ctx{f.p, {}};
  TensorView probe(ctx);
  probe.setVisible(true);
  for (int w : {620, 1079, 1080, 1179, 1180}) {
    probe.setSize(w, probe.minimumHeightFor(w));
    for (int i = 0; i < 4; ++i) {
      probe.showSubContext(0, i);
      T5_CHECK(targets(probe, nullptr));
    }
    if (w == 620) T5_CHECK(probe.grid().box(Z::Draw).getWidth() == 512);
  }
  return true;
}
}  // namespace
}  // namespace t5::editor

namespace t5 {
bool barTest() {
  T5_CHECK(editor::allBars(false));
  T5_CHECK(editor::allBars(true));
  return true;
}
bool layTest() {
  T5_CHECK(editor::reference());
  T5_CHECK(editor::matrix(false));
  T5_CHECK(editor::matrix(true));
  return true;
}
}  // namespace t5

namespace t5 {
namespace tips {
using namespace sbd;
using namespace sbd::ui;
using Lang = help::Lang;
using G = help::Gest;
using Z = TensorGrid::Zone;
using C = TensorCompose::Zone;
using B = TensorCommand;
using Id = ParamId;
using S = juce::String;
using Point = juce::Point<int>;
using Component = juce::Component;
S utf(const char* x) { return S::fromUTF8(x); }

// Témoins de T3-AIDE, T5-PLAN § 7 et T5B-PLAN § 4, indépendants du CSV et du générateur.
constexpr help::Text approvedParams[] = {
    {"tensor.timing_division", "MICRO CHOICE", "Division", "Règle la durée d’un pas.", "Rate", "Sets the duration of a step."},
    {"tensor.timing_swing", "NEXUS Micro", "Swing", "Retarde les contretemps des pistes activées.", "Swing", "Delays offbeats on the enabled lanes."},
    {"tensor.curve_a_output", "INTERRUPTEUR", "Sortie CV A", "Active la sortie A vers la matrice.", "CV A Output", "Enables output A to the matrix."},
    {"tensor.curve_b_output", "INTERRUPTEUR", "Sortie CV B", "Active la sortie B vers la matrice.", "CV B Output", "Enables output B to the matrix."},
    {"tensor.curve_c_output", "INTERRUPTEUR", "Sortie CV C", "Active la sortie C vers la matrice.", "CV C Output", "Enables output C to the matrix."},
    {"tensor.curve_d_output", "INTERRUPTEUR", "Sortie CV D", "Active la sortie D vers la matrice.", "CV D Output", "Enables output D to the matrix."},
    {"tensor.pattern", "MICRO CHOICE", "Pattern", "En lecture, change de pattern à la prochaine mesure.", "Pattern", "During playback, switches patterns at the next bar."},
    {"tensor.musical_policy", "MICRO CHOICE", "Politique de Gate", "Choisit le comportement des Gates et des liaisons de notes.", "Gate Policy: Legacy / Logical V1", "Selects how gates and ties behave."},
    {"tensor.mutation_enabled", "INTERRUPTEUR", "Mutation de hauteur", "Active les variations de hauteur à la lecture.", "Pitch Mutation Enabled", "Enables pitch changes during playback."},
    {"tensor.mutation_probability", "NEXUS Micro", "Probabilité de mutation", "Règle la probabilité de modifier une hauteur.", "Pitch Mutation Probability", "Sets the chance of changing a pitch."},
    {"tensor.mutation_range", "NEXUS Micro", "Étendue de mutation", "Limite le déplacement en degrés de la gamme.", "Pitch Mutation Range in Degrees", "Limits pitch movement in scale degrees."},
    {"tensor.mutation_root", "MICRO CHOICE", "Fondamentale", "Choisit la fondamentale de la gamme de mutation.", "Pitch Mutation Root", "Sets the root of the mutation scale."},
    {"tensor.mutation_scale", "MICRO CHOICE", "Gamme", "Choisit les notes admises pour la mutation.", "Pitch Mutation Scale", "Selects the notes available for pitch mutation."},
    {"tensor.master_seed_hi", "NEXUS Micro", "Graine, poids fort", "Règle une moitié de la graine de TENSOR.", "Master Seed High Word", "Sets one half of the TENSOR seed."},
    {"tensor.master_seed_lo", "NEXUS Micro", "Graine, poids faible", "Règle une moitié de la graine de TENSOR.", "Master Seed Low Word", "Sets one half of the TENSOR seed."},
    {"tensor.seed_mode", "MICRO CHOICE", "Mode de graine", "Choisit entre tirages verrouillés et évolutifs.", "Locked or Evolving", "Selects locked or evolving draws."},
    {"tensor.swing_pitch", "INTERRUPTEUR", "Swing des notes", "Applique le Swing aux hauteurs et aux Gates.", "Swing Pitch Gate", "Applies swing to pitch and gate."},
    {"tensor.swing_a", "INTERRUPTEUR", "Swing de la courbe A", "Applique le Swing à la courbe A.", "Swing Curve A", "Applies swing to curve A."},
    {"tensor.swing_b", "INTERRUPTEUR", "Swing de la courbe B", "Applique le Swing à la courbe B.", "Swing Curve B", "Applies swing to curve B."},
    {"tensor.swing_c", "INTERRUPTEUR", "Swing de la courbe C", "Applique le Swing à la courbe C.", "Swing Curve C", "Applies swing to curve C."},
    {"tensor.swing_d", "INTERRUPTEUR", "Swing de la courbe D", "Applique le Swing à la courbe D.", "Swing Curve D", "Applies swing to curve D."},
    {"tensor.resync_mode", "MICRO CHOICE", "Resynchronisation", "Choisit le temps ou la mesure pour le recalage.", "Resync Beat or Bar", "Selects beat or bar for resync."},
    {"tensor.curve_a_enabled", "INTERRUPTEUR", "Variation A", "Active les variations de la courbe A.", "Curve A Variation Enabled", "Enables variation on curve A."},
    {"tensor.curve_a_probability", "NEXUS Micro", "Probabilité A", "Règle la probabilité d’exciter la dérive de A.", "Curve A Excitation Probability", "Sets the chance of exciting drift on curve A."},
    {"tensor.curve_a_deviation", "NEXUS Micro", "Déviation A", "Règle l’amplitude de la dérive de A.", "Curve A Drift Deviation", "Sets the drift deviation of curve A."},
    {"tensor.curve_a_speed", "MICRO CHOICE", "Demi-vie A", "Règle la demi-vie de la dérive de A en noires.", "Curve A Drift Half Life", "Sets the drift half-life of curve A in quarter notes."},
    {"tensor.curve_a_polarity", "MICRO CHOICE", "Polarité A", "Choisit une sortie A unipolaire ou bipolaire.", "Curve A UNI or BI", "Selects unipolar or bipolar output for curve A."},
    {"tensor.curve_a_level", "NEXUS Micro", "Niveau A", "Règle le niveau de sortie de A.", "Curve A Output Level", "Sets the output level of curve A."},
    {"tensor.curve_b_enabled", "INTERRUPTEUR", "Variation B", "Active les variations de la courbe B.", "Curve B Variation Enabled", "Enables variation on curve B."},
    {"tensor.curve_b_probability", "NEXUS Micro", "Probabilité B", "Règle la probabilité d’exciter la dérive de B.", "Curve B Excitation Probability", "Sets the chance of exciting drift on curve B."},
    {"tensor.curve_b_deviation", "NEXUS Micro", "Déviation B", "Règle l’amplitude de la dérive de B.", "Curve B Drift Deviation", "Sets the drift deviation of curve B."},
    {"tensor.curve_b_speed", "MICRO CHOICE", "Demi-vie B", "Règle la demi-vie de la dérive de B en noires.", "Curve B Drift Half Life", "Sets the drift half-life of curve B in quarter notes."},
    {"tensor.curve_b_polarity", "MICRO CHOICE", "Polarité B", "Choisit une sortie B unipolaire ou bipolaire.", "Curve B UNI or BI", "Selects unipolar or bipolar output for curve B."},
    {"tensor.curve_b_level", "NEXUS Micro", "Niveau B", "Règle le niveau de sortie de B.", "Curve B Output Level", "Sets the output level of curve B."},
    {"tensor.curve_c_enabled", "INTERRUPTEUR", "Variation C", "Active les variations de la courbe C.", "Curve C Variation Enabled", "Enables variation on curve C."},
    {"tensor.curve_c_probability", "NEXUS Micro", "Probabilité C", "Règle la probabilité d’exciter la dérive de C.", "Curve C Excitation Probability", "Sets the chance of exciting drift on curve C."},
    {"tensor.curve_c_deviation", "NEXUS Micro", "Déviation C", "Règle l’amplitude de la dérive de C.", "Curve C Drift Deviation", "Sets the drift deviation of curve C."},
    {"tensor.curve_c_speed", "MICRO CHOICE", "Demi-vie C", "Règle la demi-vie de la dérive de C en noires.", "Curve C Drift Half Life", "Sets the drift half-life of curve C in quarter notes."},
    {"tensor.curve_c_polarity", "MICRO CHOICE", "Polarité C", "Choisit une sortie C unipolaire ou bipolaire.", "Curve C UNI or BI", "Selects unipolar or bipolar output for curve C."},
    {"tensor.curve_c_level", "NEXUS Micro", "Niveau C", "Règle le niveau de sortie de C.", "Curve C Output Level", "Sets the output level of curve C."},
    {"tensor.curve_d_enabled", "INTERRUPTEUR", "Variation D", "Active les variations de la courbe D.", "Curve D Variation Enabled", "Enables variation on curve D."},
    {"tensor.curve_d_probability", "NEXUS Micro", "Probabilité D", "Règle la probabilité d’exciter la dérive de D.", "Curve D Excitation Probability", "Sets the chance of exciting drift on curve D."},
    {"tensor.curve_d_deviation", "NEXUS Micro", "Déviation D", "Règle l’amplitude de la dérive de D.", "Curve D Drift Deviation", "Sets the drift deviation of curve D."},
    {"tensor.curve_d_speed", "MICRO CHOICE", "Demi-vie D", "Règle la demi-vie de la dérive de D en noires.", "Curve D Drift Half Life", "Sets the drift half-life of curve D in quarter notes."},
    {"tensor.curve_d_polarity", "MICRO CHOICE", "Polarité D", "Choisit une sortie D unipolaire ou bipolaire.", "Curve D UNI or BI", "Selects unipolar or bipolar output for curve D."},
    {"tensor.curve_d_level", "NEXUS Micro", "Niveau D", "Règle le niveau de sortie de D.", "Curve D Output Level", "Sets the output level of curve D."},
    {"tensor.enabled", "INTERRUPTEUR", "TENSOR On/Off", "Active les notes et les quatre courbes de TENSOR. Sur OFF, le clavier reste actif et les mémoires restent modifiables.",
     "TENSOR On/Off", "Turns on TENSOR notes and all four curves. When off, you can still play the keyboard and edit the patterns."},
};
struct Example { const char *ref, *name, *fr, *en; };
constexpr Example approvedT5[]{
  {"ui.bar.tab.tensor", "TENSOR", "Ouvre le séquenceur du morceau.", "Opens the song’s sequencer."},
  {"ui.t5.bank", "A / B", "Affiche les huit mémoires de la banque choisie.", "Shows the eight memories in the selected bank."},
  {"ui.t5.edit", "EDIT", "Cliquez pour choisir la mémoire à modifier. Un clic droit propose Copier et Coller.", "Click to choose the memory to edit. Right-click for Copy and Paste."},
  {"ui.t5.play", "PLAY", "Indique la mémoire en cours de lecture.", "Shows which memory is playing."},
  {"ui.t5.next", "NEXT", "Indique la mémoire en attente de lecture.", "Shows which memory will play next."},
  {"ui.t5.follow", "EDIT FOLLOWS PLAY", "Affiche la mémoire jouée dès qu’elle prend le relais.", "Switches editing to the new memory when it starts playing."},
  {"ui.t5.copy", "COPY", "Copie la mémoire éditée dans cette instance de TENSOR.", "Copies the edited memory within this instance of TENSOR."},
  {"ui.t5.paste", "PASTE", "Remplace toute la mémoire éditée, même si la copie est vide.", "Replaces the entire edited memory, even with a blank copy."},
  {"ui.t5.length", "LENGTH", "Règle le nombre de pas joués. Les autres pas restent en mémoire.", "Sets how many steps play. Hidden steps are kept."},
  {"ui.t5.origin", "HOST / RUN", "Indique si l’hôte ou TENSOR dirige la lecture.", "Shows whether the host or TENSOR controls playback."},
  {"ui.t5.step", "STEP", "Indique le pas en cours de lecture.", "Shows the step currently playing."},
  {"ui.t5.gate_out", "GATE OUT", "Affiche le niveau du Gate de TENSOR.", "Shows TENSOR’s current gate level."},
  {"ui.t5.run", "RUN", "Lance ou arrête la lecture locale. Si l’hôte joue, suspend ou reprend TENSOR.", "Starts or stops local playback. While the host plays, pauses or resumes TENSOR."},
  {"ui.t5.reset", "RESET", "Relance la séquence au début en local ou à la position de l’hôte. La demande en attente est conservée.", "Restarts locally from the beginning or at the host position. Keeps the queued memory change."},
  {"ui.t5.resync", "RESYNC", "Demande un recalage sur le prochain temps ou la prochaine mesure.", "Requests alignment to the next beat or bar."},
  {"ui.t5.status", "STATUS", "Indique si le recalage est en attente, appliqué, indisponible ou au repos.", "Shows whether resync is pending, applied, unavailable or idle."},
  {"ui.t5.help", "HELP", "Affiche les explications au survol dans TENSOR.", "Shows tips when you point at controls in TENSOR."},
  {"ui.t5.keys", "KEYS", "Dessinez les hauteurs sans changer les silences ni les articulations.", "Draw pitches while keeping rests and articulations."},
  {"ui.t5.cv", "CV {A–D}", "Cliquez ou glissez pour dessiner la courbe {A}.", "Click or drag to draw curve {A}."},
  {"ui.t5.oct", "OCT − / +", "Décale la vue d’une octave sans transposer les notes.", "Moves the view by one octave without transposing the notes."},
  {"ui.t5.page", "01–32 / 33–64", "Affiche cette page et quitte le suivi de page.", "Shows this page and turns off page following."},
  {"ui.t5.page_follow", "FOLLOW", "Suit la page jouée quand EDIT et PLAY coïncident.", "Follows the playing page when EDIT and PLAY match."},
  {"ui.t5.step_number", "STEP", "Cliquez sur un numéro pour modifier les valeurs de ce pas.", "Click a step number to edit its values."},
  {"ui.t5.note", "NOTE − / +", "Déplace la note choisie d’un demi-ton.", "Moves the selected note by one semitone."},
  {"ui.t5.gate", "GATE", "Choisissez le niveau, la durée ou la probabilité, puis dessinez sur les barres.", "Choose level, length or probability, then draw across the bars."},
  {"ui.t5.level", "LEVEL", "Règle la vélocité du pas choisi.", "Sets the velocity of the selected step."},
  {"ui.t5.step_length", "LENGTH", "Règle la durée du Gate en pourcentage du pas.", "Sets gate length as a percentage of the step."},
  {"ui.t5.probability", "PROBABILITY", "Règle la probabilité de jouer le pas choisi.", "Sets the chance of playing the selected step."},
  {"ui.t5.rest", "REST", "Cliquez ou glissez pour couper ou rétablir les notes sans effacer leur hauteur.", "Click or drag to mute or restore notes while keeping their pitches."},
  {"ui.t5.tie", "TIE", "Relie deux notes actives consécutives, y compris de la dernière à la première.", "Ties adjacent active notes, including the last and first."},
  {"ui.t5.curves", "CURVES", "Affiche les valeurs enregistrées au pas choisi, avant variation.", "Shows stored values at the selected step before variation."},
  {"ui.t5.observed", "OBSERVED STEP", "Indique le dernier pas visité par cette courbe.", "Shows the last step visited by this curve."},
  {"ui.t5.values", "ORIGINAL / GENERATED", "Compare la valeur d’origine à la valeur après variation, avant la sortie.", "Compares the original value with the varied value before output."},
  {"ui.t5.drift", "A / B / C / D", "Choisit la courbe à régler sans changer la vue de la grille.", "Selects the curve to adjust while keeping the grid view."},
  {"ui.t5.mode", "STEPPED / LINEAR", "Maintient chaque valeur ou relie les points de cette mémoire.", "Holds each value or joins the points in this memory."},
  {"ui.t5.seed", "MASTER SEED", "Réunit les deux moitiés de la graine en une valeur hexadécimale.", "Shows both halves of the seed as one hexadecimal value."},
  {"ui.t5.action", "RANDOM / ALTER", "Affiche les réglages de l’action sans la lancer.", "Shows settings for the action without running it."},
  {"ui.t5.random", "RANDOM {A3}", "Génère de nouvelles données dans la portée choisie de {A3}.", "Generates new data in the selected scope of {A3}."},
  {"ui.t5.alter", "ALTER {A3}", "Modifie une partie des données dans la portée choisie de {A3}.", "Changes some of the data in the selected scope of {A3}."},
  {"ui.t5.random.all", "RANDOM · ALL", "Génère les notes, les Gates et toutes les courbes prises en charge.", "Generates notes, gates and all supported curves."},
  {"ui.t5.random.keys", "RANDOM · KEYS", "Génère uniquement les hauteurs.", "Generates pitches only."},
  {"ui.t5.random.gate", "RANDOM · GATE", "Génère uniquement le rythme et les articulations.", "Generates rhythm and articulations only."},
  {"ui.t5.random.cv", "RANDOM · CV {A–D}", "Génère uniquement les valeurs de la courbe {A}.", "Generates values for curve {A} only."},
  {"ui.t5.alter.all", "ALTER · ALL", "Modifie une partie des notes, Gates et courbes prises en charge.", "Changes some notes, gates and supported curve values."},
  {"ui.t5.alter.keys", "ALTER · KEYS", "Modifie uniquement certaines hauteurs.", "Changes some pitches only."},
  {"ui.t5.alter.gate", "ALTER · GATE", "Modifie uniquement certains rythmes et articulations.", "Changes some rhythms and articulations only."},
  {"ui.t5.alter.cv", "ALTER · CV {A–D}", "Modifie certaines valeurs de la seule courbe {A}.", "Changes some values on curve {A} only."},
  {"ui.t5.pitch_mode", "MUSICAL / FREE", "En mode libre, seules les limites de hauteur restent imposées aux notes.", "In Free mode, only the pitch limits constrain notes."},
  {"ui.t5.amount", "AMOUNT", "Dose l’altération dans la portée choisie.", "Sets the amount of change in the selected scope."},
  {"ui.t5.curve", "CURVE", "Choisit des valeurs aléatoires ou adoucies pour les courbes composées.", "Chooses random or smoothed values for generated curves."},
  {"ui.t5.range", "MIDI RANGE · LOW / HIGH", "Fixe les notes extrêmes. Les touches − et + avancent d’un demi-ton, ou d’une octave avec Maj.", "Sets the note limits. Use − and + for semitones or hold Shift for octaves."},
  {"ui.t5.root", "ROOT", "Choisit la fondamentale du filtre de composition.", "Sets the root of the composition scale filter."},
  {"ui.t5.scale", "SCALE FILTER", "Limite les notes composées à la gamme choisie.", "Limits generated notes to the selected scale."},
  {"ui.t5.density", "DENSITY", "Règle la proportion de pas joués.", "Sets the proportion of active steps."},
  {"ui.t5.composition_tie", "TIE", "Règle la probabilité de lier des notes voisines.", "Sets the chance of tying adjacent notes."},
  {"ui.t5.diagnostic", "DIAG EXPORT", "Enregistre un diagnostic local sans notes ni données personnelles.", "Saves a local diagnostic report without notes or personal data."},
};
constexpr Example approvedLines[]{
  {"gest.t5.micro", "", "Glisser verticalement. Maj pour affiner. Entrée pour saisir. Double-clic sur le corps pour rétablir le défaut.", "Drag vertically. Hold Shift for fine adjustment. Press Return to type. Double-click the knob to reset."},
  {"gest.t5.action", "", "Clic, Entrée ou Espace.", "Click, Return or Space."},
  {"gest.t5.stroke", "", "Glisser pour dessiner. Relâcher pour valider. Échap pour annuler.", "Drag to draw. Release to apply. Press Escape to cancel."},
  {"state.t5.ineffective", "", "Sans effet dans ce contexte.", "No effect in this context."},
  {"state.t5.tie", "", "Les deux notes doivent être actives dans la boucle.", "Both notes must be active in the loop."},
};
static_assert(std::size(approvedParams) == 46 + 1 && std::size(approvedT5) == 56 && std::size(approvedLines) == 5);

struct Bench {
  std::unique_ptr<SubdestrucktProcessor> p;
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  TensorView* view = nullptr;
  help::TooltipWindow* tips = nullptr;
  TabStrip* tabs = nullptr;
  Bench(const char* dir, int width) {
    p = std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / dir).string());
    p->prepareToPlay(48000, 64);
    host.setBounds(0, 0, width, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (!m) return;
    m->setBounds(0, 0, width, 900);
    host.addAndMakeVisible(*m);
    m->setZoomPercent(100);
    m->setInspectorOpen(false);
    m->showSubTab(3, 0);
    m->refreshLayout();
    m->refreshNow();
    view = dynamic_cast<TensorView*>(m->currentView());
    for (auto* child : m->getChildren()) if (auto* t = dynamic_cast<help::TooltipWindow*>(child)) tips = t;
    for (auto* child : m->barComponent().getChildren())
      if (auto* t = dynamic_cast<TabStrip*>(child); t && t->count() == 4 && t->name(3) == "TENSOR") tabs = t;
  }
  ~Bench() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  bool ready() const { return view && tips && tabs && m->context().helpBubbles && view->isShowing(); }
  bool toggle() {
    const auto old = view->readout().help;
    const auto state = p->snapshotState();
    T5_CHECK(view->button(B::Help).keyPressed(juce::KeyPress(juce::KeyPress::returnKey)));
    T5_CHECK(view->readout().help != old && p->snapshotState() == state);
    return true;
  }
  bool off(Component& c) {
    T5_CHECK(!help::localHelpAllowed(c));
    for (auto lang : {Lang::Fr, Lang::En})
      T5_CHECK(help::bubbleFor(m->context(), c, c.getLocalBounds().getCentre(), lang).isEmpty());
    T5_CHECK(tips->getTipFor(c).isEmpty());
    for (auto* child : c.getChildren()) T5_CHECK(off(*child));
    return true;
  }
};

struct Checks {
  SymbioticLook look;
  std::set<S> visited, all;
  std::set<ParamId> params;
  int variants = 0;
  bool fit(const S& tip) {
    T5_CHECK(help::isComposed(tip));
    const auto text = help::plainText(tip);
    T5_CHECK(text.isNotEmpty() && !text.contains("ui.") && !text.containsAnyOf("{}"));
    for (int i = 0; i < kNumParams; ++i) T5_CHECK(!text.contains(paramSpec(i).stableId));
    const auto box = look.getTooltipBounds(tip, {2000, 2000}, {0, 0, 4000, 4000});
    const auto tl = SymbioticLook::tooltipLayout(tip);
    T5_CHECK(tl.getWidth() > 0 && tl.getWidth() <= 360.f && tl.getHeight() > 0);
    T5_CHECK(box.getWidth() == int(std::ceil(tl.getWidth())) + 2 * SymbioticLook::kTooltipPadX);
    T5_CHECK(box.getHeight() == int(std::ceil(tl.getHeight())) + 2 * SymbioticLook::kTooltipPadY);
    // Même témoin d'encre que T3-AIDE-01, avec 60 points sous la dernière ligne.
    juce::Image image(juce::Image::ARGB, box.getWidth(), box.getHeight() + 60, true);
    juce::Graphics g(image);
    look.drawTooltip(g, tip, box.getWidth(), image.getHeight());
    const auto bg = tok::carbon;
    for (int y = image.getHeight() - 4; y >= 3; --y)
      for (int x = 4; x < image.getWidth() - 4; ++x) {
        const auto c = image.getPixelAt(x, y);
        if (std::abs(int(c.getRed()) - bg.getRed()) + std::abs(int(c.getGreen()) - bg.getGreen()) +
            std::abs(int(c.getBlue()) - bg.getBlue()) > 60) {
          T5_CHECK(y <= box.getHeight() - 2);
          return true;
        }
      }
    return false;
  }
  bool corpus() {
    T5_CHECK(SymbioticLook::kTooltipTextMaxW == 360.f);
    int index = kNumSoundParams;
    for (const auto& a : approvedParams) {
      const auto* t = help::find(a.ref);
      T5_CHECK(S(a.ref) == paramSpec(index++).stableId && t && utf(t->family) == utf(a.family));
      T5_CHECK(utf(t->nameFr) == utf(a.nameFr) && utf(t->phraseFr) == utf(a.phraseFr));
      T5_CHECK(utf(t->nameEn) == utf(a.nameEn) && utf(t->phraseEn) == utf(a.phraseEn));
      for (auto lang : {Lang::Fr, Lang::En})
        for (bool worst : {false, true}) {
          help::Spot s;
          s.ref = a.ref;
          s.caption = "CAPTION";
          s.gest = S(a.family) == "INTERRUPTEUR" ? G::Switch : S(a.family) == "MICRO CHOICE" ? G::Choice : G::Knob;
          if (worst) {
            s.gest = G::Knob;
            s.modulated = true;
            s.states = {help::inactiveLine("no route: depth kept, no effect", lang), help::learnLine(127, lang)};
          }
          const auto tip = help::compose(s, lang);
          T5_CHECK(help::lines(tip).phrase == utf(lang == Lang::Fr ? a.phraseFr : a.phraseEn) && fit(tip));
          ++variants;
        }
    }
    T5_CHECK(variants == 188 && index == kTensorEnd);
    for (const auto& a : approvedT5) {
      const S name = utf(a.name);
      const int count = name.contains("{A3}") ? 16 : name.contains("{") ? 4 : 1;
      for (int i = 0; i < count; ++i) {
        const auto part = count == 16 ? S(i < 8 ? "A" : "B") + S(i % 8 + 1) :
                          count == 4 ? S::charToString('A' + i) : S();
        const auto ref = S(a.ref) + (count > 1 ? "." + part.toLowerCase() : S());
        T5_CHECK(all.insert(ref).second);
        const auto* t = help::find(ref);
        const auto title = name.replace("{A3}", part).replace(utf("{A–D}"), part);
        T5_CHECK(t && utf(t->nameFr) == title && utf(t->nameEn) == title);
        T5_CHECK(utf(t->phraseFr) == utf(a.fr).replace("{A3}", part).replace("{A}", part));
        T5_CHECK(utf(t->phraseEn) == utf(a.en).replace("{A3}", part).replace("{A}", part));
      }
    }
    // A2 : les fiches WAVETABLE suivent le corpus historique, sans le remplacer.
    const auto& texts = help::texts();
    const auto legacy = 979 + all.size() + 1;
    T5_CHECK(all.size() == 95 && legacy == 1075 && texts.size() == legacy + 34 + 135 + 17 + 10 + 12 + 14 + 6);
    T5_CHECK(help::find("tensor.enabled") == &texts[legacy - 1]);
    const char* added[] = {
        "map", "cell", "size", "position", "blend", "edges",
        "views", "wave", "harmonics", "prism", "chain", "start",
        "spectral", "phase", "read", "shape", "slots", "meter",
        "order", "dose", "compare", "illustration", "warning", "stages",
        "tuning", "restart", "sync", "character", "level", "conditions",
        "values", "result", "source", "off",
    };
    auto next = legacy;
    for (auto key : added) {
      const auto* t = help::find(S("ui.u1.wt.") + key);
      T5_CHECK(next < texts.size() && t == &texts[next]);
      T5_CHECK(utf(t->nameFr).isNotEmpty() && utf(t->phraseFr).isNotEmpty());
      T5_CHECK(utf(t->nameEn).isNotEmpty() && utf(t->phraseEn).isNotEmpty());
      ++next;
    }
    T5_CHECK(next == legacy + 34 && !help::find("ui.u1.fm.prism"));
    for (int i = 0; i < 135; ++i, ++next) {
      const auto& t = texts[next];
      T5_CHECK(utf(t.ref).startsWith("ui.u1.fm.") && help::find(utf(t.ref)) == &t);
      T5_CHECK(*t.nameFr && *t.phraseFr && *t.nameEn && *t.phraseEn);
    }
    for (int i=0;i<17;i++,++next) {
      const auto& t=texts[next];
      T5_CHECK(utf(t.ref).startsWith("ui.u1.cross.") && help::find(utf(t.ref))==&t);
      T5_CHECK(*t.nameFr && *t.phraseFr && *t.nameEn && *t.phraseEn);
    }
    T5_CHECK(next == legacy + 34 + 135 + 17);
    for (auto key : {"module", "colours", "wt", "fm", "global", "actions", "full", "open",
                     "order", "wave"}) {
      const auto* t = help::find(S("ui.u1.process.") + key);
      T5_CHECK(next < texts.size() && t == &texts[next]);
      T5_CHECK(*t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
      ++next;
    }
    T5_CHECK(next == legacy + 34 + 135 + 17 + 10);
    for (auto key : {"env.tiles","env.zoom","lfo.tiles","lfo.shapes","lfo.motion","random.tiles",
                     "random.motion","env.destinations","links","random.output","random.chaos","random.follower"}) {
      const auto* t = help::find(S("ui.u1.mod.") + key);
      T5_CHECK(next < texts.size() && t == &texts[next]);
      T5_CHECK(*t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
      ++next;
    }
    T5_CHECK(next == legacy + 34 + 135 + 17 + 10 + 12);
    for (auto key : {"mx.network","mx.badge","mx.split","mx.effect","mx.via","mx.smooth","mx.rate","mx.lock","mx.remove","mx.family","mx.range","mx.filter","mx.search","mx.count"}) {
      const auto* t = help::find(S("ui.u1.") + key);
      T5_CHECK(next < texts.size() && t == &texts[next]);
      T5_CHECK(*t->nameFr && *t->phraseFr && *t->nameEn && *t->phraseEn);
      ++next;
    }
    T5_CHECK(next == 1297);
    for (const auto* chain : {"wt", "fm", "gl"}) {
      const auto name = S(chain) == "gl" ? S("GLOBAL") : S(chain).toUpperCase();
      for (bool shift : {false,true}) {
        const auto key = S("flt.") + chain + (shift ? ".shift" : ".vowel");
        const auto* t = help::find(key);
        T5_CHECK(t && t == &texts[next++] && utf(t->ref) == key && utf(t->family) == "NEXUS Micro");
        T5_CHECK(utf(t->nameFr) == (shift ? utf("Décalage des formants ") : S("Voyelle du filtre ")) + name);
        T5_CHECK(utf(t->nameEn) == name + (shift ? " formant shift" : " filter vowel"));
        T5_CHECK(utf(t->phraseFr) == utf(shift ?
          "Déplacez les trois résonances ensemble. À +12, leurs fréquences doublent sans changer la note jouée." :
          "Glissez de A à OU en passant par È, É, I, U, EU et O. Dans MATRIX, reliez un LFO lent à VOWEL pour faire parler le son."));
        T5_CHECK(utf(t->phraseEn) == utf(shift ?
          "Move all three resonances together. At +12 their frequencies double while the played note stays the same." :
          "Glide from A to OU through È, É, I, U, EU and O. In MATRIX, route a slow LFO to VOWEL for a talking sound."));
      }
    }
    T5_CHECK(next == 1303 && next == texts.size());
    for (const auto& a : approvedLines)
      T5_CHECK(help::line(a.ref, Lang::Fr) == utf(a.fr) && help::line(a.ref, Lang::En) == utf(a.en));
    return true;
  }

  bool check(Bench& b, Component& c, Point where, const S& ref, G gesture, const S& state = {},
             bool ineffective = false, bool refused = false) {
    T5_CHECK(c.isShowing() && c.getLocalBounds().contains(where));
    const auto* t = help::find(ref);
    T5_CHECK(t);
    for (auto lang : {Lang::Fr, Lang::En}) {
      help::Spot s;
      auto& ctx = b.m->context();
      const bool found = help::spotFor(ctx, c, where, lang, s);
      if (!found || ref != s.ref || gesture != s.gest)
        std::fprintf(stderr, "  T5-HELP %s attendu %s / %d obtenu %s / %d\n", c.getTitle().toRawUTF8(),
                     ref.toRawUTF8(), int(gesture), s.ref.toRawUTF8(), int(s.gest));
      T5_CHECK(found && ref == s.ref && gesture == s.gest);
      const auto tip = help::bubbleFor(ctx, c, where, lang);
      const auto lines = help::lines(tip);
      T5_CHECK(lines.name.isNotEmpty() && lines.phrase == utf(lang == Lang::Fr ? t->phraseFr : t->phraseEn));
      T5_CHECK(lines.gestures == help::gestures(gesture, lang));
      if (state.isNotEmpty()) T5_CHECK(lines.states.contains(state));
      T5_CHECK(lines.states.contains(help::line("state.t5.ineffective", lang)) == ineffective);
      T5_CHECK(lines.states.contains(help::line("state.t5.tie", lang)) == refused);
      T5_CHECK(fit(tip));
    }
    if (ref.startsWith("ui.")) visited.insert(ref);
    return true;
  }
  bool control(Bench& b, Component& c, const S& ref, G gesture = G::TensorAction, const S& state = {},
               bool ineffective = false) {
    return check(b, c, c.getLocalBounds().getCentre(), ref, gesture, state, ineffective);
  }
  bool bar(Bench& b) {
    return check(b, *b.tabs, b.tabs->tabBox(3).getCentre().toInt(), "ui.bar.tab.tensor", G::Tabs);
  }
  bool registry(Bench& b) {
    auto& view = *b.view;
    for (int lane = 0; lane < 4; ++lane) {
      b.m->showSubContext(3, 0, lane);
      T5_CHECK(view.tracks().selected() == lane);
      int count = 0;
      for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
        const auto id = static_cast<Id>(i);
        auto& c = view.control(id);
        if (!c.isShowing()) continue;
        const auto& spec = paramSpec(id);
        const auto g = spec.type == ParamType::Int ? G::TensorMicro : G::TensorAction;
        S choice;
        if (spec.type == ParamType::Choice) choice = choiceLabel(id, b.p->snapshotState().params.choice(id));
        T5_CHECK(control(b, c, spec.stableId, g, choice));
        params.insert(id);
        ++count;
      }
      T5_CHECK(count == 29);
    }
    T5_CHECK(params.size() == 47);
    auto& scale = view.control(Id::TensorMutationScale);
    auto* bound = asBound(&scale);
    T5_CHECK(bound);
    bound->userSet(11.f);
    b.m->refreshNow();
    T5_CHECK(control(b, scale, "tensor.mutation_scale", G::TensorAction, "Melodic Minor Ascending"));
    return true;
  }
  bool panels(Bench& b, Bench& compact) {
    auto& view = *b.view;
    constexpr const char* refs[]{"edit", "copy", "paste", "length", "length", "follow", "run", "reset",
                                  "resync", "help", "bank", "bank"};
    static_assert(std::size(refs) == static_cast<std::size_t>(B::Count));
    for (int i = 0; i < int(B::Count); ++i) {
      auto& rig = i >= int(B::BankA) ? compact : b;
      T5_CHECK(control(rig, rig.view->button(static_cast<B>(i)), S("ui.t5.") + refs[i]));
    }
    const auto memory = view.memoryBox(), transport = view.transportBox();
    T5_CHECK(check(b, view, {memory.getX() + 10, memory.getCentreY()}, "ui.t5.play", G::None));
    T5_CHECK(check(b, view, {memory.getRight() - 10, memory.getCentreY()}, "ui.t5.next", G::None));
    T5_CHECK(check(b, view, {transport.getX() + 10, transport.getCentreY()}, "ui.t5.origin", G::None));
    T5_CHECK(check(b, view, transport.getCentre(), "ui.t5.step", G::None));
    T5_CHECK(check(b, view, {transport.getRight() - 10, transport.getCentreY()}, "ui.t5.gate_out", G::None));
    T5_CHECK(check(b, view, view.statusBox().getCentre(), "ui.t5.status", G::None));
    T5_CHECK(check(b, view, view.lengthBox().getCentre(), "ui.t5.length", G::None));
    T5_CHECK(check(b, view, view.seedBox().getCentre(), "ui.t5.seed", G::None));
    T5_CHECK(check(b, view, view.keyboardBox().getCentre(), "tensor.mutation_scale", G::None));
    for (int i = 0; i < 4; ++i)
      T5_CHECK(check(b, view.tracks(), view.tracks().keyBox(i).getCentre(), "ui.t5.drift", G::TensorAction));
    for (int i = 0; i < 2; ++i)
      T5_CHECK(check(b, view.mode(), view.mode().keyBox(i).getCentre(), "ui.t5.mode", G::TensorAction));
    return true;
  }

  bool grid(Bench& b) {
    auto& grid = b.view->grid();
    constexpr const char* refs[]{"keys", "cv.a", "cv.b", "cv.c", "cv.d", "oct", "oct", "page", "page",
                                  "page_follow", "step_number", "keys", "gate", "gate", "rest", "tie", "note", "note",
                                  "level", "level", "step_length", "step_length", "probability", "probability"};
    static_assert(std::size(refs) == static_cast<std::size_t>(Z::Policy));
    T5_CHECK(grid.curve() == -1);
    for (int i = 0; i < int(Z::Policy); ++i) {
      const auto z = static_cast<Z>(i);
      const auto gesture = z == Z::Gate || z == Z::Rest || z == Z::Tie || z == Z::Draw ? G::TensorStroke : G::TensorAction;
      T5_CHECK(check(b, grid, grid.box(z).getCentre(), S("ui.t5.") + refs[i], gesture, {}, false, z == Z::Tie));
    }
    for (int n = 0; n < 4; ++n) {
      auto mini = static_cast<Z>(int(Z::MiniA) + n);
      T5_CHECK(check(b, grid, grid.box(mini).getCentre(), "ui.t5.curves", G::None));
      const auto pos = grid.box(static_cast<Z>(n + 1)).toFloat().getCentre();
      const auto now = juce::Time::getCurrentTime();
      juce::MouseEvent event(juce::Desktop::getInstance().getMainMouseSource(), pos,
          juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0, 0, 0, 0, 0, &grid, &grid, now, pos, now, 1, false);
      grid.mouseDown(event);
      grid.mouseUp(event);
      T5_CHECK(grid.curve() == n);
      const auto draw = grid.box(Z::Draw);
      T5_CHECK(check(b, grid, draw.getCentre(), S("ui.t5.") + refs[n + 1], G::TensorStroke));
      const int x = grid.box(Z::FieldMenu).getCentreX();
      T5_CHECK(check(b, grid, {x, draw.getY() + 16}, "ui.t5.observed", G::None));
      for (int y : {draw.getCentreY(), draw.getBottom() - 16})
        T5_CHECK(check(b, grid, {x, y}, "ui.t5.values", G::None));
    }
    return true;
  }

  bool composition(Bench& b) {
    auto& panel = b.view->compose();
    const juce::KeyPress activate(juce::KeyPress::returnKey);
    for (bool alter : {false, true}) {
      auto& tab = panel.control(alter ? C::Alter : C::Random);
      T5_CHECK(tab.keyPressed(activate) && panel.altering() == alter);
      T5_CHECK(control(b, tab, "ui.t5.action"));
      const S prefix = alter ? "ui.t5.alter." : "ui.t5.random.";
      for (int i = 0; i < 16; ++i) {
        if (b.p->tensorEditTarget() != i) T5_CHECK(b.p->selectTensorMemory(i));
        b.view->refreshState();
        const auto which = S(i < 8 ? "a" : "b") + S(i % 8 + 1);
        T5_CHECK(control(b, panel.control(C::Execute), prefix + which));
      }
      if (alter) {
        T5_CHECK(control(b, panel.control(C::Amount), "ui.t5.amount", G::TensorMicro));
        T5_CHECK(control(b, panel.control(C::Musical), "ui.t5.pitch_mode"));
        T5_CHECK(control(b, panel.control(C::Free), "ui.t5.pitch_mode"));
      }
      const char* scope[]{"all", "keys", "gate", "cv.a", "cv.b", "cv.c", "cv.d"};
      for (int i = 0; i < 7; ++i) {
        auto& button = panel.control(static_cast<C>(int(C::All) + i));
        T5_CHECK(button.keyPressed(activate) && panel.scope() == i);
        T5_CHECK(control(b, button, prefix + scope[i]));
        T5_CHECK(control(b, panel.control(C::Curve), "ui.t5.curve", G::TensorAction, "Random", i == 1 || i == 2));
        for (auto z : {C::Range, C::LowMinus, C::LowPlus, C::HighMinus, C::HighPlus})
          T5_CHECK(control(b, panel.control(z), "ui.t5.range", G::TensorAction, {}, i >= 2));
        for (auto z : {C::Density, C::Tie})
          T5_CHECK(control(b, panel.control(z), z == C::Density ? "ui.t5.density" : "ui.t5.composition_tie",
                           G::TensorMicro, {}, i != 0 && i != 2));
        T5_CHECK(control(b, panel.control(C::Root), "ui.t5.root", G::TensorAction, "C", i >= 2));
        T5_CHECK(control(b, panel.control(C::Scale), "ui.t5.scale", G::TensorAction, "Ionian", i >= 2));
      }
    }
    T5_CHECK(panel.choose(C::Scale, 11));
    T5_CHECK(control(b, panel.control(C::Scale), "ui.t5.scale", G::TensorAction, "Melodic Minor Ascending", true));
    T5_CHECK(control(b, panel.control(C::Free), "ui.t5.pitch_mode", G::TensorAction, {}, true));
    T5_CHECK(control(b, panel.control(C::Diagnostic), "ui.t5.diagnostic"));
    return true;
  }

  bool run() {
    T5_CHECK(corpus());
    Bench a("tips-a", 1440), b("tips-b", 960);
    T5_CHECK(a.ready() && b.ready());
    const auto pref = help::Prefs::language();
    const auto generation = help::Prefs::generation();
    // L'enfant porte intentionnellement une infobulle JUCE. Elle ne doit
    // jamais contourner la garde locale, ni masquer la bulle du parent.
    struct Legacy final : Component, juce::SettableTooltipClient {} child;
    auto& rate = a.view->control(Id::TensorTimingDivision);
    child.setTooltip("LEGACY");
    child.setBounds(0, 0, 10, 10);
    rate.addAndMakeVisible(child);
    T5_CHECK(offAtStart(a) && offAtStart(b));
    T5_CHECK(a.toggle() && b.off(*b.view) && bar(a) && bar(b));
    T5_CHECK(control(a, child, "tensor.timing_division"));
    T5_CHECK(help::isComposed(a.tips->getTipFor(child)));
    T5_CHECK(b.toggle() && a.toggle() && a.off(*a.view));
    T5_CHECK(control(b, b.view->button(B::Help), "ui.t5.help") && bar(a));
    T5_CHECK(a.toggle() && panels(a, b) && registry(a) && grid(a) && composition(a));
    T5_CHECK(visited == all);
    T5_CHECK(a.toggle() && a.off(*a.view) && bar(a));
    T5_CHECK(control(b, b.view->button(B::Help), "ui.t5.help"));
    a.m->showSpace(0);
    a.m->refreshNow();
    T5_CHECK(help::localHelpAllowed(a.m->panicButton()));
    T5_CHECK(help::isComposed(a.tips->getTipFor(a.m->panicButton())));
    T5_CHECK(help::Prefs::language() == pref && help::Prefs::generation() == generation);
    return true;
  }
  bool offAtStart(Bench& b) {
    T5_CHECK(!b.view->readout().help && b.off(*b.view) && bar(b));
    return true;
  }
};
}  // namespace tips

bool helpTest() {
  struct Foreground {
    Foreground() { sbd::ui::help::TooltipWindow::setForegroundCheck([] { return true; }); }
    ~Foreground() { sbd::ui::help::TooltipWindow::setForegroundCheck({}); }
  } active;
  return tips::Checks{}.run();
}
}  // namespace t5

namespace t5 {
namespace style {
using namespace editor;
using Pixel = juce::Colour;
using Image = juce::Image;
using Component = juce::Component;
constexpr auto graphite = 0xff202c36u, smoke = 0xff3e4e5bu, arc = 0xffd5e6f0u;
constexpr auto ceramic = 0xffdce2e6u, titanium = 0xffa2afbau;

Image surface(int w, int h) {
  return Image(Image::ARGB, w, h, true, juce::SoftwareImageType{});
}

// Conserver le tracé réellement demandé par le composant, avant recouvrement
// de la gorge par l'arc. La coupe radiale traverse la branche gauche à 9 h.
struct Stroke {
  int count = 0;
  float weight = 0;
  std::array<double, 3> cuts{};
  void read(const juce::Path& path, const juce::PathStrokeType& pen,
            const juce::AffineTransform& transform, int centreY) {
    ++count;
    weight = pen.getStrokeThickness();
    constexpr int scale = 64;
    auto layer = surface(12 * scale, 4 * scale);
    {
      juce::Graphics g(layer);
      g.addTransform(juce::AffineTransform::translation(-11.f, 2.f - float(centreY)).scaled(float(scale)));
      g.setColour(juce::Colours::white);
      g.strokePath(path, pen, transform);
    }
    for (int i = 0; i < 3; ++i) {
      // Intégrer la couverture des pixels de bord, sans seuil de couleur.
      int coverage = 0;
      const int y = 2 * scale + (i - 1) * scale / 4;
      for (int x = 0; x < layer.getWidth(); ++x) coverage += layer.getPixelAt(x, y).getAlpha();
      cuts[static_cast<std::size_t>(i)] = coverage / (scale * 255.);
    }
  }
  bool matches(double expected) const {
    std::printf("  T5-STYLE trait %.3f pt, coupes %.3f / %.3f / %.3f pt\n", double(weight), cuts[0], cuts[1], cuts[2]);
    T5_CHECK(count == 1 && std::abs(weight - expected) <= .1);
    for (const auto width : cuts) T5_CHECK(std::abs(width - expected) <= .1);
    return true;
  }
};

// Le moteur JUCE dessine normalement, y compris les glyphes. Les témoins
// lisent la fonte résolue à la peinture et les deux traits de cadran.
class Trace final : public juce::LowLevelGraphicsSoftwareRenderer {
 public:
  using Base = juce::LowLevelGraphicsSoftwareRenderer;
  explicit Trace(const Image& image, int y = 0) : Base(image), centreY(y) {}
  void setFill(const juce::FillType& fill) override {
    ink = fill.isColour() ? fill.colour.getARGB() : 0;
    Base::setFill(fill);
  }
  void strokePath(const juce::Path& path, const juce::PathStrokeType& pen, const juce::AffineTransform& transform) override {
    if (centreY && ink == smoke) groove.read(path, pen, transform, centreY);
    if (centreY && ink == arc) indicator.read(path, pen, transform, centreY);
    Base::strokePath(path, pen, transform);
  }
  void drawGlyphs(juce::Span<const uint16_t> glyphs, juce::Span<const juce::Point<float>> where,
                  const juce::AffineTransform& transform) override {
    const auto& font = getFont();
    const auto name = font.getTypefacePtr()->getName().removeCharacters(" -").toLowerCase();
    const auto points = font.getHeightInPoints();
    if (name.contains("exo2")) {
      if (std::abs(points - 12.5f) <= .01f) ++title;
      else ++unexpected;
    } else if (name.contains("inter")) {
      ++inter;
      if (std::abs(points - 9.6f) <= .01f) ++label;
      if (std::abs(points - 10.5f) <= .01f) ++value;
    } else {
      ++unexpected;
      std::fprintf(stderr, "  T5-STYLE police inattendue %s\n", name.toRawUTF8());
    }
    Base::drawGlyphs(glyphs, where, transform);
  }
  int centreY, title = 0, label = 0, value = 0, inter = 0, unexpected = 0;
  std::uint32_t ink = 0;
  Stroke groove, indicator;
};

int grey(Pixel p) {
  return (54 * int(p.getRed()) + 183 * int(p.getGreen()) + 19 * int(p.getBlue())) / 256;
}

bool dial(Component& c, int centreY, bool off) {
  T5_CHECK(c.isShowing() && c.getWidth() == 64 && c.getHeight() == 74);
  // À 4× le peintre dessine aussi le corps au lieu de sa tuile mise en cache.
  constexpr int scale = 4;
  auto image = surface(c.getWidth() * scale, c.getHeight() * scale);
  Trace trace(image, centreY);
  {
    juce::Graphics g(trace);
    g.addTransform(juce::AffineTransform::scale(float(scale)));
    c.paint(g);
  }
  T5_CHECK(trace.label && trace.value && !trace.unexpected && !trace.title);
  T5_CHECK(trace.groove.matches(4.6));
  const auto middle = image.getPixelAt(32 * scale, centreY * scale);
  const auto ring = image.getPixelAt(16 * scale + scale / 2, centreY * scale);
  if (!off) {
    T5_CHECK(trace.indicator.matches(3.1));
    T5_CHECK(ring.getARGB() == arc && grey(middle) > 180);
  } else {
    // L'ombre du capuchon peut recouvrir l'intérieur de la gorge. Le bord
    // extérieur (x = 15) est hors du flou et reste la couleur fumée pure.
    T5_CHECK(!trace.indicator.count && image.getPixelAt(15 * scale, centreY * scale).getARGB() == smoke);
    T5_CHECK(middle.getRed() >= 0x55 && middle.getRed() <= 0x6a && middle.getGreen() >= 0x65 &&
             middle.getGreen() <= 0x7b && middle.getBlue() >= 0x6f && middle.getBlue() <= 0x89);
    // Le mot OFF doit aussi être effectivement écrit dans l'afficheur.
    auto expected = surface(image.getWidth(), image.getHeight());
    {
      juce::Graphics g(expected);
      g.addTransform(juce::AffineTransform::scale(float(scale)));
      day::painter().value(g, {7, 56.5f, 50, 14.5f}, "OFF", true);
    }
    for (int y = 58 * scale; y < 70 * scale; ++y)
      for (int x = 10 * scale; x < 54 * scale; ++x)
        T5_CHECK(image.getPixelAt(x, y) == expected.getPixelAt(x, y));
  }
  return true;
}

bool palette(TensorView& view) {
  const auto image = view.createComponentSnapshot(view.getLocalBounds(), true, 2.f);
  T5_CHECK(image.isValid() && image.getWidth() == view.getWidth() * 2 && image.getHeight() == view.getHeight() * 2);
  const Image::BitmapData pixels(image, Image::BitmapData::readOnly);
  int dark = 0, metal = 0, enamel = 0, groove = 0, light = 0;
  for (int y = 0; y < image.getHeight(); ++y)
    for (int x = 0; x < image.getWidth(); ++x) {
      const auto px = pixels.getPixelColour(x, y);
      if (!px.getAlpha()) continue;
      const auto rgba = px.getARGB();
      if (int(px.getRed()) > std::max(int(px.getGreen()), int(px.getBlue())) + 35) {
        std::fprintf(stderr, "  T5-STYLE rouge %08x en %d,%d à 2x\n", unsigned(rgba), x, y);
        return false;
      }
      dark += rgba == graphite;
      metal += rgba == titanium;
      enamel += rgba == ceramic;
      groove += rgba == smoke;
      light += rgba == arc;
    }
  T5_CHECK(dark > 0 && metal > 0 && enamel > 0 && groove > 0 && light > 0);
  return true;
}

bool tab(MainEditor& editor) {
  TabStrip* tabs = nullptr;
  for (auto* child : editor.barComponent().getChildren())
    if (auto* t = dynamic_cast<TabStrip*>(child); t && t->count() == 4) tabs = t;
  T5_CHECK(tabs && tabs->isShowing() && tabs->current() == 3 && tabs->name(3) == "TENSOR");
  auto image = surface(tabs->getWidth() * 2, tabs->getHeight() * 2);
  Trace trace(image);
  {
    juce::Graphics g(trace);
    g.addTransform(juce::AffineTransform::scale(2));
    tabs->paint(g);
  }
  T5_CHECK(trace.inter && !trace.title && !trace.unexpected);
  for (int i = 0; i < 4; ++i) {
    const auto b = tabs->tabBox(i);
    const int y = juce::roundToInt(b.getBottom() * 2) - 7;
    const int left = juce::roundToInt(b.getX() * 2) + 22;
    const int right = juce::roundToInt(b.getRight() * 2) - 22;
    T5_CHECK(right > left);
    for (int x = left; x < right; ++x)
      T5_CHECK((image.getPixelAt(x, y).getARGB() == graphite) == (i == 3));
  }
  return true;
}

bool monochrome(TensorView& view, const Image& before) {
  auto& grid = view.grid();
  const auto image = grid.createComponentSnapshot(grid.getLocalBounds(), true, 2.f);
  T5_CHECK(image.isValid() && image.getWidth() == 2 * grid.getWidth());
  // Deux bords clairs pour 07, un trait au centre pour 13, aucun
  // des deux motifs sur le pas voisin. Même codage en bas des courbes.
  const auto bright = [&](Rect r, int x) {
    int count = 0;
    for (int y = r.getY() + 8; y < r.getBottom() - 8; ++y)
      count += grey(image.getPixelAt(x, y)) >= 165;
    return double(count) / (r.getHeight() - 16);
  };
  for (auto zone : {Z::Draw, Z::MiniA}) {
    for (int n : {6, 12, 14}) {
      auto r = grid.cell(zone, n);
      if (zone == Z::MiniA) r = r.getUnion(grid.cell(Z::MiniD, n));
      r = r * 2;
      const auto left = bright(r, r.getX() + 2), right = bright(r, r.getRight() - 3);
      const auto centre = bright(r, r.getCentreX());
      std::printf("  T5-STYLE gris pas %d, bords %.3f / %.3f, centre %.3f\n", n + 1, left, right, centre);
      T5_CHECK(n == 6 ? left > .8 && right > .8 : left < .5 && right < .5);
      T5_CHECK(n == 12 ? centre > .9 : centre < .5);
    }
  }
  const auto head = grid.cell(Z::Draw, 12) * 2;
  for (int dx : {-4, 4}) {
    T5_CHECK(grey(image.getPixelAt(head.getCentreX() + dx, head.getY() + 1)) > 200);
    T5_CHECK(grey(image.getPixelAt(head.getCentreX() + dx, head.getY() + 13)) < 165);
  }

  auto* keys = dynamic_cast<TensorKeys*>(&view.control(Id::TensorPattern));
  T5_CHECK(keys && keys->bank() < 0);
  const auto after = keys->createComponentSnapshot(keys->getLocalBounds(), true, 2.f);
  T5_CHECK(before.isValid() && after.isValid() && before.getBounds() == after.getBounds());
  // La touche demandée porte un fond sombre et un trait blanc. Vérifier
  // leur déplacement d'A3 à A6 alors que la tête reste dans A3.
  for (int i : {2, 5}) {
    const auto box = keys->keyBox(i) * 2;
    const auto& active = i == 2 ? before : after;
    const auto& other = i == 2 ? after : before;
    for (int x = box.getX() + 18; x < box.getRight() - 18; ++x) {
      T5_CHECK(grey(active.getPixelAt(x, box.getY() + 10)) < 100);
      T5_CHECK(grey(active.getPixelAt(x, box.getBottom() - 12)) > 220);
      T5_CHECK(grey(other.getPixelAt(x, box.getY() + 10)) > 150);
    }
  }
  return true;
}
}  // namespace style

bool styleTest() {
  using namespace style;
  editor::Fixture f("style");
  T5_CHECK(f.ready() && f.scene());
  auto& keys = f.view->control(editor::Id::TensorPattern);
  const auto before = keys.createComponentSnapshot(keys.getLocalBounds(), true, 2.f);
  T5_CHECK(f.pending() && tab(*f.m) && palette(*f.view) && monochrome(*f.view, before));
  auto& panel = f.view->compose();
  auto plate = surface(panel.getWidth(), panel.getHeight());
  Trace trace(plate);
  {
    juce::Graphics g(trace);
    panel.paint(g);
  }
  T5_CHECK(trace.title && trace.inter && !trace.unexpected);
  T5_CHECK(dial(f.view->control(editor::Id::TensorTimingSwing), 21, false));
  T5_CHECK(dial(panel.control(editor::C::Amount), 20, false));
  T5_CHECK(editor::click(panel.control(editor::C::Keys)) && panel.scope() == 1);
  for (auto z : {editor::C::Density, editor::C::Tie}) {
    T5_CHECK(!panel.effective(z) && panel.valueText(z) == "OFF");
    T5_CHECK(dial(panel.control(z), 20, true));
  }
  T5_CHECK(palette(*f.view));
  return true;
}
}  // namespace t5

namespace t5::editor::entry {
namespace {
using Comp = juce::Component;
using Role = juce::AccessibilityRole;

bool readPattern(InspectorPanel& panel, const juce::String& base, const juce::String& now) {
  for (auto* child : panel.getChildren()) {
    if (auto* label = dynamic_cast<juce::Label*>(child)) {
      const auto lines = juce::StringArray::fromLines(label->getText());
      if (!lines[0].startsWith("BASE")) continue;
      T5_CHECK(label->isShowing() && lines[0].substring(4).trim() == base);
      T5_CHECK(lines[1].startsWith("NOW") && lines[1].substring(3).trim() == now);
      return true;
    }
  }
  return false;
}

BoundControl* currentAlias(InspectorPanel& panel) {
  BoundControl* found = nullptr;
  for (auto* child : panel.getChildren()) {
    if (auto* b = asBound(child); b && child->isShowing()) {
      if (found || b->boundId() != panel.current()) return nullptr;
      found = b;
    }
  }
  return found;
}
}  // namespace
}  // namespace t5::editor::entry

namespace t5 {
bool insTest() {
  using namespace editor;
  using namespace editor::entry;
  Fixture f("editor-ins");
  T5_CHECK(f.ready());
  auto& panel = f.m->inspector();
  const auto button = [&](const char* name) -> ActionCell* {
    for (auto* c : panel.getChildren())
      if (auto* a = dynamic_cast<ActionCell*>(c); a && a->getButtonText() == name) return a;
    return nullptr;
  };
  auto *pin = button("PIN"), *reset = button("DEFAULT"), *enter = button("ENTER"),
       *lock = button("LOCK"), *learn = button("LEARN"), *add = button("+ MOD");
  T5_CHECK(pin && reset && enter && lock && learn && add);
  std::set<BoundControl*> aliases;
  constexpr int zooms[]{75, 100, 125, 150};
  for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
    const auto id = static_cast<Id>(i);
    const auto& spec = paramSpec(id);
    const int zoom = zooms[(i - kNumSoundParams) % 4];
    f.resize(1920, 1200, zoom, true);
    f.m->showSubContext(3, 0, id < Id::TensorCurveAEnabled || id == Id::TensorEnabled ? 0 : (i - idx(Id::TensorCurveAEnabled)) / 6);
    auto& face = f.view->control(id);
    auto* direct = asBound(&face);
    T5_CHECK(direct && direct->boundId() == id && face.isShowing() && face.isEnabled());
    f.m->selectParam(id);
    f.m->refreshLayout();
    auto* alias = currentAlias(panel);
    T5_CHECK(panel.current() == id && alias && aliases.insert(alias).second && alias != direct);
    auto& c = alias->asComponent();
    T5_CHECK(c.isEnabled() && c.getTitle() == juce::String(spec.name) && face.getTitle() == c.getTitle());
    T5_CHECK(c.getComponentID() == "param:" + juce::String(spec.stableId) && face.getComponentID() == c.getComponentID());
    T5_CHECK(!panel.band() && panel.getWidth() == 300 && panel.getLocalBounds().contains(c.getBounds()));
    T5_CHECK(!panel.pinned() && reset->isEnabled() && pin->isEnabled());
    T5_CHECK(enter->isEnabled() == (spec.type == ParamType::Int));
    pin->setToggleState(true, juce::sendNotificationSync);
    f.m->selectParam(Id::WtX);
    f.resize(960, 640, zoom, true);
    T5_CHECK(panel.pinned() && panel.current() == id && currentAlias(panel) == alias);
    T5_CHECK(panel.band() && panel.getHeight() == InspectorPanel::kBandH && panel.getLocalBounds().contains(c.getBounds()));
    T5_CHECK(!paramModulatable(id) && !MidiLearnMap::learnableParam(i));
    T5_CHECK(!lock->getToggleState() && !lock->isEnabled() && !learn->isEnabled() && !add->isEnabled());
    int disabled = 0;
    for (auto* q : panel.getChildren())
      if (q->getTitle() == "Modulation source" || q->getTitle() == "Depth" || q->getTitle() == "Rate") {
        T5_CHECK(!q->isEnabled());
        ++disabled;
      }
    T5_CHECK(disabled == 3);
    const auto before = f.p.snapshotState();
    lock->onClick();
    learn->onClick();
    add->onClick();
    T5_CHECK(!f.m->context().random.locks.count(id) && f.p.midiLearnTarget() == -1);
    T5_CHECK(f.p.snapshotState() == before && !f.p.canUndo());

    // Trois gestes indépendants. Chaque annulation doit restituer la totalité
    // de l'état précédent, et la pile doit être vide après la troisième.
    const auto def = spec.defaultValue;
    const auto value = def == 0 ? 1.f : 0.f;
    auto changed = before;
    changed.params[id] = value;
    const auto check = [&](bool edited) {
      f.m->refreshLayout();
      return currentAlias(panel) == alias && direct->shownBase() == (edited ? value : def) &&
             alias->shownBase() == direct->shownBase() && f.p.snapshotState() == (edited ? changed : before);
    };
    T5_CHECK(before.params[id] == def);
    direct->userSet(value);
    T5_CHECK(check(true));
    reset->onClick();
    T5_CHECK(check(false));
    alias->userSet(value);
    T5_CHECK(check(true));
    T5_CHECK(f.p.undo() && check(false));
    T5_CHECK(f.p.undo() && check(true));
    T5_CHECK(f.p.undo() && check(false) && !f.p.canUndo());
    pin->setToggleState(false, juce::sendNotificationSync);
  }
  T5_CHECK(aliases.size() == 47);
  f.resize(1440, 900, 100, true);
  T5_CHECK(f.scene());
  f.m->selectParam(Id::TensorPattern);
  auto* alias = currentAlias(panel);
  T5_CHECK(alias);
  alias->userSet(5.f);
  f.m->refreshLayout();
  T5_CHECK(readPattern(panel, "A6", kTelNoData));
  T5_CHECK(f.pending());
  for (int zoom : zooms) {
    for (bool band : {false, true}) {
      f.resize(band ? 960 : 1920, band ? 640 : 1200, zoom, true);
      f.advance(1);
      f.m->refreshNow();
      T5_CHECK(panel.band() == band && currentAlias(panel) == alias && alias->shownBase() == 5.f);
      T5_CHECK(readPattern(panel, "A6", "A3"));
    }
  }
  return true;
}
}  // namespace t5

namespace t5::editor::entry {
namespace {
// Synchroniser les événements de focus et les rappels différés, y compris si
// le composant ayant posté le message a été détruit dans l'intervalle.
bool flushEvents() {
  auto done = std::make_shared<std::atomic<bool>>(false);
  juce::MessageManager::callAsync([done] { done->store(true); });
  const auto start = juce::Time::getMillisecondCounter();
  while (!done->load() && juce::Time::getMillisecondCounter() - start < 2000) {
#if JUCE_MAC
    CFRunLoopRunInMode(kCFRunLoopDefaultMode, .002, true);
#else
    if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
  }
  return done->load();
}

bool focus(Comp& c) {
  T5_CHECK(c.isShowing() && c.isEnabled() && c.getWantsKeyboardFocus());
  c.grabKeyboardFocus();
  return flushEvents() && c.hasKeyboardFocus(false);
}

bool key(Fixture& f, int code, int flags = 0) {
  return f.peer->handleKeyPress(Key(code, Mods(flags), 0));
}

bool accessible(Comp& c, const juce::String& name, Role role, const juce::String& value) {
  auto* h = c.getAccessibilityHandler();
  T5_CHECK(c.isShowing() && c.getWantsKeyboardFocus() && h && !h->isIgnored());
  T5_CHECK(name.isNotEmpty() && h->getTitle() == name && h->getRole() == role);
  T5_CHECK(h->getValueInterface() && h->getValueInterface()->getCurrentValueAsString() == value);
  return true;
}

bool accessibility(Fixture& f) {
  // JUCE n'instancie les gestionnaires d'accessibilité que pour une fenêtre
  // munie d'un handle natif. Aucun événement n'est envoyé à cette fenêtre.
  f.resize(960, 640, 100, false);
  Comp native;
  native.setSize(960, 640);
  native.addAndMakeVisible(*f.m);
  native.addToDesktop(juce::ComponentPeer::windowIsTemporary | juce::ComponentPeer::windowIgnoresKeyPresses |
                      juce::ComponentPeer::windowIgnoresMouseClicks);
  native.setVisible(true);
  auto& v = *f.view;
  std::set<int> params;
  for (int track = 0; track < 4; ++track) {
    f.m->showSubContext(3, 0, track);
    T5_CHECK(accessible(v.tracks(), "CURVE A-D", Role::comboBox, juce::String::charToString("ABCD"[track])));
    T5_CHECK(accessible(v.mode(), "STEPPED / LINEAR", Role::comboBox, v.mode().selected() ? "LINEAR" : "STEPPED"));
    for (int i = kNumSoundParams; i < kTensorEnd; ++i) {
      auto id = static_cast<Id>(i);
      auto& c = v.control(id);
      if (!c.isShowing() || !params.insert(i).second) continue;
      const auto& spec = paramSpec(id);
      if (auto* rotary = dynamic_cast<ContinuousControl*>(&c)) {
        T5_CHECK(rotary->valueText().isNotEmpty() && accessible(c, spec.name, Role::slider, rotary->valueText()));
      } else if (auto* menu = dynamic_cast<MicroChoice*>(&c)) {
        T5_CHECK(menu->shownOption().isNotEmpty() && accessible(c, spec.name, Role::comboBox, menu->shownOption()));
      } else {
        const int base = juce::roundToInt(f.p.parameters().base(i));
        const bool toggle = spec.type == ParamType::Bool;
        T5_CHECK(dynamic_cast<TensorKeys*>(&c));
        T5_CHECK(accessible(c, spec.name, toggle ? Role::toggleButton : Role::comboBox,
                            toggle ? (base ? "ON" : "OFF") : choiceLabel(id, base)));
      }
    }
  }
  T5_CHECK(params.size() == 47);
  f.m->showSubContext(3, 0, 0);
  T5_CHECK(accessible(v.grid(), "SEQUENCER", Role::group, "KEYS ON"));
  const char* names[]{"EDIT", "COPY", "PASTE", "LENGTH −", "LENGTH +", "EDIT FOLLOWS PLAY",
                      "RUN", "RESET", "RESYNC", "HELP", "A", "B"};
  for (int n = 0; n < static_cast<int>(Cmd::Count); ++n) {
    const auto cmd = static_cast<Cmd>(n);
    auto& button = v.button(cmd);
    const bool toggle = cmd == Cmd::Follow || cmd == Cmd::Run || cmd == Cmd::Help || cmd == Cmd::BankA || cmd == Cmd::BankB;
    const auto role = cmd == Cmd::Edit ? Role::comboBox : toggle ? Role::toggleButton : Role::button;
    T5_CHECK(accessible(button, juce::String::fromUTF8(names[n]), role, button.valueText()));
  }
  auto& compose = v.compose();
  for (int n = 0; n < static_cast<int>(C::Count); ++n) {
    const auto z = static_cast<C>(n);
    const bool list = z == C::Curve || z == C::Root || z == C::Scale;
    const bool slider = z == C::Range || z == C::Amount || z == C::Density || z == C::Tie;
    const auto role = list ? Role::comboBox : z <= C::Free ? Role::toggleButton : slider ? Role::slider : Role::button;
    T5_CHECK(compose.valueText(z).isNotEmpty());
    T5_CHECK(accessible(compose.control(z), compose.label(z), role, compose.valueText(z)));
  }
  f.host.addAndMakeVisible(*f.m);
  native.removeFromDesktop();
  return flushEvents() && f.ready();
}

bool traversal(Fixture& f, bool compact) {
  f.resize(compact ? 960 : 1440, compact ? 640 : 900, compact ? 150 : 100, false);
  auto& v = *f.view;
  auto& grid = v.grid();
  auto gridAX = grid.createAccessibilityHandler();
  T5_CHECK(gridAX && gridAX->getValueInterface());
  constexpr const char* zones[]{"KEYS", "CV A", "CV B", "CV C", "CV D", "OCT -", "OCT +", "01-32", "33-64", "FOLLOW",
                                "STEP", "KEYS", "GATE", "GATE", "REST", "TIE", "NOTE -", "NOTE +", "LEVEL -", "LEVEL +",
                                "LENGTH -", "LENGTH +", "PROBABILITY -", "PROBABILITY +"};
  static_assert(std::size(zones) == static_cast<int>(Z::Policy));
  struct Stop { Comp* c; Z zone = Z::None; };
  std::vector<Stop> path;
  for (auto cmd : {Cmd::Follow, Cmd::Copy, Cmd::Paste, Cmd::BankA, Cmd::BankB})
    if (v.button(cmd).isVisible()) path.push_back({&v.button(cmd)});
  path.push_back({&v.control(Id::TensorPattern)});
  for (auto cmd : {Cmd::Edit, Cmd::LengthMinus, Cmd::LengthPlus}) path.push_back({&v.button(cmd)});
  path.push_back({&v.control(Id::TensorEnabled)});
  for (auto cmd : {Cmd::Help, Cmd::Resync}) path.push_back({&v.button(cmd)});
  for (auto id : {Id::TensorResyncMode, Id::TensorTimingDivision, Id::TensorTimingSwing, Id::TensorSwingPitch})
    path.push_back({&v.control(id)});
  for (auto cmd : {Cmd::Run, Cmd::Reset}) path.push_back({&v.button(cmd)});
  for (auto id : {Id::TensorSwingA, Id::TensorSwingB, Id::TensorSwingC, Id::TensorSwingD}) path.push_back({&v.control(id)});
  for (int n = 0; n < static_cast<int>(Z::Policy); ++n) path.push_back({&grid, static_cast<Z>(n)});
  for (auto id : {Id::TensorMusicalPolicy, Id::TensorCurveAOutput, Id::TensorCurveBOutput, Id::TensorCurveCOutput,
                  Id::TensorCurveDOutput, Id::TensorMutationEnabled, Id::TensorMutationRoot, Id::TensorMutationScale,
                  Id::TensorMutationProbability, Id::TensorMutationRange, Id::TensorSeedMode, Id::TensorMasterSeedHi,
                  Id::TensorMasterSeedLo}) path.push_back({&v.control(id)});
  path.push_back({&v.tracks()});
  path.push_back({&v.control(Id::TensorCurveAEnabled)});
  path.push_back({&v.control(Id::TensorCurveAPolarity)});
  path.push_back({&v.mode()});
  for (auto id : {Id::TensorCurveAProbability, Id::TensorCurveADeviation, Id::TensorCurveASpeed, Id::TensorCurveALevel})
    path.push_back({&v.control(id)});
  for (auto z : {C::Random, C::Alter, C::All, C::Keys, C::Gate, C::CvA, C::CvB, C::CvC, C::CvD, C::Musical, C::Free,
                 C::Curve, C::Root, C::Scale, C::Range, C::LowMinus, C::LowPlus, C::HighMinus, C::HighPlus,
                 C::Amount, C::Density, C::Tie, C::Execute, C::Diagnostic}) path.push_back({&v.compose().control(z)});

  T5_CHECK(focus(*path.front().c));
  for (bool reverse : {false, true}) {
    if (reverse) std::reverse(path.begin(), path.end());
    for (const auto& stop : path) {
      if (&stop != &path.front()) T5_CHECK(key(f, Key::tabKey, reverse ? Mods::shiftModifier : 0) && flushEvents());
      auto* current = Comp::getCurrentlyFocusedComponent();
      if (current != stop.c) {
        std::fprintf(stderr, "Tab (%s) : attendu %s, obtenu %s\n", reverse ? "retour" : "aller",
                     stop.c->getTitle().toRawUTF8(), current ? current->getTitle().toRawUTF8() : "-");
        return false;
      }
      T5_CHECK(current->isShowing() && current->isEnabled());
      Rect area = current->getLocalBounds();
      if (current == &grid) {
        area = grid.box(stop.zone);
        const auto text = gridAX->getValueInterface()->getCurrentValueAsString();
        T5_CHECK(text.startsWith(juce::String(zones[static_cast<int>(stop.zone)]) + " "));
      }
      T5_CHECK(!area.isEmpty() && f.m->viewport().getViewArea().contains(v.getLocalArea(current, area)));
    }
  }
  return true;
}

struct Pointer {
  using Point = juce::Point<float>;
  Fixture& f;
  Mods saved = Mods::getCurrentModifiers();
  juce::int64 time = juce::Time::currentTimeMillis();
  Point pos;
  bool held = false;
  explicit Pointer(Fixture& fixture) : f(fixture) {}
  ~Pointer() {
    if (held) at(pos, 0);
    Mods::currentModifiers = saved;
  }
  Point local(Comp& c, Point p) const { return f.peer->globalToLocal(c.localPointToGlobal(p)); }
  void at(Point p, int flags) {
    pos = p;
    const Mods mods(flags);
    held = mods.isAnyMouseButtonDown();
    Mods::currentModifiers = mods.withoutMouseButtons();
    f.peer->handleMouseEvent(juce::MouseInputSource::InputSourceType::mouse, p, mods,
                             juce::MouseInputSource::defaultPressure, juce::MouseInputSource::defaultOrientation, time += 35);
  }
  void start(Comp& c, Point p) {
    time += juce::MouseEvent::getDoubleClickTimeout() + 50;
    at(local(c, p), 0);
  }
  void press(int flags = 0, int count = 1) {
    while (count-- > 0) {
      at(pos, Mods::leftButtonModifier | flags);
      at(pos, 0);
    }
  }
  void stroke() {
    auto& grid = f.view->grid();
    f.m->viewport().setViewPosition(0, 0);
    start(grid, grid.cell(Z::Draw, 0).toFloat().getCentre());
    at(pos, Mods::leftButtonModifier);
    at(local(grid, grid.cell(Z::Draw, 4).toFloat().getCentre().translated(0, -40)), Mods::leftButtonModifier);
  }
};

bool textEntry(Fixture& f, Comp& target, bool cancel) {
  juce::Component::SafePointer<juce::TextEditor> box(dynamic_cast<juce::TextEditor*>(Comp::getCurrentlyFocusedComponent()));
  T5_CHECK(box && target.isParentOf(box.getComponent()));
  box->setText(cancel ? "77" : "42", false);
  T5_CHECK(key(f, cancel ? Key::escapeKey : Key::returnKey));
  T5_CHECK(flushEvents() && flushEvents() && !box && target.hasKeyboardFocus(false));
  return true;
}

bool cancelList(Fixture& f, Comp& target, int code, int flags = 0) {
  const auto before = f.p.snapshotState();
  T5_CHECK(focus(target) && !Comp::getCurrentlyModalComponent());
  T5_CHECK(key(f, code, flags) && Comp::getCurrentlyModalComponent());
  T5_CHECK(key(f, Key::escapeKey) && flushEvents() && flushEvents());
  T5_CHECK(!Comp::getCurrentlyModalComponent() && target.hasKeyboardFocus(false));
  T5_CHECK(f.p.snapshotState() == before);
  return true;
}

bool gestures(Fixture& f, Pointer& mouse) {
  f.resize(1440, 900, 100, false);
  f.m->viewport().setViewPosition(0, 0);
  auto& v = *f.view;
  auto* swing = dynamic_cast<ContinuousControl*>(&v.control(Id::TensorTimingSwing));
  T5_CHECK(swing && focus(*swing));
  const auto value = [&] { return juce::roundToInt(f.p.parameters().base(idx(Id::TensorTimingSwing))); };
  T5_CHECK(value() == 0 && key(f, Key::upKey) && value() == 1 && key(f, Key::deleteKey) && value() == 0);
  for (bool fine : {false, true}) {
    const auto body = swing->knobBox().getCentre();
    mouse.start(*swing, body);
    const int flags = Mods::leftButtonModifier | (fine ? Mods::shiftModifier : 0);
    mouse.at(mouse.pos, flags);
    mouse.at(mouse.pos.translated(0, -88), flags);
    T5_CHECK(swing->inGesture() && value() == 0 && juce::roundToInt(swing->shownBase()) == (fine ? 4 : 40));
    mouse.at(mouse.pos, 0);
    T5_CHECK(!swing->inGesture() && value() == (fine ? 4 : 40));
    mouse.start(*swing, body);
    if (fine) mouse.press(0, 2);
    else mouse.press(Mods::commandModifier);
    T5_CHECK(!swing->inGesture() && value() == 0);
  }
  mouse.start(*swing, swing->valueBox().getCentre());
  mouse.press(0, 2);
  T5_CHECK(textEntry(f, *swing, false) && value() == 42);
  T5_CHECK(key(f, Key::returnKey) && textEntry(f, *swing, true) && value() == 42);
  T5_CHECK(key(f, Key::downKey) && value() == 41 && key(f, Key::deleteKey) && value() == 0);
  T5_CHECK(cancelList(f, *swing, Key::F10Key, Mods::shiftModifier));
  auto& rate = v.control(Id::TensorTimingDivision);
  const auto beforeList = f.p.snapshotState();
  mouse.start(rate, rate.getLocalBounds().toFloat().getCentre());
  mouse.press();
  T5_CHECK(Comp::getCurrentlyModalComponent());
  T5_CHECK(key(f, Key::escapeKey));
  T5_CHECK(flushEvents());
  T5_CHECK(flushEvents());
  T5_CHECK(!Comp::getCurrentlyModalComponent() && rate.hasKeyboardFocus(false) && f.p.snapshotState() == beforeList);
  T5_CHECK(cancelList(f, rate, Key::returnKey) && cancelList(f, rate, Key::spaceKey));
  T5_CHECK(key(f, Key::rightKey) && f.p.parameters().base(idx(Id::TensorTimingDivision)) == 4.f);
  T5_CHECK(key(f, Key::deleteKey) && f.p.parameters().base(idx(Id::TensorTimingDivision)) == 3.f);
  auto& edit = v.button(Cmd::Edit);
  T5_CHECK(cancelList(f, edit, Key::returnKey) && !edit.pending());
  T5_CHECK(cancelList(f, edit, Key::F10Key, Mods::shiftModifier) && !edit.pending());
  auto& switchA = v.control(Id::TensorSwingA);
  for (int expected : {0, 1}) {
    mouse.start(switchA, switchA.getLocalBounds().toFloat().getCentre());
    mouse.press();
    T5_CHECK(switchA.hasKeyboardFocus(false) && f.p.parameters().base(idx(Id::TensorSwingA)) == expected);
  }
  T5_CHECK(focus(switchA) && key(f, Key::spaceKey) && f.p.parameters().base(idx(Id::TensorSwingA)) == 0);
  T5_CHECK(key(f, Key::returnKey) && f.p.parameters().base(idx(Id::TensorSwingA)) == 1);
  T5_CHECK(focus(v.control(Id::TensorPattern)) && key(f, Key::rightKey) && f.p.parameters().base(idx(Id::TensorPattern)) == 1);
  T5_CHECK(key(f, Key::deleteKey) && f.p.parameters().base(idx(Id::TensorPattern)) == 0);
  f.m->refreshLayout();
  T5_CHECK(focus(v.tracks()) && key(f, Key::rightKey) && v.tracks().selected() == 1);
  const int initial = v.mode().selected();
  T5_CHECK(focus(v.mode()) && key(f, Key::returnKey) && v.mode().selected() == 1 - initial);
  T5_CHECK(key(f, Key::spaceKey) && v.mode().selected() == initial);
  auto& compose = v.compose();
  T5_CHECK(focus(compose.control(C::Range)) && compose.number(C::LowMinus) == 48);
  T5_CHECK(key(f, Key::upKey, Mods::shiftModifier) && compose.number(C::LowMinus) == 60);
  T5_CHECK(key(f, Key::downKey, Mods::shiftModifier) && compose.number(C::LowMinus) == 48);
  T5_CHECK(cancelList(f, compose.control(C::Root), Key::spaceKey) && !compose.pending());
  T5_CHECK(focus(compose.control(C::Random)) && key(f, Key::returnKey) && !compose.altering());
  T5_CHECK(focus(compose.control(C::Alter)) && key(f, Key::spaceKey) && compose.altering());
  const auto before = f.p.snapshotState();
  mouse.stroke();
  T5_CHECK(v.grid().pending() && v.grid().hasKeyboardFocus(false));
  T5_CHECK(key(f, Key::escapeKey) && !v.grid().pending());
  mouse.at(mouse.pos, 0);
  T5_CHECK(f.p.snapshotState() == before);

  // Le clavier est maintenant dans un autre enfant du même hôte.
  Comp other;
  other.setWantsKeyboardFocus(true);
  other.setBounds(0, 0, 10, 10);
  f.host.addAndMakeVisible(other);
  T5_CHECK(focus(other));
  for (int code : {Key::upKey, Key::rightKey, Key::deleteKey, Key::returnKey, Key::spaceKey, Key::escapeKey}) {
    T5_CHECK(!key(f, code) && other.hasKeyboardFocus(false) && !Comp::getCurrentlyModalComponent());
    T5_CHECK(f.p.snapshotState() == before);
  }
  return true;
}

bool reopen(Fixture& f) {
  T5_CHECK(!f.win && flushEvents());
  f.win.reset(f.p.createEditorIfNeeded());
  f.m = dynamic_cast<MainEditor*>(f.win.get());
  T5_CHECK(f.m);
  f.host.addAndMakeVisible(*f.m);
  f.m->showSpace(3);
  f.view = dynamic_cast<TensorView*>(f.m->currentView());
  f.resize(1440, 900, 100, false);
  f.advance(1);
  f.m->refreshLayout();
  return f.ready() && flushEvents() && focus(f.view->button(Cmd::Follow));
}

struct DeferredFile final : TensorDiagnostic::Dialog {
  using Answer = std::function<void(juce::File)>;
  Answer& answer;
  explicit DeferredFile(Answer& done) : answer(done) {}
  void select(Comp&, Answer f) override { answer = std::move(f); }
  void confirm(Comp&, const juce::File&, std::function<void(bool)>) override {}
  void failure(Comp&, const juce::String&) override {}
  void cancel() override {}
};

bool teardown(Fixture& f, Pointer& mouse) {
  const auto before = f.p.snapshotState();
  Comp::SafePointer<TensorView> old(f.view);
  mouse.stroke();
  T5_CHECK(f.view->grid().pending());
  f.close();
  mouse.at(mouse.pos, 0);
  T5_CHECK(!old && reopen(f) && !f.view->grid().pending() && f.p.snapshotState() == before);
  old = f.view;
  auto& rate = f.view->control(Id::TensorTimingDivision);
  T5_CHECK(focus(rate) && key(f, Key::returnKey) && Comp::getCurrentlyModalComponent());
  f.close();
  juce::PopupMenu::dismissAllActiveMenus();
  T5_CHECK(!old && reopen(f) && !Comp::getCurrentlyModalComponent() && f.p.snapshotState() == before);

  // Seul le sélecteur de fichier est simulé. La vue possède le diagnostic
  // dans son rappel et l'abandonne à sa destruction. Réponse déjà en file.
  old = f.view;
  DeferredFile::Answer reply;
  auto dialog = std::make_shared<TensorDiagnostic>(f.m->context(), std::make_unique<DeferredFile>(reply));
  std::weak_ptr<TensorDiagnostic> lifetime(dialog);
  auto& compose = f.view->compose();
  compose.onDiagnostic = [dialog, old] { if (old) dialog->open(*old); };
  T5_CHECK(focus(compose.control(C::Diagnostic)) && key(f, Key::returnKey) && dialog->pending() && reply);
  dialog.reset();
  f.close();
  T5_CHECK(!old && lifetime.expired() && reopen(f));
  const auto file = juce::File::createTempFile(".txt");
  T5_CHECK(!file.exists());
  juce::MessageManager::callAsync([reply, file] { reply(file); });
  T5_CHECK(flushEvents() && flushEvents() && !file.exists() && f.p.snapshotState() == before);
  T5_CHECK(f.view->button(Cmd::Follow).hasKeyboardFocus(false));
  return true;
}
}  // namespace
}  // namespace t5::editor::entry

namespace t5 {
bool keyTest() {
  using namespace editor;
  using namespace editor::entry;
  Fixture f("editor-key");
  T5_CHECK(f.ready() && !Comp::getCurrentlyModalComponent());
  f.p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(1.0f);
  f.m->refreshNow();
  struct Cleanup {
    ~Cleanup() { juce::PopupMenu::dismissAllActiveMenus(); flushEvents(); }
  } cleanup;
  Pointer mouse(f);
  auto& compose = f.view->compose();
  T5_CHECK(focus(compose.control(C::Alter)) && key(f, Key::spaceKey) && compose.altering());
  T5_CHECK(accessibility(f));
  T5_CHECK(traversal(f, true) && traversal(f, false));
  T5_CHECK(gestures(f, mouse));
  T5_CHECK(teardown(f, mouse));
  return true;
}
}  // namespace t5
