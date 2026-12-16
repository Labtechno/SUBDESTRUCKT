// T2, R6. La seule entrée clavier est Engine::process. Les dates TENSOR sont
// établies sur un deuxième séquenceur natif, sans reprendre les fronts du pont.
#include "TestKit.h"
#include "support/TensorPatterns.h"
#include "support/TensorTestAccess.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace {
using namespace sbd;
using Access = TensorTestAccess;
using Policy = tensor::MusicalPolicy;

struct Voice {
  std::unique_ptr<Engine> owner = std::make_unique<Engine>();
  Engine& e = *owner;
  TensorBridge& bridge = Access::bridge(e);
  tensor::Sequencer model{48000};
  int now = 0, origin = 0;
  double anchor = 0, bpm = 120;
  bool playing = true;
  int mode = 0, priority = 0;
  float l[2049]{}, r[2049]{};

  void expect(bool ok, const char* message) const {
    if (tk::check(ok, __FILE__, __LINE__, message)) return;
    tk::info("n=%d, mode=%d, priorité=%d, pas=%d, Gate=%d, note=%d, vélocité=%d, pile=%d, relances=%llu",
             now - 1, mode, priority, bridge.sequencer().step, int(Access::gate(e)), Access::note(e),
             Access::velocity(e), Access::size(e), static_cast<unsigned long long>(Access::retriggers(e)));
    throw std::string(message) + " à " + std::to_string(now - 1);
  }

  void prepare(int legato = 0, int pr = 0) {
    mode = legato;
    priority = pr;
    auto params = ParamValues::defaults();
    params[ParamId::TensorEnabled] = 1;
    params[ParamId::VoiceMode] = static_cast<float>(mode);
    params[ParamId::VoicePriority] = static_cast<float>(priority);
    // Le délai de 5 ms rend les trois déclenchements observables sur le
    // premier échantillon et se termine bien avant le prochain pas.
    params[ParamId::AmpTrigger] = 0;    // Voice
    params[ParamId::EnvWtTrigger] = 1;  // Note
    params[ParamId::EnvFmTrigger] = 2;  // Gate
    params[ParamId::AmpDelay] = params[ParamId::EnvWtDelay] = params[ParamId::EnvFmDelay] = 0.005f;
    e.setParameters(params);
    Access::activate(e);
    bridge.initial = model;
    expect(e.prepare(48000, 256, Quality::Normal), "préparation");
  }

  double ppq() const { return anchor + (playing ? (now - origin) * bpm / (60.0 * 48000) : 0); }

  void block(int n, const MidiEvent* midi = nullptr, int count = 0) {
    TransportInfo t;
    t.valid = t.hasBpm = t.hasPpq = t.hasSamples = true;
    t.playing = playing;
    t.ppq = ppq();
    t.samples = now;
    t.bpm = bpm;
    e.setTransport(t);
    e.process(l, r, n, midi, count);
    now += n;
  }

  void key(MidiEvent event) { block(1, &event, 1); }
  void until(int end) {
    while (now < end) block(std::min(end - now, 2049));
  }

  void state(int pitch, int velocity, int size, std::uint64_t retriggers) const {
    expect(Access::size(e) == size && Access::gate(e) == (size > 0) && e.testCurrentNote() == pitch,
           "pile, Gate ou sélection");
    if (size > 0) expect(Access::velocity(e) == velocity, "vélocité sélectionnée");
    expect(Access::retriggers(e) == retriggers, "relances de la voix");
  }

  void triggers(bool voice, bool note, bool gate) const {
    const auto delayed = [&](int i) { return e.testEnvStage(i) == Envelope::Stage::Delay; };
    expect(delayed(0) == voice && delayed(1) == note && delayed(2) == gate, "enveloppes Voice, Note, Gate");
  }
};

struct Front {
  int frame, pitch, velocity;
  bool operator==(const Front& o) const {
    return frame == o.frame && pitch == o.pitch && velocity == o.velocity;
  }
};

// Vérifier les deux côtés de chaque frontière : le dernier échantillon du
// lot précédent et le premier du nouveau. Le témoin continue pendant Rest.
std::vector<Front> follow(Voice& v, int batches, bool envelope = false, bool tempoChange = false) {
  auto native = v.model;
  std::vector<Front> trace;
  std::uint64_t launches = 0;
  int previous = -1;
  for (int k = 0; k < batches; ++k) {
    const int frame = k * tensor::batchFrames;
    if (tempoChange && frame == 14336) {
      v.anchor = 14336 / 24000.0;
      v.origin = frame;
      v.bpm = 90;
    }
    tensor::Transport t;
    t.hostPattern = t.playing = true;
    t.tempo = tempoChange && frame >= 14336 ? 90 : 120;
    t.position = tensor::quarter * (t.tempo == 120 ? frame / 24000.0 : 14336 / 24000.0 + (frame - 14336) / 32000.0);
    t.barStart = std::floor(t.position / (4 * tensor::quarter)) * 4 * tensor::quarter;
    const auto out = native.render(t, false, false);
    const int velocity = static_cast<int>(std::lround(127 * out.gate));
    const int pitch = velocity ? static_cast<int>(std::lround(127 * out.pitch)) : -1;
    const bool attack = pitch >= 0 && pitch != previous;
    const bool opened = attack && previous < 0;
    const bool triggered = opened || (attack && v.mode == 0);
    if (triggered) ++launches;

    v.block(1);
    const auto& actual = v.bridge.output();
    v.expect(v.now == frame + 1 && v.bridge.batches() == static_cast<std::uint64_t>(k + 1) &&
             v.bridge.sequencer().step == native.step && out.pitch == actual.pitch && out.gate == actual.gate &&
             std::equal(out.curves, out.curves + tensor::curveCount, actual.curves), "lot natif");
    v.state(pitch, velocity, pitch >= 0 ? 1 : 0, launches);
    if (pitch >= 0) v.expect(Access::held(v.e, pitch, true), "propriétaire TENSOR absent");
    if (previous != pitch) {
      if (previous >= 0) v.expect(!Access::held(v.e, previous, true), "ancienne hauteur TENSOR retenue");
      trace.push_back({frame, v.e.testCurrentNote(), pitch < 0 ? 0 : Access::velocity(v.e)});
    }
    if (envelope && pitch >= 0 && (attack || frame == 12032)) v.triggers(triggered, attack, opened);
    v.block(63);
    v.state(pitch, velocity, pitch >= 0 ? 1 : 0, launches);
    previous = pitch;
  }
  return trace;
}

void notes() {
  for (int probability : {0, 50, 100}) {
    std::vector<Front> first;
    for (int pass = 0; pass < 2; ++pass) {
      Voice v;
      t2::gates(v.model, probability);
      v.prepare();
      const auto fronts = follow(v, 750);
      if (pass == 0) first = fronts;
      else v.expect(fronts == first, "rejeu à graine identique");
      if (probability == 0) v.expect(fronts.empty(), "note après refus");
      if (probability == 50) v.expect(!fronts.empty() && fronts.size() < 12, "probabilité intermédiaire");
      if (probability == 100) {
        // 6 000 échantillons par pas. Le premier Gate dure au minimum deux lots.
        // Les deux suivants durent floor(3 000/64)+1 et floor(5 940/64)+1 lots.
        const std::vector<Front> expected{{0, 60, 1}, {128, -1, 0}, {12032, 67, 64}, {15040, -1, 0},
                                          {18048, 72, 127}, {24000, -1, 0}};
        v.expect(fronts.size() >= expected.size() && std::equal(expected.begin(), expected.end(), fronts.begin()),
                 "témoin manuel des trois longueurs");
      }
    }
  }
  for (auto policy : {Policy::Legacy, Policy::LogicalV1}) {
    Voice edges;
    t2::gates(edges.model);
    auto& p = edges.model.patterns[0];
    p.steps[0] = 128;
    p.steps[2] = 128 + 60;
    p.steps[3] = 255;
    edges.model.setPolicy(policy);
    edges.prepare();
    const auto result = follow(edges, 375);
    edges.expect(result.size() >= 5 && result[0].pitch == 0 && result[2].pitch == 60 && result[4].pitch == 127,
                 "bornes MIDI");

    Voice generated;
    t2::load(generated.model);
    generated.model.setPolicy(policy);
    generated.model.setTiming(tensor::Timing{3, 100});
    generated.prepare();
    follow(generated, 800, false, true);
    generated.expect(generated.bridge.sequencer().random().count(tensor::RandomDomain::Pitch) > 0, "Mutation inactive");
  }
}

void ties() {
  for (int mode : {0, 1})
    for (int pr : {0, 1, 2})
      for (bool descending : {false, true}) {
        Voice v;
        t2::ties(v.model, descending);
        // Des niveaux différents dans le motif ne doivent pas remplacer le
        // Gate réellement émis, qui reste à 100 pendant la phrase liée.
        v.model.patterns[0].articulation[1].level = 7;
        v.model.patterns[0].articulation[2].level = 121;
        v.prepare(mode, pr);
        const auto fronts = follow(v, 280, true);
        const std::vector<Front> expected{{0, descending ? 64 : 60, 100}, {6016, descending ? 60 : 64, 100},
                                          {15040, -1, 0}};
        v.expect(fronts == expected, "phrase liée et pas répété");
      }

  for (auto policy : {Policy::Legacy, Policy::LogicalV1})
    for (bool wrap : {false, true}) {
      Voice v;
      t2::ties(v.model, false, !wrap, wrap);
      v.model.setPolicy(policy);
      v.prepare(1);
      const auto fronts = follow(v, 535, true);
      if (wrap)
        v.expect(fronts.size() >= 5 && fronts[2] == Front{18048, 60, 100} && fronts[3] == Front{24000, 64, 100},
                 "Tie dernier/premier pas");
      else
        v.expect(fronts.size() >= 3 && fronts[2] == Front{18048, -1, 0}, "Tie vers Rest");
    }

  for (int cut : {0, 1, 2}) {
    Voice v;
    t2::ties(v.model);
    v.prepare(1);
    v.until(10017);  // ni frontière de lot ni frontière de pas
    v.state(64, 100, 1, 1);
    if (cut == 0) v.bridge.reset = true;
    if (cut == 1) v.playing = false;
    if (cut == 2) {
      v.origin = v.now;
      v.anchor = 8.875;  // déplacement sur un silence, sans rejouer les pas traversés
    }
    v.block(1);
    v.state(-1, 0, 0, 1);
    v.block(127);
    v.state(-1, 0, 0, 1);
  }
}

// Q1. Dans la seconde passe, le même rendez-vous est à l'intérieur d'un
// bloc plus grand que le maximum préparé, après une première découpe DSP.
void pair(int mode, int pr, int key, int seq, int delta, bool keyOffFirst) {
  Voice v;
  t2::gates(v.model);
  auto& p = v.model.patterns[0];
  const bool internal = keyOffFirst && key != seq;
  p.steps[0] = internal ? 60 : static_cast<std::uint8_t>(128 + seq);
  p.steps[2] = static_cast<std::uint8_t>(128 + seq);
  p.articulation[0] = {64, 50, false};
  v.prepare(mode, pr);
  if (internal) {
    v.until(11753);
    v.state(-1, 0, 0, 0);
    const auto event = MidiEvent::noteOn(12032 - v.now + delta, key, 91);
    v.block(400, &event, 1);
  } else if (delta < 0) {
    v.playing = false;
    v.key(MidiEvent::noteOn(0, key, 91));
    v.state(key, 91, 1, 1);
    v.playing = true;
    v.origin = v.now;
    v.block(1);
  } else {
    if (delta > 0) {
      v.block(1);
      v.state(seq, 64, 1, 1);
    }
    v.key(MidiEvent::noteOn(0, key, 91));
  }

  const bool keyFirst = delta < 0;
  const bool keyboard = pr == 0 ? !keyFirst : key == seq ? keyFirst : pr == 1 ? key < seq : key > seq;
  const int winner = keyboard ? key : seq;
  const auto launches = 1u + static_cast<unsigned>(!mode && (pr == 0 || winner != (keyFirst ? key : seq)));
  v.state(winner, keyboard ? 91 : 64, 2, launches);
  v.expect(Access::held(v.e, key, false) && Access::held(v.e, seq, true), "deux origines en concurrence");
  if (keyOffFirst) {
    v.key(MidiEvent::noteOff(0, key));
    v.state(seq, 64, 1, launches);
    v.expect(Access::held(v.e, seq, true) && !Access::held(v.e, key, false), "retrait clavier");
    v.key(MidiEvent::noteOff(0, seq));  // retrait absent, même hauteur que la note TENSOR
    v.state(seq, 64, 1, launches);
    v.playing = false;
    v.block(1);
  } else {
    v.playing = false;
    v.block(1);
    v.state(key, 91, 1, launches);
    v.expect(Access::held(v.e, key, false) && !Access::held(v.e, seq, true), "retrait TENSOR");
    v.key(MidiEvent::noteOff(0, key));
  }
  v.state(-1, 0, 0, launches);
}

void fullKeyboard(int mode, int pr) {
  Voice v;
  t2::ties(v.model);
  v.prepare(mode, pr);
  v.playing = false;
  for (int i = 0; i < 128; ++i) {
    v.key(MidiEvent::noteOn(0, i, 91));
    v.state(pr == 1 ? 0 : i, 91, i + 1, mode || pr == 1 ? 1 : i + 1);
  }
  const std::uint64_t initial = mode || pr == 1 ? 1 : 128;
  v.playing = true;
  v.origin = v.now;
  const int fixed = pr == 1 ? 0 : 127;
  v.until(v.origin + 6016);
  v.state(pr == 0 ? 60 : fixed, pr == 0 ? 100 : 91, 129, initial + (!mode && pr == 0));
  v.block(1);  // la paire liée doit tenir en plus des 128 touches
  const auto launches = initial + (!mode && pr == 0 ? 2 : 0);
  v.state(pr == 0 ? 64 : fixed, pr == 0 ? 100 : 91, 129, launches);
  v.triggers(!mode && pr == 0, true, false);
  v.expect(Access::held(v.e, 64, true) && !Access::held(v.e, 60, true), "chevauchement lié");
  for (int i = 0; i < 128; ++i) v.expect(Access::held(v.e, i, false), "touche évincée");
  for (int i = 0; i < 128; ++i) {
    const int key = pr == 1 ? 127 - i : i;
    v.key(MidiEvent::noteOff(0, key));
    const bool tensorWins = pr == 0 || i == 127;
    v.state(tensorWins ? 64 : fixed, tensorWins ? 100 : 91, 128 - i, launches);
    v.expect(!Access::held(v.e, key, false), "touche pendante");
  }
  v.playing = false;
  v.block(1);
  v.state(-1, 0, 0, launches);
}

void keyboardOrder() {
  Voice v;
  t2::ties(v.model);
  v.prepare();
  const MidiEvent simultaneous[]{MidiEvent::noteOn(0, 72, 92), MidiEvent::noteOn(0, 63, 88),
                                 MidiEvent::noteOn(0, 72, 94)};
  v.block(1, simultaneous, 3);
  v.state(72, 94, 3, 4);  // Last, doublon replacé en tête après TENSOR puis les autres touches
  v.key(MidiEvent::noteOff(0, 72));
  v.state(63, 94, 2, 4);  // retour entre touches : règle historique de vélocité
  const double keyHz = v.e.testF0();
  v.key(MidiEvent::pitchBend(0, 8191));
  const double bend = std::exp2(2.0 / 12);
  v.expect(v.e.testF0() == keyHz * bend, "pitch bend du clavier");
  v.key(MidiEvent::noteOff(0, 63));
  v.state(60, 100, 1, 4);
  const double bentHz = v.e.testF0();
  v.key(MidiEvent::pitchBend(0, 0));
  v.expect(bentHz == v.e.testF0() * bend, "pitch bend sur le retour à TENSOR");
  v.playing = false;
  v.block(1);
  v.state(-1, 0, 0, 4);
}

void voices() {
  keyboardOrder();
  for (int mode : {0, 1})
    for (int pr : {0, 1, 2}) {
      for (int delta : {-1, 0, 1})
        for (bool keyOffFirst : {true, false}) {
          pair(mode, pr, 60, 67, delta, keyOffFirst);
          pair(mode, pr, 67, 60, delta, keyOffFirst);
          pair(mode, pr, 60, 60, delta, keyOffFirst);
        }
      fullKeyboard(mode, pr);
    }
}

std::string check(void (*run)()) {
  try {
    run();
  } catch (const std::string& detail) {
    return detail;
  }
  return {};
}
}  // namespace

void test_tensor_voice() {
  const auto note = check(notes);
  tk::result("T2-NOTE-01", note.empty(), "%s", note.empty() ?
             "hauteurs et niveaux, 1/50/99 %, deux passes, refus, Swing, tempo, Mutation et départ à 12032" : note.c_str());
  const auto tie = check(ties);
  tk::result("T2-TIE-01", tie.empty(), "%s", tie.empty() ?
             "Tie montant, descendant, identique, Rest, rebouclage, interruptions et enveloppes Voice/Note/Gate" : tie.c_str());
  const auto voice = check(voices);
  tk::result("T2-VOICE-01", voice.empty(), "%s", voice.empty() ?
             "6 modes et priorités, 108 confrontations à -1/0/+1, ordres de retrait et 128 touches avec Tie" : voice.c_str());
}
