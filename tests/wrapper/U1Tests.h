// U1 A0. Témoins du § 10. Tous les lecteurs s'exécutent entre les blocs.
// La partie commune peut aussi être compilée contre le moteur antérieur au § 13.
#pragma once
#include "TestKit.h"
#include "core/WtLibrary.h"
#include "support/HeadlessPeer.h"
#include "ui/FocusVisible.h"
#include "core/PresetOps.h"
#include "core/TensorComposition.h"
#include "core/WtAssets.h"
#include "ui/FmInteractionPanel.h"
#include "ui/MainEditor.h"
#include "ui/PerfScreens.h"
#include "ui/MatrixPage.h"
#include "ui/DesignTokens.h"
#include "ui/r2/R2Network.h"
#include <future>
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
    const auto before = restored;
    error.clear();
    U1_REQUIRE(!decodeState("SUBDESTRUCKT_STATE 11\n" + text, restored, error));
    U1_REQUIRE(error == "ligne inconnue : SUBDESTRUCKT_STATE");
    U1_REQUIRE(restored == before && restored.sourceVersion == before.sourceVersion);
    U1_REQUIRE(encodeState(restored, "U1", scope) == text);
    error.clear();
    const auto endHeader = text.find('\n');
    U1_REQUIRE(endHeader != std::string::npos);
    U1_REQUIRE(!decodeState("SUBDESTRUCKT_STATE 12" + text.substr(endHeader), restored, error));
    U1_REQUIRE(error == "etat ecrit par une version plus recente (format 12) : refuse, aucune lecture des formats futurs");
    U1_REQUIRE(restored == before && restored.sourceVersion == before.sourceVersion);
    U1_REQUIRE(encodeState(restored, "U1", scope) == text);
    // § 16 : seul le diagnostic historique est reconstitué dans la preuve (23 × 2).
    proof += text + "etat ecrit par une version plus recente (format 11) : refuse, aucune lecture des formats futurs\n";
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
    int selected = -1, fmPage = -1;
    bool options = false, regular = false, tile=false;
    const auto walk = [&](auto&& recurse, juce::Component& c) -> void {
      if (!c.isVisible()) return;
      if(c.getComponentID()=="u1.mod.tile."+juce::String(sub))tile=dynamic_cast<juce::Button&>(c).getToggleState();
      if (c.getComponentID()=="u1.fm.tabs") fmPage=dynamic_cast<ui::TabStrip&>(c).current();
      if (auto* panel = dynamic_cast<ui::FmInteractionPanel*>(&c)) selected = panel->selectedSlot();
      if (auto* control = dynamic_cast<ui::BoundControl*>(&c)) {
        options |= control->boundId() == Id::Lfo1Delay;
        regular |= control->boundId() == Id::Lfo1Rate;
      }
      for (auto* child : c.getChildren()) recurse(recurse, *child);
    };
    walk(walk, *view);
    if (tab == 1) {
      U1_REQUIRE(fmPage == (sub<16 ? 0 : sub-15));
      if (sub<16) U1_REQUIRE(selected == routeSlot(sub/4+1,sub%4+1));
      else U1_REQUIRE(selected == -1);
    }
    else U1_REQUIRE(tile && options == (sub == 5) && regular == (sub == 5));
  }
}

// Un sélecteur par page. Les effectifs ne sont pas dérivés de numSubContexts.
constexpr int pages[] = {3,18,37,10,15,2};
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
  U1_REQUIRE(total == 103);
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
  // F8 : deux détenteurs indépendants, PERFORMANCE et la page FM visible.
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
    for (int tab = 0; tab < 6; ++tab) for (int k = 0; k < pages[tab]; ++k) {
      const auto previous = t.observation.command();
      visit(m, tab, k);
      m.refreshNow();
      const auto token = t.observation.command();
      const unsigned expected = tab==0 && k<2 ? 6u+unsigned(k) : tab==2 && k==36 ? 4u : tab==3 && k<9 ? 1u+unsigned(k/3) :
        tab==4 && k>=5 ? (k<9?unsigned(k+3):k<11?12u:14u) : 0u;
      U1_REQUIRE((token & 255u) == expected);
      if ((previous & 255u)==expected) U1_REQUIRE(token==previous);
      const bool wanted = external || tab == 1; // hôte affiché et réactif pendant le parcours
      for (int tick = 0; tick < 3; ++tick) {
        audio.play(*p, wanted);
        m.refreshNow();
        U1_REQUIRE(t.observation.command() == token && t.netScopeWanted.load() == wanted);
      }
      const bool live = m.context().watch.live();
      U1_REQUIRE(live && t.engineRate.load() == 48000.);
      U1_REQUIRE(window.read(t, m, live, 512) == wanted);
      U1_REQUIRE(!window.read(t, m, live, 512));
      if (tab == 1 && (k == 0 || k >= 16)) {
        m.setVisible(false);
        audio.play(*p, external);
        m.setVisible(true);
        m.refreshNow();
        audio.play(*p, true);
        U1_REQUIRE(t.observation.command() == token);
      }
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
  U1_REQUIRE(kNumParams == 788 && kNumSoundParams == 735 && p->getParameters().size() == kNumParams);
  std::string params, sources;
  const char* keys[]{"env.wt", "env.fm", "env.aux1", "env.aux2"};
  std::array<int, 4> counts{};
  for (int i = 0; i < kNumParams; ++i) {
    const auto& spec = paramSpec(i);
    const auto* param = p->parameters().param(i);
    U1_REQUIRE(param && param == p->getParameters()[i] && param->getParameterIndex() == i);
    U1_REQUIRE(param->getParameterID() == spec.stableId && param->getName(256) == spec.name);
    const std::string key = spec.stableId, name = spec.name;
    if(i<782) params += key + "\t" + name + "\n";
    else {
      constexpr const char* extra[]{"flt.wt.vowel","flt.wt.shift","flt.fm.vowel","flt.fm.shift","flt.gl.vowel","flt.gl.shift"};
      constexpr const char* labels[]{"FLT WT Vowel","FLT WT Shift","FLT FM Vowel","FLT FM Shift","FLT GLOBAL Vowel","FLT GLOBAL Shift"};
      U1_REQUIRE(key==extra[i-782] && name==labels[i-782]);
    }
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

namespace wavetable {
inline void check(bool pass, const char* why) {
  ++tk::state().checks;
  if (!pass) throw std::runtime_error(why);
}
struct Fixture {
  Preference prefs;
  juce::Component host;
  std::unique_ptr<Processor> p = std::make_unique<Processor>();
  Editor editor;
  MainEditor& m;
  MainEditor& open() {
    ui::DisplayPrefs::setReactive(false);
    host.setBounds(-4000,-4000,1440,900);
    host.setAlpha(0.f);
    host.setVisible(true);
    host.addToDesktop(0);
    auto state=song();
    state.params[Id::WtZAType]=4;
    state.params[Id::WtZBType]=1;
    state.params[Id::WtZADepth]=state.params[Id::WtZBDepth]=.6f;
    state.params[Id::WtPhaseMode]=2;
    state.params[Id::WtCharMode]=1;
    state.params[Id::WtChar]=.3f;
    state.params[Id::WtCoarse]=7.f;
    state.params[Id::WtZ]=.55f;
    U1_REQUIRE(p->applyState(state));
    p->prepareToPlay(48000,256);
    return editor.open(*p);
  }
  Fixture() : m(open()) {
    host.addAndMakeVisible(m);
    m.setInspectorOpen(false);
    m.setZoomPercent(100);
    visit(m,0,0);
    m.refreshNow();
  }
};
inline juce::Component& surface(MainEditor& m) {
  for (auto* q : m.visibleControls()) {
    auto* a=q->asComponent().getParentComponent();
    if (a && a->getComponentID()=="u1.wavetable") return *a;
  }
  throw std::runtime_error("page WAVETABLE absente");
}
inline void bounds() {
  Fixture f;
  auto& m=f.m;
  int boundsCases=0;
  check(m.getWidth()==1440 && m.getHeight()==900, "opening");
  auto* limit=m.getConstrainer();
  check(limit && limit->getMinimumWidth()==1440 && limit->getMinimumHeight()==900 &&
        limit->getMaximumWidth()==2560 && limit->getMaximumHeight()==1600,"limits");
  for(int space=0;space<4;++space) for(bool inspector:{false,true}) for(int zoom:{75,100,125,150}) {
    m.showSubContext(space,0,0);
    m.setInspectorOpen(inspector);
    m.setZoomPercent(zoom);
    for(auto size:{std::pair{960,640}, {1180,760},{1439,1000},{1600,899},{1440,900},{1441,901},
                   {1920,1200},{2560,1600},{2561,1200},{1920,1601},{3000,2000}}) {
      auto [w,h]=size;
      m.setBoundsConstrained({0,0,w,h});
      check(m.getWidth()==std::clamp(w,1440,2560)&&m.getHeight()==std::clamp(h,900,1600),"constrained");
      ++boundsCases;
    }
  }
  check(boundsCases==352,"count");

}
inline juce::Component& fmSurface(MainEditor&);
inline juce::Component& crossSurface(MainEditor& m) {
  for(auto* q:m.visibleControls()) {
    auto* a=q->asComponent().getParentComponent();
    if(a && a->getComponentID()=="u1.cross") return *a;
  }
  throw std::runtime_error("CROSS absent");
}
inline void navigation(bool fm=false,bool cross=false) {
  Fixture f;
  auto& m=f.m;
  auto& p=f.p;
 History history{*p};
 int rows=0,clicks=0,helps=0,focus=0;
 for(int zoom:{100,75,125,150})for(bool inspector:{false,true}){
  m.setInspectorOpen(inspector);m.setZoomPercent(zoom);
  for(int page=-1;page<3;++page){
   const bool modes=page>=0;
   visit(m,cross?2:fm?1:0,cross?(page==2?36:std::max(0,page)):page>0?(fm?15+page:page):0);m.refreshNow();
   auto* area=cross?&crossSurface(m):fm?&fmSurface(m):&surface(m);
   auto* bar=dynamic_cast<ui::TabStrip*>(area->findChildWithID(cross?(modes?"u1.cross.views":"u1.cross.tabs"):fm?(modes?"u1.fm.views":"u1.fm.tabs"):(modes?"u1.wt.views":"u1.wt.tabs")));
   const int parts=fm && modes ? 2 : 3;
   check(bar&&bar->isShowing()&&bar->count()==parts,"tabs");
   if(fm || cross) {
     auto* vp=bar->findParentComponentOfClass<juce::Viewport>();
     check(vp && vp->getViewedComponent(),"viewport");
     const auto row=vp->getViewedComponent()->getLocalArea(bar,bar->getLocalBounds());
     if(!vp->getViewArea().contains(row))
       vp->setViewPosition(vp->getViewPositionX(),std::max(0,row.getCentreY()-vp->getMaximumVisibleHeight()/2));
   }
   const int w=bar->getWidth(), h=bar->getHeight();
   ++rows;
   using Pt=juce::Point<float>;
   auto click=[&](Pt from){
     auto now=juce::Time::getCurrentTime();
     auto e=juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),from,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,bar,bar,now,from,now,1,false);
     bar->mouseDown(e);bar->mouseUp(e);m.refreshNow();
   };
   for(int i=0;i<parts;++i) {
     auto r=bar->tabBox(i);
     check(std::abs(r.getX()-w*i/float(parts))<.001f&&std::abs(r.getWidth()-w/float(parts))<.001f&&r.getHeight()==h,"equal width");
     for(Pt from:{Pt(w*(i+.5f)/parts,h*.5f),Pt(w*i/float(parts),0.f),Pt(w*(i+1)/float(parts)-.1f,h-.1f)}) {
       click(bar->tabBox((i+1)%parts).getCentre());
       check(bar->current()==(i+1)%parts,"start");
       if(from.y==h*.5f)check(m.getComponentAt(m.getLocalPoint(bar,from).roundToInt())==bar,"center hit");
       click(from);++clicks;
       check(bar->current()==i,"click");
     }
     for(int x:{(w*i+parts-1)/parts,int(w*(i+.5f)/parts),(w*(i+1)+parts-1)/parts-1})for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}){
        ui::help::Spot spot;
        check(bar->helpAt({x,h/2},lang,spot)&&spot.ref==(fm && modes ? juce::String(i?"ui.u1.fm.harmonics":"ui.u1.fm.wave") : cross && !modes?"ui.u1.cross.tab"+juce::String(i+1):juce::String("ui.u1.wt.views")),"help");
        check(spot.gest==(modes?ui::help::Gest::WaveView:ui::help::Gest::Tabs) && (modes||spot.caption==bar->name(i)),"caption");
        check(ui::help::compose(spot,lang).isNotEmpty(),"text");++helps;
     }
     for(int dir:{1,-1}) {
        check(bar->keyPressed(juce::KeyPress(dir==1?juce::KeyPress::rightKey:juce::KeyPress::leftKey)),"key");
        check(bar->current()==(dir==1?(i+1)%parts:i),"arrow");
     }
     juce::Component::unfocusAllComponents();ui::focusNoteMouse();
     auto a=bar->createComponentSnapshot(bar->getLocalBounds());
     ui::focusNoteKeyboard();bar->grabKeyboardFocus();
     check(bar->hasKeyboardFocus(false),"keyboard focus");
     auto b=bar->createComponentSnapshot(bar->getLocalBounds());
     int pixels=0;
     for(int x=0;x<w;++x)for(int y=0;y<h;++y)if(a.getPixelAt(x,y)!=b.getPixelAt(x,y)){
        check(r.toNearestInt().contains(x,y),"focus outside");++pixels;
     }
     check(pixels>0,"focus invisible");++focus;
     juce::Component::unfocusAllComponents();ui::focusNoteMouse();
   }
   for(auto at:{juce::Point<int>{-1,h/2},{w,h/2},{w/2,-1},{w/2,h}}){
     ui::help::Spot spot;check(!bar->helpAt(at,ui::help::Lang::En,spot),"outside help");
     click(at.toFloat());check(bar->current()==parts-1,"outside click");
   }
   click(bar->tabBox(0).getCentre());
   history.check();
  }
 }
 const int positions=fm?72:96;
 check(rows==32&&clicks==3*positions&&helps==6*positions&&focus==positions,"totals");

}

inline void wtNavigation(){ navigation(); }
inline void fmNavigation(){ navigation(true); }
inline void layout() {
  struct Entry { const char *id, *name, *options; };
  static constexpr Entry expected[] = {
    {"wt.x", "X", ""},
    {"wt.y", "Y", ""},
    {"wt.x_bound", "BOUND", "CLAMP|WRAP|MIRROR"},
    {"wt.x_morph", "MORPH", "LINEAR|STEPPED|SPECTRAL"},
    {"wt.y_bound", "BOUND", "CLAMP|WRAP|MIRROR"},
    {"wt.y_morph", "MORPH", "LINEAR|STEPPED|SPECTRAL"},
    {"wt.interp", "INTERP", "LINEAR|CUBIC"},
    {"wt.render", "RENDER", "CLEAN|RAW"},
    {"wt.za.type", "A", "Off|Harmonic Fold|Phase Warp|Spectral Mutation|Harmonic Tilt|Harmonic Mask|Harmonic Focus|Harmonic Shift|Phase Scatter"},
    {"wt.zb.type", "B", "Off|Harmonic Fold|Phase Warp|Spectral Mutation|Harmonic Tilt|Harmonic Mask|Harmonic Focus|Harmonic Shift|Phase Scatter"},
    {"wt.z", "Z", ""},
    {"wt.za.depth", "DEPTH", ""},
    {"wt.za.curve", "CURVE", "LINEAR|EXPONENTIAL|LOGARITHMIC|S-CURVE"},
    {"wt.za.shape", "SHAPE", ""},
    {"wt.zb.depth", "DEPTH", ""},
    {"wt.zb.curve", "CURVE", "LINEAR|EXPONENTIAL|LOGARITHMIC|S-CURVE"},
    {"wt.zb.shape", "SHAPE", ""},
    {"wt.z_order", "ORDER", "A>B|B>A"},
    {"wt.z_fund", "KEEP F0", "OFF|ON"},
    {"wt.z_gain", "GAIN CMP", "OFF|ON"},
    {"wt.coarse", "COARSE", ""},
    {"wt.fine", "FINE", ""},
    {"wt.phase_mode", "PH MODE", "FREE|RETRIGGER|FIXED|RANDOM"},
    {"wt.phase", "PHASE", ""},
    {"wt.sync", "SYNC", "OFF|HARD|SOFT"},
    {"wt.sync_src", "SRC", "INTERNAL|OP1|OP2|OP3|OP4"},
    {"wt.char", "CHAR", ""},
    {"wt.char_mode", "PROFILE", "PHASE QUANTIZE|BIT REDUCE|SAMPLE HOLD"},
    {"wt.level", "LVL", ""}
  };
  Fixture f;
  auto& m=f.m;
  History history{*f.p};
  int cases=0, items=0, choices=0;
  for(auto size:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for(bool inspector:{false,true}) for(int zoom:{100,150,75,125}) for(int page=0;page<3;++page) {
      m.setSize(size.first,size.second);
      m.setInspectorOpen(inspector);
      m.setZoomPercent(zoom);
      visit(m,0,page);
      m.refreshNow();
      auto& a=surface(m);
      auto* tabs=dynamic_cast<ui::TabStrip*>(a.findChildWithID("u1.wt.tabs"));
      auto* views=dynamic_cast<ui::TabStrip*>(a.findChildWithID("u1.wt.views"));
      auto* bank=a.findChildWithID("ui.sd.bank");
      U1_REQUIRE(tabs && views && bank && bank->isShowing()==(page==0));
      U1_REQUIRE(tabs->current()==page && tabs->count()==3 && views->count()==3);
      U1_REQUIRE(tabs->name(0)=="TABLE & POSITION" && tabs->name(1)=="TRANSFORM" && tabs->name(2)=="TUNE & LEVEL");
      U1_REQUIRE(views->name(0)=="WAVE" && views->name(1)=="HARMONICS" && views->name(2)=="3D");
      if(size.first==1440 && zoom==100 && !inspector) {
        const auto bar=m.getLocalArea(tabs,tabs->getLocalBounds());
        tk::info("W%d : barre %s",page+1,bar.toString().toRawUTF8());
        U1_REQUIRE(bar==juce::Rectangle<int>(10,121,1420,30));
        U1_REQUIRE(!m.viewport().getVerticalScrollBar().isVisible() && !m.viewport().getHorizontalScrollBar().isVisible());
        U1_REQUIRE(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally());
        const auto img=m.createComponentSnapshot(m.getLocalBounds());
        U1_REQUIRE(img.isValid() && img.getWidth()==1440 && img.getHeight()==900);
      }
      if(page>0) {
        // Relever les deux traits AVANT / APRÈS sur l’image finale avec enfants.
        const int right=a.getWidth()-74;
        const int y=views->getY()+12;
        auto img=a.createComponentSnapshot({0,y-10,a.getWidth(),48},true);
        bool paired=false;
        for(int row:{10,34}) for(int step:{57,76,86}) {
          const int end=right-(page==2 && step==57?122:0);
          const int start=end-2*step;
          if(views->getBounds().intersects(juce::Rectangle<int>{start,y+row-19,2*step,18})) continue;
          paired |= img.getPixelAt(start+6,row)==juce::Colour(0xffb6c1ca) &&
                    img.getPixelAt(start+step+6,row)==day::cyan;
        }
        U1_REQUIRE(paired);
      }
      std::vector<juce::Rectangle<int>> boxes;
      std::set<int> ids;
      for(auto* c:a.getChildren()) if(c->isVisible()) {
        const auto r=c->getBounds();
        U1_REQUIRE(!r.isEmpty() && a.getLocalBounds().contains(r));
        for(auto other:boxes) U1_REQUIRE(!other.intersects(r));
        boxes.push_back(r);
        auto* b=dynamic_cast<ui::BoundControl*>(c);
        if(!b) continue;
        const auto id=b->boundId();
        U1_REQUIRE(ids.insert(idx(id)).second && b->textFits());
        U1_REQUIRE(c->getComponentID()==paramSpec(id).stableId);
        const int lo=page==0?0:page==1?8:20, hi=page==0?8:page==1?20:29;
        const auto* entry=std::find_if(expected+lo,expected+hi,[&](auto& e){return c->getComponentID()==e.id;});
        U1_REQUIRE(entry!=expected+hi && b->labelShown()==entry->name);
        const auto opts=b->optionsShown();
        U1_REQUIRE(opts.joinIntoString("|")==entry->options);
        U1_REQUIRE(c->getTitle()==paramSpec(id).name && c->getWantsKeyboardFocus());
        U1_REQUIRE(a.getComponentAt(r.getCentre())==c);
        for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
          ui::help::Spot spot;
          U1_REQUIRE(ui::help::spotFor(m.context(),*c,c->getLocalBounds().getCentre(),lang,spot));
          U1_REQUIRE(spot.ref==entry->id && ui::help::compose(spot,lang).isNotEmpty());
        }
        ++items;
        choices+=opts.size();
      }
      U1_REQUIRE(int(ids.size())==(page==0?8:page==1?12:9));
      ++cases;
    }
  U1_REQUIRE(cases==72 && items==24*29 && choices==24*63);
  history.check();
}

inline void gestures() {
 Fixture f;
 auto& m=f.m;
 auto& p=f.p;
 const auto initialState=p->snapshotState();
 struct Trace final : juce::AudioProcessorListener {
  std::vector<int> starts,ends,changes;
  void audioProcessorParameterChanged(juce::AudioProcessor*, int i, float) override {changes.push_back(i);}
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails&) override {}
  void audioProcessorParameterChangeGestureBegin(juce::AudioProcessor*,int i) override {starts.push_back(i);}
  void audioProcessorParameterChangeGestureEnd(juce::AudioProcessor*,int i) override {ends.push_back(i);}
  void reset(){starts.clear();ends.clear();changes.clear();}
 } trace;
 struct Guard {
   Processor& p; Trace& t;
   Guard(Processor& x,Trace& y):p(x),t(y){p.addListener(&t);}
   ~Guard(){p.removeListener(&t);}
 } guard{*p,trace};
 auto refresh=[&]{m.refreshLayout();for(int k=0;k<3;++k)m.refreshNow();};
 int values=0, knobs=0;
 for(int page=0;page<3;++page){
   visit(m,0,page);refresh();
   int tracks=0;
   for(auto* q:m.visibleControls()) if(auto* t=dynamic_cast<ui::SynapticTrack*>(&q->asComponent())){
     const auto id=t->boundId();
     ++tracks;
     const int n=paramSpec(id).type==ParamType::Bool?2:choiceCount(id);
     check(t->count()==n && n>=2,"count");
     check(t->isDetent()==(id!=Id::WtZAType && id!=Id::WtZBType),"kind");
     for(int k=0;k<n;++k){
       int initial=k?k-1:1;
       t->userSet(float(initial));refresh();
       auto prior=p->snapshotState(); check(prior.params[id]==initial,"start");
       trace.reset();
       check(t->keyPressed(juce::KeyPress(k?juce::KeyPress::rightKey:juce::KeyPress::leftKey)),"key");
       refresh();
       auto after=p->snapshotState();
       auto expect=prior;expect.params[id]=float(k);U1_REQUIRE(after==expect && !paramModulatable(id));
       check(trace.starts==std::vector<int>{int(idx(id))} && trace.ends==trace.starts && trace.changes==trace.starts,"host");
       check(after.params[id]==k && t->shownBase()==k && p->parameters().base(idx(id))==k,"value");
       check(p->undo(),"undo"); refresh();check(p->snapshotState()==prior && t->shownBase()==initial,"restore");
       check(p->redo(),"redo"); refresh();check(p->snapshotState()==after && t->shownBase()==k,"redo state");
       check(p->undo(),"undo final");refresh();
       ++values;
     }
   }
   // L'essai précédent a pu couper les branches de Z.
   U1_REQUIRE(p->applyState(initialState));refresh();
   for(auto* q:m.visibleControls()) if(auto* k=dynamic_cast<ui::ContinuousControl*>(&q->asComponent())) {
     if(k->getParentComponent()!=&surface(m)) continue;
     const auto id=k->boundId();
     auto before=p->snapshotState();
     trace.reset();
     U1_REQUIRE(k->keyPressed(juce::KeyPress(before.params[id]==paramSpec(id).minValue ? juce::KeyPress::endKey : juce::KeyPress::homeKey)));
     refresh();
     auto after=p->snapshotState();
     U1_REQUIRE(trace.starts==std::vector<int>{int(idx(id))} && trace.ends==trace.starts && trace.changes==trace.starts);
     U1_REQUIRE(after.params[id]!=before.params[id] && after.params[id]==k->shownBase());
     U1_REQUIRE(p->undo() && p->snapshotState()==before);
     U1_REQUIRE(p->redo() && p->snapshotState()==after);
     U1_REQUIRE(p->undo()); refresh();
     ++knobs;
   }
   check(tracks==(page==0?6:page==1?7:4),"tracks");
 }
 m.setSize(1440,900);m.setZoomPercent(100);m.setInspectorOpen(false);
 visit(m,0,0);
 auto base=song();base.params[Id::WtXBound]=0;base.params[Id::WtYBound]=0;
 base.params[Id::WtX]=.2f;base.params[Id::WtY]=.4f;
 check(p->applyState(base),"setup");refresh();
 auto* area=&surface(m);
 using Pt=juce::Point<float>;
 auto mouse=[&](Pt at,Pt from,bool drag){
  auto now=juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),at,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,area,area,now,from,now,1,drag);
 };
 U1_REQUIRE(values==63 && knobs==12);
 for(int mode=0;mode<4;++mode){
   if(mode==3){check(p->applyState(base),"reset");refresh();}
   if(mode==2){check(p->setBank("factory:basic"),"bank");refresh();}
   auto prior=p->snapshotState();trace.reset();
   auto pt=[&](float x,float y){return area->getLocalPoint(m.currentView(),Pt(72.f+614*x,220.f+494*y));};
   auto from=mode==0?pt(10.5f/16.f,2.5f/4.f):pt(3.5f/16.f,1.7f/4.f);
   auto to=mode==0?from:pt(12.5f/16.f,3.5f/4.f);
   check(area->getComponentAt(from.roundToInt())==area,"hit");
   area->mouseDown(mouse(from,from,false));
   check(p->snapshotState()==prior && trace.starts.empty(),"wait click");
   if(mode)area->mouseDrag(mouse(to,from,true));
   if(mode==3) visit(m,0,1); else area->mouseUp(mouse(to,from,mode!=0));
   refresh();
   auto after=p->snapshotState();
   std::vector<int> ids{int(idx(Id::WtX))};if(mode!=2)ids.push_back(int(idx(Id::WtY)));
   check(trace.starts==ids && trace.changes==ids,"map write"); std::reverse(ids.begin(),ids.end());
   check(trace.ends==ids,"map end");
   if(mode!=2)check(std::abs(after.params[Id::WtX]-(mode?.8f:10.f/15))<1e-5 && std::abs(after.params[Id::WtY]-(mode?1.f:2.f/3))<1e-5,"map position");
   else check(after.params[Id::WtY]==prior.params[Id::WtY],"locked Y");
   check(p->undo(),"map undo");refresh();check(p->snapshotState()==prior,"map undo value");
   check(p->redo(),"map redo");refresh();check(p->snapshotState()==after,"map redo value");
   check(p->undo(),"map undo again");refresh();
 }

}

inline void dotted() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  for (int n : {0,1,2,0}) {
    auto state=song();
    state.bank=n?"factory:metal":"factory:saw";
    auto& v=state.params;
    v[Id::WtXMorph]=n?2:0;
    v[Id::WtYMorph]=0;
    v[Id::WtZAType]=n?4:0;
    v[Id::WtZBType]=n?5:0;
    v[Id::WtZADepth]=v[Id::WtZBDepth]=1;
    v[Id::WtPhaseMode]=n?2:0;
    v[Id::WtSync]=n?1:0;
    v[Id::WtSyncSrc]=1;
    v[Id::Op1Enable]=0;
    v[Id::WtChar]=v[Id::WtZ]=n==1?.5f:0;
    if(n==2) for(auto id:{Id::WtChar,Id::WtZ}) {
      ModRoute route;
      route.source=ModSource::Macro1;
      route.dest=id;
      route.depth=.5f;
      U1_REQUIRE(modAdd(state.mod,route).ok);
    }
    U1_REQUIRE(p.applyState(state));
    History stable{p};
    const auto marked=[&](Id id,bool want) {
      auto* c=surface(m).findChildWithID(paramSpec(id).stableId);
      check(c && c->isShowing() && bool(c->getProperties()["u1Dotted"])==want,paramSpec(id).stableId);
      if(id==Id::WtX || id==Id::WtY)
        U1_REQUIRE(dynamic_cast<ui::ContinuousControl&>(*c).isValueEditable()!=want);
    };
    for(int page : {0,1,2,1,0}) {
      visit(m,0,page);
      for(int i=0;i<4;++i)m.refreshNow();
      if(page==0) {
        marked(Id::WtX,!n);marked(Id::WtY,!n);marked(Id::WtInterp,n);
      } else if(page==1) {
        for(auto id:{Id::WtZADepth,Id::WtZBDepth,Id::WtZAShape,Id::WtZBShape,Id::WtZACurve,Id::WtZBCurve,
                     Id::WtZOrder,Id::WtZFund,Id::WtZGain}) marked(id,!n);
        U1_REQUIRE(surface(m).getDescription().contains("Spectral:")==bool(n));
      } else {
        marked(Id::WtPhase,!n);marked(Id::WtSyncSrc,!n);marked(Id::WtCharMode,!n);
        U1_REQUIRE(surface(m).getDescription().contains("NO SOURCE")==bool(n));
      }
      stable.check();
    }
  }
}

inline void bubbles() {
  Fixture f;
  auto& m=f.m;
  using namespace ui::help;
  std::set<std::string> seen;
  for(int variant=0;variant<2;++variant) {
    auto state=song();
    auto& v=state.params;
    v[Id::WtX]=.5f; v[Id::WtY]=.5f;
    v[Id::WtXMorph]=0; v[Id::WtYMorph]=0;
    v[Id::WtZAType]=variant?4:0;v[Id::WtZBType]=0;
    v[Id::WtSync]=variant;v[Id::WtSyncSrc]=1;v[Id::Op1Enable]=0;
    U1_REQUIRE(f.p->applyState(state));
    for(int page=0;page<3;++page) {
      visit(m,0,page);
      m.refreshNow();
      auto& a=surface(m);
      auto& reader=dynamic_cast<Provider&>(a);
      auto& bar=dynamic_cast<ui::TabStrip&>(*a.findChildWithID("u1.wt.views"));
      for(int mode=0;mode<(page?1:3);++mode) {
        if(mode) U1_REQUIRE(bar.keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));
        for(int y=2;y<a.getHeight();y+=7)for(int x=2;x<a.getWidth();x+=7) {
          if(a.getComponentAt(x,y)!=&a) continue;
          Spot en,fr;
          if(!reader.helpAt({x,y},Lang::En,en) || !seen.insert(en.ref.toStdString()).second) continue;
          U1_REQUIRE(reader.helpAt({x,y},Lang::Fr,fr) && en.ref==fr.ref);
          const auto* t=find(en.ref);
          U1_REQUIRE(t && lines(compose(en,Lang::En)).phrase==juce::String::fromUTF8(t->phraseEn));
          U1_REQUIRE(lines(compose(fr,Lang::Fr)).phrase==juce::String::fromUTF8(t->phraseFr));
        }
      }
    }
  }
  std::string missing;
  for(auto& text:texts()) if(juce::String(text.ref).startsWith("ui.u1.wt.") && !seen.count(text.ref))
    missing+=" "+std::string(text.ref);
  if(!missing.empty()) throw std::runtime_error("aides non atteintes"+missing);
  U1_REQUIRE(seen.size()==34);
}

inline void sequence() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  ui::DisplayPrefs::setReactive(true);
  auto& channel=p.telemetry().observation;
  Audio audio;
  p.prepareToPlay(48000,1600);
  for(int page : {0,1,2,0}) {
    visit(m,0,page);
    m.refreshNow();
    const auto request=channel.command();
    U1_REQUIRE((request&255u)==(page<2?6u+page:0u));
    for(int tick=0;tick<36;++tick) {
      audio.play(p);
      m.refreshNow();
      U1_REQUIRE(m.context().watch.live() && channel.command()==request && !channel.front());
    }
    for(int tick=0;tick<ui::TelemetryWatch::kStalePolls;++tick)m.refreshNow();
    U1_REQUIRE(!m.context().watch.live() && !channel.front());
    audio.play(p);m.refreshNow();
    U1_REQUIRE(m.context().watch.live() && channel.command()==request && !channel.front());
    m.setVisible(false);
    m.refreshNow();
    U1_REQUIRE((channel.command()&255u)==0);
    audio.play(p);
    U1_REQUIRE(!channel.front());
    m.setVisible(true);m.refreshNow();
    if(page<2) U1_REQUIRE(channel.command()!=request);
  }
}

inline void projections() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  bankTests(p);
  for(int order : {0,1}) for(auto pair : {std::pair{0,0},{1,2},{2,3},{4,5}}) {
    auto state=song();
    state.params[Id::WtZAType]=float(pair.first);
    state.params[Id::WtZBType]=float(pair.second);
    state.params[Id::WtZOrder]=float(order);
    U1_REQUIRE(p.applyState(state));
    visit(m,0,1);m.refreshNow();
    const auto desc=surface(m).getDescription();
    U1_REQUIRE(desc.startsWith("START / SPECTRAL / PHASE / READ / SHAPE. "));
    U1_REQUIRE(desc.contains(pair.first==0?"Both transforms are off. ORDER has no effect.":
      pair.first==1?"the order is fixed":order?"B comes before A.":"A comes before B."));
    U1_REQUIRE(desc.contains("Spectral:")== (pair.first==4));
    History stable{p};
    auto* bar=dynamic_cast<ui::TabStrip*>(surface(m).findChildWithID("u1.wt.views"));
    U1_REQUIRE(bar);
    for(int mode=0;mode<3;++mode) {
      U1_REQUIRE(bar->keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));
      m.refreshNow();
      U1_REQUIRE(surface(m).getDescription()==desc);
      stable.check();
    }
  }
}

inline void cost(bool fm=false,bool cross=false) {
  Preference restore;
  ui::DisplayPrefs::setReactive(true);
  std::vector<float> raw(64*16*WtBank::kLength);
  for(int n=0;n<1024;++n)for(int i=0;i<WtBank::kLength;++i) {
    const double a=juce::MathConstants<double>::twoPi*i/WtBank::kLength;
    raw[n*WtBank::kLength+i]=float(.5*std::sin(a)+.32*std::sin((2+n%64)*a)+.15*std::cos((70+n/64)*a));
  }
  std::string err;
  const auto id=userBankId(64,16,raw);
  struct Cleanup { std::string id; ~Cleanup(){ UserBanks::release({id}); } } cleanup{id};
  auto bank=WtBank::build(id,"U1 dense",64,16,raw,WtBank::Options{},err);
  U1_REQUIRE(bank);
  UserBanks::add(bank);
  sbd::testsupport::TestHost host;
  host.setBounds(0,0,1440,900);
  host.setVisible(true);
  host.addToDesktop(0);
  auto* peer=dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
  U1_REQUIRE(peer);
  auto p=std::make_unique<Processor>();
  p->prepareToPlay(48000,256);
  U1_REQUIRE(p->setBank(id));
  Editor editor;
  auto& m=editor.open(*p);
  host.addAndMakeVisible(m);
  m.setInspectorOpen(false);m.setZoomPercent(100);m.setSize(1440,900);
  auto& q=p->telemetry().observation;
  const auto set=[&](Id key,float norm) {p->getParameters()[idx(key)]->setValue(norm);};
  set(Id::WtZAType,.5f);set(Id::WtZADepth,.6f);
  set(Id::WtZ,.5f);
  int series=0, invalid=0, slow=0;
  juce::AudioBuffer<float> buffer(2,256);
  juce::MidiBuffer midi;
  bool first=true;
  for(int count:{1,64}) {
    for(int i=0;i<kNumParams && int(p->currentMod().routes.size())<count;++i) {
      const auto dest=static_cast<Id>(i);
      if(!paramModulatable(dest)) continue;
      ModRoute route; route.source=ModSource::Lfo1;route.dest=dest;route.depth=.2f;
      U1_REQUIRE(p->modAdd(route).ok);
    }
    U1_REQUIRE(int(p->currentMod().routes.size())==count);
    for(int page=0;page<3;++page) {
      visit(m,cross?2:fm?1:0,cross && page==2?36:fm && page ? 15+page : page);
      auto& a=cross?crossSurface(m):fm?fmSurface(m):surface(m);
      const auto area=host.getLocalArea(&a,a.getLocalBounds());
      for(int i=0;i<40;++i)m.refreshNow();
      const auto token=q.command();
      U1_REQUIRE((token&255u)==(cross?(page==2?4u:0u):fm || page==2?0u:6u+page));
      peer->calls.clear();
      peer->recordCalls=true;
      for(int i=0;i<60;++i)m.refreshNow();
      peer->recordCalls=false;
      for(auto r:peer->calls)if(r.intersects(area))++invalid;
      for(int scale:{1,2})for(bool animated:{false,true}) {
        juce::Image image(juce::Image::ARGB,a.getWidth()*scale,a.getHeight()*scale,true);
        const auto bytes=image.getWidth()*image.getHeight()*4;
        std::array<double,30> times{};
        if (fm && page==0) {
          auto& net=dynamic_cast<ui::FmInteractionPanel&>(*a.findChildWithID("fm.interactions")).neural();
          juce::Image graph(juce::Image::ARGB,net.getWidth()*scale,net.getHeight()*scale,true);
          for(int i=-3;i<30;++i) {
            if(animated) {set(Id::DepthOp2Op1,(i+4)/34.f);m.refreshNow();}
            const auto start=juce::Time::getMillisecondCounterHiRes();
            {
              juce::Graphics g(graph);
              g.addTransform(juce::AffineTransform::scale(float(scale)));
              net.paintEntireComponent(g,true);
            }
            if(i>=0) times[size_t(i)]=juce::Time::getMillisecondCounterHiRes()-start;
          }
          std::sort(times.begin(),times.end());
          const auto median=(times[14]+times[15])*.5;
          tk::info("U1 FM reseau %d liens x%d anime=%d mediane=%.3f p95=%.3f max=%.3f ms",count,scale,int(animated),median,times[28],times[29]);
          if (median>2.) ++slow;
        }
        for(int i=-3;i<30;++i) {
          if(animated) {
            midi.clear();buffer.clear();
            if(first)midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(99)),0);
            first=false;
            if (cross) set(page==0?Id::CrossFwd:page==1?Id::CrossRev:Id::CrossAudioAmount,(i+4)/34.f);
            else if (fm) set(page==0?Id::DepthOp2Op1:page==1?Id::Op1Ratio:Id::Op1Pan,(i+4)/34.f);
            else set(page==0?Id::WtX:page==1?Id::WtZ:Id::WtChar,(i+4)/34.f);
            p->processBlock(buffer,midi);
          }
          const auto start=juce::Time::getMillisecondCounterHiRes();
          m.refreshNow();
          {
            juce::Graphics g(image);
            g.addTransform(juce::AffineTransform::scale(float(scale)));
            a.paintEntireComponent(g,true);
          }
          const auto ms=juce::Time::getMillisecondCounterHiRes()-start;
          if(i>=0) times[size_t(i)]=ms;
          U1_REQUIRE(q.command()==token && !q.front() && p->currentBank()==id);
        }
        std::sort(times.begin(),times.end());
        const auto median=(times[14]+times[15])*.5;
        tk::info("U1 %s%d %d liens x%d anime=%d n=30 tampon=%d octets mediane=%.3f p95=%.3f max=%.3f ms capacite=%.1f Hz",
                 cross?"C":fm?"F":"W",page+1,count,scale,int(animated),bytes,median,times[28],times[29],1000./median);
        if(animated && !(times[28]<33.33))++slow;
        ++series;
      }
    }
  }
  tk::info("U1 %s 60 rafraichissements x6 : invalidations=%d series lentes=%d",cross?"C":fm?"F":"W",invalid,slow);
  U1_REQUIRE(series==24 && invalid==0 && slow==0);
}

inline juce::Component& fmSurface(MainEditor& m) {
  for (auto* q : m.visibleControls()) {
    auto* a = q->asComponent().getParentComponent();
    if (a && a->getComponentID()=="u1.fm") return *a;
  }
  throw std::runtime_error("FM page missing");
}

inline void fmMotion() {
  Preference restore;
  ui::DisplayPrefs::setReactive(true);
  sbd::testsupport::TestHost host;
  host.setBounds(0,0,1440,900);
  host.setVisible(true);
  host.addToDesktop(0);
  auto* peer=dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
  U1_REQUIRE(peer && ui::tok::refreshHz>=30 && ui::tok::refreshHz<=60);
  Transport clock;
  auto p=std::make_unique<Processor>();
  auto state=song();
  state.params[Id::TensorTimingDivision]=4; // 1/32
  U1_REQUIRE(p->applyState(state));
  clock.pos.setBpm(200.);
  p->setPlayHead(&clock);
  p->prepareToPlay(48000,1600);
  Editor editor;
  auto& m=editor.open(*p);
  host.addAndMakeVisible(m);
  m.setInspectorOpen(false);m.setZoomPercent(100);m.setSize(1440,900);
  visit(m,1,16);m.refreshNow();
  auto& a=fmSurface(m);
  auto& bar=dynamic_cast<ui::TabStrip&>(*a.findChildWithID("u1.fm.views"));
  const auto point=bar.getBounds().getCentre().translated(0,60);
  const auto spot=host.getLocalPoint(&a,point);
  auto status=[&](const char* key) {
    ui::help::Spot tip;
    auto lang=ui::help::Lang::En;
    U1_REQUIRE(dynamic_cast<ui::help::Provider&>(a).helpAt(point,lang,tip));
    U1_REQUIRE(tip.ref==(bar.current()?"ui.u1.fm.harmonics":"ui.u1.fm.wave"));
    return tip.states.contains(ui::help::line(key,lang));
  };
  juce::AudioBuffer<float> audio(2,1600);
  juce::MidiBuffer midi;
  int pos=0;
  auto tick=[&](bool run,bool prompt=false) {
    clock.pos.setIsPlaying(run);
    clock.pos.setTimeInSamples(pos);
    clock.pos.setPpqPosition(double(pos)/14400.);
    if(run)pos+=1600;
    audio.clear();
    p->processBlock(audio,midi);midi.clear();
    peer->calls.clear();
    peer->recordCalls=true;
    m.refreshNow();
    peer->recordCalls=false;
    return std::any_of(peer->calls.begin(),peer->calls.end(),[&](auto r){return r.contains(prompt?spot.translated(0,-45):spot);});
  };
  tick(false);tick(false);
  U1_REQUIRE(status("fm.no_note"));
  // The initial 28.875 ms gate closes before the first 33.333 ms tick.
  U1_REQUIRE(tick(true,true) && p->telemetry().noteHz.load()==0 && p->telemetry().envelope.load()>0);
  U1_REQUIRE(!status("fm.no_note") && !status("fm.unavailable"));
  for(int mode=0;mode<2;++mode) {
    if(mode)U1_REQUIRE(bar.keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));
    U1_REQUIRE(bar.current()==mode);
    int frames=0,notes=0;
    const auto start=juce::Time::getMillisecondCounterHiRes();
    for(int i=0;i<30;++i) {
      auto wait=start+i*1000./30.-juce::Time::getMillisecondCounterHiRes();
      if(wait>0) juce::Thread::sleep(int(std::ceil(wait)));
      frames+=tick(true);
      notes+=p->telemetry().noteHz.load()>0;
      U1_REQUIRE(!status("fm.no_note") && !status("fm.unavailable"));
      juce::Image image(juce::Image::ARGB,a.getWidth(),a.getHeight(),true);
      juce::Graphics g(image);
      a.paint(g);
    }
    tk::info("C1 FM WAVE %d 1/32 200 BPM, %d/30 images en %.1f ms avec %d hauteurs",mode,frames,
             juce::Time::getMillisecondCounterHiRes()-start,notes);
    U1_REQUIRE(frames==30 && notes>0);
  }
  tick(false);
  midi.addEvent(juce::MidiMessage::noteOn(1,63,juce::uint8(99)),0);
  U1_REQUIRE(tick(false) && p->telemetry().noteHz.load()>0);
  midi.addEvent(juce::MidiMessage::noteOff(1,63),0);
  U1_REQUIRE(tick(false) && !status("fm.no_note"));
  juce::Thread::sleep(67);
  U1_REQUIRE(tick(false));
  juce::Thread::sleep(265);
  U1_REQUIRE(tick(false));
  for(int k=0;k<60;++k) U1_REQUIRE(!tick(false));
  U1_REQUIRE(!status("fm.no_note"));
  for(int k=0;k<35;++k)m.refreshNow();
  U1_REQUIRE(status("fm.unavailable"));
  midi.addEvent(juce::MidiMessage::noteOn(1,69,juce::uint8(99)),0);
  U1_REQUIRE(tick(false) && !status("fm.no_note") && !status("fm.unavailable"));
}

inline void fmDotted() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  for(int n:{0,1,2,3,0}) {
    auto state=defaultState();
    auto& v=state.params;
    const bool live=n==1||n==2;
    v[Id::DepthWtOp1]=0;  // Isolate OP2 -> OP1 from the other default input.
    v[Id::Op1Tune]=live?1:0;
    v[Id::DepthOp2Op1]=v[Id::Op1Char]=v[Id::Op2Level]=n==1?.5f:0;
    if(n==3) {
      v[Id::DepthOp2Op1]=.5f;
      for(auto& route:state.routes) if(route.src==2 && route.dst==1) route.enabled=false;
    }
    if(n==2) {
      v[Id::Macro1]=.5f;
      for(auto id:{Id::DepthOp2Op1,Id::Op1Char,Id::Op2Level}) {
        ModRoute route; route.source=ModSource::Macro1;route.dest=id;route.depth=.5f;
        U1_REQUIRE(modAdd(state.mod,route).ok);
      }
    }
    U1_REQUIRE(p.applyState(state));
    History stable{p};
    for(int page:{4,16,17,4}) {
      visit(m,1,page);
      m.refreshNow();
      auto& a=fmSurface(m);
      const auto marked=[&](Id id,bool want) {
        auto* c=a.findChildWithID(paramSpec(id).stableId);
        check(c && c->isShowing() && bool(c->getProperties()["u1Dotted"])==want,paramSpec(id).stableId);
        U1_REQUIRE(c->getProperties()["u1FmReason"].toString().isNotEmpty()==want);
      };
      if(page==16) {
        marked(Id::Op1Ratio,live);marked(Id::Op1Fixed,!live);
      } else if(page==17) {
        marked(Id::Op1Mode,!live);marked(Id::Op2Ac,!live);
        marked(Id::FmCharMaster,!live);marked(Id::Op2Pan,!live);
        marked(Id::Op1Pan,false);
      } else {
        auto& panel=dynamic_cast<ui::FmInteractionPanel&>(*a.findChildWithID("fm.interactions"));
        const int slot=routeSlot(2,1);
        U1_REQUIRE(panel.selectedSlot()==slot && panel.isPresent(slot) && !panel.depthControl()->inactive());
        const auto& links=panel.neural().scene().links;
        U1_REQUIRE(std::count_if(links.begin(),links.end(),[&](const auto& link){
          return link.slot==slot && link.inactive==!live;
        })==1);
        for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
          ui::help::Spot spot;
          auto& help=dynamic_cast<ui::help::Provider&>(a);
          const auto pt=a.getLocalPoint(m.currentView(),juce::Point<int>(790,465));
          U1_REQUIRE(help.helpAt(pt,lang,spot));
          U1_REQUIRE(spot.ref==(n==3?"ui.u1.fm.disabled":n==1?"ui.u1.fm.linked":"ui.u1.fm.zero"));
          U1_REQUIRE(ui::help::compose(spot,lang).isNotEmpty());
        }
      }
      stable.check();
    }
  }
}

inline void panelLayout(bool cross) {
  Fixture f;
  auto& m=f.m;
  History history{*f.p};
  int cases=0, items=0, options=0;
  std::set<int> ids;
  for (auto size : {std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for (bool inspector : {false,true}) for (int zoom : {100,150,75,125}) {
      m.setSize(size.first,size.second);
      m.setInspectorOpen(inspector);
      m.setZoomPercent(zoom);
      for (int page : {0,16,17}) {
        visit(m,cross?2:1,cross?(page==17?36:page?1:0):page);
        m.refreshNow();
        auto& a=cross?crossSurface(m):fmSurface(m);
        if (size.first==1440 && zoom==100 && !inspector) {
          U1_REQUIRE(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally());
          auto* tabs=a.findChildWithID(cross?"u1.cross.tabs":"u1.fm.tabs");
          U1_REQUIRE(tabs && m.getLocalArea(tabs,tabs->getLocalBounds())==juce::Rectangle<int>(10,121,1420,30));
        }
        std::vector<juce::Rectangle<int>> boxes;
        for (auto* q : m.visibleControls()) {
          auto& c=q->asComponent();
          if (!a.isParentOf(&c)) continue;
          const auto box=a.getLocalArea(&c,c.getLocalBounds());
          U1_REQUIRE(!box.isEmpty() && a.getLocalBounds().contains(box));
          for (auto other:boxes) U1_REQUIRE(!other.intersects(box));
          boxes.push_back(box);
          const auto id=q->boundId();
          ids.insert(idx(id));
          U1_REQUIRE(q->textFits() && q->labelShown().isNotEmpty());
          U1_REQUIRE(a.getComponentAt(box.getCentre())==&c);
          for (auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
            ui::help::Spot spot;
            U1_REQUIRE(ui::help::spotFor(m.context(),c,c.getLocalBounds().getCentre(),lang,spot));
            const auto alias=c.getProperties()["u1FmHelp"].toString();
            U1_REQUIRE(spot.ref==(alias.isEmpty()?juce::String(paramSpec(id).stableId):alias));
            U1_REQUIRE(ui::help::compose(spot,lang).isNotEmpty());
          }
          options+=q->optionsShown().size();
          ++items;
        }
        U1_REQUIRE(int(boxes.size())==(cross?(page==0?7:page==16?43:3):(page==0?2:page==16?36:37)));
        ++cases;
      }
    }
  if(cross) {
    U1_REQUIRE(cases==72 && items==24*53 && options==24*14 && ids.size()==52);
    history.check();
    return;
  }
  U1_REQUIRE(cases==72 && items==24*75 && options==24*106);
  m.setSize(1440,900);m.setZoomPercent(100);m.setInspectorOpen(false);
  for (int s=0;s<16;++s) {
    visit(m,1,s);
    auto& a=fmSurface(m);
    auto& panel=dynamic_cast<ui::FmInteractionPanel&>(*a.findChildWithID("fm.interactions"));
    const auto id=routeSlotInfo(routeSlot(s/4+1,s%4+1)).depthParam;
    U1_REQUIRE(panel.depthControl()->isShowing() && panel.depthControl()->boundId()==id);
    ids.insert(idx(id));
    auto& src=panel.sourceSelector(); auto& dst=panel.destinationSelector();
    U1_REQUIRE(src.getSelectedId()==1+s/4 && dst.getSelectedId()==1+s%4);
    for (auto* sel : {&src,&dst}) {
      const auto pos=sel->getSelectedId();
      const bool up=pos<4;
      U1_REQUIRE(sel->keyPressed(juce::KeyPress(up?juce::KeyPress::rightKey:juce::KeyPress::leftKey)));
      U1_REQUIRE(sel->getSelectedId()==pos+(up?1:-1));
      U1_REQUIRE(sel->keyPressed(juce::KeyPress(up?juce::KeyPress::leftKey:juce::KeyPress::rightKey)));
      U1_REQUIRE(sel->getSelectedId()==pos);
    }
    const auto at=a.getLocalPoint(m.currentView(),juce::Point<int>(1256+43*(s%4),514+37*(s/4)));
    const auto hit=at;
    const auto suffix="."+juce::String(1+s/4);
    const auto key=juce::String("ui.u1.fm.")+(s/4==s%4?"self"+suffix:"cell"+suffix+"."+juce::String(1+s%4));
    auto& provider=dynamic_cast<ui::help::Provider&>(a);
    for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
      ui::help::Spot spot;
      U1_REQUIRE(provider.helpAt(hit,lang,spot) && spot.ref==key && ui::help::compose(spot,lang).isNotEmpty());
    }
    U1_REQUIRE(a.getComponentAt(hit)==&a);
    panel.selectSlot(routeSlot((s/4+1)%4+1,s%4+1));
    const auto now=juce::Time::getCurrentTime();
    juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(),hit.toFloat(),
        juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&a,&a,now,hit.toFloat(),now,1,false);
    a.mouseDown(e); a.mouseUp(e);
    U1_REQUIRE(panel.selectedSlot()==routeSlot(s/4+1,s%4+1));
  }
  U1_REQUIRE(ids.size()==90);
  history.check();
}

inline void fmStage() {
  Fixture f;
  auto& m=f.m;
  const Id level[]={Id::Op1Level,Id::Op2Level,Id::Op3Level,Id::Op4Level};
  const Id pan[]={Id::Op1Pan,Id::Op2Pan,Id::Op3Pan,Id::Op4Pan};
  const Id enable[]={Id::Op1Enable,Id::Op2Enable,Id::Op3Enable,Id::Op4Enable};
  const Id mute[]={Id::Op1Mute,Id::Op2Mute,Id::Op3Mute,Id::Op4Mute};
  for (int i=0;i<4;i++) for (int mask=0;mask<4;++mask) {
    auto state=song();
    for (auto id:level) state.params[id]=0;
    state.params[pan[i]]=0;
    state.params[enable[i]]=(mask&1)?0:1;
    state.params[mute[i]]=(mask&2)?1:0;
    U1_REQUIRE(f.p->applyState(state));
    visit(m,1,17);m.refreshNow();
    auto* area=fmSurface(m).findChildWithID("u1.fm.stage");
    U1_REQUIRE(area && m.getLocalArea(area,area->getLocalBounds())==juce::Rectangle<int>(46,210,466,284));
    using Pt=juce::Point<float>;
    const Pt from(i<2?34.f+46*i:432.f-46*(i-2),265);
    const Pt to(295,129);
    auto mouse=[&](Pt at,bool drag) {
      auto now=juce::Time::getCurrentTime();
      return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),at,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,area,area,now,from,now,1,drag);
    };
    const auto prior=f.p->snapshotState();
    area->mouseDown(mouse(from,false));
    U1_REQUIRE(f.p->snapshotState()==prior);
    area->mouseDrag(mouse(to,true));area->mouseUp(mouse(to,true));m.refreshNow();
    const auto after=f.p->snapshotState();
    auto expected=prior;
    expected.params[level[i]]=after.params[level[i]];
    expected.params[pan[i]]=after.params[pan[i]];
    U1_REQUIRE(std::abs(after.params[pan[i]]-std::atan2(62.,97.)/(80.*juce::MathConstants<double>::pi/180.))<1e-5);
    U1_REQUIRE(std::abs(after.params[level[i]]-(1.-std::hypot(62.,97.)/178.)/.85)<1e-5);
    U1_REQUIRE(after==expected && f.p->undo() && f.p->snapshotState()==prior);
    U1_REQUIRE(f.p->redo() && f.p->snapshotState()==after && f.p->undo());
  }
  // PAN and LVL are read from the same real audio blocks as the rotaries.
  for(int i=0;i<4;++i) {
    Fixture rig;
    ui::DisplayPrefs::setReactive(true);
    auto& p=*rig.p;
    auto s=song();
    s.mod={};
    for(auto id:level)s.params[id]=0;
    s.params[level[i]]=.35f;
    s.params[pan[i]]=0;
    s.params[enable[i]]=1;
    s.params[mute[i]]=0;
    for(auto id:{pan[i],level[i]}) {
      ModRoute route;
      route.source=ModSource::Macro1;route.dest=id;route.depth=.27f;
      U1_REQUIRE(modAdd(s.mod,route).ok);
    }
    U1_REQUIRE(p.applyState(s));
    visit(rig.m,1,17);rig.m.refreshNow();
    auto& area=*fmSurface(rig.m).findChildWithID("u1.fm.stage");
    juce::AudioBuffer<float> audio(2,256);
    juce::MidiBuffer midi;
    midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(99)),0);
    using Pt=juce::Point<float>;
    auto render=[&] {
      for(int k=0;k<32;++k) {
        audio.clear();p.processBlock(audio,midi);midi.clear();
      }
      rig.m.refreshNow();
      auto& t=p.telemetry();
      U1_REQUIRE(t.modulated[idx(pan[i])].load() && t.modulated[idx(level[i])].load());
      const float phi=t.effective[idx(pan[i])].load()*80.f*juce::MathConstants<float>::pi/180.f;
      const float r=178.f*(1-.85f*t.effective[idx(level[i])].load());
      return Pt(233.f+r*std::sin(phi),226.f-r*std::cos(phi));
    };
    auto ballAt=[&](Pt at) {
      ui::help::Spot tip;
      auto& provider=dynamic_cast<ui::help::Provider&>(area);
      U1_REQUIRE(provider.helpAt(at.roundToInt(),ui::help::Lang::En,tip));
      return tip.ref=="ui.u1.fm.ball."+juce::String(i+1);
    };
    const auto from=render();
    auto prior=p.snapshotState();
    auto before=area.createComponentSnapshot(area.getLocalBounds());
    U1_REQUIRE(ballAt(from) && !ballAt({233.f,226.f-178.f*(1-.85f*.35f)}));
    const Pt to(171,129);
    auto mouse=[&](Pt at,bool drag) {
      auto now=juce::Time::getCurrentTime();
      return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),at,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&area,&area,now,from,now,1,drag);
    };
    area.mouseDown(mouse(from,false));
    area.mouseDrag(mouse(to,true));
    const auto actual=render();
    auto held=area.createComponentSnapshot(area.getLocalBounds());
    U1_REQUIRE(ballAt(to) && !ballAt(actual));
    area.mouseUp(mouse(to,true));
    auto after=render();
    auto released=area.createComponentSnapshot(area.getLocalBounds());
    U1_REQUIRE(ballAt(after) && !ballAt(to));
    U1_REQUIRE(std::abs(p.parameters().base(idx(pan[i]))+std::atan2(62.,97.)/(80.*juce::MathConstants<double>::pi/180.))<1e-5);
    U1_REQUIRE(std::abs(p.parameters().base(idx(level[i]))-(1.-std::hypot(62.,97.)/178.)/.85)<1e-5);
    U1_REQUIRE(p.undo() && p.snapshotState()==prior);
    // Move only the modulation source. The hit must agree with the last paint.
    render();before=area.createComponentSnapshot(area.getLocalBounds());
    U1_REQUIRE(ballAt(from));
    p.getParameters()[idx(Id::Macro1)]->setValue(.1f);
    const auto moved=render();
    U1_REQUIRE(ballAt(from) && moved.getDistanceFrom(from)>20.f);
    auto lastImage=area.createComponentSnapshot(area.getLocalBounds());
    U1_REQUIRE(ballAt(moved) && !ballAt(from));
    tk::info("C1 STAGE OP%d modulation seule %.2f px",i+1,moved.getDistanceFrom(from));
  }
}

inline void fmSelectors(bool cross=false) {
 Fixture f;
 auto& m=f.m;
 auto& p=f.p;
 const auto initialState=p->snapshotState();
 struct Trace final : juce::AudioProcessorListener {
  std::vector<int> starts,ends,changes;
  void audioProcessorParameterChanged(juce::AudioProcessor*, int i, float) override {changes.push_back(i);}
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails&) override {}
  void audioProcessorParameterChangeGestureBegin(juce::AudioProcessor*,int i) override {starts.push_back(i);}
  void audioProcessorParameterChangeGestureEnd(juce::AudioProcessor*,int i) override {ends.push_back(i);}
  void reset(){starts.clear();ends.clear();changes.clear();}
 } trace;
 struct Guard {
   Processor& p; Trace& t;
   Guard(Processor& x,Trace& y):p(x),t(y){p.addListener(&t);}
   ~Guard(){p.removeListener(&t);}
 } guard{*p,trace};
 auto refresh=[&]{m.refreshLayout();for(int k=0;k<3;++k)m.refreshNow();};
 int values=0, total=0;
 for(int page:{0,16,17}){
   visit(m,cross?2:1,cross?(page==17?36:page?1:0):page);refresh();
   int tracks=0;
   for(auto* q:m.visibleControls()) if(auto* t=dynamic_cast<ui::SynapticTrack*>(&q->asComponent())){
     if(t->getParentComponent()!=(cross?&crossSurface(m):&fmSurface(m))) continue;
     const auto id=t->boundId();
     ++tracks;
     const int n=paramSpec(id).type==ParamType::Bool?2:choiceCount(id);
     check(t->count()==n && n>=2,"count");
     check(t->isDetent()==(t->labelShown()!="WAVE"),"kind");
     for(int k=0;k<n;++k){
       int initial=k?k-1:1;
       t->userSet(float(initial));refresh();
       auto prior=p->snapshotState(); check(prior.params[id]==initial,"start");
       trace.reset();
       check(t->keyPressed(juce::KeyPress(k?juce::KeyPress::rightKey:juce::KeyPress::leftKey)),"key");
       refresh();
       auto after=p->snapshotState();
       auto expect=prior;expect.params[id]=float(k);U1_REQUIRE(after==expect && !paramModulatable(id));
       check(trace.starts==std::vector<int>{int(idx(id))} && trace.ends==trace.starts && trace.changes==trace.starts,"host");
       check(after.params[id]==k && t->shownBase()==k && p->parameters().base(idx(id))==k,"value");
       check(p->undo(),"undo"); refresh();check(p->snapshotState()==prior && t->shownBase()==initial,"restore");
       check(p->redo(),"redo"); refresh();check(p->snapshotState()==after && t->shownBase()==k,"redo state");
       check(p->undo(),"undo final");refresh();
       ++values;
     }
   }
   U1_REQUIRE(tracks==(cross?(page?2:1):page==0?1:page==16?8:24));
   total+=tracks;
   U1_REQUIRE(p->applyState(initialState));refresh();
 }
 U1_REQUIRE(cross?(total==5 && values==14):(total==33 && values==106));
}

// Same readers as the page, with separate witnesses below.
#define SBD_U1_CROSS_READERS_ONLY
#include "ui/u1/Displays.inc"
#undef SBD_U1_CROSS_READERS_ONLY
inline void crossReadings() {
  using namespace crosspage;
  auto s=song();
  auto bank=resolveBank(s.bank);
  auto mod=compileModMatrix(s.mod);
  U1_REQUIRE(bank && mod);
  s.params[Id::CrossDir]=0;
  s.params[Id::CrossFwd]=s.params[Id::CrossRev]=s.params[Id::CrossMaster]=1;
  s.params[Id::Op1Enable]=1;
  for(bool forward:{false,true}) {
    RouteTable table;
    const Id id=forward?Id::DepthWtOp1:Id::DepthOp1Wt;
    for(int i=0;i<kMaxRoutes;i++) {
      auto edge=routeSlotInfo(i);
      if(edge.depthParam==id) U1_REQUIRE(table.apply({RouteTable::Op::add(edge.src,edge.dst)}).ok);
    }
    U1_REQUIRE(table.routes().size()==1);
    s.routes=table.routes();s.nextRouteId=table.nextRouteId();
    s.params[id]=.75f;
    Demo demo;
    U1_REQUIRE(demo.render(s,forward,bank));
    U1_REQUIRE(demo.before!=demo.after);
    for(bool on:{true,false}) {
      auto engine=std::make_unique<Engine>(bank);
      engine->setSeed(s.seed);
      engine->setParameters(s.params);
      engine->setLfoCurves(s.lfoCurves);
      U1_REQUIRE(engine->prepare(48000,512,s.instance.quality));
      engine->setBankImmediate(bank);
      U1_REQUIRE(table.apply({RouteTable::Op::setEnabled(s.routes[0].id,on)}).ok);
      engine->setTopologyImmediate(table.compile());
      engine->setModMatrixImmediate(*mod);
      auto& t=engine->telemetry();
      t.netScopeWanted.store(true);
      auto note=MidiEvent::noteOn(0,57,100);
      float l[512]{},r[512]{};
      engine->process(l,r,512,&note,1);
      engine->process(l,r,512,nullptr,0);
      const auto& ref=forward?t.fmScope:t.wtScope;
      auto end=ref.write.load();
      U1_REQUIRE(end>=512 && demo.rate==engine->setup().engineRate);
      for(int i=0;i<512;i++)U1_REQUIRE((on?demo.after:demo.before)[i]==ref.data[(end-512+i)%ScopeRing::kSize].load());
    }
    s.routes=table.routes();
    U1_REQUIRE(demo.render(s,forward,bank) && demo.before==demo.after);
  }
  ObservationChannel q;
  q.reserve();
  Stream stream;
  Frame frame;
  stream.select(q,true);
  uint64_t date=0;
  for(int reverse:{0,1}) for(int mode=0;mode<4;mode++) for(double a:{0.,.5,1.}) {
    const auto flags=mode+reverse*4;
    auto reference=[&](int k,double w,double f) {
      if(k==0)return w+f;
      if(k==1)return a==0?w:a==1?f:w+f;
      if(k==2)return (w+f)*(1.-a)+2.*a*(w*f);
      return reverse?f+(w+2.*a*w*f)/(1.+a):w+(f+2.*a*f*w)/(1.+a);
    };
    ChainFrame sample{};
    sample.values={.25,-.25,-.75,.5,a,reference(mode,.25,-.75),reference(mode,-.25,.5),0};
    for(int n=0;n<2;n++) {
      for(int i=0;i<256;i++)q.deposit(sample,date++,q.command(),48000,1,uint8_t(flags));
      U1_REQUIRE(stream.read(q,flags,220,frame)==(n==1) && !q.front());
    }
    for(int i=0;i<512;i++) {
      U1_REQUIRE(frame.wt[i]==0 && frame.fm[i]==-.125f && frame.output[i]==frame.cards[mode][i]);
      for(int k=0;k<4;k++)U1_REQUIRE(frame.cards[k][i]==float((reference(k,.25,-.75)+reference(k,-.25,.5))*.5));
    }
  }
  const auto saved=frame.output;
  ChainFrame zero{};
  for(int i=0;i<512;i++)q.deposit(zero,date++,q.command(),48000,1,0);
  U1_REQUIRE(!stream.read(q,0,0,frame) && !q.front() && frame.output==saved);
  stream.select(q,false);
  U1_REQUIRE(!(q.command()&255) && !q.front());
  tk::info("CROSS X2 : 2048 points et deux temoins neutres. X4 : 24 fenetres stereo des quatre modes, deux sens, trois doses, silence et arret");
}

inline void crossGestures() {
  Fixture f;
  auto& p=*f.p;
  auto& m=f.m;
  auto start=p.snapshotState();
  start.routes.clear(); start.nextRouteId=1;
  for(Id id:{Id::CrossMaster,Id::CrossFwd,Id::CrossRev,Id::Op1Enable,Id::Op2Enable,Id::Op3Enable,Id::Op4Enable})start.params[id]=1;
  start.params[Id::CrossDir]=0;
  U1_REQUIRE(p.applyState(start));
  visit(m,2,1);
  auto& area=crossSurface(m);
  auto update=[&]{m.refreshLayout();m.refreshNow();m.refreshNow();};
  update();
  const char* cols[]={"","_freq","_x","_y","_z","_level","_char"};
  for(int i=0;i<35;++i) {
    auto key=juce::String("cross.")+(i>=28?"bus":"op"+juce::String(i/7+1))+"_wt"+cols[i%7]+".depth";
    auto* k=dynamic_cast<ui::ContinuousControl*>(area.findChildWithID(key));
    auto* d=dynamic_cast<ui::ContinuousControl*>(area.findChildWithID("u1.cross.selected."+juce::String(i)));
    U1_REQUIRE(k && k->isShowing() && d && k->boundId()==d->boundId());
    auto id=k->boundId();
    auto gesture=[&](juce::Point<float> pt,float move=0) {
      auto now=juce::Time::getCurrentTime();
      auto event=[&](float dy) {
        return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt.translated(0,dy),
          juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,k,k,now,pt,now,1,dy!=0);
      };
      k->mouseDown(event(0));
      if(move) k->mouseDrag(event(move));
      k->mouseUp(event(move));update();
    };
    History neutral{p};
    gesture({1,1});
    neutral.check();
    U1_REQUIRE(d->isShowing() && !d->routeLeverOn() && !k->routeLeverOn());
    auto prior=p.snapshotState();
    auto center=k->knobBox().getCentre();
    for(auto lang:{ui::help::Lang::Fr,ui::help::Lang::En}) {
      ui::help::Spot dial,background,value;
      U1_REQUIRE(ui::help::spotFor(m.context(),*k,center.roundToInt(),lang,dial) && dial.ref==key);
      const auto* grid=ui::help::find("ui.u1.cross.grid");
      U1_REQUIRE(grid && ui::help::compose(dial,lang).contains(juce::String::fromUTF8(lang==ui::help::Lang::Fr?grid->phraseFr:grid->phraseEn)));
      U1_REQUIRE(ui::help::spotFor(m.context(),*k,{1,1},lang,background) && background.ref=="ui.u1.cross.cell");
      U1_REQUIRE(ui::help::spotFor(m.context(),*k,k->valueBox().getCentre().roundToInt(),lang,value));
      U1_REQUIRE(value.ref==key && value.gest==ui::help::Gest::CrossPush);
    }
    gesture(center);
    auto active=p.snapshotState();
    U1_REQUIRE(active.params==prior.params && active.mod==prior.mod && active.routes.size()==1);
    U1_REQUIRE(d->routeLeverOn() && k->routeLeverOn() && d->shownBase()==active.params[id]);
    gesture(center,p.getParameters()[idx(id)]->getValue()>.5f?16.f:-16.f);
    auto adjusted=p.snapshotState();
    U1_REQUIRE(adjusted.routes==active.routes && adjusted.mod==active.mod && adjusted.params[id]!=active.params[id]);
    U1_REQUIRE(k->shownBase()==adjusted.params[id] && d->shownBase()==k->shownBase());
    U1_REQUIRE(k->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey)));update();
    auto off=p.snapshotState();
    U1_REQUIRE(!d->routeLeverOn() && !k->routeLeverOn() && off.params==adjusted.params && off.mod==adjusted.mod);
    U1_REQUIRE(p.undo());update();U1_REQUIRE(p.snapshotState()==adjusted);
    U1_REQUIRE(p.undo());update();U1_REQUIRE(p.snapshotState()==active);
    U1_REQUIRE(p.undo());update();U1_REQUIRE(p.snapshotState()==prior);
  }
  visit(m,2,36);update();
  auto* direction=area.findChildWithID("cross.audio.am_dir");
  U1_REQUIRE(direction && direction->isShowing());
  for(int i=0;i<4;i++) {
    auto* b=dynamic_cast<juce::Button*>(area.findChildWithID("u1.cross.audio."+juce::String(i)));
    U1_REQUIRE(b && b->isShowing() && b->getWantsKeyboardFocus());
    auto prior=p.snapshotState();
    b->onClick();update();
    auto expected=prior;expected.params[Id::CrossAudioMode]=float(i);
    U1_REQUIRE(p.snapshotState()==expected && b->getToggleState());
    U1_REQUIRE(bool(direction->getProperties()["u1Dotted"])==(i!=3));
    if(!(prior==expected)) {U1_REQUIRE(p.undo());update();U1_REQUIRE(p.snapshotState()==prior);}
  }
  tk::info("CROSS 35 fonds neutres, clics, dosages, espaces, 105 annulations et quatre cartes");
}

#define SBD_U1_PROCESS_READERS_ONLY
#include "ui/u1/Process.inc"
#undef SBD_U1_PROCESS_READERS_ONLY

#define SBD_U1_MOD_READERS_ONLY
#include "ui/u1/Modulation.inc"
#undef SBD_U1_MOD_READERS_ONLY

inline void modReadings() {
  ModMatrixState saved;
  Id dest=Id::Count;
  U1_REQUIRE(modpage::links(5,saved,dest)==0);
  ModRoute r;
  r.source=ModSource::Macro1;r.dest=Id::WtX;r.via=ModSource::Lfo1;r.enabled=false;
  saved.routes.push_back(r);
  U1_REQUIRE(modpage::links(5,saved,dest)==1 && dest==Id::WtX);
  r.source=ModSource::Lfo1;r.enabled=true;r.dest=Id::WtY;
  saved.routes.push_back(r);
  U1_REQUIRE(modpage::links(5,saved,dest)==2 && modpage::links(6,saved,dest)==0);
  r.via=ModSource::None;r.dest=Id::WtZ;saved.routes.push_back(r);
  U1_REQUIRE(modpage::links(5,saved,dest)==3);

  ObservationChannel q;
  q.reserve();
  modpage::History h;
  uint64_t date=0;
  for(int n=5;n<15;n++){
    h.select(q,n);
    auto token=q.command();
    U1_REQUIRE((token&255)==unsigned(n<9?n+3:n<11?12:14) && !h.used);
    const auto origin=date;
    for(int j=0;j<4*48000+1;j++){
      ChainFrame frame{};
      const float wave=float(j%991)/991.f;
      for(int k=0;k<8;k++)frame.values[k]=wave+k;
      if(n==9)frame.values[0]=double((j/480)%2);
      ObservationEvent e{date,{wave,-wave},uint8_t(n==10),false};
      q.deposit(frame,date++,token,48000,1,n<9 && j==0?2:0,&e,(n==9||n==10)&&j%480==479?1:0);
      if(j%1600==1599){q.finish();h.read(q);}
    }
    q.finish();h.read(q);
    U1_REQUIRE(h.start==origin && h.end==date-1 && h.anchored==(n<9));
    int count=0;
    h.visit([&](float t,const auto& point){
      const int j=int(point.date-origin);
      U1_REQUIRE(j>=0 && j<=192000 && std::abs(t-j/192000.)<1e-6);
      const float wave=float(j%991)/991.f;
      const int channel=n<=9?0:n==10?1:n==11?6:(n-12)*2;
      if(n==9)U1_REQUIRE(point.a==float((j/480)%2));
      else U1_REQUIRE(point.a==wave+channel);
      U1_REQUIRE(point.b==wave+(channel==1?0:channel+1));
      ++count;
    });
    U1_REQUIRE(count>=4800 && count<=4801);
    if(n==9 || n==10){
      U1_REQUIRE(h.draws==400);
      for(int j=0;j<400;j++)U1_REQUIRE(h.events[j].date==origin+480*(j+1)-1 && h.events[j].source==n-9);
    }
    q.beginGeneration();q.deposit(ChainFrame{},date++,token,48000,1);q.finish();h.read(q);
    U1_REQUIRE(h.used==1 && !h.anchored);
    q.deposit(ChainFrame{},++date,token,48000,1);q.finish();h.read(q);
    U1_REQUIRE(h.used==1 && h.start==date);
    ++date;
  }
  h.select(q,-1);
  U1_REQUIRE(!h.used && !(q.command()&255));
  tk::info("MODULATION 10 fenetres de 4 s, 400 tirages par generateur, Lorenz et trois suiveurs, relance et rupture");
}
inline void modControls() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  std::set<int> selectors;
  int choices=0,cases=0;
  for(auto size:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for(bool inspector:{false,true})for(int zoom:{100,150,75,125}){
      m.setSize(size.first,size.second);m.setInspectorOpen(inspector);m.setZoomPercent(zoom);
      std::set<int> ids;
      for(int n=0;n<15;n++){
        visit(m,4,n);m.refreshNow();
        if(size.first==1440 && zoom==100 && !inspector)
          U1_REQUIRE(m.currentView()->getHeight()<=m.viewport().getMaximumVisibleHeight());
        int count=0;
        juce::Component* page=nullptr;
        for(auto* q:m.visibleControls()){
          auto& c=q->asComponent();auto* a=c.getParentComponent();
          if(!a || a->getComponentID()!="u1.mod")continue;
          page=a;
          const Id id=q->boundId();
          const auto box=c.getBounds();
          check(!box.isEmpty() && a->getLocalBounds().contains(box) && q->textFits(),paramSpec(id).stableId);
          check(a->getComponentAt(box.getCentre())==&c,paramSpec(id).stableId);
          ids.insert(idx(id));++count;
          for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}){
            ui::help::Spot spot;
            check(ui::help::spotFor(m.context(),c,c.getLocalBounds().getCentre(),lang,spot) &&
                  ui::help::compose(spot,lang).isNotEmpty(),paramSpec(id).stableId);
          }
          auto* t=dynamic_cast<ui::SynapticTrack*>(&c);
          if(!t || !selectors.insert(idx(id)).second)continue;
          const int length=paramSpec(id).type==ParamType::Bool?2:choiceCount(id);
          U1_REQUIRE(t->count()==length && length>=2);
          const auto original=t->shownBase();
          auto set=[&](float value){
            auto* a=p.parameters().param(idx(id));
            a->setValueNotifyingHost(a->convertTo0to1(value));m.refreshNow();
          };
          for(int j=0;j<length;j++){
            set(j?j-1:1);
            auto before=p.snapshotState(),after=before;after.params[id]=float(j);
            U1_REQUIRE(t->keyPressed(juce::KeyPress(j?juce::KeyPress::rightKey:juce::KeyPress::leftKey)));m.refreshNow();
            check(p.snapshotState()==after && t->shownBase()==j,paramSpec(id).stableId);
            U1_REQUIRE(p.undo());m.refreshNow();
            check(p.snapshotState()==before && t->shownBase()==before.params[id],paramSpec(id).stableId);
            if(length==8){
              auto pt=juce::Point<float>(c.getWidth()*((j%4)+.5f)/4,c.getHeight()*((j/4)+.5f)/2);
              auto now=juce::Time::getCurrentTime();
              auto e=juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&c,&c,now,pt,now,1,false);
              c.mouseDown(e);c.mouseUp(e);m.refreshNow();
              U1_REQUIRE(p.snapshotState()==after && p.undo());m.refreshNow();U1_REQUIRE(p.snapshotState()==before);
            }
            ++choices;
          }
          set(original);
        }
        U1_REQUIRE(page && count==(n<9?10:9));
        auto* bar=dynamic_cast<ui::TabStrip*>(page->findChildWithID("u1.mod.tabs"));
        U1_REQUIRE(bar && bar->count()==3 && bar->current()==(n<5?0:n<9?1:2));
        for(int i=0;i<3;i++){
          auto r=bar->tabBox(i);
          U1_REQUIRE(std::abs(r.getWidth()-float(bar->getWidth())/3)<.001f);
          U1_REQUIRE(page->getComponentAt(page->getLocalPoint(bar,r.getCentre()).roundToInt())==bar);
        }
        auto* tile=dynamic_cast<juce::Button*>(page->findChildWithID("u1.mod.tile."+juce::String(n)));
        U1_REQUIRE(tile && page->getComponentAt(tile->getBounds().getCentre())==tile);
        if(n>=12 && size.first==1440 && !inspector && zoom==100){
          for(int j=0;j<2;j++){
            const Id id=Id(idx(Id::Fol1Attack)+2*(n-12)+j);
            auto* param=p.parameters().param(idx(id));const auto saved=param->getValue();
            param->setValueNotifyingHost(.4f);m.refreshNow();
            auto before=p.snapshotState();
            // The two visible grips are in the lower corners of the left editor.
            auto start=juce::Point<float>(j?page->getWidth()*.5f-80.f:80.f,float(page->getHeight()-39));
            auto target=start.translated(0,-24);
            U1_REQUIRE(page->getComponentAt(start.roundToInt())==page);
            auto stamp=juce::Time::getCurrentTime();
            auto event=[&](juce::Point<float> pt,bool moved){
              return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,page,page,stamp,start,stamp,1,moved);
            };
            page->mouseDown(event(start,false));page->mouseDrag(event(target,true));page->mouseUp(event(target,true));m.refreshNow();
            auto after=before;
            after.params[id]=p.snapshotState().params[id];
            U1_REQUIRE(after.params[id]>before.params[id] && p.snapshotState()==after);
            U1_REQUIRE(p.undo());m.refreshNow();U1_REQUIRE(p.snapshotState()==before);
            param->setValueNotifyingHost(saved);m.refreshNow();
          }
        }
        ++cases;
      }
      U1_REQUIRE(ids.size()==99);
    }
  U1_REQUIRE(cases==360 && selectors.size()==39 && choices==159);
  tk::info("MODULATION 360 selections, 99 commandes et 15 losanges, 39 selecteurs, 159 positions et Undo, 32 cases SHAPE");
}

inline void processReadings() {
  ObservationChannel q;
  q.reserve();
  processpage::Capture capture;
  uint64_t date=0;
  for(int profile=1;profile<=3;++profile)for(int post:{0,1}){
    capture.select(q,profile);
    const auto request=q.command();
    U1_REQUIRE((request&255)==unsigned(profile));
    ChainFrame frame{};
    frame.layout.type={4,3,6};
    frame.layout.post=uint8_t(post);
    frame.layout.delay=post?std::array<uint16_t,4>{0,32,64,64}:std::array<uint16_t,4>{0,0,32,64};
    auto fill=[&](int count,float offset) {
      for(int i=0;i<count;++i) {
        for(int k=0;k<4;++k){
          const double value=(int(i)-frame.layout.delay[k])/4096.+k*.125+offset;
          frame.values[2*k]=value-.125;
          frame.values[2*k+1]=value+.125;
        }
        q.deposit(frame,date++,request,48000,1);
      }
    };
    auto read=[&] {
      capture.next=0;
      return capture.update(q,frame.layout,true,256,1);
    };
    fill(512,0);
    U1_REQUIRE(!read() && !capture.available);
    fill(576,0);
    U1_REQUIRE(read() && capture.available && !q.front());
    for(int k=0;k<4;++k)for(int i=0;i<512;++i)
      U1_REQUIRE(capture.shown[k][i]==i/4096.f+k*.125f);
    fill(576,1.f/256);
    U1_REQUIRE(!read() && capture.available);
    fill(576,1.f/64);
    U1_REQUIRE(read() && capture.available);
    frame.layout.type[0]=1;
    U1_REQUIRE(read() && !capture.available);
    fill(576,0);
    U1_REQUIRE(read() && capture.available);
    q.beginGeneration();
    fill(64,0);
    U1_REQUIRE(read() && !capture.available && q.command()==request);
    capture.select(q,0);
    U1_REQUIRE(!(q.command()&255) && !q.front() && !capture.available);
  }
  tk::info("PROCESS P3, WT FM GLOBAL, PRE et POST, 12288 points alignes, seuil en pixels et arret");
}

inline void processNavigation() {
  Fixture f;
  auto& m=f.m;
  History history{*f.p};
  visit(m,3,0);
  juce::Component* area=nullptr;
  for(auto* q:m.visibleControls()) {
    auto* a=q->asComponent().getParentComponent();
    if(a && a->getComponentID()=="u1.process")area=a;
  }
  U1_REQUIRE(area);
  auto* tabs=dynamic_cast<ui::TabStrip*>(area->findChildWithID("u1.process.tabs"));
  auto* views=dynamic_cast<ui::TabStrip*>(area->findChildWithID("u1.process.views"));
  U1_REQUIRE(tabs && !views && tabs->count()==4);
  const char* keys[]={"wt","fm","global","full"};
  auto click=[&](ui::TabStrip& bar,int i) {
    auto r=bar.tabBox(i);
    const auto pt=r.getCentre();
    auto now=juce::Time::getCurrentTime();
    U1_REQUIRE(bar.isShowing() && std::abs(r.getWidth()-float(bar.getWidth())/bar.count())<.001f);
    U1_REQUIRE(area->getComponentAt(area->getLocalPoint(&bar,pt).roundToInt())==&bar);
    auto e=juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&bar,&bar,now,pt,now,1,false);
    bar.mouseDown(e);bar.mouseUp(e);m.refreshNow();
    U1_REQUIRE(bar.current()==i);
    for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}){
      ui::help::Spot spot;
      U1_REQUIRE(bar.helpAt(pt.roundToInt(),lang,spot) && spot.ref=="ui.u1.process."+juce::String(keys[i]));
      U1_REQUIRE(ui::help::compose(spot,lang).isNotEmpty());
    }
    U1_REQUIRE(bar.keyPressed(juce::KeyPress(juce::KeyPress::rightKey)) && bar.current()==(i+1)%bar.count());
    U1_REQUIRE(bar.keyPressed(juce::KeyPress(juce::KeyPress::leftKey)) && bar.current()==i);
    history.check();
  };
  for(int zoom:{75,100,125,150})for(bool inspector:{false,true}){
    m.setInspectorOpen(inspector);m.setZoomPercent(zoom);m.refreshLayout();
    for(int chain=0;chain<3;++chain) {
      click(*tabs,chain);
      click(*tabs,3);
      juce::Button* open=nullptr;
      for(auto* c:area->getChildren()) if(c->isShowing())
        if(auto* b=dynamic_cast<juce::Button*>(c->findChildWithID("u1.process.open."+juce::String(chain))))open=b;
      U1_REQUIRE(open && open->isShowing() && open->onClick);
      U1_REQUIRE(area->getComponentAt(area->getLocalPoint(open,open->getLocalBounds().getCentre()))==open);
      open->onClick();m.refreshNow();
      U1_REQUIRE(tabs->current()==chain && !area->findChildWithID("u1.process.views"));
      history.check();
    }
  }
  tk::info("PROCESS 8 configurations, 48 clics et 96 fleches, 24 retours FULL CHAIN sans ecriture");
}

inline void processControls() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  const Id types[]={Id::FltWtType,Id::DstWt1Type,Id::DstWt2Type,Id::FltFmType,Id::DstFm1Type,
                    Id::DstFm2Type,Id::FltGlType,Id::DstGl1Type,Id::DstGl2Type};
  auto set=[&](Id id,int value){
    auto* a=p.parameters().param(idx(id));
    a->setValueNotifyingHost(a->convertTo0to1(float(value)));
    m.refreshNow();
  };
  for(auto id:types)set(id,0);
  std::set<int> selectors;
  int choices=0, cases=0;
  for(auto size:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for(bool inspector:{false,true})for(int zoom:{100,150,75,125}){
      m.setSize(size.first,size.second);
      m.setInspectorOpen(inspector);m.setZoomPercent(zoom);
      std::set<int> ids,unified;
      for(int n=0;n<9;++n){
        visit(m,3,n);
        const auto type=types[n];
        for(int v=0;v<(n%3?9:6);++v) {
          set(type,v);
          m.refreshLayout();m.refreshNow();
          if(size.first==1440 && zoom==100 && !inspector)
            U1_REQUIRE(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally());
          ++cases;
          std::vector<juce::Rectangle<int>> boxes;
          std::vector<Id> tracks;
          for(auto* q:m.visibleControls()){
            auto& c=q->asComponent();
            auto* a=c.getParentComponent();
            if(!a || a->getComponentID()!="u1.process")continue;
            const auto id=q->boundId();
            const auto box=c.getBounds();
            auto expect=[&](bool ok,const char* why){
              if(!ok)tk::info("PROCESS %s %s type %d sous-vue %d, page %dx%d zoom %d Inspector %d, cadre %s",
                paramSpec(id).stableId,why,v,n,a->getWidth(),a->getHeight(),zoom,int(inspector),box.toString().toRawUTF8());
              check(ok,paramSpec(id).stableId);
            };
            expect(!box.isEmpty() && a->getLocalBounds().contains(box),"bounds");
            for(auto other:boxes)expect(!other.intersects(box),"overlap");
            boxes.push_back(box);
            ids.insert(idx(id));
            expect(q->textFits() && q->labelShown().isNotEmpty(),"text");
            expect(a->getComponentAt(box.getCentre())==&c,"hit");
            for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}){
              ui::help::Spot spot;
              expect(ui::help::spotFor(m.context(),c,c.getLocalBounds().getCentre(),lang,spot) &&
                     spot.ref==paramSpec(id).stableId && ui::help::compose(spot,lang).isNotEmpty(),"help");
            }
            ui::help::Spot region;
            auto* provider=dynamic_cast<ui::help::Provider*>(a);
            expect(provider && provider->helpAt(box.getCentre(),ui::help::Lang::En,region),"frame");
            if(id==Id::OutLimiter || id==Id::OutCeiling) expect(region.ref=="ui.u1.process.actions","output");
            else {
              expect(region.ref=="ui.u1.process.module","module");
              unified.insert(idx(id));
            }
            if(dynamic_cast<ui::SynapticTrack*>(&c) && selectors.insert(idx(id)).second)tracks.push_back(id);
          }
          static constexpr int filter[]={0,12,13,15,17,12},dest[]={0,8,7,10,8,9,11,9,10};
          U1_REQUIRE(int(boxes.size())==3+(n>=6?2:0)+(n%3?dest[v]:filter[v]));
          std::stable_partition(tracks.begin(),tracks.end(),[&](Id id){return id!=type;});
          for(auto id:tracks) {
            auto* t=[&]()->ui::SynapticTrack*{
              for(auto* q:m.visibleControls())if(q->boundId()==id)return dynamic_cast<ui::SynapticTrack*>(&q->asComponent());
              return nullptr;
            }();
            const int count=paramSpec(id).type==ParamType::Bool?2:choiceCount(id);
            U1_REQUIRE(t && t->count()==count && count>=2);
            const juce::String key(paramSpec(id).stableId);
            const bool typeMenu=key.endsWith(".type");
            const bool newMenu=typeMenu || key.endsWith(".modal") || key.endsWith(".d2.fb_mode");
            if(newMenu) U1_REQUIRE(!t->isDetent() && !t->segmented());
            const auto orig=int(t->shownBase());
            for(int j=0;j<count;++j) {
              set(id,j?j-1:1);
              auto before=p.snapshotState(),after=before;after.params[id]=float(j);
              U1_REQUIRE(t->keyPressed(juce::KeyPress(j?juce::KeyPress::rightKey:juce::KeyPress::leftKey)));
              m.refreshNow();
              check(p.snapshotState()==after && t->shownBase()==j,paramSpec(id).stableId);
              U1_REQUIRE(p.undo());m.refreshNow();
              check(p.snapshotState()==before && t->shownBase()==before.params[id],paramSpec(id).stableId);
              if(newMenu) {
                juce::String expected(choiceLabel(id,j));
                if(typeMenu)expected=j?expected.fromFirstOccurrenceOf(" ",false,false):juce::String("OFF");
                U1_REQUIRE(t->optionsShown()[j]==expected && expected.isNotEmpty());
                t->chooseFromList(j+1);m.refreshNow();
                check(p.snapshotState()==after && t->shownLabel()==expected,paramSpec(id).stableId);
                U1_REQUIRE(p.undo());m.refreshNow();
                U1_REQUIRE(p.snapshotState()==before);
              }
              ++choices;
            }
            set(id,orig);
          }
        }
        set(type,0);
      }
      for (int j=782;j<788;++j) U1_REQUIRE(ids.count(j)==1 && unified.count(j)==1);
      U1_REQUIRE(ids.size()==425+6 && unified.size()==423+6);
      // V5 at maximum density and fully folded. One widget per parameter,
      // including common settings, with no control over either scope or title.
      for(int ch=0;ch<3;++ch)for(bool active:{true,false}) {
        for(int k=0;k<3;++k)set(types[3*ch+k],active?(k==0?4:k==1?6:3):0);
        const auto pos=Id(idx(types[3*ch])+int(FltOff::Pos));
        set(pos,0);
        visit(m,3,3*ch);m.refreshNow();
        std::vector<juce::Rectangle<int>> boxes;
        std::array<int,3> tops{};
        juce::Component* area=nullptr;
        for(auto* q:m.visibleControls()) {
          auto& c=q->asComponent();
          if(!c.getParentComponent() || c.getParentComponent()->getComponentID()!="u1.process")continue;
          area=c.getParentComponent();
          for(int k=0;k<3;++k)if(q->boundId()==types[3*ch+k])tops[k]=c.getY()-5;
        }
        U1_REQUIRE(area && tops[0]>0 && tops[1]>tops[0] && tops[2]>tops[1]);
        const int pitch=tops[1]-tops[0];
        U1_REQUIRE(tops[2]-tops[1]==pitch && (active?pitch>=194:pitch==80));
        const bool ref=size.first==1440 && zoom==100 && !inspector;
        if(ref)U1_REQUIRE(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally() && pitch==(active?194:80));
        for(auto* q:m.visibleControls()) {
          auto& c=q->asComponent();
          if(c.getParentComponent()!=area)continue;
          const auto r=c.getBounds();
          const auto id=q->boundId();
          U1_REQUIRE(!r.isEmpty() && area->getLocalBounds().contains(r) && q->textFits());
          U1_REQUIRE(area->getComponentAt(r.getCentre())==&c);
          for(auto other:boxes)U1_REQUIRE(!other.intersects(r));
          boxes.push_back(r);
          if(id==Id::OutLimiter || id==Id::OutCeiling)continue;
          const int k=int(c.getProperties()["processSlot"])-3*ch;
          U1_REQUIRE(k>=0 && k<3);
          const int bottom=tops[k]+pitch-18;
          if(ref && active && id==Id::FltGlArm)
            tk::info("V5 ARM [%d,%d) bord %d marge %d px, ecran a %d px",r.getY(),r.getBottom(),bottom,bottom-r.getBottom(),area->getWidth()-184-r.getRight());
          check(r.getY()>=tops[k] && r.getBottom()<=bottom,paramSpec(id).stableId);
          if(active) {
            const juce::Rectangle<int> scope(area->getWidth()-184,tops[k]+(pitch-18)/2-52,156,104);
            U1_REQUIRE(!r.intersects(scope));
            ui::help::Spot spot;
            U1_REQUIRE(dynamic_cast<ui::help::Provider&>(*area).helpAt(scope.getCentre(),ui::help::Lang::En,spot) &&
                       spot.ref=="ui.u1.process.wave");
          }
        }
        U1_REQUIRE(int(boxes.size())==3+(ch==2?2:0)+(active?38:0));
      }
    }
  U1_REQUIRE(cases==24*72 && selectors.size()==100 && choices==296+3);
  tk::info("PROCESS 24 x 72 etats, 431 commandes dont 429 dans les modules, 100 selecteurs, 299 positions clavier et annulations");
}

inline void processArms() {
  Fixture f;
  auto& m=f.m;
  auto& p=*f.p;
  auto state=p.snapshotState();
  const Id types[]={Id::FltWtType,Id::DstWt1Type,Id::DstWt2Type,Id::FltFmType,Id::DstFm1Type,
                    Id::DstFm2Type,Id::FltGlType,Id::DstGl1Type,Id::DstGl2Type};
  for(int n=0;n<9;n++)state.params[types[n]]=n%3?6.f:4.f;
  U1_REQUIRE(p.applyState(state));
  juce::AudioBuffer<float> audio(2,256);
  juce::MidiBuffer midi;
  auto block=[&](bool permit){
    midi.clear();audio.clear();p.processBlock(audio,midi);m.refreshNow();
    U1_REQUIRE(p.autonomyAuthorized()==permit);
    U1_REQUIRE(p.telemetry().autonomyLatched.load()!=permit);
    if(permit)U1_REQUIRE(p.telemetry().autonomySource.load()==int(AuthSource::Explicit));
  };
  auto revoke=[&]{p.requestPanic();block(false);};
  std::set<int> seen;
  for(int n=0;n<9;n++) {
    visit(m,3,n);m.refreshNow();
    ui::SynapticTrack* t=nullptr;
    auto id=Id(idx(types[n])+(n%3?int(DstOff::Arm):int(FltOff::Arm)));
    for(auto* q:m.visibleControls())if(q->boundId()==id)t=dynamic_cast<ui::SynapticTrack*>(&q->asComponent());
    check(t && t->isDetent() && t->count()==2 && t->isShowing(),paramSpec(id).stableId);
    U1_REQUIRE(t->optionsShown()[0]=="OFF" && t->optionsShown()[1]=="ON");
    seen.insert(idx(id));
    const auto now=juce::Time::getCurrentTime();
    auto evt=[&](int dy){
      juce::Point<float> pt(20,40);
      return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt.translated(0,float(dy)),
        juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,t,t,now,pt,now,1,dy!=0);
    };
    revoke();
    auto* param=p.parameters().param(idx(id));
    for(float v:{0.f,1.f,0.f}){param->setValueNotifyingHost(v);block(false);U1_REQUIRE(t->shownBase()==v);}
    t->chooseFromList(0);block(false);
    t->mouseDown(evt(0));t->mouseDrag(evt(-18));block(false);U1_REQUIRE(t->shownBase()==1);
    t->mouseDrag(evt(0));t->mouseUp(evt(0));block(false);U1_REQUIRE(t->shownBase()==0);
    t->mouseDown(evt(0));t->mouseDrag(evt(-18));block(false);
    visit(m,3,9);t->mouseUp(evt(-18));block(false);
    visit(m,3,n);t->chooseFromList(1);block(false);
    t->mouseDown(evt(0));t->mouseDrag(evt(-18));block(false);t->mouseUp(evt(-18));block(true);
    revoke();t->mouseUp(evt(-18));block(false);t->chooseFromList(2);block(false);
    U1_REQUIRE(t->keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));block(false);
    t->chooseFromList(1);block(false);U1_REQUIRE(t->shownBase()==0);
    t->chooseFromList(2);block(true);revoke();
    U1_REQUIRE(p.undo());block(false);U1_REQUIRE(t->shownBase()==0);
    U1_REQUIRE(p.redo());block(false);U1_REQUIRE(t->shownBase()==1);
    U1_REQUIRE(t->keyPressed(juce::KeyPress(juce::KeyPress::leftKey)));block(false);
    U1_REQUIRE(t->keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));block(true);
    revoke();
    U1_REQUIRE(t->keyPressed(juce::KeyPress(juce::KeyPress::leftKey)));block(false);
    p.requestPanic();t->chooseFromList(2);block(false);
    t->chooseFromList(1);block(false);
  }
  U1_REQUIRE(seen.size()==9);
  tk::info("PROCESS ARM : neuf commandes, rotation, interruption, liste, clavier, hote, Undo/Redo et priorite PANIC");
}

inline void fmLayout(){panelLayout(false);}
inline void crossLayout(){panelLayout(true);}
inline void checkFmSelectors(){fmSelectors();}
inline void crossSelectors(){fmSelectors(true);}
inline void crossNavigation(){navigation(false,true);}
inline void crossCost(){cost(false,true);}
inline void wtCost(){ cost(); }
inline void fmCost(){ cost(true); }

using ui::UiContext;
#define SBD_U1_MATRIX_PREVIEW
#include "ui/u1/Displays.inc"
#undef SBD_U1_MATRIX_PREVIEW

inline ui::MatrixPage& matrixOpen(Fixture& f) {
  visit(f.m,5,1);
  f.m.refreshNow();
  ui::MatrixPage* page=nullptr;
  const auto find=[&](auto&& self,juce::Component& c)->void{
    if(!c.isShowing())return;
    if(auto* x=dynamic_cast<ui::MatrixPage*>(&c))page=x;
    for(auto* child:c.getChildren())self(self,*child);
  };
  find(find,*f.m.currentView());
  U1_REQUIRE(page&&page->effectView()==1);
  return *page;
}
inline void matrixChecks(){
  using Net=sbd::r2::net::MatrixLayout;
  using K=juce::KeyPress;
  Fixture f;
  auto& p=*f.p;
  auto& m=f.m;
  auto& page=matrixOpen(f);
  auto& net=page.network();
  auto s=song();
  s.mod={};
  auto load=[&]{
    U1_REQUIRE(p.applyState(s));m.refreshLayout();for(int j=0;j<3;j++)m.refreshNow();
    U1_REQUIRE(page.context().mod==s.mod);
    U1_REQUIRE(page.rowCount()==int(s.mod.routes.size()));
  };
  auto click=[&](juce::Rectangle<int> r){
    U1_REQUIRE(!r.isEmpty()&&net.getLocalBounds().contains(r));
    auto pt=r.getCentre().toFloat();
    auto stamp=juce::Time::getCurrentTime();
    auto e=juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pt,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&net,&net,stamp,pt,stamp,1,false);
    net.mouseDown(e);net.mouseUp(e);
  };
  load();
  const auto cable=[&](ModSource src,Id dest){page.connectCable(src,Net::domainOf(dest),dest);m.refreshNow();};
  for(auto src:{ModSource::Follower1,ModSource::Follower2,ModSource::Follower3})cable(src,Id::WtX);
  cable(ModSource::Macro1,Id::Macro1);
  page.connectCable(ModSource::Velocity,1,Id::WtX);
  U1_REQUIRE(p.currentMod().routes.empty());
  cable(ModSource::Velocity,Id::WtX);
  auto single=p.currentMod();
  U1_REQUIRE(single.routes.size()==1&&single.routes[0].depth==.25f);
  page.selectLink(0);cable(ModSource::Velocity,Id::WtX);
  U1_REQUIRE(p.currentMod()==single&&page.selectedLink()==single.routes[0].id);
  U1_REQUIRE(p.undo());m.refreshNow();U1_REQUIRE(p.currentMod().routes.empty());
  std::array<std::vector<Id>,7> domains;
  for(int i=0;i<782;i++)if(paramModulatable(Id(i))&&!(i>=idx(Id::Macro1)&&i<=idx(Id::Macro4)))
    domains.at(Net::domainOf(Id(i))).push_back(Id(i));
  for(auto& d:domains)U1_REQUIRE(d.size()>=2);
  for(int n=1;n<=64;n++){
    int g=n<=14?(n-1)%7:1;
    U1_REQUIRE(!domains[g].empty());
    ModRoute r;r.source=ModSource(1+(n-1)%37);r.depth=.25f;
    r.dest=domains[g].back();domains[g].pop_back();
    U1_REQUIRE(modAdd(s.mod,r).ok);load();
    U1_REQUIRE(int(net.scene().links.size())==n);
    auto id=page.rowId(n-1);
    page.selectLink(id);
    U1_REQUIRE(id==s.mod.routes.back().id&&page.selectedLink()==id&&page.rowVisible(n-1));
    U1_REQUIRE(page.badgeClear(id)&&!page.targetBounds(r.dest).isEmpty());
    if(n<=6)for(int j=0;j<n;j++){
      auto b=page.badgeBounds(page.rowId(j));
      for(int i=0;i<j;i++)U1_REQUIRE(!b.intersects(page.badgeBounds(page.rowId(i))));
      click(b);U1_REQUIRE(page.selectedLink()==page.rowId(j));
    }
  }
  cable(ModSource::Pressure,Id::WtX);
  U1_REQUIRE(p.currentMod()==s.mod);
  for(int i=1;i<=37;i++)U1_REQUIRE(!page.sourceBounds(ModSource(i)).isEmpty());
  page.selectLink(page.rowId(37));click(page.sourceBounds(ModSource::Velocity));
  U1_REQUIRE(page.selectedLink()==page.rowId(37));
  page.selectLink(page.rowId(1));click(page.sourceBounds(ModSource::Velocity));
  U1_REQUIRE(page.selectedLink()==page.rowId(0));
  const auto visible=[&](int domain){
    int n=0;
    for(const auto& r:s.mod.routes)if(Net::domainOf(r.dest)==domain&&!page.targetBounds(r.dest).isEmpty())++n;
    return n;
  };
  for(int d=0;d<7;d++)U1_REQUIRE(visible(d)>=2);
  int folded=visible(1);
  click(page.moreBounds(1));U1_REQUIRE(visible(1)>folded);
  for(int keep:{1,63}){
    page.selectLink(page.rowId(keep));
    std::set<int> seen;
    auto scan=[&]{
      U1_REQUIRE(!page.targetBounds(s.mod.routes[keep].dest).isEmpty());
      for(const auto& r:s.mod.routes)if(Net::domainOf(r.dest)==1&&!page.targetBounds(r.dest).isEmpty())seen.insert(idx(r.dest));
    };
    scan();
    for(int count=0;count<64;count++){
      auto pt=page.moreBounds(1).getCentre().toFloat();
      auto stamp=juce::Time::getCurrentTime();
      juce::MouseEvent e(juce::Desktop::getInstance().getMainMouseSource(),pt,{},0,0,0,0,0,&net,&net,stamp,pt,stamp,1,false);
      juce::MouseWheelDetails wheel{};
      wheel.deltaY=keep==1?-1.f:1.f;
      net.mouseWheelMove(e,wheel);scan();
    }
    check(seen.size()==52,("FM scroll "+std::to_string(seen.size())+"/52, row "+std::to_string(keep+1)).c_str());
    U1_REQUIRE(page.selectedLink()==page.rowId(keep)&&p.currentMod()==s.mod);
  }
  for(int j=0;j<64;j++){
    page.selectLink(page.rowId(j));
    click(page.targetBounds(s.mod.routes[j].dest));
    U1_REQUIRE(page.selectedLink()==page.rowId(j)&&page.rowVisible(j));
  }
  click(page.moreBounds(1));U1_REQUIRE(visible(1)==folded);
  for(auto* c:page.getChildren())if(c->getTitle()=="Network and list"){
    U1_REQUIRE(c->getWantsKeyboardFocus()&&c->keyPressed(K(K::upKey)));
    U1_REQUIRE(page.networkLift()==24&&c->keyPressed(K(K::downKey)));
  }
  U1_REQUIRE(page.networkLift()==0&&page.rowVisible(58));
  for(int lift:{0,125,9999}){
    page.setNetworkLift(lift);
    U1_REQUIRE(net.getWidth()>=240&&net.getHeight()>=180&&page.rowVisible(63));
    if(lift==9999)U1_REQUIRE(net.getHeight()==180);
    U1_REQUIRE(page.badgeClear(page.rowId(63)));
  }
  page.setNetworkLift(0);
  for(int i=40;i<64;i++)s.mod.routes[i].dest=s.mod.routes[i-25].dest;
  load();
  std::set<int> unique;
  for(const auto& link:s.mod.routes)unique.insert(idx(link.dest));
  U1_REQUIRE(page.rowCount()==64&&unique.size()==40);
  page.selectLink(page.rowId(40));click(page.targetBounds(s.mod.routes[40].dest));
  U1_REQUIRE(page.selectedLink()==page.rowId(40));
  page.selectLink(page.rowId(38));click(page.targetBounds(s.mod.routes[38].dest));
  U1_REQUIRE(page.selectedLink()==page.rowId(38)&&p.currentMod()==s.mod);
  page.selectLink(page.rowId(0));click(page.targetBounds(s.mod.routes[1].dest));
  U1_REQUIRE(page.selectedLink()==page.rowId(1)&&p.currentMod()==s.mod);
  s.mod={};
  ModRoute r;r.source=ModSource::Velocity;r.dest=Id::WtX;r.via=ModSource::Macro1;
  r.depth=.25f;r.smoothMs=17;r.viaAmount=.17f;
  U1_REQUIRE(modAdd(s.mod,r).ok);load();page.selectLink(page.rowId(0));
  auto key=[&](int k,int code=K::returnKey){
    auto* a=page.findChildWithID("mx."+juce::String(k));
    U1_REQUIRE(a&&a->isShowing()&&a->isEnabled()&&a->keyPressed(K(code)));
    m.refreshNow();
  };
  auto undo=[&](const ModMatrixState& before){
    U1_REQUIRE(p.undo());for(int j=0;j<3;j++)m.refreshNow();
    U1_REQUIRE(p.currentMod()==before&&page.context().mod==before);
    page.selectLink(page.rowId(0));
  };
  key(11);U1_REQUIRE(page.effectView()==0);key(12);
  U1_REQUIRE(page.effectView()==1&&p.currentMod()==s.mod);
  for(int k:{2,3,6,10}){
    key(k);auto q=p.currentMod().routes.at(0);
    U1_REQUIRE(k==2?!q.enabled:k==3?q.locked:k==6?q.invert!=r.invert||q.polarity!=r.polarity||q.offset!=r.offset:q.rate==ModRate::Audio);
    undo(s.mod);
  }
  for(int j=1;j<=7;j++){
    auto before=p.currentMod();
    key(13+j%7);U1_REQUIRE(int(p.currentMod().routes.at(0).curve)==j%7);
    undo(before);
    key(13+j%7);
  }
  for(int k:{8,9}){
    for(float value:k==8?std::vector<float>{.25f,.5f,.75f,1.f}:std::vector<float>{5,0,5,20,50,200}){
      auto before=p.currentMod();
      int code=value>(k==8?before.routes[0].viaAmount:before.routes[0].smoothMs)?K::rightKey:K::leftKey;
      key(k,code);
      auto after=before;
      if(k==8)after.routes[0].viaAmount=value;else after.routes[0].smoothMs=value;
      U1_REQUIRE(p.currentMod()==after);
      undo(before);key(k,code);
    }
  }
}

inline void matrixReadings(){
  Fixture f;
  auto& page=matrixOpen(f);
  auto s=song();s.mod={};
  s.params[Id::WtLevel]=.35f;
  ModRoute r;r.source=ModSource::Expression;r.depth=.95f;r.via=ModSource::Macro1;
  r.rate=ModRate::Audio;r.smoothMs=20;r.dest=Id::WtLevel;
  U1_REQUIRE(modAdd(s.mod,r).ok);
  r.source=ModSource::Macro2;r.via=ModSource::None;r.depth=.5f;
  s.params[Id::Macro2]=.6f;
  U1_REQUIRE(modAdd(s.mod,r).ok);
  for(int i=0;i<kNumParams&&s.mod.routes.size()<17;i++){
    if(!paramModulatable(Id(i))||Id(i)==Id::WtLevel||!(paramSpec(i).rates&kRateAudio))continue;
    r.source=s.mod.routes.size()==16?ModSource::TensorA:ModSource::EnvWt;
    r.dest=Id(i);r.depth=.1f;
    U1_REQUIRE(modAdd(s.mod,r).ok);
  }
  auto status=modRouteStatus(s.mod);
  U1_REQUIRE(status.size()==17&&status.back()==ModInactive::AudioRateBudget);
  U1_REQUIRE(std::count(status.begin(),status.end(),ModInactive::Active)==16);
  U1_REQUIRE(f.p->applyState(s));for(int j=0;j<3;j++)f.m.refreshNow();
  U1_REQUIRE(page.context().mod==s.mod);
  auto before=f.p->snapshotState();
  U1_REQUIRE(page.rowCount()==17);
  page.selectLink(page.rowId(16));auto msg=page.inactiveReason();
  U1_REQUIRE(msg.startsWith("Link 17 inactive")&&msg.contains("16"));
  juce::TextEditor* search=nullptr;
  for(auto* c:page.getChildren())if(auto* e=dynamic_cast<juce::TextEditor*>(c))search=e;
  U1_REQUIRE(search);
  auto filter=[&](juce::String text){
    search->setText(text,false);search->onTextChange();f.m.refreshNow();
  };
  filter("TENSOR");
  U1_REQUIRE(page.rowCount()==1&&page.selectedLink()==s.mod.routes[16].id&&page.inactiveReason()==msg);
  filter("");page.selectLink(page.rowId(0));
  U1_REQUIRE(page.inactiveReason().isEmpty());
  page.showEffect(0);page.refresh();
  page.selectLink(page.rowId(2));page.refresh();
  U1_REQUIRE(page.previewId()==0);
  for(int j=0;j<1000&&!page.previewId();j++){
    juce::Thread::sleep(10);page.refresh();
  }
  U1_REQUIRE(page.previewId()==page.rowId(2));
  page.showEffect(1);U1_REQUIRE(!page.previewId()&&f.p->snapshotState()==before);
  std::atomic<unsigned> request{1};
  MatrixPreview::Result a,b;
  U1_REQUIRE(MatrixPreview::blocks*MatrixPreview::frames==48000*4);
  U1_REQUIRE(!MatrixPreview::render(s,1,a,request,2));
  U1_REQUIRE(MatrixPreview::render(s,1,a,request,1));
  U1_REQUIRE(a.id==1&&a.dest==Id::WtLevel&&a.effect!=a.base);
  U1_REQUIRE(a.effect.back()>=.999f&&a.effect.back()<=1.f&&a.base.back()>s.params[Id::WtLevel]);
  auto without=s;without.mod.routes.erase(without.mod.routes.begin());
  U1_REQUIRE(MatrixPreview::render(without,2,b,request,1));
  U1_REQUIRE(a.base==b.effect);
  U1_REQUIRE(MatrixPreview::render(s,17,b,request,1)&&b.effect==b.base);
  U1_REQUIRE(MatrixPreview::render(without,17,b,request,1));
  without.params[Id::TensorEnabled]=0;
  U1_REQUIRE(MatrixPreview::render(without,17,b,request,1)&&b.effect==b.base);
}

inline juce::MouseEvent motion(juce::Component& c,juce::Point<float> pt,juce::Point<float> origin,bool shift=false){
  const auto t=juce::Time::getCurrentTime();
  return {juce::Desktop::getInstance().getMainMouseSource(),pt,juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier|(shift?juce::ModifierKeys::shiftModifier:0)),0,0,0,0,0,&c,&c,t,origin,t,1,pt!=origin};
}
inline void matrixDrags(){
  Fixture f;
  auto& page=matrixOpen(f);
  auto& p=*f.p;
  auto s=song();s.mod={};
  ModRoute r;r.source=ModSource::Lfo1;r.dest=Id::Op1Pan;r.depth=-1;r.via=ModSource::Macro1;
  r.viaAmount=.17f;r.smoothMs=17;
  U1_REQUIRE(modAdd(s.mod,r).ok);
  auto tick=[&]{for(int j=0;j<3;j++)f.m.refreshNow();};
  U1_REQUIRE(p.applyState(s));tick();page.selectLink(1);
  auto dial=[&](int n)->juce::Component&{
    auto* c=page.findChildWithID("mx."+juce::String(n));U1_REQUIRE(c);return *c;
  };
  auto& list=page.tableComponent();
  auto& net=page.network();
  using Pt=juce::Point<float>;
  for(int n=0;n<3;n++){
    auto& c=n==0?dial(5):n==1?list:static_cast<juce::Component&>(net);
    Pt pt=(n==0?c.getLocalBounds():n==1?page.cellBounds(0,2):page.badgeBounds(1)).getCentre().toFloat();
    auto at=[&](int d,bool shift=false){return motion(c,pt+(n?Pt(d,0):Pt(0,-d)),pt,shift);};
    c.mouseDown(at(0));
    U1_REQUIRE(!p.canUndo());
    float previous=-1;
    for(int d=1;d<=250;d++){
      c.mouseDrag(at(d));
      if(d%5==0)tick();
      auto value=p.currentMod().routes.at(0).depth;
      U1_REQUIRE(value>previous&&std::abs(value-(-1.+2.*d/250.))<1.e-6&&!p.canUndo());
      U1_REQUIRE(page.context().mod==p.currentMod()&&page.selectedLink()==1);
      U1_REQUIRE(page.cell(0,2)==dial(5).getDescription()&&!page.badgeBounds(1).isEmpty());
      previous=value;
    }
    c.mouseUp(at(250));tick();
    U1_REQUIRE(previous==1.f&&p.undo());tick();U1_REQUIRE(!p.canUndo()&&p.currentMod()==s.mod);
    page.selectLink(1);
    c.mouseDown(at(0,true));c.mouseDrag(at(125,true));c.mouseUp(at(125,true));
    U1_REQUIRE(std::abs(p.currentMod().routes[0].depth+1.-ui::tok::fineFactor)<1.e-6);
    U1_REQUIRE(p.undo());tick();page.selectLink(1);
    c.mouseDoubleClick(at(0));tick();
    U1_REQUIRE(p.currentMod().routes[0].depth==0.f&&p.undo());tick();
    U1_REQUIRE(!p.canUndo()&&p.currentMod()==s.mod);
    page.selectLink(1);
  }
  for(int n:{8,9}){
    auto& c=dial(n);
    auto pt=c.getLocalBounds().getCentre().toFloat();
    auto at=[&](int d){return motion(c,pt.translated(0,-18*d),pt);};
    for(int dir:{-1,1}){
      c.mouseDown(at(0));
      for(int d=1;d<=4;d++){
        c.mouseDrag(at(d*dir));tick();
        auto q=p.currentMod().routes.at(0);
        const float up[]={20,50,200,200},down[]={5,0,0,0};
        U1_REQUIRE(n==8?q.viaAmount==(dir<0?.17f:d*.25f):q.smoothMs==(dir<0?down:up)[d-1]);
        U1_REQUIRE(!p.canUndo());
      }
      c.mouseUp(at(4*dir));
      if(n!=8||dir>0)U1_REQUIRE(p.undo());
      tick();U1_REQUIRE(!p.canUndo()&&p.currentMod()==s.mod);page.selectLink(1);
    }
    c.mouseDown(at(0));c.mouseUp(at(0));
    U1_REQUIRE(juce::PopupMenu::dismissAllActiveMenus());
    U1_REQUIRE(p.currentMod()==s.mod&&!p.canUndo());
  }
  for(auto* c:{&list,&dial(5)}){
    const auto pt=page.cellBounds(0,2).getCentre().toFloat();
    list.mouseDown(motion(list,pt,pt));list.mouseUp(motion(list,pt,pt));
    U1_REQUIRE(c->keyPressed(juce::KeyPress(juce::KeyPress::returnKey)));
    juce::TextEditor* entry=nullptr;
    for(auto* child:list.getChildren())if(auto* e=dynamic_cast<juce::TextEditor*>(child))entry=e;
    U1_REQUIRE(entry&&entry->isShowing());
    entry->setText("37",false);
    auto commit=entry->onReturnKey;
    U1_REQUIRE(bool(commit));commit();tick();
    U1_REQUIRE(p.currentMod().routes.at(0).depth==.37f&&p.undo());tick();
    U1_REQUIRE(p.currentMod()==s.mod&&!p.canUndo());
    page.selectLink(1);
    U1_REQUIRE(c->keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));tick();
    U1_REQUIRE(p.currentMod().routes.at(0).depth==-.99f&&p.undo());tick();
    U1_REQUIRE(p.currentMod()==s.mod&&!p.canUndo());
    page.selectLink(1);
  }
  s.mod.routes[0].via=ModSource::None;
  U1_REQUIRE(p.applyState(s));tick();page.selectLink(1);
  U1_REQUIRE(!dial(8).isEnabled());
}

inline void continuousDrags(){
  Fixture f;
  auto& p=*f.p;auto& m=f.m;
  auto s=p.snapshotState();s.mod={};
  RouteTable routes;
  for(int i=0;i<kMaxRoutes;i++){
    auto e=routeSlotInfo(i);
    U1_REQUIRE(routes.apply({RouteTable::Op::add(e.src,e.dst)}).ok);
    s.params[e.depthParam]=.25f;
  }
  s.routes=routes.routes();s.nextRouteId=routes.nextRouteId();
  for(auto id:{Id::Op1Enable,Id::Op2Enable,Id::Op3Enable,Id::Op4Enable,Id::CrossMaster,Id::CrossFwd,Id::CrossRev})s.params[id]=1;
  s.params[Id::CrossDir]=0;s.params[Id::CrossAudioMode]=2;
  U1_REQUIRE(p.applyState(s));
  auto refresh=[&]{for(int j=0;j<3;j++)m.refreshNow();};
  auto set=[&](Id id,int value){
    auto* a=p.parameters().param(idx(id));a->setValueNotifyingHost(a->convertTo0to1(float(value)));
  };
  const Id types[]={Id::FltWtType,Id::DstWt1Type,Id::DstWt2Type,Id::FltFmType,Id::DstFm1Type,
                    Id::DstFm2Type,Id::FltGlType,Id::DstGl1Type,Id::DstGl2Type};
  for(auto id:types)set(id,1);
  int failed=0;
  static_assert(ui::tok::dragPixelsFull==220.);
  for(int tab=0;tab<5;tab++){
    std::set<std::string> seen,tested;
    for(int sub=0;sub<pages[tab];sub++){
      visit(m,tab,sub);
      int variants=tab==3&&sub<9?(sub%3?8:5):1;
      for(int variant=1;variant<=variants;variant++){
        if(tab==3&&sub<9)set(types[sub],variant);
        m.refreshLayout();refresh();
        auto controls=m.visibleControls();
        for(auto* q:controls){
          auto* c=dynamic_cast<ui::ContinuousControl*>(&q->asComponent());
          if(!c||!m.currentView()->isParentOf(c)||!c->isShowing())continue;
          auto id=c->boundId();auto& spec=paramSpec(id);
          if(spec.type!=ParamType::Float)continue;
          std::string name=spec.stableId;
          if(c->getComponentID().startsWith("u1.cross.selected."))name+="@detail";
          seen.insert(name);
          if(tested.count(name)||!c->isValueEditable())continue;
          auto* a=p.parameters().param(idx(id));
          float save=a->getValue();a->setValueNotifyingHost(0.f);refresh();
          auto origin=c->knobBox().getCentre();
          auto at=[&](int d){return motion(*c,origin.translated(0,-d),origin);};
          U1_REQUIRE(c->form()==ui::Form::Rotary&&c->isValueEditable());
          auto before=p.snapshotState();
          float prev=a->getValue(),previousValue=p.parameters().base(idx(id));
          check(prev==0.f&&previousValue==spec.minValue&&!p.canUndo(),name.c_str());
          c->mouseDown(at(0));
          float needle=c->needleNorm();
          U1_REQUIRE(needle==0.f);
          int stalled=0,start=0,catchups=0,down=0,back=0,early=0,tooLarge=0,atPeak=0,flat=0;
          double peak=0.;
          for(int px=1;px<=220;px++){
            c->mouseDrag(at(px));
            if(px%44==0)refresh();
            const auto now=a->getValue(),value=p.parameters().base(idx(id));
            const double step=double(now)-prev;
            if(!(now>=prev))++down;
            if(!(value>=previousValue))++back;
            if(value==previousValue)++flat;
            if(p.canUndo())++early;
            if(step>2./220.)++catchups;
            if(now==0.f)++start;
            const auto next=c->needleNorm();
            if(!(next>needle))++stalled;
            if(double(next)-needle>2./220.)++tooLarge;
            needle=next;
            if(step>peak){peak=step;atPeak=px;}
            prev=now;previousValue=value;
          }
          c->mouseUp(at(220));
          const bool released=c->needleNorm()==a->convertTo0to1(p.parameters().base(idx(id)));
          refresh();
          const bool end=prev==1.f&&a->getValue()==1.f&&previousValue==spec.maxValue&&p.parameters().base(idx(id))==spec.maxValue;
          const bool undo=p.undo();
          refresh();
          const bool restored=undo&&!p.canUndo()&&p.snapshotState()==before;
          const bool ok=!down&&!back&&!stalled&&!tooLarge&&needle==1.f&&released&&!early&&end&&restored;
          tk::info("C1-PAS %d %s %s peak=%.10g px=%d repeats=%d exceeds=%d down=%d back=%d early=%d end=%d undo=%d catchups=%d start=%d stalled=%d released=%d",
            tab,name.c_str(),ok?"PASS":"FAIL",peak,atPeak,flat,tooLarge,down,back,early,int(end),int(restored),catchups,start,stalled,int(released));
          if(!ok)++failed;
          check(restored,name.c_str());
          a->setValueNotifyingHost(save);refresh();
          tested.insert(name);
        }
      }
    }
    for(auto& id:seen)if(!tested.count(id))tk::info("C1-ABSENT %d %s",tab,id.c_str());
    if(seen!=tested||tested.empty())++failed;
    static constexpr int expected[]={12,57,82,316,60};
    if(tab==3) for(int j=782;j<788;++j) U1_REQUIRE(tested.count(paramSpec(j).stableId)==1);
    U1_REQUIRE(int(tested.size())==expected[tab]+(tab==3?6:0));
    tk::info("C1-PAGE %d %d",tab,int(tested.size()));
  }
  check(!failed,("C1 courses en echec ou pages incompletes : "+std::to_string(failed)).c_str());
}

inline void silentHelp(){
  Fixture f;
  auto s=defaultState();
  s.routes.clear();
  for(auto id:{Id::Op1Mute,Id::Op2Mute,Id::Op3Mute,Id::Op4Mute})s.params[id]=1;
  U1_REQUIRE(f.p->applyState(s));
  for(int n:{0,1,16,17}){
    visit(f.m,n<2?2:1,n);f.m.refreshNow();
    auto& a=n<2?crossSurface(f.m):fmSurface(f.m);
    auto& help=dynamic_cast<ui::help::Provider&>(a);
    for(auto lang:{ui::help::Lang::Fr,ui::help::Lang::En}){
      auto phrase=juce::String::fromUTF8(lang==ui::help::Lang::Fr?"Pour l'entendre, sortez-le des coulisses dans PLAY & MIX ou reliez-le à un opérateur entendu dans NETWORK.":"To hear it, bring it on stage in PLAY & MIX or link it to a heard operator in NETWORK.");
      bool found=false;
      for(int y=4;y<a.getHeight()&&!found;y+=12)for(int x=4;x<a.getWidth()&&!found;x+=16){
        ui::help::Spot spot;
        if(help.helpAt({x,y},lang,spot)&&(n<2||spot.ref.startsWith("ui.u1.fm.silent.")))
          found=spot.states.contains(phrase)&&ui::help::compose(spot,lang).contains(phrase);
      }
      check(found,("aide FM/CROSS "+std::to_string(n)).c_str());
    }
  }
}

inline void verify() {
  const auto exercise=[](void (*fn)()) {
    try { fn(); return std::string{}; }
    catch (const std::exception& e) { return std::string(e.what()); }
  };
  const auto report=[](const char* id,const std::string& err,const char* description) {
    tk::result(id,err.empty(),"%s",err.empty()?description:err.c_str());
  };
  report("U1-DRAG-01",exercise(matrixDrags)+exercise(continuousDrags),"AMOUNT 3 x 250 px, Maj, zero, crans, clavier et annulation. Cinq pages, 220 pas par course");
  report("U1-MX-01",exercise(matrixChecks),"0 a 64, 37 sources, 7 familles, prise commune, depliage, 7 courbes, VIA AMT et SMOOTH, clavier et annulations");
  report("U1-VIE-06",exercise(matrixReadings),"MATRIX 4 s avec et sans liaison, Via, macro, borne, TENSOR, filtre, 16/17 Audio et interruption");
  const auto modulation=exercise(modControls), series=exercise(modReadings);
  const auto geometry=exercise(bounds), shape=modulation+exercise(processControls)+exercise(layout)+exercise(fmLayout)+exercise(crossLayout), nav=exercise(processNavigation)+exercise(wtNavigation)+exercise(fmNavigation)+exercise(crossNavigation);
  const auto grid=exercise(crossGestures);
  const auto edits=modulation+exercise(processArms)+exercise(gestures)+exercise(checkFmSelectors)+exercise(crossSelectors)+grid+exercise(fmStage), tips=exercise(bubbles)+exercise(silentHelp), dots=exercise(dotted)+exercise(fmDotted);
  const auto timing=exercise(wtCost)+exercise(fmCost)+exercise(crossCost), model=series+exercise(projections)+exercise(crossReadings)+exercise(processReadings), flow=exercise(sequence);
  const auto motion=exercise(fmMotion);
  report("U1-GEO-01",geometry+shape,"352 bornages, 72 vues WT, 72 FM, 72 CROSS, barre 1420 x 30 a (10,121), cadres et trois captures");
  report("U1-INV-01",shape+model,"W001-W032 : banque, 29 commandes, ordre, alerte, 63 options. FM : 90 commandes et 106 options. CROSS : 52 parametres et 14 options. PROCESS : 425 commandes, 423 dans les modules, 296 positions. MODULATION 99 commandes et 15 losanges, 159 positions");
  report("U1-LIS-01",shape,"CROSS 1272 commandes, 336 choix. WT 696 commandes, 1512 choix, 48 paires de legendes");
  report("U1-EN-01",shape+model,"CROSS 52 identifiants, WT 29 noms, 63 options et six titres, ordre et avertissement");
  report("U1-HIT-01",nav+edits,"792 clics, 384 exterieurs, 35 couples CROSS, 16 cases FM et quatre gestes carte");
  report("U1-KEY-01",nav+edits,"264 focus, deux directions, 63 + 106 + 14 valeurs et 12 boutons");
  report("U1-HELP-01",nav+tips+shape+dots+grid,"35 triplets CROSS en FR et EN, 34 aides locales, 1584 points FR/EN, toutes les commandes");
  report("U1-AUTO-01",edits,"63 + 106 + 14 valeurs, 16 gestes de scene et 4 avec modulation, 12 rotatifs, quatre gestes carte, ordre et ID exacts");
  report("U1-UNDO-01",edits+nav,"Undo et Redo, changement de page, axe verrouille et navigation neutre");
  report("U1-DOT-01",dots,"X Y INTERP, A B ORDER F0 GAIN, PHASE SRC PROFILE, FM TUNE, MOD, COUPL, CHAR, PAN, modulation et retour");
  report("U1-VIE-03",timing+flow+motion,"FM WAVE et HARMONICS 1/32 a 200 BPM, banque 64 x 16, 1 et 64 liaisons, 72 series, profils 4/6/7 et arret");
  report("U1-VIE-04",model,"PROCESS P3, CROSS X2 et X4, 90 projections, 8 combinaisons de domaines et ordre, trois vues");
  report("U1-VIE-05",series+flow,"MODULATION 10 fenetres de 4 s, 2 x 400 tirages, relances et interruptions. debut, 36 blocs, arret, reprise, masquage et reouverture par profil");
  report("U1-COUT-01",timing,"72 series de 30 et 8 reseau, x1/x2, p95 anime < 33.33 ms, 18 x 60 refresh stables");
}
}  // namespace wavetable

inline void run() {
  const auto attempt = [](auto&& f, std::string& diagnostic) {
    try { f(); return true; }
    catch (const std::exception& e) { diagnostic = e.what(); return false; }
  };
  std::string nameError;
  const bool names = attempt(parameterNames, nameError);
  tk::result("U1-NOM-01", names, "%s", names ? "788 identifiants, 52 noms longs et courts, 4 sources, AMP intact" : nameError.c_str());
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
  wavetable::verify();
}
#undef U1_REQUIRE
}  // namespace u1a0
