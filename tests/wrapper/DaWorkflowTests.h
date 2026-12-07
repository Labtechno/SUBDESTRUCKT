#pragma once
#include "ui/MatrixPage.h"
#include "ui/ModEditors.h"
#include "ui/CurveEditors.h"

// Integration checks for the approved workflow. Run on the real JUCE editor;
// no duplicate model, no mocked layout or preset changes during navigation.
static int testDayWorkflow(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), help(".txt"), midi(".txt");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(help.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) return 1;
  juce::Component host;
  host.setBounds(0, 0, 1440, 1000);
  host.addToDesktop(0);
  host.setVisible(true);
  host.addAndMakeVisible(*m);
  juce::File out{juce::String(directory)};
  out.createDirectory();
  int failures = 0;
  auto check = [&](bool ok, const char* name) {
    std::printf("DAY-WORKFLOW %s %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok) ++failures;
  };
  auto visit = [&](auto&& fn) {
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) {
      fn(c);
      for (auto* child : c.getChildren()) walk(*child);
    };
    walk(*m);
  };
  auto save = [&](juce::Component& c, const juce::String& name) {
    auto img = c.createComponentSnapshot(c.getLocalBounds(), true, 1.0f);
    auto stream = out.getChildFile(name + ".png").createOutputStream();
    if (stream) juce::PNGImageFormat().writeImageToStream(img, *stream);
  };
  std::vector<ParamId> destinations;
  for (int k = 0; k < kNumParams && destinations.size() < 64; ++k)
    if (paramModulatable(static_cast<ParamId>(k))) destinations.push_back(static_cast<ParamId>(k));
  for (int k = 0; k < 8; ++k) {
    ModRoute r;
    r.source = static_cast<ModSource>(int(ModSource::Lfo1) + k % 4);
    r.dest = destinations[k];
    r.depth = k % 2 ? -0.3f : 0.5f;
    p.modAdd(r);
  }
  for (int tick = 0; tick < 3; ++tick) m->refreshNow();
  auto values = p.parameters().values();
  check(m->numTabs(1) == 6, "six Sound Design tabs");
  for (auto size : {juce::Point<int>{1440, 1000}, juce::Point<int>{960, 760}}) {
    m->setSize(size.x, size.y);
    host.setSize(size.x, size.y);
    for (auto st : std::vector<std::pair<int, int>>{{1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 0}, {2, 1}, {2, 3}, {2, 4}, {2, 6}}) {
      m->showSubTab(st.first, st.second);
      for (int tick = 0; tick < 3; ++tick) m->refreshNow();
      m->refreshLayout();
      const auto name = juce::String(size.x) + "-" + juce::String(st.first) + "-" + juce::String(st.second);
      std::set<int> ids;
      bool contained = true;
      visit([&](juce::Component& c) {
        if (c.isShowing() && dynamic_cast<BoundControl*>(&c) && !dynamic_cast<CurveHandle*>(&c) && !dynamic_cast<TimeEnvelopeEditor*>(c.getParentComponent())) {
          auto* b = dynamic_cast<BoundControl*>(&c);
          if (b->boundId() != ParamId::Count) ids.insert(idx(b->boundId()));
          if (c.getParentComponent() && !c.getParentComponent()->getLocalBounds().contains(c.getBounds())) {
            std::printf("OUTSIDE %s %s %s parent %s\n", name.toRawUTF8(), c.getTitle().toRawUTF8(), c.getBounds().toString().toRawUTF8(),
                        c.getParentComponent()->getLocalBounds().toString().toRawUTF8());
            contained = false;
          }
        }
      });
      check(contained, (name + " controls within panels").toRawUTF8());
      save(*m, name);
      visit([&](juce::Component& c) {
        if (dynamic_cast<SpaceView*>(&c) && c.isShowing()) save(c, name + "-page");
      });
    }
  }
  check(values == p.parameters().values(), "navigation preserves all parameter values");
  // Active modules expose contextual controls, including Y2 sources; the safety actions remain available.
  for (auto id : {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType}) {
    ParamLink v(p, id, nullptr);
    v.complete(4);
  }
  for (auto id : {ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type}) {
    ParamLink v(p, id, nullptr);
    v.complete(7);
  }
  for (auto id : {ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type}) {
    ParamLink v(p, id, nullptr);
    v.complete(8);
  }
  m->setSize(1440, 1000);
  m->showSubTab(1, 3);
  for (int tick = 0; tick < 3; ++tick) m->refreshNow();
  m->refreshLayout();
  save(*m, "process-active");
  // Every page remains reachable with a 150% editor zoom and the Inspector open.
  m->setSize(960, 760);
  m->setZoomPercent(150);
  m->setInspectorOpen(true);
  for (auto st : std::vector<std::pair<int, int>>{{1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 0}, {2, 1}, {2, 3}, {2, 4}, {2, 6}}) {
    m->showSubTab(st.first, st.second);
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    m->refreshLayout();
    check(m->logicalCanvas().x >= 620, "zoom / Inspector retains usable canvas");
  }
  save(*m, "tools-150-inspector");
  m->setInspectorOpen(false);
  m->setZoomPercent(100);
  m->showSubTab(1, 4);
  for (int tick = 0; tick < 3; ++tick) m->refreshNow();
  std::vector<TimeEnvelopeEditor*> envelopes;
  visit([&](juce::Component& c) {
    if (auto* e = dynamic_cast<TimeEnvelopeEditor*>(&c)) envelopes.push_back(e);
  });
  check(envelopes.size() == 5, "five independent envelope editors");
  for (size_t k = 0; k < envelopes.size(); ++k) envelopes[k]->setWindow(1.0 + double(k));
  ParamLink attack(p, ParamId::AmpAttack, nullptr);
  attack.complete(0.8f);
  for (int tick = 0; tick < 3; ++tick) m->refreshNow();
  bool independent = true;
  for (size_t k = 0; k < envelopes.size(); ++k) independent &= !envelopes[k]->autoZoom() && envelopes[k]->window() == 1.0 + double(k);
  check(independent, "parameter change does not change manual envelope zoom");
  m->showSubTab(2, 2);
  check(m->space() == 1, "legacy Engineering modulation redirects to Sound Design");
  MatrixPage* matrix = nullptr;
  visit([&](juce::Component& c) {
    if (auto* q = dynamic_cast<MatrixPage*>(&c)) matrix = q;
  });
  check(matrix && matrix->isShowing(), "MATRIX replaces duplicate Engineering tab");
  if (matrix) {
    auto id = p.currentMod().routes.front().id;
    matrix->selectLink(id);
    matrix->cellMenuChosen(0, 5, 613);
    juce::ComboBox* rate = nullptr;
    PointCurveEditor* curve = nullptr;
    visit([&](juce::Component& c) {
      if (c.isShowing() && c.getTitle() == "Modulation rate") rate = dynamic_cast<juce::ComboBox*>(&c);
      if (c.isShowing() && dynamic_cast<PointCurveEditor*>(&c)) curve = dynamic_cast<PointCurveEditor*>(&c);
    });
    if (rate) {
      rate->setSelectedId(2, juce::dontSendNotification);
      rate->onChange();
    }
    check(rate && p.currentMod().routes.front().rate == ModRate::Audio, "advanced RATE edits the existing route");
    p.undo();
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    check(p.currentMod().routes.front().rate == ModRate::Control, "RATE change can be undone");
    if (curve) {
      float x[3] = {0, 0.5f, 1}, y[3] = {0, 0.8f, 1};
      curve->onCommit(3, x, y);
    }
    check(curve && p.currentMod().routes.front().curve == ModCurve::Custom && p.currentMod().routes.front().numPoints == 3,
          "custom curve commits to the selected route");
    p.undo();
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    check(p.currentMod().routes.front().curve != ModCurve::Custom, "custom curve change can be undone");
    auto button = [&](const juce::String& text) {
      juce::Button* found = nullptr;
      visit([&](juce::Component& c) {
        if (auto* b = dynamic_cast<juce::Button*>(&c); b && b->getButtonText() == text) found = b;
      });
      return found;
    };
    if (auto* b = button("+ Add link")) b->onClick();
    juce::ComboBox *source = nullptr, *dest = nullptr, *newRate = nullptr;
    visit([&](juce::Component& c) {
      auto* box = dynamic_cast<juce::ComboBox*>(&c);
      if (c.getTitle() == "New link source") source = box;
      if (c.getTitle() == "New link destination") dest = box;
      if (c.getTitle() == "New link rate") newRate = box;
    });
    m->context().inspected = destinations[63];
    if (auto* b = button("= Inspector")) b->onClick();
    check(dest && dest->getSelectedId() == idx(destinations[63]) + 1, "new route destination follows Inspector");
    if (source) source->setSelectedId(int(ModSource::Lfo4), juce::dontSendNotification);
    if (newRate) newRate->setSelectedId(2, juce::dontSendNotification);
    if (auto* b = button("CREATE LINK")) b->onClick();
    check(p.currentMod().routes.size() == 9 && p.currentMod().routes.back().rate == ModRate::Audio, "new route form creates the configured route");
    if (p.currentMod().routes.size() == 9) p.modRemove(p.currentMod().routes.back().id);
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    for (int k = 8; k < 64; ++k) {
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = destinations[k];
      r.depth = 0.3f;
      p.modAdd(r);
    }
    m->setSize(1440, 1000);
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    m->refreshLayout();
    matrix->refresh();
    check(matrix->rowCount() == 64, "all 64 routes preserved");
    const auto& scene = matrix->network().scene();
    check(scene.links.size() == 64 && !scene.bundled, "dense network keeps every connection");
    check(matrix->network().zoom() < 1.0f, "dense network zooms out automatically");
    const float z = matrix->network().zoom();
    matrix->selectLink(p.currentMod().routes.front().id);
    matrix->refresh();
    check(matrix->network().zoom() == z, "network scale stays stable on selection");
    bool inside = true;
    for (const auto& n : matrix->network().scene().nodes) inside &= matrix->network().sceneArea().expanded(1.0f).contains(n.box);
    check(inside, "dense network nodes fit the frame");
    save(*matrix, "matrix-dense");
    matrix->cellMenuChosen(0, 5, 613);
    save(*matrix, "matrix-advanced");
  }
  p.editorBeingDeleted(editor.get());
  editor.reset();
  host.removeFromDesktop();
  std::printf("DAY-WORKFLOW RESULT %d failures\n", failures);
  return failures ? 1 : 0;
}
