// SUBDESTRUCKT — ARCH-UI-04-R2-K — PERFORMANCE, deuxième passe.
// K-1 : mesure ciblée du coût de dessin, AVANT tout code de production du lot (information, aucun critère jugé ici).
//   (a) afficheurs actuels de PERFORMANCE dans l'éditeur réel, note tenue : réseau FM à trois tailles, afficheur XY,
//       moniteur, vue entière ;
//   (b) tracés du type des futurs écrans, dessinés seuls dans une image de la taille prévue par la maquette n° 8 :
//       nuage du tambour FM, prisme, figure croisée, trace de l'écran X-Y.
// Les durées sont des médianes et des p95 sur des répétitions ; elles valent pour la machine et le moteur de rendu du
// passage (logiciel sous Linux, CoreGraphics sous macOS) et ne se comparent pas d'une plate-forme à l'autre.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/DisplayPrefs.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

struct Stat {
  double median = 0.0, p95 = 0.0;
};

Stat timeIt(int reps, const std::function<void()>& f) {
  std::vector<double> v;
  v.reserve(static_cast<size_t>(reps));
  for (int k = 0; k < 8; ++k) f();  // mise en route (caches, polices)
  for (int k = 0; k < reps; ++k) {
    const double t0 = juce::Time::getMillisecondCounterHiRes();
    f();
    v.push_back(juce::Time::getMillisecondCounterHiRes() - t0);
  }
  std::sort(v.begin(), v.end());
  return {v[v.size() / 2], v[static_cast<size_t>(static_cast<double>(v.size()) * 0.95)]};
}

const float kPiK = juce::MathConstants<float>::pi;

juce::Path wave(float x0, float y0, float w, float amp, int n, const std::function<float(float)>& f) {
  juce::Path p;
  for (int k = 0; k <= n; ++k) {
    const float u = static_cast<float>(k) / static_cast<float>(n);
    const float x = x0 + w * u, y = y0 - amp * f(u);
    k == 0 ? p.startNewSubPath(x, y) : p.lineTo(x, y);
  }
  return p;
}

}  // namespace

void measureR2KDrawCost() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-1, mesure ciblee du cout de dessin (information)]\n");
  juce::StringArray rows{"mesure;taille;repetitions;mediane_ms;p95_ms;note"};
  const auto add = [&rows](const char* name, const juce::String& size, int reps, Stat s, const char* note) {
    rows.add(juce::String(name) + ";" + size + ";" + juce::String(reps) + ";" + juce::String(s.median, 3) + ";" + juce::String(s.p95, 3) + ";" + note);
    tk::info("K-1 : %s (%s) : mediane %.3f ms, p95 %.3f ms sur %d repetitions ; %s", name, size.toRawUTF8(), s.median, s.p95, reps, note);
  };
  // ---- (a) afficheurs actuels, éditeur réel, note tenue
  {
    auto p = std::make_unique<SubdestrucktProcessor>();
    p->prepareToPlay(48000.0, 256);
    sbd::testsupport::TestHost host;
    host.setBounds(0, 0, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
    auto* m = dynamic_cast<MainEditor*>(ed.get());
    if (m != nullptr) {
      m->setBounds(0, 0, 1440, 900);
      host.addAndMakeVisible(*m);
      m->setInspectorOpen(false);
      m->showSpace(0);
      m->refreshLayout();
      juce::AudioBuffer<float> buf(2, 256);
      for (int k = 0; k < 60; ++k) {
        buf.clear();
        juce::MidiBuffer midi;
        if (k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
        p->processBlock(buf, midi);
      }
      for (int k = 0; k < 4; ++k) m->refreshNow();
      auto* view = m->currentView();
      auto* probe = dynamic_cast<PerfProbe*>(view);
      const auto part = [&](const char* name) -> juce::Component* {
        if (probe == nullptr) return nullptr;
        for (const auto& q : probe->perfParts())
          if (std::string(q.name) == name) return q.comp;
        return nullptr;
      };
      const auto snap = [](juce::Component& c) { (void)c.createComponentSnapshot(c.getLocalBounds(), true, 1.0f); };
      const int reps = 120;
      if (view != nullptr) add("PERFORMANCE entiere (b9d0f8e)", juce::String(view->getWidth()) + "x" + juce::String(view->getHeight()), 40, timeIt(40, [&] { snap(*view); }), "vue complete, note tenue");
      if (auto* net = part("FM display")) {
        const auto home = net->getBounds();
        add("reseau FM", juce::String(net->getWidth()) + "x" + juce::String(net->getHeight()), reps, timeIt(reps, [&] { snap(*net); }), "taille du lot R2-J");
        net->setSize(256, 250);
        add("reseau FM", "256x250", reps, timeIt(reps, [&] { snap(*net); }), "taille d'avant R2-J");
        net->setSize(172, 238);
        add("reseau FM", "172x238", reps, timeIt(reps, [&] { snap(*net); }), "taille de la maquette 8");
        net->setBounds(home);
      }
      if (auto* xy = part("WT display")) add("afficheur XY", juce::String(xy->getWidth()) + "x" + juce::String(xy->getHeight()), reps, timeIt(reps, [&] { snap(*xy); }), "taille du lot R2-J");
      if (auto* mon = part("Monitor panel")) add("moniteur (oscilloscope)", juce::String(mon->getWidth()) + "x" + juce::String(mon->getHeight()), reps, timeIt(reps, [&] { snap(*mon); }), "taille du lot R2-J");
      if (auto* k0 = part("WT X")) add("un bouton NEXUS S", juce::String(k0->getWidth()) + "x" + juce::String(k0->getHeight()), reps, timeIt(reps, [&] { snap(*k0); }), "repere : une commande");
    }
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host.removeFromDesktop();
  }
  // ---- (b) tracés du type des futurs écrans (tailles de la maquette n° 8)
  const int reps = 200;
  {  // tambour FM : 22 traces de 161 points et le repère, 464 x 176
    juce::Image img(juce::Image::ARGB, 464, 176, true);
    add("trace type tambour FM", "464x176", reps, timeIt(reps, [&] {
          juce::Graphics g(img);
          g.fillAll(juce::Colour(0xff0a0c0e));
          for (int j = 21; j >= 0; --j) {
            const float q = static_cast<float>(j) / 22.0f, ph = 2.0f * kPiK * static_cast<float>((j * 7) % 22) / 22.0f, c = std::cos(q * kPiK / 2.0f);
            g.setColour(juce::Colour(0xffef9f27).withAlpha(0.62f * std::pow(1.0f - q, 1.6f)));
            g.strokePath(wave(40.0f, 90.0f, 380.0f, 56.0f * c, 160, [ph](float u) { return 0.9f * std::sin(4.0f * kPiK * u + 1.3f * std::sin(8.0f * kPiK * u + ph)); }), juce::PathStrokeType(1.4f));
          }
          g.setColour(juce::Colour(0xff1d9e75));
          g.strokePath(wave(40.0f, 90.0f, 380.0f, 56.0f, 160, [](float u) { return 0.9f * std::sin(4.0f * kPiK * u); }), juce::PathStrokeType(2.8f));
        }), "une image du tambour : a redessiner 30 fois par seconde tant qu'il tourne");
  }
  {  // prisme : 12 harmoniques de 161 points et la somme, 464 x 176
    juce::Image img(juce::Image::ARGB, 464, 176, true);
    add("trace type prisme", "464x176", reps, timeIt(reps, [&] {
          juce::Graphics g(img);
          g.fillAll(juce::Colour(0xff0a0c0e));
          for (int h = 12; h >= 1; --h) {
            const float a = 1.0f / static_cast<float>(h), dx = 11.5f * static_cast<float>(h - 1);
            g.setColour(juce::Colour(0xffef9f27).withAlpha(0.35f + 0.5f * (1.0f - static_cast<float>(h - 1) / 11.0f)));
            g.strokePath(wave(30.0f + dx, 90.0f, 290.0f, 56.0f * a, 160, [h](float u) { return std::sin(2.0f * kPiK * static_cast<float>(h) * 1.5f * u); }), juce::PathStrokeType(1.4f));
          }
          g.setColour(juce::Colour(0xff5dcaa5));
          g.strokePath(wave(12.0f, 90.0f, 290.0f, 50.0f, 160, [](float u) {
            float v = 0.0f;
            for (int h = 1; h <= 12; ++h) v += std::sin(2.0f * kPiK * static_cast<float>(h) * 1.5f * u) / static_cast<float>(h);
            return v * 0.55f;
          }), juce::PathStrokeType(2.6f));
        }), "redessine seulement si la banque, la position ou l'angle change");
  }
  {  // figure croisée : 601 points et la référence en pointillé, 308 x 308
    juce::Image img(juce::Image::ARGB, 308, 308, true);
    add("trace type figure croisee", "308x308", reps, timeIt(reps, [&] {
          juce::Graphics g(img);
          g.fillAll(juce::Colour(0xff0a0c0e));
          juce::Path ref, fig;
          for (int k = 0; k <= 600; ++k) {
            const float u = 2.0f * kPiK * static_cast<float>(k) / 600.0f;
            const float rx = 154.0f + 130.0f * std::sin(u), ry = 148.0f - 130.0f * std::sin(2.0f * u);
            const float fx = 154.0f + 130.0f * std::sin(u + 0.48f * std::sin(2.0f * u)), fy = 148.0f - 130.0f * std::sin(2.0f * u + 1.12f * std::sin(u));
            k == 0 ? ref.startNewSubPath(rx, ry) : ref.lineTo(rx, ry);
            k == 0 ? fig.startNewSubPath(fx, fy) : fig.lineTo(fx, fy);
          }
          juce::Path dashed;
          const float dashes[2] = {5.0f, 5.0f};
          juce::PathStrokeType(1.0f).createDashedStroke(dashed, ref, dashes, 2);
          g.setColour(juce::Colour(0xff969696));
          g.fillPath(dashed);
          g.setColour(juce::Colour(0xfffac775));
          g.strokePath(fig, juce::PathStrokeType(2.2f));
        }), "redessine seulement si un reglage change");
  }
  {  // trace de l'écran X-Y : 110 segments à opacité croissante, 172 x 238
    juce::Image img(juce::Image::ARGB, 172, 238, true);
    add("trace type ecran X-Y", "172x238", reps, timeIt(reps, [&] {
          juce::Graphics g(img);
          g.fillAll(juce::Colour(0xff0a0c0e));
          juce::Point<float> prev;
          for (int k = 0; k < 110; ++k) {
            const float s = static_cast<float>(k) / 30.0f;
            const juce::Point<float> pt(86.0f + 60.0f * std::sin(2.0f * kPiK * 0.4f * s), 110.0f - 70.0f * std::sin(2.0f * kPiK * 0.6f * s + 0.6f));
            if (k > 0) {
              g.setColour(juce::Colour(0xffef9f27).withAlpha(0.6f * std::pow(static_cast<float>(k) / 110.0f, 2.0f)));
              g.drawLine(prev.x, prev.y, pt.x, pt.y, 1.6f);
            }
            prev = pt;
          }
        }), "redessine tant que la position jouee bouge");
  }
  if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0)
    juce::File(juce::String::fromUTF8(dir)).getChildFile("k01-draw-cost.csv").replaceWithText(rows.joinIntoString("\n") + "\n", false, false, "\n");
}

// captures de la nouvelle PERFORMANCE en cours de réalisation (rendu réel de la vue, branchée par usePerformanceV2)
void captureR2K(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  auto p = std::make_unique<SubdestrucktProcessor>();
  p->prepareToPlay(48000.0, 256);
  sbd::testsupport::TestHost host;
  host.setBounds(0, 0, 1440, 900);
  host.setVisible(true);
  host.addToDesktop(0);
  std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
  auto* m = dynamic_cast<MainEditor*>(ed.get());
  if (m != nullptr) {
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    m->usePerformanceV2();
    juce::AudioBuffer<float> buf(2, 256);
    // état parlant pour l'écran X-Y : banque de 16 formes sur 4 tables, deux LFO lents sur WT X et WT Y
    const auto set = [&](ParamId id, float v) {
      if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
    };
    p->setBank("factory:harmonic");
    set(ParamId::WtX, 0.45f);
    set(ParamId::WtY, 0.5f);
    set(ParamId::Lfo1Rate, 0.4f);
    set(ParamId::Lfo2Rate, 0.6f);
    for (const auto& [src, dst, depth] : {std::tuple<ModSource, ParamId, float>{ModSource::Lfo1, ParamId::WtX, 0.25f}, {ModSource::Lfo2, ParamId::WtY, 0.3f}}) {
      ModRoute route;
      route.source = src;
      route.dest = dst;
      route.depth = depth;
      p->modAdd(route);
    }
    double simMs = 0.0;  // horloge simulée : le temps de la trace suit le temps audio rendu, pas la vitesse de la machine
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1180, 760}}) {
      host.setBounds(0, 0, sz.x, sz.y);
      m->setBounds(0, 0, sz.x, sz.y);
      m->showSpace(0);
      m->refreshLayout();
      std::function<void(juce::Component&)> hook = [&](juce::Component& c) {
        if (auto* xs = dynamic_cast<XyScope*>(&c)) xs->setClock([&simMs] { return simMs; });
        for (auto* ch : c.getChildren()) hook(*ch);
      };
      hook(*m);
      for (int k = 0; k < 720; ++k) {  // environ 3,8 s de son ; un rafraîchissement toutes les 6 trames (32 ms)
        buf.clear();
        juce::MidiBuffer midi;
        if (k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
        p->processBlock(buf, midi);
        simMs += 256.0 * 1000.0 / 48000.0;
        if (k % 6 == 5) m->refreshNow();
      }
      const auto img = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
      const auto f = out.getChildFile("r2k-performance-" + juce::String(sz.x) + "x" + juce::String(sz.y) + ".png");
      f.deleteFile();
      juce::FileOutputStream os(f);
      if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
    }
  }
  if (ed) p->editorBeingDeleted(ed.get());
  ed.reset();
  host.removeFromDesktop();
}

// ================================================================ RK-XY-01 : écran X-Y de la wavetable (étape K-3)
// Critère enregistré le 2026-12-02 à 10 h 52 (README du lot). Clause de la grille CORRIGÉE avant toute mesure (erreur de
// ma part, déclarée au README) : la banque place ses formes et ses tables SUR des lignes (X = 0 : première forme, X = 1 :
// dernière forme, mélange entre deux lignes), comme l'afficheur XY validé depuis R2-C ; la grille a donc nx lignes
// verticales et ny lignes horizontales, pas nx + 1 et ny + 1 bords de cases.
namespace {

struct GestK : juce::AudioProcessorParameter::Listener {
  int begins = 0, ends = 0, open = 0;
  void parameterValueChanged(int, float) override {}
  void parameterGestureChanged(int, bool starting) override {
    starting ? ++begins : ++ends;
    open += starting ? 1 : -1;
  }
};

juce::MouseEvent mouseK(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged, int clicks = 1) {
  const auto mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | (shift ? juce::ModifierKeys::shiftModifier : 0));
  const auto now = juce::Time::getCurrentTime();
  return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, downPos, now, clicks, dragged);
}

struct RigK {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  juce::AudioBuffer<float> buf{2, 256};
  double simMs = 0.0;
  RigK() {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, 1440, 900);
    host.setVisible(true);
    host.addToDesktop(0);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    m->setBounds(0, 0, 1440, 900);
    host.addAndMakeVisible(*m);
    m->setInspectorOpen(false);
    m->usePerformanceV2();
    m->showSpace(0);
    m->refreshLayout();
  }
  ~RigK() { close(); }
  void close() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    m = nullptr;
    host.removeFromDesktop();
  }
  template <typename T>
  T* find() {
    T* out = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (out == nullptr) out = dynamic_cast<T*>(&c);
      for (auto* ch : c.getChildren())
        if (out == nullptr) walk(*ch);
    };
    if (m != nullptr && m->currentView() != nullptr) walk(*m->currentView());
    return out;
  }
  void blocks(int n, bool noteOn = false) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      if (noteOn && k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      p->processBlock(buf, midi);
      simMs += 256.0 * 1000.0 / 48000.0;
    }
  }
  void set(ParamId id, float v) {
    if (auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) hp->setValueNotifyingHost(hp->convertTo0to1(v));
  }
  float base(ParamId id) const { return p->parameters().base(idx(id)); }
};

}  // namespace

void testR2KXyScope() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-3, ecran X-Y]\n");
  RigK rig;
  auto* xy = rig.find<XyScope>();
  if (xy == nullptr) {
    tk::result("RK-XY-01", false, "ecran X-Y indisponible dans la nouvelle vue");
    return;
  }
  xy->setClock([&rig] { return rig.simMs; });  // changer d'horloge vide la trace : aucune date de l'ancienne base ne subsiste
  auto& tel = rig.p->telemetry();
  std::vector<std::pair<float, float>> read;  // toutes les positions publiées au moment d'un rafraîchissement, depuis l'horloge injectée
  const auto look = [&] {
    rig.m->refreshNow();
    read.push_back({tel.wtX.load(), tel.wtY.load()});
  };
  auto* px = rig.p->getParameters()[idx(ParamId::WtX)];
  auto* py = rig.p->getParameters()[idx(ParamId::WtY)];
  GestK gx, gy;
  px->addListener(&gx);
  py->addListener(&gy);
  // ---- (a) réticule : un geste hôte par paramètre, Maj dix fois plus fin, double-clic = valeurs par défaut
  const auto a = xy->plotBox();
  const auto at = [&](float fx, float fy) { return juce::Point<float>(a.getX() + fx * a.getWidth(), a.getBottom() - fy * a.getHeight()); };
  const auto p0 = at(0.20f, 0.30f), p1 = at(0.70f, 0.60f);
  xy->mouseDown(mouseK(*xy, p0, p0, false, false));
  const bool midOpen = gx.open == 1 && gy.open == 1 && xy->inGesture();
  xy->mouseDrag(mouseK(*xy, p1, p0, false, true));
  xy->mouseUp(mouseK(*xy, p1, p0, false, true));
  const bool drag = midOpen && gx.begins == 1 && gx.ends == 1 && gy.begins == 1 && gy.ends == 1 && std::abs(rig.base(ParamId::WtX) - 0.70f) < 0.01f &&
                    std::abs(rig.base(ParamId::WtY) - 0.60f) < 0.01f && !xy->inGesture();
  const float xs = rig.base(ParamId::WtX), ys = rig.base(ParamId::WtY);
  const auto s0 = at(0.5f, 0.5f), s1 = s0 + juce::Point<float>(0.2f * a.getWidth(), -0.2f * a.getHeight());
  xy->mouseDown(mouseK(*xy, s0, s0, true, false));
  xy->mouseDrag(mouseK(*xy, s1, s0, true, true));
  const float dxF = rig.base(ParamId::WtX) - xs, dyF = rig.base(ParamId::WtY) - ys;
  xy->mouseUp(mouseK(*xy, s1, s0, true, true));
  const bool fine = std::abs(dxF - 0.02f) < 0.002f && std::abs(dyF - 0.02f) < 0.002f && gx.begins == 2 && gx.ends == 2;
  const auto def = [&](juce::AudioProcessorParameter* q) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(q);
    return hp != nullptr ? hp->convertFrom0to1(hp->getDefaultValue()) : -1.0f;
  };
  xy->mouseDoubleClick(mouseK(*xy, s0, s0, false, false, 2));
  const bool dbl = std::abs(rig.base(ParamId::WtX) - def(px)) < 1e-5f && std::abs(rig.base(ParamId::WtY) - def(py)) < 1e-5f && gx.open == 0 && gy.open == 0;
  // ---- (b) grille : nx lignes verticales, ny lignes horizontales, pour trois banques
  int gridOk = 0;
  const struct {
    const char* id;
    int nx, ny;
  } banks[3] = {{"factory:saw", 1, 1}, {"factory:pwm", 16, 1}, {"factory:harmonic", 16, 4}};
  for (const auto& b : banks) {
    rig.p->setBank(b.id);
    rig.blocks(2);
    look();
    gridOk += xy->gridColumns() == b.nx && xy->gridRows() == b.ny ? 1 : 0;
  }
  // ---- (c) point et trace : positions réellement lues (deux LFO lents sur X et Y), aucune autre
  rig.set(ParamId::WtX, 0.45f);
  rig.set(ParamId::WtY, 0.5f);
  rig.set(ParamId::Lfo1Rate, 0.4f);
  rig.set(ParamId::Lfo2Rate, 0.6f);
  for (const auto& [src, dst, depth] : {std::tuple<ModSource, ParamId, float>{ModSource::Lfo1, ParamId::WtX, 0.25f}, {ModSource::Lfo2, ParamId::WtY, 0.3f}}) {
    ModRoute route;
    route.source = src;
    route.dest = dst;
    route.depth = depth;
    rig.p->modAdd(route);
  }
  rig.blocks(6, true);
  for (int k = 0; k < 60; ++k) {  // environ 1,9 s : la trace ne déborde pas de sa durée de rémanence
    rig.blocks(6);
    look();
  }
  const auto& tr = xy->trail();
  const int trN = static_cast<int>(tr.size()), readN = static_cast<int>(read.size());
  int foreign = 0;
  for (const auto& s : tr) {
    bool known = false;
    for (const auto& r : read) known = known || (std::abs(r.first - s.x) < 1e-6f && std::abs(r.second - s.y) < 1e-6f);
    foreign += known ? 0 : 1;
  }
  const bool moved = trN >= 20 && trN <= readN;
  const bool point = !tr.empty() && std::abs(tr.back().x - tel.wtX.load()) < 1e-6f && std::abs(tr.back().y - tel.wtY.load()) < 1e-6f && xy->effectiveShown();
  const bool expiry = !tr.empty() && tr.back().t - tr.front().t <= XyScope::kTrailMs + 1.0;
  // ---- (d) aucun repeint quand rien ne bouge : modulations retirées, trace expirée, puis 30 rafraîchissements
  for (const auto& r : rig.p->currentMod().routes) rig.p->modRemove(r.id);
  rig.blocks(8);
  for (int k = 0; k < 8; ++k) {
    rig.simMs += 600.0;  // la trace expire (horloge injectée)
    rig.blocks(1);
    rig.m->refreshNow();
  }
  const int before = xy->repaintsAsked();
  for (int k = 0; k < 30; ++k) {
    rig.blocks(1);
    rig.m->refreshNow();
  }
  const int idle = xy->repaintsAsked() - before;
  const size_t restTrail = xy->trail().size();
  // ---- (e) REACTIVE OFF : plus de point Effective ni de trace
  DisplayPrefs::setReactive(false);
  rig.blocks(2);
  rig.m->refreshNow();
  const bool off = xy->trail().empty() && !xy->effectiveShown();
  const int beforeOff = xy->repaintsAsked();
  for (int k = 0; k < 20; ++k) {
    rig.blocks(1);
    rig.m->refreshNow();
  }
  const int idleOff = xy->repaintsAsked() - beforeOff;
  DisplayPrefs::setReactive(true);
  rig.m->refreshNow();
  // ---- (f) aucun geste laissé ouvert au masquage de la vue ni à la fermeture de l'éditeur
  const auto c0 = xy->plotBox().getCentre();
  xy->mouseDown(mouseK(*xy, c0, c0, false, false));
  const bool opened = gx.open == 1 && gy.open == 1;
  rig.m->showSpace(1);
  rig.m->refreshNow();
  const bool hide = opened && gx.open == 0 && gy.open == 0;
  rig.m->showSpace(0);
  rig.m->refreshNow();
  xy = rig.find<XyScope>();
  bool close = false;
  if (xy != nullptr) {
    xy->mouseDown(mouseK(*xy, c0, c0, false, false));
    const bool op2 = gx.open == 1 && gy.open == 1;
    rig.close();
    close = op2 && gx.open == 0 && gy.open == 0 && gx.begins == gx.ends && gy.begins == gy.ends;
  }
  px->removeListener(&gx);
  py->removeListener(&gy);
  const bool ok = drag && fine && dbl && gridOk == 3 && moved && foreign == 0 && point && expiry && idle == 0 && restTrail <= 1 && off && idleOff == 0 && hide && close;
  TK_CHECK(ok);
  tk::result("RK-XY-01", ok,
             "ecran X-Y : reticule glisse = WT X et WT Y, un geste hote chacun %d ; Maj dix fois plus fin %d ; double-clic = valeurs par defaut %d ; grille nx x ny lignes pour 3 banques "
             "(1x1, 16x1, 16x4) %d / 3 ; trace : %d positions sur %d lectures, etrangeres aux lectures %d, point = derniere position publiee %d, duree <= %.0f ms %d ; au repos : "
             "%d repeint sur 30 rafraichissements, trace restante %d ; REACTIVE OFF : sans trace ni point %d, %d repeint sur 20 ; aucun geste ouvert au masquage %d, a la fermeture %d",
             drag ? 1 : 0, fine ? 1 : 0, dbl ? 1 : 0, gridOk, trN, readN, foreign, point ? 1 : 0, XyScope::kTrailMs, expiry ? 1 : 0, idle,
             static_cast<int>(restTrail), off ? 1 : 0, idleOff, hide ? 1 : 0, close ? 1 : 0);
}
