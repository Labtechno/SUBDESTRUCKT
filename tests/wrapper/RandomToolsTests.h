#pragma once
#include "ui/RandomLinksChanges.h"

// Exercise the actual TOOLS controls and processor transactions, including Undo;
// the algorithm's seeded cases are covered separately by ST-RND-04/05.
static int testRandomTools(const char* directory) {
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
  host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->showSubTab(2, 6);
  const auto refresh = [&] { for (int i = 0; i < 3; ++i) m->refreshNow(); m->refreshLayout(); };
  refresh();
  juce::File out{juce::String(directory)}; out.createDirectory();
  int failures = 0, cases = 0;
  const auto check = [&](bool ok, const char* text) {
    ++cases; if (!ok) ++failures;
    std::printf("RANDOM-TOOLS %s %s\n", ok ? "PASS" : "FAIL", text);
  };
  const auto visit = [&](auto&& fn) {
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) { fn(c); for (auto* child : c.getChildren()) walk(*child); };
    walk(*m);
  };
  const auto find = [&](const char* id) {
    juce::Component* result = nullptr;
    visit([&](juce::Component& c) { if (c.getComponentID() == id) result = &c; });
    return result;
  };
  const auto toggle = [&](const char* id, bool state) {
    auto* b = dynamic_cast<juce::ToggleButton*>(find(id));
    if (!b) return false;
    b->setToggleState(state, juce::dontSendNotification); if (b->onClick) b->onClick();
    return true;
  };
  const auto click = [&](const char* id) {
    auto* b = dynamic_cast<juce::Button*>(find(id));
    if (!b || !b->isEnabled() || !b->onClick) return false;
    b->onClick(); refresh(); return true;
  };
  const auto save = [&](const char* name) {
    auto image = m->createComponentSnapshot(m->getLocalBounds(), true, 1.0f);
    auto stream = out.getChildFile(name).createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(image, *stream); }
  };
  auto* delays = dynamic_cast<juce::ToggleButton*>(find("eng.random.envelope_delays"));
  auto* links = dynamic_cast<juce::ToggleButton*>(find("eng.random.links"));
  auto* contextual = dynamic_cast<juce::ToggleButton*>(find("eng.random.contextual"));
  auto* wavetable = dynamic_cast<juce::ToggleButton*>(find("eng.random.wavetable_bank"));
  check(contextual && contextual->getToggleState(), "useful-parameters context is enabled by default");
  check(wavetable && !wavetable->getToggleState(), "wavetable selection is excluded by default");
  check(delays && links && !delays->getToggleState() && !links->getToggleState(), "envelope delays and links excluded by default");
  save("random-tools-default-1440x900.png");
  constexpr std::array<ParamId, 5> delayIds{ParamId::AmpDelay, ParamId::EnvWtDelay, ParamId::EnvFmDelay, ParamId::EnvAux1Delay, ParamId::EnvAux2Delay};
  auto base = p.snapshotState();
  for (size_t i = 0; i < delayIds.size(); ++i) base.params[delayIds[i]] = 0.25f + float(i) * 0.5f;
  p.applyState(base); refresh(); base = p.snapshotState();
  check(click("eng.random.randomize"), "Randomize button invokes the processor");
  auto after = p.snapshotState();
  bool kept = true, otherChanged = false;
  for (auto id : delayIds) kept &= after.params[id] == base.params[id];
  for (int i = 0; i < kNumParams; ++i) otherChanged |= after.params.v[i] != base.params.v[i];
  check(kept && otherChanged, "Randomize preserves nonzero delays while varying other controls");
  check(after.bank == base.bank && after.bankRaw == base.bankRaw, "Randomize preserves the wavetable when its option is off");
  kept = after.routes == base.routes && after.mod == base.mod;
  for (int s = 0; s < kMaxRoutes; ++s) kept &= after.params[routeSlotInfo(s).depthParam] == base.params[routeSlotInfo(s).depthParam];
  check(kept, "default Randomize preserves connections and their amounts");
  check(p.undo() && p.snapshotState() == base, "one Undo restores the whole default draw");
  check(p.redo() && p.snapshotState() == after, "Redo restores exactly the same draw");
  p.applyState(base); toggle("eng.random.envelope_delays", true);
  click("eng.random.randomize"); after = p.snapshotState();
  bool changed = false;
  for (auto id : delayIds) changed |= after.params[id] != base.params[id];
  check(changed, "explicit envelope-delay opt-in reaches the processor");
  toggle("eng.random.envelope_delays", false);

  // A single-frame factory table has no X/Y timbre variation. Exercise the
  // actual option in both positions, with the same starting state and seed.
  visit([&](juce::Component& c) {
    if (auto* b = dynamic_cast<juce::ToggleButton*>(&c))
      for (int f = 0; f < int(RandomFamily::Count); ++f)
        if (b->getButtonText() == randomFamilyName(static_cast<RandomFamily>(f)))
          b->setToggleState(static_cast<RandomFamily>(f) == RandomFamily::Wavetable, juce::dontSendNotification);
  });
  base = defaultState(); base.params[ParamId::WtX] = 0.37f; base.params[ParamId::WtY] = 0.61f;
  p.applyState(base); refresh(); base = p.snapshotState();
  check(click("eng.random.randomize"), "contextual draw executes through the Randomize control");
  after = p.snapshotState();
  check(after.params[ParamId::WtX] == paramSpec(ParamId::WtX).defaultValue &&
        after.params[ParamId::WtY] == paramSpec(ParamId::WtY).defaultValue,
        "context resets both ineffective axes of Saw b5 to their defaults");
  auto* summary = dynamic_cast<juce::Label*>(find("eng.random.summary"));
  check(p.randomResetInactive() >= 2 && summary && summary->getText().contains(juce::String::fromUTF8("inactifs réinitialisés")),
        "last Randomize reports inactive values actually reset");
  check(p.undo() && p.snapshotState() == base, "Undo restores the complete contextual draw");
  check(click("eng.random.mutate"), "Mutate executes through its actual control");
  after = p.snapshotState();
  check(after.params[ParamId::WtX] == base.params[ParamId::WtX] && after.params[ParamId::WtY] == base.params[ParamId::WtY] &&
        p.randomResetInactive() < 0 && p.randomSkippedInactive() > 0 && summary &&
        summary->getText().contains(juce::String::fromUTF8("inactifs préservés")),
        "Mutate preserves inactive axis values and reports preservation instead of resetting");
  check(toggle("eng.random.contextual", false), "context can be explicitly disabled");
  p.applyState(base); refresh();
  click("eng.random.randomize"); after = p.snapshotState();
  check(after.params[ParamId::WtX] != base.params[ParamId::WtX] || after.params[ParamId::WtY] != base.params[ParamId::WtY],
        "context opt-out reaches the processor and permits the legacy axis draw");
  check(p.randomSkippedInactive() == 0 && p.randomResetInactive() == 0 && summary &&
        summary->getText().contains(juce::String::fromUTF8("0 inactifs réinitialisés")),
        "legacy Randomize reports no context exclusions or resets");
  m->showSubTab(1, 0); refresh(); m->showSubTab(2, 6); refresh();
  check(contextual && !contextual->getToggleState(), "navigation preserves the chosen context option");
  toggle("eng.random.contextual", true);

  // With only Wavetable selected, its explicit opt-in changes the bank and
  // settings in one transaction. Other protections remain independent.
  p.applyState(base); refresh(); base = p.snapshotState();
  check(toggle("eng.random.wavetable_bank", true) && click("eng.random.randomize"), "wavetable opt-in executes through the Randomize control");
  after = p.snapshotState();
  check(after.bank != base.bank, "Randomize selects another factory wavetable when permitted");
  kept = after.routes == base.routes && after.mod == base.mod;
  for (auto id : delayIds) kept &= after.params[id] == base.params[id];
  for (int s = 0; s < kMaxRoutes; ++s) kept &= after.params[routeSlotInfo(s).depthParam] == base.params[routeSlotInfo(s).depthParam];
  check(kept, "wavetable selection preserves excluded delays and connections");
  check(p.undo() && p.snapshotState() == base && p.redo() && p.snapshotState() == after,
        "one Undo and Redo restore the complete wavetable draw");
  refresh(); save("random-tools-wavetable-on-1440x900.png");
  check(click("eng.random.mutate") && p.snapshotState().bank == after.bank,
        "Mutate keeps the wavetable even when bank selection is checked");
  const auto beforeBankNavigation = p.snapshotState();
  m->showSubTab(1, 0); refresh(); m->showSubTab(2, 6); refresh();
  check(wavetable && wavetable->getToggleState() && p.snapshotState() == beforeBankNavigation,
        "navigation preserves the wavetable option and current sound");

  // Two real draws with filters held OFF must leave no stale cutoff behind,
  // while locks, excluded families and envelope-delay protection still win.
  visit([&](juce::Component& c) {
    if (auto* b = dynamic_cast<juce::ToggleButton*>(&c))
      for (int f = 0; f < int(RandomFamily::Count); ++f)
        if (b->getButtonText() == randomFamilyName(static_cast<RandomFamily>(f)))
          b->setToggleState(static_cast<RandomFamily>(f) == RandomFamily::Filters, juce::dontSendNotification);
  });
  base = defaultState();
  base.params[ParamId::FltWtCutoff] = 7400.0f;
  base.params[ParamId::FltWtRes] = 0.77f;
  base.params[ParamId::WtX] = 0.37f;
  base.params[ParamId::AmpDelay] = 0.8f;
  m->context().random.locks.insert({ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType, ParamId::FltWtRes});
  p.applyState(base); refresh(); base = p.snapshotState();
  check(click("eng.random.randomize") && p.snapshotState().params[ParamId::FltWtCutoff] == paramSpec(ParamId::FltWtCutoff).defaultValue,
        "Randomize resets stale cutoff when its filter is OFF");
  check(click("eng.random.randomize") && p.snapshotState().params[ParamId::FltWtCutoff] == paramSpec(ParamId::FltWtCutoff).defaultValue,
        "a second Randomize keeps inactive cutoff at its default");
  after = p.snapshotState();
  check(after.params[ParamId::FltWtType] == 0 && after.params[ParamId::FltWtRes] == base.params[ParamId::FltWtRes] &&
        after.params[ParamId::WtX] == base.params[ParamId::WtX] && after.params[ParamId::AmpDelay] == base.params[ParamId::AmpDelay],
        "inactive resets respect locks, excluded families and excluded envelope delays");
  m->context().random.locks.clear();

  // Isolate the link randomizer from parameter families, then preserve both an
  // explicit lock and an existing DELAY modulation throughout a full redraw.
  visit([&](juce::Component& c) {
    if (auto* b = dynamic_cast<juce::ToggleButton*>(&c))
      for (int f = 0; f < int(RandomFamily::Count); ++f)
        if (b->getButtonText() == randomFamilyName(static_cast<RandomFamily>(f))) b->setToggleState(false, juce::dontSendNotification);
  });
  p.applyState(base); refresh(); base = p.snapshotState();
  check(click("eng.random.randomize") && p.snapshotState() == base,
        "excluding Wavetable preserves the bank and settings despite its checked option");
  toggle("eng.random.wavetable_bank", false);
  base = defaultState();
  // Keep the contextual option enabled: a real two-axis table and four audible
  // operators provide enough useful destinations for all three requested nets.
  base.bank = "factory:metal";
  for (auto id : {ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level})
    base.params[id] = 0.25f;
  ModRoute locked; locked.source = ModSource::Lfo1; locked.dest = ParamId::WtX; locked.depth = 0.3f; locked.locked = true;
  modAdd(base.mod, locked);
  ModRoute protectedDelay; protectedDelay.source = ModSource::Lfo2; protectedDelay.dest = ParamId::AmpDelay; protectedDelay.depth = 0.2f;
  modAdd(base.mod, protectedDelay);
  p.applyState(base); refresh(); base = p.snapshotState();
  check(toggle("eng.random.links", true) && toggle("eng.random.links.fm", true) && toggle("eng.random.links.cross", true) &&
        toggle("eng.random.links.modulation", true), "three independent networks are available");
  auto* mode = dynamic_cast<juce::ComboBox*>(find("eng.random.links.mode"));
  auto* count = dynamic_cast<juce::Slider*>(find("eng.random.links.count"));
  check(mode && count, "mode and link count controls are present");
  if (mode) { mode->setSelectedId(3, juce::dontSendNotification); if (mode->onChange) mode->onChange(); }
  if (count) count->setValue(4, juce::sendNotificationSync);
  check(click("eng.random.randomize"), "Create network executes via the actual Randomize button");
  after = p.snapshotState();
  int fm = 0, cross = 0;
  for (const auto& r : after.routes) {
    const int s = routeSlot(r.src, r.dst);
    if (s >= 0) (routeSlotInfo(s).kind == RouteKind::Internal ? fm : cross)++;
  }
  check(fm == 4 && cross == 4 && after.mod.routes.size() == 4, "Create produces the requested count in each chosen network");
  kept = true;
  for (const auto& r : base.mod.routes)
    kept &= std::find(after.mod.routes.begin(), after.mod.routes.end(), r) != after.mod.routes.end();
  check(kept, "locked connection and existing DELAY connection are preserved");
  std::string error;
  check(validateState(after, error), "generated processor state is valid");
  auto* changes = dynamic_cast<RandomLinksChanges*>(find("random.links.changes"));
  check(changes && changes->addedCount() > 0, "last draw displays actual added connections");
  refresh(); save("random-tools-generated-1440x900.png");
  check(p.undo() && p.snapshotState() == base && p.redo() && p.snapshotState() == after, "one Undo and Redo cover all three networks together");
  const auto beforeNavigation = p.snapshotState();
  m->showSubTab(1, 0); refresh(); m->showSubTab(2, 6); refresh();
  check(p.snapshotState() == beforeNavigation && links && links->getToggleState(), "navigation preserves sound and chosen Random options");
  auto& vp = m->viewport();
  check(vp.getViewedComponent() && vp.getViewedComponent()->getHeight() <= vp.getMaximumVisibleHeight(), "TOOLS fits the default 1440x900 window");
  bool contained = true;
  visit([&](juce::Component& c) {
    if (!c.isShowing() || !m->currentView()->isParentOf(&c)) return;
    if (!(dynamic_cast<juce::Button*>(&c) || dynamic_cast<juce::ComboBox*>(&c) || dynamic_cast<juce::Slider*>(&c))) return;
    const auto rect = vp.getLocalArea(&c, c.getLocalBounds());
    const bool fits = juce::Rectangle<int>(0, 0, vp.getMaximumVisibleWidth(), vp.getMaximumVisibleHeight()).contains(rect);
    if (!fits) std::printf("RANDOM-TOOLS OUTSIDE %s %s\n", c.getComponentID().toRawUTF8(), rect.toString().toRawUTF8());
    contained &= fits;
  });
  check(contained, "all visible Random controls are inside the viewport");
  toggle("eng.random.links", false); refresh(); save("random-tools-links-off-1440x900.png");
  if (auto* diag = dynamic_cast<juce::Button*>(find("eng.random.diagnostics_toggle")); diag && diag->onClick) {
    diag->onClick(); refresh(); check(m->viewport().getViewedComponent()->getHeight() > 0, "diagnostic details remain accessible");
  }
  std::printf("RANDOM-TOOLS RESULT %d checks, %d failures\n", cases, failures);
  p.editorBeingDeleted(editor.get()); host.removeChildComponent(m); editor.reset(); host.removeFromDesktop();
  DisplayPrefs::setPathOverride(""); help::Prefs::setPathOverride(""); MidiLearnMap::setPathOverride("");
  return failures ? 1 : 0;
}
