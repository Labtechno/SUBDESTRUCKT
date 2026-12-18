#pragma once
#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#else
namespace juce::detail { bool dispatchNextMessageOnSystemQueue(bool returnIfNoPendingMessages); }
#endif

// OFF is a locked manual control, not a reset of the host parameter. Exercise native
// editor controls, all edit entry points, asynchronous-entry races and real gestures.
static int testOffKnobLock(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  using namespace sbd::r2;
  juce::ScopedJuceInitialiser_GUI gui;
  testR2KOffText();
  juce::TemporaryFile display(".txt"), helpFile(".txt"), midi(".txt");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) { TK_CHECK(false); return tk::finish("off_knob_lock"); }
  juce::Component host;
  host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->setZoomPercent(100); m->setInspectorOpen(false); m->context().modRings = true;
  const juce::File out{juce::String(directory)}; out.createDirectory();
  const auto refresh = [&] { m->refreshLayout(); for (int i = 0; i < 4; ++i) m->refreshNow(); };
  const auto pump = [] {
    auto done = std::make_shared<std::atomic<bool>>(false);
    juce::MessageManager::callAsync([done]{ done->store(true); });
    const auto start = juce::Time::getMillisecondCounter();
    while (!done->load() && juce::Time::getMillisecondCounter()-start < 1000) {
#if JUCE_MAC
      CFRunLoopRunInMode(kCFRunLoopDefaultMode,.002,true);
#else
      if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
    }
    return done->load();
  };
  const auto hostSet = [&](ParamId id, float value) {
    auto* hp = p.parameters().param(idx(id)); hp->setValueNotifyingHost(hp->convertTo0to1(value)); refresh();
  };
  const auto find = [&](ParamId id) {
    ContinuousControl* result = nullptr;
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k && k->boundId() == id && k->isShowing()) result = k;
      for (auto* child : c.getChildren()) visit(*child);
    };
    visit(*m); return result;
  };
  const auto entry = [](ContinuousControl& k) {
    for (auto* c : k.getChildren()) if (auto* e = dynamic_cast<juce::TextEditor*>(c); e && e->isVisible()) return e;
    return static_cast<juce::TextEditor*>(nullptr);
  };
  const auto mouse = [](juce::Component& c, juce::Point<float> pos, juce::Point<float> down, bool dragged,
                        int modifiers = juce::ModifierKeys::leftButtonModifier) {
    const auto now = juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos, juce::ModifierKeys(modifiers),
                           0.f, 0.f, 0.f, 0.f, 0.f, &c, &c, now, down, now, 1, dragged);
  };
  const auto save = [&](juce::Component& c, const juce::String& name, float scale = 1.f) {
    // Parent snapshot includes the actual ceramic surface behind transparent knobs.
    const auto img = m->createComponentSnapshot(m->getLocalArea(&c, c.getLocalBounds()), true, scale);
    auto stream = out.getChildFile(name + ".png").createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(img, *stream); }
  };
  const auto knobImage = [&](ContinuousControl& k) {
    return m->createComponentSnapshot(m->getLocalArea(&k, k.getLocalBounds()), true, 3.f);
  };
  const auto geometry = [](ContinuousControl& k) {
    const auto size = k.density() == Density::XL ? NexusSize::XL : k.density() == Density::S ? NexusSize::S : NexusSize::Micro;
    return nexusKnobGeo(k.knobBox(), size, k.vividArc());
  };
  const auto sameDial = [&](ContinuousControl& k, const juce::Image& a, const juce::Image& b) {
    const auto g = geometry(k); const auto centre = g.centre * 3.f; const float radius = g.faceR * 2.6f;
    if (a.getBounds() != b.getBounds()) return false;
    for (int y = 0; y < a.getHeight(); ++y) for (int x = 0; x < a.getWidth(); ++x)
      if (juce::Point<float>(float(x), float(y)).getDistanceFrom(centre) < radius && a.getPixelAt(x,y) != b.getPixelAt(x,y)) return false;
    return true;
  };
  const auto pointsDownLeft = [&](ContinuousControl& k) {
    const auto g = geometry(k); const auto img = knobImage(k);
    // The bright OFF index must be near 7:30, not at the retained setting.
    const auto q = g.centre.getPointOnCircumference((g.faceR - 1.5f) * .6f, nexusAngle(0)) * 3.f;
    const auto opposite = g.centre.getPointOnCircumference((g.faceR - 1.5f) * .6f, nexusAngle(.65f)) * 3.f;
    const auto bright = img.getPixelAt(juce::roundToInt(q.x), juce::roundToInt(q.y)).getBrightness();
    const auto dark = img.getPixelAt(juce::roundToInt(opposite.x), juce::roundToInt(opposite.y)).getBrightness();
    return q.x < g.centre.x * 3.f && q.y > g.centre.y * 3.f && bright > .80f && dark < .70f;
  };
  struct Listener : juce::AudioProcessorParameter::Listener {
    int begin = 0, end = 0, writes = 0;
    void parameterValueChanged(int, float) override { ++writes; }
    void parameterGestureChanged(int, bool active) override { active ? ++begin : ++end; }
  };
  juce::MouseWheelDetails wheel{}; wheel.deltaY = 1.f;
  const auto blockedEdits = [&](ContinuousControl& k, const char* stage) {
    TK_CHECK(k.inactive() && k.isEnabled() && !k.isValueEditable() && k.valueText() == "OFF");
    // A real preceding edit makes one Undo a stronger check than merely comparing labels.
    const auto beforeMarker = p.snapshotState();
    { ParamLink marker(p, ParamId::Macro4, nullptr); marker.complete(p.parameters().base(idx(ParamId::Macro4)) < .5f ? .71f : .29f); }
    const auto before = p.snapshotState(); const auto undoLabel = p.undoLabel(); const bool dirty = p.dirty();
    auto* parameter = p.parameters().param(idx(k.boundId())); Listener listener; parameter->addListener(&listener);
    const auto start = k.knobBox().getCentre(), end = start.translated(18,-45);
    k.mouseDown(mouse(k,start,start,false)); k.mouseDrag(mouse(k,end,start,true)); k.mouseUp(mouse(k,end,start,true));
    k.mouseWheelMove(mouse(k,start,start,false),wheel);
    for (int key : {juce::KeyPress::upKey,juce::KeyPress::downKey,juce::KeyPress::leftKey,juce::KeyPress::rightKey,
                    juce::KeyPress::pageUpKey,juce::KeyPress::pageDownKey,juce::KeyPress::homeKey,juce::KeyPress::endKey,
                    juce::KeyPress::deleteKey,juce::KeyPress::backspaceKey,juce::KeyPress::returnKey}) k.keyPressed(juce::KeyPress(key));
    k.mouseDoubleClick(mouse(k,start,start,false));
    const auto value = k.valueBox().getCentre(); k.mouseDoubleClick(mouse(k,value,value,false));
    for (int modifier : {juce::ModifierKeys::altModifier,juce::ModifierKeys::commandModifier}) {
      k.mouseDown(mouse(k,start,start,false,juce::ModifierKeys::leftButtonModifier | modifier)); k.mouseUp(mouse(k,start,start,false));
    }
    k.userSet(parameter->convertFrom0to1(.94f)); k.resetToDefault(); k.beginNumericEntry(); k.menuChosen(1); k.menuChosen(2);
    auto ax = k.createAccessibilityHandler(); auto* vi = ax->getValueInterface(); TK_CHECK(vi && vi->isReadOnly());
    if (vi) { TK_CHECK(vi->getCurrentValueAsString() == "OFF"); vi->setValue(parameter->convertFrom0to1(.88f)); vi->setValueAsString("0.9"); }
    const auto menu = k.buildMenu(); bool numericDisabled = false, resetDisabled = false, configureEnabled = false;
    for (juce::PopupMenu::MenuItemIterator it(menu); it.next();) {
      const auto& item = it.getItem(); if (item.itemID == 1) numericDisabled = !item.isEnabled;
      if (item.itemID == 2) resetDisabled = !item.isEnabled;
      if (item.itemID == 4) configureEnabled = item.isEnabled;
    }
    TK_CHECK(numericDisabled && resetDisabled && configureEnabled);
    TK_CHECK(entry(k) == nullptr && !k.inGesture() && k.heldRing() == -1);
    TK_CHECK(p.snapshotState() == before && p.undoLabel() == undoLabel && p.dirty() == dirty);
    TK_CHECK(listener.begin == 0 && listener.end == 0 && listener.writes == 0);
    parameter->removeListener(&listener);
    TK_CHECK(p.undo()); TK_CHECK(p.snapshotState() == beforeMarker); TK_CHECK(p.redo());
    refresh(); TK_CHECK(p.snapshotState() == before);
    std::printf("OFF-KNOB-LOCK checked all manual paths: %s\n", stage);
  };
  const auto retainedValue = [&](ParamId id, const char* name, const std::function<void()>& reactivate) {
    auto* k = find(id); TK_CHECK(k != nullptr); if (!k) return;
    auto* parameter = p.parameters().param(idx(id));
    hostSet(id, parameter->convertFrom0to1(.65f)); TK_CHECK(k->inactive());
    const auto image = knobImage(*k); TK_CHECK(pointsDownLeft(*k)); save(*k,juce::String(name)+"-off-x3",3.f);
    blockedEdits(*k,name);
    hostSet(id,parameter->convertFrom0to1(.83f));
    TK_CHECK(std::abs(k->shownNorm()-.83f) < 1e-4f && k->inactive());
    TK_CHECK(sameDial(*k,image,knobImage(*k)) && pointsDownLeft(*k));
    reactivate(); refresh(); TK_CHECK(!k->inactive() && k->isValueEditable() && std::abs(k->shownNorm()-.83f) < 1e-4f);
    TK_CHECK(!sameDial(*k,image,knobImage(*k))); save(*k,juce::String(name)+"-active-x3",3.f);
    auto ax = k->createAccessibilityHandler(); TK_CHECK(ax->getValueInterface() && !ax->getValueInterface()->isReadOnly());
    Listener listener; parameter->addListener(&listener);
    k->userSet(parameter->convertFrom0to1(.41f)); refresh();
    TK_CHECK(std::abs(k->shownNorm()-.41f) < 1e-4f && listener.begin == 1 && listener.end == 1);
    parameter->removeListener(&listener);
  };

  m->showSubTab(0,0); refresh(); hostSet(ParamId::FltGlType,0);
  retainedValue(ParamId::FltGlCutoff,"performance-cutoff",[&]{ hostSet(ParamId::FltGlType,1); });
  m->showSubTab(1,0); refresh(); TK_CHECK(p.setBank("factory:saw")); refresh();
  retainedValue(ParamId::WtX,"wavetable-x",[&]{ TK_CHECK(p.setBank("factory:basic")); });
  retainedValue(ParamId::WtY,"wavetable-y",[&]{ TK_CHECK(p.setBank("factory:metal")); });
  hostSet(ParamId::WtZAType,0); hostSet(ParamId::WtZBType,0); hostSet(ParamId::WtZADepth,1);
  m->showSubContext(1,0,1); refresh();
  retainedValue(ParamId::WtZ,"wavetable-z",[&]{ hostSet(ParamId::WtZAType,1); });
  m->showSubTab(1,2); refresh(); hostSet(ParamId::CrossDir,0); hostSet(ParamId::CrossFwd,1); hostSet(ParamId::CrossMaster,0);
  bool routePresent = false; for (const auto& r : p.currentRoutes()) routePresent |= r.src == kNodeWT && r.dst == kNodeOP1;
  if (!routePresent) TK_CHECK(p.applyTopology({RouteTable::Op::add(kNodeWT,kNodeOP1)}).ok);
  const auto crossRoutes = p.currentRoutes(); refresh();
  retainedValue(ParamId::DepthWtOp1,"cross-depth",[&]{ hostSet(ParamId::CrossMaster,1); });
  TK_CHECK(p.currentRoutes() == crossRoutes);

  // Availability changing mid-gesture closes the host edit exactly once and freezes its last value.
  m->showSubTab(0,0); refresh(); hostSet(ParamId::FltGlType,1); hostSet(ParamId::FltGlCutoff,2300);
  auto* k = find(ParamId::FltGlCutoff); TK_CHECK(k != nullptr);
  if (k) {
    auto* parameter = p.parameters().param(idx(k->boundId())); Listener listener; parameter->addListener(&listener);
    const auto start = k->knobBox().getCentre(), end = start.translated(0,-20);
    k->mouseDown(mouse(*k,start,start,false)); k->mouseDrag(mouse(*k,end,start,true));
    TK_CHECK(k->inGesture() && listener.begin == 1 && listener.end == 0);
    hostSet(ParamId::FltGlType,0); const auto afterOff = p.snapshotState();
    TK_CHECK(k->inactive() && !k->inGesture() && listener.begin == 1 && listener.end == 1);
    k->mouseDrag(mouse(*k,end.translated(0,-40),start,true)); k->mouseUp(mouse(*k,end,start,true));
    TK_CHECK(p.snapshotState() == afterOff && listener.end == 1);
    hostSet(ParamId::FltGlType,1); k->mouseWheelMove(mouse(*k,start,start,false),wheel);
    TK_CHECK(k->inGesture() && listener.begin == 2 && listener.end == 1);
    hostSet(ParamId::FltGlType,0); const auto afterWheel = p.snapshotState();
    TK_CHECK(!k->inGesture() && listener.end == 2); k->mouseWheelMove(mouse(*k,start,start,false),wheel);
    TK_CHECK(p.snapshotState() == afterWheel && listener.begin == 2 && listener.end == 2);
    parameter->removeListener(&listener);

    // A queued Return / focus-loss callback from the former active field cannot commit after OFF.
    hostSet(ParamId::FltGlType,1); k->beginNumericEntry(); auto* e = entry(*k); TK_CHECK(e != nullptr);
    std::function<void()> staleReturn, staleFocus;
    if (e) { e->setText("17000",false); staleReturn = e->onReturnKey; staleFocus = e->onFocusLost; }
    hostSet(ParamId::FltGlType,0); const auto beforeStale = p.snapshotState();
    if (staleReturn) staleReturn(); if (staleFocus) staleFocus();
    TK_CHECK(entry(*k) == nullptr && p.snapshotState() == beforeStale);
    hostSet(ParamId::FltGlType,1); if (staleReturn) staleReturn();
    TK_CHECK(std::abs(k->shownBase() - beforeStale.params[ParamId::FltGlCutoff]) < .01f);
    TK_CHECK(pump()); k->beginNumericEntry(); auto* fresh = entry(*k); TK_CHECK(fresh != nullptr);
    if (fresh) {
      fresh->setText("4200",false); const auto beforeFresh = p.snapshotState();
      if (staleReturn) staleReturn(); if (staleFocus) staleFocus();
      TK_CHECK(entry(*k) == fresh && p.snapshotState() == beforeFresh);
      Listener numeric; parameter->addListener(&numeric);
      const auto commit = fresh->onReturnKey, focusLost = fresh->onFocusLost;
      if (commit) { commit(); commit(); } if (focusLost) focusLost();
      TK_CHECK(std::abs(k->shownBase()-4200.f) < .01f && numeric.begin == 1 && numeric.end == 1);
      parameter->removeListener(&numeric);
      TK_CHECK(pump()); TK_CHECK(entry(*k) == nullptr); k->beginNumericEntry();
      auto* reopened = entry(*k); TK_CHECK(reopened != nullptr);
      if (reopened) { const auto cancel = reopened->onEscapeKey; if (cancel) cancel(); }
      TK_CHECK(pump());
    }

    // Modulation configuration survives OFF; direct ring gestures freeze, context choices remain usable.
    const auto oldMod = p.currentMod().routes; for (const auto& r : oldMod) TK_CHECK(p.modRemove(r.id).ok);
    ModRoute route; route.source=ModSource::Lfo1; route.dest=k->boundId(); route.depth=.25f; TK_CHECK(p.modAdd(route).ok); refresh();
    const auto size = k->density() == Density::XL ? NexusSize::XL : k->density() == Density::S ? NexusSize::S : NexusSize::Micro;
    const auto ring = nexusRingGeo(k->knobBox(),size,0);
    const auto dot = ring.centre.getPointOnCircumference(ring.radius,nexusAngle(parameter->convertTo0to1(modReach(k->boundId(),k->shownBase(),.25f))));
    TK_CHECK(k->ringAt(dot) == 0); k->mouseDown(mouse(*k,dot,dot,false)); TK_CHECK(k->heldRing() == 0);
    k->mouseDrag(mouse(*k,dot.translated(0,-12),dot,true));
    hostSet(ParamId::FltGlType,0); const auto heldOff = p.currentMod(); TK_CHECK(k->heldRing() == -1);
    k->mouseDrag(mouse(*k,dot.translated(0,-30),dot,true)); k->mouseUp(mouse(*k,dot,dot,true));
    TK_CHECK(p.currentMod() == heldOff);
    k->mouseDown(mouse(*k,dot,dot,false)); k->mouseDrag(mouse(*k,dot.translated(0,-25),dot,true)); k->mouseUp(mouse(*k,dot,dot,true));
    k->mouseDown(mouse(*k,dot,dot,false,juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::altModifier | juce::ModifierKeys::shiftModifier));
    k->mouseUp(mouse(*k,dot,dot,false));
    TK_CHECK(k->heldRing() == -1 && p.currentMod() == heldOff);
    const float base = k->shownBase(); k->menuChosen(100 + int(ModSource::Lfo2)); refresh();
    TK_CHECK(k->inactive() && p.currentMod().routes.size() == heldOff.routes.size()+1 && k->shownBase() == base);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.currentMod() == heldOff);
    k->menuChosen(3); TK_CHECK(p.midiLearnTarget() == idx(k->boundId())); p.setMidiLearnTarget(-1);
    k->menuChosen(4); TK_CHECK(m->context().inspected == k->boundId()); m->setInspectorOpen(false); refresh();
    save(*m,"performance-off-1440x900"); save(*k,"performance-cutoff-with-route-off-x3",3.f);
  }

  // Inactive linear controls retain their existing editable semantics: this request is for pots.
  {
    ContinuousControl linear(m->context(),ParamId::Macro3,Form::LinearH,Density::S);
    linear.setBounds(0,0,180,44); linear.setInactive(true,"linear regression");
    TK_CHECK(linear.isValueEditable()); linear.userSet(.37f); TK_CHECK(std::abs(linear.shownBase()-.37f)<1e-5f);
  }
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("off_knob_lock");
}
