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
#include "ui/PerfScreens.h"
#include "core/WtAssets.h"
#include "ui/Components.h"
#include "ui/DesignTokens.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/R2Painters.h"
#include "ui/r2/R2Style.h"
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
namespace {
juce::MouseEvent mouseK(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged, int clicks = 1);
}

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
    // un filtre et des distorsions choisis, pour montrer des réglages actifs et des noms de type sur deux lignes
    set(ParamId::FltWtType, 1.0f);
    set(ParamId::DstWt1Type, 7.0f);
    set(ParamId::DstFm1Type, 1.0f);
    set(ParamId::DstGl1Type, 4.0f);
    set(ParamId::Lfo1Rate, 0.4f);
    set(ParamId::Lfo2Rate, 0.6f);
    for (const auto& [src, dst, depth] : {std::tuple<ModSource, ParamId, float>{ModSource::Lfo1, ParamId::WtX, 0.25f}, {ModSource::Lfo2, ParamId::WtY, 0.3f}}) {
      ModRoute route;
      route.source = src;
      route.dest = dst;
      route.depth = depth;
      p->modAdd(route);
    }
    // K-5 : modulateur légèrement désaccordé, pour que le nuage de l'onde FM mesurée bouge d'une fenêtre à l'autre
    set(ParamId::Op2Fine, 9.0f);
    set(ParamId::AmpSustain, 1.0f);
    double simMs = 0.0;  // horloge simulée : le temps de la trace suit le temps audio rendu, pas la vitesse de la machine
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1180, 760}}) {
      host.setBounds(0, 0, sz.x, sz.y);
      m->setBounds(0, 0, sz.x, sz.y);
      m->showSpace(0);
      m->refreshLayout();
      std::function<void(juce::Component&)> hook = [&](juce::Component& c) {
        if (auto* xs = dynamic_cast<XyScope*>(&c)) xs->setClock([&simMs] { return simMs; });
        if (auto* fw = dynamic_cast<FmWaveScreen*>(&c)) fw->setClock([&simMs] { return simMs; });
        if (auto* cf = dynamic_cast<CrossFigure*>(&c)) cf->setClock([&simMs] { return simMs; });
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
      if (sz.x == 1440) {  // K-4 : le prisme de face, à l'angle d'ouverture et de profil (rotation à la souris)
        PrismScreen* prism = nullptr;
        std::function<void(juce::Component&)> findP = [&](juce::Component& c) {
          if (prism == nullptr) prism = dynamic_cast<PrismScreen*>(&c);
          for (auto* ch : c.getChildren()) findP(*ch);
        };
        findP(*m);
        if (prism != nullptr) {
          const auto c0 = prism->getLocalBounds().getCentre().toFloat();
          const struct {
            const char* name;
            float angle;
          } views[3] = {{"face", 0.0f}, {"ouverture", PrismScreen::kDefaultAngle}, {"profil", 90.0f}};
          for (const auto& v : views) {
            prism->mouseDoubleClick(mouseK(*prism, c0, c0, false, false, 2));  // de face
            prism->mouseDown(mouseK(*prism, c0, c0, false, false));
            const auto c1 = c0 + juce::Point<float>(v.angle / 0.6f, 0.0f);
            prism->mouseDrag(mouseK(*prism, c1, c0, false, true));
            prism->mouseUp(mouseK(*prism, c1, c0, false, true));
            const auto pi = prism->createComponentSnapshot(prism->getLocalBounds(), true, 2.0f);
            const auto pf = out.getChildFile(juce::String("r2k-prisme-") + v.name + ".png");
            pf.deleteFile();
            juce::FileOutputStream ps(pf);
            if (ps.openedOk()) juce::PNGImageFormat().writeImageToStream(pi, ps);
          }
          prism->mouseDoubleClick(mouseK(*prism, c0, c0, false, false, 2));
          prism->mouseDown(mouseK(*prism, c0, c0, false, false));
          prism->mouseDrag(mouseK(*prism, c0 + juce::Point<float>(PrismScreen::kDefaultAngle / 0.6f, 0.0f), c0, false, true));
        }
      }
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

juce::MouseEvent mouseK(juce::Component& c, juce::Point<float> pos, juce::Point<float> downPos, bool shift, bool dragged, int clicks) {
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

// ================================================================ K-2 : RK-LAY-02, RK-CTL-01, RK-KNOB-01, RK-FLT-01
// La nouvelle vue n'est pas encore en service : ces tests la montent par usePerformanceV2(), comme les captures du lot.
namespace {

void walkK(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walkK(*ch, f);
}

std::vector<BoundControl*> boundK(RigK& rig) {
  std::vector<BoundControl*> v;
  if (rig.m != nullptr && rig.m->currentView() != nullptr)
    walkK(*rig.m->currentView(), [&](juce::Component& c) {
      if (auto* b = dynamic_cast<BoundControl*>(&c); b != nullptr && c.isShowing()) v.push_back(b);
    });
  return v;
}

void sizeK(RigK& rig, int w, int h) {
  rig.host.setBounds(0, 0, w, h);
  rig.m->setBounds(0, 0, w, h);
  rig.m->setZoomPercent(100);
  rig.m->setInspectorOpen(false);
  rig.m->showSpace(0);
  rig.m->refreshLayout();
  for (int k = 0; k < 3; ++k) rig.m->refreshNow();
}

void carrierSelfLoopK(RigK& rig) {  // FM FDBK présent : auto-boucle sur la porteuse de la route interne principale
  int carrier = -1;
  for (const auto& r : rig.p->currentRoutes())
    if (r.src >= kNodeOP1 && r.src <= kNodeOP4 && r.dst >= kNodeOP1 && r.dst <= kNodeOP4 && r.src != r.dst && carrier < 0) carrier = r.dst;
  if (carrier >= 0) rig.p->applyTopology({RouteTable::Op::add(carrier, carrier)});
  rig.blocks(4);
  for (int k = 0; k < 16; ++k) rig.m->refreshNow();  // la vue relit l'état tous les 15 rafraîchissements
}

// table de la composition validée (maquette n° 8) : 70 paramètres fixes ; FM INDEX et FM FDBK sont contextuels
const std::vector<ParamId>& tableK() {
  using P = ParamId;
  static const std::vector<ParamId> t = {
      P::WtX, P::WtY, P::WtZ, P::WtLevel, P::WtCoarse, P::WtFine, P::FltWtCutoff, P::FltWtRes, P::WtChar, P::DstWt1Type, P::DstWt1Mix, P::DstWt1Out,
      P::Lfo1Rate, P::Lfo1Shape, P::Lfo1Phase, P::Lfo2Rate, P::Lfo2Shape, P::Lfo2Phase, P::Lfo3Rate, P::Lfo3Shape, P::Lfo3Phase, P::Lfo4Rate, P::Lfo4Shape, P::Lfo4Phase,
      P::CrossFwd, P::CrossRev, P::CrossMaster, P::RndHoldRate, P::RndSmoothRate, P::ChaosRate, P::DstGl1Type, P::DstGl1Mix, P::DstGl1Out,
      P::FltFmCutoff, P::FltFmRes, P::FmCharMaster, P::FmFbMode, P::DstFm1Type, P::DstFm1Mix, P::DstFm1Out,
      P::Op1Ratio, P::Op1Fine, P::Op1Level, P::Op2Ratio, P::Op2Fine, P::Op2Level, P::Op3Ratio, P::Op3Fine, P::Op3Level, P::Op4Ratio, P::Op4Fine, P::Op4Level,
      P::AmpDelay, P::AmpAttack, P::AmpHold, P::AmpDecay, P::AmpSustain, P::AmpRelease, P::AmpCurve, P::FltGlCutoff, P::FltGlRes,
      P::Macro1, P::Macro2, P::Macro3, P::Macro4, P::PerfBalance, P::OutGain, P::FltWtType, P::FltFmType, P::FltGlType};
  return t;
}

// ---------------------------------------------------------------- RK-LAY-02
void testLayout2K() {
  RigK rig;
  if (rig.m == nullptr) {
    tk::result("RK-LAY-02", false, "editeur indisponible");
    return;
  }
  carrierSelfLoopK(rig);
  int rotaries = 0, notMicro = 0, cut = 0, titles = 0, titleCut = 0, plates = 0;
  std::string first, cutNames;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  const juce::Point<int> sizes[3] = {{1440, 900}, {1920, 1200}, {2560, 1440}};
  for (const auto sz : sizes) {
    sizeK(rig, sz.x, sz.y);
    const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y);
    for (auto* b : boundK(rig)) {
      auto& c = b->asComponent();
      if (auto* cc = dynamic_cast<ContinuousControl*>(&c); cc != nullptr && cc->form() == Form::Rotary) {
        ++rotaries;
        if (cc->density() != Density::Micro || c.getWidth() < tok::nexusMicro.w || c.getHeight() < tok::nexusMicro.h)
          ++notMicro, note(cfg + " " + cc->labelShown().toStdString() + " " + std::to_string(c.getWidth()) + "x" + std::to_string(c.getHeight()));
      }
      if (!b->textFits()) {
        if (sz.x == 1440)
          for (const auto& o : b->optionsShown())
            tk::info("RK-LAY-02 : %s, option '%s' : %.1f px en 9,5 gras, %.1f px en 9,5 maigre (case de %d px)", b->labelShown().toRawUTF8(), o.toRawUTF8(),
                     static_cast<double>(juce::GlyphArrangement::getStringWidth(uiFont(9.5f, true), o)), static_cast<double>(juce::GlyphArrangement::getStringWidth(uiFont(9.5f), o)), c.getWidth());
        ++cut, note(cfg + " libelle coupe : " + b->labelShown().toStdString());
        if (cutNames.find(b->labelShown().toStdString()) == std::string::npos) cutNames += (cutNames.empty() ? "" : ", ") + b->labelShown().toStdString();
      }
    }
    walkK(*rig.m->currentView(), [&](juce::Component& c) {
      auto* pl = dynamic_cast<Plate*>(&c);
      if (pl == nullptr || !c.isShowing()) return;
      ++plates;
      ++titles;
      const float room = static_cast<float>(c.getWidth()) - 36.0f;  // bandeau de titre de la plaque (Plate::paint)
      const float need = juce::GlyphArrangement::getStringWidth(uiFont(tok::fontTitle, true), pl->title()) +
                         (pl->note().isNotEmpty() ? 8.0f + juce::GlyphArrangement::getStringWidth(uiFont(tok::fontLabel), pl->note()) : 0.0f);
      if (need > room) ++titleCut, note(cfg + " titre coupe : " + pl->title().toStdString());
    });
  }
  const bool ok = rotaries > 0 && rotaries % 3 == 0 && notMicro == 0 && cut == 0 && titleCut == 0 && plates == 3 * 14;
  TK_CHECK(ok);
  tk::result("RK-LAY-02", ok,
             "1440 x 900, 1920 x 1200, 2560 x 1440 : %d commandes rotatives par taille, hors NEXUS Micro ou sous %d x %d px %d ; libelles ou valeurs coupes %d ; %d titres de plaque "
             "(42 attendus), coupes %d%s%s%s%s",
             rotaries / 3, tok::nexusMicro.w, tok::nexusMicro.h, notMicro, cut, titles, titleCut, cutNames.empty() ? "" : " ; commandes dont un texte est coupe : ", cutNames.c_str(),
             first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RK-CTL-01
void testControlsK() {
  RigK rig;
  if (rig.m == nullptr) {
    tk::result("RK-CTL-01", false, "editeur indisponible");
    return;
  }
  sizeK(rig, 1440, 900);
  const int initControls = static_cast<int>(boundK(rig).size());  // patch initial : FM FDBK absent si la porteuse n'a pas d'auto-boucle
  carrierSelfLoopK(rig);
  auto ctl = boundK(rig);
  // (a) la table : 70 paramètres fixes, chacun une fois ; deux commandes contextuelles (profondeurs de routes FM internes)
  int missing = 0, twice = 0, foreign = 0, contextual = 0;
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  std::vector<int> seen(static_cast<size_t>(kNumParams), 0);
  for (auto* b : ctl) ++seen[static_cast<size_t>(idx(b->boundId()))];
  for (const auto id : tableK()) {
    const int n = seen[static_cast<size_t>(idx(id))];
    if (n == 0) ++missing, note(std::string("absent : ") + paramSpec(id).stableId);
    if (n > 1) ++twice, note(std::string("deux fois : ") + paramSpec(id).stableId);
  }
  for (auto* b : ctl) {
    const auto id = b->boundId();
    if (std::find(tableK().begin(), tableK().end(), id) != tableK().end()) continue;
    const std::string sid = paramSpec(id).stableId;
    if (sid.rfind("fm.op", 0) == 0 && sid.size() > 6 && sid.compare(sid.size() - 6, 6, ".depth") == 0) ++contextual;  // profondeur d'une route FM interne
    else ++foreign, note("hors table : " + sid);
  }
  // (b) chaque commande : un geste hôte, même valeur à la commande, au pont et chez l'hôte, un Undo qui rend la valeur
  int gestures = 0, value = 0, undo = 0, tested = 0;
  for (auto* b : ctl) {
    const auto id = b->boundId();
    const auto& sp = paramSpec(id);
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(rig.p->getParameters()[idx(id)]);
    if (hp == nullptr) {
      ++value, note(std::string("sans parametre hote : ") + sp.stableId);
      continue;
    }
    ++tested;
    const float before = rig.base(id);
    float target;
    if (sp.type == ParamType::Choice || sp.type == ParamType::Bool || sp.type == ParamType::Int) {
      target = before + 1.0f <= sp.maxValue ? before + 1.0f : before - 1.0f;
    } else {
      const float lo = sp.minValue + 0.3f * (sp.maxValue - sp.minValue), hi = sp.minValue + 0.7f * (sp.maxValue - sp.minValue);
      target = std::abs(before - lo) > std::abs(before - hi) ? lo : hi;
    }
    GestK g;
    hp->addListener(&g);
    b->userSet(target);
    hp->removeListener(&g);
    rig.blocks(1);
    rig.m->refreshNow();
    const float now = rig.base(id), hostV = hp->convertFrom0to1(hp->getValue());
    const float tol = std::max(1e-4f, 2e-3f * (sp.maxValue - sp.minValue));
    if (g.begins != 1 || g.ends != 1 || g.open != 0) ++gestures, note(std::string("geste : ") + sp.stableId + " " + std::to_string(g.begins) + "/" + std::to_string(g.ends));
    if (std::abs(now - target) > tol || std::abs(hostV - now) > tol || std::abs(b->shownBase() - now) > tol || std::abs(now - before) < tol)
      ++value, note(std::string("valeur : ") + sp.stableId + " cible " + std::to_string(target) + " pont " + std::to_string(now) + " hote " + std::to_string(hostV) + " commande " +
                    std::to_string(b->shownBase()));
    const bool u = rig.p->undo();
    rig.blocks(1);
    rig.m->refreshNow();
    if (!u || std::abs(rig.base(id) - before) > tol) ++undo, note(std::string("undo : ") + sp.stableId + " rend " + std::to_string(rig.base(id)) + " au lieu de " + std::to_string(before));
  }
  // (c) noms hôtes et identifiants : identiques à ceux d'un processeur sans éditeur
  int names = 0;
  {
    SubdestrucktProcessor ref;
    const auto& a = rig.p->getParameters();
    const auto& r = ref.getParameters();
    names += a.size() == r.size() ? 0 : 1;
    for (int k = 0; k < std::min(a.size(), r.size()); ++k) {
      auto* x = dynamic_cast<juce::AudioProcessorParameterWithID*>(a[k]);
      auto* y = dynamic_cast<juce::AudioProcessorParameterWithID*>(r[k]);
      if (x == nullptr || y == nullptr || x->paramID != y->paramID || x->getName(128) != y->getName(128)) ++names;
    }
  }
  const int total = static_cast<int>(ctl.size());
  const bool ok = total == 72 && missing == 0 && twice == 0 && foreign == 0 && contextual == 2 && tested == 72 && gestures == 0 && value == 0 && undo == 0 && names == 0;
  TK_CHECK(ok);
  tk::result("RK-CTL-01", ok,
             "nouvelle PERFORMANCE a 1440 x 900 : %d commandes liees avec FM FDBK (72 attendues ; %d sur le patch initial) ; table de 70 parametres : absents %d, en double %d ; "
             "contextuelles FM %d (2 attendues), hors table %d ; sur %d commandes : geste hote autre qu'un debut et une fin %d, valeur differente entre commande, pont et hote %d, "
             "Undo qui ne rend pas la valeur %d ; noms hotes ou identifiants differents d'un processeur sans editeur %d%s%s",
             total, initControls, missing, twice, contextual, foreign, tested, gestures, value, undo, names, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RK-FLT-01
void testFiltersK() {
  RigK rig;
  if (rig.m == nullptr) {
    tk::result("RK-FLT-01", false, "editeur indisponible");
    return;
  }
  sizeK(rig, 1440, 900);
  using P = ParamId;
  const struct {
    P type, cutoff, res;
  } f[3] = {{P::FltWtType, P::FltWtCutoff, P::FltWtRes}, {P::FltFmType, P::FltFmCutoff, P::FltFmRes}, {P::FltGlType, P::FltGlCutoff, P::FltGlRes}};
  // noms des options en SOUND DESIGN (tous les onglets parcourus)
  juce::StringArray sd[3];
  rig.m->showSpace(1);
  rig.m->refreshNow();
  if (auto* v = dynamic_cast<SpaceView*>(rig.m->currentView()))
    for (int tab = 0; tab < v->numTabs(); ++tab) {
      v->showTab(tab);
      rig.m->refreshNow();
      walkK(*v, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<BoundControl*>(&c))
          for (int k = 0; k < 3; ++k)
            if (b->boundId() == f[k].type && sd[k].isEmpty()) sd[k] = b->optionsShown();
      });
    }
  rig.m->showSpace(0);
  rig.m->refreshNow();
  int found = 0, count = 0, same = 0, fits = 0, drives = 0, cases = 0, rule = 0;
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (int k = 0; k < 3; ++k) {
    SynapticTrack* sel = nullptr;
    ContinuousControl *cut = nullptr, *res = nullptr;
    for (auto* b : boundK(rig)) {
      if (b->boundId() == f[k].type) sel = dynamic_cast<SynapticTrack*>(&b->asComponent());
      if (b->boundId() == f[k].cutoff) cut = dynamic_cast<ContinuousControl*>(&b->asComponent());
      if (b->boundId() == f[k].res) res = dynamic_cast<ContinuousControl*>(&b->asComponent());
    }
    const std::string sid = paramSpec(f[k].type).stableId;
    if (sel == nullptr || cut == nullptr || res == nullptr) {
      note("absent : " + sid);
      continue;
    }
    ++found;
    const int n = choiceCount(f[k].type);
    const auto shown = sel->optionsShown();
    count += shown.size() == n ? 1 : 0;
    if (shown == sd[k] && !sd[k].isEmpty()) ++same;
    else note("noms differents de SOUND DESIGN : " + sid + " (" + shown.joinIntoString("|").toStdString() + " / " + sd[k].joinIntoString("|").toStdString() + ")");
    if (sel->textFits()) ++fits;
    else note("nom coupe : " + sid);
    int ok = 0;
    for (int t = 0; t < n; ++t) {
      sel->userSet(static_cast<float>(t));
      rig.blocks(1);
      rig.m->refreshNow();
      ok += static_cast<int>(rig.base(f[k].type) + 0.5f) == t ? 1 : 0;
      const auto used = filterParamsFor(f[k].type, t);  // règle de SOUND DESIGN (ui/SoundDesignView.cpp)
      for (auto* cc : {cut, res}) {
        ++cases;
        const bool active = std::find(used.begin(), used.end(), cc->boundId()) != used.end();
        if (cc->inactive() == active) ++rule, note("disponibilite : " + sid + " type " + std::to_string(t) + " " + paramSpec(cc->boundId()).stableId);
      }
    }
    drives += ok == n ? 1 : 0;
  }
  const bool ok = found == 3 && count == 3 && same == 3 && fits == 3 && drives == 3 && cases > 0 && rule == 0;
  TK_CHECK(ok);
  tk::result("RK-FLT-01", ok,
             "selecteurs flt.wt.type, flt.fm.type, flt.gl.type : presents %d / 3 ; meme nombre d'options que le registre %d / 3 ; memes noms qu'en SOUND DESIGN %d / 3 ; sans nom coupe "
             "%d / 3 ; chaque option regle le parametre %d / 3 ; CUTOFF et RES : %d cas (type x reglage), ecarts a la regle de SOUND DESIGN %d%s%s",
             found, count, same, fits, drives, cases, rule, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- RK-KNOB-01 : mesure sur le rendu du peintre NEXUS Micro
juce::Image knobK(sbd::r2::Domain d, float norm, bool vivid, std::optional<float> eff = {}) {
  juce::Image img(juce::Image::ARGB, tok::nexusMicro.w, tok::nexusMicro.h, true);
  juce::Graphics g(img);
  g.fillAll(tok::panel);
  sbd::r2::NexusView v;
  v.size = sbd::r2::NexusSize::Micro;
  v.domain = d;
  v.label = "LEVEL";
  v.norm = norm;
  v.effective = eff;
  v.valueText = "0.50";  // même texte pour toutes les valeurs : seule la géométrie du bouton change
  v.vividArc = vivid;
  sbd::r2::paintNexus(g, img.getBounds(), v);
  return img;
}

struct DiffK {
  int n = 0;
  float rMin = 1e9f, rMax = 0.0f;
  double hx = 0.0, hy = 0.0, sat = 0.0;  // teinte moyenne (vecteur) et saturation moyenne des pixels de l'image b
  int thickTop = 0;                      // pixels différents sur la verticale du centre, au-dessus de lui
  float topMin = 1e9f, topMax = 0.0f;    // rayons extrêmes dans le secteur du haut (± 0,5 rad) : l'arc seul, loin de l'index
};

// ring : si donné, seuls les pixels dont le rayon est dans [ring.first, ring.second] sont comptés
DiffK diffK(const juce::Image& a, const juce::Image& b, juce::Point<float> c, std::optional<std::pair<float, float>> ring = {}) {
  DiffK d;
  for (int y = 0; y < a.getHeight(); ++y)
    for (int x = 0; x < a.getWidth(); ++x) {
      const auto p = a.getPixelAt(x, y), q = b.getPixelAt(x, y);
      const int dv = std::abs(p.getRed() - q.getRed()) + std::abs(p.getGreen() - q.getGreen()) + std::abs(p.getBlue() - q.getBlue());
      if (dv < 60) continue;  // franc : le lissage de bord ne compte pas
      const float r = std::hypot(static_cast<float>(x) + 0.5f - c.x, static_cast<float>(y) + 0.5f - c.y);
      if (ring && (r < ring->first || r > ring->second)) continue;
      ++d.n;
      if (std::abs(std::atan2(static_cast<float>(x) + 0.5f - c.x, c.y - static_cast<float>(y) - 0.5f)) < 0.5f) d.topMin = std::min(d.topMin, r), d.topMax = std::max(d.topMax, r);
      d.rMin = std::min(d.rMin, r);
      d.rMax = std::max(d.rMax, r);
      d.hx += std::cos(q.getHue() * 2.0f * kPiK);
      d.hy += std::sin(q.getHue() * 2.0f * kPiK);
      d.sat += q.getSaturation();
      if (x == static_cast<int>(c.x) && static_cast<float>(y) < c.y) ++d.thickTop;
    }
  return d;
}

float hueDistK(double hx, double hy, juce::Colour ref) {
  const float h = static_cast<float>(std::atan2(hy, hx)) / (2.0f * kPiK);
  float dh = std::abs(h - ref.getHue());
  dh = dh - std::floor(dh);
  return std::min(dh, 1.0f - dh);
}

void testKnobK() {
  using D = sbd::r2::Domain;
  const D domains[5] = {D::Wt, D::Fm, D::Cross, D::Mod, D::Neutral};
  const auto ka = sbd::r2::nexusKnobArea(juce::Rectangle<int>(0, 0, tok::nexusMicro.w, tok::nexusMicro.h), sbd::r2::NexusSize::Micro, "LEVEL", 0.0f);
  const auto c = ka.getCentre();
  int hueBad = 0, thin = 0, prop = 0, outside = 0, effBad = 0;
  float thickMin = 1e9f, hueMax = 0.0f, propMax = 0.0f, effKeepMin = 1e9f;
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  for (const D d : domains) {
    const auto zero = knobK(d, 0.0f, true);
    const auto one = knobK(d, 1.0f, true);
    // anneau de l'arc : rayons extrêmes des pixels changés entre 0 et 100 % dans le secteur du haut, où l'index ne passe pas
    const auto all = diffK(zero, one, c);
    const std::pair<float, float> ring{all.topMin - 0.75f, all.topMax + 0.75f};
    const auto full = diffK(zero, one, c, ring);
    // arc à 100 % : épaisseur et couleur de la zone
    const float thick = all.topMax - all.topMin;
    thickMin = std::min(thickMin, thick);
    if (thick < 3.0f || all.thickTop < 3) ++thin, note("epaisseur " + std::to_string(thick) + " px, " + std::to_string(all.thickTop) + " px sur la verticale");
    const auto zone = sbd::r2::domainColour(d);
    if (zone.getSaturation() > 0.15f) {  // une zone neutre (gris) n'a pas de teinte à comparer
      const float hd = hueDistK(full.hx, full.hy, zone);
      hueMax = std::max(hueMax, hd);
      if (hd > 0.03f || full.sat / std::max(1, full.n) < zone.getSaturation() * 0.9) ++hueBad, note("teinte a " + std::to_string(hd) + " de la zone");
    }
    // longueur proportionnelle à la valeur de base (pixels de l'anneau)
    for (const float n : {0.25f, 0.5f, 0.75f}) {
      const auto part = diffK(zero, knobK(d, n, true), c, ring);
      const float ratio = static_cast<float>(part.n) / static_cast<float>(std::max(1, full.n));
      propMax = std::max(propMax, std::abs(ratio - n));
      if (std::abs(ratio - n) > 0.06f) ++prop, note("longueur " + std::to_string(ratio) + " pour une valeur de " + std::to_string(n));
    }
    // corps, bord et index inchangés : entre le rendu R1 et le rendu vif, seuls des pixels de l'anneau de l'arc changent
    for (const float n : {0.0f, 0.5f, 1.0f}) {
      const auto dv = diffK(knobK(d, n, false), knobK(d, n, true), c);
      if (dv.n > 0 && (dv.rMin < ring.first || dv.rMax > ring.second)) ++outside, note("pixels modifies hors de l'anneau de l'arc (rayon " + std::to_string(dv.rMin) + " a " + std::to_string(dv.rMax) + ", anneau " + std::to_string(ring.first) + " a " + std::to_string(ring.second) + ")");
    }
    // repère Effective distinct de la base : présent, et pas moins visible que sur le rendu R1 (au-dessus et au-dessous de la base)
    for (const float e : {0.75f, 0.15f}) {
      const int vividN = diffK(knobK(d, 0.45f, true), knobK(d, 0.45f, true, e), c).n;
      const int r1N = diffK(knobK(d, 0.45f, false), knobK(d, 0.45f, false, e), c).n;
      const float keep = static_cast<float>(vividN) / static_cast<float>(std::max(1, r1N));
      effKeepMin = std::min(effKeepMin, keep);
      if (vividN < 4 || keep < 0.9f) ++effBad, note("repere Effective : " + std::to_string(vividN) + " pixels francs avec l'arc vif, " + std::to_string(r1N) + " sur le rendu R1");
    }
  }
  // dans la vue : toute commande rotative porte l'arc vif
  int rot = 0, notVivid = 0;
  {
    RigK rig;
    if (rig.m != nullptr) {
      sizeK(rig, 1440, 900);
      carrierSelfLoopK(rig);
      for (auto* b : boundK(rig))
        if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent()); cc != nullptr && cc->form() == Form::Rotary) {
          ++rot;
          notVivid += cc->vividArc() ? 0 : 1;
        }
    }
  }
  const bool ok = hueBad == 0 && thin == 0 && prop == 0 && outside == 0 && effBad == 0 && rot > 0 && notVivid == 0;
  TK_CHECK(ok);
  tk::result("RK-KNOB-01", ok,
             "arc de valeur du NEXUS Micro, mesure sur le rendu pour 5 zones (WT, FM, CROSS, MOD, neutre) : epaisseur a 100 %% %.1f px au moins (3 demandes), trop fin %d ; teinte a "
             "%.3f de celle de la zone au plus (0,03 admis), ecarts %d ; longueur pour 25, 50 et 75 %% : ecart maximal %.3f (0,06 admis), ecarts %d ; pixels changes hors de l'anneau "
             "de l'arc entre rendu R1 et rendu vif (corps, bord, index) %d ; repere Effective absent ou moins visible que sur le rendu R1 %d (au pire %.2f de ses pixels francs ; 0,90 demande) ; dans la vue : %d "
             "commandes rotatives, sans arc vif %d%s%s",
             static_cast<double>(thickMin), thin, static_cast<double>(hueMax), hueBad, static_cast<double>(propMax), prop, outside, effBad, static_cast<double>(effKeepMin), rot, notVivid,
             first.empty() ? "" : " ; premier : ", first.c_str());
}

}  // namespace

void testR2KSkeleton() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-2, ossature]\n");
  testLayout2K();
  testControlsK();
  testKnobK();
  testFiltersK();
}

// ================================================================ K-4 : RK-PRISM-01
namespace {
struct AnyGestK : juce::AudioProcessorParameter::Listener {
  int gestures = 0, changes = 0;
  void parameterValueChanged(int, float) override { ++changes; }
  void parameterGestureChanged(int, bool) override { ++gestures; }
};
}  // namespace

void testR2KPrism() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-4, prisme]\n");
  RigK rig;
  auto* prism = rig.find<PrismScreen>();
  if (prism == nullptr) {
    tk::result("RK-PRISM-01", false, "prisme indisponible dans la nouvelle vue");
    return;
  }
  const auto look = [&](int n = 1) {
    for (int k = 0; k < n; ++k) {
      rig.blocks(1);
      rig.m->refreshNow();
    }
  };
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  // ---- (a) sur des formes exactes de trois banques : amplitudes = specMag à 1 % près ; la forme de face = échantillons
  //          stockés ; chaque sinusoïde tracée est la composante de la forme stockée (projection sur elle = son amplitude)
  int shapes = 0, magBad = 0, frontBad = 0, sineBad = 0, notExact = 0;
  double magWorst = 0.0, frontWorst = 0.0, sineWorst = 0.0;
  const struct {
    const char* id;
    float x, y;
  } cases[6] = {{"factory:saw", 0.0f, 0.0f}, {"factory:pwm", 0.0f, 0.0f}, {"factory:pwm", 1.0f, 0.0f}, {"factory:harmonic", 0.0f, 0.0f},
                {"factory:harmonic", 1.0f, 1.0f}, {"factory:harmonic", 5.0f / 15.0f, 2.0f / 3.0f}};
  for (const auto& cse : cases) {
    rig.p->setBank(cse.id);
    rig.set(ParamId::WtX, cse.x);
    rig.set(ParamId::WtY, cse.y);
    look(40);  // le lissage du réglage est passé : la position publiée est la position demandée
    const auto bank = resolveBank(cse.id);
    const auto& md = prism->model();
    if (bank == nullptr) {
      ++notExact, note(std::string("banque introuvable : ") + cse.id);
      continue;
    }
    ++shapes;
    const int wave = static_cast<int>(std::lround(cse.y * static_cast<float>(bank->ny() - 1))) * bank->nx() + static_cast<int>(std::lround(cse.x * static_cast<float>(bank->nx() - 1)));
    int dom = 0;
    for (int k = 1; k < 4; ++k)
      if (md.weights[k] > md.weights[dom]) dom = k;
    if (!md.exact || md.waves[dom] != wave || md.nx != bank->nx() || md.ny != bank->ny()) {
      ++notExact, note(std::string(cse.id) + " : forme " + std::to_string(md.waves[dom]) + " au lieu de " + std::to_string(wave) + (md.exact ? "" : ", position non exacte"));
      continue;
    }
    float ref = 0.0f;  // l'écart d'amplitude se rapporte à la plus forte harmonique de la forme
    for (int h = 1; h <= PrismModel::kHarmonics; ++h) ref = std::max(ref, bank->specMag(wave)[h - 1]);
    for (int h = 1; h <= PrismModel::kHarmonics; ++h) {
      const double want = bank->specMag(wave)[h - 1], got = md.mag[static_cast<size_t>(h - 1)];
      const double err = std::abs(got - want) / std::max(1e-9, std::max(want, 0.01 * static_cast<double>(ref)));
      magWorst = std::max(magWorst, err);
      if (err > 0.01) ++magBad, note(std::string(cse.id) + " harmonique " + std::to_string(h) + " : " + std::to_string(got) + " au lieu de " + std::to_string(want));
      // projection de la forme stockée (2048 échantillons) sur la sinusoïde tracée, prolongée à tous les échantillons
      double proj = 0.0;
      const double ph = md.phase[static_cast<size_t>(h - 1)];
      for (int n = 0; n < WtBank::kLength; ++n) proj += bank->sample(wave, 0, n) * std::cos(2.0 * 3.14159265358979323846 * h * n / WtBank::kLength + ph);
      proj *= 2.0 / WtBank::kLength;
      const double se = std::abs(proj - want) / std::max(1e-9, std::max(want, 0.01 * static_cast<double>(ref)));
      if (want > 0.01 * ref) sineWorst = std::max(sineWorst, se);
      if (want > 0.01 * ref && se > 0.01) ++sineBad, note(std::string(cse.id) + " harmonique " + std::to_string(h) + " : phase tracee, projection " + std::to_string(proj) + " au lieu de " + std::to_string(want));
      // la valeur tracée au point p est bien cette sinusoïde
      for (int pnt : {0, 7, 100, PrismModel::kPoints - 1}) {
        const double v = got * std::cos(2.0 * 3.14159265358979323846 * h * (pnt * PrismModel::kStep) / WtBank::kLength + ph);
        if (std::abs(v - md.harmonic(h, pnt)) > 1e-3 * std::max(1.0, static_cast<double>(ref))) ++sineBad, note(std::string(cse.id) + " harmonique " + std::to_string(h) + " : valeur tracee au point " + std::to_string(pnt));
      }
    }
    for (int pnt = 0; pnt < PrismModel::kPoints; ++pnt) {
      const double want = bank->sample(wave, 0, (pnt * PrismModel::kStep) % WtBank::kLength), got = md.front[static_cast<size_t>(pnt)];
      frontWorst = std::max(frontWorst, std::abs(got - want));
      if (std::abs(got - want) > 1e-4) ++frontBad, note(std::string(cse.id) + " forme de face, point " + std::to_string(pnt) + " : " + std::to_string(got) + " au lieu de " + std::to_string(want));
    }
    // de face, la forme est tracée telle quelle : abscisses croissantes, ordonnée proportionnelle à l'échantillon
  }
  // ---- (b) rotation à la souris : aucun geste ni changement de paramètre ; double-clic : de face
  std::vector<std::unique_ptr<AnyGestK>> ls;
  for (auto* q : rig.p->getParameters()) {
    ls.push_back(std::make_unique<AnyGestK>());
    q->addListener(ls.back().get());
  }
  const auto c0 = prism->getLocalBounds().getCentre().toFloat();
  const float a0 = prism->angleDegrees();
  prism->mouseDown(mouseK(*prism, c0, c0, false, false));
  prism->mouseDrag(mouseK(*prism, c0 + juce::Point<float>(50.0f, 0.0f), c0, false, true));
  prism->mouseUp(mouseK(*prism, c0 + juce::Point<float>(50.0f, 0.0f), c0, false, true));
  const float a1 = prism->angleDegrees();
  prism->mouseDown(mouseK(*prism, c0, c0, false, false));
  prism->mouseDrag(mouseK(*prism, c0 + juce::Point<float>(900.0f, 0.0f), c0, false, true));
  prism->mouseUp(mouseK(*prism, c0 + juce::Point<float>(900.0f, 0.0f), c0, false, true));
  const float a2 = prism->angleDegrees();
  // de profil : tous les points d'une harmonique ont la même abscisse (une barre), chaque harmonique a la sienne
  bool profile = a2 == 90.0f;
  for (int h = 1; h <= PrismModel::kHarmonics && profile; ++h) {
    profile = std::abs(prism->project(0, static_cast<float>(h), 0.0f).x - prism->project(PrismModel::kPoints - 1, static_cast<float>(h), 0.0f).x) < 0.01f;
    if (h > 1) profile = profile && prism->project(0, static_cast<float>(h), 0.0f).x > prism->project(0, static_cast<float>(h - 1), 0.0f).x + 1.0f;
  }
  prism->mouseDoubleClick(mouseK(*prism, c0, c0, false, false, 2));
  const float a3 = prism->angleDegrees();
  // de face : toutes les profondeurs se superposent, les abscisses suivent le temps
  bool face = a3 == 0.0f;
  for (int pnt : {0, 50, PrismModel::kPoints - 1})
    face = face && std::abs(prism->project(pnt, 0.0f, 0.0f).x - prism->project(pnt, static_cast<float>(PrismModel::kHarmonics), 0.0f).x) < 0.01f;
  face = face && prism->project(PrismModel::kPoints - 1, 0.0f, 0.0f).x > prism->project(0, 0.0f, 0.0f).x + 50.0f;
  int gest = 0, chg = 0;
  {
    int k = 0;
    for (auto* q : rig.p->getParameters()) {
      gest += ls[static_cast<size_t>(k)]->gestures;
      chg += ls[static_cast<size_t>(k)]->changes;
      q->removeListener(ls[static_cast<size_t>(k)].get());
      ++k;
    }
  }
  const bool rot = std::abs(a0 - PrismScreen::kDefaultAngle) < 1e-3f && std::abs(a1 - (a0 + 30.0f)) < 0.01f && profile && face && gest == 0 && chg == 0;
  // ---- (c) repeint seulement si la banque, la position ou l'angle change
  look(40);
  const int r0 = prism->repaintsAsked();
  look(30);
  const int idle = prism->repaintsAsked() - r0;
  rig.set(ParamId::WtX, 0.2f);
  look(40);
  const int onPos = prism->repaintsAsked() - r0 - idle;
  const int r1 = prism->repaintsAsked();
  look(30);
  const int idle2 = prism->repaintsAsked() - r1;
  rig.p->setBank("factory:pwm");
  look(4);
  const int onBank = prism->repaintsAsked() - r1 - idle2;
  const int r2 = prism->repaintsAsked();
  prism->mouseDown(mouseK(*prism, c0, c0, false, false));
  prism->mouseDrag(mouseK(*prism, c0 + juce::Point<float>(20.0f, 0.0f), c0, false, true));
  prism->mouseUp(mouseK(*prism, c0 + juce::Point<float>(20.0f, 0.0f), c0, false, true));
  const int onAngle = prism->repaintsAsked() - r2;
  const int r3 = prism->repaintsAsked();
  look(30);
  const int idle3 = prism->repaintsAsked() - r3;
  // REACTIVE OFF : la position montrée est le réglage ; au repos, toujours aucun repeint
  DisplayPrefs::setReactive(false);
  look(3);
  const bool offBase = !prism->playedShown();
  const int r4 = prism->repaintsAsked();
  look(20);
  const int idleOff = prism->repaintsAsked() - r4;
  DisplayPrefs::setReactive(true);
  look(2);
  const bool paintOk = idle == 0 && idle2 == 0 && idle3 == 0 && idleOff == 0 && onPos >= 1 && onBank >= 1 && onAngle == 1 && offBase;
  const bool ok = shapes == 6 && notExact == 0 && magBad == 0 && frontBad == 0 && sineBad == 0 && rot && paintOk;
  TK_CHECK(ok);
  tk::result("RK-PRISM-01", ok,
             "prisme, %d formes exactes de 3 banques (6 attendues ; position non exacte %d) : amplitude affichee des harmoniques 1 a %d contre specMag, ecarts au-dela de 1 %% %d (pire %.4f) ; "
             "forme de face contre les echantillons stockes, ecarts %d (pire %.6f) ; chaque sinusoide tracee = composante de la forme stockee, ecarts %d (pire %.4f) ; rotation a la "
             "souris : angle d'ouverture %.0f, +50 px = %.0f, butee %.0f (profil : une barre par harmonique %d), double-clic %.0f (face %d), gestes de parametre %d, changements de "
             "parametre %d ; repeints : au repos %d, %d, %d ; apres un changement de position %d, de banque %d, d'angle %d ; REACTIVE OFF : reglage montre %d, au repos %d%s%s",
             shapes, notExact, PrismModel::kHarmonics, magBad, magWorst, frontBad, frontWorst, sineBad, sineWorst, static_cast<double>(a0), static_cast<double>(a1), static_cast<double>(a2),
             profile ? 1 : 0, static_cast<double>(a3), face ? 1 : 0, gest, chg, idle, idle2, idle3, onPos, onBank, onAngle, offBase ? 1 : 0, idleOff, first.empty() ? "" : " ; premier : ",
             first.c_str());
}

// ================================================================ K-5 : RK-FM-01
void testR2KFmWave() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-5, onde FM]\n");
  RigK rig;
  auto* fm = rig.find<FmWaveScreen>();
  if (fm == nullptr) {
    tk::result("RK-FM-01", false, "ecran de l'onde FM indisponible dans la nouvelle vue");
    return;
  }
  fm->setClock([&rig] { return rig.simMs; });
  auto& tel = rig.p->telemetry();
  std::string first;
  const auto note = [&](const std::string& t) {
    if (first.empty()) first = t;
  };
  // patch de contrôle : une porteuse sinus seule, sans route ; le nuage doit être deux périodes d'une sinusoïde, et
  // toutes les traces calées pareil (nuage confondu)
  {
    std::vector<RouteTable::Op> ops;
    for (const auto& r : rig.p->currentRoutes()) ops.push_back(RouteTable::Op::remove(r.id));
    rig.p->applyTopology(ops);
  }
  rig.set(ParamId::CrossMaster, 0.0f);
  rig.set(ParamId::Op1Level, 1.0f);
  rig.set(ParamId::Op2Level, 0.0f);
  rig.set(ParamId::Op3Level, 0.0f);
  rig.set(ParamId::Op4Level, 0.0f);
  rig.set(ParamId::Op1Ratio, 1.0f);
  rig.set(ParamId::AmpSustain, 1.0f);
  const auto run = [&](int blocks, bool noteOn = false) {
    for (int k = 0; k < blocks; ++k) {
      rig.blocks(1, noteOn && k == 0);
      rig.m->refreshNow();
    }
  };
  run(1, true);
  const bool askedOn = fm->captureWanted() && tel.netScopeWanted.load();
  run(600);  // 3,2 s : régime établi du tambour
  const int steady = static_cast<int>(fm->traces().size());
  const bool measured = fm->sourceText().startsWith("measured FM engine") && !fm->sourceText().containsIgnoreCase("calcul");
  // (a) chaque trace = deux périodes d'une sinusoïde (écart relatif efficace) ; traces confondues entre elles
  double sineWorst = 0.0, spread = 0.0;
  const auto& tr = fm->traces();
  for (const auto& t : tr) {
    double best = 1e9;
    for (int k = 0; k < 360; ++k) {
      const double ph = 2.0 * 3.14159265358979323846 * k / 360.0;
      double e = 0.0, n = 0.0, xy = 0.0, yy = 0.0;
      for (int j = 0; j < FmWaveScreen::kPoints; ++j) {
        const double y = std::sin(2.0 * 2.0 * 3.14159265358979323846 * j / (FmWaveScreen::kPoints - 1) + ph);
        xy += t.v[static_cast<size_t>(j)] * y, yy += y * y;
      }
      const double g = xy / yy;
      for (int j = 0; j < FmWaveScreen::kPoints; ++j) {
        const double y = g * std::sin(2.0 * 2.0 * 3.14159265358979323846 * j / (FmWaveScreen::kPoints - 1) + ph);
        e += (t.v[static_cast<size_t>(j)] - y) * (t.v[static_cast<size_t>(j)] - y), n += static_cast<double>(t.v[static_cast<size_t>(j)]) * t.v[static_cast<size_t>(j)];
      }
      if (n > 0.0) best = std::min(best, std::sqrt(e / n));
    }
    sineWorst = std::max(sineWorst, best);
    for (int j = 0; j < FmWaveScreen::kPoints; ++j) spread = std::max(spread, static_cast<double>(std::abs(t.v[static_cast<size_t>(j)] - tr.front().v[static_cast<size_t>(j)])));
  }
  const bool cloudOk = steady >= 11 && steady <= 13 && sineWorst < 0.02 && spread < 0.02;
  if (!cloudOk) note("nuage : " + std::to_string(steady) + " traces, ecart a la sinusoide " + std::to_string(sineWorst) + ", ecart entre traces " + std::to_string(spread));
  // (b) durée de vie d'une trace : de sa naissance à sa disparition, horloge injectée (pas de 5,3 ms)
  double life = -1.0, bornAt = -1.0;
  float alphaPrev = 2.0f;
  bool alphaDown = true;
  {
    const double target = tr.empty() ? -1.0 : tr.back().born;
    bornAt = target;
    for (int k = 0; k < 600 && life < 0.0; ++k) {
      run(1);
      bool found = false;
      for (const auto& t : fm->traces())
        if (t.born == target) {
          found = true;
          const float al = fm->traceAlpha(t);
          alphaDown = alphaDown && al <= alphaPrev + 1e-6f;
          alphaPrev = al;
        }
      if (!found) life = rig.simMs - target;
    }
  }
  const bool lifeOk = life >= 0.9 * FmWaveScreen::kLifeMs && life <= 1.1 * FmWaveScreen::kLifeMs && alphaDown && alphaPrev < 0.02f;
  if (!lifeOk) note("duree de vie " + std::to_string(life) + " ms");
  // (c) cadence : 20 images par seconde tant que le tambour tourne
  const int r0 = fm->repaintsAsked();
  const double t0 = rig.simMs;
  run(188);  // 1 s
  const double fps = (fm->repaintsAsked() - r0) * 1000.0 / (rig.simMs - t0);
  const bool fpsOk = fps >= 17.0 && fps <= 23.0;
  // (d) pivot à la souris : aucun geste ni changement de paramètre ; double-clic : de face
  std::vector<std::unique_ptr<AnyGestK>> ls;
  for (auto* q : rig.p->getParameters()) {
    ls.push_back(std::make_unique<AnyGestK>());
    q->addListener(ls.back().get());
  }
  const auto c0 = fm->getLocalBounds().getCentre().toFloat();
  const float pv0 = fm->pivotDegrees();
  fm->mouseDown(mouseK(*fm, c0, c0, false, false));
  fm->mouseDrag(mouseK(*fm, c0 + juce::Point<float>(40.0f, 0.0f), c0, false, true));
  fm->mouseUp(mouseK(*fm, c0 + juce::Point<float>(40.0f, 0.0f), c0, false, true));
  const float pv1 = fm->pivotDegrees();
  fm->mouseDoubleClick(mouseK(*fm, c0, c0, false, false, 2));
  const float pv2 = fm->pivotDegrees();
  int gest = 0, chg = 0;
  {
    int k = 0;
    for (auto* q : rig.p->getParameters()) {
      gest += ls[static_cast<size_t>(k)]->gestures;
      chg += ls[static_cast<size_t>(k)]->changes;
      q->removeListener(ls[static_cast<size_t>(k)].get());
      ++k;
    }
  }
  const bool pivotOk = std::abs(pv0 - FmWaveScreen::kDefaultPivot) < 1e-3f && std::abs(pv1 - (pv0 + 20.0f)) < 0.01f && pv2 == 0.0f && gest == 0 && chg == 0;
  // (e) REACTIVE OFF : tambour arrêté, aucune capture demandée au moteur, aucun repeint
  DisplayPrefs::setReactive(false);
  run(2);
  const bool offStop = fm->traces().empty() && !fm->running() && !tel.netScopeWanted.load() && fm->sourceText().contains("OFF");
  const int rOff = fm->repaintsAsked();
  run(40);
  const int idleOff = fm->repaintsAsked() - rOff;
  DisplayPrefs::setReactive(true);
  run(2);
  // (f) sans note : le nuage s'éteint en 2 s, puis aucun repeint
  {
    juce::MidiBuffer off;
    off.addEvent(juce::MidiMessage::noteOff(1, 48), 0);
    rig.buf.clear();
    rig.p->processBlock(rig.buf, off);
    rig.simMs += 256.0 * 1000.0 / 48000.0;
  }
  run(800);  // 4,3 s : relâchement et péremption
  const int rRest = fm->repaintsAsked();
  run(60);
  const int idleRest = fm->repaintsAsked() - rRest;
  const bool restOk = fm->traces().empty() && idleRest == 0;
  // (g) espace quitté et éditeur fermé : plus aucune capture demandée
  rig.m->showSpace(1);
  rig.m->refreshNow();
  const bool hideOff = !tel.netScopeWanted.load();
  rig.m->showSpace(0);
  run(2, true);
  const bool backOn = tel.netScopeWanted.load();
  rig.close();
  const bool closeOff = !tel.netScopeWanted.load();
  const bool ok = askedOn && measured && cloudOk && lifeOk && fpsOk && pivotOk && offStop && idleOff == 0 && restOk && hideOff && backOn && closeOff;
  TK_CHECK(ok);
  tk::result("RK-FM-01", ok,
             "onde FM mesuree : capture demandee au moteur a l'affichage %d, mention \"measured\" %d ; porteuse sinus seule : %d traces en regime (12 attendues), ecart a deux "
             "periodes de sinusoide %.4f (0,02 admis), ecart entre traces %.4f (0,02 admis) ; duree de vie d'une trace %.0f ms (2000 +/- 10 %%), opacite decroissante %d ; %.1f "
             "images par seconde en marche (20 visees) ; pivot : depart %.0f, +40 px = %.0f, double-clic %.0f, gestes %d, changements de parametre %d ; REACTIVE OFF : arrete et "
             "capture coupee %d, %d repeint sur 40 ; sans note : nuage eteint et %d repeint sur 60 ; espace quitte : capture coupee %d, retour %d ; editeur ferme : capture coupee %d%s%s",
             askedOn ? 1 : 0, measured ? 1 : 0, steady, sineWorst, spread, life, alphaDown ? 1 : 0, fps, static_cast<double>(pv0), static_cast<double>(pv1), static_cast<double>(pv2), gest,
             chg, offStop ? 1 : 0, idleOff, idleRest, hideOff ? 1 : 0, backOn ? 1 : 0, closeOff ? 1 : 0, first.empty() ? "" : " ; premier : ", first.c_str());
  (void)bornAt;
}

// ================================================================ K-6 : RK-CORE-01
void testR2KCrossFigure() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-6, figure croisee]\n");
  RigK rig;
  auto* cf = rig.find<CrossFigure>();
  if (cf == nullptr) {
    tk::result("RK-CORE-01", false, "figure croisee indisponible dans la nouvelle vue");
    return;
  }
  cf->setClock([&rig] { return rig.simMs; });
  auto& tel = rig.p->telemetry();
  const auto run = [&](int blocks, bool noteOn = false) {
    for (int k = 0; k < blocks; ++k) {
      rig.blocks(1, noteOn && k == 0);
      rig.m->refreshNow();
    }
  };
  auto* pf = rig.p->getParameters()[idx(ParamId::CrossFwd)];
  auto* pr = rig.p->getParameters()[idx(ParamId::CrossRev)];
  GestK gf, gr;
  pf->addListener(&gf);
  pr->addListener(&gr);
  // (a) glisser : horizontale = WT>FM, verticale = FM>WT ; un geste hôte chacun ; Maj fin ; double-clic : défauts
  const auto a = cf->plotBox();
  const auto at = [&](float fx, float fy) { return juce::Point<float>(a.getX() + fx * a.getWidth(), a.getBottom() - fy * a.getHeight()); };
  const auto p0 = at(0.30f, 0.40f), p1 = at(0.65f, 0.20f);
  cf->mouseDown(mouseK(*cf, p0, p0, false, false));
  const bool midOpen = gf.open == 1 && gr.open == 1 && cf->inGesture();
  cf->mouseDrag(mouseK(*cf, p1, p0, false, true));
  cf->mouseUp(mouseK(*cf, p1, p0, false, true));
  const bool drag = midOpen && gf.begins == 1 && gf.ends == 1 && gr.begins == 1 && gr.ends == 1 && std::abs(rig.base(ParamId::CrossFwd) - 0.65f) < 0.01f &&
                    std::abs(rig.base(ParamId::CrossRev) - 0.20f) < 0.01f && !cf->inGesture();
  const float fs = rig.base(ParamId::CrossFwd), rs = rig.base(ParamId::CrossRev);
  const auto s0 = at(0.5f, 0.5f), s1 = s0 + juce::Point<float>(0.2f * a.getWidth(), -0.2f * a.getHeight());
  cf->mouseDown(mouseK(*cf, s0, s0, true, false));
  cf->mouseDrag(mouseK(*cf, s1, s0, true, true));
  const float dF = rig.base(ParamId::CrossFwd) - fs, dR = rig.base(ParamId::CrossRev) - rs;
  cf->mouseUp(mouseK(*cf, s1, s0, true, true));
  const bool fine = std::abs(dF - 0.02f) < 0.002f && std::abs(dR - 0.02f) < 0.002f && gf.begins == 2 && gf.ends == 2;
  cf->mouseDoubleClick(mouseK(*cf, s0, s0, false, false, 2));
  const auto defv = [](juce::AudioProcessorParameter* q) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(q);
    return hp != nullptr ? hp->convertFrom0to1(hp->getDefaultValue()) : -1.0f;
  };
  const bool dbl = std::abs(rig.base(ParamId::CrossFwd) - defv(pf)) < 1e-5f && std::abs(rig.base(ParamId::CrossRev) - defv(pr)) < 1e-5f && gf.open == 0 && gr.open == 0;
  // (b) les trois boutons du SYMBIOTIC CORE pilotent cross.fwd, cross.rev, cross.master
  int knobs = 0;
  for (const auto id : {ParamId::CrossFwd, ParamId::CrossRev, ParamId::CrossMaster}) {
    ContinuousControl* found = nullptr;
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (auto* cc = dynamic_cast<ContinuousControl*>(&c); cc != nullptr && cc->boundId() == id && cc->getParentComponent() == cf->getParentComponent()) found = cc;
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*rig.m->currentView());
    if (found == nullptr) continue;
    found->userSet(0.42f);
    run(1);
    knobs += std::abs(rig.base(id) - 0.42f) < 1e-4f ? 1 : 0;
    found->userSet(1.0f);
    run(1);
  }
  // (c) la figure est faite des signaux mesurés : chaque point est un couple (WT, FM) publié au même indice. Vérifié au
  // moment où chaque fenêtre entre dans la figure (les anneaux ne gardent que 4096 échantillons ; depuis K-7, un son stable
  // n'ajoute plus de fenêtre, RK-COST-01)
  int latestForeign = 0, verified = 0;
  std::uint32_t lastStart = 0xffffffffu;
  const auto verify = [&] {
    const auto& wv = cf->windows();
    if (wv.empty() || wv.back().start == lastStart) return;
    const auto& w = wv.back();
    lastStart = w.start;
    ++verified;
    for (int j = 0; j < CrossFigure::kPoints; ++j) {
      bool hit = false;
      for (std::uint32_t i = w.start; i <= w.start + static_cast<std::uint32_t>(ScopeRing::kSize) && !hit; ++i)
        hit = tel.wtScope.data[i % ScopeRing::kSize].load() == w.x[static_cast<size_t>(j)] && tel.fmScope.data[i % ScopeRing::kSize].load() == w.y[static_cast<size_t>(j)];
      latestForeign += hit ? 0 : 1;
    }
  };
  for (int k = 0; k < 201; ++k) {  // ~1 s de son
    rig.blocks(1, k == 0);
    rig.m->refreshNow();
    verify();
  }
  const auto& ws = cf->windows();
  const int nWin = static_cast<int>(ws.size()), points = nWin * CrossFigure::kPoints;  // relevés maintenant : la traîne se vide plus loin
  const bool measured = cf->sourceText().startsWith("measured engines") && !cf->sourceText().containsIgnoreCase("calcul") && !cf->sourceText().containsIgnoreCase("computed");
  const bool figureOk = !ws.empty() && verified > 0 && latestForeign == 0 && measured && tel.netScopeWanted.load();
  // (d) plus aucun anneau décoratif : aucun ancien afficheur du SYMBIOTIC CORE (CorePad) dans la vue
  int oldPads = 0;
  {
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      if (dynamic_cast<CorePad*>(&c) != nullptr && dynamic_cast<CrossFigure*>(&c) == nullptr) ++oldPads;  // la figure est le pad du Core depuis K-7
      for (auto* ch : c.getChildren()) walk(*ch);
    };
    walk(*rig.m->currentView());
  }
  // (e) aucun repeint au repos (note relâchée, traîne vidée) ; REACTIVE OFF : rien, aucune capture demandée
  {
    juce::MidiBuffer off;
    off.addEvent(juce::MidiMessage::noteOff(1, 48), 0);
    rig.buf.clear();
    rig.p->processBlock(rig.buf, off);
  }
  run(800);
  const int r0 = cf->repaintsAsked();
  run(60);
  const int idle = cf->repaintsAsked() - r0;
  DisplayPrefs::setReactive(false);
  run(2);
  const bool off = cf->windows().empty() && !tel.netScopeWanted.load();
  const int r1 = cf->repaintsAsked();
  run(30);
  const int idleOff = cf->repaintsAsked() - r1;
  DisplayPrefs::setReactive(true);
  run(2);
  // (f) aucun geste laissé ouvert au masquage ni à la fermeture
  const auto c0 = cf->plotBox().getCentre();
  cf->mouseDown(mouseK(*cf, c0, c0, false, false));
  const bool opened = gf.open == 1 && gr.open == 1;
  rig.m->showSpace(1);
  rig.m->refreshNow();
  const bool hide = opened && gf.open == 0 && gr.open == 0 && !tel.netScopeWanted.load();
  rig.m->showSpace(0);
  rig.m->refreshNow();
  cf = rig.find<CrossFigure>();
  bool close = false;
  if (cf != nullptr) {
    cf->mouseDown(mouseK(*cf, c0, c0, false, false));
    const bool op2 = gf.open == 1 && gr.open == 1;
    rig.close();
    close = op2 && gf.open == 0 && gr.open == 0 && gf.begins == gf.ends && gr.begins == gr.ends && !tel.netScopeWanted.load();
  }
  pf->removeListener(&gf);
  pr->removeListener(&gr);
  const bool ok = drag && fine && dbl && knobs == 3 && figureOk && oldPads == 0 && idle == 0 && off && idleOff == 0 && hide && close;
  TK_CHECK(ok);
  tk::result("RK-CORE-01", ok,
             "figure croisee : glisser horizontale = WT>FM et verticale = FM>WT, un geste hote chacun %d ; Maj dix fois plus fin %d ; double-clic = defauts %d ; boutons WT>FM, FM>WT, "
             "CROSS LVL %d / 3 ; figure mesuree : %d fenetres, %d points, %d fenetres verifiees a leur entree : points absents des anneaux (WT, FM au meme indice) %d, mention \"measured\" %d ; aucune "
             "courbe sans echange (decision) ; ancien afficheur a anneaux %d ; au repos %d repeint sur 60 ; REACTIVE OFF : vide et capture coupee %d, %d repeint sur 30 ; masquage : "
             "geste ferme et capture coupee %d ; fermeture %d",
             drag ? 1 : 0, fine ? 1 : 0, dbl ? 1 : 0, knobs, nWin, points, verified, latestForeign, measured ? 1 : 0, oldPads, idle, off ? 1 : 0, idleOff, hide ? 1 : 0,
             close ? 1 : 0);
}

// ================================================================ K-7 : RK-LAY-01, RK-LAY-03, RK-COST-01
namespace {
struct PlateK {
  std::string name;
  juce::Component* c;
};
std::vector<PlateK> platesK(RigK& rig) {
  std::vector<PlateK> v;
  if (auto* pp = dynamic_cast<PerfParts*>(rig.m->currentView()))
    for (const auto& q : pp->namedParts()) {
      const std::string n(q.name);
      for (const char* pl : {"Prism", "WT", "LFO", "Core", "Monitor", "Movement", "FM wave", "FM", "Operators", "Amp", "Global filter", "Macros", "Balance", "Output"})
        if (n == pl) v.push_back({n, q.comp});
    }
  return v;
}
}  // namespace

void testR2KLayoutAndCost() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-K : K-7, disposition et cout]\n");
  // ---- RK-LAY-01 : 1440 x 900 et 1920 x 1200, Inspector fermé
  {
    RigK rig;
    int plates = 0, overlap = 0, outside = 0, scroll = 0, ctl = 0, hidden = 0, empty = 0;
    std::string first;
    const auto note = [&](const std::string& t) {
      if (first.empty()) first = t;
    };
    if (rig.m != nullptr) {
      carrierSelfLoopK(rig);
      for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}}) {
        sizeK(rig, sz.x, sz.y);
        for (int k = 0; k < 16; ++k) rig.m->refreshNow();
        const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y);
        auto* view = rig.m->currentView();
        auto& vp = rig.m->viewport();
        if (vp.canScrollVertically() || vp.canScrollHorizontally()) ++scroll, note(cfg + " defilement");
        const auto pl = platesK(rig);
        plates += static_cast<int>(pl.size());
        for (size_t a = 0; a < pl.size(); ++a) {
          const auto ra = view->getLocalArea(pl[a].c, pl[a].c->getLocalBounds());
          if (!pl[a].c->isShowing() || !view->getLocalBounds().contains(ra) || ra.isEmpty()) ++outside, note(cfg + " plaque hors vue : " + pl[a].name);
          // aucun emplacement vide : chaque plaque montre au moins un composant
          int shownKids = 0;
          for (auto* ch : pl[a].c->getChildren()) shownKids += ch->isShowing() && !ch->getBounds().isEmpty() ? 1 : 0;
          if (shownKids == 0) ++empty, note(cfg + " plaque vide : " + pl[a].name);
          for (size_t b = a + 1; b < pl.size(); ++b)
            if (ra.intersects(view->getLocalArea(pl[b].c, pl[b].c->getLocalBounds()))) ++overlap, note(cfg + " chevauchement " + pl[a].name + " / " + pl[b].name);
        }
        const auto vis = view->getLocalArea(&vp, vp.getLocalBounds());
        for (auto* b : boundK(rig)) {
          ++ctl;
          auto& c = b->asComponent();
          if (!vis.contains(view->getLocalArea(&c, c.getLocalBounds()))) ++hidden, note(cfg + " commande hors de la zone visible : " + std::string(paramSpec(b->boundId()).stableId));
        }
      }
    }
    const bool ok = rig.m != nullptr && plates == 2 * 14 && overlap == 0 && outside == 0 && scroll == 0 && ctl == 2 * 72 && hidden == 0 && empty == 0;
    TK_CHECK(ok);
    tk::result("RK-LAY-01", ok,
               "1440 x 900 et 1920 x 1200, Inspector ferme : %d plaques (28 attendues), hors vue %d, chevauchements %d, plaques vides %d ; defilement %d ; %d commandes (144 attendues), "
               "hors de la zone visible %d%s%s",
               plates, outside, overlap, empty, scroll, ctl, hidden, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  // ---- RK-LAY-03 : 960 x 640 et 1180 x 760 (règle écrite avant mesure : défilement, tout atteignable)
  {
    RigK rig;
    int ctl = 0, unreachable = 0, overlap = 0, scrolls = 0;
    std::string first;
    if (rig.m != nullptr) {
      carrierSelfLoopK(rig);
      for (const juce::Point<int> sz : {juce::Point<int>{960, 640}, {1180, 760}}) {
        sizeK(rig, sz.x, sz.y);
        for (int k = 0; k < 16; ++k) rig.m->refreshNow();
        const std::string cfg = std::to_string(sz.x) + "x" + std::to_string(sz.y);
        auto* view = rig.m->currentView();
        auto& vp = rig.m->viewport();
        scrolls += vp.canScrollVertically() || vp.canScrollHorizontally() ? 1 : 0;
        const auto ctls = boundK(rig);
        std::vector<juce::Rectangle<int>> boxes;
        for (auto* b : ctls) {
          ++ctl;
          auto& c = b->asComponent();
          const auto r = view->getLocalArea(&c, c.getLocalBounds());
          boxes.push_back(r);
          // atteignable : on fait défiler pour l'amener dans la zone visible, où elle doit tenir entière
          vp.setViewPosition(std::max(0, r.getX() - 8), std::max(0, r.getY() - 8));
          const auto vis = juce::Rectangle<int>(vp.getViewPositionX(), vp.getViewPositionY(), vp.getViewWidth(), vp.getViewHeight());
          if (!view->getLocalBounds().contains(r) || !vis.contains(r)) {
            ++unreachable;
            if (first.empty()) first = cfg + " " + paramSpec(b->boundId()).stableId;
          }
        }
        vp.setViewPosition(0, 0);
        for (size_t a = 0; a < boxes.size(); ++a)
          for (size_t c = a + 1; c < boxes.size(); ++c)
            if (boxes[a].intersects(boxes[c])) {
              ++overlap;
              if (first.empty()) first = cfg + " chevauchement de commandes";
            }
      }
    }
    const bool ok = rig.m != nullptr && ctl == 2 * 72 && unreachable == 0 && overlap == 0 && scrolls == 2;
    TK_CHECK(ok);
    tk::result("RK-LAY-03", ok,
               "960 x 640 et 1180 x 760 (regle : defilement, decision du proprietaire) : %d commandes (144 attendues), inatteignables par defilement %d, chevauchements %d ; "
               "defilement present %d / 2%s%s",
               ctl, unreachable, overlap, scrolls, first.empty() ? "" : " ; premier : ", first.c_str());
  }
  // ---- RK-COST-01 : aucun repeint périodique au repos (hors tambour en REACTIVE), coût de chaque écran mesuré
  {
    RigK rig;
    if (rig.m == nullptr) {
      tk::result("RK-COST-01", false, "editeur indisponible");
      return;
    }
    sizeK(rig, 1440, 900);
    auto* xy = rig.find<XyScope>();
    auto* pr = rig.find<PrismScreen>();
    auto* fw = rig.find<FmWaveScreen>();
    auto* cf = rig.find<CrossFigure>();
    if (xy == nullptr || pr == nullptr || fw == nullptr || cf == nullptr) {
      tk::result("RK-COST-01", false, "ecran introuvable dans la vue en service");
      return;
    }
    for (auto* x : {static_cast<juce::Component*>(xy), static_cast<juce::Component*>(fw), static_cast<juce::Component*>(cf)}) (void)x;
    xy->setClock([&rig] { return rig.simMs; });
    fw->setClock([&rig] { return rig.simMs; });
    cf->setClock([&rig] { return rig.simMs; });
    const auto run = [&](int blocks, bool noteOn = false) {
      for (int k = 0; k < blocks; ++k) {
        rig.blocks(1, noteOn && k == 0);
        rig.m->refreshNow();
      }
    };
    // (a) sans note, réglages immobiles : aucun écran ne repeint
    run(400);
    const int a0[4] = {xy->repaintsAsked(), pr->repaintsAsked(), fw->repaintsAsked(), cf->repaintsAsked()};
    run(60);
    const int idleA[4] = {xy->repaintsAsked() - a0[0], pr->repaintsAsked() - a0[1], fw->repaintsAsked() - a0[2], cf->repaintsAsked() - a0[3]};
    // (b) note tenue, son stable (patch initial, réglages immobiles, aucune modulation) : X-Y, prisme et figure ne
    // repeignent pas ; le tambour tourne (exception écrite au critère)
    rig.set(ParamId::AmpSustain, 1.0f);
    run(1, true);
    run(400);  // 2,1 s : attaque passée, régime établi
    const int b0[4] = {xy->repaintsAsked(), pr->repaintsAsked(), fw->repaintsAsked(), cf->repaintsAsked()};
    run(60);
    const int idleB[4] = {xy->repaintsAsked() - b0[0], pr->repaintsAsked() - b0[1], fw->repaintsAsked() - b0[2], cf->repaintsAsked() - b0[3]};
    // (c) coût de dessin de chaque écran à sa taille de 1440 x 900 (information publiée)
    struct Cost {
      const char* name;
      juce::Component* c;
      Stat st;
    };
    std::vector<Cost> costs{{"ecran X-Y", xy, {}}, {"prisme", pr, {}}, {"onde FM (tambour en marche)", fw, {}}, {"figure croisee", cf, {}}};
    juce::StringArray rows{"ecran;taille;repetitions;mediane_ms;p95_ms"};
    for (auto& c : costs) {
      juce::Image img(juce::Image::ARGB, c.c->getWidth(), c.c->getHeight(), true);
      c.st = timeIt(60, [&] {
        juce::Graphics g(img);
        c.c->paintEntireComponent(g, true);
      });
      rows.add(juce::String(c.name) + ";" + juce::String(c.c->getWidth()) + "x" + juce::String(c.c->getHeight()) + ";60;" + juce::String(c.st.median, 3) + ";" +
               juce::String(c.st.p95, 3));
      tk::info("RK-COST-01 : %s %d x %d : mediane %.3f ms, p95 %.3f ms", c.name, c.c->getWidth(), c.c->getHeight(), c.st.median, c.st.p95);
    }
    if (const char* dir = std::getenv("SBD_B2_OUT"); dir != nullptr && *dir != 0)
      juce::File(juce::String::fromUTF8(dir)).getChildFile("k07-screen-cost.csv").replaceWithText(rows.joinIntoString("\n") + "\n", false, false, "\n");
    const bool drumRuns = idleB[2] > 0 && fw->running();
    const bool ok = idleA[0] == 0 && idleA[1] == 0 && idleA[2] == 0 && idleA[3] == 0 && idleB[0] == 0 && idleB[1] == 0 && idleB[3] == 0 && drumRuns;
    TK_CHECK(ok);
    tk::result("RK-COST-01", ok,
               "repeints sur 60 rafraichissements : sans note X-Y %d, prisme %d, onde FM %d, figure %d ; note tenue, son stable : X-Y %d, prisme %d, figure %d, tambour %d (en marche, "
               "exception du critere) ; cout de dessin (mediane, ms) : X-Y %.3f, prisme %.3f, onde FM %.3f, figure %.3f (k07-screen-cost.csv)",
               idleA[0], idleA[1], idleA[2], idleA[3], idleB[0], idleB[1], idleB[3], idleB[2], costs[0].st.median, costs[1].st.median, costs[2].st.median, costs[3].st.median);
  }
}

// ---------------------------------------------------------------- RK-OFF-01 (retour d'essai du propriétaire, 2026-12-02)
// Critère enregistré avant mesure : un bouton sans effet (capuchon rouge) affiche « OFF » dans sa fenêtre ; pendant le
// geste ou la saisie, la valeur réglée revient ; un bouton actif, ou inactif sans capuchon rouge, garde sa valeur ; et
// dans la nouvelle PERFORMANCE réelle, au moins un bouton passe bien à l'état « sans effet » avec capuchon rouge.
void testR2KOffText() {
  std::fprintf(stderr, "[R2-K : affichage OFF sous un bouton sans effet]\n");
  sbd::r2::NexusView v;
  v.valueText = "0.50";
  int bad = 0;
  std::string why;
  auto expect = [&](bool inactive, bool cap, bool pressed, bool entry, const juce::String& want) {
    v.inactive = inactive;
    v.inactiveRedCap = cap;
    v.entry = entry;
    const auto got = sbd::r2::nexusShownValue(v, pressed);
    if (got != want) ++bad, why += " [" + got.toStdString() + " au lieu de " + want.toStdString() + "]";
  };
  expect(true, true, false, false, "OFF");
  expect(true, true, true, false, "0.50");
  expect(true, true, false, true, "0.50_");
  expect(false, true, false, false, "0.50");
  expect(true, false, false, false, "0.50");
  // nouvelle PERFORMANCE réelle : filtre WT coupé -> CUTOFF et RES sans effet, capuchon rouge
  RigK rig;
  int capped = 0;
  if (rig.m != nullptr) {
    sizeK(rig, 1440, 900);
    rig.set(ParamId::FltWtType, 0.0f);
    rig.blocks(2);
    rig.m->refreshNow();
    for (auto* b : boundK(rig))
      if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent()); cc != nullptr && cc->inactive() && cc->inactiveRedCap()) ++capped;
  }
  const bool ok = bad == 0 && capped > 0;
  TK_CHECK(ok);
  tk::result("RK-OFF-01", ok, "fenetre d'un bouton sans effet : 5 cas, %d ecart(s)%s ; PERFORMANCE reelle, filtre WT coupe : %d bouton(s) sans effet a capuchon rouge (> 0)",
             bad, why.c_str(), capped);
}
