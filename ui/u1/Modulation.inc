// A6. One native clock and one observation request for the visible source.
namespace modpage {
struct History {
  struct Sample {uint64_t date; float a,b;};
  static constexpr size_t capacity=8192;
  std::vector<Sample> samples=std::vector<Sample>(capacity);
  std::array<ObservationEvent,1024> events{};
  ObservationHeader last{};
  uint64_t token=0,start=0,end=0;
  size_t used=0,draws=0;
  int selected=-1;
  bool anchored=false;
  void clear(){last={};used=draws=start=end=0;anchored=false;}
  void select(ObservationChannel& q,int n) {
    const int profile=n<5?0:n<9?n+3:n<11?12:14;
    if(n==selected && (!token || token==q.command()))return;
    if(profile && int(token&255)==profile && token==q.command()) {
      // New selection on a shared profile: discard pre-selection packets.
      for(int k=0;k<256 && q.front();++k)q.pop();
    }else if(profile || (token && q.command()==token))q.request(profile);
    token=profile?q.command():0;
    selected=n;clear();
  }
  void read(ObservationChannel& q) {
    if(!token || q.command()!=token)return;
    for(int k=0;k<256;k++) {
      auto* packet=q.front();if(!packet)break;
      const auto h=packet->header;
      if(h.command!=token || h.profile!=(token&255) || h.rate<=0 || !h.count) {
        clear();q.pop();continue;
      }
      const bool lfo=selected<9;
      const bool trigger=lfo && (h.flags&6);
      const bool contiguous=last.count && h.sequence==last.sequence+1 && h.date==last.date+last.count &&
          h.rate==last.rate && h.lost==last.lost && h.layout.delay==last.layout.delay;
      // A one-sample trigger is always followed by a generation change when its flag clears.
      // Keep only its time origin, never join values across a generation boundary.
      if(!contiguous || trigger || h.generation!=last.generation){
        const bool keepOrigin=contiguous && anchored && lfo && h.generation==last.generation+1 &&
                              last.flags!=h.flags && !trigger;
        const auto origin=start;
        clear();start=keepOrigin?origin:h.date;anchored=trigger || keepOrigin;
      }
      last=h;
      const int channel=selected<9?0:selected<11?selected-9:selected==11?6:(selected-12)*2;
      const auto stride=uint64_t(std::ceil(h.rate/1200.));
      if(!lfo)for(int j=0;j<h.flags && j<4;++j)events[draws++%events.size()]=packet->events[j];
      for(int i=0;i<h.count;i++) {
        const auto date=h.date+i;
        const auto& d=packet->data[i];
        // Keep real renewals, including the first sample following a HOLD transition.
        const bool step=selected==9 && used && samples[(used-1)%capacity].a!=float(d[0]);
        if(used && (date-start)%stride && !step)continue;
        samples[used++%capacity]={date,float(d[channel]),float(d[channel==1?0:channel+1])};
      }
      end=h.date+h.count-1;
      q.pop();
    }
  }
  template<class F> void visit(F f)const {
    if(!used)return;
    const auto span=last.rate*4.;
    const bool origin=anchored && end-start<=span;
    for(auto j=used-std::min(used,capacity);j<used;j++) {
      const auto& s=samples[j%capacity];
      if(end-s.date>span)continue;
      f(float(origin?(s.date-start)/span:1.-(end-s.date)/span),s);
    }
  }
};
inline ModSource source(int n){return ModSource(n<12?int(ModSource::EnvAmp)+n:int(ModSource::Follower1)+n-12);}
inline int links(int n,const ModMatrixState& m,ParamId& target){
  int count=0;
  for(const auto& r:m.routes)if(r.source==source(n)||r.via==source(n)){count++;target=r.dest;}
  return count;
}
#ifndef SBD_U1_MOD_READERS_ONLY
using namespace wtpage;
inline juce::String destination(int n,const ModMatrixState& m){
  if(n==0)return juce::String::fromUTF8("→ VOLUME · HARD-WIRED");
  P target=P::Count;const auto count=links(n,m,target);
  if(count==0)return "NO LINK";
  if(count>1)return juce::String(count)+" LINKS";
  return juce::String::fromUTF8("→ ")+juce::String(shortLabel(target)).toUpperCase();
}
using C=juce::Colour;
constexpr const char* names[]={"AMP","ENV 1","ENV 2","ENV 3","ENV 4","LFO1","LFO2","LFO3","LFO4",
                               "RANDOM HOLD","RANDOM SMOOTH","CHAOS","FOLLOWER WT","FOLLOWER FM","FOLLOWER GLOBAL"};
const C blue(0xff84bbff);
inline S ref(const S& key){return "ui.u1.mod."+key;}
inline int family(int n){return n<5?0:n<9?1:2;}
inline P lfo(int n,P first){return P(idx(first)+(idx(P::Lfo2Shape)-idx(P::Lfo1Shape))*n);}
inline R cell(R area,int i,int count,int gap=3) {
  const int a=i*area.getWidth()/count,b=(i+1)*area.getWidth()/count;
  return R(area.getX()+a,area.getY(),b-a,area.getHeight()).reduced(gap,0);
}
template<class F> void line(G& g,R r,int count,C colour,F f,float thickness=1.6f) {
  juce::Path p;
  for(int j=0;j<=count;j++) {
    const float t=float(j)/count,x=r.getX()+r.getWidth()*t,y=r.getBottom()-r.getHeight()*f(t,j);
    if(!j)p.startNewSubPath(x,y);else p.lineTo(x,y);
  }
  g.setColour(colour);g.strokePath(p,juce::PathStrokeType(thickness));
}
inline void cycle(G& g,R r,int kind,const CurvePoints& points,C col) {
  LfoCurve curve;curve.n=points.n;curve.x=points.x;curve.y=points.y;
  line(g,r,128,col,[&](float t,int){return .5f+.45f*float(kind==7?curve.eval(t):LfoScreen::shapeValue(kind,t));});
}
struct Palette final : SynapticTrack {
  int number;
  explicit Palette(UiContext& c,int k):SynapticTrack(c,lfo(k,P::Lfo1Shape)),number(k){
    setCaption("SHAPE");help::tag(*this,ref("lfo.shapes"),help::Gest::Action);
  }
  R area(int n)const{
    auto r=getLocalBounds();
    auto top=r.removeFromTop(r.getHeight()/2);
    return cell(n<4?top:r,n%4,4).reduced(1,4);
  }
  void paint(G& g)override {
    const auto labels=optionsShown();
    for(int n=0;n<8;n++){
      const bool on=int(shownBase())==n;
      const auto r=area(n);
      box(g,r,on?C(0xff404f63):ink,on?blue:muted);
      if(on && hasKeyboardFocus(true))dash(g,r.reduced(2),light);
      text(g,r.reduced(8,0).withHeight(21),labels[n],11,light,true);
      cycle(g,r.reduced(8,6).withTrimmedTop(16),n,ctx_.proc.lfoCurves()[number],on?blue:silver);
    }
  }
  bool textFits()const override {
    const auto labels=optionsShown();
    for(int i=0;i<8;i++)if(juce::GlyphArrangement::getStringWidth(day::painter().font(11,day::Face::bold,0),labels[i])>area(i).getWidth()-16)return false;
    return true;
  }
  void mouseDown(const juce::MouseEvent& e)override{
    if(!e.mods.isLeftButtonDown())return;
    for(int i=0;i<8;i++)if(area(i).contains(e.getPosition())){grabKeyboardFocus();userSet(float(i));return;}
  }
};
struct Tile final : juce::Button {
  std::function<void(G&,R)> draw;
  explicit Tile(const S& s):juce::Button(s){setTitle(s);setWantsKeyboardFocus(true);}
  void paintButton(G& g,bool,bool)override{draw(g,getLocalBounds());}
};
struct Page final : juce::Component,help::Provider {
  UiContext& ctx;
  LocalTabs tabs{false}, views{true};
  std::array<std::unique_ptr<Tile>,15> tiles;
  std::array<std::unique_ptr<TimeEnvelopeEditor>,5> env;
  std::array<std::unique_ptr<LfoScreen>,4> screens;
  std::array<Group,10> controls;
  std::array<S,15> labels;
  std::array<int,3> saved{0,5,11};
  int selected=-1,view=0;
  R left,right,editor,screen,settings,extra,graph,legend,loop;
  R grips[2];
  History history;
  std::unique_ptr<ParamLink> drag;
  float origin=0;
  double next=0;
  std::array<std::vector<juce::Point<int>>,2> paths;
  std::array<std::vector<float>,5> contours;
  std::array<CurvePoints,4> curves;
  int shape[4]={-1,-1,-1,-1};
  struct Watch final : juce::ComponentMovementWatcher {
    Page& page;
    explicit Watch(Page& p):juce::ComponentMovementWatcher(&p),page(p){}
    void componentVisibilityChanged() override {page.visibilityChanged();}
    void componentPeerChanged() override {}
    void componentMovedOrResized(bool,bool) override {}
  } watcher{*this};
  explicit Page(UiContext& c):ctx(c) {
    setComponentID("u1.mod");
    tabs.setComponentID("u1.mod.tabs");tabs.setTitle("MODULATION pages");
    tabs.setTabs({nomenclatureText("sound.mod.env",nomen::kTitle,"ENVELOPES"),"LFO","RANDOM & FOLLOWERS"});
    tabs.onChange=[this](int n){show(saved[n]);};
    tabs.setExplicitFocusOrder(1);addAndMakeVisible(tabs);
    views.setComponentID("u1.mod.views");
    views.onChange=[this](int n){view=n;repaint(screen);};
    addChildComponent(views);
    for(int i=0;i<15;i++) {
      auto& t=tiles[i];t=std::make_unique<Tile>(names[i]);
      t->setComponentID("u1.mod.tile."+S(i));t->setExplicitFocusOrder(2+i);
      t->onClick=[this,i]{show(i);};
      t->draw=[this,i](G& g,R r){paintTile(g,r,i);};
      help::tag(*t,ref(i<5?"env.tiles":i<9?"lfo.tiles":"random.tiles"),help::Gest::Action);
      addChildComponent(*t);
    }
    for(int i=0;i<5;i++){
      auto& e=env[i];e=std::make_unique<TimeEnvelopeEditor>(ctx);e->getProperties().set("u1Envelope",true);e->setEnvelope(i);
      static const char* keys[]={"amp","wt","fm","aux1","aux2"};
      help::tag(*e,"ui.sd.env_screen."+S(keys[i]),help::Gest::EnvScreen);
      for(auto* ch:e->getChildren())if(auto* b=dynamic_cast<juce::Button*>(ch)){
        if(b->getTitle()=="Fit envelope once")b->setButtonText("SHOW ALL");
        help::tag(*b,ref("env.zoom"),help::Gest::Action);
      }
      addChildComponent(*e);
      const auto ps=EnvelopeEditor::paramsOf(i);
      const char* caps[]={"DLY","ATK","HOLD","DEC","SUS","REL"};
      for(int k=0;k<6;k++)add(i,ps[k],caps[k]);
      const auto at=[i](P p){return P(idx(p)+(idx(P::EnvFmDelay)-idx(P::EnvWtDelay))*(i-1));};
      const auto tr=[i](P p){return P(idx(p)+(idx(P::EnvFmTrigger)-idx(P::EnvWtTrigger))*(i-1));};
      if(!i)add(i,P::AmpVelocity,"VEL");
      add(i,i?at(P::EnvWtCurve):P::AmpCurve,"CURVE");
      add(i,i?tr(P::EnvWtTrigger):P::AmpTrigger,"TRIG");
      if(i)add(i,at(P::EnvWtLoop),"LOOP");
      add(i,i?tr(P::EnvWtSync):P::AmpSync,"SYNC");
    }
    for(int k=0;k<4;k++){
      auto& e=screens[k];e=std::make_unique<LfoScreen>(ctx,k);
      help::tag(*e,"ui.sd.lfo_screen."+S(k+1),help::Gest::LfoScreen);
      addChildComponent(*e);
      add(k+5,lfo(k,P::Lfo1Shape),"SHAPE");
      add(k+5,lfo(k,P::Lfo1Rate),"RATE",true);
      add(k+5,lfo(k,P::Lfo1Sync),"SYNC");
      add(k+5,lfo(k,P::Lfo1Div),"DIV");
      add(k+5,lfo(k,P::Lfo1Phase),"PHASE");
      add(k+5,lfo(k,P::Lfo1Retrig),"RETRIG");
      const char* opts[]={"DELAY","RISE","SMOOTH","ONE SHOT"};
      for(int j=0;j<4;j++)add(k+5,P(idx(P::Lfo1Delay)+4*k+j),opts[j]);
    }
    add(9,P::RndHoldRate,"S&H RATE",true);
    add(9,P::RndSmoothRate,"SMOOTH",true);
    add(9,P::ChaosRate,"RATE",true);
    for(auto id:{P::Fol1Attack,P::Fol1Release,P::Fol2Attack,P::Fol2Release,P::Fol3Attack,P::Fol3Release})
      add(9,id,controls[9].size()%2?"ATK":"REL");
    show(0);
  }
  void add(int i,P id,const S& label,bool large=false) {
    auto& group=controls[i];
    const auto type=paramSpec(id).type;
    if(label=="SHAPE")group.push_back(std::make_unique<Palette>(ctx,i-5));
    else if(type==ParamType::Choice || type==ParamType::Bool) {
      auto t=std::make_unique<SynapticTrack>(ctx,id);
      t->getProperties().set("u1Process",true);t->getProperties().set("processInk",int(blue.getARGB()));
      t->wavetableStyle(label,label=="DIV");
      group.push_back(std::move(t));
    } else {
      auto t=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
      t->getProperties().set("u1Moog",true);
      if(!large)t->getProperties().set("u1FmMicro",true);
      t->setCaption(label);t->setVividArc(true);
      group.push_back(std::move(t));
    }
    auto& c=*group.back();c.setComponentID(paramSpec(id).stableId);
    c.setExplicitFocusOrder(30+int(group.size()));addChildComponent(c);
  }
  ~Page()override{close();}
  void finish(){
    if(drag){drag->end();drag.reset();}
    for(auto& e:env)if(e)e->closeGesture();
    for(auto* c:getChildren()) {
      if(auto* t=dynamic_cast<SynapticTrack*>(c))t->finishTurn();
      if(auto* b=dynamic_cast<ContinuousControl*>(c))b->finishWavetableGesture();
    }
  }
  void close(){
    finish();history.select(ctx.proc.telemetry().observation,-1);
    paths={};next=0;
    for(auto& mini:previews)mini.clear();
  }
  void visibilityChanged()override{if(!isShowing())close();else if(selected>=0)refresh();}
  S title(int n)const{return names[juce::jlimit(0,14,n)];}
  juce::Component* control(P id,bool reveal=false) {
    for(int i=0;i<10;i++)for(int j=0;j<int(controls[i].size());++j){
      auto& c=controls[i][j];
      if(dynamic_cast<BoundControl*>(c.get())->boundId()!=id)continue;
      if(reveal)show(i!=9?i:j<3?9+j:12+(j-3)/2);
      return c.get();
    }
    return nullptr;
  }
  void show(int n){
    if(n==selected || n<0 || n>=15)return;
    finish();paths={};next=0;
    selected=n;
    const int page=family(n);
    saved[page]=n;tabs.setCurrent(page);views.setVisible(page==0);
    for(int i=0;i<15;i++){
      tiles[i]->setVisible(family(i)==page);tiles[i]->setToggleState(i==n,juce::dontSendNotification);
      if(i<5)env[i]->setVisible(i==n);
      else if(i<9)screens[i-5]->setVisible(i==n);
      if(i<10)for(auto& c:controls[i])c->setVisible(i==std::min(n,9));
    }
    envelope.clear();
    resized();refresh();repaint();
  }
  static int required(int w){return w<1330?1500:774;}
  void resized()override {
    if(selected<0 || getWidth()<300)return;
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(32));r.removeFromTop(8);
    if(getWidth()>=1330){left=r.removeFromLeft((r.getWidth()-10)/2);r.removeFromLeft(10);}
    else {left=r.removeFromTop(720);r.removeFromTop(10);}
    right=r;
    auto a=left.reduced(20,14).withTrimmedTop(31);
    auto b=right.reduced(14,14).withTrimmedTop(31);
    screen=b.removeFromTop(300);
    graph=screen.reduced(16,12).withTrimmedTop(38).withTrimmedBottom(19);
    legend=screen.withTrimmedRight(51).removeFromTop(35).removeFromRight(112);
    views.setBounds(screen.withSizeKeepingCentre(264,28).withY(screen.getY()+5).translated(-18,0));
    b.removeFromTop(10);
    auto& group=controls[std::min(selected,9)];
    auto put=[&](int i,R area,int height=78){group[i]->setBounds(area.withSizeKeepingCentre(area.getWidth(),height));};
    if(selected<5){
      auto row=a.removeFromTop(82);
      for(int k=0;k<5;k++)tiles[k]->setBounds(cell(row,k,5));
      editor=a.withTrimmedTop(8);
      env[selected]->setBounds(editor.reduced(10,12).withTrimmedTop(15));
      settings=b.removeFromTop(214);extra=b.withTrimmedTop(8);
      auto inner=settings.reduced(8,6).withTrimmedTop(18);
      auto knobs=inner.removeFromTop(85);
      int count=selected?6:7;
      for(int k=0;k<count;k++)put(k,cell(knobs,k,count));
      for(int k=0;k<4;k++){
        auto slot=cell(inner,k,4);
        if(k==2 && !selected)loop=slot.reduced(6,5);
        else put(count++,slot,82);
      }
    }else if(selected<9){
      auto row=a.removeFromTop(74);
      for(int k=0;k<4;k++)tiles[5+k]->setBounds(cell(row,k,4));
      editor=a.withTrimmedTop(9);
      auto pane=editor.reduced(16,14).withTrimmedTop(15);
      screens[selected-5]->setBounds(pane.removeFromTop(pane.getHeight()/2));
      group[0]->setBounds(pane.withTrimmedTop(28));
      settings=b.removeFromTop(204);extra=b.withTrimmedTop(8);
      auto inner=settings.reduced(8,6).withTrimmedTop(18);
      auto rate=inner.removeFromLeft(155);
      put(1,rate,158);
      for(int i=0;i<4;i++)put(i+2,cell(inner,i,4),i==1?34:78);
      auto opts=extra.reduced(16,3).withTrimmedTop(18);
      for(int k=0;k<4;k++)put(k+6,cell(opts,k,4));
    }else{
      for(int i=0;i<2;i++){
        a.removeFromTop(21);auto row=a.removeFromTop(73);
        for(int k=0;k<3;k++)tiles[9+3*i+k]->setBounds(cell(row,k,3));
      }
      editor=a.withTrimmedTop(10);
      grips[0]=editor.reduced(18,10).removeFromBottom(30).removeFromLeft(90);
      grips[1]=grips[0].withX(editor.getRight()-108);
      settings=b.removeFromTop(178);extra=b.withTrimmedTop(8);
      for(int k=0;k<3;k++){
        put(k,cell(settings.reduced(8,0).withTrimmedTop(20),k,3),150);
        auto pair=cell(extra.reduced(6,4).withTrimmedTop(24),k,3);
        auto dials=pair.removeFromRight(136);
        for(int j=0;j<2;j++)put(3+2*k+j,cell(dials,j,2,1));
      }
    }
    next=0;
  }
  std::array<std::vector<float>,6> previews;
  std::array<float,16> harmonics{};
  std::vector<float> envelope;
  bool effective=false;
  void illustration(){
    // 32 whole cycles of a reference sine under the selected editor's contour.
    const auto& y=envelope;
    if(y.empty())return;
    constexpr int n=2048;
    std::array<std::complex<double>,n> data{};
    for(int j=0;j<n;j++)data[j]=y[j]*std::sin(juce::MathConstants<double>::twoPi*32*j/n);
    Fft fft(n);fft.transform(data.data(),false);
    for(int k=1;k<=16;k++)harmonics[k-1]=float(2.*std::abs(data[32*k])/n);
  }
  void refresh(){
    if(!isShowing() || selected<0)return;
    const auto& t=ctx.proc.telemetry();
    auto& q=ctx.proc.telemetry().observation;
    history.select(q,DisplayPrefs::reactive()?selected:-1);
    history.read(q);
    if(!ctx.watch.live() && history.used)history.clear();
    if(selected<5)env[selected]->tick();
    else if(selected<9)screens[selected-5]->tick();
    const double now=juce::Time::getMillisecondCounterHiRes();
    if(now<next)return;
    next=now+100.;
    const auto& m=ctx.mod;
    for(int i=0;i<15;i++)if(tiles[i]->isVisible()){
      auto s=destination(i,m);
      if(labels[i]!=s){
        labels[i]=s;tiles[i]->setDescription(s);tiles[i]->repaint();if(selected<5)repaint(extra);
      }
    }
    if(selected<5){
      for(int i=0;i<5;i++){
        auto v=env[i]->traceLevels(2048);
        if(contours[i]!=v){contours[i]=std::move(v);tiles[i]->repaint();}
      }
      const bool eff=env[selected]->effectiveShown();
      auto v=eff?env[selected]->effectiveTraceLevels(2048):contours[selected];
      bool changed=effective!=eff || v.size()!=envelope.size();
      for(size_t j=0;!changed && j<v.size();j++)
        changed=std::abs(v[j]-envelope[j])*.45f*graph.getHeight()>=1.f;
      if(changed){effective=eff;envelope=std::move(v);illustration();repaint(screen);}
      return;
    }
    if(selected<9){
      const auto cv=ctx.proc.lfoCurves();const auto v=ctx.proc.parameters().values();
      for(int i=0;i<4;i++){
        const int sh=v.choice(lfo(i,P::Lfo1Shape));
        if(sh!=shape[i] || !(curves[i]==cv[i])){
          shape[i]=sh;curves[i]=cv[i];screens[i]->setCurve(cv[i]);tiles[i+5]->repaint();controls[i+5][0]->repaint();
        }
      }
      const bool sync=v.flag(lfo(selected-5,P::Lfo1Sync));
      for(int k:{1,3}){
        auto& c=*controls[selected][k];
        const bool dim=k==1?sync:!sync;
        if(!c.getProperties().contains("u1Dotted") || bool(c.getProperties()["u1Dotted"])!=dim){
          c.getProperties().set("u1Dotted",dim);repaint(settings);
        }
      }
    }else if(ctx.watch.live() && DisplayPrefs::reactive()){
      for(int k=0;k<6;k++){
        auto& y=previews[k];
        const float value=float(t.sources[size_t(source(9+k))].load());
        if(y.empty() || std::abs(y.back()-value)*18>=1 || !std::all_of(y.begin(),y.end(),[&](float a){return a==y.back();})){
          if(y.size()>=40)y.erase(y.begin());
          y.push_back(value);tiles[k+9]->repaint();
        }
      }
    }
    using Point=juce::Point<int>;
    decltype(paths) updated;
    const auto area=large();
    float scale=1;
    if(selected>=12)history.visit([&](float,const History::Sample& s){scale=std::max({scale,std::abs(s.a),s.b});});
    const auto append=[](std::vector<Point>& points,float x,float y){
      Point p{juce::roundToInt(x),juce::roundToInt(y)};
      if(points.empty() || points.back()!=p)points.push_back(p);
    };
    if(ctx.watch.live())history.visit([&](float x,const History::Sample& s){
      float y=selected==11?juce::jlimit(-1.f,1.f,s.a/20):selected>=12?s.b/scale:s.a;
      append(updated[0],graph.getX()+graph.getWidth()*x,graph.getCentreY()-.47f*graph.getHeight()*y);
      if(selected<9)append(updated[1],graph.getX()+graph.getWidth()*x,graph.getCentreY()-.47f*graph.getHeight()*s.b);
      else if(selected==11)append(updated[1],area.getCentreX()+area.getWidth()*s.a/54,area.getBottom()-area.getHeight()*s.b/58);
      else if(selected>=12)append(updated[1],area.getX()+area.getWidth()*x,area.getCentreY()-.47f*area.getHeight()*s.a/scale);
    });
    if(paths!=updated){
      paths=std::move(updated);repaint(screen);
      if(selected>=9)repaint(editor);
    }
  }
  R large()const{return editor.reduced(24,16).withTrimmedTop(23).withTrimmedBottom(49);}
  void mouseDown(const juce::MouseEvent& e)override{
    if(selected<12 || !e.mods.isLeftButtonDown())return;
    for(int j=0;j<2;j++)if(grips[j].contains(e.getPosition())){
      auto id=dynamic_cast<BoundControl*>(controls[9][3+2*(selected-12)+j].get())->boundId();
      drag=std::make_unique<ParamLink>(ctx.proc,id,[]{});origin=drag->norm();drag->begin();
    }
  }
  void mouseDrag(const juce::MouseEvent& e)override{
    if(drag)drag->during(drag->fromNorm(origin-e.getDistanceFromDragStartY()/(e.mods.isShiftDown()?1600.f:160.f)));
  }
  void mouseUp(const juce::MouseEvent&)override{if(drag){drag->end();drag.reset();}}
  bool helpAt(juce::Point<int> p,help::Lang,help::Spot& s)const override{
    if(screen.contains(p))s.ref=selected<5?S("ui.u1.wt.illustration"):ref(selected<9?"lfo.motion":"random.output");
    else if(editor.contains(p))s.ref=ref(selected<5?"env.zoom":selected<9?"lfo.shapes":selected==11?"random.chaos":selected>=12?"random.follower":"random.motion");
    else if(extra.contains(p) && selected<5)s.ref=ref("env.destinations");
    else if(left.contains(p))s.ref=ref("links");
    else return false;
    return true;
  }
  void paintTile(G& g,R r,int i){
    const bool linked=labels[i]!="NO LINK";
    const bool on=selected==i;
    auto c=linked?(on?blue:light):silver;
    box(g,r,glass,on?blue:linked?muted:glass);
    if(!linked || tiles[i]->hasKeyboardFocus(true))dash(g,r.reduced(2),tiles[i]->hasKeyboardFocus(true)?gold:c);
    r.reduce(7,3);text(g,r.removeFromTop(17),names[i],11,c,true);
    auto footer=r.removeFromBottom(15);
    const auto w=juce::GlyphArrangement::getStringWidth(day::painter().font(10,day::Face::label,0),labels[i]);
    text(g,footer,labels[i],std::min(10.f,10.f*footer.getWidth()/std::max(1.f,w)),c);
    r.reduce(2,2);
    if(i<5){
      auto& y=contours[i];if(!y.empty())line(g,r,128,c,[&](float,int j){return y[j*16];});
    }else if(i<9)cycle(g,r,shape[i-5],curves[i-5],c);
    else {
      auto& y=previews[i-9];
      if(y.size()>1)line(g,r,int(y.size()-1),c,[&](float,int j){return .5f+.45f*juce::jlimit(-1.f,1.f,y[j]);});
    }
  }
  void paintPreview(G& g)const{
    const auto& y=envelope;if(y.empty())return;
    if(view==1){
      for(int k=0;k<16;k++){
        auto bar=cell(graph,k,16);
        g.setColour(blue);g.fillRect(bar.removeFromBottom(juce::roundToInt(graph.getHeight()*harmonics[k])));
      }
      return;
    }
    for(int j=view==2?7:0;j>=0;j--){
      auto b=view==2?graph.reduced(22,25).translated(3*j-10,23-j*6):graph;
      line(g,b,2048,light.withAlpha(j?.19f:.85f),[&](float t,int i){return .5f+.45f*y[i]*std::sin(t*juce::MathConstants<float>::twoPi*32);},1);
      line(g,b,2048,blue.withAlpha(j?.23f:1.f),[&](float,int i){return .5f+.45f*y[i];});
    }
  }
  void paintMotion(G& g,bool enlarged)const{
    const auto r=enlarged?large():graph;
    g.saveState();g.reduceClipRegion(r.expanded(2));
    g.setColour(muted);g.drawHorizontalLine(r.getCentreY(),r.getX(),r.getRight());
    if(paths[0].empty())text(g,r,DisplayPrefs::reactive()?"SIGNAL UNAVAILABLE":"OFF",12,silver,false,true);
    for(int k=1;k>=0;k--){
      if(k && enlarged!=(selected>=9))continue;
      if(!k && enlarged && selected==11)continue;
      const auto& path=paths[k];
      if(path.empty())continue;
      juce::Path p;Pt point{};
      bool first=true;
      for(auto pt:path){
        point=pt.toFloat();
        if(enlarged && !k)point={r.getX()+(point.x-graph.getX())*r.getWidth()/graph.getWidth(),
                                 r.getY()+(point.y-graph.getY())*r.getHeight()/graph.getHeight()};
        if(first){p.startNewSubPath(point);first=false;}else p.lineTo(point);
      }
      g.setColour(k && selected!=11?silver.withAlpha(.6f):blue);
      g.strokePath(p,juce::PathStrokeType(k && selected!=11?1.f:1.75f));
      if(!k || selected==11){g.setColour(light);g.fillEllipse(point.x-3,point.y-3,6,6);}
    }
    g.restoreState();
    if(enlarged && selected==11 && !paths[1].empty()){
      auto x=paths[1].back().x;
      g.setColour(silver);g.drawVerticalLine(x,paths[1].back().y,r.getBottom()+8);
      text(g,r.withY(r.getBottom()+10).withHeight(16),"PLAYED VALUE",11,light);
      text(g,r.withY(r.getBottom()+27).withHeight(16),"bright line: the last 4 seconds; dot: now",11,silver);
    }else if(!enlarged){
      const bool anchored=history.anchored && history.end-history.start<=4.*history.last.rate;
      for(int k=0;k<5;k++)text(g,R(r.getX()+k*r.getWidth()/4-16,r.getBottom()+1,32,17),S(anchored?k:k-4)+" s",10,silver,false,true);
    }
  }
  void paint(G& g)override{
    if(selected<0 || left.isEmpty())return;
    const auto name=title(selected);
    const int page=family(selected);
    auto header=[&](R r,const S& a,const S& b){
      box(g,r,light,silver);
      auto top=r.reduced(12,6).removeFromTop(26);
      g.setColour(blue);g.fillRect(top.removeFromLeft(4).reduced(0,4));top.removeFromLeft(9);
      text(g,top.removeFromLeft(juce::roundToInt(juce::GlyphArrangement::getStringWidth(day::painter().font(16,day::Face::bold,0),a))+14),a,16,ink,true);
      text(g,top,b,12,muted);
    };
    header(left,tabs.name(page),page==0?"how a setting evolves during a note":page==1?"motions that repeat":"unpredictable motions, or motions that follow the sound");
    header(right,page==0?"WAVE":"MOTION",page==0?"what the envelope does to the sound":page==1?"what the LFO does over time":"what the source does over time");
    box(g,editor,glass,muted);box(g,screen,glass,muted);
    box(g,settings,paper,silver);box(g,extra,paper,silver);
    const auto cap=[&](R r,const S& s,C c){text(g,r.reduced(10,2).removeFromTop(18),s,11,c,true);};
    cap(editor,page==0?"ENVELOPE "+name:page==1?name+S::fromUTF8(" · SHAPE"):selected==11?S(S::fromUTF8("CHAOS · LORENZ BUTTERFLY")):name,light);
    cap(screen,name+(page==0?S::fromUTF8(" › SOUND"):S::fromUTF8(" › OVER TIME")),light);
    cap(settings,page==2?S(S::fromUTF8("SETTINGS · RANDOM")):S::fromUTF8("SETTINGS · ")+name,ink);
    cap(extra,page==0?"WHERE THIS ENVELOPE GOES":page==1?nomenclatureText(("sound.mod.lfo"+S(selected-4)+".options").toRawUTF8(),nomen::kOut,"OPTIONS"):S(S::fromUTF8("SETTINGS · FOLLOWERS")),ink);
    auto badge=screen.reduced(8,6).removeFromTop(21).removeFromRight(38);
    box(g,badge,ink,silver,3);text(g,badge,page==0 && !effective?"BASE":"EFF",10,light,true,true);
    if(!page){
      auto tag=legend.reduced(3,7);
      text(g,screen.reduced(13,0).withTrimmedTop(screen.getHeight()-23),S::fromUTF8("ENVELOPE · SOUND"),10,silver);
      box(g,tag,ink,gold,3);text(g,tag,"ILLUSTRATION",11,gold,true,true);
      paintPreview(g);
      if(!selected){
        dash(g,loop,muted);text(g,loop.withTrimmedBottom(18),"LOOP    OFF   ON",11,muted,true,true);
        text(g,loop.withHeight(18).withY(loop.getBottom()-22),"LOOP: not for AMP",11,muted,false,true);
      }
      auto r=extra.reduced(12,6).withTrimmedTop(18);
      auto link=r.removeFromLeft(r.getWidth()/2).withSizeKeepingCentre(224,34);
      box(g,link,glass,blue,16);
      text(g,link,!selected?S("SOUND VOLUME"):labels[selected],12,light,true,true);
      text(g,r.withTrimmedBottom(20),"AMP always controls the volume.",12,ink);
      text(g,r.withTrimmedTop(20),"ENV 1 to 4 go where you link them (MATRIX page).",11,muted);
    }else{
      text(g,screen.withHeight(21).withTrimmedLeft(screen.getWidth()/2),page==1?S(S::fromUTF8("LFO OUTPUT     ·     DELAY / RISE")):name+" OUTPUT",11,blue);
      paintMotion(g,false);
      if(page==1){
        cap(controls[selected][0]->getBounds().translated(0,-23),"SHAPES",light);
        text(g,editor.reduced(12,3).removeFromTop(18).removeFromRight(150),"draw here: Custom shape",11,silver);
        auto div=controls[selected][3]->getBounds();
        text(g,div.translated(0,-29),"DIV",12,ink,true,true);
        text(g,div.translated(0,31),"only if SYNC is ON",10,muted,false,true);
        for(int i:{1,3}){
          auto& c=*controls[selected][i];
          if(bool(c.getProperties()["u1Dotted"]))dash(g,c.getBounds().expanded(1,i==3?27:1),muted);
        }
      }else{
        cap(tiles[9]->getBounds().translated(0,-22),"RANDOM",muted);
        cap(tiles[12]->getBounds().withWidth(editor.getWidth()).translated(0,-22),S::fromUTF8("FOLLOWERS · they listen to the sound"),muted);
        if(selected==11)text(g,editor.reduced(12,3).removeFromTop(18).removeFromRight(190),"more RATE: the dot moves faster",11,silver);
        paintMotion(g,true);
        if(selected>=12)for(int j=0;j<2;j++){box(g,grips[j],ink,silver);text(g,grips[j],j?"REL":"ATK",12,light,true,true);}
        for(int i=0;i<3;i++){
          auto r=cell(extra.reduced(6,4).withTrimmedTop(24),i,3);
          r.removeFromRight(136);
          auto label=r.withSizeKeepingCentre(r.getWidth(),70);
          for(auto s:{i==0?"WT":i==1?"FM":"GLOBAL","listens to",i==0?"the WT sound":i==1?"the FM sound":"the output",i==2?"after the global":"after its chain",i==2?"chain":""})
            text(g,label.removeFromTop(14),s,10,muted);
        }
      }
    }
  }
};
#endif
} // namespace modpage
