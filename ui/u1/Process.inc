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
  Lines shown{};
  bool available=false;
  double next=0;
  void select(ObservationChannel& q,int profile) {
    if(int(token&255)==profile && (!token || token==q.command()))return;
    if(profile || (token && q.command()==token))q.request(profile);
    token=profile?q.command():0;
    used=0; available=false; next=0;
  }
  bool update(ObservationChannel& q,const ChainLayout& layout,bool live,int height,float scale) {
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
    Lines raw{};
    float peak=1;
    for(int k=0;k<4;k++)for(int i=0;i<512;i++) {
      auto& y=raw[k][i];
      y=ring[(used-512-delay[3]+delay[k]+i)%capacity][k];
      peak=std::max(peak,std::abs(y));
    }
    for(auto& row:raw)for(auto& x:row)x/=peak;
    bool changed=!available;
    for(int k=0;k<4 && !changed;k++)for(int i=0;i<512;i++) {
      const auto pixels=std::abs(raw[k][i]-shown[k][i])*.42f*height;
      if(scale*pixels>=1){changed=true;break;}
    }
    if(changed){shown=raw;available=true;}
    return changed;
  }
};

#ifndef SBD_U1_PROCESS_READERS_ONLY
struct Page final : juce::Component,help::Provider {
  struct Module {
    std::unique_ptr<SynapticTrack> type;
    Group panel,common,header;
    int active=-1;
    R bounds,mini,divider;
  };
  UiContext& ctx;
  LocalTabs tabs{false};
  std::array<Module,9> modules;
  std::array<bool,3> post{};
  int chain=0;
  S vowelLabel;
  bool vowelEffective=false;
  static R vowelBox(R b) { return {b.getX()+357,b.getY()+5,152,42}; }
  static S vowelAt(float position) {
    constexpr const char* names[]={"A","È","É","I","U","EU","O","OU"};
    // Within 1/140 of the full travel, show only the nearest vowel.
    // Scale in double to distinguish adjacent floats on either side of a boundary.
    const double p=double(juce::jlimit(0.f,1.f,position))*7.0;
    const int n=int(p);
    const double fraction=p-n;
    if(fraction<0.05)return S::fromUTF8(names[n]);
    if(fraction>0.95)return S::fromUTF8(names[n+1]);
    return S::fromUTF8(names[n])+S::fromUTF8(" → ")+S::fromUTF8(names[n+1]);
  }
  Capture capture;
  Group safety;
  ActionCell excite{nomenclatureText("sound.chain.excite",nomen::kOut,"Excitation"),tok::text};
  ActionCell save{nomenclatureText("sound.chain.capture",nomen::kOut,"Capturer gels"),tok::warn};
  FlowPanel flow;
  int pending=0;
  R plate,bottom,meter;
  struct Reduction {
    int tenths=0, pixels=0;
    float width=0, held=1;
    bool off=true, waitForChange=false;

    bool update(bool enabled,bool live,float gain,float scale) {
      // A quick OFF/ON between host blocks must not recall the old reading.
      if(!enabled) {
        held=gain;
        waitForChange=held<1;
      } else if(!live || gain!=held)waitForChange=false;
      const float db=enabled && live && !waitForChange && gain>0 && gain<1 ?
                     -20.f*std::log10(gain) : 0.f;
      const float extent=190.f*std::min(db,12.f)/12.f;
      const int next=juce::roundToInt(db*10.f), fill=juce::roundToInt(extent*scale);
      if(off==!enabled && tenths==next && pixels==fill)return false;
      off=!enabled;tenths=next;pixels=fill;width=extent;
      return true;
    }
    S label() const {
      if(off)return "OFF";
      if(!tenths)return "0.0 dB";
      return S::fromUTF8("−")+S(tenths/10)+"."+S(tenths%10)+" dB";
    }
    void paint(G& g,R r) const {
      const auto x=r.getX(), y=r.getY();
      const C edge(0xffa5acb3), orange(0xfff08a3c);
      text(g,{x,y,190,14},"REDUCTION",8,ink.withAlpha(off?.35f:.55f),true);
      const R bar(x,y+18,190,12), value(x+202,y+14,64,20);
      g.setColour(off?C(0xffc9cfd3):C(0xff2f434d));
      g.fillRoundedRectangle(bar.toFloat(),3);
      if(width>0) {
        g.setColour(orange);
        g.fillRoundedRectangle(bar.toFloat().withWidth(width),3);
      }
      g.setColour(C(0xfff3f5f6));g.fillRoundedRectangle(value.toFloat(),3);
      g.setColour(edge);
      for(auto b:{bar,value})g.drawRoundedRectangle(b.toFloat(),3,.9f);
      for(int tick:{0,3,6,12}) {
        const float tx=x+190.f*tick/12.f;
        g.setColour(ink.withAlpha(.45f));
        g.drawLine(tx,float(y+32),tx,float(y+36),.8f);
        const S caption=tick?S::fromUTF8("−")+S(tick):S("0");
        const int offset=tick==0?0:tick==12?24:12;
        g.setFont(day::painter().font(8.f,day::Face::label));
        g.drawText(caption,juce::roundToInt(tx)-offset,y+37,24,12,
                   tick==0?juce::Justification::centredLeft:tick==12?juce::Justification::centredRight:juce::Justification::centred,false);
      }
      text(g,value,label(),10,off?ink.withAlpha(.45f):tenths?orange:ink,true,true);
    }
  } reduction;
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
    addAndMakeVisible(tabs);
    tabs.onChange=[this](int n){select(n);};
    tabs.setExplicitFocusOrder(1);
    for(int i=0;i<9;i++) {
      auto& t=modules[i].type;
      t=std::make_unique<SynapticTrack>(ctx,types5[i]);
      prepare(*t,i%3);
      t->wavetableStyle("TYPE",true);
      juce::StringArray labels{"OFF"};
      for(int n=1;n<choiceCount(types5[i]);++n)
        labels.add(S(choiceLabel(types5[i],n)).fromFirstOccurrenceOf(" ",false,false));
      t->setOptionLabels(labels);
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
    if(isFormantParam(id))return isVowel(id)?"VOWEL":"SHIFT";
    static const char* kFlt[] = {"TYPE", "POS", "STEREO", "MODE", "CUTOFF", "RES", "KEY", "DRIVE", "BIAS", "CHAR", "MODE", "FB", "DAMP",
                                 "DETUNE", "SPREAD", "MODEL", "MODES", "DECAY", "DAMP", "BRIGHT", "INHARM", "FREEZE", "EXC", "EXC LVL", "MIX",
                                 "OUT", "ARM"};
    static const char* kDst[] = {"TYPE", "MIX", "OUT", "ARM", "DRIVE", "FOLD", "BIAS", "SYM", "STAGES", "TONE", "BITS", "RATE", "JITTER", "MODE",
                                 "HOLD", "THRESH", "RATIO", "ATTACK", "RELEASE", "KNEE", "GATE", "TRANSIENT", "MAKEUP", "MODE", "FREQ", "SHIFT",
                                 "CARRIER", "PHASE", "STEREO", "FB", "DELAY", "DAMP", "BIAS", "RES", "SELF OSC", "SIZE", "PLAYBACK", "REPEAT", "POSITION",
                                 "FEEDBACK", "XFADE", "FREEZE", "ATTACK", "RELEASE", "SENS", "CURVE", "DEPTH", "HOLD", "DETECT", "FFT", "FREEZE",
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
    m.panel.clear();m.common.clear();m.header.clear();m.active=type;
    const int k=i%3;
    auto ids=k?destructionParamsFor(types5[i],type):filterParamsFor(types5[i],type);
    for(P id:ids) {
      if(id==types5[i])continue;
      int off=idx(id)-idx(types5[i]);
      const bool common=k ? off<=3 : !isFormantParam(id) && (off<=2 || off==14 || off>=22);
      const bool menu=k ? off>=int(DstOff::Count) : (off==3 || off==15);
      auto& group=menu?m.header:common?m.common:m.panel;
      add(group,id,moduleCaption(types5[i],id,!k),k,menu);
    }
    if(!k && m.common.size()==8)
      std::rotate(m.common.begin()+2,m.common.begin()+3,m.common.begin()+5);
  }
  static bool busy(const Module& m) {
    if(m.type->inTurn())return true;
    for(auto* list:{&m.panel,&m.common,&m.header})for(auto& a:*list) {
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
    if(chain<3 && modules[chain*3].active==5) {
      auto& m=modules[chain*3];
      const auto* knob=dynamic_cast<const ContinuousControl*>(m.panel.front().get());
      const float eff=knob && ctx.watch.published()?knob->shownEffective():-1.f;
      const auto label=vowelAt(eff>=0?eff:v[vowelFor(types5[chain*3])]);
      if(label!=vowelLabel || vowelEffective!=(eff>=0)) {
        vowelLabel=label;
        vowelEffective=eff>=0;
        if(!changed)repaint(vowelBox(m.bounds));
      }
    }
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
    if(chain==2 && !meter.isEmpty() &&
       reduction.update(!limOff,ctx.watch.live(),t.limiterMinGain.load(std::memory_order_relaxed),scale))
      repaint(meter.expanded(1));
    if(capture.update(t.observation,layoutNow,ctx.watch.live(),92,scale)) {
      for(int i=chain*3;i<chain*3+3;++i)if(modules[i].active)repaint(modules[i].mini);
    }
  }
  S title(int n)const{return n>=9?tabs.name(3):tabs.name(n/3)+" "+names[n%3];}
  void show(int n){select(juce::jlimit(0,9,n)/3);}
  void select(int n){
    finish();
    if(n!=chain)capture.select(ctx.proc.telemetry().observation,0);
    chain=n;
    tabs.setCurrent(n);
    setDescription(n==3?S("FULL CHAIN"):tabs.name(n)+(n==2?" after Cross Audio":" before Cross Audio"));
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
      select(i/3);
    }
  }
  // V5. The space to the right of the controls belongs to the scope.
  // At narrow widths wrap controls inside their own module.
  static int linesFor(int w) { return w>=1400?1:w>=1050?2:w>=900?3:w>=755?4:5; }
  static int rowHeight(int lines) { return 176+(lines-1)*100; }
  static int extraHeight(int w) {
    // The plate and panel remove 32 pixels, with 22 more on the right.
    return (w<1080+54?54:0)+(w<420+266+54?60:0);
  }
  static int required(int w) { return 774+3*(rowHeight(linesFor(w))-176)+extraHeight(w); }
  void resized() override {layout();}
  static int widthFor(juce::Component& c) {
    auto* t=dynamic_cast<SynapticTrack*>(&c);
    if(!t)return 68;
    float w=0;
    for(const auto& l:t->optionsShown())
      w=std::max(w,juce::GlyphArrangement::getStringWidth(day::painter().font(10.f,day::Face::bold),l));
    return std::max(74,54+int(std::ceil(w)));
  }
  int slot(int pos)const{return (pos+(post[chain]?1:0))%3;}
  void layout(){
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(30));r.removeFromTop(7);r.removeFromBottom(4);
    flow.setVisible(chain==3);
    excite.setVisible(chain==2);save.setVisible(chain==2);
    for(auto& c:safety){c->setVisible(chain==2);c->getProperties().set("processSlot",6);}
    for(int i=0;i<9;i++){
      auto& m=modules[i];
      const bool visible=i/3==chain;
      m.type->setVisible(visible);m.type->getProperties().set("processSlot",i);
      for(auto* list:{&m.panel,&m.common,&m.header})for(auto& c:*list) {
        c->getProperties().set("processSlot",i);
        c->setVisible(visible);
      }
    }
    if(chain==3){flow.setBounds(r);return;}
    if(getWidth()<600 || getHeight()<500)return;
    plate=r;
    auto bars=r.reduced(14,0).withTrimmedTop(50);
    const int lines=linesFor(getWidth());
    int focus=2;
    for(int pos=0;pos<3;++pos) {
      auto& m=modules[chain*3+slot(pos)];
      auto b=m.bounds=bars.removeFromTop(m.active?rowHeight(lines):62);
      bars.removeFromTop(18);
      const int x=b.getX(), y=b.getY();
      m.type->setBounds(x+129,y+5,212,42);
      m.type->setExplicitFocusOrder(focus++);
      for(auto& menu:m.header) {
        menu->setBounds(x+357,y+5,152,42);
        menu->setExplicitFocusOrder(focus++);
      }
      m.mini={};m.divider={};
      if(!m.active)continue;
      m.mini=R(b.getRight()-168,b.getCentreY()-52,156,104);
      const int begin=x+14, end=m.mini.getX()-6;
      int dx=begin,dy=y+70;
      int extra=12-(end-begin),knobs=0;
      for(auto* group:{&m.panel,&m.common})for(auto& item:*group) {
        extra+=widthFor(*item);
        if(dynamic_cast<ContinuousControl*>(item.get()))++knobs;
      }
      if(lines>1)extra=0;
      auto newline=[&]{dx=begin;dy+=100;};
      auto place=[&](Group& group) {
        for(auto& item:group) {
          int width=widthFor(*item);
          if(extra>0 && knobs>0 && dynamic_cast<ContinuousControl*>(item.get())) {
            const int trim=(extra+knobs-1)/knobs;
            width-=trim;
            extra-=trim;
            --knobs;
          }
          if(dx+width>end)newline();
          auto* t=dynamic_cast<SynapticTrack*>(item.get());
          const int h=t?std::max(84,23+15*t->count()):78;
          item->setBounds(dx,dy+(t?0:6),width,h);
          item->setExplicitFocusOrder(focus++);
          dx+=width;
        }
      };
      place(m.panel);
      if(!m.common.empty()) {
        if(lines>1 || dx+12+widthFor(*m.common.front())>end)newline();
        else {
          m.divider={dx+5,dy+4,1,76};
          dx+=12;
        }
        place(m.common);
      }
    }
    bottom={};
    if(chain==2) {
      const int extra=extraHeight(getWidth());
      bottom=bars.removeFromTop(84+extra);
      const int x=bottom.getX(),y=bottom.getY();
      safety[0]->setBounds(x+230,y+4,84,76);
      safety[1]->setBounds(x+330,y+3,68,78);
      for(auto& c:safety)c->setExplicitFocusOrder(focus++);
      meter={x+(extra>54?22:420),y+(extra>54?86:22),266,50};
      excite.setBounds(x+(extra?22:760),y+(extra?40+extra:27),150,30);
      save.setBounds(x+(extra?192:930),excite.getY(),150,30);
      excite.setExplicitFocusOrder(focus++);save.setExplicitFocusOrder(focus++);
    }
  }
  bool helpAt(juce::Point<int> p,help::Lang,help::Spot& s) const override {
    if(chain==3 || !plate.contains(p))return false;
    s.ref=ref(bottom.contains(p)?"actions":p.y<=plate.getY()+40?"colours":"order");
    for(int i=3*chain;i<3*chain+3;++i) {
      const auto& m=modules[i];
      if(m.bounds.contains(p))s.ref=ref(m.mini.contains(p)?"wave":"module");
    }
    return true;
  }
  void paint(G& g) override {
    if(chain==3 || plate.isEmpty())return;
    box(g,plate,paper,silver);
    const auto heading=plate.reduced(13,0).withHeight(40);
    g.setColour(day::cyan);g.fillRoundedRectangle(heading.withWidth(4).reduced(0,11).toFloat(),2);
    text(g,heading.withTrimmedLeft(12),tabs.name(chain),17,ink,true);
    text(g,heading.withTrimmedLeft(162),chain==2?"after CROSS AUDIO, up to the output":
      chain?"filter and destroy the sound of the FM, in order":"filter and destroy the sound of the table, in order",12,muted);
    g.setColour(silver);g.drawHorizontalLine(heading.getBottom(),heading.getX(),heading.getRight());
    auto panel=[&](R b,const S& title,C col) {
      box(g,b,C(0xffe6eaec),col,8);
      const int cy=b.getY()+(b==bottom?42:31);
      g.setColour(col);g.fillRoundedRectangle(float(b.getX()+10),float(cy-9),4.f,18.f,2.f);
      text(g,{b.getX()+22,cy-13,b==bottom?200:105,26},title,15,ink,true);
    };
    for(int pos=0;pos<3;++pos) {
      const int k=slot(pos);
      const auto& m=modules[chain*3+k];
      const auto b=m.bounds;
      const auto col=colours[k];
      panel(b,k?S(names[k]):nomenclatureText("sound.chain.filter",nomen::kTitle,"FILTER"),col);
      if(pos!=2 || chain==2) {
        const float cx=b.getCentreX(),y=b.getBottom();
        g.setColour(muted);g.drawArrow({cx,y+2,cx,y+16},1.6f,7,7);
      }
      if(!m.active){dash(g,b.reduced(3),muted);continue;}
      if(!k && m.active==5)
        text(g,vowelBox(b),vowelEffective?"EFF  "+vowelLabel:vowelLabel,14,vowelEffective?col:silver,true,true);
      g.setColour(muted.withAlpha(.25f));g.fillRect(m.divider);
      if(!k && excOff)dash(g,m.common[3]->getBounds().expanded(0,3),muted);
      const auto scope=m.mini;
      box(g,scope,glass,glass,6);
      if(!capture.available) {
        text(g,scope,DisplayPrefs::reactive()?"SIGNAL UNAVAILABLE":"OFF",10,silver,false,true);
        continue;
      }
      const auto plot=scope.reduced(8,6);
      g.setColour(silver.withAlpha(.25f));
      g.drawHorizontalLine(plot.getCentreY(),plot.getX(),plot.getRight());
      for(int layer=0;layer<2;++layer){
        const auto& data=capture.shown[pos+layer];
        juce::Path trace;
        for(int i=0;i<512;++i) {
          float x=plot.getX()+plot.getWidth()*i/511.f;
          float y=plot.getCentreY()-data[i]*plot.getHeight()*.42f;
          if(i)trace.lineTo(x,y);else trace.startNewSubPath(x,y);
        }
        g.setColour(layer?col:light.withAlpha(.3f));
        g.strokePath(trace,juce::PathStrokeType(layer?2.8f:1.4f,juce::PathStrokeType::curved));
      }
    }
    if(chain==2) {
      panel(bottom,nomenclatureText("sound.chain.actions",nomen::kTitle,"OUTPUT & ACTIONS"),C(0xff7fa9e8));
      reduction.paint(g,meter);
      if(!manual)dash(g,excite.getBounds().expanded(2),muted);
      if(limOff)dash(g,safety[1]->getBounds().expanded(0,2),muted);
    }
  }
};
#endif
}  // namespace processpage
