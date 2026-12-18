// U1 A0. Témoins du § 10. Tous les lecteurs s'exécutent entre les blocs.
// La partie commune peut aussi être compilée contre le moteur antérieur au § 13.
#pragma once
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#include "core/WtAssets.h"
#include "ui/FmInteractionPanel.h"
#include "ui/MainEditor.h"
#include "ui/PerfScreens.h"
#include <complex>
#include <cstring>
#include <sstream>
#include <stdexcept>

namespace u1a0 {
using namespace sbd;
using ui::MainEditor;
using Processor = SubdestrucktProcessor;
using Id = ParamId;
#define U1_REQUIRE(x) do { \
  ++tk::state().checks; \
  if (!(x)) throw std::runtime_error(std::to_string(__LINE__) + " " #x); \
} while (false)

struct Transport final : juce::AudioPlayHead {
  PositionInfo pos;
  juce::Optional<PositionInfo> getPosition() const override { return pos; }
};

inline PluginState song() {
  auto s = factoryPresets().at(1).second;
  U1_REQUIRE(s.bank == "factory:metal" && s.routes.size() == 3);
  U1_REQUIRE(std::any_of(s.routes.begin(), s.routes.end(), [](const Route& r) {
    return r.enabled && r.cls == CausalClass::Delayed;
  }));
  s.seed = 20261218;
  s.params[Id::WtZ] = .5f;
  s.params[Id::WtZAType] = 2;
  s.params[Id::CrossAudioMode] = 2;
  s.params[Id::DstWt1Type] = s.params[Id::DstFm1Type] = 1;
  s.params[Id::Macro1] = .75f;
  ModRoute r;
  r.source = ModSource::EnvWt;
  r.via = ModSource::Macro1;
  r.dest = Id::WtLevel;
  r.depth = -.25f;
  U1_REQUIRE(modAdd(s.mod, r).ok && modRouteStatus(s.mod).back() == ModInactive::Active);
  tensor::Pattern pattern;
  pattern.length = 4;
  for (int i = 0; i < 4; ++i) {
    pattern.steps[i] = static_cast<std::uint8_t>(128 + 54 + i);
    pattern.articulation[i] = {106, 77, false, 100};
  }
  U1_REQUIRE(editTensorMemory(s.tensor, 0, pattern).changed());
  s.params[Id::TensorEnabled] = 1;
  return s;
}

inline std::string digest(const std::string& bytes) { return sha256Hex(bytes.data(), bytes.size()); }

struct Take {
  std::string samples;
  long long allocations = 0;
  int blocks = 0;
  bool networkIdle = true;
};

// Les deux canaux sont conservés sans arrondi, y compris les zéros signés.
template<class Reader>
Take render(const PluginState& s, int rate, int block, bool sequence, Reader& reader) {
  Transport host;
  host.pos.setBpm(120);
  host.pos.setIsPlaying(true);
  auto owner = std::make_unique<Processor>();
  auto& p = *owner;
  U1_REQUIRE(p.applyState(s));
  p.setPlayHead(&host);
  p.prepareToPlay(rate, block);
  auto& t = p.telemetry();
  U1_REQUIRE(t.supported.load() && p.snapshotState().tensor == s.tensor && p.currentMod() == s.mod);
  Take take;
  const int delay = p.getLatencySamples();
  take.samples.append(reinterpret_cast<const char*>(&delay), sizeof delay);
  juce::AudioBuffer<float> audio(2, block);
  juce::MidiBuffer midi;
  midi.ensureSize(4096);
  bool sound = false, started = false, disabled = false, resumed = false;
  const int off = rate / (3 * block), on = 2 * rate / (3 * block);
  for (int pos = 0, step = 0; pos < rate; pos += block, ++step) {
    const int n = std::min(block, rate - pos);
    audio.setSize(2, n, false, false, true);
    audio.clear();
    host.pos.setTimeInSamples(pos);
    host.pos.setPpqPosition(2. * pos / rate);
    midi.clear();
    // Laisser le départ et le retour de TENSOR seuls au clavier.
    if (step == off + 2) midi.addEvent(juce::MidiMessage::noteOn(1, 67, juce::uint8(99)), 7);
    if (step == on - 2) midi.addEvent(juce::MidiMessage::noteOff(1, 67), 3);
    if (sequence && (step == off || step == on))
      p.parameters().param(idx(Id::TensorEnabled))->setValueNotifyingHost(step == on ? 1.f : 0.f);
    if (step % 16 == 0)
      p.parameters().param(idx(Id::WtX))->setValueNotifyingHost((step / 16) % 2 ? .75f : .25f);
    if (step == off) U1_REQUIRE(p.setBank("factory:basic"));
    reader.before(p, step, (rate + block - 1) / block);
    tk::allocationCount().store(0);
    tk::countingAllocations().store(true);
    p.processBlock(audio, midi);
    tk::countingAllocations().store(false);
    take.allocations += tk::allocationCount().load();
    ++take.blocks;
    take.networkIdle &= !t.netScopeWanted.load() && !t.fmScope.write.load() && !t.wtScope.write.load();
    reader.after(p, n);
    if (sequence) {
      const auto note = t.currentNote.load();
      const bool played = t.gate.load() && note >= 54 && note <= 57;
      if (step < off) started |= played;
      else if (step < on) disabled |= t.gate.load() && note == 67 && p.parameters().base(idx(Id::TensorEnabled)) == 0.f;
      else resumed |= played;
    }
    for (int c = 0; c < 2; ++c) {
      const float* v = audio.getReadPointer(c);
      for (int i = 0; i < n; ++i) {
        U1_REQUIRE(std::isfinite(v[i]));
        sound |= v[i] != 0;
      }
      take.samples.append(reinterpret_cast<const char*>(v), n * sizeof(float));
    }
  }
  reader.close(p);
  U1_REQUIRE(sound && (!sequence || (started && disabled && resumed)));
  U1_REQUIRE(take.samples.size() == sizeof delay + 8u * rate);
  return take;
}

struct Closed {
  void before(Processor&, int, int) {}
  void after(Processor&, int) {}
  void close(Processor&) {}
};

inline std::string legacy(int version) {
  auto state = defaultState();
  if (version == 7) state.routes.back().enabled = false;
  if (version == 8) {
    ModRoute r;
    r.source = ModSource::TensorA;
    r.dest = Id::WtX;
    r.depth = .25f;
    U1_REQUIRE(modAdd(state.mod, r).ok);
    state.params[Id::TensorEnabled] = 1;
  }
  if (version >= 9) state = song();
  std::istringstream input(encodeState(state, "U1", StateScope::Daw));
  std::string text = "SUBDESTRUCKT_STATE " + std::to_string(version) + "\n", line;
  int index = 0;
  while (std::getline(input, line)) {
    if (line.rfind("SUBDESTRUCKT_STATE ", 0) == 0) continue;
    if (line.rfind("param ", 0) == 0) {
      if (paramSpec(index++).version > version) continue;
    } else if (version == 1 && line.rfind("topology ", 0) && line.rfind("route ", 0) && line != "end") {
      continue;
    }
    if (version == 9) {
      if (line == "tensor_begin 2") line = "tensor_begin 1";
      if (line.rfind("tensor_param tensor.enabled ", 0) == 0) continue;
    }
    text += line + "\n";
  }
  U1_REQUIRE(index == kNumSoundParams);
  return text;
}

inline std::vector<PluginState> corpus() {
  std::vector<PluginState> states;
  for (int v = 1; v <= 10; ++v) {
    PluginState s;
    std::string err;
    U1_REQUIRE(decodeState(legacy(v), s, err) && s.sourceVersion == v);
    states.push_back(s);
  }
  const auto presets = factoryPresets();
  U1_REQUIRE(presets.size() == 7);
  for (const auto& entry : presets) states.push_back(entry.second);
  const Id destinations[]{Id::EnvWtAttack, Id::EnvFmAttack, Id::EnvAux1Attack, Id::EnvAux2Attack};
  for (int k = 0; k < 4; ++k) {
    auto s = defaultState();
    const auto env = static_cast<ModSource>(int(ModSource::EnvWt) + k);
    ModRoute r;
    r.source = env;
    r.dest = Id::WtX;
    r.depth = .25f;
    U1_REQUIRE(modAdd(s.mod, r).ok);
    r.source = ModSource::Macro1;
    r.via = env;
    r.dest = Id::WtY;
    U1_REQUIRE(modAdd(s.mod, r).ok);
    r.via = ModSource::None;
    r.dest = destinations[k];
    U1_REQUIRE(modAdd(s.mod, r).ok);
    for (auto status : modRouteStatus(s.mod)) U1_REQUIRE(status == ModInactive::Active);
    states.push_back(s);
  }
  auto withCapture = defaultState();
  withCapture.params[Id::DstWt1Type] = 6;
  withCapture.captures = {{0, 0, 48000, 512, std::vector<float>(1024, .03125f)}};
  states.push_back(withCapture);
  auto disabled = song();
  disabled.params[Id::TensorEnabled] = 0;
  states.push_back(disabled);
  return states;
}

inline std::string canonical(Processor& p) {
  std::string proof;
  for (auto scope : {StateScope::Daw, StateScope::Preset}) {
    const auto text = encodeState(p.snapshotState(), "U1", scope);
    PluginState restored;
    std::string error;
    U1_REQUIRE(!text.empty() && decodeState(text, restored, error));
    U1_REQUIRE(encodeState(restored, "U1", scope) == text);
    U1_REQUIRE(!decodeState("SUBDESTRUCKT_STATE 11\n" + text, restored, error) && !error.empty());
    U1_REQUIRE(encodeState(restored, "U1", scope) == text);
    proof += text + error + "\n";
  }
  return proof;
}

// Fin du témoin portable.

// Pas de seconde interrogation de TelemetryWatch. Les rafraîchissements
// manuels sont ceux du banc JUCE, dans la boucle de messages.
struct TestHost : juce::Component {
  TestHost() {
    setBounds(-4000, -4000, 1440, 900);
    setAlpha(0.f);
    addToDesktop(juce::ComponentPeer::windowIsTemporary | juce::ComponentPeer::windowIgnoresKeyPresses |
                 juce::ComponentPeer::windowIgnoresMouseClicks);
    setVisible(true);
  }
};

struct Editor {
  std::unique_ptr<juce::AudioProcessorEditor> root;
  MainEditor& open(Processor& p) {
    root.reset(p.createEditor());
    auto* m = dynamic_cast<MainEditor*>(root.get());
    U1_REQUIRE(m);
    m->showSubTab(1, 0);
    return *m;
  }
};

inline void visit(MainEditor& m, int tab, int sub) {
  m.showSubContext(1, tab, sub);
  m.refreshLayout();
  auto* view = dynamic_cast<ui::SpaceView*>(m.currentView());
  U1_REQUIRE(m.space() == 1 && view && view->currentTab() == tab && view->isVisible());
  if (tab == 1 || tab == 4) {
    int selected = -1;
    bool options = false, regular = false;
    const auto walk = [&](auto&& recurse, juce::Component& c) -> void {
      if (!c.isVisible()) return;
      if (auto* panel = dynamic_cast<ui::FmInteractionPanel*>(&c)) selected = panel->selectedSlot();
      if (auto* control = dynamic_cast<ui::BoundControl*>(&c)) {
        options |= control->boundId() == Id::Lfo1Delay;
        regular |= control->boundId() == Id::Lfo1Rate;
      }
      for (auto* child : c.getChildren()) recurse(recurse, *child);
    };
    walk(walk, *view);
    if (tab == 1) U1_REQUIRE(selected == routeSlot(sub/4+1,sub%4+1));
    else U1_REQUIRE(options == (sub == 1) && regular == (sub == 0));
  }
}

// Un sélecteur par page. Les effectifs ne sont pas dérivés de numSubContexts.
constexpr int pages[] = {1,16,1,1,2,1};
inline void itinerary(MainEditor& m) {
  constexpr int tabs[] = {1,6,10,1};
  int total = 0;
  for (int space = 0; space < 4; ++space) {
    U1_REQUIRE(m.numTabs(space) == tabs[space]);
    for (int t = 0; t < tabs[space]; ++t) {
      const int n = space == 1 ? pages[t] : space == 2 && t < 3 ? 2 : space == 3 ? 4 : 1;
      U1_REQUIRE(m.numSubContexts(space, t) == n);
      for (int k = 0; k < n; ++k) {
        U1_REQUIRE(m.contextName(space, t, k).isNotEmpty());
        ++total;
      }
    }
  }
  U1_REQUIRE(total == 40);
}

struct History {
  Processor& p;
  const bool dirty = p.dirty(), undo = p.canUndo(), redo = p.canRedo();
  const std::string u = p.undoLabel(), r = p.redoLabel(), bytes = canonical(p);
  void check() const {
    U1_REQUIRE(p.dirty() == dirty && p.canUndo() == undo && p.canRedo() == redo);
    U1_REQUIRE(p.undoLabel() == u && p.redoLabel() == r && canonical(p) == bytes);
  }
};

struct Listener final : juce::AudioProcessorListener {
  int edits = 0;
  void audioProcessorParameterChanged(juce::AudioProcessor*, int, float) override { ++edits; }
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails&) override {}
  void audioProcessorParameterChangeGestureBegin(juce::AudioProcessor*, int) override { ++edits; }
  void audioProcessorParameterChangeGestureEnd(juce::AudioProcessor*, int) override { ++edits; }
};

inline void states() {
  std::string sum;
  const auto entries = corpus();
  U1_REQUIRE(entries.size() == 23);
  for (const auto& s : entries) {
    Listener listener;
    auto p = std::make_unique<Processor>();
    U1_REQUIRE(p->applyState(s));
    p->prepareToPlay(48000, 256);
    p->addListener(&listener);
    History history{*p};
    sum += history.bytes;
    Editor editor;
    auto& m = editor.open(*p);
    history.check();
    for (int t = 0; t < 6; ++t) for (int i = 0; i < pages[t]; ++i) {
      visit(m, t, i);
      m.refreshNow();
    }
    history.check();
    editor.root.reset();
    history.check();
    editor.open(*p).refreshNow();
    history.check();
    editor.root.reset();
    history.check();
    p->removeListener(&listener);
    U1_REQUIRE(!listener.edits);
  }
  // Empreinte du témoin portable, compilé sur le Mac avec d1f7f359 puis 537aa8b4.
  U1_REQUIRE(digest(sum) == "cd529670abf193caa099dad805e1db21f5121ba3a4b5fd624c8649411f3ee556");
}

// Fenêtre commune WT/FM. L'ancienne mémoire physique ne vaut pas une
// fenêtre fraîche. Même une écriture en cours invalide cette copie de test.
struct Window {
  uint32_t fm = 0, wt = 0;
  static bool fresh(uint32_t a, uint32_t b, uint32_t oldA, uint32_t oldB, unsigned count) {
    return count && count <= ScopeRing::kSize && a == b && oldA == oldB && a - oldA >= count;
  }
  bool read(const Telemetry& t, MainEditor& owner, bool live, unsigned count) {
    const auto a = t.fmScope.write.load(), b = t.wtScope.write.load();
    const bool ready = live && owner.isShowing() && owner.space() == 1 && ui::DisplayPrefs::reactive() && t.netScopeWanted.load() && fresh(a,b,fm,wt,count);
    fm = a;
    wt = b;
    if (!ready) return false;
    bool heardFm = false, heardWt = false;
    for (unsigned j = 0; j < count; ++j) {
      const auto i = (a - count + j) % ScopeRing::kSize;
      const float f = t.fmScope.data[i].load(), w = t.wtScope.data[i].load();
      U1_REQUIRE(std::isfinite(f) && std::isfinite(w));
      heardFm |= f != 0;
      heardWt |= w != 0;
    }
    return a == t.fmScope.write.load() && b == t.wtScope.write.load() && heardFm && heardWt;
  }
};

struct Audio {
  juce::AudioBuffer<float> buffer{2, 1600};
  juce::MidiBuffer midi;
  bool first = true;
  void play(Processor& p, bool external = false) {
    auto& t = p.telemetry();
    const auto a = t.fmScope.write.load(), b = t.wtScope.write.load(), n = t.scope.write.load();
    U1_REQUIRE(t.netScopeWanted.load() == external);
    midi.clear();
    if (first) midi.addEvent(juce::MidiMessage::noteOn(1, 60, juce::uint8(99)), 0);
    first = false;
    buffer.clear();
    p.processBlock(buffer, midi);
    const auto emitted = external ? 1600u : 0u;
    U1_REQUIRE(t.scope.write.load()-n == 800 && t.fmScope.write.load()-a == emitted &&
               t.wtScope.write.load()-b == emitted && t.netScopeWanted.load() == external);
  }
};

struct Preference {
  bool saved = ui::DisplayPrefs::reactive();
  ~Preference() { ui::DisplayPrefs::setReactive(saved); }
};

inline void visibility() {
  Preference restore;
  ui::DisplayPrefs::setReactive(true);
  auto p = std::make_unique<Processor>();
  U1_REQUIRE(p->applyState(factoryPresets().at(1).second));
  p->prepareToPlay(48000, 1600);
  auto& t = p->telemetry();
  Audio audio;
  Window window;
  audio.play(*p);
  History history{*p};
  // Hôte de test transparent. Seul l'écran PERFORMANCE indépendant
  // détient et libère la demande historique dans le cas positif.
  TestHost host;
  for (bool external : {false,true}) {
    ui::FmWaveScreen performance(*p);
    if (external) {
      host.addAndMakeVisible(performance);
      performance.refresh();
      U1_REQUIRE(performance.captureWanted());
    }
    audio.play(*p, external);
    Editor editor;
    auto& m = editor.open(*p);
    host.addAndMakeVisible(m);
    itinerary(m);
    U1_REQUIRE(m.isShowing() && m.currentView()->isShowing());
    window.fm = t.fmScope.write.load();
    window.wt = t.wtScope.write.load();
    const auto token = t.observation.command();
    for (int tab = 0; tab < 6; ++tab) for (int k = 0; k < pages[tab]; ++k) {
      visit(m, tab, k);
      for (int tick = 0; tick < 3; ++tick) {
        audio.play(*p, external);
        m.refreshNow();
        U1_REQUIRE(t.observation.command() == token && t.netScopeWanted.load() == external);
      }
      const bool live = m.context().watch.live();
      U1_REQUIRE(live && t.engineRate.load() == 48000.);
      U1_REQUIRE(window.read(t, m, live, 512) == external);
      U1_REQUIRE(!window.read(t, m, live, 512));
    }
    m.setVisible(false);
    m.refreshNow();
    audio.play(*p, external);
    m.setVisible(true);
    m.refreshNow();
    audio.play(*p, external);
    for (int i = 0; i <= 30; ++i) m.refreshNow();
    U1_REQUIRE(!m.context().watch.live() && !window.read(t, m, false, 512));
    editor.root.reset();
    audio.play(*p, external);
    if (external) {
      performance.setVisible(false);
      U1_REQUIRE(!performance.captureWanted());
    }
    audio.play(*p);
    auto& again = editor.open(*p);
    host.addAndMakeVisible(again);
    audio.play(*p);
    again.refreshNow();
    U1_REQUIRE(!window.read(t, again, again.context().watch.live(), 512));
    ui::DisplayPrefs::setReactive(false);
    again.refreshNow();
    audio.play(*p);
    editor.root.reset();
    ui::DisplayPrefs::setReactive(true);
    history.check();
  }
  U1_REQUIRE(!Window::fresh(200,201,0,0,100) && !Window::fresh(200,200,0,0,201));
  U1_REQUIRE(!Window::fresh(5000,5000,0,0,4097) && Window::fresh(20,20,UINT32_MAX-9,UINT32_MAX-9,30));
}

// Calcul indépendant des adresses et du spectre pleine bande, avant Z.
struct Axis {
  int a, b;
  double mix;
};
inline Axis axis(double v, int size, int edge, int morph) {
  if (size == 1) return {0,0,0.};
  if (edge == 1) v -= std::floor(v);
  else if (edge == 2) v = std::abs(std::remainder(v, 2.));
  else v = std::clamp(v, 0., 1.);
  const double pos = v * (edge == 1 ? size : size-1);
  const int a = int(pos);
  const int b = a+1 == size ? (edge == 1 ? 0 : a) : a+1;
  return {a,b,morph == 1 ? std::round(pos-a) : pos-a};
}

inline void bankTests(Processor& p) {
  int tested = 0;
  for (auto key : {"factory:saw","factory:metal"}) {
    U1_REQUIRE(p.setBank(key) && p.currentBank() == key);
    const auto b = resolveBank(p.currentBank());
    U1_REQUIRE(b && b->id() == key);
    const bool single = std::string(key) == "factory:saw";
    U1_REQUIRE(b->nx() == (single ? 1 : 16) && b->ny() == (single ? 1 : 4));
    for (int edge = 0; edge < 3; ++edge) for (int mode = 0; mode < 3; ++mode)
      for (float x : {-.25f,0.f,.5f,1.f,1.25f}) {
        const auto m = ui::buildPrism(*b,x,1-x,edge,edge,mode,mode);
        const auto u = axis(x,b->nx(),edge,mode), v = axis(1-x,b->ny(),edge,mode);
        int dom = 0;
        for (int i = 0; i < 4; ++i) {
          const int cell = (i & 1 ? u.b : u.a) + b->nx() * (i & 2 ? v.b : v.a);
          const double weight = (i & 1 ? u.mix : 1-u.mix) * (i & 2 ? v.mix : 1-v.mix);
          U1_REQUIRE(m.waves[i] == cell && m.weights[i] == weight);
          if (weight > m.weights[dom]) dom = i;
        }
        const bool spectral = mode == 2 && m.weights[dom] < 1.;
        U1_REQUIRE(m.spectral == spectral);
        std::array<double,128> cycle{};
        for (int h = 1; h <= (spectral ? 1024 : 16); ++h) {
          std::complex<double> z{};
          double mag = 0;
          for (int i = 0; i < 4; ++i) {
            const double a = double(m.weights[i])*b->specMag(m.waves[i])[h-1];
            z += std::polar(a,double(b->specPhase(m.waves[i])[h-1]));
            mag += a;
          }
          if (spectral) z = std::polar(mag, std::abs(z) > 1e-9*mag ? std::arg(z)
                                                                   : double(b->specPhase(m.waves[dom])[h-1]));
          if (h <= 16) {
            const auto j = size_t(h-1);
            U1_REQUIRE(std::abs(z-std::polar(double(m.mag[j]),double(m.phase[j]))) < 1e-6);
            U1_REQUIRE(std::abs(m.harmonic(h,0)-z.real()) < 1e-6);
          }
          if (spectral) for (int q = 0; q < 128; ++q)
            cycle[size_t(q)] += (z*std::polar(1.,juce::MathConstants<double>::twoPi*((q*h)%128)/128.)).real();
        }
        for (int q = 0; q < 193; ++q) {
          double y = cycle[size_t(q%128)];
          if (!spectral) for (int i = 0; i < 4; ++i)
            y += double(m.weights[i])*b->sample(m.waves[i],0,(q%128)*16);
          U1_REQUIRE(std::abs(y-m.front[size_t(q)]) < 1e-6);
        }
        U1_REQUIRE(p.currentBank() == key);
        ++tested;
      }
  }
  U1_REQUIRE(tested == 90 && !resolveBank("user:0000000000000000"));
}

inline void scalarTests() {
  auto p = std::make_unique<Processor>();
  auto s = defaultState();
  s.params[Id::Macro1] = 1.f;
  s.params[Id::Macro2] = .5f;
  s.params[Id::WtX] = .75f;
  s.params[Id::WtY] = .25f;
  s.params[Id::WtZ] = .5f;
  ModRoute r;
  r.rate = ModRate::Audio;
  r.dest = Id::WtX;
  r.depth = .5f;
  r.source = ModSource::Macro1;
  r.via = ModSource::Macro2;
  const auto selected = modAdd(s.mod, r);
  r.via = ModSource::None;
  r.source = ModSource::Macro2;
  const auto second = modAdd(s.mod, r);
  U1_REQUIRE(selected.ok && second.ok);
  for (int k = 0; k < 4; ++k)
    s.params.v[size_t(idx(Id::Lfo1Rate)+6*k)] = float(k+1);
  U1_REQUIRE(p->applyState(s));
  p->prepareToPlay(48000, 1600);
  TestHost host;
  Editor editor;
  auto& m = editor.open(*p);
  host.addAndMakeVisible(m);
  U1_REQUIRE(m.isShowing());
  const auto& t = p->telemetry();
  Audio audio;
  const auto d = size_t(idx(Id::WtX));
  const auto base = [&] { return p->parameters().base(int(d)); };
  const auto current = [&] { return t.modulated[d].load() ? t.effective[d].load() : base(); };
  for (int tab : {0,4,5}) {
    visit(m, tab, 0);
    const auto matrix = p->currentMod();
    U1_REQUIRE(matrix.routes.size() == 2 && matrix.routes[0].id == selected.id && matrix.routes[0].dest == Id::WtX);
    for (int i = 0; i < 120; ++i) {
      audio.play(*p);
      m.refreshNow();
      U1_REQUIRE(m.context().watch.live() && t.modulated[d].load());
      // Deux contributions de .25, sans écrêtage prématuré.
      U1_REQUIRE(base() == .75f && current() == 1.25f && t.wtX.load() == current());
      U1_REQUIRE(t.wtY.load() == .25f && t.wtZ.load() == .5f);
      if (tab == 4) for (int k = 0; k < 4; ++k) {
        const auto phase = t.lfoPhase[size_t(k)].load();
        const auto y = t.sources[size_t(int(ModSource::Lfo1)+k)].load();
        U1_REQUIRE(phase >= 0. && phase < 1.);
        U1_REQUIRE(std::abs(std::sin(juce::MathConstants<double>::twoPi*phase)-y) < 1e-6);
        {
          const double expected = (double(i+1)*1600.-1.)*(k+1)/48000.;
          U1_REQUIRE(std::abs(std::remainder(phase-expected,1.)) < 1e-8);
        }
      }
    }
    U1_REQUIRE(m.context().mod == matrix);
  }
  // Nouvelle cible et retrait de la dernière liaison. Ne jamais réutiliser EFF.
  const auto serial = t.modSerial.load();
  auto moved = p->currentMod().routes.front();
  moved.dest = Id::WtY;
  U1_REQUIRE(p->modUpdate(moved).ok && p->modRemove(second.id).ok);
  for (int i = 0; i < 4; ++i) { audio.play(*p); m.refreshNow(); }
  const auto matrix = p->currentMod();
  U1_REQUIRE(matrix.routes.size() == 1 && matrix.routes.front().id == selected.id);
  U1_REQUIRE(matrix.routes.front().dest == Id::WtY && m.context().mod == matrix);
  U1_REQUIRE(t.modSerial.load() != serial && !t.modulated[d].load() && current() == base());
  U1_REQUIRE(t.modulated[idx(Id::WtY)].load() && t.wtY.load() == .5f);
  visit(m,0,0);
  bankTests(*p);
}

// Changer de profil seulement à la navigation. Les deux autres scénarios
// n'envoient aucune commande, même à l'ouverture.
struct Tour {
  bool moving;
  Editor editor;
  MainEditor* m = nullptr;
  uint64_t date = 0, token = 0;
  unsigned seen = 0;
  int profile = 0;
  bool first = false;
  explicit Tour(bool alternate) : moving(alternate) {}

  void before(Processor& p, int step, int count) {
    auto& q = p.telemetry().observation;
    if (!step) {
      token = q.command();
      m = &editor.open(p);
      U1_REQUIRE(q.command() == token);
    }
    const int section = 15*step/count;
    const int next = moving && section < 14 ? section+1 : 0;
    first = next != profile;
    if (first) {
      constexpr int page[] = {5,3,3,3,2,4,0,0,4,4,4,4,4,4,4};
      visit(*m, page[next], next == 9 ? 1 : 0);
      U1_REQUIRE(q.command() == token && q.request(next));
      token = q.command();
      profile = next;
    }
    if (first || (step*30/count != (step-1)*30/count)) m->refreshNow();
    U1_REQUIRE(q.command() == token);
  }

  void after(Processor& p, int n) {
    auto& t = p.telemetry();
    auto& q = t.observation;
    const bool snap = profile == 6 || profile == 7;
    const int samples = n*t.oversampling.load();
    int read = 0, initial = 0;
    while (const auto* packet = q.front()) {
      const auto& h = packet->header;
      U1_REQUIRE(profile && h.profile == profile && h.command == token && h.rate == t.engineRate.load());
      U1_REQUIRE(h.count && h.count <= 64 && h.factor == t.oversampling.load() && !h.lost);
      U1_REQUIRE(h.date == date + uint64_t(snap ? samples-1 : read));
      if (snap) {
        ObservationSnapshot point{};
        if (profile == 7) point.z = ZPoint{};
        std::memcpy(&point, packet->data.data(), sizeof point);
        U1_REQUIRE(h.count == 1 && read == 0);
        if (profile == 6) {
          U1_REQUIRE(point.bank.known && point.bank.nx > 0 && point.bank.ny > 0);
          U1_REQUIRE(std::isfinite(point.wt.sample) && point.wt.a.known);
          U1_REQUIRE(float(point.wt.x) == t.wtX.load() && float(point.wt.y) == t.wtY.load());
          if (!point.fade) U1_REQUIRE(p.currentBank() == point.bank.id.data());
        } else {
          U1_REQUIRE(float(point.z.value) == t.wtZ.load());
          U1_REQUIRE(point.z.type[0] == int(p.parameters().base(idx(Id::WtZAType))));
          U1_REQUIRE(point.z.dose[0] == point.z.value && point.z.dose[1] == point.z.value && !point.z.active[1]);
        }
      } else {
        for (int j = 0; j < h.count; ++j) {
          const auto& x = packet->data[size_t(j)];
          for (double v : x) U1_REQUIRE(std::isfinite(v));
          if (profile <= 3) {
            U1_REQUIRE(std::is_sorted(h.layout.delay.begin(),h.layout.delay.end()));
            if (!h.layout.type[0] && !h.layout.type[1] && !h.layout.type[2])
              for (size_t c = 2; c < 8; ++c) U1_REQUIRE(x[c] == x[c%2]);
          } else if (profile == 4) {
            U1_REQUIRE((h.flags & 3) == int(p.parameters().base(idx(Id::CrossAudioMode))));
            if (!(h.flags & 3)) U1_REQUIRE(x[5] == x[0]+x[2] && x[6] == x[1]+x[3]);
          } else if (profile == 5 || profile == 14) {
            for (int i : {1,3,5}) U1_REQUIRE(x[size_t(i)] >= 0.);
          } else if (profile <= 11) {
            U1_REQUIRE(x[1] == 1.);
            if (read+j+1 == samples)
              U1_REQUIRE(float(x[0]) == t.sources[size_t(int(ModSource::Lfo1)+profile-8)].load());
          } else if (profile == 12 && read+j+1 == samples) {
            U1_REQUIRE(float(x[0]) == t.sources[int(ModSource::RandomHold)].load());
            U1_REQUIRE(float(x[1]) == t.sources[int(ModSource::RandomSmooth)].load());
          }
          if ((profile == 13 || profile == 14) && read+j+1 == samples) {
            const size_t col = profile == 13 ? 0 : 6;
            U1_REQUIRE(float(std::clamp(x[col]/20.,-1.,1.)) == t.sources[int(ModSource::Chaos)].load());
            U1_REQUIRE(x[col+1] != 0.);
          }
        }
        if (profile == 12 || profile == 14) {
          U1_REQUIRE(h.flags <= 4);
          for (int j = 0; j < h.flags; ++j) {
            const auto& e = packet->events[size_t(j)];
            U1_REQUIRE(e.date >= h.date && e.date < h.date+h.count && e.source < 2);
            U1_REQUIRE(std::abs(e.pair[0]) <= 1. && std::abs(e.pair[1]) <= 1.);
            if (e.initial) {
              U1_REQUIRE(e.date == date && e.source == initial);
              ++initial;
            }
          }
        }
      }
      seen |= 1u << profile;
      read += h.count;
      q.pop();
    }
    U1_REQUIRE(initial == (first && (profile == 12 || profile == 14) ? 2 : 0));
    U1_REQUIRE(!q.losses() && read == (snap ? 1 : profile ? samples : 0));
    date += uint64_t(samples);
  }

  void close(Processor& p) {
    editor.root.reset();
    U1_REQUIRE(!profile && seen == (moving ? 0x7ffeu : 0u));
    U1_REQUIRE(p.telemetry().observation.command() == token && !p.telemetry().netScopeWanted.load());
  }
};

// U1 A1. Empreintes ordonnées des couples clé/nom calculées depuis 537aa8b4
// avec les seules substitutions décidées, y compris les témoins inchangés AMP.
inline void parameterNames() {
  auto p = std::make_unique<Processor>();
  U1_REQUIRE(kNumParams == 782 && kNumSoundParams == 735 && p->getParameters().size() == kNumParams);
  std::string params, sources;
  const char* keys[]{"env.wt", "env.fm", "env.aux1", "env.aux2"};
  std::array<int, 4> counts{};
  for (int i = 0; i < kNumParams; ++i) {
    const auto& spec = paramSpec(i);
    const auto* param = p->parameters().param(i);
    U1_REQUIRE(param && param == p->getParameters()[i] && param->getParameterIndex() == i);
    U1_REQUIRE(param->getParameterID() == spec.stableId && param->getName(256) == spec.name);
    const std::string key = spec.stableId, name = spec.name;
    params += key + "\t" + name + "\n";
    for (size_t j = 0; j < counts.size(); ++j) {
      if (key.rfind(std::string(keys[j]) + ".", 0) != 0) continue;
      const auto prefix = "ENV " + std::to_string(j + 1) + " ";
      U1_REQUIRE(name.rfind(prefix, 0) == 0 && ui::shortLabel(static_cast<Id>(i)) == name.substr(prefix.size()));
      for (int width : {4, 5, 6, 8, 12, 16, 24})
        U1_REQUIRE(param->getName(width).toStdString() == name.substr(0, size_t(width)));
      ++counts[j];
    }
  }
  for (int count : counts) U1_REQUIRE(count == 13);
  U1_REQUIRE(digest(params) == "0d171a6c000ea2a7fbf76d8c836521161d9b14050f5ceec07136591611950c79");
  for (int i = 0; i < kNumModSources; ++i) {
    const auto s = static_cast<ModSource>(i);
    const std::string key = modSourceName(s), label = modSourceLabel(s);
    ModSource restored{};
    U1_REQUIRE(modSourceFromName(key, restored) && restored == s);
    sources += key + "\t" + label + "\n";
    if (s >= ModSource::EnvWt && s <= ModSource::EnvAux2) {
      const auto j = i - int(ModSource::EnvWt);
      U1_REQUIRE(key == keys[j] && label == "ENV " + std::to_string(j + 1));
      U1_REQUIRE(!modSourceBipolar(s) && modSourceAudioStage(s) == -1);
    }
  }
  U1_REQUIRE(digest(sources) == "f5f1d2f25fecdae39b03f157201e1cd4c4042280f7c94b49f3ef62396082a8d6");
}

inline void run() {
  const auto attempt = [](auto&& f, std::string& diagnostic) {
    try { f(); return true; }
    catch (const std::exception& e) { diagnostic = e.what(); return false; }
  };
  std::string nameError;
  const bool names = attempt(parameterNames, nameError);
  tk::result("U1-NOM-01", names, "%s", names ? "782 identifiants, 52 noms longs et courts, 4 sources, AMP intact" : nameError.c_str());
  std::string accessError, stateError, audioError;
  const bool access = attempt([] { visibility(); scalarTests(); }, accessError);
  const bool state = attempt(states, stateError);
  tk::result("U1-ETAT-01", state, "%s", state ? "23/23, v1-v10, 7 presets, 4 enveloppes, capture et OFF, 2 portees, 5 controles par etat" : stateError.c_str());
  int cases = 0, checks = 0, blocks = 0;
  long long calls = 0;
  bool quiet = true;
  std::string sum;
  const bool full = attempt([&] {
    for (int rate : {44100,48000,96000}) for (int block : {64,256}) for (int seq : {0,1}) {
      const auto s = seq ? song() : defaultState();
      Closed closed;
      const auto ref = render(s,rate,block,seq != 0,closed);
      sum += ref.samples;
      quiet &= ref.networkIdle;
      calls += ref.allocations;
      blocks += ref.blocks;
      for (bool moving : {false,true}) {
        Tour tour(moving);
        const auto other = render(s,rate,block,seq != 0,tour);
        quiet &= other.networkIdle;
        calls += other.allocations;
        blocks += other.blocks;
        U1_REQUIRE(other.blocks == ref.blocks);
        if (other.samples != ref.samples) {
          const auto diff = std::mismatch(ref.samples.begin(),ref.samples.end(),other.samples.begin(),other.samples.end());
          throw std::runtime_error(std::to_string(rate)+" Hz / "+std::to_string(block)+" scene "+std::to_string(seq)+
                                   " parcours "+std::to_string(moving)+" premier octet "+std::to_string(diff.first-ref.samples.begin()));
        }
        ++checks;
      }
      ++cases;
    }
    U1_REQUIRE(cases == 12 && checks == 24 && blocks == 22056);
  }, audioError);
  const auto hash = digest(sum);
  // Même environnement que les exports de référence. Sur les autres cibles,
  // conserver les 24 comparaisons entre instances du même exécutable.
  bool reference = full;
#if defined(__APPLE__) && defined(__aarch64__) && defined(NDEBUG)
  reference &= hash == "a2a0e6ea56c573e84b3d0b919bd8e4a1dda89d37f157b990f7e6b9773b1f3d5a";
#endif
  tk::result("U1-VIE-01", access && full && quiet,
             "acces=%d parcours=%d/12 reseau_inchange=%d W1 W4(90) F8(conditionnel) L3 M1 et 14 profils%s%s%s%s",
             int(access),cases,int(quiet),access ? "" : " ",accessError.c_str(),full ? "" : " ",audioError.c_str());
  tk::result("U1-VIE-02", reference && quiet && !calls, "%d/12 dont 6 ON-OFF-ON, vues fixes et alternees, reseau_inchange=%d, appels=%lld%s%s",
             cases,int(quiet),calls,full ? "" : " ",audioError.c_str());
  tk::result("U1-SON-01", reference, "%d/24 stereo et latence, empreinte %s%s%s", checks,hash.c_str(),
             full ? "" : " ",audioError.c_str());
  tk::result("U1-RT-01", full && quiet && !calls, "%d blocs, allocations et liberations=%lld, reseau_inchange=%d%s%s",
             blocks,calls,int(quiet),full ? "" : " ",audioError.c_str());
}
#undef U1_REQUIRE
}  // namespace u1a0
