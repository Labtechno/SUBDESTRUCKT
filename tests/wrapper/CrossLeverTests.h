#pragma once
#include "ui/MicroChoice.h"
#include "ui/FmInteractionPanel.h"

// Exercise the real controls and processor. The switch is a persistent route gate,
// never a side effect of changing a depth. Dropdown choices keep the original parameter IDs.
static int testCrossLevers(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), helpFile(".txt"), midi(".txt"), presets(".cross-lever-presets");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p(presets.getFile().getFullPathName().toStdString());
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) { TK_CHECK(false); return tk::finish("cross_levers"); }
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
  const auto knob = [&](ParamId id) {
    visitCross(id);
    ContinuousControl* result=nullptr;
    walk([&](juce::Component& c) { if (auto* q=dynamic_cast<ContinuousControl*>(&c); q&&q->boundId()==id&&q->isShowing()&&!q->selectCrossSlot) result=q; });
    return result;
  };
  const auto choice = [&](ParamId id) {
    SynapticTrack* result=nullptr;
    walk([&](juce::Component& c) { if (auto* q=dynamic_cast<SynapticTrack*>(&c); q&&q->boundId()==id&&q->isShowing()) result=q; });
    return result;
  };
  const auto mouse = [](juce::Component& c,juce::Point<float> pos,juce::Point<float> down,bool dragged,bool right=false) {
    const auto now=juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(),pos,
        juce::ModifierKeys(right?juce::ModifierKeys::rightButtonModifier:juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&c,&c,now,down,now,1,dragged);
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
  int choices=0;
  std::set<int> modSwitches;
  for(int tab=0;tab<6;++tab) for(int sub=0;sub<(tab<=2?3:tab==4?15:1);++sub) {
    m->showSubContext(1,tab,tab==1 && sub?15+sub:tab==2 && sub==2?36:sub); refresh();
    bool contained=true;
    walk([&](juce::Component& c) {
      if(!c.isShowing()||!m->currentView()->isParentOf(&c)) return;
      if(auto* q=dynamic_cast<MicroChoice*>(&c)) {
        ++choices; TK_CHECK(!paramModulatable(q->boundId()));
        if(paramSpec(q->boundId()).type!=ParamType::Bool)
          TK_CHECK(q->optionsShown().size()==choiceCount(q->boundId()));
      }
      if(auto* q=dynamic_cast<SynapticTrack*>(&c)) {
        ++choices; TK_CHECK(!paramModulatable(q->boundId()));
        const bool fmSwitch = tab==1 && sub==2 && paramSpec(q->boundId()).type==ParamType::Bool;
        const bool modSwitch=tab==4 && paramSpec(q->boundId()).type==ParamType::Bool;
        if(modSwitch)modSwitches.insert(idx(q->boundId()));
        if (fmSwitch || modSwitch) TK_CHECK(q->isDetent() && choiceCount(q->boundId())==0);
        if (fmSwitch || modSwitch || q->boundId()==ParamId::WtZFund || q->boundId()==ParamId::WtZGain) {
          const juce::StringArray expected{"OFF","ON"};
          TK_CHECK(q->optionsShown()==expected);
        } else TK_CHECK(q->optionsShown().size()==choiceCount(q->boundId()));
      }
      if(dynamic_cast<BoundControl*>(&c)&&!dynamic_cast<CurveHandle*>(&c))
        contained&=c.getParentComponent()->getLocalBounds().contains(c.getBounds());
    });
    TK_CHECK(contained); TK_CHECK(p.snapshotState()==initial);
    save(*m,"1440x900-sound-design-"+juce::String(tab)+(sub?"-"+juce::String(sub):juce::String()));
  }
  TK_CHECK(choices>30);
  TK_CHECK(modSwitches.size()==13);

  // The original dropdown opens without writing a parameter. Keyboard selection
  // remains an ordinary discrete edit with one Undo, including lists >7 choices.
  m->showSubContext(1,0,0); refresh();
  juce::ComboBox* bank=nullptr;
  walk([&](juce::Component& c) { if(c.isShowing()&&c.getTitle()=="Wavetable bank") bank=dynamic_cast<juce::ComboBox*>(&c); });
  TK_CHECK(bank&&bank->getNumItems()>=30);
  for(auto id:{ParamId::WtXBound,ParamId::WtZAType}) {
    m->showSubContext(1,0,id==ParamId::WtXBound?0:1); refresh();
    auto* dropdown=choice(id); TK_CHECK(dropdown!=nullptr);
    if(!dropdown)continue;
    const auto before=p.snapshotState();
    const auto middle=dropdown->getLocalBounds().toFloat().getCentre();
    if(id==ParamId::WtXBound) {
      auto event=mouse(*dropdown,middle,middle,false,true);
      dropdown->mouseDown(event);dropdown->mouseUp(event);TK_CHECK(pump());refresh();
    } else click(*dropdown,middle);
    TK_CHECK(juce::PopupMenu::dismissAllActiveMenus());TK_CHECK(pump());
    TK_CHECK(p.snapshotState()==before);
    dropdown->keyPressed(juce::KeyPress(juce::KeyPress::endKey)); refresh();
    TK_CHECK(p.parameters().values().choice(id)==choiceCount(id)-1);
    TK_CHECK(p.undo());refresh();TK_CHECK(p.snapshotState()==before);
  }

  // The FM menus choose connection candidates / a structure preview. They do
  // not change the sound until the existing Connect/Apply action is used.
  m->showSubContext(1,1,0);refresh();
  FmInteractionPanel* fm=nullptr;
  walk([&](juce::Component& q){if(auto* n=dynamic_cast<FmInteractionPanel*>(&q);n&&n->isShowing())fm=n;});
  TK_CHECK(fm!=nullptr);
  if(fm) {
    const auto before=p.snapshotState();
    for(auto* dropdown:{&fm->sourceSelector(),&fm->destinationSelector(),&fm->structureSelector()}) {
      TK_CHECK(dropdown->getNumItems()>1);
      dropdown->setSelectedItemIndex(dropdown->getNumItems()-1,juce::sendNotificationSync);
      TK_CHECK(pump());refresh();
    }
    TK_CHECK(p.snapshotState()==before);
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

  m->setSize(1920,1200); host.setSize(1920,1200); m->showSubTab(1,2); refresh();
  save(*m,"1920x1200-cross-levers");
  const auto small=p.snapshotState();
  for(int tab=0;tab<6;++tab) for(int sub=0;sub<(tab<=2?3:1);++sub) {m->showSubContext(1,tab,tab==1 && sub?15+sub:tab==2 && sub==2?36:sub);refresh();}
  TK_CHECK(p.snapshotState()==small);
  m->setSize(1440,900); host.setSize(1440,900); m->showSubTab(1,0); refresh();
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("cross_levers");
}
