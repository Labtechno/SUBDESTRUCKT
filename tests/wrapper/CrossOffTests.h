#pragma once
#include "ui/NeuralViews.h"

// CROSS availability describes the configured modulation path, not whether a note is playing.
// These checks use real controls, including shared PERFORMANCE and network detail controls.
static int testCrossOff(const char* directory) {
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
  if (!m) { TK_CHECK(false); return tk::finish("cross_off"); }
  juce::Component host;
  host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->setZoomPercent(100); m->setInspectorOpen(false);
  const juce::File out{juce::String(directory)}; out.createDirectory();
  const auto refresh = [&] { m->refreshLayout(); for (int i = 0; i < 4; ++i) m->refreshNow(); };
  const auto set = [&](ParamId id, float value) { ParamLink link(p, id, nullptr); link.complete(value); refresh(); };
  const auto walk = [&](auto&& fn) {
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) { fn(c); for (auto* child : c.getChildren()) visit(*child); };
    visit(*m);
  };
  const auto visitCross = [&](ParamId id) {
    // The row/column index is the approved visual order, independent of slot numbering.
    int n = 0;
    const auto key=juce::String(paramSpec(id).stableId);
    if(key.startsWith("cross.audio.")) n=36;
    else if(key.startsWith("cross.bus") || id==ParamId::CrossRev || id==ParamId::CrossWtFreqMode || key.startsWith("cross.op")) {
      n=1;
      if(key.endsWith(".depth")) {
        int row=key.startsWith("cross.bus")?4:key.substring(8,9).getIntValue()-1;
        const char* suffixes[]={"_wt.","_freq.","_x.","_y.","_z.","_level.","_char."};
        for(int col=0;col<7;col++) if(key.contains(suffixes[col])) n=1+7*row+col;
      }
    }
    m->showSubContext(1,2,n);
    refresh();
  };
  const auto find = [&](ParamId id) {
    if (m->space()==1) visitCross(id);
    ContinuousControl* result = nullptr;
    walk([&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k && k->boundId() == id && k->isShowing()) result = k;
    });
    return result;
  };
  const auto save = [&](const juce::String& name, juce::Component* control = nullptr) {
    const auto area = control ? m->getLocalArea(control, control->getLocalBounds()) : m->getLocalBounds();
    const auto image = m->createComponentSnapshot(area, true, control ? 3.f : 1.f);
    auto stream = out.getChildFile(name + ".png").createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(image, *stream); }
  };
  const auto topology = [&](std::initializer_list<std::pair<int, int>> edges) {
    std::vector<RouteTable::Op> ops;
    for (const auto& r : p.currentRoutes())
      if (routeSlotInfo(routeSlot(r.src, r.dst)).kind != RouteKind::Internal) ops.push_back(RouteTable::Op::remove(r.id));
    for (const auto& r : edges) ops.push_back(RouteTable::Op::add(r.first, r.second));
    TK_CHECK(p.applyTopology(ops).ok); refresh();
  };
  const auto capBrightness = [](ContinuousControl& k) {
    const auto size = k.density() == Density::XL ? sbd::r2::NexusSize::XL :
                      k.density() == Density::S ? sbd::r2::NexusSize::S : sbd::r2::NexusSize::Micro;
    const auto g = sbd::r2::nexusKnobGeo(k.knobBox(), size, k.vividArc());
    const auto img = k.createComponentSnapshot(k.getLocalBounds(), true, 3.f);
    float sum = 0;
    for (int y = -1; y <= 1; ++y) for (int x = -1; x <= 1; ++x) {
      const auto q = (g.centre + juce::Point<float>(float(x), float(y)) * (g.faceR * .2f)) * 3.f;
      sum += img.getPixelAt(juce::roundToInt(q.x), juce::roundToInt(q.y)).getBrightness();
    }
    return sum / 9.f;
  };
  const auto expect = [&](const char* stage, std::initializer_list<std::pair<ParamId, bool>> wanted) {
    const auto before = p.snapshotState(); refresh();
    bool flags = true, appearance = true, editable = true, reasons = true;
    for (const auto& e : wanted) {
      auto* k = find(e.first);
      if (!k) { std::printf("CROSS-OFF MISSING %s %s\n", stage, paramSpec(e.first).stableId); flags = appearance = editable = reasons = false; continue; }
      const float bright = capBrightness(*k);
      const bool correctColour = e.second ? bright > .70f : bright < .65f;
      flags &= k->inactive() != e.second; appearance &= correctColour;
      editable &= k->isEnabled() && k->isValueEditable() == e.second; reasons &= e.second || k->inactiveWhy().isNotEmpty();
      if (k->inactive() == e.second || !correctColour)
        std::printf("CROSS-OFF DETAIL %s %s expected-active=%d inactive=%d cap=%.3f reason=%s\n", stage,
                    paramSpec(e.first).stableId, e.second, k->inactive(), bright, k->inactiveWhy().toRawUTF8());
    }
    std::printf("CROSS-OFF %s flags=%d appearance=%d editable=%d reasons=%d\n", stage, flags, appearance, editable, reasons);
    TK_CHECK(flags); TK_CHECK(appearance); TK_CHECK(editable); TK_CHECK(reasons); TK_CHECK(p.snapshotState() == before);
  };
  using P = ParamId;
  m->showSubTab(1, 2); refresh();
  set(P::CrossDir, 0); set(P::CrossMaster, 1); set(P::CrossFwd, 1); set(P::CrossRev, 1); set(P::CrossAudioMode, 0);
  set(P::WtZAType, 0); set(P::WtZBType, 0); TK_CHECK(p.setBank("factory:saw"));
  topology({});
  expect("no-cross-routes", {{P::CrossMaster,false},{P::CrossFwd,false},{P::CrossRev,false},{P::DepthWtOp1,false},
                            {P::DepthOp1Wt,false},{P::CrossBusW1,false},{P::CrossAudioAmount,false}});
  save("cross-no-routes-1440x900");
  // An OFF depth keeps its configured value and rejects manual editing.
  if (auto* k = find(P::DepthOp1WtY)) {
    const auto before = p.snapshotState(); k->userSet(.23f); refresh();
    TK_CHECK(k->inactive() && k->isEnabled() && !k->isValueEditable());
    TK_CHECK(p.snapshotState() == before);
  } else TK_CHECK(false);

  topology({{kNodeWT,kNodeOP1},{kNodeOP1,kPortWtPhase},{kNodeOP1,kPortWtX},{kNodeOP1,kPortWtY},{kNodeOP1,kPortWtZ}});
  set(P::DepthWtOp1, 0); set(P::DepthOp1Wt, 0);
  expect("zero-depth-keeps-existing-path-editable", {{P::CrossMaster,true},{P::CrossFwd,true},{P::CrossRev,true},
    {P::DepthWtOp1,true},{P::DepthOp1Wt,true},{P::DepthOp1WtX,false},{P::DepthOp1WtY,false},{P::DepthOp1WtZ,false}});
  save("cross-saw-unavailable-axes-1440x900");
  if (auto* k = find(P::DepthOp1WtX)) save("cross-saw-x-off-x3", k);
  TK_CHECK(p.setBank("factory:basic"));
  expect("basic-x-only", {{P::DepthOp1WtX,true},{P::DepthOp1WtY,false}});
  TK_CHECK(p.setBank("factory:metal"));
  expect("metal-xy", {{P::DepthOp1WtX,true},{P::DepthOp1WtY,true}});
  TK_CHECK(p.undo()); expect("bank-undo", {{P::DepthOp1WtX,true},{P::DepthOp1WtY,false}});
  set(P::WtZAType, 1); set(P::WtZADepth, 1); set(P::WtZ, 0);
  expect("z-transform-at-zero-master-amount", {{P::DepthOp1WtZ,true}});
  set(P::WtZADepth, 0); expect("z-with-zero-transform-depth", {{P::DepthOp1WtZ,false}});
  ModRoute zmod; zmod.source=ModSource::Lfo1; zmod.dest=P::WtZADepth; zmod.depth=.5f;
  TK_CHECK(p.modAdd(zmod).ok); expect("z-transform-depth-can-be-modulated", {{P::DepthOp1WtZ,true}});
  zmod=p.currentMod().routes.back(); TK_CHECK(p.modRemove(zmod.id).ok);
  set(P::WtZAType, 0);

  set(P::CrossDir, 1);
  expect("forward-only", {{P::CrossMaster,true},{P::CrossFwd,true},{P::CrossRev,false},{P::DepthWtOp1,true},{P::DepthOp1Wt,false}});
  set(P::CrossDir, 2);
  expect("reverse-only", {{P::CrossMaster,true},{P::CrossFwd,false},{P::CrossRev,true},{P::DepthWtOp1,false},{P::DepthOp1Wt,true}});
  set(P::CrossDir, 0); set(P::CrossFwd, 0); set(P::CrossRev, 0);
  expect("zero-branch-gates", {{P::CrossMaster,true},{P::CrossFwd,true},{P::CrossRev,true},{P::DepthWtOp1,false},{P::DepthOp1Wt,false}});
  set(P::CrossMaster, 0);
  expect("zero-master-keeps-enabler", {{P::CrossMaster,true},{P::CrossFwd,false},{P::CrossRev,false}});
  ModRoute gate; gate.source=ModSource::Lfo1; gate.dest=P::CrossMaster; gate.depth=.5f;
  TK_CHECK(p.modAdd(gate).ok); expect("modulated-master", {{P::CrossFwd,true},{P::CrossRev,true},{P::DepthWtOp1,false}});
  set(P::CrossFwd, 1); set(P::CrossRev, 1);
  expect("modulated-master-opens-paths", {{P::DepthWtOp1,true},{P::DepthOp1Wt,true}});
  gate=p.currentMod().routes.back(); gate.enabled=false; TK_CHECK(p.modUpdate(gate).ok);
  expect("disabled-gate-modulation", {{P::CrossFwd,false},{P::CrossRev,false},{P::DepthOp1Wt,false}});
  gate.enabled=true; gate.source=ModSource::Macro1; gate.depth=-.5f; TK_CHECK(p.modUpdate(gate).ok);
  expect("negative-unipolar-cannot-open-zero-master", {{P::CrossFwd,false},{P::CrossRev,false}});
  gate.source=ModSource::Lfo1; TK_CHECK(p.modUpdate(gate).ok);
  expect("negative-bipolar-can-open-zero-master", {{P::CrossFwd,true},{P::CrossRev,true}});
  TK_CHECK(p.modRemove(gate.id).ok); set(P::CrossMaster, 1);
  set(P::CrossFwd, 0); gate.source=ModSource::Lfo1; gate.dest=P::CrossFwd; gate.depth=.5f;
  TK_CHECK(p.modAdd(gate).ok); expect("modulated-direction-gate", {{P::CrossFwd,true},{P::DepthWtOp1,true}});
  gate=p.currentMod().routes.back(); TK_CHECK(p.modRemove(gate.id).ok); set(P::CrossFwd, 1);
  set(P::CrossRev, 0); gate.dest=P::CrossRev;
  TK_CHECK(p.modAdd(gate).ok); expect("modulated-reverse-gate", {{P::CrossRev,true},{P::DepthOp1Wt,true}});
  gate=p.currentMod().routes.back(); TK_CHECK(p.modRemove(gate.id).ok); set(P::CrossRev, 1);

  set(P::Op1Enable, 0);
  expect("disabled-operator-source-and-target", {{P::CrossMaster,false},{P::CrossFwd,false},{P::CrossRev,false},
    {P::DepthWtOp1,false},{P::DepthOp1Wt,false},{P::DepthOp1WtX,false}});
  set(P::Op1Enable, 1); set(P::Op1Mute, 1); set(P::Op1Level, 0); set(P::WtLevel, 0);
  set(P::FmVolume, paramSpec(P::FmVolume).minValue); set(P::PerfBalance, 1);
  expect("audio-mute-level-mix-do-not-cut-modulation", {{P::CrossMaster,true},{P::CrossFwd,true},{P::CrossRev,true},
    {P::DepthWtOp1,true},{P::DepthOp1Wt,true},{P::DepthOp1WtX,true}});

  topology({{kNodeBUS,kPortWtPhase}});
  for (auto id : {P::CrossBusW1,P::CrossBusW2,P::CrossBusW3,P::CrossBusW4}) set(id, 0);
  set(P::DepthBusWt, 0); set(P::Op1Enable, 0); set(P::CrossBusMode, 1);
  expect("normalized-bus-disabled-weight-still-matters", {{P::DepthBusWt,true},{P::CrossBusW1,true},{P::CrossBusW2,true}});
  for (auto id : {P::Op2Enable,P::Op3Enable,P::Op4Enable}) set(id, 0);
  expect("bus-with-no-enabled-operator", {{P::CrossMaster,false},{P::CrossRev,false},{P::DepthBusWt,false},{P::CrossBusW1,false}});
  for (auto id : {P::Op2Enable,P::Op3Enable,P::Op4Enable}) set(id, 1);
  set(P::CrossBusMode, 0);
  expect("raw-bus-disabled-weight-off", {{P::DepthBusWt,true},{P::CrossBusW1,false},{P::CrossBusW2,true}});
  set(P::CrossRev, 0);
  expect("bus-behind-closed-reverse-gate", {{P::CrossMaster,true},{P::CrossRev,true},{P::DepthBusWt,false},{P::CrossBusW2,false}});
  set(P::CrossRev, 1); set(P::CrossBusMode, 1); set(P::Op1Enable, 1);

  set(P::CrossMaster, 0); set(P::CrossAudioAmount, 0);
  for (int mode = 0; mode < 4; ++mode) {
    set(P::CrossAudioMode, float(mode));
    expect(mode == 0 ? "audio-mix-amount-off" : "audio-process-independent-of-cross-network", {{P::CrossAudioAmount,mode != 0}});
  }
  bool selectors = true;
  for (auto id : {P::CrossDir,P::CrossBusMode,P::CrossAudioMode,P::CrossAmDir}) {
    visitCross(id);
    bool found = false;
    walk([&](juce::Component& c) { if (auto* b=dynamic_cast<BoundControl*>(&c); b && b->boundId()==id && c.isShowing()) { found=true; selectors &= c.isEnabled(); } });
    selectors &= found;
  }
  TK_CHECK(selectors);

  // The network detail editor and PERFORMANCE must agree with the CROSS page for the same parameter.
  topology({{kNodeOP1,kPortWtX}}); set(P::CrossMaster, 1); set(P::CrossAudioMode, 0);
  m->showSubTab(2, 1); refresh();
  NetworkTool* tool = nullptr;
  walk([&](juce::Component& c) { if (auto* t=dynamic_cast<NetworkTool*>(&c); t && t->kind()==NetworkTool::Kind::Cross && c.isShowing()) tool=t; });
  TK_CHECK(tool != nullptr);
  if (tool) {
    tool->selectSlot(routeSlot(kNodeOP1,kPortWtX)); refresh();
    TK_CHECK(p.setBank("factory:saw")); expect("network-detail-saw-x-off", {{P::DepthOp1WtX,false}});
    TK_CHECK(p.setBank("factory:basic")); expect("network-detail-basic-x-active", {{P::DepthOp1WtX,true}});
    save("engineering-cross-basic-x-1440x900");
  }
  m->showSubTab(0, 0); refresh();
  expect("performance-shares-cross-rules", {{P::CrossMaster,true},{P::CrossFwd,false},{P::CrossRev,true},{P::CrossAudioAmount,false}});
  save("performance-cross-context-1440x900");
  m->showSubTab(1, 2); refresh(); save("cross-basic-x-active-1440x900");
  if (auto* k=find(P::DepthOp1WtX)) save("cross-basic-x-active-x3", k);

  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("cross_off");
}
