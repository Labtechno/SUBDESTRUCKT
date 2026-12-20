// TR-UI et TR-HIST. Composants réels dans le pair JUCE privé des contrôles du § 15.
#include "ui/MainEditor.h"
#include "ui/HelpBubbles.h"
#include "support/HeadlessPeer.h"
#include "ui/SoundDesignV2.cpp"
#include <iostream>
#include <stdexcept>
namespace {
using namespace sbd;
namespace fm=ui::fmpage;
using Editor=ui::MainEditor;
using Processor=SubdestrucktProcessor;
using Rect=juce::Rectangle<int>;
using Key=juce::KeyPress;
using Pt=juce::Point<float>;
using Component=juce::Component;
#define VERIFY(x) do { if(!(x)) throw std::runtime_error(std::to_string(__LINE__)+" " #x); } while(false)

void catalogue() {
  const char* approved[][3]{
    {"ui.paths.op","Choisissez l’opérateur dont vous voulez dessiner ou effacer le trajet.","Choose the operator whose path you want to draw or clear."},
    {"ui.paths.draw","Dessinez dans la scène. Relâchez pour fermer la boucle. Échap annule le dessin.","Draw on the stage. Release to close the loop. Escape cancels the drawing."},
    {"ui.paths.pen","Gauche et droite règlent PAN. Rapprochez le tracé de YOU pour monter LVL.","Move left or right to set PAN. Draw closer to YOU to raise LVL."},
    {"ui.paths.lock","Cette boule suit son trajet et les modulations. CLEAR rend la main.","This ball follows its path and modulation. Clear the path to move it by hand."},
    {"ui.paths.clear","Effacez le trajet de cet opérateur. UNDO le rétablit.","Clear this operator’s path. UNDO restores it."},
    {"ui.paths.speed","Réglez la durée d’un tour pour les quatre opérateurs. En secondes, Maj affine le réglage.","Set the loop time for all four operators. In seconds mode, hold Shift for fine adjustment."},
    {"ui.paths.sync","Sur ON, un tour dure le nombre de mesures choisi. Sur OFF, réglez sa durée de 60 ms à 5 min.","When on, choose a loop length in bars. When off, choose a time from 60 ms to 5 min."},
    {"ui.paths.start","A continue entre les notes. B ramène les quatre trajets au départ à chaque note.","A keeps moving between notes. B restarts all four paths on each note."},
    {"ui.paths.base","Le trajet règle la position. La valeur de base sera reprise après CLEAR.","The path sets the position. CLEAR restores the current base value."}};
  for(auto& row:approved) {
    auto t=ui::help::find(row[0]);
    VERIFY(t && !std::strcmp(t->phraseFr,row[1]) && !std::strcmp(t->phraseEn,row[2]));
    for(auto& prior:ui::help::texts()) VERIFY(std::strcmp(prior.ref,row[0])!=0);
  }
  VERIFY(!ui::help::find("ui.paths.unknown"));
}

void shapes() {
  fm::Stage st{0,0,466,284};
  fm::Stroke draft;
  ScenePaths::Loop loop;
  draft.append({0,1});
  draft.append({.001f,1});
  VERIFY(!draft.close(st,loop));
  draft.count=0;
  draft.append({0,1});
  for(int n=0;n<100;n++) draft.append({0,1});
  draft.append({1,.5f});
  draft.append({0,0});
  draft.append({-1,.5f});
  VERIFY(draft.count==4 && draft.close(st,loop));
  for(int i=0;i<256;++i) {
    auto v=fm::Stroke::decode(loop[size_t(i)]);
    VERIFY(v.level==std::abs(i-128)/128.f);
    VERIFY(v.pan==(i<64?i:i<192?128-i:i-256)/64.f);
  }
  for(int i=0;i<32768;++i) {
    VERIFY(fm::Stroke::code((i+.5)/32768.)==i+1);
    VERIFY(fm::Stroke::code((i+.49)/32768.)==i);
  }
  for(int j=0;j<9000;++j) draft.append({float((j%51)-25)/25.f,.5f});
  VERIFY(draft.count<=4096 && draft.points[0].level==1 && draft.close(st,loop));
  VERIFY(st.at(st.centre(),.75f).pan==.75f);
}

// Géométrie A3, relevé du casque et des prises.
void scene() {
  using S=fm::Stage;
  const S s{46,210,466,284};
  int layouts=0, visible=0, bad=0, contacts[5]={}, takes=0;
  double worst=0, closest=1000;
  int original=0;
  const auto ear=s.listener();
  bad+=ear.x!=279 || ear.y!=462 || s.listenerBaseline()!=488 || s.listenerRadius!=11;
  for (int n=1;n<=4;n++) for(int p=-20;p<=20;p++) for(int k=0;k<=20;k++) {
    std::array<S::Mix,4> in{};
    const float pan=p/20.f,level=k/20.f;
    for(int i=0;i<n;++i)in[i]={pan,level};
    const auto copy=in;
    auto b=s.layout(in);
    ++layouts;
    bool collision=false, before=false;
    const double r=9.+8.*level;
    const double theta=(90.-80.*pan)*std::acos(-1.)/180.,d=178*(1-.85*level);
    const double x=279+d*std::cos(theta),y=436-d*std::sin(theta);
    for(int i=0;i<4;i++){
      const auto a=b[i].centre;
      bad+=S::hit(b,a)!=i || copy[i].pan!=in[i].pan || copy[i].level!=in[i].level;
      bad+=(i>=n || k==0)!=b[i].backstage;
      if (i>=n || k==0)continue;
      visible++;
      bad+=std::abs(a.x-(x+(i-(n-1)*.5)*(2*r+4)))>.0001||std::abs(a.y-y)>.0001;
      bad+=a.x-r<46||a.x+r>512||a.y-r<210||a.y+r>494;
      const auto inverse=s.at(b[i].origin,pan);
      worst=std::max({worst,std::abs(double(inverse.pan)-pan),std::abs(double(inverse.level)-level)});
      for(int j=0;j<i;j++)bad+=std::abs(a.x-b[j].centre.x-((i-j)*(2*r+4)))>.0001;
      const auto drag=s.layout(in,i,{121,320});
      takes++;
      for(int j=0;j<n;j++)
        bad+=j==i ? (drag[j].centre.x!=121||drag[j].centre.y!=320) :
                    (std::abs(drag[j].centre.x-x)>.0001||std::abs(drag[j].centre.y-y)>.0001);
      before |= std::hypot(a.x-279.,a.y-444.)-11.-r<0;
      const double gap=std::hypot(double(a.x)-ear.x,double(a.y)-ear.y)-s.listenerRadius-r;
      closest=std::min(closest,gap);
      if(gap<0)collision=true;
      if(n==2&&p==20&&k==20)std::printf("OP%d original=(%.3f,%.3f), drawn=(%.3f,%.3f) radius %.2f gap YOU %.3f\n",i+1,x,y,a.x,a.y,r,gap);
    }
    contacts[n]+=collision;original+=before;
  }
  printf("layouts %d onstage %d takes %d mapping errors %d worst inverse %.9g\n",layouts,visible,takes,bad,worst);
  printf("listener intersections by group: %d / %d / %d / %d\n",contacts[1],contacts[2],contacts[3],contacts[4]);
  printf("original %d closest now %.5f\n",original,closest);
  VERIFY(layouts==3444 && takes==8200 && original==126 && !bad && worst<=1e-5);
  VERIFY(contacts[1]+contacts[2]+contacts[3]+contacts[4]==0);
}

fm::Page& mix(Editor& m) {
  m.showSubContext(1,1,17);
  m.refreshLayout();m.refreshNow();
  for(auto* q:m.visibleControls())
    if(auto* p=dynamic_cast<fm::Page*>(q->asComponent().getParentComponent())) {
      VERIFY(p->isShowing());
      return *p;
    }
  throw std::runtime_error("MIX");
}
void hint(Editor& m,Component& c,const char* key,juce::Point<int> point={-1,-1}) {
  for(auto lang:{ui::help::Lang::En,ui::help::Lang::Fr}) {
    ui::help::Spot spot;
    VERIFY(ui::help::spotFor(m.context(),c,point.x<0?c.getLocalBounds().getCentre():point,lang,spot));
    VERIFY(spot.ref=="ui.paths."+juce::String(key));
    auto t=ui::help::find(spot.ref);
    VERIFY(t && ui::help::compose(spot,lang).contains(juce::String::fromUTF8(
      lang==ui::help::Lang::Fr?t->phraseFr:t->phraseEn)));
  }
}
void save(Component& c,float scale,const std::string& path) {
  auto image=c.createComponentSnapshot(c.getLocalBounds(),true,scale);
  VERIFY(image.isValid());
  if(!path.empty()) {
    juce::FileOutputStream stream{juce::File(path)};
    VERIFY(stream.openedOk() && juce::PNGImageFormat().writeImageToStream(image,stream));
  }
}
void geometry(Editor& m,const std::string& dir) {
  int n=0;
  for(auto size:{std::pair{1440,900},std::pair{1920,1200},std::pair{2560,1600}})
    for(bool inspector:{false,true}) for(int zoom:{100,150,75,125}) {
      m.setSize(size.first,size.second);
      m.setInspectorOpen(inspector);m.setZoomPercent(zoom);
      auto& page=mix(m);
      auto* stage=page.findChildWithID("u1.fm.stage");
      auto* strip=page.findChildWithID("u1.fm.paths");
      VERIFY(stage && stage->isShowing() && strip && strip->isShowing());
      const bool nominal=size.first==1440 && zoom==100 && !inspector;
      if(nominal) {
        VERIFY(m.getLocalArea(stage,stage->getLocalBounds())==Rect(46,210,466,284));
        VERIFY(!m.viewport().canScrollVertically() && !m.viewport().canScrollHorizontally());
      }
      VERIFY(strip->getY()==stage->getBottom()+4 && page.getLocalBounds().contains(strip->getBounds()));
      std::vector<Rect> controls;
      for(auto* child:page.getChildren()) if(child->isVisible()) {
        auto b=child->getBounds();
        VERIFY(page.getLocalBounds().contains(b));
        for(auto prior:controls) VERIFY(!b.intersects(prior));
        controls.push_back(b);
      }
      std::vector<Rect> groups;
      constexpr const char* keys[]{"op","draw","clear","speed","sync","start"};
      for(int i=0;i<6;++i) {
        auto* b=strip->findChildWithID("paths."+juce::String(i));
        VERIFY(b && b->getWantsKeyboardFocus() && b->getExplicitFocusOrder()==i+1);
        VERIFY(b->getWidth()>=24*(i==0?4:i==5?2:1) && b->getHeight()>=24);
        VERIFY(strip->getLocalBounds().contains(b->getBounds()));
        for(auto other:groups) VERIFY(!other.intersects(b->getBounds()));
        auto tab=b->createKeyboardFocusTraverser();
        auto* prev=tab->getPreviousComponent(b);
        auto* next=tab->getNextComponent(b);
        VERIFY(prev && next);
        VERIFY(i>0?prev==strip->findChildWithID("paths."+juce::String(i-1)):!strip->isParentOf(prev));
        VERIFY(i<5?next==strip->findChildWithID("paths."+juce::String(i+1)):!strip->isParentOf(next));
        groups.push_back(b->getBounds());
        hint(m,*b,keys[i]);
      }
      for(int scale:{1,2}) {
        auto font=day::painter().font(10,day::Face::bold,0.f);
        auto fits=[&](juce::String s,int w){
          auto width=juce::GlyphArrangement::getStringWidth(font,s);
          if(n==0) std::cout<<s<<" "<<width<<" / "<<w<<std::endl;
          VERIFY(width*scale<=(w-2)*scale);
        };
        fits("START",38);fits("OP4",29);fits("DRAW PATH",84);fits("DRAWING",84);fits("CLEAR",52);
        fits("999.9 ms",81);fits("1/32 bar",81);fits("SYNC OFF",58);fits("PATHS",42);
        save(page,float(scale),nominal?dir+"/page"+std::to_string(scale)+".png":"");
        ++n;
      }
    }
  VERIFY(n==48);
  std::cout<<"TR-UI 48 dessins PASS\n";
}
juce::MouseEvent mouse(Component& c,Pt from,Pt at,bool drag,bool shift=false) {
  auto now=juce::Time::getCurrentTime();
  auto mods=juce::ModifierKeys::leftButtonModifier|(shift?juce::ModifierKeys::shiftModifier:0);
  return {juce::Desktop::getInstance().getMainMouseSource(),at,juce::ModifierKeys(mods),0,0,0,0,0,&c,&c,now,from,now,1,drag};
}
void click(Component& c,float x=4) {
  Pt pt{x,14};
  c.mouseDown(mouse(c,pt,pt,false));
  c.mouseUp(mouse(c,pt,pt,false));
}
void drag(Component& c,Pt from,Pt to) {
  c.mouseDown(mouse(c,from,from,false));
  c.mouseDrag(mouse(c,from,to,true));
  c.mouseUp(mouse(c,from,to,true));
}
void press(Component& c,int code,bool shift=false) {
  VERIFY(c.keyPressed(Key(code,juce::ModifierKeys(shift?juce::ModifierKeys::shiftModifier:0),0)));
}
// TRAJETS T3. Partir d'une instance sans historique de transport.
struct FirstHost final : juce::AudioPlayHead {
  PositionInfo pos;
  juce::Optional<PositionInfo> getPosition() const override { return pos; }
};
bool startup(const std::string& dir,testsupport::TestHost& host,int mode,bool mute) {
  FirstHost ph;
  ph.pos.setBpm(120);
  ph.pos.setIsPlaying(mode==3);
  if(mode==2) ph.pos.setPpqPosition(0.);
  if(mode==4) ph.pos.setPpqPosition(std::numeric_limits<double>::quiet_NaN());
  auto p=std::make_unique<Processor>(dir);
  if(mode!=0 && mode!=5) p->setPlayHead(&ph);
  auto init=p->snapshotState();
  VERIFY(init.paths.sync() && !init.paths.restart() && !init.paths.mask);
  for(auto id:{ParamId::Op2Level,ParamId::Op3Level,ParamId::Op4Level}) VERIFY(init.params[id]==0);
  if(mode!=5) {
    init.params[ParamId::PerfBalance]=1;
    init.params[ParamId::Op1Mute]=mute?1:0;
    VERIFY(p->applyState(init));
    p->setQuality(Quality::Normal);
  }
  p->prepareToPlay(48000,64);
  std::unique_ptr<juce::AudioProcessorEditor> root(p->createEditor());
  auto& m=dynamic_cast<Editor&>(*root);
  host.addAndMakeVisible(m);
  m.setSize(1440,900);
  m.setZoomPercent(100);m.setInspectorOpen(false);
  auto& page=mix(m);
  auto& stage=*page.findChildWithID("u1.fm.stage");
  auto& strip=*page.findChildWithID("u1.fm.paths");
  auto button=[&](int k)->Component&{return *strip.findChildWithID("paths."+juce::String(k));};
  fm::Stage st{0,0,float(stage.getWidth()),float(stage.getHeight())};
  const auto from=st.project({.5f,.75f}),to=st.project({-.5f,0});
  auto spot=[&](juce::Point<int> point,ui::help::Lang lang) {
    ui::help::Spot s;
    VERIFY(ui::help::spotFor(m.context(),stage,point,lang,s));
    return s;
  };
  juce::Point<int> background{90,45}, start{juce::roundToInt(from.x),juce::roundToInt(from.y)};
  bool helpOK=true;
  auto general=[&](bool locked) {
    for(auto lang:{ui::help::Lang::Fr,ui::help::Lang::En}) {
      auto s=spot(background,lang);
      if(!locked) { VERIFY(s.ref=="ui.u1.fm.stage"); continue; }
      const char* expected=lang==ui::help::Lang::Fr
        ?"La boule de l’opérateur sélectionné suit son trajet. Utilisez CLEAR pour la déplacer à la main."
        :"The selected operator’s ball follows its path. Use CLEAR to move it by hand.";
      auto t=ui::help::find(s.ref);
      bool ok=s.ref=="ui.paths.stage" && t &&
        !std::strcmp(lang==ui::help::Lang::Fr?t->phraseFr:t->phraseEn,expected) &&
        ui::help::compose(s,lang).contains(juce::String::fromUTF8(expected));
      if(!ok && mode==0 && !mute) std::cout<<"TR-AIDE "<<s.ref<<" "<<ui::help::compose(s,lang)<<std::endl;
      helpOK&=ok;
    }
  };
  auto render=[&](int frames,bool note=false) {
    float peak=0;
    while(frames>0) {
      int n=std::min(frames,64);
      juce::AudioBuffer<float> audio(2,n);
      audio.clear();
      juce::MidiBuffer midi;
      if(note) midi.addEvent(juce::MidiMessage::noteOn(1,60,juce::uint8(110)),0);
      note=false;
      p->processBlock(audio,midi);
      for(int c=0;c<2;++c) for(int j=0;j<n;++j) {
        auto v=audio.getSample(c,j);
        VERIFY(std::isfinite(v));peak=std::max(peak,std::abs(v));
      }
      frames-=n;
      if(ph.pos.getIsPlaying() && ph.pos.getPpqPosition())
        ph.pos.setPpqPosition(*ph.pos.getPpqPosition()+n/24000.);
    }
    m.refreshNow();
    save(stage,1,"");
    return peak;
  };
  // Tester aussi l'ajout après des blocs de silence, avant la première note.
  if(mode%2) VERIFY(render(512)==0);
  general(false);
  click(button(1));
  drag(stage,{from.x,from.y},{to.x,to.y});
  m.refreshNow();
  auto path=p->snapshotState().paths;
  VERIFY(path.mask==1 && path.loops[0][0].pan==24576 && path.loops[0][0].level==24576);
  VERIFY(path.loops[0][128].level==0);
  general(true);
  click(button(0),40);general(false);
  click(button(0));general(true);
  auto actual=[&](ParamId id){return p->engine().testEffective(id);};
  auto tel=[&](ParamId id){return p->telemetry().effective[idx(id)].load();};
  auto matches=[&](double pan,double lvl) {
    return std::abs(actual(ParamId::Op1Pan)-pan)<=1e-6 && std::abs(actual(ParamId::Op1Level)-lvl)<=1e-6 &&
           std::abs(tel(ParamId::Op1Pan)-pan)<=1e-6 && std::abs(tel(ParamId::Op1Level)-lvl)<=1e-6;
  };
  auto placed=[&] {
    return matches(.5,.75) && spot(start,ui::help::Lang::En).ref=="ui.paths.lock";
  };
  VERIFY(render(513)==0);
  bool ok=placed();
  VERIFY(render(48001-513)==0);
  auto pan=actual(ParamId::Op1Pan),lvl=actual(ParamId::Op1Level);
  auto painted=spot(start,ui::help::Lang::En).ref;
  ok&=placed();
  auto peak=render(8192,true);
  ok&=placed() && (mute?peak==0:peak>.01f);
  if(ok) hint(m,stage,"lock",start);
  std::cout<<"TR-AVANT mode="<<mode<<" mute="<<mute<<" frame=48000 PAN="<<pan<<" LVL="<<lvl
           <<" hit="<<painted<<" notePeak="<<peak<<" endLVL="<<actual(ParamId::Op1Level)
           <<" position+note="<<ok<<" help="<<helpOK<<std::endl;
  if(mode==0 || mode==5) p->setPlayHead(&ph);
  ph.pos.setPpqPosition(1.);
  ph.pos.setIsPlaying(true);
  render(1024);
  // Le segment aller occupe un demi-tour à 120 BPM. Contrôler le calage,
  // sous-échantillon final compris, indépendamment de l’horloge du produit.
  double elapsed=1024.-1./p->engine().setup().oversampling;
  double portion=.5+elapsed/48000.;
  VERIFY(!placed() && matches(.5-portion,.75*(1-portion)));
  ph.pos.setIsPlaying(false);
  render(512);
  pan=actual(ParamId::Op1Pan);lvl=actual(ParamId::Op1Level);
  render(1024);
  VERIFY(matches(pan,lvl) && std::abs(pan-.5)>.1);
  click(button(2));m.refreshNow();general(false);
  return ok && helpOK;
}
void firstPlayback(const std::string& dir,testsupport::TestHost& host) {
  ui::DisplayPrefs::setReactive(true);
  bool pass=startup(dir,host,5,false); // Init neuf, aucun réglage modifié
  for(int mode=0;mode<5;++mode) for(bool mute:{false,true})
    pass&=startup(dir,host,mode,mute);
  VERIFY(pass);
  std::cout<<"TR-AVANT TR-AIDE PASS"<<std::endl;
}
void gestures(Editor& m,Processor& proc,const std::string& dir, testsupport::TestHost& host) {
  m.setSize(1440,900);m.setInspectorOpen(false);m.setZoomPercent(100);
  auto& page=mix(m);
  auto& stage=*page.findChildWithID("u1.fm.stage");
  auto& paths=dynamic_cast<fm::PathStrip&>(*page.findChildWithID("u1.fm.paths"));
  auto group=[&](int i)->Component&{return *paths.findChildWithID("paths."+juce::String(i));};
  auto& op=group(0);auto& draw=group(1);auto& clear=group(2);
  auto& speed=group(3);auto& sync=group(4);auto& start=group(5);
  auto state=[&]{m.refreshNow();return proc.snapshotState();};
  auto base=state();
  VERIFY(!clear.isEnabled());
  click(draw);
  VERIFY(paths.armed);
  hint(m,stage,"pen");
  press(draw,Key::escapeKey);
  VERIFY(!paths.armed && state()==base);
  click(draw);click(draw);
  VERIFY(!paths.armed && state()==base);
  auto trace=[&](Pt a,Pt b) {click(draw);drag(stage,a,b);m.refreshNow();};
  trace({220,100},{220,101});
  VERIFY(state()==base);
  click(draw);
  Pt corner{240,145};
  stage.mouseDown(mouse(stage,corner,corner,false));
  stage.mouseDrag(mouse(stage,corner,{136,200},true));
  op.grabKeyboardFocus();
  stage.mouseUp(mouse(stage,corner,{136,200},true));
  VERIFY(!paths.armed && !paths.penDown && state()==base);
  auto art=[&] {
    click(draw);
    Pt a{233,199.3f},b{320,142},c{150,120};
    stage.mouseDown(mouse(stage,a,a,false));
    stage.mouseDrag(mouse(stage,a,b,true));
    stage.mouseDrag(mouse(stage,a,c,true));
    VERIFY(proc.snapshotState()==base);
    stage.mouseUp(mouse(stage,a,{-5,-5},true));
    m.refreshNow();
  };
  art();
  auto one=state();
  VERIFY(one.paths.mask==1 && one.paths.valid() && clear.isEnabled());
  auto control=one;control.paths={};VERIFY(control==base);
  hint(m,*page.control(ParamId::Op1Pan),"base");
  hint(m,*page.control(ParamId::Op1Level),"base");
  trace({240,120},{320,150});
  auto second=state();
  VERIFY(second.paths.mask==1 && second!=one);
  click(clear);VERIFY(state()==base);
  VERIFY(proc.undo() && state()==second);
  VERIFY(proc.undo() && state()==one);
  VERIFY(proc.undo() && state()==base);
  VERIFY(proc.redo() && state()==one);
  press(op,Key::rightKey);
  VERIFY(paths.selected==1);
  press(draw,Key::returnKey);
  press(draw,Key::spaceKey);
  for(int n=0;n<16;++n)press(draw,Key::rightKey);
  press(draw,Key::spaceKey);press(draw,Key::backspaceKey);
  VERIFY(paths.stroke.count==1);
  VERIFY(paths.stroke.cursor.level==0 && paths.stroke.cursor.pan==0);
  for(int n=0;n<32;++n)press(draw,Key::downKey);
  press(draw,Key::spaceKey);press(draw,Key::returnKey);
  auto two=state();
  VERIFY(two.paths.mask==3 && two.params==base.params);
  VERIFY(proc.undo() && state()==one && proc.redo() && state()==two);
  trace({233,48},{233,123.65f});
  VERIFY(state()==two);
  auto origin=Pt(12,14),end=Pt(12,-206);
  speed.mouseDown(mouse(speed,origin,origin,false));
  speed.mouseDrag(mouse(speed,origin,end,true));
  VERIFY(paths.data.division==16 && proc.snapshotState()==two);
  press(speed,Key::escapeKey);
  VERIFY(state()==two && paths.data==two.paths);
  drag(speed,origin,end);
  auto fast=state();
  VERIFY(fast.paths.division==16);
  VERIFY(proc.undo() && state()==two && proc.redo() && state()==fast);
  click(sync);
  VERIFY(!state().paths.sync());
  press(speed,Key::returnKey);
  auto* time=dynamic_cast<juce::TextEditor*>(paths.getChildComponent(6));
  VERIFY(time && time->isVisible());
  for(auto v:{"60 ms","10 s","5 min"}) {
    if(!time->isVisible())press(speed,Key::returnKey);
    time->setText(v,false);time->onReturnKey();
    VERIFY(state().paths.micros==(!std::strcmp(v,"60 ms")?60000u:!std::strcmp(v,"10 s")?10000000u:300000000u));
  }
  click(start,70);
  VERIFY(state().paths.restart());
  press(start,Key::leftKey);
  VERIFY(!state().paths.restart());
  click(sync);VERIFY(state().paths.division==16 && state().paths.sync());
  click(sync);
  drag(speed,origin,{12,234});
  VERIFY(state().paths.micros==60000);
  save(page,1,dir+"/paths.png");
  auto motion=state();
  press(speed,Key::upKey,true);
  auto fine=state();
  VERIFY(fine.paths.micros>60000 && proc.undo() && state()==motion);
  press(speed,Key::upKey);
  VERIFY(state().paths.micros>fine.paths.micros && proc.undo() && state()==motion);
  std::vector<PluginState> history{motion};
  auto remember=[&]{ auto s=state();VERIFY(s!=history.back());history.push_back(s); };
  click(sync);remember();
  VERIFY(proc.setTensorParameter(ParamId::TensorEnabled,1));remember();
  press(start,Key::rightKey);remember();
  VERIFY(proc.transact([](PluginState& a){ a.params[ParamId::WtLevel]=.25f;return true; },"Level"));remember();
  press(speed,Key::downKey);remember();
  click(clear);remember();
  for(auto j=history.size()-1;j>0;--j) VERIFY(proc.undo() && state()==history[j-1]);
  for(size_t j=1;j<history.size();++j) VERIFY(proc.redo() && state()==history[j]);
  ui::DisplayPrefs::setReactive(true);
  auto recall=[&](PluginState song) {
    auto raw=encodeState(song,"TR");
    proc.setStateInformation(raw.data(),int(raw.size()));
    proc.prepareToPlay(48000,64);
    m.refreshNow();
  };
  auto play=[&](int count) {
    juce::AudioBuffer<float> audio(2,count);
    juce::MidiBuffer midi;
    audio.clear();
    proc.processBlock(audio,midi);
    m.refreshNow();
    save(stage,1,"");
  };
  fm::Stage st{0,0,466,284};
  for(unsigned mask=0;mask<16;++mask) {
    auto project=motion;
    project.mod={};
    for(int i=0;i<4;++i) {
      project.params[fm::levels[i]]=0;
      project.params[fm::panIds[i]]=0;
      project.paths.loops[i]=(mask&(1u<<i))?motion.paths.loops[0]:ScenePaths::Loop{};
    }
    for(auto& loop:project.paths.loops) loop[0].level=0;
    project.paths.mask=std::uint8_t(mask);
    recall(project);
    play(1);
    auto frozen=state();
    for(int frame:{0,592,1200}) {
      if(frame) play(frame);
      std::array<fm::Stage::Mix,4> in{};
      for(unsigned i=0;i<4;++i) if(project.paths.has(i)) {
        auto& t=proc.telemetry();
        in[i]={t.effective[size_t(fm::panIds[i])].load(),t.effective[size_t(fm::levels[i])].load()};
        VERIFY(!t.modulated[size_t(fm::panIds[i])].load());
        auto predicted=st.project(in[i]);
        auto actual=st.layout(in)[i].origin;
        if(in[i].level==0) VERIFY(st.layout(in)[i].backstage);
        else VERIFY(std::hypot(predicted.x-actual.x,predicted.y-actual.y)*2<=1);
      }
      auto layout=st.layout(in);
      for(unsigned i=0;i<4;++i) if(project.paths.has(i)) {
        auto pos=layout[i].centre;
        Pt spot{pos.x,pos.y};
        hint(m,stage,"lock",spot.roundToInt());
        drag(stage,spot,{201,82});
        VERIFY(state()==frozen);
      }
    }
  }
  auto solo=motion;
  solo.paths.mask=1;
  solo.paths.loops[1]={};
  solo.mod={};
  recall(solo);
  play(800);
  auto locked=state();
  drag(stage,{34,265},{301,120});
  auto moved=state();
  VERIFY(moved.paths==locked.paths && moved.params[ParamId::Op2Level]>0);
  VERIFY(proc.undo() && state()==locked);
  auto matrix=motion;
  matrix.mod={};
  ModRoute route;
  route.source=ModSource::Expression;route.dest=ParamId::Op1Pan;route.depth=.1f;
  VERIFY(modAdd(matrix.mod,route).ok);
  recall(matrix);
  play(800);
  VERIFY(proc.telemetry().modulated[size_t(route.dest)].load());
  auto v=proc.telemetry().effective[size_t(route.dest)].load();
  VERIFY(ui::FlowReader::sceneValue(proc,0,idx(route.dest),0,0,paths.revision,true)==v);
  click(draw);
  VERIFY(paths.armed);
  recall(base);
  VERIFY(!paths.armed);
  m.refreshNow();
  auto& peer=dynamic_cast<testsupport::TestPeer&>(*host.getPeer());
  auto quiet=[&]{
    page.refresh();
    peer.repaintCalls=0;
    for(int i=0;i<60;++i) page.refresh();
    VERIFY(peer.repaintCalls==0);
  };
  for(int i=0;i<60;++i)m.refreshNow();
  quiet();
  click(draw);
  m.showSubContext(1,0,0);m.refreshLayout();m.refreshNow();
  VERIFY(!paths.armed && !page.isShowing());
  quiet();
  std::cout<<"TR-HIST TR-UI focus, gestes, 16 masques, mouvement et repos PASS\n";
}
} // namespace
int main(int argc,char** argv) try {
  VERIFY(argc==2);
  juce::ScopedJuceInitialiser_GUI gui;
  const std::string dir=argv[1];
  sbd::MidiLearnMap::setPathOverride(dir+"/midi");
  sbd::ui::DisplayPrefs::setPathOverride(dir+"/display");
  sbd::ui::help::Prefs::setPathOverride(dir+"/help");
  catalogue();shapes();scene();
  sbd::testsupport::TestHost host;
  host.setBounds(-4000,-4000,2560,1600);
  host.addToDesktop(0);host.setVisible(true);
  firstPlayback(dir,host);
  auto p=std::make_unique<Processor>(dir);
  p->prepareToPlay(48000,64);
  std::unique_ptr<juce::AudioProcessorEditor> root(p->createEditor());
  auto& m=dynamic_cast<Editor&>(*root);
  host.addAndMakeVisible(m);
  // CLEAR ne peut recevoir le focus qu'en présence d'un dessin.
  auto initial=p->snapshotState(), withPath=initial;
  withPath.paths.mask=1;
  for(unsigned i=0;i<256;++i) {
    double a=i*(juce::MathConstants<double>::twoPi/256.);
    withPath.paths.loops[0][i]={fm::Stroke::code(.5+.45*std::cos(a)),fm::Stroke::code(.5+.45*std::sin(a))};
  }
  VERIFY(p->applyState(withPath));
  geometry(m,dir);
  VERIFY(p->applyState(initial));
  gestures(m,*p,dir,host);
  return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
