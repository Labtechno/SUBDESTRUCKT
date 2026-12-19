// PROCESS. The input and all three boundaries come from one telemetry stream.
namespace processpage {
#ifndef SBD_U1_PROCESS_READERS_ONLY
using namespace wtpage;
using C=juce::Colour;
constexpr P types5[]={P::FltWtType,P::DstWt1Type,P::DstWt2Type,P::FltFmType,P::DstFm1Type,P::DstFm2Type,
                      P::FltGlType,P::DstGl1Type,P::DstGl2Type};
const C colours[]={C(0xff5aa9ff),C(0xfff2b33d),C(0xffff6fa8)};
constexpr const char* names[]={"FILTER","DESTRUCT 1","DESTRUCT 2"};
inline S ref(const S& key){return "ui.u1.process."+key;}

#endif
struct Capture {
  // Native sample dates: boundary k is delay[3]-delay[k] samples ahead of the last one.
  static constexpr size_t capacity=16384;
  using Lines=std::array<crosspage::Samples,4>;
  std::vector<std::array<float,4>> ring=std::vector<std::array<float,4>>(capacity);
  ObservationHeader last{};
  size_t used=0;
  uint64_t token=0;
  Lines shown{},harmonics{};
  bool available=false;
  double next=0;
  void select(ObservationChannel& q,int profile) {
    if(int(token&255)==profile && (!token || token==q.command()))return;
    if(profile || (token && q.command()==token))q.request(profile);
    token=profile?q.command():0;
    used=0; available=false; next=0;
  }
  bool update(ObservationChannel& q,const ChainLayout& layout,bool live,float hz,int height,float scale,int view) {
    if(!token || q.command()!=token)return false;
    bool reset=used && (last.layout.type!=layout.type || last.layout.post!=layout.post);
    if(reset)used=0;
    for(int n=0;n<256;++n) {
      auto* packet=q.front();
      if(!packet)break;
      const auto h=packet->header;
      if(h.command!=token || h.profile!=(token&255) || h.layout.post!=layout.post ||
         h.layout.type!=layout.type || h.rate<=0 || h.layout.delay[3]+512>int(capacity)) {
        used=0;reset=true;q.pop();continue;
      }
      if(!used || h.generation!=last.generation || h.sequence!=last.sequence+1 ||
         h.date!=last.date+last.count || h.lost!=last.lost || h.rate!=last.rate || h.layout.delay!=last.layout.delay) {
        used=0;reset=true;
      }
      last=h;
      for(int i=0;i<h.count;i++) {
        const auto& d=packet->data[i];
        auto& sample=ring[used++%capacity];
        for(int k=0;k<4;++k)sample[k]=float(.5*(d[2*k]+d[2*k+1]));
      }
      q.pop();
    }
    const bool old=available;
    if(!live || last.lost!=q.losses()) {used=0;reset=true;}
    if(reset){available=false;next=0;}
    const auto now=juce::Time::getMillisecondCounterHiRes();
    const auto& delay=last.layout.delay;
    if(used<512u+delay[3] || now<next)return old!=available;
    next=now+100.;
    Lines raw{},spectrum{};
    float peak=1;
    for(int k=0;k<4;k++)for(int i=0;i<512;i++) {
      auto& y=raw[k][i];
      y=ring[(used-512-delay[3]+delay[k]+i)%capacity][k];
      peak=std::max(peak,std::abs(y));
    }
    for(auto& row:raw)for(auto& x:row)x/=peak;
    if(view==1 && hz>0)for(int k=0;k<4;k++) for(int n=1;n<=16 && n*hz<last.rate/2;n++) {
      double re=0,im=0;
      for(int i=0;i<512;i++) {
        const double a=kTwoPi*i*hz*n/last.rate;
        const double x=raw[k][i]*(1.-std::cos(kTwoPi*i/512));
        re+=x*std::cos(a); im-=x*std::sin(a);
      }
      spectrum[k][n-1]=float(std::min(1.,std::hypot(re,im)/256));
    }
    bool changed=!available;
    for(int k=0;k<4 && !changed;k++)for(int i=0;i<512;i++) {
      const auto pixels=std::abs(raw[k][i]-shown[k][i])*.46f*(view==0?height:std::max(56,view==2?height-96:0));
      if(scale*std::max(pixels,std::abs(spectrum[k][i]-harmonics[k][i])*height)>=1){changed=true;break;}
    }
    if(changed){shown=raw;harmonics=spectrum;available=true;}
    return changed;
  }
};

#ifndef SBD_U1_PROCESS_READERS_ONLY
struct Page final : juce::Component,help::Provider {
  struct Module {
    std::unique_ptr<SynapticTrack> type;
    Group panel,common,more;
    int active=-1;
    R bounds,mini;
  };
  UiContext& ctx;
  LocalTabs tabs{false}, views{true};
  std::array<Module,9> modules;
  std::array<bool,3> post{};
  std::array<int,3> selected{},view{};
  int chain=0;
  Capture capture;
  Group safety;
  ActionCell excite{nomenclatureText("sound.chain.excite",nomen::kOut,"Excitation"),tok::text};
  ActionCell save{nomenclatureText("sound.chain.capture",nomen::kOut,"Capturer gels"),tok::warn};
  FlowPanel flow;
  int pending=0;
  R left,screen,card,extra,bottom,graph;
  bool manual=false,excOff=false,limOff=false;
  struct Watch final : juce::ComponentMovementWatcher {
    Page& page;
    explicit Watch(Page& p):juce::ComponentMovementWatcher(&p),page(p){}
    void componentVisibilityChanged() override {page.visibilityChanged();}
    void componentPeerChanged() override {}
    void componentMovedOrResized(bool,bool) override {}
  } watcher{*this};

  explicit Page(UiContext& c):ctx(c),flow(c,nomenclatureText("sound.flow.full",nomen::kTitle,"FULL CHAIN"),"actual engine order") {
    setComponentID("u1.process");
    tabs.setTabs({nomenclatureText("sound.chain.wt",nomen::kTitle,"WT CHAIN"),
                  nomenclatureText("sound.chain.fm",nomen::kTitle,"FM CHAIN"),
                  nomenclatureText("sound.chain.gl",nomen::kTitle,"GLOBAL CHAIN"),
                  nomenclatureText("sound.flow.full",nomen::kTitle,"FULL CHAIN")});
    tabs.setTitle("PROCESS pages");tabs.setComponentID("u1.process.tabs");
    views.setComponentID("u1.process.views");
    addAndMakeVisible(tabs); addAndMakeVisible(views);
    tabs.onChange=[this](int n){select(n);};
    views.onChange=[this](int n){if(chain<3){view[chain]=n;capture.next=0;refresh();repaint(screen);}};
    tabs.setExplicitFocusOrder(1); views.setExplicitFocusOrder(60);
    for(int i=0;i<9;i++) {
      auto& t=modules[i].type;
      t=std::make_unique<SynapticTrack>(ctx,types5[i]);
      prepare(*t,i%3);
      t->wavetableStyle("TYPE",i%3!=0);
      if(i%3==0)t->setOptionLabels({"OFF","F1","F2","F3","F4"});
      t->setComponentID(paramSpec(types5[i]).stableId);
      addChildComponent(*t);
    }
    add(safety,P::OutLimiter,"LIMITER",3);
    add(safety,P::OutCeiling,"CEILING",3);
    addChildComponent(excite);addChildComponent(save);addChildComponent(flow);
    excite.setComponentID("action:sound.chain.excite");
    save.setComponentID("action:sound.chain.capture");
    save.setIcon(ActionCell::Icon::Capture);
    save.setTitle(juce::String::fromUTF8(labels::fullName("sound.chain.capture",nomen::kOut)));
    help::tag(excite,"ui.sd.excite",help::Gest::Action,help::textCaption());
    help::tag(save,"ui.sd.capture",help::Gest::Action,help::textCaption());
    excite.onClick=[this]{ctx.proc.requestManualExcite();};
    save.onClick=[this]{for(int i=0;i<6;i++)ctx.proc.requestCapture(i);pending=20;};
    flow.onStageClick=[this](int i){
      if(juce::isPositiveAndBelow(i,9))modules[i].type->openList(flow.localAreaToGlobal(flow.stageBox(i).getSmallestIntegerContainer()));
    };
    flow.setFullChain([this](int n){select(n);});
    help::tag(flow,"ui.sd.flow",help::Gest::Flow,"FULL CHAIN");
    refreshState();
  }
  ~Page()override{close();}
  static void prepare(juce::Component& c,int k) {
    c.getProperties().set("u1Process",true);
    c.getProperties().set("processInk",int((k<3?colours[k]:day::cyan).getARGB()));
  }
  void add(Group& group,P id,const S& label,int k,bool list=false) {
    auto kind=paramSpec(id).type;
    if(kind==ParamType::Choice || kind==ParamType::Bool) {
      auto t=std::make_unique<SynapticTrack>(ctx,id);
      prepare(*t,k);t->wavetableStyle(label,list);group.push_back(std::move(t));
    } else {
      auto knob=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
      prepare(*knob,k);knob->getProperties().set("u1FmMicro",true);
      knob->getProperties().set("u1Moog",true);
      knob->setCaption(label);knob->setVividArc(true);group.push_back(std::move(knob));
    }
    group.back()->setComponentID(paramSpec(id).stableId);
    addChildComponent(*group.back());
  }
  static juce::String moduleCaption(ParamId typeParam, ParamId id, bool filter) {
    static const char* kFlt[] = {"TYPE", "POS", "STEREO", "MODE", "CUTOFF", "RES", "KEY", "DRIVE", "BIAS", "CHAR", "MODE", "FB", "DAMP",
                                 "DETUNE", "SPREAD", "MODAL", "MODES", "DECAY", "DAMP", "BRIGHT", "INHARM", "FREEZE", "EXC", "EXC LVL", "MIX",
                                 "OUT", "ARM"};
    static const char* kDst[] = {"TYPE", "MIX", "OUT", "ARM", "DRIVE", "FOLD", "BIAS", "SYM", "STAGES", "TONE", "BITS", "RATE", "JITTER", "MODE",
                                 "HOLD", "THRESH", "RATIO", "ATTACK", "RELEASE", "KNEE", "GATE", "TRANS.", "MAKEUP", "MODE", "FREQ", "SHIFT",
                                 "CARRIER", "PHASE", "STEREO", "FB", "DELAY", "DAMP", "BIAS", "RES", "SELF OSC", "SIZE", "SPEED", "REPEAT", "POS",
                                 "FB", "XFADE", "FREEZE", "ATTACK", "RELEASE", "SENS", "CURVE", "DEPTH", "HOLD", "DETECT", "FFT", "FREEZE",
                                 "DECAY", "BLUR", "TILT", "DRIFT", "SHIFT"};
    static_assert(std::size(kFlt) == static_cast<size_t>(FltOff::Count), "filter captions");
    static_assert(std::size(kDst) == static_cast<size_t>(DstOff::Count), "destruction captions");
    const int off = idx(id) - idx(typeParam);
    if (filter && off >= 0 && off < static_cast<int>(FltOff::Count)) return kFlt[off];
    if (!filter && off >= 0 && off < static_cast<int>(DstOff::Count)) return kDst[off];
    return "FB MODE";  // D2 : mode de Feedback, ajouté hors du bloc
  }
  void rebuild(int i,int type) {
    auto& m=modules[i];
    m.panel.clear();m.common.clear();m.more.clear();m.active=type;
    const int k=i%3;
    auto ids=k?destructionParamsFor(types5[i],type):filterParamsFor(types5[i],type);
    for(P id:ids) {
      if(id==types5[i])continue;
      int off=idx(id)-idx(types5[i]);
      const bool common=k ? off<=3 : off<=2 || off==14 || off>=22;
      const int cap=k?(type==3?7:6):(type==2?5:4);
      auto& group=common?m.common:int(m.panel.size())<cap?m.panel:m.more;
      add(group,id,moduleCaption(types5[i],id,!k),k,!k && off==3);
    }
    if(!k && m.common.size()==8) {
      // POS, STEREO, EXC / SPREAD, MIX, OUT, EXC LVL, ARM
      std::swap(m.common[2],m.common[3]);
      std::rotate(m.common.begin()+4,m.common.begin()+5,m.common.begin()+7);
    }
  }
  static bool busy(const Module& m) {
    if(m.type->inTurn())return true;
    for(auto* list:{&m.panel,&m.common,&m.more})for(auto& a:*list) {
      if(auto* t=dynamic_cast<SynapticTrack*>(a.get());t && t->inTurn())return true;
      if(auto* b=dynamic_cast<ContinuousControl*>(a.get());b && b->inGesture())return true;
    }
    return false;
  }
  void finish() {
    for(auto* c:getChildren()) {
      if(auto* t=dynamic_cast<SynapticTrack*>(c))t->finishTurn();
      if(auto* b=dynamic_cast<ContinuousControl*>(c))b->finishWavetableGesture();
    }
  }
  void close(){finish();capture.select(ctx.proc.telemetry().observation,0);}
  void visibilityChanged() override {if(!isShowing())close(); else refresh();}
  void background(){
    if(!isShowing() && capture.token)close();
    if(pending>0) {
      --pending;
      ctx.proc.collectCaptures(0x3Fu);
      const int n=int(ctx.proc.captures().size());
      const auto label=nomenclatureText("sound.chain.capture",nomen::kOut,"Capturer gels");
      save.setButtonText(n>0?label+" ("+S(n)+")":label);
    }
  }
  void refreshState() {
    const auto v=ctx.proc.parameters().values();
    bool changed=false,manualNow=false;
    for(int ch=0;ch<3;ch++) {
      const auto base=idx(types5[3*ch]);
      manualNow|=v.choice(P(base+int(FltOff::Exc)))==2 && v.choice(types5[3*ch])!=0;
      if(busy(modules[3*ch]) || busy(modules[3*ch+1]) || busy(modules[3*ch+2]))continue;
      const bool after=v.choice(P(base+int(FltOff::Pos)))!=0;
      if(post[ch]!=after){post[ch]=after;changed=true;}
      for(int i=3*ch;i<3*ch+3;i++) {
        const int type=v.choice(types5[i]);
        if(type!=modules[i].active){rebuild(i,type);changed=true;}
      }
    }
    const bool off=chain<3 && v.choice(P(idx(types5[3*chain])+int(FltOff::Exc)))==0;
    if(manualNow!=manual || off!=excOff || limOff==v.flag(P::OutLimiter)){
      manual=manualNow;excOff=off;limOff=!v.flag(P::OutLimiter);changed=true;
    }
    if(changed){layout();repaint();}
    if(chain==3)flow.setDescription(S::fromUTF8("( WT › balance › [WT chain] ) + ( FM › balance › [FM chain] ) › Cross Audio (")+
      S(choiceLabel(P::CrossAudioMode,v.choice(P::CrossAudioMode)))+S::fromUTF8(") › [global chain] › output · latency reported to the host ")+S(ctx.proc.getLatencySamples())+" samples");
  }
  void refresh(){
    if(!isShowing())return;
    refreshState();
    auto& t=ctx.proc.telemetry();
    capture.select(t.observation,chain<3 && DisplayPrefs::reactive()?chain+1:0);
    if(chain==3){flow.tick();return;}
    ChainLayout layoutNow{};
    layoutNow.post=post[chain];
    for(int k=0;k<3;k++)layoutNow.type[k]=uint8_t(modules[chain*3+k].active);
    const auto* peer=getPeer();
    const float scale=getApproximateScaleFactorForComponent(this)*(peer?float(peer->getPlatformScaleFactor()):1.f);
    if(capture.update(t.observation,layoutNow,ctx.watch.live(),t.noteHz.load(),graph.getHeight(),scale,view[chain])) {
      repaint(graph);
      for(int i=chain*3;i<chain*3+3;++i)if(modules[i].active)repaint(modules[i].mini);
    }
  }
  S title(int n)const{return n>=9?tabs.name(3):tabs.name(n/3)+" "+names[n%3];}
  void show(int n){select(juce::jlimit(0,9,n)/3,n%3);}
  void select(int n,int which=-1){
    finish();
    if(n!=chain)capture.select(ctx.proc.telemetry().observation,0);
    chain=n;
    if(n<3 && which>=0)selected[n]=which;
    tabs.setCurrent(n);
    setDescription(n==3?S("FULL CHAIN"):tabs.name(n)+(n==2?" after Cross Audio":" before Cross Audio"));
    if(n<3){views.setCurrent(view[n]);views.getProperties().set("crossView",n==0?0:n==1?1:3);}
    layout();refresh();repaint();
  }
  juce::Component* control(P id) const {
    for(auto* c:getChildren())if(auto* b=dynamic_cast<BoundControl*>(c);b && b->boundId()==id) {
      return c;
    }
    return nullptr;
  }
  void reveal(P id) {
    if(auto* c=control(id)) {
      const auto i=int(c->getProperties()["processSlot"]);
      select(i/3,i%3);
    }
  }
  static int required(int w){return w<1330?1500:774;}
  void resized() override {layout();}
  static int widthFor(juce::Component& c) {
    if(auto* t=dynamic_cast<SynapticTrack*>(&c)) {
      if(!t->isDetent())return 110;
      float w=0;
      for(auto l:t->optionsShown())w=std::max(w,juce::GlyphArrangement::getStringWidth(day::painter().font(11.5f,day::Face::bold),l));
      return std::max(80,54+int(std::ceil(w)));
    }
    return 64;
  }
  void row(Group& group,R area,int from,int to,int order) {
    to=std::min(to,int(group.size()));
    if(to<=from)return;
    int total=0;
    for(int j=from;j<to;j++)total+=widthFor(*group[j]);
    int spare=area.getWidth()-total;
    const int pad=juce::jlimit(0,12,spare/(to-from));
    for(int j=from;j<to;j++) {
      auto& c=*group[j];
      const int w=widthFor(c)+pad;
      const auto* t=dynamic_cast<SynapticTrack*>(&c);
      const int h=t?(t->isDetent()?std::max(68,23+15*t->count()):48):78;
      c.setBounds(area.removeFromLeft(w).withSizeKeepingCentre(w,h));
      c.setExplicitFocusOrder(order+j);
    }
  }
  int slot(int pos)const{return (pos+(post[chain]?1:0))%3;}
  void layout(){
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(30));r.removeFromTop(7);r.removeFromBottom(4);
    flow.setVisible(chain==3);views.setVisible(chain!=3);
    excite.setVisible(chain==2);save.setVisible(chain==2);
    for(auto& c:safety){c->setVisible(chain==2);c->getProperties().set("processSlot",6);}
    for(int i=0;i<9;i++){
      auto& m=modules[i];
      const bool visible=i/3==chain;
      m.type->setVisible(visible);m.type->getProperties().set("processSlot",i);
      for(auto* list:{&m.panel,&m.common,&m.more})for(auto& c:*list) {
        c->getProperties().set("processSlot",i);
        c->setVisible(visible && (list==&m.panel || selected[i/3]==i%3));
      }
    }
    if(chain==3){flow.setBounds(r);return;}
    if(getWidth()<600 || getHeight()<500)return;
    if(getWidth()<1330) {left=r.removeFromTop((r.getHeight()-6)/2);r.removeFromTop(6);}
    else {left=r.removeFromLeft((r.getWidth()-6)/2);r.removeFromLeft(6);}
    screen=r.removeFromTop(r.getHeight()-368);
    graph=screen.reduced(15,10).withTrimmedTop(80);
    views.setBounds(screen.getRight()-309,screen.getY()+12,296,29);
    r.removeFromTop(7);card=r.removeFromTop(212);r.removeFromTop(7);bottom=r;
    auto bars=left.reduced(12,0).withTrimmedTop(89).withTrimmedBottom(64);
    const int h=(bars.getHeight()-36)/3;
    for(int pos=0;pos<3;pos++){
      const int k=slot(pos);
      auto& m=modules[chain*3+k];
      auto b=m.bounds=bars.removeFromTop(h);bars.removeFromTop(18);
      const int y=b.getCentreY(),x=b.getX()+10;
      m.type->setExplicitFocusOrder(3+pos*14);
      m.type->setBounds(k?R(x+115,b.getY()+5,std::min(300,b.getWidth()-255),36):R(x,y-38,88,103));
      m.mini=R(b.getRight()-122,y-20,110,62);
      auto band=b.reduced(9,0).withTrimmedRight(120).withTrimmedLeft(k?0:91);
      row(m.panel,band.withSizeKeepingCentre(band.getWidth(),88).translated(0,20),0,8,4+pos*14);
    }
    const int k=selected[chain];
    auto& m=modules[chain*3+k];
    auto inside=card.reduced(10,4).withTrimmedTop(29);
    auto common=inside.removeFromLeft(k?316:393);
    extra=inside.withTrimmedLeft(3);
    if(!k) {
      row(m.common,common.removeFromTop(83),0,3,61);
      row(m.common,common,3,8,61);
    }else row(m.common,common.withTrimmedBottom(28),0,3,61);
    if(!k && m.active==4) {
      auto area=extra.reduced(4,0).withTrimmedTop(18);
      row(m.more,area.removeFromTop(78),0,3,71);
      row(m.more,area,3,5,71);
    }else row(m.more,extra.reduced(5,0).withTrimmedTop(20),0,5,71);
    if(chain==2) {
      auto a=bottom.reduced(12,8).withTrimmedTop(22);
      row(safety,a.removeFromLeft(190),0,2,81);
      excite.setBounds(a.getX()+5,a.getY()+7,136,35);
      save.setBounds(a.getX()+5,a.getY()+55,136,35);
      excite.setExplicitFocusOrder(84);save.setExplicitFocusOrder(85);
    }
  }
  bool helpAt(juce::Point<int> p,help::Lang,help::Spot& s) const override {
    if(chain==3)return false;
    if(screen.contains(p))s.ref=ref("colours");
    else if(left.contains(p))s.ref=ref("module");
    else if(card.contains(p))s.ref=ref(extra.contains(p)?"more":"selected");
    else if(bottom.contains(p))s.ref=ref(chain==2?"actions":"order");
    else return false;
    return true;
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if(chain<3 && e.mods.isLeftButtonDown())
      for(int k=0;k<3;k++)if(modules[chain*3+k].bounds.contains(e.getPosition()))select(chain,k);
  }
  void paint(G& g) override {
    if(chain==3 || graph.isEmpty())return;
    const auto tint=chain==0?day::cyan:chain==1?day::orange:day::violet;
    box(g,left,paper,silver);
    const auto line=[](R r,int dy,int h=25){return R(r.getX()+14,r.getY()+dy,r.getWidth()-28,h);};
    text(g,line(left,6),tabs.name(chain),17,ink,true);
    text(g,line(left,6).withTrimmedLeft(168),chain==2?"after CROSS AUDIO, up to the output":
      chain?"filter and destroy the sound of the FM, in order":"filter and destroy the sound of the table, in order",12,muted);
    auto input=line(left,41,31);
    box(g,input,glass,tint);
    text(g,input,S::fromUTF8(chain==2?"INPUT · CROSS AUDIO OUTPUT":chain?"INPUT · SOUND OF THE FM":"INPUT · SOUND OF THE TABLE"),12,light,true,true);
    auto out=line(left,left.getHeight()-46,30);
    box(g,out,glass,tint);text(g,out,chain==2?"TO THE OUTPUT":"TO CROSS AUDIO",12,light,true,true);
    const auto chosen=selected[chain];
    box(g,screen,glass,silver);
    text(g,line(screen,12),S::fromUTF8(chain==2?"GLOBAL › OUTPUT":chain?"FM CHAIN › OUTPUT":"WT CHAIN › OUTPUT"),15,light,true);
    text(g,line(screen,44),"INPUT",11,silver,true);
    g.setColour(silver.withAlpha(.18f));
    for(int n=1;n<8;n++)g.drawHorizontalLine(graph.getY()+n*graph.getHeight()/8,graph.getX(),graph.getRight());
    if(!capture.available)text(g,graph,DisplayPrefs::reactive()?"SIGNAL UNAVAILABLE":"OFF",12,silver,false,true);
    for(int i=0;i<4;i++) {
      const auto k=slot((i+2)%3);
      auto& m=modules[chain*3+k];
      const C col=i?colours[k]:silver;
      if(i) {
        auto b=m.bounds;
        box(g,b,light,chosen==k?col:silver);
        if(!m.active)dash(g,b,muted);
        g.setColour(col);g.fillRoundedRectangle(b.withWidth(5).reduced(0,4).toFloat(),2);
        text(g,line(b,8).withWidth(106),k?S(names[k]):nomenclatureText("sound.chain.filter",nomen::kTitle,"FILTER"),13,ink,true);
        if(!k)text(g,line(b,8).withTrimmedLeft(115),S(choiceLabel(types5[chain*3],m.active)).toUpperCase(),13,muted);
        if(chosen==k)text(g,line(b,6).removeFromRight(110),"SELECTED",11,ink,true,true);
        box(g,m.mini,glass,col);
        if(!m.active)text(g,b.reduced(110,0).translated(0,16),"OFF: signal passes through",13,muted,false,true);
        else if(capture.available)crosspage::curve(g,m.mini.reduced(5),capture.shown[i],col);
        g.setColour(muted);
        g.drawArrow({float(b.getCentreX()),float(b.getY()-15),float(b.getCentreX()),float(b.getY()-3)},1.4f,6,5);
        if(i==3)g.drawArrow({float(b.getCentreX()),float(b.getBottom()+2),float(b.getCentreX()),float(out.getY()-2)},1.4f,6,5);
        text(g,line(screen,44).withTrimmedLeft(95+(i-1)*153),names[k],11,m.active?col:silver.withAlpha(.5f),true);
        if(!m.active)continue;
      }
      if(!capture.available)continue;
      if(view[chain]==1){
        const float dx=graph.getWidth()/16.f;
        juce::Path path;
        g.setColour(col);
        for(int n=0;n<16;n++) {
          const float x=graph.getX()+(n+.5f)*dx;
          const float dy=capture.harmonics[i][n]*graph.getHeight();
          if(!i)g.fillRect(x-dx*.32f,graph.getBottom()-dy,dx*.64f,dy);
          else if(n)path.lineTo(x,graph.getBottom()-dy);else path.startNewSubPath(x,graph.getBottom()-dy);
        }
        if(i)g.strokePath(path,juce::PathStrokeType(2.f));
      }else {
        auto r=graph;
        if(view[chain]==2)r=r.withTrimmedTop(i*32).withTrimmedBottom((3-i)*32).withTrimmedLeft(18*(3-i)).withTrimmedRight(18*i);
        crosspage::curve(g,r,capture.shown[i],col);
      }
    }
    const auto& m=modules[chain*3+chosen];
    box(g,card,paper,colours[chosen]);
    text(g,line(card,3),S::fromUTF8("SELECTED MODULE · ")+names[chosen],14,ink,true);
    if(!m.active)text(g,card,"OFF: signal passes through",14,muted,false,true);
    else {
      if(!chosen){
        text(g,line(card,3).withTrimmedLeft(285),"EXC LVL: only if EXC is not OFF",11,muted);
        if(excOff)dash(g,m.common[6]->getBounds().expanded(0,3),muted);
      }else if(m.common.size()==3)text(g,line(card,167),"ARM: autonomous states possible for this type.",11,muted);
      if(!m.more.empty()){
        box(g,extra,light,silver);
        text(g,line(extra,0,19),S::fromUTF8("MORE · ")+S(choiceLabel(types5[chain*3+chosen],m.active)).toUpperCase(),11,ink,true);
      }
    }
    box(g,bottom,paper,silver);
    text(g,line(bottom,5),chain==2?nomenclatureText("sound.chain.actions",nomen::kTitle,"OUTPUT & ACTIONS"):S("ORDER IN THE CHAIN"),14,ink,true);
    if(chain==2) {
      if(!manual)dash(g,excite.getBounds().expanded(2),muted);
      if(limOff)dash(g,safety[1]->getBounds().expanded(0,3),muted);
      text(g,line(bottom,41).withTrimmedLeft(342),manual?"MANUAL":"no filter in MANUAL",11,muted);
      text(g,line(bottom,89).withTrimmedLeft(342),S::fromUTF8("keeps a copy of D2 / S2 · saved with the preset"),10,muted);
    }else{
      text(g,line(bottom,34),"Filter POS: PRE, before D1 and D2; POST, after.",12,muted);
      for(int i=0;i<2;i++)text(g,line(bottom,70+i*30),S::fromUTF8(i?"POST    DESTRUCT 1  →  DESTRUCT 2  →  FILTER":"PRE       FILTER  →  DESTRUCT 1  →  DESTRUCT 2"),13,post[chain]==bool(i)?ink:muted,post[chain]==bool(i),true);
    }
  }
};
#endif
}  // namespace processpage
