// Private headless editor. Use the actual page implementation and its drawing
// geometry without adding a test interface to the plugin.
#include "ui/MainEditor.h"
#include "ui/HelpBubbles.h"
#include "support/HeadlessPeer.h"
#include "ui/SoundDesignV2.cpp"
#include <iostream>
#include <stdexcept>

namespace {
using namespace sbd;
using Id=ParamId;
using Page=ui::processpage::Page;
using Editor=ui::MainEditor;
using Processor=SubdestrucktProcessor;
using Rect=juce::Rectangle<int>;
#define VERIFY(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

Page& global(Editor& m) {
  m.showSubContext(1,3,6);
  m.refreshLayout();
  m.refreshNow();
  for(auto* q:m.visibleControls())
    if(auto* p=dynamic_cast<Page*>(q->asComponent().getParentComponent())) {
      VERIFY(p->isShowing() && p->chain==2);
      return *p;
    }
  throw std::runtime_error("GLOBAL CHAIN");
}

void geometry(Page& page,Editor& m,bool nominal) {
  auto r=page.meter;
  const auto b=page.bottom;
  VERIFY(b.contains(r) && r.getWidth()==266 && r.getHeight()==50);
  VERIFY(page.getLocalBounds().contains(b));
  VERIFY(!page.getWantsKeyboardFocus() && page.getComponentAt(r.getCentre())==&page);
  std::vector<Rect> boxes{r};
  for(auto* child:page.getChildren()) if(child->isVisible()) {
    const auto box=child->getBounds();
    VERIFY(!box.intersects(r));
    if(!box.intersects(b))continue;
    VERIFY(!box.isEmpty() && b.contains(box));
    for(auto other:boxes)VERIFY(!box.intersects(other));
    boxes.push_back(box);
    VERIFY(page.getComponentAt(box.getCentre())==child);
  }
  VERIFY(boxes.size()==5);
  int order=0;
  for(juce::Component* c:std::array<juce::Component*,4>{
      page.safety[0].get(),page.safety[1].get(),&page.excite,&page.save}) {
    VERIFY(c->getExplicitFocusOrder()>order);
    order=c->getExplicitFocusOrder();
    for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
      ui::help::Spot spot;
      VERIFY(ui::help::spotFor(m.context(),*c,c->getLocalBounds().getCentre(),lang,spot));
      const juce::String key=c==&page.excite?"ui.sd.excite":c==&page.save?"ui.sd.capture":
          c==page.safety[0].get()?"out.limiter":"out.ceiling";
      VERIFY(spot.ref==key && ui::help::compose(spot,lang).isNotEmpty());
    }
  }
  if(nominal) {
    VERIFY(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally());
    VERIFY(r==Rect(b.getX()+420,b.getY()+22,266,50));
    VERIFY(page.excite.getBounds()==Rect(b.getX()+760,b.getY()+27,150,30));
    VERIFY(page.save.getBounds()==Rect(b.getX()+930,b.getY()+27,150,30));
  }
}

struct Sample {int tenths;const char* label;double extent;};
constexpr Sample samples[]={{-1,"OFF",0},{0,"0.0 dB",0},{32,"−3.2 dB",190*3.2/12},
                            {30,"−3.0 dB",47.5},{60,"−6.0 dB",95},{120,"−12.0 dB",190},{180,"−18.0 dB",190}};
void drawing(Page& p,const Sample& s,int scale,const std::string& path) {
  const auto r=p.meter;
  VERIFY(p.reduction.label()==juce::String::fromUTF8(s.label));
  const auto font=day::painter().font(10,day::Face::bold,0.f);
  VERIFY(juce::GlyphArrangement::getStringWidth(font,p.reduction.label())<=64);
  const auto area=path.empty()?r.expanded(2):p.getLocalBounds();
  juce::Image image(juce::Image::ARGB,area.getWidth()*scale,area.getHeight()*scale,true);
  {
    juce::Graphics g(image);
    g.addTransform(juce::AffineTransform::translation(float(-area.getX()),float(-area.getY())).scaled(float(scale)));
    p.paintEntireComponent(g,false);
  }
  const int left=(r.getX()-area.getX())*scale,mid=(r.getY()+24-area.getY())*scale;
  int end=0;
  for(int x=0;x<190*scale;++x) {
    auto pixel=image.getPixelAt(left+x,mid);
    if(pixel.getRed()>pixel.getGreen()+40)end=x+1;
    if(x>=2*scale && x<s.extent*scale-2*scale)
      VERIFY(pixel==juce::Colour(0xfff08a3c));
  }
  VERIFY(std::abs(end-s.extent*scale)<=1);
  if(!path.empty()) {
    juce::FileOutputStream stream{juce::File(juce::String(path))};
    VERIFY(stream.openedOk() && juce::PNGImageFormat().writeImageToStream(image,stream));
  }
}

void display(testsupport::TestHost& host,const std::string& dir) {
  auto p=std::make_unique<Processor>(dir);
  p->prepareToPlay(48000,64);
  std::unique_ptr<juce::AudioProcessorEditor> root(p->createEditor());
  auto& m=dynamic_cast<Editor&>(*root);
  host.addAndMakeVisible(m);
  auto set=[&](Id id,int value){
    auto* a=p->parameters().param(idx(id));
    a->setValueNotifyingHost(a->convertTo0to1(float(value)));
    m.refreshNow();
  };
  set(Id::FltGlType,4);set(Id::DstGl1Type,6);set(Id::DstGl2Type,3);
  auto& t=p->telemetry();
  auto feed=[&](float gain){
    t.limiterMinGain.store(gain);
    t.scope.push(0);
    m.refreshNow();
  };
  int layouts=0,images=0;
  for(auto size:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for(bool inspector:{false,true})for(int zoom:{100,150,75,125}) {
      m.setSize(size.first,size.second);
      m.setInspectorOpen(inspector);m.setZoomPercent(zoom);
      auto& page=global(m);
      const bool nominal=size.first==1440 && zoom==100 && !inspector;
      geometry(page,m,nominal);
      ++layouts;
      for(const auto& sample:samples) {
        set(Id::OutLimiter,sample.tenths>=0);
        const auto before=p->snapshotState();
        feed(sample.tenths<0?.3f:float(std::pow(10.,-sample.tenths/200.)));
        for(int scale:{1,2}) {
          const auto file=nominal?dir+"/reduction-"+std::to_string(sample.tenths)+"-"+std::to_string(scale)+".png":"";
          drawing(page,sample,scale,file);
          ++images;
        }
        VERIFY(p->snapshotState()==before);
      }
    }
  m.setSize(1440,900);m.setInspectorOpen(false);m.setZoomPercent(100);
  auto& page=global(m);
  for(auto& c:page.safety) {
    auto before=p->snapshotState();
    VERIFY(c->keyPressed(juce::KeyPress(juce::KeyPress::leftKey)));
    m.refreshNow();
    const auto id=c==page.safety.front()?Id::OutLimiter:Id::OutCeiling;
    VERIFY(p->snapshotState().params[id]<before.params[id]);
    VERIFY(p->undo());m.refreshNow();
    VERIFY(p->snapshotState()==before);
  }
  feed(.5f);
  VERIFY(page.reduction.tenths==60);
  set(Id::OutLimiter,0);set(Id::OutLimiter,1);
  VERIFY(!page.reduction.off && !page.reduction.tenths);
  feed(1);feed(.5f);
  VERIFY(page.reduction.tenths==60);
  for(int n=0;n<ui::TelemetryWatch::kStalePolls;++n)m.refreshNow();
  VERIFY(page.reduction.label()=="0.0 dB");
  auto& peer=dynamic_cast<testsupport::TestPeer&>(*host.getPeer());
  auto quiet=[&]{
    page.refresh();
    peer.repaintCalls=0;
    for(int n=0;n<60;++n)page.refresh();
    VERIFY(peer.repaintCalls==0);
  };
  quiet();
  feed(.5f);VERIFY(page.reduction.tenths==60);
  set(Id::OutLimiter,0);
  VERIFY(page.reduction.label()=="OFF");
  quiet();
  set(Id::OutLimiter,1);
  m.showSubContext(1,0,0);m.refreshLayout();m.refreshNow();
  VERIFY(!page.isShowing());
  quiet();
  std::cout<<"SUR-UI "<<layouts<<" layouts "<<images<<" images, idle/OFF/hidden 3 x 60, undo PASS"<<std::endl;
}

void live(testsupport::TestHost& host,const std::string& dir) {
  auto control=std::make_unique<Processor>(dir),shown=std::make_unique<Processor>(dir);
  auto state=factoryPresets().at(6).second;
  state.params[Id::OutLimiter]=1;
  state.params[Id::OutCeiling]=-6;
  for(auto* p:{control.get(),shown.get()}) {
    VERIFY(p->applyPresetState(state,"Ring Destroyer"));
    p->prepareToPlay(48000,64);
  }
  std::unique_ptr<juce::AudioProcessorEditor> root;
  int moving=0;
  for(int i=0;i<300;++i) {
    if(i==1) {
      root.reset(shown->createEditor());
      host.addAndMakeVisible(*root);
      global(dynamic_cast<Editor&>(*root));
    }
    if(i==240)root.reset();
    juce::AudioBuffer<float> a(2,64),b(2,64);
    juce::MidiBuffer ma,mb;
    if(!i) {
      ma.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(100)),17);
      mb=ma;
    }
    control->processBlock(a,ma);
    shown->processBlock(b,mb);
    for(int ch=0;ch<2;++ch)VERIFY(!std::memcmp(a.getReadPointer(ch),b.getReadPointer(ch),64*sizeof(float)));
    if(root && i%25==0) {
      auto& m=dynamic_cast<Editor&>(*root);
      m.refreshNow();
      for(auto* q:m.visibleControls()) if(q->boundId()==Id::OutLimiter) {
        auto& page=dynamic_cast<Page&>(*q->asComponent().getParentComponent());
        const auto gain=shown->telemetry().limiterMinGain.load();
        VERIFY(page.reduction.tenths==std::lround(-200*std::log10(double(gain))));
        if(page.reduction.tenths)++moving;
      }
    }
  }
  VERIFY(moving>0);
  std::cout<<"SUR-UI live "<<moving<<" readings, 38400 identical samples PASS"<<std::endl;
}
} // namespace

int main(int argc,char** argv) try {
  VERIFY(argc==2);
  juce::ScopedJuceInitialiser_GUI gui;
  const std::string dir=argv[1];
  sbd::MidiLearnMap::setPathOverride(dir+"/midi");
  sbd::ui::DisplayPrefs::setPathOverride(dir+"/display");
  sbd::ui::help::Prefs::setPathOverride(dir+"/help");
  sbd::testsupport::TestHost host;
  host.setBounds(-4000,-4000,2560,1600);
  host.addToDesktop(0);host.setVisible(true);
  display(host,dir);
  live(host,dir);
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
