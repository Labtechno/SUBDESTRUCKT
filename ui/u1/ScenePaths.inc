// Inclus dans fmpage. Le même tracé privé reçoit les positions de la souris et du clavier.
struct Stroke {
  using Mix=Stage::Mix;
  std::array<Mix,4096> points{};
  int count=0;
  Mix cursor{};
  void append(Mix m) {
    cursor=m;
    if(count && m.pan==points[count-1].pan && m.level==points[count-1].level) return;
    if(count==int(points.size())) {
      int n=1;
      for(int i=2;i<count-1;i+=2) points[n++]=points[i];
      points[n++]=points[count-1];
      count=n;
    }
    points[count++]=m;
  }
  static Mix decode(ScenePaths::Point p) { return {p.pan/16384.f-1,p.level/32768.f}; }
  static std::uint16_t code(double x) {
    return std::uint16_t(std::floor(.5+32768*std::clamp(x,0.,1.)));
  }
  bool close(Stage stage,ScenePaths::Loop& output) const {
    if(count<2) return false;
    double pixels=0;
    std::array<double,4097> distance{};
    for(int i=1;i<=count;++i) {
      auto a=points[i-1], b=points[i%count];
      if(i<count) {
        auto u=stage.project(a),v=stage.project(b);
        pixels+=std::hypot(u.x-v.x,u.y-v.y);
      }
      distance[i]=distance[i-1]+std::hypot((double(a.pan)-b.pan)/2,double(a.level)-b.level);
    }
    if(pixels<4 || distance[count]<=0) return false;
    int j=1;
    for(int i=0;i<256;++i) {
      const auto target=distance[count]*i/256.;
      while(j<count && distance[j]<target) ++j;
      auto a=points[j-1],b=points[j%count];
      const double u=(target-distance[j-1])/(distance[j]-distance[j-1]);
      output[i]={code((1+a.pan*(1-u)+b.pan*u)/2),code(a.level*(1-u)+b.level*u)};
    }
    return true;
  }
};

class PathStrip final : public juce::Component {
  using Key=juce::KeyPress;
  enum Item { Op, Draw, Clear, Speed, Sync, Start, Total };
  struct Button final : juce::Component, public help::Provider {
    PathStrip& bar;
    Item id;
    Button(PathStrip& b,Item k):bar(b),id(k) {
      setWantsKeyboardFocus(true);
      setExplicitFocusOrder(int(id)+1);
      setComponentID("paths."+S(int(id)));
    }
    void paint(G& g) override { bar.draw(g,*this); }
    bool helpAt(juce::Point<int>,help::Lang,help::Spot& s) const override {
      constexpr const char* keys[]{"op","draw","clear","speed","sync","start"};
      s.ref="ui.paths."+S(keys[id]);
      return true;
    }
    void mouseDown(const juce::MouseEvent& e) override {
      if(e.mods.isPopupMenu()) { if(id==Speed) bar.menu(); return; }
      if(!e.mods.isLeftButtonDown()) return;
      grabKeyboardFocus();
      if(id==Speed) bar.beginSpeed();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
      if(id==Speed) bar.drag(e.getDistanceFromDragStartY(),e.mods.isShiftDown());
    }
    void mouseUp(const juce::MouseEvent& e) override {
      if(id==Speed) { bar.endSpeed(true);return; }
      if(e.mods.isPopupMenu() || !e.mods.isLeftButtonDown() || !getLocalBounds().contains(e.getPosition()))return;
      bar.click(id,e.x,getWidth());
    }
    bool keyPressed(const Key& key) override { return bar.key(id,key); }
    void focusGained(FocusChangeType) override { bar.announce(); repaint(); }
    void focusLost(FocusChangeType) override {
      if(id==Speed) bar.endSpeed(false);
      if(id==Draw && bar.armed) bar.cancelDrawing();
      repaint();
    }
  };
  UiContext& ctx;
  Button buttons[Total]{{*this,Op},{*this,Draw},{*this,Clear},{*this,Speed},{*this,Sync},{*this,Start}};
  juce::TextEditor editor;
  ScenePaths before{};
  int previousY=0;
  double turn=0;
  bool turning=false;
  std::uint64_t projectAtStart=0;
  void changed() {
    buttons[Clear].setEnabled(data.has(selected));
    announce();
    repaint();
    if(invalidate) invalidate();
  }
  void announce() {
    auto title=name(selected)+(data.has(selected)?" with path":" without path");
    const auto pos=armed?stroke.cursor:position?position():Stage::Mix{};
    auto coordinates=" PAN "+S(pos.pan,3)+" LVL "+S(pos.level,3);
    buttons[Op].setTitle(title+coordinates);
    buttons[Draw].setTitle((armed?"Drawing ":"Draw path for ")+title+coordinates);
    buttons[Clear].setTitle("Clear path for "+name(selected));
    buttons[Speed].setTitle("Speed "+duration());
    buttons[Sync].setTitle(data.sync()?"Sync on":"Sync off");
    buttons[Start].setTitle(data.restart()?"Start B":"Start A");
  }
  bool current() const {
    std::uint64_t now;
    ctx.proc.scenePaths(now);
    return now==revision && (!armed || projectAtStart==ctx.proc.engine().tensorRevision());
  }
  void write(const ScenePaths& next,bool preview=false) {
    if(!ctx.proc.editPaths(next,revision,preview)) { refresh(); return; }
    auto stored=ctx.proc.scenePaths(revision);
    data=preview?next:stored;
    changed();
  }
  void click(Item id,int x,int width) {
    refresh();
    if(id==Op) choose(std::clamp(x*4/width,0,3));
    if(id==Draw) {
      if(armed) { cancelDrawing();return; }
      armed=true;
      projectAtStart=ctx.proc.engine().tensorRevision();
      stroke.count=0;
      stroke.cursor=position();
      changed();
      return;
    }
    if(id==Op) return;
    cancelDrawing();
    auto next=data;
    if(id==Clear) {
      next.mask&=std::uint8_t(~(1u<<selected));
      next.loops[selected]={};
    }
    if(id==Sync) next.flags^=1;
    if(id==Start) {
      const int label=width>2?38:0;
      if(x<label) return;
      next.flags=std::uint8_t((next.flags&1)|(x-label<(width-label)/2?0:2));
    }
    if(next!=data) write(next);
  }
  static double normalized(const ScenePaths& p) {
    if(p.sync()) return p.division/16.;
    const double s=p.micros/1.e6;
    return s<=10 ? .5*std::log(s/.06)/std::log(10/.06) : .5+.5*std::log(s/10)/std::log(30.);
  }
  static ScenePaths speed(ScenePaths next,double x) {
    x=std::clamp(x,0.,1.);
    if(next.sync()) next.division=std::uint8_t(std::round(x*16));
    else next.micros=std::uint32_t(std::round(x<=.5 ? 60000.*std::pow(10/.06,2*x)
                                                     : 1.e7*std::pow(30.,2*x-1)));
    return next;
  }
  static S division(int k) {
    return (k<5?"1/"+S(32>>k):S(int(ScenePaths::bars[k])))+(k<=5?" bar":" bars");
  }
  S duration() const {
    if(data.sync()) return division(data.division);
    if(data.micros<1000000) return S(data.micros/1000.,1)+" ms";
    if(data.micros>=60000000) return S(data.micros/6.e7,2)+" min";
    return S(data.micros/1.e6,2)+" s";
  }
  void beginSpeed() {
    cancelDrawing();
    refresh();
    before=data;
    turn=normalized(data);
    previousY=0;
    turning=true;
  }
  void drag(int y,bool shift) {
    if(!turning) return;
    turn=std::clamp(turn+(previousY-y)/(shift&&!before.sync()?2200.:220.),0.,1.);
    previousY=y;
    auto next=speed(before,turn);
    if(data!=next) write(next,true);
  }
  void endSpeed(bool commit) {
    if(!turning) return;
    turning=false;
    write(commit?data:before);
  }
  void menu() {
    if(!data.sync())return;
    juce::PopupMenu options;
    for(int n=0;n<17;++n) options.addItem(n+1,division(n),true,n==data.division);
    options.showMenuAsync(juce::PopupMenu::Options{}.withTargetComponent(&buttons[Speed]),
      [safe=juce::Component::SafePointer<PathStrip>(this),rev=revision](int result) {
        if(safe && safe->isShowing() && result && rev==safe->revision && safe->current())
          safe->write(speed(safe->data,(result-1)/16.));
      });
  }
  void enterTime() {
    editor.setText(S(data.micros/1.e6,6)+" s",false);
    editor.setVisible(true);
    editor.toFront(true);
    editor.grabKeyboardFocus();
    editor.selectAll();
  }
  void acceptTime() {
    auto entry=editor.getText().trim().toLowerCase().replaceCharacter(',','.');
    double scale=1.e6;
    if(entry.endsWith("min")) { scale=6.e7; entry=entry.dropLastCharacters(3); }
    else if(entry.endsWith("ms")) { scale=1000; entry=entry.dropLastCharacters(2); }
    else if(entry.endsWith("s")) entry=entry.dropLastCharacters(1);
    entry=entry.trim();
    const double value=entry.getDoubleValue()*scale;
    if(!entry.containsOnly("0123456789.") || entry.lastIndexOfChar('.')!=entry.indexOfChar('.') ||
       !(value>=60000 && value<=300000000)) { editor.selectAll();return; }
    editor.setVisible(false);
    auto next=data;
    next.micros=std::uint32_t(std::round(value));
    write(next);
    buttons[Speed].grabKeyboardFocus();
  }
  bool key(Item id,const Key& key) {
    const int k=key.getKeyCode();
    const bool enter=k==Key::returnKey, space=k==Key::spaceKey;
    int step=(k==Key::rightKey || k==Key::upKey)?1:(k==Key::leftKey || k==Key::downKey)?-1:0;
    if(k==Key::escapeKey) { cancel(); return true; }
    if(id==Draw && armed) {
      if(enter) { close();return true; }
      if(space) { stroke.append(stroke.cursor); changed();return true; }
      if(k==Key::backspaceKey) {
        if(stroke.count) --stroke.count;
        stroke.cursor=stroke.count?stroke.points[stroke.count-1]:position();
        changed();return true;
      }
      if(!step) return false;
      const float delta=step/(key.getModifiers().isShiftDown()?256.f:64.f);
      auto& p=stroke.cursor;
      if(k==Key::rightKey || k==Key::leftKey) p.pan=std::clamp(p.pan+2*delta,-1.f,1.f);
      else p.level=std::clamp(p.level-delta,0.f,1.f);
      changed();
      return true;
    }
    if(id==Speed) {
      if(enter && !data.sync()) enterTime();
      else if(step) write(speed(data,normalized(data)+step/(data.sync()?16.:key.getModifiers().isShiftDown()?1000.:100.)));
      else if((enter || space) && data.sync()) menu();
      else return false;
      return true;
    }
    if(id==Op && step) { choose(std::clamp(selected+step,0,3));return true; }
    if(id==Start && step) { click(Start,step>0,2); return true; }
    if(!space && !enter) return false;
    if(id==Op) choose((selected+1)%4);
    else click(id,!data.restart(),2);
    return true;
  }
  void draw(G& g,Button& b) {
    auto r=b.getLocalBounds();
    auto cell=[&](R a,const S& value,bool on,bool marked=false) {
      box(g,a,on?ink:light,on?day::orange:silver,4);
      text(g,a,value,10,on?day::orange:b.isEnabled()?ink:silver,true,true);
      if(marked) {
        g.setColour(day::orange);
        g.fillRoundedRectangle(float(a.getCentreX()-5),float(a.getBottom()-5),10,2,1);
      }
    };
    switch(b.id) {
      case Op:
        for(int i=0;i<4;++i)
          cell(r.removeFromLeft(r.getWidth()/(4-i)),name(i),i==selected,data.has(i));
        break;
      case Draw: cell(r,armed?"DRAWING":"DRAW PATH",armed);break;
      case Clear: cell(r,"CLEAR",false);break;
      case Sync: cell(r,data.sync()?"SYNC ON":"SYNC OFF",data.sync());break;
      case Start:
        text(g,r.removeFromLeft(38),"START",10,ink,true,true);
        cell(r.removeFromLeft(r.getWidth()/2),"A",!data.restart());
        cell(r,"B",data.restart());
        break;
      case Speed: {
        box(g,r,glass,silver,5);
        auto dial=r.removeFromLeft(29).toFloat().getCentre();
        g.setColour(ink);g.fillEllipse(dial.x-10,dial.y-10,20,20);
        const float angle=float((normalized(data)-.5)*4.7);
        g.setColour(day::orange);
        g.drawLine(dial.x,dial.y,dial.x+8*std::sin(angle),dial.y-8*std::cos(angle),2.f);
        text(g,r.removeFromTop(r.getHeight()/2),"SPEED",9,silver,true,true);
        text(g,r,duration(),10,light,true,true);
        break;
      }
      default: break;
    }
    if(b.hasKeyboardFocus(false)) dash(g,b.getLocalBounds(),day::orange);
  }
  void choose(int i) {
    cancelDrawing();
    selected=i;
    changed();
  }
 public:
  ScenePaths data;
  std::uint64_t revision=0;
  int selected=0;
  bool armed=false,penDown=false;
  Stroke stroke;
  std::function<void()> invalidate;
  std::function<Stage()> geometry;
  std::function<Stage::Mix()> position;
  explicit PathStrip(UiContext& c):ctx(c) {
    setComponentID("u1.fm.paths");
    for(auto& b:buttons) addAndMakeVisible(b);
    addChildComponent(editor);
    editor.onReturnKey=[this]{ acceptTime(); };
    editor.onEscapeKey=[this]{ editor.setVisible(false); buttons[Speed].grabKeyboardFocus(); };
    editor.onFocusLost=[this]{ editor.setVisible(false); };
    data=ctx.proc.scenePaths(revision);
    changed();
  }
  void cancelDrawing() {
    if(!armed) return;
    armed=penDown=false;
    stroke.count=0;
    changed();
  }
  void cancel() {
    cancelDrawing();
    endSpeed(false);
    editor.setVisible(false);
  }
  void refresh() {
    if(current()) return;
    turning=false;
    armed=penDown=false;
    stroke.count=0;
    editor.setVisible(false);
    data=ctx.proc.scenePaths(revision);
    changed();
  }
  bool penKey(const Key& k) { return armed && key(Draw,k); }
  void sample(Stage::Position p) {
    const auto st=geometry();
    stroke.append(st.at(p,stroke.cursor.pan));
    announce();
    invalidate();
  }
  void begin(Stage::Position p) {
    stroke.count=0;
    penDown=true;
    sample(p);
  }
  void close() {
    if(!armed) return;
    if(!current()) {refresh();return;}
    auto next=data;
    bool ok=stroke.close(geometry(),next.loops[selected]);
    next.mask|=std::uint8_t(1u<<selected);
    cancelDrawing();
    if(ok && next.valid() && next!=data) write(next);
  }
  void resized() override {
    auto r=getLocalBounds();
    auto row=r.removeFromTop(32);
    row.removeFromLeft(46);
    constexpr int widths[]{116,84,52,110,58,86};
    for(int i=0;i<Total;++i) {
      if(i==Speed && getWidth()<572) row=r.removeFromTop(32);
      buttons[i].setBounds(row.removeFromLeft(widths[i]));
      row.removeFromLeft(4);
    }
    editor.setBounds(buttons[Speed].getBounds());
  }
  void paint(G& g) override { text(g,{0,0,42,32},"PATHS",10,ink,true,true); }
  void render(G& g,Stage st) const {
    for(int j=1;j<=4;++j) {
      int i=(selected+j)%4;
      if(!data.has(i)) continue;
      auto at=[&](int k) {return st.project(Stroke::decode(data.loops[i][k]));};
      const auto a=at(0);
      juce::Path path;
      path.startNewSubPath(a.x,a.y);
      for(int k=1;k<256;++k) {
        auto b=at(k);
        path.lineTo(b.x,b.y);
      }
      path.closeSubPath();
      g.setColour(i==selected?day::orange:silver.withAlpha(.55f));
      g.strokePath(path,juce::PathStrokeType(i==selected?1.7f:1.f));
      g.fillEllipse(a.x-2.5f,a.y-2.5f,5,5);
      for(int k=1;k<256;++k) {
        auto b=at(k);
        if(std::hypot(b.x-a.x,b.y-a.y)>=std::min(10.f,2.f+float(k)/4)) {
          g.drawArrow({a.x,a.y,b.x,b.y},1.5f,7,6);
          break;
        }
      }
    }
    if(!armed) return;
    g.setColour(wtpage::gold);
    auto cursor=st.project(stroke.cursor);
    if(stroke.count) {
      juce::Path path;
      auto a=st.project(stroke.points[0]);
      path.startNewSubPath(a.x,a.y);
      for(int j=1;j<stroke.count;++j) {
        auto b=st.project(stroke.points[j]);
        path.lineTo(b.x,b.y);
      }
      path.lineTo(cursor.x,cursor.y);
      path.closeSubPath();
      g.strokePath(path,juce::PathStrokeType(1.5f));
    }
    g.drawEllipse(cursor.x-5,cursor.y-5,10,10,1.5f);
  }
};
