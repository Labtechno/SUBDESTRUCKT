#pragma once
#include "ui/FmInteractionPanel.h"
#include "ui/MatrixPage.h"

// Real editor integration: navigation/preview neutrality, route transactions and host gestures.
static int testFmInteractions(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), helpFile(".txt"), midi(".txt");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) return 1;
  juce::Component host; host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->setZoomPercent(100); m->setInspectorOpen(false); m->showSubTab(1, 1);
  juce::File out{juce::String(directory)}; out.createDirectory();
  int failures = 0;
  auto check = [&](bool ok, const char* name) { std::printf("FM-INTERACTIONS %s %s\n", ok ? "PASS" : "FAIL", name); if (!ok) ++failures; };
  auto tick = [&] { for (int i = 0; i < 3; ++i) m->refreshNow(); m->refreshLayout(); };
  auto walk = [&](auto&& fn) {
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) { fn(c); for (auto* child : c.getChildren()) visit(*child); };
    visit(*m);
  };
  auto save = [&](juce::Component& c, const char* name) {
    auto stream = out.getChildFile(juce::String(name) + ".png").createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(c.createComponentSnapshot(c.getLocalBounds()), *stream); }
  };
  const auto mouse = [](juce::Component& c, juce::Point<float> pos, juce::Point<float> down, bool dragged) {
    const auto now = juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),
                            0, 0, 0, 0, 0, &c, &c, now, down, now, 1, dragged);
  };
  tick();
  FmInteractionPanel* panel = nullptr;
  walk([&](juce::Component& c) { if (auto* q = dynamic_cast<FmInteractionPanel*>(&c)) panel = q; });
  check(panel && panel->isShowing(), "new FM interaction panel is mounted in the real editor");
  if (!panel) { p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop(); return 1; }
  auto& vp = m->viewport();
  check(m->currentView()->getHeight() <= vp.getMaximumVisibleHeight(), "FM page fits 1440x900 at 100 percent without outer scrolling");
  bool contained = true;
  const juce::Rectangle<int> visible(0, 0, vp.getMaximumVisibleWidth(), vp.getMaximumVisibleHeight());
  walk([&](juce::Component& c) {
    if (c.isShowing() && dynamic_cast<BoundControl*>(&c) && m->currentView()->isParentOf(&c))
      contained &= visible.contains(vp.getLocalArea(&c, c.getLocalBounds()));
  });
  check(contained, "all visible FM controls remain inside the viewport");
  save(*m, "fm-1440x900"); save(*panel, "fm-interactions-detail");
  const auto initial = p.snapshotState();
  int selected = 0;
  for (int s = 0; s < kMaxRoutes; ++s) if (routeSlotInfo(s).kind == RouteKind::Internal) {
    check(panel->selectDepth(routeSlotInfo(s).depthParam) && panel->selectedSlot() == s && panel->depthControl()->isShowing(), "each of the sixteen FM depths can be selected and shown");
    ++selected;
  }
  for (int i = 0; i < kNumFmTopologies; ++i) panel->previewStructure(i);
  check(selected == 16 && p.snapshotState() == initial, "selection and all ten structure previews preserve the complete sound state");
  panel->previewStructure(0);
  const int slot = routeSlot(kNodeOP4, kNodeOP1);
  panel->selectSlot(slot); if (panel->isPresent(slot)) panel->removeSelected();
  const auto id = routeSlotInfo(slot).depthParam;
  { ParamLink value(p, id, nullptr); value.complete(0); }
  panel->refresh();
  check(!panel->isPresent(slot) && panel->depthControl()->inactive(), "absent route is explicitly inactive even though its depth parameter exists");
  const auto beforeConnect = p.snapshotState(); panel->connectSelected(); const auto afterConnect = p.snapshotState();
  check(panel->isPresent(slot) && p.parameters().base(idx(id)) > 0, "Connect creates the route and a nonzero starting intensity");
  p.undo(); panel->refresh(); check(p.snapshotState() == beforeConnect && !panel->isPresent(slot), "one Undo restores both the route and its previous intensity");
  p.redo(); panel->refresh(); check(p.snapshotState() == afterConnect, "Redo restores the complete connection");
  auto* knob = panel->depthControl();
  struct GestureListener : juce::AudioProcessorParameter::Listener {
    int begin = 0, end = 0;
    void parameterValueChanged(int, float) override {}
    void parameterGestureChanged(int, bool active) override { active ? ++begin : ++end; }
  } listener;
  auto* parameter = p.parameters().param(idx(id)); parameter->addListener(&listener);
  const auto beforeDepth = p.snapshotState();
  const auto start = knob->knobBox().getCentre(), end = start.translated(0, -20);
  knob->mouseDown(mouse(*knob, start, start, false)); knob->mouseDrag(mouse(*knob, end, start, true)); knob->mouseUp(mouse(*knob, end, start, true));
  parameter->removeListener(&listener);
  const auto afterDepth = p.snapshotState();
  check(listener.begin == 1 && listener.end == 1 && !(afterDepth == beforeDepth), "intensity knob sends one complete host gesture and changes the correct parameter");
  p.undo(); panel->refresh(); check(p.snapshotState() == beforeDepth, "intensity gesture is exactly one undoable edit");
  p.redo(); panel->refresh(); check(p.snapshotState() == afterDepth, "intensity edit can be redone");
  { ParamLink value(p, id, nullptr); value.complete(0); }
  panel->refresh(); check(panel->isPresent(slot) && !panel->depthControl()->inactive() && panel->statusText() == juce::String::fromUTF8("Linked · zero intensity"), "connected route at zero intensity is distinguished from an absent route");
  const auto beforeRemove = p.snapshotState(); panel->removeSelected();
  check(!panel->isPresent(slot), "Remove deletes the selected connection");
  p.undo(); panel->refresh(); check(p.snapshotState() == beforeRemove, "Remove is one undoable transaction");
  const auto crossRoutes = [](const PluginState& s) {
    std::vector<Route> out;
    for (const auto& r : s.routes) { int k = routeSlot(r.src, r.dst); if (k >= 0 && routeSlotInfo(k).kind != RouteKind::Internal) out.push_back(r); }
    return out;
  };
  netConnect(p, kNodeWT, kNodeOP4); panel->refresh();
  const auto beforeStructure = p.snapshotState();
  check(panel->applyStructure(0), "Apply explicitly commits the previewed Cascade structure");
  const auto cascade = p.snapshotState();
  check(cascade.params == beforeStructure.params && crossRoutes(cascade) == crossRoutes(beforeStructure), "FM structure application preserves all parameter values and CROSS connections");
  p.undo(); panel->refresh(); check(p.snapshotState() == beforeStructure, "structure application is one undoable transaction");
  const int loopSlot = routeSlot(kNodeOP3, kNodeOP3); panel->selectSlot(loopSlot); if (panel->isPresent(loopSlot)) panel->removeSelected();
  const auto beforeLoop = p.snapshotState();
  auto& graph = panel->neural(); juce::Point<float> op3;
  for (const auto& node : graph.scene().nodes) if (node.key == kNodeOP3) op3 = graph.sceneToView(node.box.getCentre());
  auto loopEnd = op3.translated(7, 0);
  graph.mouseDown(mouse(graph, op3, op3, false)); graph.mouseDrag(mouse(graph, loopEnd, op3, true)); graph.mouseUp(mouse(graph, loopEnd, op3, true));
  bool delayed = false;
  for (const auto& r : p.currentRoutes()) if (r.src == kNodeOP3 && r.dst == kNodeOP3) delayed = r.cls == CausalClass::Delayed;
  check(panel->isPresent(loopSlot) && delayed, "dragging an operator onto itself creates a genuine delayed feedback route");
  p.undo(); panel->refresh(); check(p.snapshotState() == beforeLoop, "feedback drag is one undoable transaction");
  graph.mouseDown(mouse(graph, op3, op3, false)); graph.mouseDrag(mouse(graph, loopEnd, op3, true)); panel->cancelGestures();
  check(!graph.connecting() && p.snapshotState() == beforeLoop, "leaving the panel abandons an unfinished connection without changing the sound");
  // Reach every depth through MATRIX's real reveal callback, including those hidden by route selection.
  for (int s = 0; s < kMaxRoutes; ++s) if (routeSlotInfo(s).kind == RouteKind::Internal) {
    ModRoute route; route.source = ModSource::Lfo1; route.dest = routeSlotInfo(s).depthParam; route.depth = 0.1f; p.modAdd(route);
  }
  m->showSubTab(1, 5); tick();
  MatrixPage* matrix = nullptr;
  walk([&](juce::Component& c) { if (auto* q = dynamic_cast<MatrixPage*>(&c)) matrix = q; });
  int revealed = 0;
  if (matrix) for (const auto& mod : p.currentMod().routes) {
    int s = -1; for (int k = 0; k < kMaxRoutes; ++k) if (routeSlotInfo(k).kind == RouteKind::Internal && routeSlotInfo(k).depthParam == mod.dest) s = k;
    if (s < 0) continue;
    m->showSubTab(1, 5); tick();
    for (int row = 0; row < matrix->rowCount(); ++row) if (matrix->rowId(row) == mod.id)
      if (matrix->revealRow(row) && panel->selectedSlot() == s && panel->depthControl()->isShowing()) ++revealed;
  }
  check(revealed == 16, "MATRIX can reveal all sixteen FM intensity controls in the new panel");
  // A nonzero Cascade example for visual review; these are explicit test edits, never a new preset policy.
  m->showSubTab(1, 1); panel->applyStructure(0);
  for (auto pair : {std::pair<int,int>{4,3}, {3,2}, {2,1}}) { ParamLink value(p, routeSlotInfo(routeSlot(pair.first, pair.second)).depthParam, nullptr); value.complete(1.0f); }
  panel->refresh(); panel->selectSlot(routeSlot(2, 1)); tick(); save(*m, "fm-cascade-example");
  for (int width : {1000, 720, 600}) {
    FmInteractionPanel compact(m->context()); host.addAndMakeVisible(compact); compact.setBounds(0, 0, width, compact.minimumHeight(width)); compact.refresh();
    bool inside = true; for (auto* child : compact.getChildren()) if (child->isVisible()) inside &= compact.getLocalBounds().contains(child->getBounds());
    check(inside, "compact and stacked interaction layouts keep all visible child controls inside");
    save(compact, ("fm-interactions-width-" + juce::String(width)).toRawUTF8());
  }
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  std::printf("FM-INTERACTIONS RESULT %d failures\n", failures);
  return failures ? 1 : 0;
}
