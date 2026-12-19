#pragma once
#include "ui/MatrixPage.h"
#include "ui/FlowPanel.h"
#include "ui/ModEditors.h"
#include "ui/CurveEditors.h"
#include "ui/NeuralViews.h"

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
    if (stream) {
      stream->setPosition(0);
      stream->truncate();
      juce::PNGImageFormat().writeImageToStream(img, *stream);
    }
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
  check(m->getWidth() == 1440 && m->getHeight() == 900 && m->zoomPercent() == 100,
        "default window remains 1440x900 at 100 percent");
  save(*m, "1440x900-performance");
  check(m->numTabs(1) == 6, "six Sound Design tabs");
  // The expanded catalogue must be selectable through both real selectors,
  // with the same stable bank identity used by presets and Undo.
  m->showSubTab(1, 0); m->refreshNow(); m->refreshLayout();
  juce::ComboBox* waveBanks = nullptr;
  visit([&](juce::Component& c) {
    if (c.getTitle() == "Wavetable bank" && c.isShowing()) waveBanks = dynamic_cast<juce::ComboBox*>(&c);
  });
  check(waveBanks && waveBanks->getNumItems() >= 30 && waveBanks->getItemText(29) == "Noise Constellation",
        "Sound Design exposes all thirty factory banks in stable order");
  const auto beforeBank = p.snapshotState();
  if (waveBanks) {
    waveBanks->setSelectedId(30, juce::dontSendNotification);
    if (waveBanks->onChange) waveBanks->onChange();
  }
  m->refreshNow(); m->refreshLayout();
  check(p.currentBank() == "factory:noise_constellation", "new bank selection reaches the actual processor");
  save(*m, "1440x900-wavetable-catalogue30");
  m->showSubTab(2, 3); m->refreshNow(); m->refreshLayout();
  juce::ComboBox* labBanks = nullptr;
  visit([&](juce::Component& c) {
    if (c.getComponentID() == "action:eng.bank.bank") labBanks = dynamic_cast<juce::ComboBox*>(&c);
  });
  check(labBanks && labBanks->getNumItems() >= 30 && labBanks->getSelectedId() == 30 &&
            labBanks->getItemText(29).startsWith("Noise Constellation"),
        "Bank Lab catalogue and selected bank agree with Sound Design");
  save(*m, "1440x900-banklab-catalogue30");
  check(p.undo() && p.snapshotState() == beforeBank, "one Undo restores the previous bank and complete patch");
  for (auto size : {juce::Point<int>{1536, 1024}, juce::Point<int>{1440, 1000}, juce::Point<int>{1440, 900}, juce::Point<int>{2560, 1600}}) {
    m->setSize(size.x, size.y);
    host.setSize(size.x, size.y);
    if (size.x >= 1440) {
      auto& header = m->barComponent();
      bool fits = header.getHeight() <= 76 && m->peakDisplay().getHeight() >= 44 && m->panicButton().isShowing();
      std::vector<juce::Rectangle<int>> boxes;
      for (auto* child : header.getChildren()) if (child->isShowing()) {
        fits &= !child->getBounds().isEmpty() && header.getLocalBounds().contains(child->getBounds());
        for (auto b : boxes) fits &= !b.intersects(child->getBounds());
        boxes.push_back(child->getBounds());
      }
      check(fits, "compact header keeps every visible control separate and PEAK at full height");
    }
    for (auto st : std::vector<std::pair<int, int>>{{1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 0}, {2, 1}, {2, 3}, {2, 4}, {2, 6}})
    for (int sub=0; sub<(st.first==1 && st.second==0 ? 3 : 1); ++sub) {
      if (st.first==1 && st.second==0) m->showSubContext(1,0,sub);
      else m->showSubTab(st.first, st.second);
      for (int tick = 0; tick < 3; ++tick) m->refreshNow();
      m->refreshLayout();
      m->viewport().setViewPosition(0, 0);
      const auto name = juce::String(size.x) + "x" + juce::String(size.y) + "-" + juce::String(st.first) + "-" + juce::String(st.second) + (sub ? "-" + juce::String(sub) : juce::String());
      std::set<int> ids;
      bool contained = true, withinViewport = true;
      int viewportControls = 0;
      const bool checkViewport = size.x >= 1440 && st.first == 1 && st.second < 5;
      auto& vp = m->viewport();
      const juce::Rectangle<int> visibleArea(0, 0, vp.getMaximumVisibleWidth(), vp.getMaximumVisibleHeight());
      visit([&](juce::Component& c) {
        if (c.isShowing() && dynamic_cast<BoundControl*>(&c) && !dynamic_cast<CurveHandle*>(&c) && !dynamic_cast<TimeEnvelopeEditor*>(c.getParentComponent())) {
          auto* b = dynamic_cast<BoundControl*>(&c);
          if (b->boundId() != ParamId::Count) ids.insert(idx(b->boundId()));
          if (c.getParentComponent() && !c.getParentComponent()->getLocalBounds().contains(c.getBounds())) {
            std::printf("OUTSIDE %s %s %s parent %s\n", name.toRawUTF8(), c.getTitle().toRawUTF8(), c.getBounds().toString().toRawUTF8(),
                        c.getParentComponent()->getLocalBounds().toString().toRawUTF8());
            contained = false;
          }
          if (checkViewport && m->currentView()->isParentOf(&c)) {
            ++viewportControls;
            const auto actual = vp.getLocalArea(&c, c.getLocalBounds());
            if (!visibleArea.contains(actual)) {
              std::printf("OFFSCREEN %s %s %s viewport %s\n", name.toRawUTF8(), c.getTitle().toRawUTF8(), actual.toString().toRawUTF8(),
                          visibleArea.toString().toRawUTF8());
              withinViewport = false;
            }
          }
        }
      });
      check(contained, (name + " controls within panels").toRawUTF8());
      if (checkViewport) check(withinViewport && viewportControls > 0, (name + " controls visible without page scrolling").toRawUTF8());
      if (size.x >= 1440) {
        const auto* view = vp.getViewedComponent();
        const bool fits = view && view->getWidth() <= vp.getMaximumVisibleWidth() && view->getHeight() <= vp.getMaximumVisibleHeight();
        if (!fits && view) std::printf("PAGE SCROLL %s content %dx%d visible %dx%d\n", name.toRawUTF8(), view->getWidth(), view->getHeight(),
                                      vp.getMaximumVisibleWidth(), vp.getMaximumVisibleHeight());
        check(fits, (name + " no outer page scrolling at 100 percent").toRawUTF8());
      }
      save(*m, name);
      visit([&](juce::Component& c) {
        if (dynamic_cast<SpaceView*>(&c) && c.isShowing()) save(c, name + "-page");
      });
      if (size.x >= 1440 && st.first == 2 && st.second <= 1) {
        NetworkTool* tool = nullptr;
        visit([&](juce::Component& c) {
          if (auto* q = dynamic_cast<NetworkTool*>(&c); q && q->isShowing()) tool = q;
        });
        int selected = -1;
        if (tool) {
          for (int slot : tool->slots()) if (tool->present(slot)) {
            selected = slot;
            if (tool->routeName(slot).containsIgnoreCase("PHASE")) break;
          }
          if (selected >= 0) {
            tool->selectSlot(selected);
            tool->tick();
          }
        }
        check(tool && selected >= 0 && tool->selectedSlot() == selected, (name + " populated connection focus").toRawUTF8());
        save(*m, name + "-selected");
        if (tool) tool->clearSelection();
      }
      if (size.x >= 1440 && st.first == 1 && st.second == 5) {
        MatrixPage* q = nullptr;
        visit([&](juce::Component& c) { if (auto* page = dynamic_cast<MatrixPage*>(&c); page && page->isShowing()) q = page; });
        if (q) {
          q->selectLink(p.currentMod().routes.front().id);
          q->cellMenuChosen(0, 5, 613);
          q->refresh();
          check(q->rowCount() == 8, (name + " comparable eight-route advanced view").toRawUTF8());
          save(*m, name + "-advanced-8");
          juce::Button* fold = nullptr;
          visit([&](juce::Component& c) {
            if (auto* b = dynamic_cast<juce::Button*>(&c); b && b->isShowing() && b->getButtonText() == "REPLIER") fold = b;
          });
          if (fold && fold->onClick) fold->onClick();
        }
      }
    }
  }
  check(values == p.parameters().values(), "navigation preserves all parameter values");
  // The actual painted knob and value geometries must also remain usable for
  // both the large WT controls and the compact inline FM controls.
  m->setSize(1536, 1024);
  host.setSize(1536, 1024);
  const auto mouse = [](juce::Component& c, juce::Point<float> pos, juce::Point<float> down, bool dragged) {
    const auto now = juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos,
                            juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                            &c, &c, now, down, now, 1, dragged);
  };
  // Adaptation declaree (decision du proprietaire du 2026-12-08 : « Tous les potards off doivent etre dans cette position
  // avec impossibilite de tourner le potard ») : avec la table Saw par defaut, WT X est OFF, donc verrouille ; le geste
  // se verifie sur une table dont l'axe X est disponible, comme DAY-RINGS et MO-ALT-02. Criteres inchanges.
  check(p.setBank("factory:basic"), "workflow WT knob uses a bank whose X axis is available");
  for (const auto& target : {std::pair<int, ParamId>{0, ParamId::WtX}, {1, ParamId::Op1Ratio}}) {
    if (!target.first) m->showSubContext(1,0,0);
    else m->showSubContext(1, target.first, 16);
    m->refreshLayout();
    ContinuousControl* knob = nullptr;
    visit([&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k && k->isShowing() && k->boundId() == target.second && m->currentView()->isParentOf(k)) knob = k;
    });
    check(knob != nullptr, "representative workflow knob is available");
    if (!knob) continue;
    const auto bounds = knob->getLocalBounds().toFloat();
    check(bounds.contains(knob->knobBox()) && bounds.contains(knob->valueBox()) && bounds.contains(knob->labelBox())
            && !knob->knobBox().intersects(knob->valueBox()), "painted knob, label and value remain inside their control");
    const float before = p.parameters().base(idx(target.second));
    const auto valueCentre = knob->valueBox().getCentre();
    knob->mouseDown(mouse(*knob, valueCentre, valueCentre, false));
    check(!knob->inGesture() && p.parameters().base(idx(target.second)) == before, "value click selects without starting a drag");
    knob->mouseUp(mouse(*knob, valueCentre, valueCentre, false));
    const auto start = knob->knobBox().getCentre();
    const auto end = start.translated(0.0f, knob->shownNorm() < 0.8f ? -24.0f : 24.0f);
    knob->mouseDown(mouse(*knob, start, start, false));
    check(knob->inGesture(), "painted knob starts the host gesture");
    knob->mouseDrag(mouse(*knob, end, start, true));
    knob->mouseUp(mouse(*knob, end, start, true));
    check(!knob->inGesture() && p.parameters().base(idx(target.second)) != before, "painted knob changes its bound parameter and closes the gesture");
    if (p.parameters().base(idx(target.second)) != before) p.undo();  // n'annuler que le geste : sinon l'Undo defait une etape anterieure
    for (int tick = 0; tick < 3; ++tick) m->refreshNow();
    check(p.parameters().base(idx(target.second)) == before, "workflow knob gesture is one undoable edit");
  }
  // Same algorithms and PRE/POST arrangement as the approved PROCESS mockup.
  for (auto [id, value] : std::vector<std::pair<ParamId, float>>{
      {ParamId::FltWtType,1}, {ParamId::FltFmType,0}, {ParamId::FltGlType,3},
      {ParamId::DstWt1Type,1}, {ParamId::DstWt2Type,0}, {ParamId::DstFm1Type,2},
      {ParamId::DstFm2Type,8}, {ParamId::DstGl1Type,4}, {ParamId::DstGl2Type,0}, {ParamId::FltGlPos,1}}) {
    ParamLink parameter(p,id,nullptr); parameter.complete(value);
  }
  for (auto size : {juce::Point<int>{1536,1024}, juce::Point<int>{1440,1000}, juce::Point<int>{1440,900}}) {
    m->setSize(size.x,size.y); host.setSize(size.x,size.y);
    for(int sub=0;sub<9;++sub){
      m->showSubContext(1,3,sub);
      for (int tick=0;tick<3;++tick) m->refreshNow();
      m->refreshLayout();
      if(!sub)save(*m,juce::String(size.x)+"x"+juce::String(size.y)+"-process-reference");
      bool visible=true;
      visit([&](juce::Component& c) {
        if (c.isShowing() && dynamic_cast<BoundControl*>(&c) && !dynamic_cast<CurveHandle*>(&c)) {
          auto b=m->getLocalArea(&c,c.getLocalBounds());
          visible &= m->getLocalBounds().contains(b);
        }
      });
      check(visible,"PROCESS reference algorithms fit the editor viewport");
    }
    m->showSubContext(1,3,9);
    for(int tick=0;tick<3;++tick)m->refreshNow();
    m->refreshLayout();
    FlowPanel* flow=nullptr;
    visit([&](juce::Component& c) { if(c.isShowing()) if(auto* f=dynamic_cast<FlowPanel*>(&c)) flow=f; });
    bool hitBoxes=flow!=nullptr;
    if(flow) for(int stage=0;stage<9;++stage) {
      auto box=flow->stageBox(stage);
      hitBoxes &= !box.isEmpty() && flow->getLocalBounds().toFloat().contains(box) && flow->stageAt(box.getCentre())==stage;
    }
    check(hitBoxes,"PROCESS nine signal-flow stages retain matching click targets in PRE and POST order");

  }
  { ParamLink position(p,ParamId::FltGlPos,nullptr); position.complete(0); }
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
  m->showSubContext(1, 3, 7);
  for (int tick = 0; tick < 3; ++tick) m->refreshNow();
  m->refreshLayout();
  save(*m, "process-active");
  // Every page remains reachable with a 150% editor zoom and the Inspector open.
  m->setSize(1440, 900);
  m->setZoomPercent(150);
  m->setInspectorOpen(true);
  for (auto st : std::vector<std::pair<int, int>>{{1, 0}, {1, 1}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 0}, {2, 1}, {2, 3}, {2, 4}, {2, 6}})
  for (int sub=0; sub<(st.first==1 && st.second==0 ? 3 : 1); ++sub) {
    if (st.first==1 && st.second==0) m->showSubContext(1,0,sub);
    else m->showSubTab(st.first, st.second);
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
  for(int n=0;n<5;n++){
    m->showSubContext(1,4,n);m->refreshLayout();
    visit([&](juce::Component& c) {
      if (auto* e = dynamic_cast<TimeEnvelopeEditor*>(&c);e && e->isShowing() && e->envelope()==n) envelopes.push_back(e);
    });
  }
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
    // Domain cards are landmarks over real destination nodes, not bundled
    // routes. Exercise the actual NeuralView keyboard path at the fitted zoom.
    const auto beforeKeyboard = p.currentMod();
    matrix->hostFocusNode(20000); // WT domain
    auto& net = matrix->network();
    const auto order = sbd::r2::net::nodeLinkOrder(net.scene(), net.scene().focusNode);
    std::vector<std::uint32_t> domainIds;
    for (int link : order) domainIds.push_back(net.scene().links[size_t(link)].id);
    std::set<std::uint32_t> expectedIds;
    for (const auto& route : beforeKeyboard.routes)
      if (sbd::r2::net::MatrixLayout::domainOf(route.dest) == 0) expectedIds.insert(route.id);
    check(!domainIds.empty() && std::set<std::uint32_t>(domainIds.begin(), domainIds.end()) == expectedIds,
          "WT domain traverses every individual child route and no other domain");
    if (!domainIds.empty()) {
      net.keyPressed(juce::KeyPress(juce::KeyPress::returnKey));
      check(matrix->selectedLink() == domainIds.front(), "Enter on WT domain selects its first route");
      bool cycle = true;
      for (size_t k = 1; k <= domainIds.size(); ++k) {
        net.keyPressed(juce::KeyPress(juce::KeyPress::tabKey));
        cycle &= matrix->selectedLink() == domainIds[k % domainIds.size()];
      }
      check(cycle, "Tab cycles all domain child routes once and wraps while retaining domain focus");
      net.keyPressed(juce::KeyPress(juce::KeyPress::tabKey, juce::ModifierKeys(juce::ModifierKeys::shiftModifier), 0));
      check(matrix->selectedLink() == domainIds.back(), "Shift Tab traverses the same domain in reverse");
      check(p.currentMod() == beforeKeyboard && net.zoom() == z, "domain keyboard navigation preserves matrix state and fitted zoom");
      // Hit-test a domain in physical view coordinates after the automatic zoom.
      const auto& ns = net.scene();
      bool domainHit = false;
      if (ns.focusNode >= 0 && ns.focusNode < int(ns.nodes.size())) {
        const auto domain = ns.nodes[size_t(ns.focusNode)];
        const auto screen = net.sceneToView(domain.box.getCentre());
        const int hit = sbd::r2::net::hitNode(ns, net.viewToScene(screen));
        domainHit = hit >= 0 && ns.nodes[size_t(hit)].key == 20000;
      }
      check(domainHit, "zoomed WT domain retains its correct hit target");
      const auto removedId = matrix->selectedLink();
      net.keyPressed(juce::KeyPress(juce::KeyPress::deleteKey));
      for (int tick = 0; tick < 3; ++tick) m->refreshNow();
      bool absent = true;
      for (const auto& route : p.currentMod().routes) absent &= route.id != removedId;
      check(absent && p.currentMod().routes.size() + 1 == beforeKeyboard.routes.size(), "Delete after domain traversal removes exactly the selected route");
      p.undo();
      for (int tick = 0; tick < 3; ++tick) m->refreshNow();
      check(p.currentMod() == beforeKeyboard, "Undo restores the domain route with its identity and every setting");
    }
    matrix->selectLink(p.currentMod().routes.front().id);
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
