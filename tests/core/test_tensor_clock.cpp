// T2-PLAN : les dates et le transport du témoin viennent du scénario absolu.
// Ni le reliquat, ni les sorties, ni le transport du pont ne pilotent ce séquenceur.
#include "TestKit.h"
#include "engine/Engine.h"
#include "engine/TensorBridge.h"
#include "support/TensorPatterns.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

namespace {
using namespace tensor;
using sbd::TransportInfo;

struct Timeline {
  int rate = 48000;
  int origin = 0;
  double ppq = 0, bpm = 120, bar = 0;
  int num = 4, den = 4;
  bool play = true;
  double left = 0, right = 0;

  Transport at(int frame) const {
    const double length = 4.0 * num / den;
    double q = ppq + (play ? (frame - origin) * bpm / (60.0 * rate) : 0.0);
    Transport t;
    t.playing = play;
    t.tempo = bpm;
    t.numerator = num;
    t.denominator = den;
    t.hostPattern = true;
    if (right > left) {
      t.loopEnabled = true;
      t.loopStart = left * quarter;
      t.loopEnd = right * quarter;
      if (ppq < right && q >= right) q = left + std::fmod(q - left, right - left);
    }
    t.position = q * quarter;
    t.barStart = (bar + std::floor((q - bar) / length) * length) * quarter;
    return t;
  }

  TransportInfo host(int frame) const {
    const auto t = at(frame);
    TransportInfo h;
    h.valid = h.hasBpm = h.hasPpq = h.hasSamples = h.hasSignature = h.hasBar = true;
    h.playing = play;
    h.bpm = bpm;
    h.ppq = t.position / quarter;
    h.samples = play ? frame : origin;
    if (t.loopEnabled) h.samples = std::llround(h.ppq * 60 * rate / bpm);
    h.barStart = t.barStart / quarter;
    h.numerator = num;
    h.denominator = den;
    h.looping = h.hasLoop = t.loopEnabled;
    h.loopStart = left;
    h.loopEnd = right;
    return h;
  }
};

struct Trace {
  int frame, step;
  Output out;  // pitch et Gate contiennent aussi la hauteur et la vélocité, divisées par 127
  std::array<std::uint64_t, 4> events;
  unsigned mask;
};

bool same(const Output& a, const Output& b) {
  return a.gate == b.gate && a.pitch == b.pitch && std::equal(a.curves, a.curves + curveCount, b.curves);
}

// L'arrondi de conversion en unités TENSOR est vérifié séparément. Aucun
// décalage d'échantillon ni aucune tolérance sur les sorties ne sont admis.
bool same(const Transport& a, const Transport& b) {
  const auto ticks = [](double x, double y) { return std::abs(x - y) <= 1e-7; };
  return a.hostPattern && a.patternIndex == 0 && a.patternStart == 0 && !a.requestRun && !a.requestStop &&
         a.playing == b.playing && a.tempo == b.tempo && a.numerator == b.numerator && a.denominator == b.denominator &&
         ticks(a.position, b.position) && ticks(a.barStart, b.barStart) && a.loopEnabled == b.loopEnabled &&
         (!b.loopEnabled || (ticks(a.loopStart, b.loopStart) && ticks(a.loopEnd, b.loopEnd)));
}

struct Bench {
  sbd::TensorBridge bridge;
  Sequencer native{48000};
  int now = 0, due = 0;
  int held = -1;
  unsigned mask = 0;
  std::vector<Trace> trace;
  std::string scene;

  void expect(bool ok, const char* message) const {
    if (tk::check(ok, __FILE__, __LINE__, message)) return;
    const auto& t = bridge.transport();
    const auto& o = bridge.output();
    tk::info("%s, n=%d, lot=%zu, reste=%d, PPQ=%.15g, mesure=%.15g, BPM=%g, pas=%d, pitch=%g, Gate=%g, CV=%g/%g/%g/%g",
             scene.c_str(), now, trace.size(), bridge.remaining(), t.position / quarter, t.barStart / quarter, t.tempo,
             bridge.sequencer().step, o.pitch, o.gate, o.curves[0], o.curves[1], o.curves[2], o.curves[3]);
    throw scene + " à " + std::to_string(now) + " : " + message;
  }

  void prepare(int rate, const std::string& label) {
    scene = label;
    trace.clear();
    now = due = mask = 0;
    held = -1;
    native = bridge.initial;
    native.setSampleRate(rate);
    bridge.prepare(rate);
    expect(bridge.remaining() == 0 && bridge.batches() == 0 && !bridge.sequencer().running &&
           same(bridge.output(), Output{}), "reste, lecture ou sortie de l'ancienne préparation");
  }

  void batch(const Transport& expected, bool run, bool reset) {
    const auto ref = native.render(expected, run, reset);
    bridge.renderBatch();
    const int pitch = ref.gate > 0 ? static_cast<int>(ref.pitch * 127 + 0.5) : -1;
    const auto front = bridge.takeFront();
    expect(front.on == (held != pitch ? pitch : -1) && front.off == (held != pitch ? held : -1) &&
           front.velocity == (front.on >= 0 ? static_cast<int>(ref.gate * 127 + 0.5) : 0) &&
           bridge.emitted() == pitch, "front de note différent de la sortie native");
    held = pitch;
    expect(bridge.remaining() == batchFrames && bridge.batches() == trace.size() + 1, "nombre ou taille de lots");
    expect(same(bridge.transport(), expected), "transport différent du scénario");
    const auto& seq = bridge.sequencer();
    expect(seq.step == native.step && seq.running == native.running && seq.localRun == native.localRun &&
           seq.playPattern == native.playPattern && seq.resyncState == native.resyncState, "phase ou état du séquenceur");
    const auto& a = seq.pitchObservation();
    const auto& b = native.pitchObservation();
    expect(a.recorded == b.recorded && a.snapshot == b.snapshot && a.computed == b.computed && a.emitted == b.emitted &&
           a.applied == b.applied && a.choice.word == b.choice.word && a.choice.reason == b.choice.reason,
           "observation de hauteur");
    for (int d = 0; d < randomDomainCount; ++d) {
      const auto domain = static_cast<RandomDomain>(d);
      expect(seq.random().count(domain) == native.random().count(domain) &&
             seq.random().state(domain) == native.random().state(domain), "compteur ou état du générateur");
    }
    Trace point{now, seq.step, bridge.output(), {}, 0};
    auto emitted = ref;
    for (int i = 0; i < curveCount; ++i) {
      const auto& actual = seq.curveObservation(i);
      const auto& obs = native.curveObservation(i);
      expect(actual.event == obs.event && actual.step == obs.step && actual.memory == obs.memory &&
             actual.generated == obs.generated && actual.original == obs.original && actual.emitted == obs.emitted &&
             seq.drift(i).fixedDrift() == native.drift(i).fixedDrift(), "visite, valeur ou Drift");
      point.events[i] = actual.event;
      if (obs.event != (trace.empty() ? 0 : trace.back().events[i])) {
        mask &= ~(1u << i);
        if (native.drift(i).settings.bipolar) mask |= 1u << i;
      }
      if (!bridge.switches[i]) emitted.curves[i] = 0;
    }
    point.mask = bridge.mask();
    expect(point.mask == mask, "polarité effective du segment");
    expect(same(point.out, emitted), "hauteur, Gate, vélocité ou courbe");
    trace.push_back(point);
  }

  // Le scénario décide si cette frontière coupe le lot en cours. Les tranches
  // de 256 ne renvoient jamais deux fois les informations du début de bloc.
  void block(const Timeline& line, int size, const TransportInfo& host, bool cut = false,
             bool run = false, bool reset = false) {
    if (size > 0) {
      if (cut || reset) {
        due = now;
        held = -1;
      }
      bridge.toggleRun = run;
      bridge.reset = reset;
      bridge.beginBlock(host, true);
    }
    const int end = now + size;
    while (now < end) {
      const int chunk = std::min(end, now + 256);
      while (now < chunk) {
        expect(bridge.remaining() == due - now, "frontière de lot décalée");
        if (now == due) {
          batch(line.at(now), run, reset);
          run = reset = false;
          due += batchFrames;
        }
        const int n = std::min(chunk, due) - now;
        bridge.advance(n);
        now += n;
        expect(same(bridge.output(), trace.back().out), "valeur non tenue sur les 64 échantillons");
      }
    }
    expect(bridge.remaining() == due - now && bridge.batches() == trace.size(), "lot en trop ou reliquat perdu");
  }

  void play(const Timeline& line, int size) { block(line, size, line.host(now)); }
};

void clocks(Bench& b) {
  constexpr int sizes[]{0, 1, 17, 63, 64, 65, 127, 128, 257, 512, 2049};
  Timeline line;
  t2::load(b.bridge.initial);
  for (int rate : {44100, 48000, 96000}) {
    line.rate = rate;
    for (int size : sizes) {
      b.prepare(rate, std::to_string(rate) + " Hz, " + (size ? std::to_string(size) : "mélange avec blocs vides"));
      int i = 0;
      constexpr int end = 1024 * batchFrames;
      while (b.now < end) {
        const int n = size ? size : sizes[i++ % std::size(sizes)];
        b.play(line, std::min(end - b.now, n));
      }
      b.expect(b.trace.size() == 1024 && b.bridge.remaining() == 0, "grille incomplète");
      for (int k = 0; k < 1024; ++k) b.expect(b.trace[k].frame == k * 64, "date absolue");
    }
  }
  t2::gates(b.bridge.initial);
  for (int rate : {44100, 96000, 48000}) {
    line.rate = rate;
    b.prepare(rate, "changement de fréquence vers " + std::to_string(rate));
    b.play(line, 17);
    b.play(line, 0);
    b.play(line, 48);
    b.expect(b.trace.size() == 2 && b.trace[1].frame - 17 == 47 && b.bridge.remaining() == 63 &&
             b.bridge.output().gate == 1.0 / 127, "cas manuel 17 + 48 avec note active");
  }
  b.play(line, 12033 - b.now);
  b.expect(b.trace.front().out.pitch == 60.0 / 127 && b.trace.back().frame == 12032 &&
           b.trace.back().step == 2 && b.trace.back().out.pitch == 67.0 / 127 &&
           b.trace.back().out.gate == 64.0 / 127 && b.trace[b.trace.size() - 2].out.gate == 0,
           "témoin manuel du troisième pas");

  for (int probability : {0, 50, 100}) {
    t2::gates(b.bridge.initial, probability);
    b.prepare(line.rate, "Portes " + std::to_string(probability) + " %, première passe");
    b.play(line, 1024 * batchFrames);
    const auto first = b.trace;
    b.prepare(line.rate, "Portes, graine identique");
    for (int i = 0; i < 1024; ++i) b.play(line, batchFrames);
    for (size_t i = 0; i < first.size(); ++i)
      b.expect(first[i].frame == b.trace[i].frame && first[i].step == b.trace[i].step &&
               same(first[i].out, b.trace[i].out) && first[i].events == b.trace[i].events,
               "deuxième passe à graine identique");
    b.expect((b.native.random().count(RandomDomain::Gate) > 0) == (probability == 50), "tirages Gate");
  }
}

void grids(Bench& b) {
  Timeline line;
  for (int division = 0; division < divisionCount; ++division)
    for (int swing : {0, 100})
      for (int bpm : {60, 120, 180})
        for (int num : {4, 3, 7}) {
          line.num = num;
          line.den = num == 7 ? 8 : 4;
          line.bpm = bpm;
          line.ppq = swing ? -0.125 : 5.125;
          t2::load(b.bridge.initial, num == 3 ? 1 : 64);
          b.bridge.initial.setPolicy(num == 4 ? MusicalPolicy::Legacy : MusicalPolicy::LogicalV1);
          b.bridge.initial.setTiming(Timing{division, swing, {true, false, true, false, true}});
          b.prepare(line.rate, "division " + std::to_string(division) + ", Swing " + std::to_string(swing) +
                               ", BPM " + std::to_string(bpm) + ", mesure " + std::to_string(num));
          // Au moins quatre pas, y compris pour la blanche à 60 BPM.
          b.play(line, 128 + static_cast<int>(4 * divisionTicks[division] * line.rate * 60 / (bpm * quarter)));
        }

  line = {};
  t2::load(b.bridge.initial);
  b.prepare(line.rate, "changements de tempo avec reliquat");
  for (double bpm : {120.0, 90.0, 1.0, 999.999, 180.0}) {
    line.ppq = line.at(b.now).position / quarter;
    line.origin = b.now;
    line.bpm = bpm;
    b.play(line, 8195);
  }
  for (double q : {14.125, -2.0, 0.0, 7.5}) {
    line.ppq = q;
    line.origin = b.now;
    b.block(line, 6301, line.host(b.now), true);
  }
  // Rupture détectable uniquement par les échantillons projet.
  line.ppq += 1;
  auto moved = line.host(b.now);
  moved.samples += 16000;  // 180 BPM
  moved.hasPpq = false;
  b.block(line, 2001, moved, true);
}

void loops(Bench& b) {
  t2::ties(b.bridge.initial, false, false, true);
  for (int cycle : {24000, 23983}) {
    for (bool inside : {false, true}) {
      Timeline line;
      line.right = cycle / 24000.0;
      b.prepare(line.rate, inside ? "boucle dans le bloc" : "boucle entre blocs");
      b.play(line, inside ? cycle + 123 : cycle);
      b.play(line, cycle + 257);
      b.expect(b.trace[374].out.gate > 0 && b.trace[375].out.gate > 0 && b.trace[375].step == 0,
               "Tie rompu au retour de boucle");
    }
  }
  Timeline outside;
  outside.left = 2;
  outside.right = 3;
  for (double q : {-0.25, 4.25}) {
    outside.ppq = q;
    b.prepare(outside.rate, "hors des limites du cycle");
    b.play(outside, 8193);
  }
}

void fallbacks(Bench& b) {
  t2::load(b.bridge.initial);
  Timeline line;
  line.ppq = -0.25;
  line.bar = -0.375;
  line.num = 7;
  line.den = 8;
  line.bpm = 90;
  for (int k = 0; k < 10; ++k) {
    b.prepare(line.rate, "champ absent ou invalide " + std::to_string(k));
    b.play(line, 401);
    auto h = line.host(b.now);
    switch (k) {
      case 0: h.hasBpm = false; h.bpm = 180; break;
      case 1: h.hasPpq = false; h.ppq = 7; break;
      case 2: h.hasBar = false; h.barStart = -1; break;
      case 3: h.hasSignature = false; h.numerator = 3; break;
      case 4: h.hasSamples = false; h.samples = 8000; break;
      case 5: h.looping = true; h.loopEnd = 1; break;  // bornes absentes
      case 6: h.hasLoop = true; h.loopEnd = 1; break;  // cycle inactif
      case 7: h.looping = h.hasLoop = true; h.loopStart = 2; h.loopEnd = 1; break;
      case 8: h = {}; h.valid = h.playing = true; break;
      case 9: h = {}; break;
    }
    b.block(line, 115201, h);  // traverser une mesure extrapolée
    b.play(line, 4097);
    b.expect(b.bridge.sequencer().running, "faux arrêt");
    Timeline returned;
    returned.origin = b.now;
    returned.bar = -0.5;
    returned.num = 3;
    returned.bpm = 180;
    b.block(returned, 3072, returned.host(b.now), true);  // retour de repères différents, PPQ zéro valable
  }
  line = {};
  b.prepare(line.rate, "premier Play sans repère");
  TransportInfo blank;
  blank.playing = blank.valid = true;
  b.block(line, 17, blank);
  for (double bad : {0.0, -1.0, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity(),
                     std::numeric_limits<double>::min(), std::numeric_limits<double>::max()}) {
    auto h = line.host(b.now);
    h.bpm = bad;
    h.ppq = std::numeric_limits<double>::infinity();
    h.barStart = 200;
    h.denominator = 0;
    h.hasLoop = h.looping = true;
    h.loopEnd = std::numeric_limits<double>::infinity();
    b.block(line, 513, h);
  }
  b.play(line, 6001);
  line.ppq = -0.25;
  line.num = 3;
  b.prepare(line.rate, "mesure manquante en prélecture négative");
  auto negative = line.host(0);
  negative.hasBar = false;
  b.block(line, 2017, negative);
  b.expect(b.bridge.transport().barStart == -3 * quarter, "arrondi inférieur");
}

void commands(Bench& b) {
  Timeline line;
  line.play = false;
  t2::gates(b.bridge.initial, 50);
  b.prepare(line.rate, "Inconnu, RUN, prise de lecture et arrêt réel");
  b.block(line, 321, {});
  b.expect(!b.bridge.sequencer().running && b.bridge.output().gate == 0, "attaque sans transport");
  b.play(line, 63);
  b.block(line, 512, line.host(b.now), false, true);
  b.block(line, 8017, {});
  b.expect(b.bridge.sequencer().localRun && b.bridge.sequencer().running, "RUN interrompu sur Inconnu");
  line.play = true;
  line.origin = b.now;
  b.block(line, 71, line.host(b.now), true);
  for (bool bar : {false, true}) {
    b.bridge.requestResync(bar);
    b.native.requestResync(bar);
    b.play(line, bar ? 96001 : 24001);
    b.expect(b.native.resyncState == ResyncState::Applied, "Resync non appliqué");
  }
  line.play = false;
  line.ppq = 0;
  line.origin = b.now;
  b.block(line, 64, line.host(b.now), true);
  b.expect(!b.bridge.sequencer().localRun && !b.bridge.sequencer().running, "RUN restant à l'arrêt");
  b.block(line, 64, line.host(b.now), false, true);
  b.expect(b.bridge.sequencer().running, "RUN demandé à l'arrêt");
  b.block(line, 64, line.host(b.now), false, true);
  b.expect(!b.bridge.sequencer().running, "arrêt du RUN");
}

void curves(Bench& b) {
  Timeline line;
  for (bool inverse : {false, true})
    for (int level : {0, 50, 100})
      for (bool drift : {false, true}) {
        t2::curves(b.bridge.initial, inverse, level, drift);
        b.bridge.initial.setTiming(Timing{3, 100, {true, false, true, false, true}});
        b.prepare(line.rate, "courbes, niveau " + std::to_string(level));
        b.play(line, 3011);
        // Inversion des modes en cours de segment : ni immédiate, ni commune aux quatre visites.
        const unsigned before = inverse ? 3u : 12u;
        b.expect(b.bridge.mask() == before, "masque initial");
        for (int i = 0; i < curveCount; ++i) {
          auto g = b.native.drift(i).settings;
          g.bipolar = !g.bipolar;
          b.native.setCurveGeneration(i, g);
          b.bridge.setCurveGeneration(i, g);
        }
        b.play(line, 4000);
        b.expect(b.bridge.mask() == (before ^ 5u), "groupes décalés par Swing");
        b.play(line, 1999);
        b.expect(b.bridge.mask() == (before ^ 15u), "deuxième groupe décalé");
        // Le témoin reste sur ON, y compris pendant chaque coupure.
        for (int i = 0; i < curveCount; ++i) {
          b.bridge.switches[i] = false;
          b.play(line, 12501);
          b.bridge.switches[i] = true;
          b.play(line, 333);
        }
        bool negative = false;
        for (const auto& point : b.trace)
          for (double v : point.out.curves) negative |= v < 0;
        if (level != 0) b.expect(negative, "aucune valeur BI négative");
        for (int i = 0; i < curveCount; ++i) {
          if (!level) b.expect(b.bridge.output().curves[i] == 0, "niveau nul");
          b.expect((b.native.random().count(curveDomain(i)) != 0) == drift, "tirages Drift non exercés");
        }
      }

  t2::curves(b.bridge.initial);
  b.prepare(line.rate, "maintien des sorties, arrêt, Reset et déplacement");
  b.play(line, 13001);
  auto held = b.bridge.output();
  b.block(line, 11, line.host(b.now), true, false, true);
  b.expect(same(held, b.bridge.output()), "perte des courbes au Reset");
  b.play(line, 12025);
  held = b.bridge.output();
  line.play = false;
  b.block(line, 321, line.host(b.now), true);
  b.expect(same(held, b.bridge.output()), "perte des courbes à l'arrêt");
  line.play = true;
  line.origin = b.now;
  b.block(line, 8107, line.host(b.now), true);
  for (int i = 0; i < curveCount; ++i) {
    auto generation = b.native.drift(i).settings;
    generation.bipolar = !generation.bipolar;
    b.native.setCurveGeneration(i, generation);
    b.bridge.setCurveGeneration(i, generation);
  }
  line.origin = b.now;
  line.ppq = 4.5;
  b.block(line, 1, line.host(b.now), true);
  b.expect(b.bridge.mask() == 3, "polarité du premier segment après déplacement");
  b.play(line, 25002);
}

template <typename Test>
std::string check(Test run) {
  Bench b;
  try {
    run(b);
  } catch (const std::string& detail) {
    return detail;
  }
  return {};
}
}  // namespace

void test_tensor_clock() {
  const auto clock = check(clocks);
  tk::result("T2-CLOCK-01", clock.empty(), "%s", clock.empty() ?
             "3 fréquences, 11 découpages de 1024 lots, changements de fréquence et témoin à 12032" : clock.c_str());
  const auto transport = check([](Bench& b) {
    grids(b);
    loops(b);
    fallbacks(b);
    commands(b);
  });
  tk::result("T2-TR-01", transport.empty(), "%s", transport.empty() ?
             "198 grilles, limites de tempo, ruptures, boucles, replis, Resync et RUN" : transport.c_str());
  const auto cv = check(curves);
  tk::result("T2-CV-01", cv.empty(), "%s", cv.empty() ?
             "4 courbes, modes croisés, 3 niveaux, Swing, Drift, sorties coupées et reprises" : cv.c_str());
}
