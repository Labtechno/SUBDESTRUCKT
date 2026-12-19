// CROSS. One cell per route slot, one selected slot shared by both editors.
namespace crosspage {
using namespace wtpage;
using fmpage::badges;
constexpr ParamId table[5][7] = {
        {P::DepthOp1Wt, P::DepthOp1WtFreq, P::DepthOp1WtX, P::DepthOp1WtY, P::DepthOp1WtZ, P::DepthOp1WtLevel, P::DepthOp1WtChar},
        {P::DepthOp2Wt, P::DepthOp2WtFreq, P::DepthOp2WtX, P::DepthOp2WtY, P::DepthOp2WtZ, P::DepthOp2WtLevel, P::DepthOp2WtChar},
        {P::DepthOp3Wt, P::DepthOp3WtFreq, P::DepthOp3WtX, P::DepthOp3WtY, P::DepthOp3WtZ, P::DepthOp3WtLevel, P::DepthOp3WtChar},
        {P::DepthOp4Wt, P::DepthOp4WtFreq, P::DepthOp4WtX, P::DepthOp4WtY, P::DepthOp4WtZ, P::DepthOp4WtLevel, P::DepthOp4WtChar},
        {P::DepthBusWt, P::DepthBusWtFreq, P::DepthBusWtX, P::DepthBusWtY, P::DepthBusWtZ, P::DepthBusWtLevel, P::DepthBusWtChar}};

constexpr const char* targets[]={"WT","FREQ","X","Y","Z","LEVEL","CHAR"};
constexpr const char* modes[]={"MIX","CROSSFADE","RING","AM"};
inline P depth(int i) {return table[i/7][i%7];}
inline P send(int i) {constexpr P ids[]={P::DepthWtOp1,P::DepthWtOp2,P::DepthWtOp3,P::DepthWtOp4};return ids[i];}
inline P weight(int i) {return static_cast<P>(idx(P::CrossBusW1)+i);}
inline S source(int i) {return i<4?fmpage::name(i):S("BUS");}
inline S pairName(int n) {return source(n/7)+S::fromUTF8("→")+targets[n%7];}
inline S ref(const S& key) {return "ui.u1.cross."+key;}

// The comparison and both inputs always come from the same window.
struct Plot {
  using Line=std::array<float,512>;
  std::array<Line,2> y{};
  int view=-1,height=0;
  bool update(const Samples& first,const Samples& second,int mode,int h,double rate,double pitch,float scale) {
    if(rate<=0 || pitch<=0 || h<=0) return false;
    bool changed=mode!=view || h!=height;
    float peak=1;
    for(const auto* values:{&first,&second}) for(float x:*values) peak=std::max(peak,std::abs(x));
    decltype(y) next{};
    for(int k=0;k<2;k++) {
      const auto& values=k?second:first;
      if(mode==1) {
        for(int n=1;n<=16 && n*pitch<rate*.5;n++) {
          double re=0,im=0;
          for(int i=0;i<512;i++) {
            double phase=kTwoPi*i*pitch*n/rate;
            double v=values[i]*(1.-std::cos(kTwoPi*i/512));
            re+=v*std::cos(phase); im-=v*std::sin(phase);
          }
          next[k][n-1]=float(std::min(1.,2.*std::hypot(re,im)/(512*peak))*(h-18));
        }
      } else for(int i=0;i<512;i++)
        next[k][i]=values[i]/peak*(h-(mode==2?48:0))*.46f;
      if(!changed) for(int i=0;i<512;i++)
        if(std::abs(next[k][i]-y[k][i])*scale>=1.f) {changed=true;break;}
    }
    if(changed) { y=next; view=mode; height=h; }
    return changed;
  }
  void paint(G& g,R r,juce::Colour c) const {
    if(view<0) {wtpage::text(g,r,S::fromUTF8("—"),14,silver,true,true);return;}
    if(view==1) {
      float step=r.getWidth()/16.f;
      for(int n=0;n<16;n++) {
        for(int k=0;k<2;k++) {
          g.setColour(k?c:silver);
          g.fillRect(r.getX()+(n+.1f+k*.4f)*step,r.getBottom()-17.f-y[k][n],step*.34f,y[k][n]);
        }
        wtpage::text(g,{r.getX()+int(n*step),r.getBottom()-16,int(step),16},S(n+1),9,light,false,true);
      }
      return;
    }
    int layers=view==2?7:1;
    for(int layer=0;layer<layers;layer++) for(int k=0;k<2;k++) {
      juce::Path path;
      int count=512-32*(layers-1);
      for(int j=0;j<count;j++) {
        float x=r.getX()+layer*9+(r.getWidth()-9*(layers-1))*float(j)/(count-1);
        float v=r.getCentreY()+(layers-1)*4-layer*8-y[k][j+layer*32];
        if(!j)path.startNewSubPath(x,v);else path.lineTo(x,v);
      }
      g.setColour((k?c:silver).withAlpha((k?1.f:.64f)/(1.f+.42f*layer)));
      g.strokePath(path,juce::PathStrokeType(k?1.8f:1.25f));
    }
  }
};
inline void curve(G& g,R r,const Samples& samples,juce::Colour c) {
  juce::Path line;
  for(int j=0;j<512;j++) {
    float x=r.getX()+r.getWidth()*j/511.f;
    float y=r.getCentreY()-std::clamp(samples[j],-1.f,1.f)*r.getHeight()*.46f;
    if(j) line.lineTo(x,y); else line.startNewSubPath(x,y);
  }
  g.setColour(c); g.strokePath(line,juce::PathStrokeType(1.5f));
}
struct Card final : juce::Button {
  int mode;
  explicit Card(int n):juce::Button(modes[n]),mode(n) {
    setTitle(modes[n]); setComponentID("u1.cross.audio."+S(n)); setWantsKeyboardFocus(true);
    help::tag(*this,ref("cards"),help::Gest::Action,help::textCaption());
  }
  const Frame* data=nullptr;
  void paintButton(G& g,bool hover,bool) override {
    auto r=getLocalBounds();
    bool active=getToggleState();
    auto colour=active?day::violet:hover?light:silver;
    box(g,r,active?ink:glass,colour,9);
    auto top=r.reduced(12).removeFromTop(25);
    const char* symbols[]={"+","↗","×","~"};
    wtpage::text(g,top.removeFromLeft(25),S::fromUTF8(symbols[mode]),19,colour,true);
    if(active) wtpage::text(g,top.removeFromRight(55),"ACTIVE",10,colour,true,true);
    wtpage::text(g,top,modes[mode],14,light,true);
    const char* notes[]={"the two are added","fade from the table to the FM","the two are multiplied","one modulates the volume of the other"};
    wtpage::text(g,r.reduced(12).withTrimmedTop(26).withHeight(21),notes[mode],10,light);
    auto graph=r.reduced(14).withTrimmedTop(49);
    g.setColour(silver.withAlpha(.25f));
    g.drawHorizontalLine(graph.getCentreY(),graph.getX(),graph.getRight());
    if(data && data->rate>0) curve(g,graph,data->cards[mode],colour);
    if(focusShown(*this,false)) dash(g,r.reduced(3),light);
  }
};

class Page final : public OpticalDisplay,public help::Provider {
  UiContext& ctx;
  LocalTabs tabs{false},views{true};
  ActionCell reset{nomenclatureText("sound.cross.reset",nomen::kOut,"Cross Reset"),tok::cross};
  Group items;
  std::array<int,kNumParams> owners{};
  std::array<juce::Component*,kNumParams> byId{};
  std::array<std::unique_ptr<RouteLever>,4> mirrors;
  std::array<std::unique_ptr<Card>,4> cards;
  std::array<std::unique_ptr<ContinuousControl>,35> details;
  std::array<int,35> slots{};
  std::array<int,3> view{};
  int sub=0,selected=0;
  PluginState state;
  RandomContext useful{};
  bool dirty=true,ready=false;
  double next=0;
  Demo demo;
  Frame shown;
  Stream stream;
  Plot plot;
  R left,right,map,wave,top,bottom,extra;
  R cell[35],nodes[4],inputs[2];
  S bankName;
  struct Watch final : juce::ComponentMovementWatcher {
    Page& page;
    explicit Watch(Page& p):juce::ComponentMovementWatcher(&p),page(p){}
    void componentVisibilityChanged() override {page.visibilityChanged();}
    void componentPeerChanged() override {}
    void componentMovedOrResized(bool,bool) override {}
  } watcher{*this};
 public:
  explicit Page(UiContext& c):OpticalDisplay("CROSS","X2: DEMO, reference note"),ctx(c) {
    setTitle("CROSS");setComponentID("u1.cross");
    tabs.setTabs({S::fromUTF8("WT→FM"),S::fromUTF8("FM→WT"),"AUDIO"});
    views.getProperties().set("crossView",1);
    tabs.setTitle("CROSS pages"); tabs.setComponentID("u1.cross.tabs"); views.setComponentID("u1.cross.views");
    addAndMakeVisible(tabs); addAndMakeVisible(views);
    tabs.onChange=[this](int n){select(n);};
    views.onChange=[this](int n){view[sub]=n;project();repaint(wave);};
    tabs.setExplicitFocusOrder(1); views.setExplicitFocusOrder(50);
    addAndMakeVisible(reset);
    reset.setExplicitFocusOrder(4);
    help::tag(reset,"ui.sd.cross_reset",help::Gest::Action,help::textCaption());
    reset.onClick=[this]{ctx.proc.requestCrossReset();};
    add(0,P::CrossMaster,"CROSS LVL",2);
    add(0,P::CrossDir,"DIR",3);
    add(0,P::CrossFwd,S::fromUTF8("WT→FM"),51);
    for(int i=0;i<4;i++) {
      auto* knob=add(0,send(i),S::fromUTF8("WT→")+source(i),52+i);
      knob->enableRouteLever();
      auto& lever=mirrors[i];
      lever=std::make_unique<RouteLever>(paramSpec(send(i)).name);
      lever->setExplicitFocusOrder(5+i);
      lever->setComponentID("u1.cross.map."+S(i));
      lever->onClick=[this,i,knob]{knob->userSetRouteEnabled(mirrors[i]->getToggleState());};
      help::tag(*lever,ref("map"),help::Gest::Action,help::textCaption());
      addAndMakeVisible(*lever);
      auto& card=cards[i];
      card=std::make_unique<Card>(i);
      card->setExplicitFocusOrder(i+2); card->data=&shown;
      card->onClick=[this,i]{asBound(control(P::CrossAudioMode))->userSet(float(i));};
      addChildComponent(*card);
    }
    for(int i=0;i<35;i++) {
      auto id=depth(i);
      for(int s=0;s<kMaxRoutes;s++) if(routeSlotInfo(s).depthParam==id) slots[i]=s;
      auto* button=add(1,id,pairName(i),i+2);
      button->getProperties().set("u1Push",true);
      button->selectCrossSlot=[this](int slot){choose(slot);};
      button->enableRouteLever();
      auto& k=details[i];
      k=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
      k->getProperties().set("u1Cross",true); k->setCaption("INTENSITY"); k->setVividArc(true);
      k->getProperties().set("u1Moog",true);
      k->setComponentID("u1.cross.selected."+S(i));
      k->setExplicitFocusOrder(51);
      k->enableRouteLever();
      addChildComponent(*k);
    }
    add(1,P::CrossRev,S::fromUTF8("FM→WT"),52);
    add(1,P::CrossWtFreqMode,"FREQ MODE",53);
    for(int i=0;i<4;i++) add(1,weight(i),source(i)+" W",54+i);
    add(1,P::CrossBusMode,"BUS MODE",58);
    add(2,P::CrossAudioMode,"MODE",51,"mode");
    add(2,P::CrossAudioAmount,"AMOUNT",52,"blend");
    add(2,P::CrossAmDir,"AM DIR",53);
  }
  ~Page() override { close(); }
  juce::Component* control(P id) const {return byId[idx(id)];}
  ContinuousControl* add(int page,P id,S label,int order,S key={}) {
    ContinuousControl* result=nullptr;
    if(paramSpec(id).type==ParamType::Choice) {
      auto t=std::make_unique<SynapticTrack>(ctx,id);
      t->getProperties().set("u1Cross",true);
      t->wavetableStyle(label,false);
      items.push_back(std::move(t));
    } else {
      auto k=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
      k->getProperties().set("u1Moog",true);
      k->getProperties().set("u1Cross",true);
      k->setCaption(label); k->setVividArc(true);
      result=k.get();items.push_back(std::move(k));
    }
    auto& c=*items.back();
    c.setComponentID(paramSpec(id).stableId);
    if(key.isNotEmpty()) c.getProperties().set("u1FmHelp",ref(key));
    c.setExplicitFocusOrder(order);
    owners[idx(id)]=page; byId[idx(id)]=&c;
    addChildComponent(c); c.setVisible(sub==page);
    return result;
  }
  S title(int n) const {return n<=0?tabs.name(0):n>=36?tabs.name(2):tabs.name(1)+" "+pairName(n-1);}
  void show(int n) {select(n<=0?0:n>=36?2:1); if(n>0&&n<36)choose(slots[n-1]);}
  void reveal(P id) {
    select(owners[idx(id)]);
    for(int i=0;i<35;i++) if(depth(i)==id) choose(slots[i]);
  }
  void finish() {
    for(auto& c:items) {
      if(auto* k=dynamic_cast<ContinuousControl*>(c.get())) k->finishWavetableGesture();
      if(auto* s=dynamic_cast<SynapticTrack*>(c.get()))s->finishTurn();
    }
    details[selected]->finishWavetableGesture();
  }
  void close() {
    finish(); stream.select(ctx.proc.telemetry().observation,false);
    shown.rate=0; plot.view=-1; dirty=true; next=0;
  }
  void visibilityChanged() override {if(!isShowing())close();else refresh();}
  void background() {if(!isShowing() && stream.token)close();}
  void choose(int slot) {
    auto it=std::find(slots.begin(),slots.end(),slot);
    if(it==slots.end() || slot==slots[selected]) return;
    details[selected]->finishWavetableGesture();
    details[selected]->setVisible(false); repaint(cell[selected]);
    selected=int(it-slots.begin()); details[selected]->setVisible(sub==1);
    repaint(cell[selected]); repaint(top);
  }
  void select(int n) {
    if(n==sub || n<0 || n>2) return;
    close(); sub=n;
    tabs.setCurrent(n); views.setCurrent(view[n]); views.getProperties().set("crossView",n+1);
    for(auto& c:items) c->setVisible(owners[idx(asBound(c.get())->boundId())]==n);
    for(auto& c:cards)c->setVisible(n==2);
    for(auto& l:mirrors)l->setVisible(n==0);
    reset.setVisible(!n);
    details[selected]->setVisible(n==1);
    setTap(n==2?"X4: Telemetry.observation before GLOBAL":"X2: DEMO, reference note");
    resized();refresh();repaint();
  }

  float scale() const {
    auto* peer=getPeer();
    return juce::Component::getApproximateScaleFactorForComponent(this)*(peer?float(peer->getPlatformScaleFactor()):1.f);
  }
  R graph() const {return wave.reduced(15,12).withTrimmedTop(28);}
  void project() {
    plot.view=-1;
    if(sub!=2) plot.update(demo.before,demo.after,view[sub],graph().getHeight(),demo.rate,220,1);
    else plot.update(shown.cards[0],shown.output,view[2],graph().getHeight(),shown.rate,shown.hz,1);
  }
  void observe() {
    auto& t=ctx.proc.telemetry();
    const bool live=sub==2 && DisplayPrefs::reactive();
    stream.select(t.observation,live);
    if(!live) {
      if(shown.rate>0) {shown.rate=0;plot.view=-1;repaint();}
      return;
    }
    const auto now=juce::Time::getMillisecondCounterHiRes();
    // Drain every refresh, even between two visible frames.
    Frame f;
    int flags=state.params.choice(P::CrossAudioMode)|(state.params.choice(P::CrossAmDir)<<2);
    if(!stream.read(t.observation,flags,ctx.watch.live()?t.noteHz.load():0.f,f))return;
    if(now<next) return;
    next=now+100.;
    const float factor=scale();
    if(plot.update(f.cards[0],f.output,view[2],graph().getHeight(),f.rate,f.hz,factor))repaint(wave);
    auto changed=[&](Samples& old,const Samples& values,int height) {
      for(int i=0;i<512;i++) if(shown.rate<=0 || std::abs(std::clamp(old[i],-1.f,1.f)-std::clamp(values[i],-1.f,1.f))*.46f*height*factor>=1) {
        old=values;return true;
      }
      return false;
    };
    if(changed(shown.wt,f.wt,inputs[0].getHeight()))repaint(inputs[0]);
    if(changed(shown.fm,f.fm,inputs[1].getHeight()))repaint(inputs[1]);
    for(int k=0;k<4;k++)if(changed(shown.cards[k],f.cards[k],cards[k]->getHeight()-77))cards[k]->repaint();
    shown.rate=f.rate;shown.hz=f.hz;shown.output=f.output;
  }
  void refresh() {
    if(!isShowing()) return;
    auto& proc=ctx.proc;
    const auto p=proc.parameters().values();
    if(dirty || !(p==state.params) || proc.currentRoutes()!=state.routes || proc.currentBank()!=state.bank ||
       !(proc.currentMod()==state.mod) || proc.lfoCurves()!=state.lfoCurves || proc.quality()!=state.instance.quality) {
      dirty=false; state=proc.snapshotState(); useful=computeRandomContext(state);
      if(sub!=2) {
        const auto bank=resolveBank(state.bank);
        bankName=bank?S(bank->name()):S::fromUTF8("—");
        ready=demo.render(state,!sub,bank);
        project();
      } else {
        const int mode=state.params.choice(P::CrossAudioMode);
        for(int i=0;i<4;i++)cards[i]->setToggleState(i==mode,juce::dontSendNotification);
        control(P::CrossAmDir)->getProperties().set("u1Dotted",mode!=3);
        shown.rate=0; plot.view=-1;
      }
      repaint();
    }
    if(!sub) for(int i=0;i<4;i++) {
      auto* k=static_cast<ContinuousControl*>(control(send(i)));
      mirrors[i]->setToggleState(k->routeLeverOn(),juce::dontSendNotification);
      mirrors[i]->setEnabled(k->routeLeverAvailable());
    }
    observe();
  }
  static int required(int w) {return w<1330?1515:775;}
  void resized() override {
    if(getWidth()<600 || getHeight()<500)return;
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(30)); r.removeFromTop(7); r.removeFromBottom(4);
    if(getWidth()<1330) {
      left=r.removeFromTop((r.getHeight()-6)/2);
      r.removeFromTop(6);right=r;
    } else {
      left=r.removeFromLeft((r.getWidth()-6)*700/1414);
      r.removeFromLeft(6);right=r;
    }
    map=left.reduced(std::min(32,(left.getWidth()-584)/2),0).withTrimmedTop(sub?48:160).withTrimmedBottom(14);
    wave=right.reduced(14,0).withTrimmedTop(48).withTrimmedBottom(382);
    views.setBounds(wave.getX()+164,wave.getY()+3,std::min(300,wave.getWidth()-382),29);
    top=wave.withY(wave.getBottom()+8).withHeight(sub?212:308);
    extra=top.translated(0,220).withHeight(88);
    auto put=[&](P id,R b){control(id)->setBounds(b);};
    if(!sub) {
      auto header=left.reduced(16,0).withTrimmedTop(48).withHeight(104);
      int x=header.getX(), y=header.getY();
      put(P::CrossMaster,{x+18,y+21,92,81}); put(P::CrossDir,{x+128,y+19,138,76});
      reset.setBounds(header.getRight()-156,y+46,144,30);
      put(P::CrossFwd,{top.getX()+8,top.getY()+56,125,155});
      int stride=(top.getWidth()-141)/4;
      for(int i=0;i<4;i++) {
        nodes[i]={map.getRight()-154,map.getY()+map.getHeight()*(12+25*i)/100,118,58};
        mirrors[i]->setBounds(map.getCentreX()-9,map.getCentreY()-102+70*i,22,34);
        put(send(i),{top.getX()+136+i*stride,top.getY()+82,stride-3,130});
      }
    } else if(sub==1) {
      int stride=(map.getWidth()-111)/7;
      int h=(map.getHeight()-105)/5;
      for(int i=0;i<35;i++) {
        cell[i]={map.getX()+95+stride*(i%7),map.getY()+91+h*(i/7),stride-6,h-6};
        put(depth(i),cell[i].withSizeKeepingCentre(cell[i].getWidth()-4,100));
      }
      bottom=top;top=bottom.removeFromLeft((bottom.getWidth()-8)/2);bottom.removeFromLeft(8);
      for(auto& k:details) k->setBounds(top.getCentreX()-85,top.getY()+47,170,137);
      put(P::CrossRev,{bottom.getX()+6,bottom.getY()+46,114,142});
      put(P::CrossWtFreqMode,{bottom.getX()+120,bottom.getY()+51,bottom.getWidth()-125,82});
      int width=(extra.getWidth()-252)/4;
      for(int i=0;i<4;i++)put(weight(i),{extra.getX()+98+i*width,extra.getY()+4,width-4,80});
      put(P::CrossBusMode,{extra.getRight()-151,extra.getY()+7,142,73});
    } else {
      for(int i=0;i<2;i++)inputs[i]={map.getX()+32+i*(map.getWidth()/2),map.getY()+72,map.getWidth()/2-64,58};
      int w=(map.getWidth()-52)/2,h=(map.getHeight()-262)/2;
      for(int i=0;i<4;i++)cards[i]->setBounds(map.getX()+20+(i%2)*(w+12),map.getY()+164+(i/2)*(h+12),w,h);
      put(P::CrossAudioMode,{top.getX()+22,top.getY()+53,147,98});
      put(P::CrossAudioAmount,{top.getCentreX()-80,top.getY()+31,160,169});
      put(P::CrossAmDir,{top.getRight()-198,top.getY()+62,148,78});
    }
    project();
  }
  bool effective(P id) const {
    if(!useful.active(id))return false;
    if(state.params[id]!=0)return true;
    for(size_t i=0;i<state.mod.routes.size();i++) if(state.mod.routes[i].dest==id && useful.modRoutes[i])return true;
    return false;
  }
  bool helpAt(juce::Point<int> local,help::Lang lang,help::Spot& s) const override {
    if(!left.contains(local)&&!right.contains(local))return false;
    S key;
    if(wave.contains(local))key=sub==2?"output":"demo";
    else if(!sub)key=map.contains(local)?"map":"forward";
    else if(sub==1) key=extra.contains(local)?"bus":map.contains(local)?"cell":top.contains(local)?"selected":"reverse";
    else key=extra.contains(local)?"place":map.contains(local)?"cards":"amount";
    if(sub<2)for(int i=0;i<4;i++){
      const bool overOp=!sub ? nodes[i].contains(local) ||
        control(send(i))->getBounds().translated(0,-46).withHeight(40).contains(local) :
        R(map.getX()+14,cell[7*i].getCentreY()-15,65,30).contains(local) ||
        (selected/7==i&&top.contains(local));
      if(overOp&&role(i)=="no effect"){
        s.states.add(help::line("fm.unused",lang));
        s.states.add(help::line("fm.hear",lang));
        break;
      }
    }
    s.ref=ref(key);return true;
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if(sub==1 && e.mods.isLeftButtonDown())
      for(int i=0;i<35;i++) if(cell[i].contains(e.getPosition()))choose(slots[i]);
  }
  void drawWave(G& g) {
    box(g,wave,glass,silver);
    const auto tint=sub==2?day::violet:sub?day::cyan:day::orange;
    auto header=wave.reduced(9,5).withHeight(24);
    wtpage::text(g,header.removeFromLeft(110),!sub?"FM WAVE":sub==1?S::fromUTF8("WAVE › HARMONICS"):S::fromUTF8("CROSS › OUTPUT"),9,light,true);
    if(sub!=2) {
      auto badge=header.removeFromLeft(39).reduced(0,4);
      box(g,badge,gold,gold,3);wtpage::text(g,badge,"DEMO",9,ink,true,true);
    }
    if(sub==2)wtpage::text(g,header.removeFromRight(32),"EFF",9,tint,true,true);
    wtpage::text(g,header.removeFromRight(78),sub==2?modes[state.params.choice(P::CrossAudioMode)]:"WITH CROSS",9,tint,true,true);
    wtpage::text(g,header.removeFromRight(93),sub==2?"PLAIN MIX":"WITHOUT CROSS",9,silver,true,true);
    auto area=graph();
    g.setColour(silver.withAlpha(.17f));
    for(int i=1;i<8;i++)g.drawHorizontalLine(area.getY()+area.getHeight()*i/8,area.getX(),area.getRight());
    plot.paint(g,area,tint);
  }
  void paint(G& g) override {
    auto plate=[&](R b,const S& title,const S& subtitle) {
      box(g,b,paper,silver,8);
      g.setColour(day::violet);g.fillRoundedRectangle(b.getX()+12.f,b.getY()+12.f,4,16,2);
      int w=title.length()*10+12;
      wtpage::text(g,{b.getX()+24,b.getY()+5,w,30},title,14,ink,true);
      wtpage::text(g,{b.getX()+24+w,b.getY()+5,b.getWidth()-32-w,30},subtitle,10,muted);
    };
    plate(left,!sub?S::fromUTF8("WT → FM"):sub==1?S::fromUTF8("FM → WT"):"AUDIO",
          !sub?"the wavetable transforms the FM":sub==1?"the FM transforms the wavetable":"how the table and the FM are mixed");
    plate(right,"WAVE",!sub?"what the table does to the FM":sub==1?"what the FM does to the table":"what goes to the global chain");
    drawWave(g);
    box(g,map,glass,silver,9);
    wtpage::text(g,map.reduced(16,8).withHeight(20),!sub?"THE TABLE TRANSFORMS THE FM":sub==1?"THE FM TRANSFORMS THE TABLE":"MIXING THE TWO CHAINS",11,light,true);
    badges(g,map);
    box(g,top,light,silver);
    if(sub)box(g,extra,light,silver);
    if(!sub)forward(g);
    else if(sub==1)reverse(g);
    else audio(g);
  }

  S role(int i) const {
    if(useful.active(fmpage::panIds[i]))return "heard";
    for(int j=0;j<4;j++) if(effective(routeSlotInfo(routeSlot(i+1,j+1)).depthParam)) return "transforms "+source(j);
    return useful.active(fmpage::tunes[i])?S():S("no effect");
  }
  void forward(G& g) {
    auto band=left.reduced(16,0).withTrimmedTop(48).withHeight(104);
    box(g,band,light,silver);
    wtpage::text(g,band.reduced(12,4).withHeight(16),"CROSS MODULATION",11,ink,true);
    int dir=state.params.choice(P::CrossDir);
    wtpage::text(g,band.withTrimmedLeft(263).withTrimmedRight(158),S::fromUTF8(dir==2?"WT  ←  FM":dir?"WT  →  FM":"WT  ⇄  FM"),15,ink,true,true);
    auto tableBox=R(map.getX()+33,map.getCentreY()-42,150,104);
    box(g,tableBox,ink,day::cyan);
    wtpage::text(g,tableBox.reduced(5,6).withHeight(16),"WT",11,day::cyan,true,true);
    if(ready)curve(g,tableBox.reduced(12,26),demo.wt,day::cyan);
    wtpage::text(g,tableBox.reduced(4).withTrimmedTop(77),bankName,10,light,false,true);
    wtpage::text(g,top.reduced(14,9).withHeight(18),S::fromUTF8("WT → FM AMOUNT"),12,ink,true);
    for(int i=0;i<4;i++) {
      auto id=send(i);
      auto node=nodes[i];
      auto lever=mirrors[i]->getBounds();
      bool active=effective(id);
      float thickness=1.5f+4*std::abs(state.params[id])/8.f;
      auto colour=active?day::violet:silver;
      float from=tableBox.getRight(),y1=tableBox.getCentreY()+(i-1.5f)*14,y2=lever.getCentreY(),end=node.getX()-6;
      juce::Path p;
      p.startNewSubPath(from,y1);
      p.cubicTo(from+58,y1,lever.getX()-54,y2,lever.getX(),y2);
      p.startNewSubPath(lever.getRight(),y2);
      p.cubicTo(lever.getRight()+70,y2,end-56,node.getCentreY(),end,node.getCentreY());
      g.setColour(colour);
      if(active) g.strokePath(p,juce::PathStrokeType(thickness));
      else {
        const float pattern[]={4,4};juce::Path dotted;
        juce::PathStrokeType(1.6f).createDashedStroke(dotted,p,pattern,2);g.fillPath(dotted);
      }
      g.drawArrow({end-9,float(node.getCentreY()),end+5,float(node.getCentreY())},1.6f,8,7);
      auto* knob=static_cast<ContinuousControl*>(control(id));
      auto chip=R(lever.getRight()+7,lever.getCentreY()-10,60,20);
      box(g,chip,ink,colour,4);wtpage::text(g,chip,knob->valueText(),10,light,true,true);
      box(g,node,ink,day::orange);
      wtpage::text(g,node.withHeight(20),source(i),12,day::orange,true,true);
      auto tune=state.params.choice(fmpage::tunes[i])?fmpage::op(i,P::Op1Fixed):fmpage::ratios[i];
      wtpage::text(g,node.withTrimmedTop(19).withHeight(18),displayValue(tune,state.params[tune]),11,light,false,true);
      wtpage::text(g,node.withTrimmedTop(37),role(i),10,silver,false,true);
      auto header=knob->getBounds().translated(0,-46).withHeight(40);
      wtpage::text(g,header.withHeight(20),source(i),13,ink,true,true);
      wtpage::text(g,header.withTrimmedTop(20),role(i),10,muted,false,true);
      if(!active)dash(g,knob->getBounds(),muted);
    }
    wtpage::text(g,top.reduced(14).withTrimmedTop(223).withHeight(20),"Lever open: the link acts. Lever closed: OFF, value kept in memory.",11,muted,false,true);
    wtpage::text(g,top.reduced(14).withTrimmedTop(249).withHeight(20),"DIR on REVERSE: this whole direction turns dotted.",11,muted,false,true);
  }
  void reverse(G& g) {
    wtpage::text(g,map.withTrimmedTop(30).withHeight(18),S::fromUTF8("TARGET IN THE TABLE →"),10,silver,true,true);
    for(int i=0;i<35;i++) {
      auto r=cell[i];
      if(i<7) {
        wtpage::text(g,r.translated(0,-43).withHeight(21),i?targets[i]:"WT (audio)",10,day::cyan,true,true);
        if(i==1)wtpage::text(g,r.translated(0,-22).withHeight(18),juce::StringArray{"LIN FM","TZFM","EXP FM"}[state.params.choice(P::CrossWtFreqMode)],10,light,false,true);
      }
      if(!(i%7)) {
        auto label=R(map.getX()+14,r.getCentreY()-15,65,30);
        box(g,label,ink,i==28?day::violet:day::orange);
        wtpage::text(g,label,source(i/7),12,i==28?day::violet:day::orange,true,true);
      }
      box(g,r,i==selected?light:paper,i==selected?day::violet:muted,6);
      if(!effective(depth(i)))dash(g,r.reduced(2),muted);
      if(i==selected){g.setColour(day::violet);g.drawRoundedRectangle(r.toFloat().expanded(1),7,2);}
    }
    box(g,bottom,light,silver);
    wtpage::text(g,top.reduced(12,7).withHeight(16),"SELECTED LINK",11,ink,true);
    wtpage::text(g,top.withTrimmedTop(24).withHeight(19),pairName(selected),14,ink,true,true);
    auto status=details[selected]->routeLeverOn()?"Lever open: "+source(selected/7)+" transforms the sound of the table":S("OFF");
    wtpage::text(g,top.withTrimmedTop(185).withHeight(20),status,10,muted,false,true);
    wtpage::text(g,bottom.reduced(12,7).withHeight(17),S::fromUTF8("FM → WT AMOUNT"),11,ink,true);
    wtpage::text(g,control(P::CrossWtFreqMode)->getBounds().translated(0,89).withHeight(17),"for the FREQ column",10,muted,false,true);
    wtpage::text(g,extra.reduced(6,0).withWidth(86),"OPERATOR BUS",10,ink,true,true);
  }
  void audio(G& g) {
    const int mode=state.params.choice(P::CrossAudioMode);
    for(int i=0;i<2;i++) {
      auto b=inputs[i];auto c=i?day::orange:day::cyan;
      wtpage::text(g,b.translated(0,-24).withHeight(19),i?"FM CHAIN":"WT CHAIN",11,c,true,true);
      if(shown.rate>0)curve(g,b,i?shown.fm:shown.wt,c);
      g.setColour(silver);
      g.drawArrow({float(b.getCentreX()),float(b.getBottom()+2),float(b.getCentreX()),float(b.getBottom()+26)},1,7,6);
    }
    g.setColour(day::violet);
    g.drawArrow({float(map.getCentreX()),float(map.getBottom()-82),float(map.getCentreX()),float(map.getBottom()-53)},2,9,8);
    wtpage::text(g,map.withTop(map.getBottom()-49).withHeight(25),"TO THE GLOBAL CHAIN",11,light,true,true);
    wtpage::text(g,top.reduced(14,9).withHeight(17),"MIXING",12,ink,true);
    wtpage::text(g,control(P::CrossAmDir)->getBounds().translated(0,84).withHeight(17),"AM only",10,muted,false,true);
    if(!mode)dash(g,control(P::CrossAudioAmount)->getBounds(),muted);
    if(mode!=3)dash(g,control(P::CrossAmDir)->getBounds(),muted);
    wtpage::text(g,extra.reduced(12,7).withHeight(17),"PLACE IN THE SIGNAL",11,ink,true);
    auto row=extra.reduced(14,0).withTrimmedTop(33).withHeight(37);
    int w=(row.getWidth()-72)/3;
    for(int i=0;i<3;i++) {
      auto b=row.removeFromLeft(w);
      box(g,b,ink,i==1?day::violet:silver);
      wtpage::text(g,b,!i?S("WT CHAIN + FM CHAIN"):i==1?nomenclatureText("sound.cross.section.audio",nomen::kTitle,"CROSS AUDIO")+S::fromUTF8(" · ")+modes[mode]:S("GLOBAL CHAIN"),11,light,true,true);
      if(i<2)wtpage::text(g,row.removeFromLeft(36),S::fromUTF8("→"),18,ink,true,true);
    }
  }
};
} // namespace crosspage
