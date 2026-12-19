namespace wtpage {
using G = juce::Graphics;
const juce::Colour ink{0xff202c36}, muted{0xff566570}, silver{0xffb6c1ca}, light{0xffedf1f3};
const juce::Colour glass{0xff334450}, paper{0xffe6ebee}, gold{0xffffbb37};
inline void box(G& g,R r,juce::Colour fill,juce::Colour border,int radius=6) {
  const auto b=r.toFloat().reduced(.6f);
  g.setColour(fill); g.fillRoundedRectangle(b,float(radius));
  g.setColour(border); g.drawRoundedRectangle(b,float(radius),1.f);
}
inline void dash(G& g,R r,juce::Colour colour) {
  juce::Path outline, path;
  outline.addRoundedRectangle(r.toFloat().reduced(1.f),4.f);
  const float lengths[]{3.f,3.f};
  juce::PathStrokeType(1.f).createDashedStroke(path,outline,lengths,2);
  g.setColour(colour); g.fillPath(path);
}
inline void text(G& g,R r,const S& value,float size,juce::Colour c,bool strong=false,bool centre=false) {
  g.setFont(day::painter().font(size,strong?day::Face::bold:day::Face::label,0.f));
  g.setColour(c);
  g.drawText(value,r,centre?juce::Justification::centred:juce::Justification::centredLeft,false);
}
inline void trace(G& g,R r,const Illustration::Trace& y,juce::Colour c,float width,float scale) {
  if (r.isEmpty()) return;
  juce::Path p;
  for (int i=0;i<PrismModel::kPoints;++i) {
    const float x=r.getX()+float(i)*r.getWidth()/(PrismModel::kPoints-1);
    const float a=r.getCentreY()-y[i]*.46f*r.getHeight()/scale;
    if (i) p.lineTo(x,a); else p.startNewSubPath(x,a);
  }
  g.setColour(c);
  g.strokePath(p,juce::PathStrokeType(width,juce::PathStrokeType::curved));
}
inline S orderKey(const ParamValues& v) {
  const int a=zDomain(v.choice(types[0])), b=zDomain(v.choice(types[1]));
  if (a<0 && b<0) return {};
  if (a<0 || b<0) return "u1.single";
  if (a!=b) return "u1.fixed";
  return v.flag(P::WtZOrder)?"u1.ba":"u1.ab";
}
inline bool missingSource(const ParamValues& v) {
  const int src=v.choice(P::WtSyncSrc);
  return v.choice(P::WtSync)!=0 && src>0 && src<=4 && !v.flag(operators[src-1]);
}
struct LocalTabs final : TabStrip {
  explicit LocalTabs(bool modes, bool fm=false) : TabStrip(tok::cross), modes_(modes), fm_(fm) {
    const auto title=[](const char* ref,const char* text) { return nomenclatureText(ref,nomen::kTitle,text); };
    setTabs(modes ? juce::StringArray{title("sound.tab.wt.wave","WAVE"),title("sound.tab.wt.harmonics","HARMONICS"),
                                      title("sound.tab.wt.3d","3D")} :
                    juce::StringArray{title("sound.tab.wt.position","TABLE & POSITION"),title("sound.tab.wt.transform","TRANSFORM"),
                                      title("sound.tab.wt.tune","TUNE & LEVEL")});
    if (fm && modes) setTabs({"WAVE","HARMONICS"});
    if (fm && !modes) setTabs({"NETWORK","TUNING & SOURCE","PLAY & MIX"});
    setTitle(modes?"Wave view":fm?"FM pages":"WAVETABLE pages");
    setComponentID(fm ? (modes?"u1.fm.views":"u1.fm.tabs") : (modes?"u1.wt.views":"u1.wt.tabs"));
  }
  bool helpAt(juce::Point<int> local,help::Lang,help::Spot& s) const override {
    for (int i=0;i<count();++i) if (tabBox(i).contains(local.toFloat())) {
      s.ref=getComponentID()=="u1.cross.tabs" ? "ui.u1.cross.tab"+S(i+1) : S("ui.u1.wt.views");
      if (getComponentID()=="u1.fm.views") s.ref=i?"ui.u1.fm.harmonics":"ui.u1.fm.wave";
      if (getComponentID()=="u1.mod.tabs") s.ref=i==0?"ui.u1.mod.env.tiles":i==1?"ui.u1.mod.lfo.tiles":"ui.u1.mod.random.tiles";
      if (getComponentID().startsWith("u1.process.")) {
        static constexpr const char* keys[]={"wt","fm","global","full","wave","harmonics","layers"};
        s.ref="ui.u1.process."+S(keys[i+(modes_?4:0)]);
      }
      if (!modes_) s.caption=name(i);
      s.gest=modes_?help::Gest::WaveView:help::Gest::Tabs;
      return true;
    }
    return false;
  }
  void paint(G& g) override {
    if (!modes_) box(g,getLocalBounds(),juce::Colour(0xffcdd4d9),silver,5);
    for (int k=0;k<count();++k) {
      const auto cell=tabBox(k).toNearestInt();
      const bool active=current()==k;
      if (modes_) {
        const auto r=cell.reduced(3,3);
        const int cross=int(getProperties()["crossView"]);
        const auto c=active ? (cross==3?day::violet:fm_||cross==1?day::orange:day::cyan) : silver;
        box(g,r,active?(fm_?ink:juce::Colour(0xff316d76)):glass,c,3);
        text(g,r,name(k),11.f,c,true,true);
      } else {
        if (active) {
          g.setColour(day::smoke);
          g.fillRoundedRectangle(cell.reduced(3,2).toFloat(),4.f);
          g.setColour(day::violet);
          g.fillRoundedRectangle(cell.reduced(14,0).toFloat().withTrimmedTop(24.f).withHeight(2.5f),1.2f);
        }
        text(g,cell,name(k),12.f,active?juce::Colours::white:day::graphite,active,true);
      }
      if (active && focusShown(*this,false))
        dash(g,cell.reduced(1),modes_?light:day::graphite);
    }
  }
 private:
  // Un seul partage pour le tracé, la bulle et la sélection héritée de TabStrip.
  juce::Rectangle<float> tabRect(int k) const override {
    if (!juce::isPositiveAndBelow(k,count())) return {};
    const float x=float(getWidth()*k)/count(), end=float(getWidth()*(k+1))/count();
    return {x,0.f,end-x,float(getHeight())};
  }
  const bool modes_,fm_;
};

// Each axis acquires at most one automation gesture. A click is committed
// only after drag recognition, and the pair is always closed in reverse.
struct MapGesture {
  ParamLink x,y;
  bool active=false,drag=false,openX=false,openY=false;
  explicit MapGesture(UiContext& ctx)
      : x(ctx.proc,P::WtX,[]{}),y(ctx.proc,P::WtY,[]{}) {}
  ~MapGesture() { finish(); }
  void set(Pt p,WtAxisCapabilities axes) {
    const bool dx=axes.x && x.base()!=p.x, dy=axes.y && y.base()!=p.y;
    if (!openX && !openY && (dx || dy)) {
      openX=axes.x && (drag || dx);
      openY=axes.y && (drag || dy);
      if (openX) x.begin();
      if (openY) y.begin();
    }
    if (dx && openX) x.during(p.x);
    if (dy && openY) y.during(p.y);
  }
  void finish() {
    active=drag=false;
    if (openY) { openY=false; y.end(); }
    if (openX) { openX=false; x.end(); }
  }
};
inline float gridCoordinate(float x,int n,int bound) {
  if (n<=1) return .5f;
  if (bound==1) x-=std::floor(x);
  if (bound==2) x=1.f-std::abs(std::fmod(std::abs(x),2.f)-1.f);
  const float u=std::clamp(x,0.f,1.f)*(bound==1?n:n-1)+.5f;
  return u/n-std::floor(u/n);
}
inline float axisValue(float pos,int n,int bound,bool snap) {
  if (n<=1) return 0.f;
  const float col=std::clamp(pos,0.f,std::nextafter(1.f,0.f))*n;
  const float loc=snap?std::floor(col):col-.5f;
  if (bound==1) return (loc<0.f ? loc+n : loc)/n;
  return std::clamp(loc/(n-1),0.f,1.f);
}
inline void mascot(G& g,Pt p) {
  juce::Graphics::ScopedSaveState save(g);
  g.addTransform(juce::AffineTransform::translation(p));
  for (int pass=0;pass<2;++pass) {
    const auto c=pass?light:ink;
    g.setColour(c);
    g.fillEllipse(-16.f+pass,-20.f+pass,32.f-2*pass,34.f-2*pass);
    for (int i=-4;i<=4;++i) if (i!=0) {
      const float s=i<0?-1.f:1.f, d=float(std::abs(i));
      juce::Path arm;
      arm.startNewSubPath(2.6f*i,7);
      arm.cubicTo(s*(5+d),25,s*(9*d),22,s*(10*d),19-3*d);
      g.strokePath(arm,juce::PathStrokeType(pass?5.f:7.f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
    }
  }
  g.setColour(ink);g.fillEllipse(-12.f,-14.f,24.f,18.f);
  g.setColour(light);for(float x:{-5.f,5.f}) g.fillEllipse(x-2.5f,-2.5f,5.f,5.f);
}
}
