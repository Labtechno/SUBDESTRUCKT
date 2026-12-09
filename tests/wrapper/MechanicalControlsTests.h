#pragma once
#include "ui/MicroChoice.h"
#include "ui/FmInteractionPanel.h"
#include "ui/MechanicalComboBox.h"

// Exercise the real controls and processor. The switch is a persistent route gate,
// never a side effect of changing a depth. Selectors keep the original parameter IDs.
static int testMechanicalControls(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), helpFile(".txt"), midi(".txt"), presets(".mechanical-presets");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p(presets.getFile().getFullPathName().toStdString());
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) { TK_CHECK(false); return tk::finish("mechanical_controls"); }
  juce::Component host;
  host.setBounds(0,0,1440,900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440,900); m->setZoomPercent(100); m->setInspectorOpen(false);
  const juce::File out{juce::String(directory)}; out.createDirectory();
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
  const auto refresh = [&] { m->refreshLayout(); for (int i=0;i<3;++i) m->refreshNow(); };
  const auto walk = [&](auto&& fn) {
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) {
      fn(c); for (auto* child:c.getChildren()) visit(*child);
    };
    visit(*m);
  };
  const auto set = [&](ParamId id,float value) { ParamLink link(p,id,nullptr); link.complete(value); refresh(); };
  const auto knob = [&](ParamId id) {
    ContinuousControl* result=nullptr;
    walk([&](juce::Component& c) { if (auto* q=dynamic_cast<ContinuousControl*>(&c); q&&q->boundId()==id&&q->isShowing()) result=q; });
    return result;
  };
  const auto choice = [&](ParamId id) {
    MicroChoice* result=nullptr;
    walk([&](juce::Component& c) { if (auto* q=dynamic_cast<MicroChoice*>(&c); q&&q->boundId()==id&&q->isShowing()) result=q; });
    return result;
  };
  const auto track = [&](ParamId id) {
    SynapticTrack* result=nullptr;
    walk([&](juce::Component& c) { if (auto* q=dynamic_cast<SynapticTrack*>(&c); q&&q->boundId()==id&&q->isShowing()) result=q; });
    return result;
  };
  const auto mouse = [](juce::Component& c,juce::Point<float> pos,juce::Point<float> down,bool dragged) {
    const auto now=juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pos,
        juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&c,&c,now,down,now,1,dragged);
  };
  const auto click = [&](juce::Component& c,juce::Point<float> pos) {
    c.mouseDown(mouse(c,pos,pos,false)); c.mouseUp(mouse(c,pos,pos,false)); TK_CHECK(pump()); refresh();
  };
  const auto save = [&](juce::Component& c,const juce::String& name,float scale=1.f) {
    auto stream=out.getChildFile(name+".png").createOutputStream(); TK_CHECK(stream!=nullptr);
    if(stream) { stream->setPosition(0); stream->truncate(); TK_CHECK(juce::PNGImageFormat().writeImageToStream(c.createComponentSnapshot(c.getLocalBounds(),true,scale),*stream)); }
  };
  const auto frames = [&] {
    std::vector<std::pair<juce::String,juce::Rectangle<int>>> result;
    walk([&](juce::Component& c) { if(auto* q=dynamic_cast<Plate*>(&c); q&&q->isShowing()) result.emplace_back(q->title(),m->getLocalArea(q,q->getLocalBounds())); });
    return result;
  };
  const auto routeFor = [&](int slot) {
    Route result; const auto info=routeSlotInfo(slot);
    for (const auto& r:p.currentRoutes()) if(r.src==info.src&&r.dst==info.dst) return r;
    return result;
  };
  const auto toggle = [&](ContinuousControl& c) {
    auto* button=c.routeLeverButton(); TK_CHECK(button&&button->isShowing()&&button->isEnabled());
    if(button) { button->triggerClick(); TK_CHECK(pump()); refresh(); }
  };

  // Real editor default geometry remains the 1440 x 900 workflow.
  refresh(); TK_CHECK(m->getWidth()==1440&&m->getHeight()==900&&m->zoomPercent()==100);
  const auto initial=p.snapshotState();
  int selectors=0;
  for(int tab=0;tab<6;++tab) {
    m->showSubTab(1,tab); refresh();
    bool contained=true;
    walk([&](juce::Component& c) {
      if(!c.isShowing()||!m->currentView()->isParentOf(&c)) return;
      if(auto* q=dynamic_cast<MicroChoice*>(&c)) {
        ++selectors; TK_CHECK(q->mechanicalMode()); TK_CHECK(!paramModulatable(q->boundId()));
        TK_CHECK(q->mechanicalPositionCount()>=1&&q->mechanicalPositionCount()<=5);
        TK_CHECK(q->mechanicalGroupCount()>=0&&q->mechanicalGroupCount()<=5);
      }
      if(auto* q=dynamic_cast<SynapticTrack*>(&c)) {
        ++selectors; TK_CHECK(q->mechanicalMode()); TK_CHECK(!paramModulatable(q->boundId()));
        TK_CHECK(q->mechanicalPositionCount()>=1&&q->mechanicalPositionCount()<=5);
        TK_CHECK(q->mechanicalGroupCount()>=0&&q->mechanicalGroupCount()<=5);
      }
      if(dynamic_cast<BoundControl*>(&c)&&!dynamic_cast<CurveHandle*>(&c))
        contained&=c.getParentComponent()->getLocalBounds().contains(c.getBounds());
    });
    TK_CHECK(contained); TK_CHECK(p.snapshotState()==initial);
    save(*m,"1440x900-sound-design-"+juce::String(tab));
  }
  TK_CHECK(selectors>30);

  m->showSubTab(1,0); refresh();
  juce::ComboBox* bank=nullptr;
  walk([&](juce::Component& c) { if(c.isShowing()&&c.getTitle()=="Wavetable bank") bank=dynamic_cast<juce::ComboBox*>(&c); });
  TK_CHECK(bank&&bank->getNumItems()>=30&&dynamic_cast<MechanicalComboBox*>(bank)==nullptr);
  // A three-position selector uses the same discrete parameter and one Undo transaction.
  auto* bound=choice(ParamId::WtXBound); TK_CHECK(bound!=nullptr);
  if(bound) {
    TK_CHECK(bound->mechanicalPositionCount()==3);
    const auto before=p.snapshotState();
    const auto area=bound->mechanicalPositionBox(2); TK_CHECK(!area.isEmpty());
    click(*bound,area.getCentre()); TK_CHECK(p.parameters().values().choice(ParamId::WtXBound)==2);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState()==before);
    bound->keyPressed(juce::KeyPress(juce::KeyPress::endKey)); refresh();
    TK_CHECK(p.parameters().values().choice(ParamId::WtXBound)==2);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState()==before);
    save(*bound,"selector-three-positions",3.f);
  }
  auto* interp=choice(ParamId::WtInterp); TK_CHECK(interp!=nullptr);
  if(interp) {
    TK_CHECK(interp->mechanicalPositionCount()==2);
    const auto before=p.snapshotState(); click(*interp,interp->mechanicalPositionBox(1).getCentre());
    TK_CHECK(p.parameters().values().choice(ParamId::WtInterp)==1);
    save(*interp,"selector-two-positions",3.f);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState()==before);
  }
  // Nine transforms remain reachable via bounded mechanical groups and direct positions.
  auto* transform=choice(ParamId::WtZAType); TK_CHECK(transform!=nullptr);
  if(transform) {
    const auto before=p.snapshotState(); std::set<int> reached;
    const int groups=transform->mechanicalGroupCount(); TK_CHECK(groups>=2&&groups<=5);
    click(*transform,transform->mechanicalGroupBox(1).getCentre());
    TK_CHECK(p.snapshotState()==before);  // navigating a multi-choice family does not play its first variant
    for(int group=0;group<groups;++group) {
      click(*transform,transform->mechanicalGroupBox(group).getCentre());
      const int count=transform->mechanicalPositionCount(); TK_CHECK(count>=1&&count<=5);
      for(int pos=0;pos<count;++pos) {
        click(*transform,transform->mechanicalPositionBox(pos).getCentre());
        reached.insert(p.parameters().values().choice(ParamId::WtZAType));
      }
    }
    TK_CHECK(reached.size()==static_cast<size_t>(choiceCount(ParamId::WtZAType)));
    save(*transform,"selector-transform-families",3.f);
    TK_CHECK(p.applyState(before)); refresh();
  }
  // Test actual PROCESS type selectors, whose variants rebuild dependent controls.
  m->showSubTab(1,3); refresh();
  auto* filter=track(ParamId::FltWtType); auto* destruction=track(ParamId::DstWt1Type);
  TK_CHECK(filter&&destruction);
  if(filter&&destruction) {
    const auto before=p.snapshotState();
    click(*filter,filter->mechanicalPositionBox(4).getCentre());
    TK_CHECK(p.parameters().values().choice(ParamId::FltWtType)==4);
    std::set<int> reached;
    const int groups=destruction->mechanicalGroupCount(); TK_CHECK(groups>=2&&groups<=5);
    for(int group=0;group<groups;++group) {
      click(*destruction,destruction->mechanicalGroupBox(group).getCentre());
      const int count=destruction->mechanicalPositionCount(); TK_CHECK(count>=1&&count<=5);
      for(int pos=0;pos<count;++pos) {
        click(*destruction,destruction->mechanicalPositionBox(pos).getCentre());
        reached.insert(p.parameters().values().choice(ParamId::DstWt1Type));
      }
    }
    TK_CHECK(reached.size()==static_cast<size_t>(choiceCount(ParamId::DstWt1Type)));
    save(*m,"1440x900-process-families"); save(*destruction,"selector-destruction-families",3.f);
    TK_CHECK(p.applyState(before)); refresh();
  }

  // FM connection candidates and topology previews remain navigation until the
  // existing Connect/Apply action is explicitly used.
  m->showSubTab(1,1); refresh();
  FmInteractionPanel* fm=nullptr;
  walk([&](juce::Component& q){if(auto* n=dynamic_cast<FmInteractionPanel*>(&q);n&&n->isShowing())fm=n;});
  TK_CHECK(fm!=nullptr);
  if(fm) {
    const auto before=p.snapshotState();
    for(auto* old:{&fm->sourceSelector(),&fm->destinationSelector(),&fm->structureSelector()}) {
      auto* selector=dynamic_cast<MechanicalComboBox*>(old);TK_CHECK(selector!=nullptr);
      if(!selector)continue;
      for(int level=0;level<selector->mechanicalLevelCount();++level)
        TK_CHECK(selector->mechanicalPositionCount(level)>=1&&selector->mechanicalPositionCount(level)<=5);
      selector->keyPressed(juce::KeyPress(juce::KeyPress::homeKey));TK_CHECK(pump());refresh();
      std::set<int> reached;
      for(int i=0;i<selector->getNumItems();++i) {
        reached.insert(selector->getSelectedId());
        selector->keyPressed(juce::KeyPress(juce::KeyPress::rightKey));TK_CHECK(pump());refresh();
      }
      TK_CHECK(reached.size()==static_cast<size_t>(selector->getNumItems()));
    }
    TK_CHECK(p.snapshotState()==before);
    save(*m,"1440x900-fm-mechanical-selectors");
  }
  m->showSubTab(1,5); refresh();
  juce::Button* addForm=nullptr;
  walk([&](juce::Component& q){if(auto* b=dynamic_cast<juce::Button*>(&q);b&&b->isShowing()&&b->getButtonText()=="+ Add link")addForm=b;});
  TK_CHECK(addForm!=nullptr);
  if(addForm){addForm->triggerClick();TK_CHECK(pump());refresh();}
  MechanicalComboBox* destination=nullptr;
  walk([&](juce::Component& q){if(q.getTitle()=="New link destination")destination=dynamic_cast<MechanicalComboBox*>(&q);});
  TK_CHECK(destination&&destination->isShowing()&&destination->getNumItems()>100);
  if(destination) {
    const auto before=p.snapshotState();
    destination->keyPressed(juce::KeyPress(juce::KeyPress::endKey));TK_CHECK(pump());refresh();
    TK_CHECK(destination->getSelectedId()==destination->getItemId(destination->getNumItems()-1));
    for(int level=0;level<destination->mechanicalLevelCount();++level)
      TK_CHECK(destination->mechanicalPositionCount(level)>=1&&destination->mechanicalPositionCount(level)<=5);
    TK_CHECK(p.snapshotState()==before);
    save(*m,"1440x900-matrix-new-link-selectors");
  }
  if(addForm){addForm->triggerClick();TK_CHECK(pump());refresh();}

  // Inline MATRIX choices use the same route transaction: browse/cancel is
  // neutral; one committed choice is exactly one Undo, with stable route ID.
  MatrixPage* matrix=nullptr;
  walk([&](juce::Component& q){if(auto* page=dynamic_cast<MatrixPage*>(&q);page&&page->isShowing())matrix=page;});
  TK_CHECK(matrix!=nullptr);
  if(matrix) {
    const auto beforeMatrix=p.snapshotState();
    ModRoute sample;sample.source=ModSource::Lfo1;sample.dest=ParamId::WtX;sample.depth=.25f;
    const auto added=p.modAdd(sample);TK_CHECK(added.ok);refresh();
    int row=-1;for(int n=0;n<matrix->rowCount();++n)if(matrix->rowId(n)==added.id)row=n;
    TK_CHECK(row>=0);
    if(row>=0) {
      matrix->selectLink(added.id);
      const auto before=p.snapshotState();const auto undoBefore=p.undoLabel();
      auto openInline=[&](int column) {
        auto& table=matrix->tableComponent();const auto bounds=matrix->cellBounds(row,column);
        auto point=bounds.getCentre().toFloat();
        if(column==3)point.x=float(bounds.getRight()-8);
        if(column==5)point.x=float(bounds.getX()+12);
        table.mouseDown(mouse(table,point,point,false));table.mouseUp(mouse(table,point,point,false));
        TK_CHECK(pump());auto* selector=matrix->inlineSelector();TK_CHECK(selector&&selector->isShowing());
        if(selector)for(int level=0;level<selector->mechanicalLevelCount();++level)
          TK_CHECK(selector->mechanicalPositionCount(level)>=1&&selector->mechanicalPositionCount(level)<=5);
        return selector;
      };
      if(auto* selector=openInline(1)) {
        selector->keyPressed(juce::KeyPress(juce::KeyPress::homeKey));TK_CHECK(pump());
        TK_CHECK(p.snapshotState()==before&&p.undoLabel()==undoBefore);
        selector->keyPressed(juce::KeyPress(juce::KeyPress::escapeKey));TK_CHECK(pump());
        TK_CHECK(!matrix->inlineSelector()&&p.snapshotState()==before&&p.undoLabel()==undoBefore);
      }
      if(auto* selector=openInline(1)) {
        selector->keyPressed(juce::KeyPress(juce::KeyPress::homeKey));TK_CHECK(pump());
        TK_CHECK(p.snapshotState()==before);
        selector->keyPressed(juce::KeyPress(juce::KeyPress::returnKey));TK_CHECK(pump());refresh();
        TK_CHECK(!matrix->inlineSelector());
        bool modified=false;for(const auto& route:p.currentMod().routes)if(route.id==added.id)
          modified=route.source==ModSource::Velocity&&route.dest==sample.dest&&route.depth==sample.depth;
        TK_CHECK(modified&&!(p.snapshotState()==before));
        TK_CHECK(p.undo());refresh();TK_CHECK(p.snapshotState()==before);
      }
      for(int column:{3,5,6})if(auto* selector=openInline(column)) {
        selector->keyPressed(juce::KeyPress(juce::KeyPress::endKey));TK_CHECK(pump());
        TK_CHECK(p.snapshotState()==before);
        if(column==3)save(*m,"1440x900-matrix-inline-destination");
        selector->keyPressed(juce::KeyPress(juce::KeyPress::escapeKey));TK_CHECK(pump());
        TK_CHECK(!matrix->inlineSelector()&&p.snapshotState()==before);
      }
    }
    TK_CHECK(p.applyState(beforeMatrix));refresh();
  }

  // All 39 CROSS route depths receive a separate lever; branch factors do not.
  m->showSubTab(1,2); refresh();
  set(ParamId::CrossDir,0); set(ParamId::CrossMaster,1); set(ParamId::CrossFwd,1); set(ParamId::CrossRev,1);
  TK_CHECK(p.setBank("factory:metal")); refresh();
  int levers=0;
  for(int slot=0;slot<kMaxRoutes;++slot) {
    const auto& info=routeSlotInfo(slot); if(info.kind==RouteKind::Internal) continue;
    auto* c=knob(info.depthParam); TK_CHECK(c&&c->hasRouteLever());
    if(c&&c->hasRouteLever()) {
      ++levers; TK_CHECK(c->getLocalBounds().contains(c->routeLeverBox()));
      TK_CHECK(!c->routeLeverBox().toFloat().intersects(c->knobBox()));
      TK_CHECK(!c->routeLeverBox().toFloat().intersects(c->valueBox()));
    }
  }
  TK_CHECK(levers==39);
  for(auto id:{ParamId::CrossMaster,ParamId::CrossFwd,ParamId::CrossRev,ParamId::CrossBusW1,ParamId::CrossAudioAmount}) {
    auto* c=knob(id); TK_CHECK(c&&!c->hasRouteLever());
  }
  const int slot=routeSlot(kNodeOP2,kPortWtX); const auto depth=routeSlotInfo(slot).depthParam;
  if(auto existing=routeFor(slot);existing.id) TK_CHECK(p.applyTopology({RouteTable::Op::remove(existing.id)}).ok);
  set(depth,.35f);
  ModRoute mod; mod.source=ModSource::Lfo1; mod.dest=depth; mod.depth=.3f; TK_CHECK(p.modAdd(mod).ok); refresh();
  auto* c=knob(depth); TK_CHECK(c&&c->hasRouteLever()&&c->routeLeverAvailable()&&!c->routeLeverOn());
  if(c) {
    const auto before=p.snapshotState(); const auto beforeFrames=frames();
    toggle(*c); const auto created=p.snapshotState(); const auto createdRoute=routeFor(slot);
    TK_CHECK(createdRoute.id!=0&&createdRoute.enabled&&c->routeLeverOn()&&!c->inactive());
    TK_CHECK(created.params==before.params&&created.mod==before.mod&&frames()==beforeFrames);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState()==before&&routeFor(slot).id==0);
    TK_CHECK(p.redo()); refresh(); TK_CHECK(p.snapshotState()==created);
    toggle(*c); const auto off=p.snapshotState(); const auto offRoute=routeFor(slot);
    TK_CHECK(offRoute.id==createdRoute.id&&offRoute.cls==createdRoute.cls&&!offRoute.enabled);
    TK_CHECK(off.params==created.params&&off.mod==created.mod&&frames()==beforeFrames);
    TK_CHECK(!c->routeLeverOn()&&c->inactive()&&!c->isValueEditable()&&c->valueText()=="OFF");
    // Both network consumers distinguish a muted, stored route from an empty slot.
    sbd::r2::net::RouteData data; data.routes=p.currentRoutes(); data.base[static_cast<size_t>(slot)]=.35f;
    sbd::r2::net::ViewState view; view.focusSlot=slot; view.bundleAbove=100;
    const auto sceneFor=[&](int stateFilter) {view.stateFilter=stateFilter;return sbd::r2::net::crossScene({0,0,1100,600},data,view);};
    const auto containsStored=[&](const sbd::r2::net::Scene& scene) {
      for(const auto& link:scene.links) if(link.slot==slot)
        return link.id==createdRoute.id&&!link.ghost&&link.inactive&&link.text.contains("OFF");
      return false;
    };
    TK_CHECK(containsStored(sceneFor(0))&&containsStored(sceneFor(2)));
    bool excluded=true; for(const auto& link:sceneFor(1).links) if(link.slot==slot) excluded=false;
    TK_CHECK(excluded);
    NetworkTool* network=nullptr;
    walk([&](juce::Component& q){if(auto* n=dynamic_cast<NetworkTool*>(&q);n&&n->toolIndex()==1)network=n;});
    TK_CHECK(network!=nullptr);
    if(network){network->tick();TK_CHECK(network->present(slot)&&network->statusToken(slot)=="OFF");}
    save(*c,"cross-lever-off",3.f);
    const auto start=c->knobBox().getCentre(),end=start.translated(0,-35);
    c->mouseDown(mouse(*c,start,start,false)); c->mouseDrag(mouse(*c,end,start,true)); c->mouseUp(mouse(*c,end,start,true));
    c->userSet(.8f); refresh(); TK_CHECK(p.snapshotState()==off);
    TK_CHECK(p.undo()); refresh(); TK_CHECK(p.snapshotState()==created&&c->routeLeverOn());
    TK_CHECK(p.redo()); refresh(); TK_CHECK(p.snapshotState()==off&&!c->routeLeverOn());
    toggle(*c); TK_CHECK(p.snapshotState()==created&&routeFor(slot).id==createdRoute.id);
    if(network){network->tick();TK_CHECK(network->present(slot)&&network->routeEnabled(slot)&&network->statusToken(slot).startsWithIgnoreCase("ON"));}
    save(*c,"cross-lever-on",3.f);
    // Base and effective zero are dosage states, not connectivity changes.
    set(depth,0); const auto atZero=p.snapshotState();
    for(int n=0;n<12;++n) m->refreshNow();
    TK_CHECK(c->routeLeverOn()&&!c->inactive()&&c->isValueEditable());
    TK_CHECK(p.snapshotState()==atZero&&routeFor(slot).id==createdRoute.id);
    set(ParamId::CrossMaster,0); TK_CHECK(c->routeLeverAvailable()); toggle(*c); TK_CHECK(!c->routeLeverOn());
    toggle(*c); TK_CHECK(c->routeLeverOn()&&routeFor(slot).id==createdRoute.id);
    set(ParamId::CrossMaster,1);
    TK_CHECK(p.setBank("factory:saw")); refresh();
    TK_CHECK(!c->routeLeverAvailable()&&c->inactive());
    const auto unavailable=p.snapshotState(); TK_CHECK(!c->userSetRouteEnabled(false)); TK_CHECK(p.snapshotState()==unavailable);
    TK_CHECK(p.setBank("factory:metal")); refresh(); TK_CHECK(c->routeLeverAvailable()&&c->routeLeverOn());
  }
  save(*m,"1440x900-cross-levers");

  // The new presentation stays scoped to SOUND DESIGN.
  for(int space:{0,2}) {
    m->showSpace(space); refresh(); int ordinary=0;
    walk([&](juce::Component& c) {
      if(!c.isShowing()) return;
      if(auto* q=dynamic_cast<MicroChoice*>(&c)) {++ordinary;TK_CHECK(!q->mechanicalMode());}
      if(auto* q=dynamic_cast<SynapticTrack*>(&c)) {++ordinary;TK_CHECK(!q->mechanicalMode());}
    });
    if(space==0)TK_CHECK(ordinary>0);
  }
  m->setSize(960,760); host.setSize(960,760); m->showSubTab(1,2); refresh();
  save(*m,"960x760-cross-levers");
  const auto small=p.snapshotState();
  for(int tab=0;tab<6;++tab) {m->showSubTab(1,tab);refresh();}
  TK_CHECK(p.snapshotState()==small);
  m->setSize(1440,900); host.setSize(1440,900); m->showSubTab(1,0); refresh();
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("mechanical_controls");
}
