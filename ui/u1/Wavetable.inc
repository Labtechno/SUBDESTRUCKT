namespace wtpage {
class Page final : public OpticalDisplay, public help::Provider {
  UiContext& ctx;
  LocalTabs tabs{false}, views{true};
  std::array<int,3> modes{};
  juce::ComboBox bankMenu;
  std::vector<std::string> bankIds;
  Group controls;
  std::array<int,kNumParams> owners{};
  std::array<juce::Component*,kNumParams> byId{};
  std::shared_ptr<const WtBank> bank;
  WtAxisCapabilities axes;
  MapGesture gesture;
  Reading reading;
  PrismModel prism,second;
  Illustration art;
  ParamValues v{};
  std::uint64_t revision=0;
  bool dirty=true, dual=false;
  int sub=0;
  double z=0.,dose[2]{},weight=0.;
  float peak=1.f;
  R left,right,map,grid,wave,plot,comparison,chain,rows[5],cards[3],meters[2],graphs[2],badge;
  static constexpr int effWidth=44, badgeWidth=106, badgeGap=8;
  static constexpr auto orderTitle="ORDER AND PRESERVATION";
  std::array<Pt,2> dots{};
  struct Hint { R area; const char* key; };
  std::vector<Hint> hints;
 public:
  explicit Page(UiContext& c)
    : OpticalDisplay("WAVETABLE", "W6: table position from Telemetry.observation or base parameters"),
      ctx(c),gesture(c) {
    setComponentID("u1.wavetable");
    setTitle("WAVETABLE");
    owners.fill(-1);
    addAndMakeVisible(tabs);
    addAndMakeVisible(views);
    tabs.onChange=[this](int n){ select(n); };
    views.onChange=[this](int n){modes[sub]=n; repaint(wave);};
    addAndMakeVisible(bankMenu);
    bankMenu.setTitle("Wavetable bank");
    bankMenu.setTooltip(juce::String::fromUTF8("Active bank (immutable; editing: Engineering \xe2\x80\xba Bank Laboratory)"));
    bankMenu.setComponentID("ui.sd.bank");
    help::tag(bankMenu,"ui.sd.bank",help::Gest::BankList);
    for(const auto& id:FactoryBanks::ids()) {
      bankIds.push_back(id);
      bankMenu.addItem(FactoryBanks::displayName(id),int(bankIds.size()));
    }
    bankMenu.onChange=[this]{
      const auto i=bankMenu.getSelectedId()-1;
      if (juce::isPositiveAndBelow(i,int(bankIds.size())) && bankIds[i]!=ctx.proc.currentBank())
        ctx.proc.setBank(bankIds[i]);
    };
    addControls(0,{{P::WtX,"X"},{P::WtY,"Y"},{P::WtXBound,"BOUND"},{P::WtXMorph,"MORPH"},
                   {P::WtYBound,"BOUND"},{P::WtYMorph,"MORPH"},{P::WtInterp,"INTERP"},{P::WtRender,"RENDER"}});
    addControls(1,{{P::WtZAType,"A"},{P::WtZBType,"B"},{P::WtZ,"Z"},{P::WtZADepth,"DEPTH"},
                   {P::WtZACurve,"CURVE"},{P::WtZAShape,"SHAPE"},{P::WtZBDepth,"DEPTH"},
                   {P::WtZBCurve,"CURVE"},{P::WtZBShape,"SHAPE"},{P::WtZOrder,"ORDER"},
                   {P::WtZFund,"KEEP F0"},{P::WtZGain,"GAIN CMP"}});
    addControls(2,{{P::WtCoarse,"COARSE"},{P::WtFine,"FINE"},{P::WtPhaseMode,"PH MODE"},{P::WtPhase,"PHASE"},
                   {P::WtSync,"SYNC"},{P::WtSyncSrc,"SRC"},{P::WtChar,"CHAR"},{P::WtCharMode,"PROFILE"},{P::WtLevel,"LVL"}});
    tabs.setExplicitFocusOrder(1);
    bankMenu.setExplicitFocusOrder(2);
    views.setExplicitFocusOrder(5);
    hints.reserve(36);
  }
  ~Page() override { close(); }
  S title(int i) const {return tabs.name(std::clamp(i,0,2));}
  int pageFor(P id) const { return owners[idx(id)]; }
  juce::Component* control(P id) const {return byId[idx(id)];}
  void addControls(int page,std::initializer_list<Item> items) {
    for (auto it:items) {
      const auto id=it.id;
      const auto type=paramSpec(id).type;
      if (type==ParamType::Choice || type==ParamType::Bool) {
        auto c=std::make_unique<SynapticTrack>(ctx,id);
        c->wavetableStyle(it.caption,id==P::WtZAType || id==P::WtZBType);
        controls.push_back(std::move(c));
      } else {
        auto c=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
        c->setCaption(it.caption);
        c->setVividArc(true);
        c->getProperties().set("u1Moog",id==P::WtX || id==P::WtY || id==P::WtZ || id==P::WtCoarse || id==P::WtFine || id==P::WtLevel);
        controls.push_back(std::move(c));
      }
      auto& c=*controls.back();
      owners[idx(id)]=page;
      byId[idx(id)]=&c;
      c.setComponentID(paramSpec(id).stableId);
      c.setExplicitFocusOrder(id==P::WtZAType?2:id==P::WtZBType?3:6+int(controls.size()));
      addChildComponent(c);
      c.setVisible(page==sub);
    }
  }
  void finish() {
    gesture.finish();
    for (auto& c:controls) {
      if (auto* st=dynamic_cast<SynapticTrack*>(c.get())) st->finishTurn();
      if (auto* cc=dynamic_cast<ContinuousControl*>(c.get())) cc->finishWavetableGesture();
    }
  }
  void close() {
    finish();
    reading.select(ctx.proc.telemetry().observation,0);
    dirty=true;
  }
  void visibilityChanged() override { if (!isShowing()) close(); else refresh(); }
  void select(int n) {
    if (sub==n || n<0 || n>=3) return;
    close();
    sub=n;
    // Provenance de l'afficheur. L'ordre des étapes est calculé, même si Z est mesuré.
    setTap(sub == 1 ? S::fromUTF8("computed from parameters: engine composition order (Z-CONTRACT §3). Z3: Telemetry.observation. Z5: illustration") :
           sub == 2 ? S("T2: illustration from parameters") :
                      S("W6: table position from Telemetry.observation or base parameters"));
    tabs.setCurrent(sub);
    views.setCurrent(modes[sub]);
    bankMenu.setVisible(!sub);
    for (auto& c:controls) c->setVisible(pageFor(dynamic_cast<BoundControl&>(*c).boundId())==sub);
    if (ctx.relayout) ctx.relayout();
    resized();
    refresh();
    repaint();
  }
  void syncBank() {
    for(const auto& id:UserBanks::ids()) {
      if (std::find(bankIds.begin(),bankIds.end(),id)!=bankIds.end()) continue;
      if (auto b=resolveBank(id)) {
        bankIds.push_back(id);
        bankMenu.addItem(S(b->name())+" [user]",int(bankIds.size()));
      }
    }
    const auto id=ctx.proc.currentBank();
    const auto it=std::find(bankIds.begin(),bankIds.end(),id);
    bankMenu.setSelectedId(it==bankIds.end()?0:1+int(it-bankIds.begin()),juce::dontSendNotification);
  }
  void background() {
    if (!isShowing() && (reading.profile || gesture.active)) close();
  }
  void refresh() {
    if (!isShowing()) return;
    const auto id=ctx.proc.currentBank();
    if (!bank || bank->id()!=id) {
      gesture.finish();
      bank=resolveBank(id);
      axes=bank?wavetableAxisCapabilities(*bank):WtAxisCapabilities{};
      reading.clear();
      dirty=true;
    }
    const int wanted=DisplayPrefs::reactive() && sub<2 ? 6+sub : 0;
    dirty |= wanted!=reading.profile;
    reading.select(ctx.proc.telemetry().observation,wanted);
    const auto current=ctx.proc.parameters().values();
    const bool updated=reading.update(ctx,id);
    if (!dirty && !updated && current==v && revision==ctx.modRevision) return;
    dirty=false;
    v=current;
    revision=ctx.modRevision;
    const auto choice=[this](P p){return v.choice(p);};
    if (!bank) { repaint(); return; }
    float x=v[P::WtX], y=v[P::WtY];
    const int bx=choice(P::WtXBound),by=choice(P::WtYBound);
    const auto build=[&](float a,float b){return buildPrism(*bank,a,b,bx,by,choice(P::WtXMorph),choice(P::WtYMorph));};
    const auto project=[&](float a,float b){return Pt(gridCoordinate(a,bank->nx(),bx),gridCoordinate(b,bank->ny(),by));};
    dual=false;
    if (!sub && reading.valid) {
      const auto& w=reading.data.wt;
      x=float(w.x); y=float(w.y);
      if (reading.data.spectral) {
        if (!w.b.known || (w.weight<1. && !w.a.known)) reading.clear();
        else {
          dual=w.weight<1. && (w.a.x!=w.b.x || w.a.y!=w.b.y);
          weight=w.weight;
          x=float(dual?w.a.x:w.b.x); y=float(dual?w.a.y:w.b.y);
          if (dual) {
            second=build(float(w.b.x),float(w.b.y));
            dots[1]=project(float(w.b.x),float(w.b.y));
          }
        }
      }
      if (!reading.valid) { x=v[P::WtX]; y=v[P::WtY]; }
      dots[0]=project(x,y);
      if (dual) reading.used=0;
      else if (reading.valid) reading.remember(dots[0],bx,by);
    }
    prism=build(x,y);
    if (dual) {
      for (size_t i=0;i<prism.front.size();++i)
        prism.front[i]+=float(weight)*(second.front[i]-prism.front[i]);
      for (int i=0;i<16;++i)
        prism.mag[i]=float(std::abs((1.-weight)*std::polar(double(prism.mag[i]),double(prism.phase[i]))+
                           weight*std::polar(double(second.mag[i]),double(second.phase[i]))));
    }
    peak=prism.peak;
    if (sub) {
      const bool measured=sub==1 && reading.valid && reading.data.z.type[0]==choice(types[0]) &&
                            reading.data.z.type[1]==choice(types[1]);
      z=measured?reading.data.z.value:v[P::WtZ];
      for (int i=0;i<2;++i)
        dose[i]=measured?reading.data.z.dose[i]:v[depths[i]]*response(choice(curves[i]),z);
      art.coefficients(prism,*bank);
      if (sub==1) {
        art.traces[0]=prism.front;
        art.transform(v,dose);
        auto note=orderKey(v);
        S desc="START / SPECTRAL / PHASE / READ / SHAPE. ";
        desc+=note.isEmpty()?S("Both transforms are off. ORDER has no effect."):help::line(note.toRawUTF8(),help::Lang::En);
        if (spectral()) desc+="  "+S::fromUTF8(warning);
        setDescription(desc);
      } else {
        art.tune(v,missingSource(v));
        setDescription(missingSource(v)?"FROM PLAY TO MIX / NO SOURCE":"FROM PLAY TO MIX");
      }
      art.analyse();
      for (const auto& a:art.traces) for (auto f:a) peak=std::max(peak,std::abs(f));
    } else setDescription("WAVE MAP");
    updateDotted();
    repaint();
  }
  bool spectral() const { return zSpectral(v.choice(types[0])) || zSpectral(v.choice(types[1])); }
  void updateDotted() {
    auto mark=[this](P id,bool off) {
      auto* c=control(id);
      if (bool(c->getProperties()["u1Dotted"])!=off) {
        c->getProperties().set("u1Dotted",off);
        c->repaint();
      }
    };
    auto possible=[&](P id){return v[id]>0 || ctx.modCount[idx(id)]!=0;};
    if (!sub) {
      mark(P::WtX,!axes.x); mark(P::WtY,!axes.y);
      mark(P::WtInterp,((v.choice(P::WtXMorph)==2 || v.choice(P::WtYMorph)==2) && bank->numWaves()>1)
            || (spectral() && possible(P::WtZ)));
    } else if (sub==1) {
      bool use[2]{},fund=false;
      for (int k=0;k<2;++k) {
        const int t=v.choice(types[k]);
        use[k]=t && possible(depths[k]) && possible(P::WtZ);
        mark(depths[k],!t || !possible(P::WtZ));
        mark(shapes[k],!use[k] || t<4);
        mark(curves[k],!use[k]);
        fund|=use[k] && t>=3;
      }
      mark(P::WtZOrder,!use[0] || !use[1] || zDomain(v.choice(types[0]))!=zDomain(v.choice(types[1])));
      mark(P::WtZFund,!fund); mark(P::WtZGain,!use[0] && !use[1]);
    } else {
      mark(P::WtPhase,v.choice(P::WtPhaseMode)!=2); mark(P::WtSyncSrc,!v.choice(P::WtSync));
      mark(P::WtCharMode,!possible(P::WtChar));
    }
  }
  void mouseDown(const juce::MouseEvent& e) override {
    gesture.finish();
    gesture.active=!sub && bank && grid.contains(e.getPosition()) && e.mods.isLeftButtonDown() && !e.mods.isPopupMenu();
  }
  void move(Pt at,bool snap) {
    if (!bank || grid.isEmpty()) return;
    gesture.set({axisValue((at.x-grid.getX())/grid.getWidth(),bank->nx(),v.choice(P::WtXBound),snap),
                 axisValue((at.y-grid.getY())/grid.getHeight(),bank->ny(),v.choice(P::WtYBound),snap)},axes);
    refresh();
  }
  void mouseDrag(const juce::MouseEvent& e) override {
    if (gesture.active && (gesture.drag || e.getDistanceFromDragStart()>=3)) {
      gesture.drag=true;
      move(e.position,false);
    }
  }
  void mouseUp(const juce::MouseEvent& e) override {
    if (gesture.active && !gesture.drag && grid.contains(e.getPosition())) move(e.position,true);
    gesture.finish();
  }
  static int required(int w) { return w<1290 ? 1050 : 775; }
  void resized() override {
    if (getWidth()<600 || getHeight()<500) return;
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(30));
    r.removeFromTop(7); r.removeFromBottom(4);
    const bool narrow=getWidth()<1290;
    // Deux cartes de 338 px, leur intervalle et les marges du panneau WAVE.
    const int axisPanel=2*338+10+2*14;
    const int wideLeft=(r.getWidth()-6)*700/1414;
    const int lw=narrow ? std::max(280,(r.getWidth()-6)*41/100)
                        : sub==0 ? std::min(wideLeft,r.getWidth()-6-axisPanel) : wideLeft;
    left=r.removeFromLeft(lw); r.removeFromLeft(6); right=r;
    auto a=left.reduced(14,8).withTrimmedTop(40), b=right.reduced(14,8).withTrimmedTop(40);
    if (sub!=2) {
      auto menus=a.removeFromTop(40);
      if (!sub) bankMenu.setBounds(menus);
      else {
        const int half=(menus.getWidth()-10)/2;
        if (half<290) {
          control(types[0])->setBounds(menus);
          a.removeFromTop(5);
          control(types[1])->setBounds(a.removeFromTop(40));
        } else {
          control(types[0])->setBounds(menus.removeFromLeft(half));
          control(types[1])->setBounds(menus.withTrimmedLeft(10));
        }
      }
      a.removeFromTop(8);
    }
    const int footer=narrow ? (sub==0?565:sub==1?540:580) : (sub==0?390:sub==1?396:386);
    auto lower=b.removeFromBottom(footer);
    wave=b.withTrimmedBottom(12);
    if (!sub) wave=wave.withHeight(wave.getHeight()+6);
    auto header=wave.reduced(12,9).removeFromTop(24);
    const bool tight=header.getWidth()<626;
    views.setBounds(header.withSizeKeepingCentre(288,24).withX(tight?header.getX():header.getX()+152));
    badge=(sub==1?a:wave).reduced(14,12).removeFromTop(18);
    badge.removeFromRight(sub==1 ? 106 : effWidth+badgeGap);
    badge=badge.removeFromRight(badgeWidth);
    // Garder les sélecteurs en place. Descendre les deux légendes ensemble
    // si le badge ou la largeur disponible les fait passer sous le sélecteur.
    comparison=wave.reduced(14,12).removeFromTop(18).withTrimmedRight(effWidth);
    if (sub==2 && !tight) comparison.setRight(badge.getX()-badgeGap);
    const int columnWidth=tight?76:sub==1?86:57;
    const bool secondLine=tight || (sub && comparison.getRight()-2*columnWidth<views.getRight());
    if (secondLine) comparison.translate(0,24);
    comparison=comparison.removeFromRight(2*columnWidth);
    plot=wave.reduced(20,18).withTrimmedTop(secondLine?46:22);
    lower.removeFromTop(8);
    auto place=[this](P id,R area,int w,int h) {
      control(id)->setBounds(area.withSizeKeepingCentre(std::min(area.getWidth(),w),std::min(area.getHeight(),h)));
    };
    if (!sub) {
      map=a.withTrimmedLeft(38).withTrimmedBottom(82);
      grid=map.reduced(10,12).withTrimmedTop(30);
      const int y=narrow?390:196;
      auto axesArea=lower.removeFromTop(y);
      const auto optionWidth=[](P id) {
        const auto font=day::painter().font(11.5f,day::Face::bold);
        float width=0.f;
        for (int k=0;k<choiceCount(id);++k)
          width=std::max(width,juce::GlyphArrangement::getStringWidth(font,S(choiceLabel(id,k)).toUpperCase()));
        return 52+static_cast<int>(std::ceil(width));
      };
      const int boundW=std::max(optionWidth(P::WtXBound),optionWidth(P::WtYBound));
      const int morphW=std::max(optionWidth(P::WtXMorph),optionWidth(P::WtYMorph));
      const int gap=std::clamp(axesArea.getWidth()-2*(124+boundW+morphW),4,10);
      cards[0]=narrow?axesArea.removeFromTop(191):axesArea.removeFromLeft((axesArea.getWidth()-gap)/2);
      cards[1]=narrow?axesArea.withTrimmedTop(8):axesArea.withTrimmedLeft(gap);
      cards[2]=lower.withTrimmedTop(10).withHeight(92);
      for (int i=0;i<2;++i) {
        // Les libellés actifs sont en gras. Conserver 124 px pour le bouton X/Y.
        auto body=cards[i].reduced(0,4).withTrimmedTop(23);
        const int knobW=std::min(134,body.getWidth()-boundW-morphW);
        place(i?P::WtY:P::WtX,body.removeFromLeft(knobW),132,162);
        place(i?P::WtYBound:P::WtXBound,body.removeFromLeft(boundW),boundW,88);
        place(i?P::WtYMorph:P::WtXMorph,body,128,88);
      }
      auto pair=cards[2].withTrimmedLeft(161);
      place(P::WtInterp,pair.removeFromLeft(pair.getWidth()/2),114,76);
      place(P::WtRender,pair,114,76);
    } else {
      chain=a;
      auto stages=a.reduced(14,14).withTrimmedTop(a.getWidth()<500?52:30);
      for (int i=0;i<5;++i) {
        rows[i]=stages.removeFromTop((stages.getHeight()-(4-i)*12)/(5-i));
        stages.removeFromTop(12);
      }
      if (sub==1) {
        cards[0]=lower.removeFromTop(narrow?355:220);
        cards[1]=lower.withTrimmedTop(10).withHeight(90);
        auto body=cards[0].reduced(6,5).withTrimmedTop(22);
        auto dial=narrow?body.removeFromTop(136):body.removeFromLeft(136);
        place(P::WtZ,dial,132,165);
        for (int k=0;k<2;++k) {
          auto row=body.removeFromTop(body.getHeight()/(2-k));
          place(shapes[k],row.removeFromRight(76),74,90);
          graphs[k]=row.removeFromRight(66).reduced(3,18);
          place(curves[k],row.removeFromRight(158),157,90);
          place(depths[k],row.removeFromRight(76),74,90);
          meters[k]=row.reduced(4,23);
        }
        // Garder les ancrages de référence si le premier cadre dégage déjà le titre.
        const int titleEnd=10+static_cast<int>(std::ceil(juce::GlyphArrangement::getStringWidth(
            day::painter().font(13,day::Face::bold,0.f),orderTitle)));
        constexpr int interval=7, trackWidth=104;
        auto order=cards[1].withTrimmedLeft(162);
        const int first=162+(order.getWidth()/3-trackWidth)/2;
        if (first<titleEnd+interval) order=cards[1].withTrimmedLeft(titleEnd+interval);
        for (int i=0;i<3;++i)
          place(i==0?P::WtZOrder:i==1?P::WtZFund:P::WtZGain,order.removeFromLeft(order.getWidth()/(3-i)),trackWidth,80);
      } else {
        auto area=lower.withHeight(narrow?544:306);
        if (narrow) {
          cards[0]=area.removeFromTop(195);
          area.removeFromTop(10);
        } else {
          cards[0]=area.removeFromLeft(167); area.removeFromLeft(10);
        }
        cards[1]=area.removeFromLeft((area.getWidth()-10)/2);
        cards[2]=area.withTrimmedLeft(10);
        auto tune=cards[0].withTrimmedTop(25);
        place(P::WtCoarse,narrow?tune.removeFromLeft(tune.getWidth()/2):tune.removeFromTop(tune.getHeight()/2),140,139);
        place(P::WtFine,tune,140,139);
        auto sync=cards[1].reduced(5,3).withTrimmedTop(24);
        auto start=sync.removeFromTop(sync.getHeight()/2);
        place(P::WtPhase,start.removeFromRight(78),76,90);
        place(P::WtPhaseMode,start,150,96);
        place(P::WtSync,sync.removeFromLeft(92),91,86);
        place(P::WtSyncSrc,sync,136,105);
        auto character=cards[2].reduced(4,3).withTrimmedTop(24);
        auto profile=character.removeFromTop(113);
        place(P::WtChar,profile.removeFromLeft(75),74,92);
        place(P::WtCharMode,profile,175,95);
        place(P::WtLevel,character,146,153);
      }
    }
    setHints();
  }
  void setHints() {
    hints.clear();
    auto hint=[this](R r,const char* key){hints.push_back({r,key});};
    if (!sub) {
      hint(map.withHeight(38).withTrimmedRight(136),"size");
      hint(map.withHeight(38),"position");
      hint(grid,"cell"); hint(map,"map");
      hint(left,"edges");
      hint(wave.withHeight(34),"views");
    } else {
      hint(badge,"illustration");
      if (sub==1) {
        const char* names[]={"start","spectral","phase","read","shape"};
        for (int i=0;i<5;++i) {
          hint(rows[i].withTrimmedLeft(rows[i].getWidth()*2/3),"slots");
          hint(rows[i],names[i]);
        }
        hint(chain.withHeight(36).withLeft(chain.getRight()-116),"dose");
        hint(chain,"chain");hint(cards[0],"meter");hint(cards[1],"order");
      } else {
        const char* names[]={"tuning","restart","sync","character","level"};
        for (int i=0;i<5;++i) hint(rows[i],names[i]);
        hint(chain.withHeight(36).withLeft(chain.getRight()-116),"values");
        hint(chain,"stages");
        for (auto r:cards) hint(r,"conditions");
      }
    }
  }
  static float strength(const PrismModel& m,int n) {
    float sum=0.f;
    for (int k=0;k<4;++k) if (m.waves[k]==n) sum+=m.weights[k];
    return sum;
  }
  bool helpAt(juce::Point<int> at,help::Lang lang,help::Spot& s) const override {
    S key;
    for (const auto& h:hints) if (h.area.contains(at)) {key=h.key;break;}
    if (!sub && grid.contains(at) && bank) {
      if (grid.isEmpty()) return false;
      const auto p=baseDot();
      // Même cellule et même mélange que dans le dessin. Les repères BASE et EFF
      // conservent leur priorité sur la bulle des cases voisines.
      const int nx=bank->nx(), ny=bank->ny();
      const int i=((at.x-grid.getX()+1)*nx-1)/grid.getWidth();
      const int j=((at.y-grid.getY()+1)*ny-1)/grid.getHeight();
      const float mix=dual?float(weight):0.f;
      const float amount=strength(prism,j*nx+i)*(1-mix)+mix*strength(second,j*nx+i);
      if (amount>0.f && amount<1.f) key="blend";
      if (p.getDistanceFrom(at.toFloat())<24.f) key="map";
      else if (reading.valid && point(dots[0]).getDistanceFrom(at.toFloat())<12.f) key="position";
    }
    if (!sub && key=="map") s.gest=help::Gest::WaveMap;
    if (sub==1 && chain.contains(at) && key!="illustration") {
      const auto note=orderKey(v);
      if (note.isEmpty() && (key=="chain" || key=="slots")) key="off";
      else if (key=="chain") s.states.add(help::line(note.toRawUTF8(),lang));
      if (rows[1].contains(at) && spectral()) {
        key="warning";
        s.states.add(S::fromUTF8(warning));
      }
    }
    if (sub==2 && key=="sync" && missingSource(v)) key="source";
    if (key.isEmpty() && wave.contains(at)) key=sub==1?"compare":sub==2?"result":modes[sub]==1?"harmonics":modes[sub]==2?"prism":"wave";
    if (key.isEmpty()) return false;
    s.ref="ui.u1.wt."+key;
    return true;
  }
  Pt point(Pt p) const {return {grid.getX()+grid.getWidth()*p.x,grid.getY()+grid.getHeight()*p.y};}
  Pt baseDot() const {
    return point({gridCoordinate(v[P::WtX],bank->nx(),v.choice(P::WtXBound)),
                  gridCoordinate(v[P::WtY],bank->ny(),v.choice(P::WtYBound))});
  }
  void paintOverChildren(G& g) override {
    for (auto& c:controls)
      if (c->isVisible() && bool(c->getProperties()["u1Dotted"])) dash(g,c->getBounds(),day::titanium);
  }
  void paint(G& g) override;
};
}
namespace wtpage {
void Page::paint(G& g) {
  if (left.isEmpty()) return;
  const char* heading[]={"TABLE","TRANSFORMS","FROM PLAY TO MIX"};
  const char* lead[]={"choose the table, find your place in it","choose A and B, see where they act","what each group of settings does"};
  const char* heard[]={"what you hear at this position","what you hear after Z","what you hear, tuned and levelled"};
  auto panel=[&](R rect,S name,S description) {
    box(g,rect,light,day::titanium,8);
    auto h=rect.reduced(14,9).removeFromTop(25);
    g.setColour(day::cyan);g.fillRoundedRectangle(h.removeFromLeft(4).toFloat().reduced(0,3),2.f);
    h.removeFromLeft(7);
    int w=juce::roundToInt(juce::GlyphArrangement::getStringWidth(day::painter().font(20,day::Face::bold,0),name))+10;
    text(g,h.removeFromLeft(w),name,20,ink,true);
    if (juce::GlyphArrangement::getStringWidth(day::painter().font(12,day::Face::label,0),description)>h.getWidth())
      text(g,rect.reduced(14,0).withTrimmedTop(30).withHeight(16),description,12,muted);
    else text(g,h,description,12,muted);
    g.setColour(silver);
    g.drawHorizontalLine(rect.getY()+46,rect.getX()+14,rect.getRight()-14);
  };
  panel(left,heading[sub],lead[sub]); panel(right,"WAVE",heard[sub]);
  auto screen=[&](R rect) {
    box(g,rect,silver,muted,9);
    box(g,rect.reduced(4),glass,day::smoke,6);
    auto top=rect.reduced(5);
    g.setColour(juce::Colours::white.withAlpha(.065f));
    g.fillRoundedRectangle(top.removeFromTop(top.getHeight()/2).toFloat(),5.f);
  };
  auto card=[&](R rect,S label,bool inlineTitle=false) {
    box(g,rect,paper,day::titanium,6);
    text(g,rect.reduced(10,4).withHeight(18),label,13,ink,true);
    if (!inlineTitle) {
      g.setColour(silver);g.drawHorizontalLine(rect.getY()+25,rect.getX()+8,rect.getRight()-8);
    }
  };
  auto meter=[&](R area,double amount) {
    box(g,area,muted,muted,2);
    g.setColour(day::cyan);
    g.fillRoundedRectangle(area.withWidth(juce::roundToInt(area.getWidth()*std::clamp(amount,0.,1.))).toFloat(),2.f);
  };
  auto slot=[&](R r,int k,bool showDose) {
    const auto t=v.choice(types[k]);
    box(g,r,glass,t?day::cyan:silver,5);
    auto b=r.reduced(6,4);
    auto label=b.removeFromLeft(20).withSizeKeepingCentre(18,18);
    g.setColour(t?day::cyan:silver);g.fillEllipse(label.toFloat());
    text(g,label,k?"B":"A",12,ink,true,true);
    auto name=S(choiceLabel(types[k],t)).toUpperCase();
    if (showDose) meter(b.removeFromBottom(4),dose[k]);
    g.setColour(light);g.setFont(day::painter().font(10.5f,day::Face::bold,0));
    g.drawFittedText(name,b,juce::Justification::centred,2,1.f);
  };
  auto state=[&](R area,bool live) {
    box(g,area,glass,live?day::cyan:silver,3);
    text(g,area,"EFF",10,live?day::cyan:silver,true,true);
  };
  screen(wave);
  const bool tight=wave.getWidth()<650;
  auto wh=wave.reduced(14,12).removeFromTop(18);
  if (!tight) text(g,wh,S::fromUTF8("WAVE › HARMONICS"),11,silver,true);
  state(wh.removeFromRight(effWidth),reading.valid);
  if (sub) {
    auto compare=comparison;
    const int w=compare.getWidth()/2;
    for (int i=1;i>=0;--i) {
      auto r=compare.removeFromRight(w);
      g.setColour(i?day::cyan:silver);
      g.fillRect(r.removeFromLeft(12).withSizeKeepingCentre(10,2));
      text(g,r,(i?S(" AFTER"):S(" BEFORE"))+(sub==1?" Z":""),10,i?day::cyan:silver,true);
    }
  }
  g.setColour(silver.withAlpha(.14f));
  for (int k=1;k<8;++k) g.drawVerticalLine(plot.getX()+plot.getWidth()*k/8,plot.getY(),plot.getBottom());
  g.drawHorizontalLine(plot.getCentreY(),plot.getX(),plot.getRight());
  if (!bank) return;
  {
    juce::Graphics::ScopedSaveState save(g);g.reduceClipRegion(plot.expanded(2));
    const auto& waveData=sub?art.traces[4]:prism.front;
    if (modes[sub]==1) {
      const auto& mag=sub?art.amplitudes:prism.mag;
      float max=.001f;
      for (int i=0;i<16;++i) max=std::max({max,mag[i],prism.mag[i]});
      for (int i=0;i<16;++i) {
        auto bar=R(plot.getX()+i*plot.getWidth()/16,plot.getY(),plot.getWidth()/16,plot.getHeight()).reduced(3,8);
        for (int j=sub?0:1;j<2;++j) {
          const int height=juce::roundToInt((j?mag:prism.mag)[i]*bar.getHeight()/max);
          g.setColour(j?day::cyan:silver);
          auto col=bar.reduced(j && sub?4:0,0);
          g.fillRect(col.removeFromBottom(height));
        }
      }
    } else {
      auto face=plot;
      if (modes[sub]==2) {
        face=plot.withTrimmedTop(plot.getHeight()/3).withTrimmedRight(plot.getWidth()/4);
        for (int i=16;i>=1;--i) {
          Illustration::Trace h{};
          const float amp=(sub?art.amplitudes:prism.mag)[i-1];
          for (int n=0;n<PrismModel::kPoints;++n)
            h[n]=amp*std::cos(float(i*n)*juce::MathConstants<float>::twoPi/128.f+prism.phase[i-1]);
          trace(g,face.translated(i*plot.getWidth()/64,-i*plot.getHeight()/48),h,day::cyan.withAlpha(.42f),1,peak);
        }
      }
      if (sub) trace(g,face,prism.front,silver.withAlpha(.68f),1.6f,peak);
      trace(g,face,waveData,day::cyan.withAlpha(.13f),7,peak);
      trace(g,face,waveData,day::cyan,2.2f,peak);
    }
  }
  if (!sub) {
    card(cards[0],"X AXIS");card(cards[1],"Y AXIS");card(cards[2],"TABLE READ",true);
    screen(map);
    auto header=map.reduced(14,12).removeFromTop(18);
    state(header.removeFromRight(44),reading.valid);
    text(g,header.removeFromRight(48),"BASE",10,day::cyan,true,true);
    const int nx=bank->nx(),ny=bank->ny();
    text(g,header,"WAVE MAP   "+S(nx)+S::fromUTF8(" × ")+S(ny),11,silver,true);
    for (int i=0;i<2;++i) {
      const bool useful=i?axes.y:axes.x;
      const int mode=v.choice(i?P::WtYBound:P::WtXBound);
      auto start=i?Pt(map.getX()-18,map.getY()):Pt(map.getX(),map.getBottom()+13);
      auto end=i?Pt(start.x,map.getBottom()):Pt(map.getRight(),start.y);
      auto scale=i?Pt(0,1):Pt(1,0);
      auto cross=i?Pt(1,0):Pt(0,1);
      const auto color=useful?juce::Colour(0xff008b87):day::titanium;
      g.setColour(color);
      if (useful) g.drawArrow({start,end},1.6f,7,9);
      else {const float dashes[]{3,3};g.drawDashedLine({start,end},dashes,2);}
      for (auto at:{start-scale*5,end+scale*5}) {
        if (!mode) g.drawLine({at-cross*8,at+cross*8},2);
        else if (mode==1) g.drawEllipse(at.x-4,at.y-4,8,8,1.5f);
        else {g.drawLine({at-cross*7,at+scale*4},1.5f);g.drawLine({at+cross*7,at+scale*4},1.5f);}
      }
      text(g,i?R(left.getX()+4,map.getCentreY()-9,23,18):R(map.getCentreX()-10,map.getBottom()+18,20,18),
           i?"Y":"X",14,color,true,true);
    }
    for (int j=0;j<ny;++j) for (int i=0;i<nx;++i) {
      const int n=j*nx+i;
      const float mix=dual?float(weight):0;
      const float intensity=strength(prism,n)*(1-mix)+mix*strength(second,n);
      auto r=R::leftTopRightBottom(grid.getX()+grid.getWidth()*i/nx,grid.getY()+grid.getHeight()*j/ny,
            grid.getX()+grid.getWidth()*(i+1)/nx,grid.getY()+grid.getHeight()*(j+1)/ny).reduced(nx>16?1:2,2);
      const bool led=nx>16 || r.getWidth()<30 || r.getHeight()<30;
      box(g,r,day::smoke.interpolatedWith(day::cyan,intensity*(led?.93f:.22f)),
          day::smoke.interpolatedWith(day::cyan,intensity),led?1:4);
      if (!led) {
        auto a=r.reduced(6,5);
        juce::Path path;
        for (int t=0;t<=96;++t) {
          const float x=a.getX()+t*a.getWidth()/96.f;
          const float y=a.getCentreY()-float(bank->sample(n,0,(t*2048/48)%2048))*a.getHeight()*.42f;
          if (!t) path.startNewSubPath(x,y); else path.lineTo(x,y);
        }
        g.setColour(silver.withAlpha(.47f).interpolatedWith(day::cyan,intensity));
        g.strokePath(path,juce::PathStrokeType(1.3f));
      }
    }
    if (reading.valid) {
      for (size_t i=1;i<reading.used;++i) {
        g.setColour(day::cyan.withAlpha(.55f*float(i)/reading.used));
        g.drawLine({point(reading.trail[i-1]),point(reading.trail[i])},2.f);
      }
      for (int k=0;k<(dual?2:1);++k) {
        auto p=point(dots[k]); const float alpha=dual?float(k?weight:1.-weight):1.f;
        g.setColour(day::cyan.withAlpha(.28f*alpha));g.fillEllipse(p.x-10,p.y-10,20,20);
        g.setColour(day::cyan.withAlpha(alpha));g.fillEllipse(p.x-5,p.y-5,10,10);
      }
    }
    mascot(g,baseDot());
  } else {
    screen(chain);
    auto header=chain.reduced(14,12).removeFromTop(18);
    state(header.removeFromRight(44),reading.valid);
    text(g,header.removeFromRight(48),"BASE",10,day::cyan,true,true);
    text(g,header,sub==1?nomenclatureText("sound.wtz.order.chain",nomen::kOut,"Z CHAIN"):S("STAGES"),11,silver,true);
    auto extra=header.withTrimmedLeft(78);
    if (sub==1) extra.removeFromRight(126);
    if (extra.getWidth()<145) extra=header.translated(0,21);
    text(g,extra,sub==1?nomenclatureText("sound.wtz.order.engine",nomen::kOut,"ACTUAL ENGINE ORDER"):S("ENGINE ORDER"),10,silver,true);
    box(g,badge,juce::Colour(0xff493723),glass,4);dash(g,badge,gold);
    text(g,badge,"ILLUSTRATION",10.5f,gold,true,true);
    const char* stages[]={"START","SPECTRAL","PHASE","READ","SHAPE","TUNING","START","SYNC","CHARACTER","LEVEL"};
    const char* hintsText[]={"the wave at position X, Y","acts on the harmonics","acts on the phase of the wave",
        "INTERP and RENDER (TABLE & POSITION tab)","acts on the shape (folding)","pitch: COARSE and FINE",
        "where the wave restarts on each note","realigned to another wave","the grain: CHAR and PROFILE","the amount sent to the mix"};
    for (int i=0;i<5;++i) {
      const int index=i+(sub==1?0:5);
      auto r=rows[i].withTrimmedLeft(21);
      const int a=zDomain(v.choice(types[0])), b=zDomain(v.choice(types[1]));
      const bool on=sub==1 ? i==0 || i==3 || (a==i-1 && dose[0]>0.) || (b==i-1 && dose[1]>0.) :
         i==0 ? (v[P::WtCoarse]!=0 || v[P::WtFine]!=0) : i==3 ? v[P::WtChar]>0 : i==4 && v[P::WtLevel]!=1.f;
      box(g,r,on?juce::Colour(0xff39636a):day::smoke,on?day::cyan:day::smoke,5);
      const int x=rows[i].getX()+4,y=r.getCentreY();
      g.setColour(on?day::cyan:silver);g.drawEllipse(float(x-4),float(y-4),8,8,1.4f);
      if (on) g.fillEllipse(x-3,y-3,6,6);
      if (i<4) g.drawArrow({float(x),float(y+7),float(x),float(rows[i+1].getCentreY()-8)},1.4f,6,7);
      auto inner=r.reduced(10,6);
      const bool compact=inner.getWidth()<458;
      R info=compact?inner.removeFromTop(53):inner.removeFromLeft(184);
      auto values=inner.removeFromRight(160);
      text(g,info.withHeight(19).withY(info.getCentreY()-22),stages[index],14,on?light:silver,true);
      g.setFont(day::painter().font(11,day::Face::label,0));g.setColour(silver);
      g.drawFittedText(hintsText[index],info.withTop(info.getCentreY()-3).withHeight(29),juce::Justification::topLeft,2,1.f);
      if (index==1 && spectral())
        text(g,info.withY(info.getCentreY()+12).withHeight(15),"very fast modulation smoothed",11,light);
      if (inner.getWidth()>8) {
        auto plotArea=inner.reduced(5,2);
        if (i) trace(g,plotArea,art.traces[i-1],silver.withAlpha(.44f),1.1f,peak);
        trace(g,plotArea,art.traces[i],on?day::cyan:silver,1.5f,peak);
      }
      if (sub==1) {
        const int stage=i-1;
        if (i==0 && a<0 && b<0) text(g,values,"A AND B OFF",12,silver,true,true);
        if (stage<0 || i==3) continue;
        const bool same=a==stage && b==stage;
        if (a==stage || b==stage) {
          auto stack=values.withSizeKeepingCentre(values.getWidth(),same?80:44);
          if (same) {
            const int first=v.choice(P::WtZOrder);
            slot(stack.removeFromTop(38),first,true);
            slot(stack.removeFromBottom(38),1-first,true);
          } else slot(stack,a==stage?0:1,true);
        } else {
          dash(g,values,silver);
          juce::StringArray list;
          for (int j=1;j<=8;++j) if (zDomain(j)==stage) list.add(choiceLabel(types[0],j));
          g.setFont(day::painter().font(10.5f));g.setColour(silver);
          g.drawFittedText(list.joinIntoString("\n"),values.reduced(2),juce::Justification::centred,5,1.f);
        }
      } else {
        const auto label=[&](P id){return S(choiceLabel(id,v.choice(id)));};
        S name,detail;
        if (!i) {
          name=displayValue(P::WtCoarse,v[P::WtCoarse])+"  "+displayValue(P::WtFine,v[P::WtFine]);
          if (v[P::WtCoarse]==7 && !v[P::WtFine]) detail="a fifth above";
        } else if (i==1) {
          name=label(P::WtPhaseMode);
          if (v.choice(P::WtPhaseMode)==2) { name+="  "+S(v[P::WtPhase],2);detail="restarts at the same point"; }
        } else if (i==2) {
          if (!v.choice(P::WtSync)) {name="Hard / Soft";detail="source: Internal, OP1 to OP4";}
          else { name=label(P::WtSync)+" / "+label(P::WtSyncSrc);if (missingSource(v)) detail="NO SOURCE"; }
        } else if (i==3) name=label(P::WtCharMode).toUpperCase();
        else name="LVL  "+displayValue(P::WtLevel,v[P::WtLevel]);
        auto labelBox=values.withSizeKeepingCentre(values.getWidth(),48);
        if ((i==2 && (!v.choice(P::WtSync) || missingSource(v))) || (i==3 && !v[P::WtChar])) dash(g,labelBox,silver);
        text(g,labelBox.removeFromTop(25),name,12,light,true,true);
        if (detail.isNotEmpty()) text(g,labelBox,detail,10.5f,silver,false,true);
        if (i>=3) meter(labelBox.reduced(12,9),v[i==3?P::WtChar:P::WtLevel]);
      }
    }
    if (sub==1) {
      card(cards[0],"AMOUNT BY Z");card(cards[1],orderTitle,true);
      for (int k=0;k<2;++k) {
        slot(meters[k],k,true);
        auto r=graphs[k];
        box(g,r,day::ceramic,silver,3);
        auto p=[&](double x){return Pt(float(r.getX()+x*r.getWidth()),float(r.getBottom()-response(v.choice(curves[k]),x)*r.getHeight()));};
        juce::Path path;path.startNewSubPath(p(0));
        for (int i=1;i<=48;++i) path.lineTo(p(i/48.));
        g.setColour(juce::Colour(0xff008783));g.strokePath(path,juce::PathStrokeType(1.5f));
        const auto dot=p(z);g.setColour(day::cyan);g.fillEllipse(dot.x-3,dot.y-3,6,6);
      }
    } else {card(cards[0],"TUNING");card(cards[1],"START AND SYNC");card(cards[2],"CHARACTER AND LEVEL");}
  }
}
} // namespace wtpage
