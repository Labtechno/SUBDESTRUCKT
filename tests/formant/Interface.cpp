// FO-UI. Real editor, isolated preferences and a private JUCE peer.
#include "ui/MainEditor.h"
#include "ui/HelpBubbles.h"
#include "ui/Components.h"
#include "ui/DisplayPrefs.h"
#include "ui/Views.h"
#include "ui/day/DayStyle.h"
#include "ui/r2/R2Painters.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "dsp/Filters.h"
#include "TestKit.h"
#include <iostream>
void testUi04Coverage(const std::string&);
void testB205Accessibility();
#include <stdexcept>
namespace {
using namespace sbd;
using namespace sbd::ui;
using P = ParamId;
using F = FltOff;
#define VERIFY(x) do { if (!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

struct Listener final : juce::AudioProcessorParameter::Listener {
  int changes = 0, gestures = 0;
  float expected{};
  bool mismatch=false;
  void parameterValueChanged(int,float value) override { ++changes; mismatch |= value!=expected; }
  void parameterGestureChanged(int,bool) override { ++gestures; }
};

struct Rig {
  testsupport::TestHost host;
  std::unique_ptr<SubdestrucktProcessor> p;
  std::unique_ptr<juce::AudioProcessorEditor> root;
  MainEditor* m{};
  juce::AudioBuffer<float> audio{2,64};
  explicit Rig(const std::string& dir) {
    host.setBounds(-4000,-4000,1440,900);
    host.addToDesktop(0);
    host.setVisible(true);
    p = std::make_unique<SubdestrucktProcessor>(dir);
    p->prepareToPlay(48000,64);
    root.reset(p->createEditor());
    m = dynamic_cast<MainEditor*>(root.get());
    VERIFY(m);
    host.addAndMakeVisible(*m);
    m->setBounds(0,0,1440,900);
    m->setZoomPercent(100);
    m->setInspectorOpen(false);
    m->showSpace(0);
    m->refreshLayout();
    refresh();
  }
  void refresh() {
    for(int i=0;i<3;++i) {
      juce::MidiBuffer midi;
      audio.clear();
      p->processBlock(audio,midi);
      m->refreshNow();
    }
  }
  float base(P id) { return p->parameters().base(idx(id)); }
  juce::RangedAudioParameter& param(P id) {
    return dynamic_cast<juce::RangedAudioParameter&>(*p->getParameters()[idx(id)]);
  }
  void set(P id,float value) {
    auto& h = param(id);
    h.setValueNotifyingHost(h.convertTo0to1(value));
    refresh();
    VERIFY(base(id)==value);
  }
  BoundControl* find(P id) {
    BoundControl* result=nullptr;
    auto visit=[&](auto& self,juce::Component& c)->void {
      if(!c.isShowing()) return;
      if(auto* b=dynamic_cast<BoundControl*>(&c); b && b->boundId()==id) {
        VERIFY(!result);
        result=b;
      }
      for(auto* child:c.getChildren()) self(self,*child);
    };
    visit(visit,*m->currentView());
    return result;
  }
  BoundControl& control(P id) {
    auto* b=find(id);
    VERIFY(b);
    return *b;
  }
  ContinuousControl& knob(P id) { return dynamic_cast<ContinuousControl&>(control(id)); }
};

juce::MouseEvent eventAt(juce::Component& c,juce::Point<float> pt,juce::Point<float> start,bool dragged) {
  auto now=juce::Time::getCurrentTime();
  return {juce::Desktop::getInstance().getMainMouseSource(),pt,
          juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier),0,0,0,0,0,&c,&c,now,start,now,1,dragged};
}

// 4dfe1b00: retain the 8 centres and 7 midpoints. Probe each side of all
// 14 internal boundaries with adjacent floats, both at rest and over MATRIX.
void caption(Rig& r,P type,juce::Component& area) {
  const char* names[]={"A","È","É","I","U","EU","O","OU"};
  const auto id=vowelFor(type);
  const auto saved=r.base(id), macro=r.base(P::Macro1);
  auto box=r.control(type).asComponent().getBounds().translated(228,0).withWidth(152);
  int count=0;
  auto check=[&](float position,int n,bool effective) {
    if(effective) {
      r.set(P::Macro1,position);
      // Let the 20 ms parameter ramp finish, then read the actual published value.
      for(int i=0;i<6;++i) r.refresh();
      VERIFY(r.base(id)==0.f && r.knob(id).shownEffective()==position);
    } else {
      r.set(id,position);
      VERIFY(r.knob(id).shownEffective()<0);
    }
    auto want=juce::String::fromUTF8(names[n/2]);
    if(n%2) want+=juce::String::fromUTF8(" → ")+juce::String::fromUTF8(names[n/2+1]);
    if(effective) want="EFF  "+want;
    juce::Image actual(juce::Image::ARGB,152,42,true),expected(actual.createCopy());
    {
      juce::Graphics g(actual);
      g.setOrigin(-box.getX(),-box.getY());
      area.paint(g);
    }
    {
      juce::Graphics g(expected);
      g.fillAll(juce::Colour(0xffe6eaec));
      g.setColour(juce::Colour(effective?0xff5aa9ff:0xffb6c1ca));
      g.setFont(day::painter().font(14,day::Face::bold,0.f));
      g.drawText(want,expected.getBounds(),juce::Justification::centred,false);
    }
    for(int y=0;y<42;y++) for(int x=0;x<152;x++) {
      if(actual.getPixelAt(x,y)!=expected.getPixelAt(x,y))
        std::cerr<<"caption "<<want<<" "<<box.toString()<<" at "<<x<<","<<y<<" "
                 <<actual.getPixelAt(x,y).toString()<<" expected "<<expected.getPixelAt(x,y).toString()<<std::endl;
      VERIFY(actual.getPixelAt(x,y)==expected.getPixelAt(x,y));
    }
    ++count;
  };
  auto sweep=[&](bool effective) {
    for(int n=0;n<15;++n) check(n/14.f,n,effective);
    for(int i=0;i<7;++i) {
      // The exact cutoffs (20*i+1)/140 and (20*i+19)/140 are not binary floats.
      for(int edge:{1,19}) {
        const double cut=(20*i+edge)/140.;
        const float rounded=float(cut);
        const float left=rounded<cut?rounded:std::nextafter(rounded,0.f);
        const float right=std::nextafter(left,1.f);
        VERIFY(left<cut && cut<right);
        const int before=2*i+(edge==19?1:0);
        check(left,before,effective);
        check(right,before+1,effective);
      }
    }
    check(.00714f,0,effective);
    check(.99286f,14,effective);
    check(float(14.2857/100.),2,effective);
    check(float(14.28571429/100.),2,effective);
  };
  sweep(false);
  r.set(id,0);
  ModRoute route;
  route.dest=id;
  route.source=ModSource::Macro1;
  route.rate=ModRate::Audio;
  route.depth=1.f;
  VERIFY(r.p->currentMod().routes.empty() && r.p->modAdd(route).ok);
  const auto routes=r.p->currentMod().routes;
  VERIFY(routes.size()==1);
  sweep(true);
  VERIFY(r.p->modRemove(routes.front().id).ok);
  r.set(P::Macro1,macro);
  r.set(id,saved);
  VERIFY(count==94 && r.knob(id).shownEffective()<0);
}

void controls(Rig& r,P id) {
  auto& k=r.knob(id);
  const auto base=isVowel(id)?.25f:-6.f;
  r.set(id,base);
  VERIFY(k.isValueEditable() && k.textFits());
  k.grabKeyboardFocus();
  VERIFY(k.hasKeyboardFocus(false));
  VERIFY(k.keyPressed(juce::KeyPress(juce::KeyPress::rightKey)));
  VERIFY(r.base(id)>base && r.p->undo());
  r.refresh();
  VERIFY(r.base(id)==base);
  auto centre=k.knobBox().getCentre();
  auto end=centre.translated(0,-220);
  k.mouseDown(eventAt(k,centre,centre,false));
  k.mouseDrag(eventAt(k,end,centre,true));
  k.mouseUp(eventAt(k,end,centre,true));
  VERIFY(r.base(id)==paramSpec(id).maxValue && r.p->undo());
  r.refresh();
  VERIFY(r.base(id)==base && k.keyPressed(juce::KeyPress(juce::KeyPress::returnKey)));
  auto* entry=dynamic_cast<juce::TextEditor*>(k.getChildComponent(0));
  VERIFY(entry && entry->onReturnKey);
  entry->setText(isVowel(id)?"75%":"6");
  entry->onReturnKey();
  VERIFY(r.base(id)==(isVowel(id)?.75f:6.f) && r.p->undo());
  r.refresh();
  VERIFY(r.base(id)==base);
  const auto knob=k.knobBox();
  for(int j=0;j<3;j++) {
    ModRoute route;
    route.dest=id;route.source=ModSource(int(ModSource::Lfo1)+j);route.depth=.25f;
    VERIFY(r.p->modAdd(route).ok);
    r.refresh(); k.tick();
    VERIFY(k.knobBox()==knob && k.textFits());
    auto ring=sbd::r2::nexusRingGeo(knob,sbd::r2::NexusSize::Micro,j);
    auto noon=ring.centre.translated(0,-ring.radius);
    VERIFY(k.labelBox().getBottom()<=noon.y-std::max(ring.dot,(ring.thickness+1.f)*.5f));
    auto img=k.createComponentSnapshot(k.getLocalBounds(),true,4.f);
    auto col=img.getPixelAt(int(noon.x*4),int(noon.y*4));
    VERIFY(col.getRed()>=236 && col.getGreen()<=19 && std::abs(int(col.getBlue())-212)<=19);
    const auto prior=r.p->currentMod();
    auto to=noon.translated(0,-8);
    k.mouseDown(eventAt(k,noon,noon,false));
    VERIFY(k.heldRing()==j);
    k.mouseDrag(eventAt(k,to,noon,true));
    k.mouseUp(eventAt(k,to,noon,true));
    VERIFY(k.heldRing()==-1 && !(r.p->currentMod()==prior) && r.base(id)==base);
    VERIFY(r.p->undo() && r.p->currentMod()==prior && r.base(id)==base);
  }
  auto routes=r.p->currentMod().routes;
  VERIFY(routes.size()==3);
  for(auto& route:routes) VERIFY(r.p->modRemove(route.id).ok);
  r.refresh();
}

void processPage(Rig& r) {
  auto& m=*r.m;
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  for(auto t:types) r.set(t,5);
  auto& peer=dynamic_cast<testsupport::TestPeer&>(*m.getPeer());
  auto panics=r.p->telemetry().panics.load();
  const bool auth=r.p->autonomyAuthorized();
  int layouts=0;
  for(auto wh:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
  for(int zoom:{100,75,125,150}) for(bool inspector:{false,true}) {
    r.host.setSize(wh.first,wh.second);
    m.setSize(wh.first,wh.second);
    m.setZoomPercent(zoom); m.setInspectorOpen(inspector);
    for(int chain=0;chain<3;chain++) {
      auto t=types[chain];
      m.showSubContext(1,3,chain*3);m.refreshLayout();r.refresh();
      auto& type=r.control(t);
      auto& area=*type.asComponent().getParentComponent();
      auto* tabs=dynamic_cast<TabStrip*>(area.findChildWithID("u1.process.tabs"));
      VERIFY(tabs && tabs->current()==chain);
      auto choices=type.optionsShown();
      VERIFY(choices.size()==6 && choices[0]=="OFF");
      for(int i=1;i<6;i++) VERIFY(choices[i]==juce::String(choiceLabel(t,i)).fromFirstOccurrenceOf(" ",false,false));
      std::vector<P> ids{t,vowelFor(t),shiftFor(t)};
      for(auto off:{F::Key,F::Res,F::Mix,F::Out,F::Pos,F::Stereo,F::Spread,F::Exc,F::ExcLevel,F::Arm})
        ids.push_back(P(idx(t)+int(off)));
      std::vector<juce::Rectangle<int>> boxes;
      for(auto id:ids) {
        auto& control=r.control(id);
        auto& c=control.asComponent();
        auto box=c.getBounds();
        VERIFY(c.isShowing() && !box.isEmpty() && area.getLocalBounds().contains(box));
        VERIFY(c.getExplicitFocusOrder()>0 && area.getComponentAt(box.getCentre())==&c);
        VERIFY(control.textFits() && control.labelShown().isNotEmpty() && control.labelShown()!="FB MODE");
        for(auto prev:boxes) VERIFY(!box.intersects(prev));
        boxes.push_back(box);
        for(auto lang:{help::Lang::En,help::Lang::Fr}) {
          help::Spot s;
          VERIFY(help::spotFor(m.context(),c,c.getLocalBounds().getCentre(),lang,s));
          VERIFY(s.ref==paramSpec(id).stableId && help::compose(s,lang).isNotEmpty());
        }
      }
      VERIFY(!r.find(P(idx(t)+int(F::Cutoff))) && r.knob(vowelFor(t)).labelShown()=="VOWEL"
          && r.knob(shiftFor(t)).labelShown()=="SHIFT");
      if(wh.first==1440 && zoom==100 && !inspector) {
        caption(r,t,area);
        for(auto id:{vowelFor(t),shiftFor(t)}) controls(r,id);
        r.set(t,0);
        VERIFY(!r.find(vowelFor(t)) && !r.find(shiftFor(t)));
        r.set(t,5);
      }
      for(int i=0;i<8;i++)m.refreshNow();
      auto local=r.host.getLocalArea(&area,type.asComponent().getBounds().translated(228,0).withWidth(152));
      for(int i=0;i<60;i++){
        peer.dirty.clear();
        m.refreshNow();
        VERIFY(!peer.dirty.intersects(local));
      }
      auto point=tabs->tabBox(3).getCentre();
      tabs->mouseDown(eventAt(*tabs,point,point,false));tabs->mouseUp(eventAt(*tabs,point,point,false));
      m.refreshNow();
      VERIFY(tabs->current()==3);
      juce::Button* open=nullptr;
      for(auto* child:area.getChildren()) if(child->isShowing())
        if(auto* b=dynamic_cast<juce::Button*>(child->findChildWithID("u1.process.open."+juce::String(chain)))) open=b;
      VERIFY(open && open->isShowing() && open->onClick);
      open->onClick();m.refreshNow();
      VERIFY(tabs->current()==chain && r.base(t)==5);
      VERIFY(!r.base(P(idx(t)+int(F::Arm))) && r.p->telemetry().panics.load()==panics && r.p->autonomyAuthorized()==auth);
      ++layouts;
    }
  }
  VERIFY(layouts==72);
  std::cout<<"FO-UI 72 layouts and FULL returns, 282 captions (141 base, 141 EFF), 18 grips, 4320 idle ticks"<<std::endl;
}
void performance(Rig& r) {
  const P types[]{P::FltWtType,P::FltFmType,P::FltGlType};
  const F old[5][2]{{F::F1Mode,F::Mix},{F::F1Mode,F::Mix},{F::CombFb,F::CombDamp},
                     {F::F3Mode,F::Drive},{F::Decay,F::Bright}};
  const P modes[]{P::FltWtF1Mode,P::FltFmF1Mode,P::FltGlF1Mode};
  Listener listeners[3];
  int undos=0, notifications[3]{};
  for(int j=0;j<3;++j) {
    r.set(modes[j],float(j+3));
    listeners[j].expected=r.param(modes[j]).getValue();
    r.param(modes[j]).addListener(&listeners[j]);
  }
  auto fixed=[&](bool restore=false){
    for(int j=0;j<3;++j) {
      auto& l=listeners[j];
      VERIFY(r.base(modes[j])==float(j+3) && r.param(modes[j]).getValue()==l.expected);
      VERIFY(!l.mismatch && !l.gestures && l.changes<=(restore?1:0));
      notifications[j]+=l.changes;
      l.changes=0;
    }
  };
  for(int chain=0;chain<3;++chain) {
    const P type=types[chain];
    auto at=[&](F f){return static_cast<P>(idx(type)+int(f));};
    const P mode=at(F::F1Mode);
    for(int t=0;t<5;++t) {
      r.set(type,float(t));
      const auto before=r.p->snapshotState();
      juce::Rectangle<int> home[2];
      juce::String names[2];
      for(int k=0;k<2;++k) {
        auto& b=r.control(at(old[t][k]));
        home[k]=b.asComponent().getScreenBounds();
        names[k]=b.labelShown();
        VERIFY(!home[k].isEmpty());
      }
      VERIFY(home[0].getRight()<=home[1].getX());
      r.set(type,5);
      fixed();
      VERIFY(!r.find(mode) && !r.find(at(F::Mix)));
      VERIFY(r.knob(at(F::Cutoff)).inactive() && !r.knob(at(F::Res)).inactive());
      for(int k=0;k<2;++k) {
        const auto id=static_cast<P>(782+chain*2+k);
        auto& b=r.knob(id);
        VERIFY(b.labelShown()==(k==0?"VOWEL":"SHIFT"));
        VERIFY(b.asComponent().getScreenBounds()==home[k]);
        VERIFY(!b.inactive() && b.isValueEditable());
        const auto start=r.p->snapshotState();
        const float target=k?6.f:.75f;
        VERIFY(r.base(id)!=target);
        b.userSet(target);
        r.refresh();
        fixed();
        VERIFY(r.base(id)==target);
        VERIFY(r.p->undo());
        r.refresh();
        fixed(true);
        ++undos;
        VERIFY(r.p->snapshotState()==start);
      }
      r.set(type,float(t));
      fixed();
      VERIFY(r.p->snapshotState()==before);
      for(int k=0;k<2;++k) {
        VERIFY(!r.find(static_cast<P>(782+chain*2+k)));
        auto& b=r.control(at(old[t][k]));
        VERIFY(b.labelShown()==names[k] && b.asComponent().getScreenBounds()==home[k]);
      }
    }

    std::cout<<paramSpec(type).stableId<<" 5 returns, 10 edits and undos, no MODE changes PASS\n";
  }
  VERIFY(undos==30);
  for(int j=0;j<3;++j) {
    r.param(modes[j]).removeListener(&listeners[j]);
    std::cout<<paramSpec(modes[j]).stableId<<" identical undo notifications "<<notifications[j]<<"/30\n";
  }
}
}
int main(int argc,char** argv) try {
  VERIFY(argc==2);
  juce::ScopedJuceInitialiser_GUI gui;
  const std::string dir=argv[1];
  sbd::MidiLearnMap::setPathOverride(dir+"/midi");
  sbd::ui::DisplayPrefs::setPathOverride(dir+"/display");
  sbd::ui::help::Prefs::setPathOverride(dir+"/help");
  {
    Rig r(dir);
    performance(r);
    processPage(r);
  }
  testUi04Coverage(dir+"/coverage.txt");
  testB205Accessibility();
  return tk::finish("fo_Interface");
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
