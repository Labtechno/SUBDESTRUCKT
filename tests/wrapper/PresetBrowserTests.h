#pragma once
#include "ui/PresetLibraryPanel.h"

// Test the real browser and processor together. Browsing and library metadata must
// never become sound transactions; loading is explicit, undoable and exactly once.
static int testPresetBrowser(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile sandbox(".preset-browser"), display(".txt"), helpFile(".txt"), midi(".txt");
  const auto temporary = sandbox.getFile(); temporary.createDirectory();
  const auto library = temporary.getChildFile("Presets");
  const juce::File out{juce::String(directory)}; out.createDirectory();
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p(library.getFullPathName().toStdString());
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) { TK_CHECK(false); return tk::finish("preset_browser"); }
  juce::Component host;
  host.setBounds(0,0,1440,900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440,900); m->setZoomPercent(100); m->setInspectorOpen(false);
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
  const auto refresh = [&] { m->refreshLayout(); m->refreshNow(); };
  const auto findComponent = [&](juce::Component& root, const juce::String& id) {
    juce::Component* result = nullptr;
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) {
      if (c.getComponentID() == id) result = &c;
      for (auto* child : c.getChildren()) visit(*child);
    };
    visit(root); return result;
  };
  const auto click = [&](const char* id) {
    auto* button = dynamic_cast<juce::Button*>(findComponent(*m,id));
    TK_CHECK(button != nullptr && button->isShowing() && button->isEnabled());
    if (button) { button->triggerClick(); TK_CHECK(pump()); }
    refresh();
  };
  const auto save = [&](const char* filename) {
    const auto img = m->createComponentSnapshot(m->getLocalBounds(),true,1.f);
    auto stream = out.getChildFile(filename).createOutputStream();
    TK_CHECK(stream != nullptr);
    if (stream) { stream->setPosition(0); stream->truncate(); TK_CHECK(juce::PNGImageFormat().writeImageToStream(img,*stream)); }
  };
  const auto listAtStart = p.presets();
  const auto byName = [&](const std::string& name) {
    for (const auto& preset : listAtStart) if (preset.name == name) return preset;
    TK_CHECK(false); return PresetInfo{};
  };
  const auto cross = byName("Cross Metal"), bell = byName("FM Bell Bank");
  const auto crossKey = presetIdentity(cross), bellKey = presetIdentity(bell);
  const auto soundBefore = p.snapshotState(); const auto undoBefore = p.undoLabel();
  const auto initialIdentity = p.currentPresetIdentity(); const bool dirtyBefore = p.dirty();
  const auto noSoundChange = [&] {
    TK_CHECK(p.snapshotState() == soundBefore && p.undoLabel() == undoBefore && p.dirty() == dirtyBefore);
    TK_CHECK(p.currentPresetIdentity() == initialIdentity);
  };
  m->setPresetLibraryOpen(true); refresh();
  auto* panel = m->presetLibrary();
  TK_CHECK(m->presetLibraryOpen() && panel != nullptr);
  if (!panel) { p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop(); return tk::finish("preset_browser"); }
  TK_CHECK(panel->resultCount() == 7 && panel->currentIdentity() == initialIdentity);
  TK_CHECK(panel->selectPreset(crossKey));
  TK_CHECK(panel->selectedIdentity() == crossKey && panel->currentIdentity() != crossKey);
  noSoundChange();

  // Search matches real names/tags without changing the current sound. Facets are conjunctive.
  panel->setSearchText("fM bElL"); TK_CHECK(panel->resultCount() == 1 && panel->visiblePresets().front().name == "FM Bell Bank");
  panel->setSearchText("metal"); TK_CHECK(panel->resultCount() == 1 && panel->visiblePresets().front().name == "Cross Metal");
  panel->setTagSelected("fm",true); TK_CHECK(panel->resultCount() == 0);
  save("presets-empty-results-1440x900.png");
  panel->clearFilters(); panel->setSource(PresetLibraryPanel::Source::All);
  TK_CHECK(panel->resultCount() == 7);
  panel->setTagSelected("cross",true); panel->setTagSelected("metal",true); TK_CHECK(panel->resultCount() == 1);
  panel->clearFilters(); panel->setSource(PresetLibraryPanel::Source::All);
  panel->setCollection("FACTORY"); TK_CHECK(panel->resultCount() == 7);
  panel->setSource(PresetLibraryPanel::Source::User); TK_CHECK(panel->resultCount() == 0);
  panel->clearFilters(); panel->setSource(PresetLibraryPanel::Source::Recent); TK_CHECK(panel->resultCount() == 0);
  panel->setSource(PresetLibraryPanel::Source::All); TK_CHECK(panel->selectPreset(crossKey));
  noSoundChange();

  // The actual detail favorite button and the filtered list share one persistent factory favorite.
  click("preset.library.favorite");
  TK_CHECK(panel->selectedPreset() && panel->selectedPreset()->favorite);
  panel->setSource(PresetLibraryPanel::Source::Favorites);
  TK_CHECK(panel->resultCount() == 1 && panel->visiblePresets().front().name == "Cross Metal");
  {
    const auto reopened = PresetLibrary(library.getFullPathName().toStdString()).list();
    bool found = false; for (const auto& item : reopened) if (presetIdentity(item) == crossKey) found = item.favorite;
    TK_CHECK(found);
  }
  panel->setSource(PresetLibraryPanel::Source::All); TK_CHECK(panel->selectPreset(crossKey));
  {
    auto& rows = panel->resultList(); const auto now = juce::Time::getCurrentTime();
    const juce::Point<float> starPoint(23,rows.getRowHeight()*.5f);
    const juce::MouseEvent starClick(juce::Desktop::getInstance().getMainMouseSource(),starPoint,juce::ModifierKeys::leftButtonModifier,
                                    0.f,0.f,0.f,0.f,0.f,&rows,&rows,now,starPoint,now,1,false);
    rows.getModel()->listBoxItemClicked(rows.getSelectedRow(),starClick);
    auto* detailStar = dynamic_cast<juce::Button*>(findComponent(*panel,"preset.library.favorite"));
    TK_CHECK(panel->selectedPreset() && !panel->selectedPreset()->favorite && detailStar && !detailStar->getToggleState());
    rows.getModel()->listBoxItemClicked(rows.getSelectedRow(),starClick);
    TK_CHECK(panel->selectedPreset() && panel->selectedPreset()->favorite && detailStar && detailStar->getToggleState());
  }
  noSoundChange();

  // Actual focus dispatch, including Escape while TextEditor owns focus; underlying space is preserved.
  panel->focusSearch(); TK_CHECK(pump());
  auto* peer = host.getPeer(); TK_CHECK(peer != nullptr);
  if (peer) {
    TK_CHECK(peer->handleKeyPress(juce::KeyPress(juce::KeyPress::downKey)));
    TK_CHECK(panel->selectedIdentity() != crossKey); noSoundChange();
    TK_CHECK(peer->handleKeyPress(juce::KeyPress(juce::KeyPress::upKey)));
    TK_CHECK(panel->selectedIdentity() == crossKey);
    TK_CHECK(peer->handleKeyPress(juce::KeyPress(juce::KeyPress::escapeKey)));
    TK_CHECK(!m->presetLibraryOpen() && m->space() == 0);
  }
  m->setPresetLibraryOpen(true); refresh(); panel = m->presetLibrary();
  TK_CHECK(panel->selectPreset(crossKey));
  noSoundChange();

  // Main native evidence: the selected Cross Metal is still distinct from the currently loaded Init.
  const auto layout = [&] {
    const auto pane = m->getLocalArea(panel,panel->getLocalBounds());
    TK_CHECK(m->getLocalBounds().contains(pane) && pane.getY() >= m->barHeight());
    for (const auto* id : {"preset.library.search","preset.library.list","preset.library.close","preset.library.load","preset.library.favorite"}) {
      auto* c = findComponent(*panel,id); TK_CHECK(c != nullptr && c->isShowing());
      if (c) TK_CHECK(panel->getLocalBounds().contains(panel->getLocalArea(c,c->getLocalBounds())) && c->getWidth() > 0 && c->getHeight() > 0);
    }
    auto* load = findComponent(*panel,"preset.library.load");
    if (load) TK_CHECK(!panel->getLocalArea(load,load->getLocalBounds()).intersects(panel->getLocalArea(&panel->resultList(),panel->resultList().getLocalBounds())));
    TK_CHECK(m->panicButton().isShowing() && !pane.intersects(m->getLocalArea(&m->panicButton(),m->panicButton().getLocalBounds())));
  };
  layout(); save("presets-library-1440x900.png");
  host.setSize(960,640); m->setSize(960,640); refresh(); layout(); save("presets-library-960x640.png");
  host.setSize(1440,900); m->setSize(1440,900); refresh();

  // Enter, double-click and the load button each create one sound transaction, not one per selection.
  TK_CHECK(!p.canUndo());
  panel->focusSearch(); TK_CHECK(pump());
  if (peer) TK_CHECK(peer->handleKeyPress(juce::KeyPress(juce::KeyPress::returnKey)));
  refresh(); panel->refreshCurrentPreset();
  TK_CHECK(p.currentPresetIdentity() == crossKey && panel->currentIdentity() == crossKey && !p.dirty());
  TK_CHECK(p.snapshotState() != soundBefore && p.canUndo());
  const auto loadedCross = p.snapshotState();
  std::uint64_t recentBeforeEdit = 0;
  for (const auto& item : p.presets()) if (presetIdentity(item) == crossKey) recentBeforeEdit = item.recentOrder;
  TK_CHECK(p.transact([](PluginState& state) { state.params[ParamId::Macro4] = .37f; return true; },"browser edit regression"));
  refresh(); panel->refreshCurrentPreset();
  TK_CHECK(p.dirty() && p.currentPresetIdentity() == crossKey && panel->currentIdentity() == crossKey);
  std::uint64_t recentAfterEdit = 0;
  for (const auto& item : p.presets()) if (presetIdentity(item) == crossKey) recentAfterEdit = item.recentOrder;
  TK_CHECK(recentBeforeEdit > 0 && recentAfterEdit == recentBeforeEdit);
  TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState() == loadedCross);
  TK_CHECK(p.undo()); refresh(); panel->refreshCurrentPreset();
  TK_CHECK(p.snapshotState() == soundBefore && !p.canUndo() && panel->currentIdentity() != crossKey);
  panel->refreshLibrary(); panel->setSource(PresetLibraryPanel::Source::Recent);
  TK_CHECK(panel->resultCount() == 1 && panel->visiblePresets().front().name == "Cross Metal");
  panel->setSource(PresetLibraryPanel::Source::All); TK_CHECK(panel->selectPreset(bellKey));
  auto& list = panel->resultList(); const int row = list.getSelectedRow(); TK_CHECK(row >= 0 && list.getModel() != nullptr);
  if (row >= 0 && list.getModel()) {
    const auto point = list.getRowPosition(row,true).getCentre().toFloat(); const auto now = juce::Time::getCurrentTime();
    const juce::MouseEvent mouse(juce::Desktop::getInstance().getMainMouseSource(),point,juce::ModifierKeys::leftButtonModifier,
                                 0.f,0.f,0.f,0.f,0.f,&list,&list,now,point,now,2,false);
    list.getModel()->listBoxItemDoubleClicked(row,mouse);
  }
  refresh(); TK_CHECK(p.currentPresetIdentity() == bellKey && p.snapshotState() != soundBefore);
  TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState() == soundBefore && !p.canUndo());
  TK_CHECK(panel->selectPreset(crossKey)); click("preset.library.load");
  TK_CHECK(p.currentPresetIdentity() == crossKey && p.snapshotState() != soundBefore);
  TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState() == soundBefore && !p.canUndo());
  panel->refreshLibrary(); panel->setSource(PresetLibraryPanel::Source::Recent);
  TK_CHECK(panel->resultCount() == 2 && panel->visiblePresets().front().name == "Cross Metal");

  // The global arrows continue from the sound loaded in this browser, not a stale toolbar index.
  panel->setSource(PresetLibraryPanel::Source::All); TK_CHECK(panel->selectPreset(bellKey));
  TK_CHECK(panel->loadSelected()); refresh();
  const auto clickBarTitle = [&](const char* title) {
    juce::Button* found = nullptr;
    for (auto* child : m->barComponent().getChildren())
      if (auto* button = dynamic_cast<juce::Button*>(child); button && button->getTitle() == title) found = button;
    TK_CHECK(found != nullptr);
    if (found) { found->triggerClick(); TK_CHECK(pump()); refresh(); }
  };
  clickBarTitle("Next preset"); TK_CHECK(p.currentPresetIdentity() == presetIdentity(byName("Doom Fold Comb")));
  clickBarTitle("Previous preset"); TK_CHECK(p.currentPresetIdentity() == bellKey);
  TK_CHECK(p.undo()); TK_CHECK(p.undo()); TK_CHECK(p.undo()); refresh();
  TK_CHECK(p.snapshotState() == soundBefore && !p.canUndo());

  // Import is a library operation; invalid data does not alter sound, selection, Undo or loaded identity.
  const auto sourceDir = temporary.getChildFile("Bank"); sourceDir.createDirectory();
  const auto good = sourceDir.getChildFile("PERC01 - User Bell.sdpreset"), bad = sourceDir.getChildFile("Broken.sdpreset");
  TK_CHECK(good.replaceWithText(encodeState(soundBefore,"browser-test",StateScope::Preset)));
  TK_CHECK(sourceDir.getChildFile("library.txt").replaceWithText("PERC01 - User Bell.sdpreset\tPERC01,percussion,Bell\t0\n"));
  TK_CHECK(bad.replaceWithText("this is not a preset"));
  panel->setSource(PresetLibraryPanel::Source::All);
  const auto beforeImport = p.snapshotState(); const auto undoImport = p.undoLabel(); const auto identityImport = p.currentPresetIdentity();
  TK_CHECK(panel->importFiles({bad.getFullPathName().toStdString()}) == 0);
  TK_CHECK(panel->resultCount() == 7 && p.snapshotState() == beforeImport && p.undoLabel() == undoImport && p.currentPresetIdentity() == identityImport);
  TK_CHECK(panel->statusText().isNotEmpty());
  TK_CHECK(panel->importFiles({good.getFullPathName().toStdString()}) == 1);
  TK_CHECK(p.snapshotState() == beforeImport && p.undoLabel() == undoImport && p.currentPresetIdentity() == identityImport);
  panel->clearFilters(); panel->setSource(PresetLibraryPanel::Source::User); TK_CHECK(panel->resultCount() == 1);
  if (panel->resultCount() == 1) {
    const auto imported = panel->visiblePresets().front();
    TK_CHECK(!imported.factory && imported.name == "PERC01 - User Bell" && imported.collection == "PERC01");
    TK_CHECK(std::find(imported.tags.begin(),imported.tags.end(),"Bell") != imported.tags.end());
    TK_CHECK(panel->selectPreset(presetIdentity(imported))); TK_CHECK(panel->toggleSelectedFavorite());
    TK_CHECK(panel->selectedPreset() && panel->selectedPreset()->favorite);
  }
  save("presets-user-import-1440x900.png");
  TK_CHECK(p.snapshotState() == beforeImport && p.undoLabel() == undoImport);

  // Closing returns to exactly the original workspace rather than navigating to Engineering/State.
  m->setPresetLibraryOpen(false); m->showSubTab(1,0); refresh();
  const auto viewPosition = m->viewport().getViewPosition();
  m->setPresetLibraryOpen(true); refresh(); click("preset.library.close");
  TK_CHECK(!m->presetLibraryOpen() && m->space() == 1 && m->viewport().getViewPosition() == viewPosition);
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  temporary.deleteRecursively();
  return tk::finish("preset_browser");
}
