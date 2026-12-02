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
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/MainEditor.h"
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
    for (const juce::Point<int> sz : {juce::Point<int>{1440, 900}, {1920, 1200}, {1180, 760}}) {
      host.setBounds(0, 0, sz.x, sz.y);
      m->setBounds(0, 0, sz.x, sz.y);
      m->showSpace(0);
      m->refreshLayout();
      for (int k = 0; k < 60; ++k) {
        buf.clear();
        juce::MidiBuffer midi;
        if (k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
        p->processBlock(buf, midi);
        if (k % 15 == 14) m->refreshNow();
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
