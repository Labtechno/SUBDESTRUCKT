// PLAY & MIX. La projection est commune au dessin et au repérage de la souris.
// Les valeurs de départ restent indépendantes de la séparation visuelle (Q5b).
namespace fmpage {
struct Stage {
  struct Position { float x, y; };
  struct Mix { float pan, level; };
  struct Ball {
    Position origin, centre;
    float radius;
    bool backstage;
  };
  using Layout = std::array<Ball, 4>;
  static constexpr float angle = 80.f * 3.14159265358979323846f / 180.f;
  static constexpr float travel = .85f;
  static constexpr float spacing = 4.f;
  static constexpr float listenerRadius = 11.f;
  float x, y, width, height;

  Position centre() const { return {x + width * .5f, y + height - 58.f}; }
  // Le casque et son texte se déplacent ensemble, sans déplacer le centre du mix.
  Position listener() const { const auto c = centre(); return {c.x, c.y + 8.f + 18.f}; }
  float listenerBaseline() const { return listener().y + 26.f; }
  float radius() const { return std::min({178.f, width * .5f - 55.f, height - 106.f}); }

  Position project(Mix mix) const {
    const auto c = centre();
    const float d = radius() * (1.f - travel * mix.level);
    return {c.x + d * std::sin(angle * mix.pan), c.y - d * std::cos(angle * mix.pan)};
  }

  Mix at(Position p, float previousPan) const {
    const auto c = centre();
    const float dx = p.x - c.x, dy = c.y - p.y;
    const float d = std::hypot(dx, dy);
    const float pan = d > 0.f ? std::atan2(dx, dy) / angle : previousPan;
    return {std::clamp(pan, -1.f, 1.f), std::clamp((1.f - d / radius()) / travel, 0.f, 1.f)};
  }

  static bool overlap(const Ball& a, const Ball& b) {
    return std::hypot(a.centre.x - b.centre.x, a.centre.y - b.centre.y) < a.radius + b.radius;
  }

  // Un même groupe ne doit pas être séparé plusieurs fois paire par paire.
  // Une passe réunit au moins deux groupes ou termine le calcul.
  static void spread(Layout& balls) {
    std::array<int, 4> group{0, 1, 2, 3};
    for (;;) {
      bool merged = false;
      for (int i = 0; i < 4; ++i) {
        if (balls[i].backstage) continue;
        for (int j = i + 1; j < 4; ++j) {
          if (balls[j].backstage || group[j] == group[i] || !overlap(balls[i], balls[j])) continue;
          const int old = group[j];
          for (auto& id : group) if (id == old) id = group[i];
          merged = true;
        }
      }
      if (!merged) return;
      for (int id = 0; id < 4; ++id) {
        Position sum{};
        float span = -spacing;
        int count = 0;
        for (int i = 0; i < 4; ++i) if (group[i] == id) {
          sum.x += balls[i].origin.x;
          sum.y += balls[i].origin.y;
          span += 2.f * balls[i].radius + spacing;
          ++count;
        }
        if (count < 2) continue;
        float start = sum.x / count - span * .5f;
        for (int i = 0; i < 4; ++i) if (group[i] == id) {
          balls[i].centre = {start + balls[i].radius, sum.y / count};
          start += 2.f * balls[i].radius + spacing;
        }
      }
    }
  }

  Layout layout(const std::array<Mix, 4>& settings, int held = -1, Position pointer = {}) const {
    Layout balls{};
    int silent = 0;
    for (int i = 0; i < 4; ++i) {
      const auto mix = settings[i];
      if (i == held) {
        balls[i] = {project(mix), pointer, 9.f + 8.f * mix.level, false};
      } else if (mix.level == 0.f) {
        const float cx = silent < 2 ? x + 34.f + silent * 46.f : x + width - 34.f - (silent - 2) * 46.f;
        ++silent;
        const Position p{cx, y + height - 19.f};
        balls[i] = {p, p, 9.f, true};
      } else {
        const auto p = project(mix);
        balls[i] = {p, p, 9.f + 8.f * mix.level, false};
      }
    }
    if (held < 0) spread(balls);
    return balls;
  }

  static int hit(const Layout& balls, Position p) {
    for (int i = 0; i < 4; ++i) {
      const auto& b = balls[i];
      const float dx = p.x - b.centre.x, dy = p.y - b.centre.y;
      if (b.backstage ? (std::abs(dx) <= 20.f && std::abs(dy) <= 9.f) : std::hypot(dx, dy) <= b.radius) return i;
    }
    return -1;
  }
};
}  // namespace fmpage

namespace fmpage {
using G = juce::Graphics;
using R = juce::Rectangle<int>;
using Pt = juce::Point<float>;
using S = juce::String;
using P = ParamId;

inline void drawListener(G& g, const Stage& stage) {
  const auto pos = stage.listener();
  const auto r = Stage::listenerRadius;
  const juce::Colour colour{0xffc9d3da};
  g.setColour(colour);
  g.fillEllipse(pos.x-r, pos.y-r, 2*r, 2*r);
  for (int side : {-1, 1}) {
    juce::Path ear;
    const auto angle = juce::MathConstants<float>::halfPi * side;
    const auto span = juce::MathConstants<float>::pi / 3.f;
    ear.addCentredArc(pos.x + side*r, pos.y, 5.f, 7.f, 0.f, angle-span, angle+span, true);
    g.strokePath(ear,juce::PathStrokeType(1.6f));
  }
  g.setColour(colour.withAlpha(.7f));
  g.setFont(day::painter().font(8.f, day::Face::bold, 0.f));
  g.drawSingleLineText("YOU",juce::roundToInt(pos.x),juce::roundToInt(stage.listenerBaseline()),
                       juce::Justification::centred);
}
}  // namespace fmpage

namespace fmpage {
using wtpage::box;
using wtpage::dash;
using wtpage::text;
using wtpage::ink;
using wtpage::silver;
using wtpage::light;
using wtpage::glass;
using wtpage::muted;
using wtpage::paper;
constexpr P panIds[]{P::Op1Pan,P::Op2Pan,P::Op3Pan,P::Op4Pan};
constexpr P levels[]{P::Op1Level,P::Op2Level,P::Op3Level,P::Op4Level};
constexpr P ratios[]{P::Op1Ratio,P::Op2Ratio,P::Op3Ratio,P::Op4Ratio};
constexpr P tunes[]{P::Op1Tune,P::Op2Tune,P::Op3Tune,P::Op4Tune};
inline P op(int n, P first) {
  if (first==P::Op1Level) return levels[n];
  if (first==P::Op1Ratio) return ratios[n];
  return P(idx(tunes[n])+idx(first)-idx(P::Op1Tune));
}
inline S number(int i) { return S(i+1); }
inline S name(int i) { return "OP"+number(i); }
inline S ref(const S& key) { return "ui.u1.fm."+key; }
inline S suffix(int i) { return "."+number(i); }
inline void badges(G& g,R r) {
  auto b=r.reduced(10,9).removeFromTop(17).removeFromRight(92);
  for (int i=0;i<2;++i) {
    auto cell=b.removeFromLeft(46).reduced(2,0);
    const auto c=i?day::orange:silver;
    box(g,cell,ink,c,3);
    text(g,cell,i?"EFF":"BASE",9.f,c,true,true);
  }
}

#include "ui/u1/ScenePaths.inc"

// Les deux paramètres sont ouverts ensemble avant la première écriture.
// Le déplacement ne pilote jamais l'activation ni la sourdine.
class MixStage final : public juce::Component, public help::Provider {
  UiContext& ctx;
  PathStrip& paths;
  int held=-1;
  bool dragging=false;
  Stage::Position pointer{};
  std::unique_ptr<ParamLink> pan,level;
  Stage geometry() const { return {0.f,0.f,float(getWidth()),float(getHeight())}; }
  Stage::Layout painted{};
  bool hasImage=false;
  std::array<Stage::Mix,4> requested{};
  std::array<Stage::Mix,4> positions() const {
    std::array<Stage::Mix,4> values{};
    const bool live=DisplayPrefs::reactive() && ctx.watch.published();
    for(int i=0;i<4;++i) {
      auto read=[&](P id) {
        const auto base=ctx.proc.parameters().base(idx(id));
        if(dragging && held==i) return base;
        const auto previous=hasImage?(id==panIds[i]?requested[i].pan:requested[i].level):base;
        return FlowReader::sceneValue(ctx.proc,i,idx(id),base,previous,paths.revision,live);
      };
      values[i]={read(panIds[i]),read(levels[i])};
    }
    return values;
  }
  Stage::Layout layout() const { return geometry().layout(positions(),dragging?held:-1,pointer); }
  // An audio block may have arrived after the last actual paint.
  Stage::Layout hitLayout() const { return hasImage?painted:layout(); }
 public:
  MixStage(UiContext& c,PathStrip& strip):ctx(c),paths(strip) {
    setComponentID("u1.fm.stage"); setTitle("STAGE");
    paths.geometry=[this]{return geometry();};
    paths.position=[this]{return positions()[paths.selected];};
    paths.invalidate=[this]{repaint();};
  }
  ~MixStage() override { finish(); }
  void refresh() {
    if(held>=0 && paths.data.has(held)) finish();
    const auto now=positions();
    for(int i=0;i<4;++i)
      if(now[i].level!=requested[i].level || now[i].pan!=requested[i].pan) {
        requested=now;
        repaint();
        return;
      }
  }
  void resized() override { hasImage=false; }
  void finish() {
    held=-1;
    dragging=false;
    if(level) { level->end(); level.reset(); }
    if(pan) { pan->end(); pan.reset(); }
  }
  void visibilityChanged() override { if(!isShowing()) { finish(); hasImage=false; } }
  void mouseDown(const juce::MouseEvent& e) override {
    finish();
    paths.refresh();
    if(e.mods.isLeftButtonDown()&&!e.mods.isPopupMenu()) {
      if(paths.armed) { paths.begin({e.position.x,e.position.y}); return; }
      held=Stage::hit(hitLayout(),{e.position.x,e.position.y});
      if(held>=0 && paths.data.has(held)) held=-1;
    }
  }
  void mouseDrag(const juce::MouseEvent& e) override {
    if(paths.penDown) {
      if(getLocalBounds().contains(e.getPosition())) paths.sample({e.position.x,e.position.y});
      return;
    }
    if(held<0 || (!dragging && e.getDistanceFromDragStart()<3)) return;
    auto geom=geometry();
    const float prior=ctx.proc.parameters().base(idx(panIds[held]));
    auto m=geom.at({e.position.x,e.position.y},prior);
    if(e.position.y>=geom.centre().y) m={prior,0.f};
    if(!dragging && m.level==0.f && ctx.proc.parameters().base(idx(levels[held]))==0.f) return;
    dragging=true;
    pointer=geom.project(m);
    if(!pan && (m.pan!=prior || m.level!=ctx.proc.parameters().base(idx(levels[held])))) {
      pan=std::make_unique<ParamLink>(ctx.proc,panIds[held],nullptr);
      level=std::make_unique<ParamLink>(ctx.proc,levels[held],nullptr);
      pan->begin(); level->begin();
    }
    if(pan && pan->base()!=m.pan) pan->during(m.pan);
    if(level && level->base()!=m.level) level->during(m.level);
    repaint();
  }
  void mouseUp(const juce::MouseEvent& e) override {
    if(paths.penDown) {
      if(getLocalBounds().contains(e.getPosition())) paths.sample({e.position.x,e.position.y});
      paths.close();
    }
    finish(); repaint();
  }
  bool keyPressed(const juce::KeyPress& k) override { return paths.penKey(k); }
  bool helpAt(juce::Point<int> p,help::Lang lang,help::Spot& s) const override {
    auto balls=hitLayout();
    int n=Stage::hit(balls,{float(p.x),float(p.y)});
    if(paths.armed) { s.ref="ui.paths.pen";return true; }
    if(n>=0 && paths.data.has(n)) { s.ref="ui.paths.lock";return true; }
    auto you=geometry().listener();
    if(n>=0) {
      auto b=balls[n];
      const auto v=ctx.proc.parameters().values();
      const bool off=!v.flag(op(n,P::Op1Enable)), mute=v.flag(op(n,P::Op1Mute));
      s.ref=ref((b.backstage?"enter":off?"off":mute?"muted":"ball")+suffix(n));
      if(off&&mute)s.states.add(help::line(("fm.cuts."+number(n)).toRawUTF8(),lang));
      if(dragging)s.states.add(help::line("fm.moving",lang));
      else if(b.origin.x!=b.centre.x || b.origin.y!=b.centre.y) {
        const auto* t=help::find(ref("spread"));
        if(t)s.states.add(S::fromUTF8(lang==help::Lang::Fr?t->phraseFr:t->phraseEn));
      }
    } else if (p.y<30 && p.x>=getWidth()-102) s.ref="ui.u1.wt.values";
    else if (std::abs(p.x-you.x)<25 && p.y>you.y-15) s.ref=ref("you");
    else if (p.y>=getHeight()-47) s.ref=ref("backstage");
    else s.ref=paths.data.has(paths.selected)?"ui.paths.stage":ref("stage");
    return true;
  }
  void paint(G& g) override {
    const auto st=geometry();
    const auto c=st.centre();
    const auto radius=st.radius();
    const auto bounds=getLocalBounds();
    box(g,bounds,glass,silver,8);
    text(g,{12,6,52,22},"STAGE",11,silver,true);
    text(g,{65,6,getWidth()-170,22},"CLOSER TO YOU, LOUDER",10,silver);
    badges(g,bounds);
    g.setColour(silver.withAlpha(.42f));
    for(int k=1;k<=3;++k) {
      juce::Path arc;
      arc.addCentredArc(c.x,c.y,radius*k/3,radius*k/3,0,-juce::MathConstants<float>::halfPi,juce::MathConstants<float>::halfPi,true);
      g.strokePath(arc,juce::PathStrokeType(.8f));
    }
    g.drawHorizontalLine(int(c.y),c.x-radius,c.x+radius);
    for(int k:{-2,-1,1,2}) {
      float a=k*Stage::angle*.5f;
      g.drawLine(c.x+.36f*radius*std::sin(a),c.y-.36f*radius*std::cos(a),
                 c.x+radius*std::sin(a),c.y-radius*std::cos(a),.8f);
    }
    text(g,{int(c.x-radius)+6,int(c.y),24,19},"L",10,silver,true);
    text(g,{int(c.x+radius)-12,int(c.y),12,19},"R",10,silver,true);
    text(g,{14,getHeight()-46,94,15},"BACKSTAGE",9,silver,true);
    drawListener(g,st);
    paths.render(g,st);
    painted=layout();
    hasImage=true;
    const auto& balls=painted;
    const auto v=ctx.proc.parameters().values();
    for(int k=0;k<=4;++k) {
      const int i=k==4?held:k;
      if(i<0 || (i==held && k<4)) continue;
      const auto b=balls[i];
      const bool silent=!v.flag(op(i,P::Op1Enable)) || v.flag(op(i,P::Op1Mute));
      const auto pt=b.centre;
      const auto colour=silent?silver:day::orange;
      if(b.backstage) {
        auto slot=R(40,18).withCentre({juce::roundToInt(pt.x),juce::roundToInt(pt.y)});
        box(g,slot,ink,colour,9);
        if(silent)dash(g,slot,silver);
        text(g,slot,name(i),10,light,true,true);
        continue;
      }
      const float r=b.radius;
      auto disc=[&](float a){return juce::Rectangle<float>(pt.x-a,pt.y-a,2*a,2*a);};
      g.setColour(colour.withAlpha(.13f));
      g.fillEllipse(disc(2*r));
      g.setGradientFill({light,pt.x-.4f*r,pt.y-.4f*r,colour.darker(.3f),pt.x+r,pt.y+r,true});
      g.fillEllipse(disc(r));
      if(silent) dash(g,disc(r+1).toNearestInt(),silver);
      R tag(juce::roundToInt(pt.x+r+6),juce::roundToInt(pt.y-7),28,14);
      bool occupied=tag.getRight()>getWidth()-4;
      for(int j=0;j<4;++j) if(i!=j && !balls[j].backstage) {
        const auto& other=balls[j];
        occupied|=tag.toFloat().expanded(other.radius).contains(other.centre.x,other.centre.y);
      }
      if(occupied)tag=tag.withCentre({juce::roundToInt(pt.x),juce::roundToInt(pt.y-r-9)});
      text(g,tag,name(i),10,light,true,true);
    }
  }
};
}  // namespace fmpage

namespace fmpage {
// A request belongs to the visible page only. Both counters must cover the
// complete window since the request, including after a pause or rate change.
struct Capture {
  static constexpr int count=512;
  std::array<float,count> data{};
  uint32_t fm=0,wt=0;
  enum class State { Idle, Playing, Unavailable };
  State state=State::Idle;
  bool wanted=false,played=false;
  double last=0,tail=0,rate=0,hz=0,drawnRate=0;
  void release(UiContext& ctx) {
    if(wanted) setNetScopeDemand(ctx.proc,this,false);
    wanted=false; state=State::Idle; last=tail=rate=hz=drawnRate=0;
    shown.mode=-1;
  }
  // Pixel offsets from the centre line (or bar heights).
  struct Plot {
    std::array<std::array<float,count>,2> y{};
    int mode=-1, height=0, size=0;
    double pitch=0;
  } shown;
  static R plotArea(R r) { return r.reduced(15,12).withTrimmedTop(24); }

  void project(R r,int mode,float memory,
               const std::array<float,count>& frame,double pitch,double fs) {
    Plot candidate;
    candidate.mode=mode;
    candidate.height=plotArea(r).getHeight();
    candidate.pitch=pitch;
    float peak=1;
    for(float sample:frame) peak=std::max(peak,std::abs(sample));
    candidate.size=mode==1 ? (pitch>0?std::min(16,int(.5*fs/pitch)):0) : count;
    for(bool reference:{true,false}) {
      if(reference && pitch<=0) continue;
      auto& y=candidate.y[reference];
      auto sample=[&](int i) {
        return reference?float(std::sin(kTwoPi*pitch*i/fs)):frame[i];
      };
      if(mode==1) {
        for(int h=1;h<=candidate.size;++h) {
          double re=0,im=0;
          for(int i=0;i<count;i++) {
            double angle=kTwoPi*pitch*i*h/fs;
            double v=sample(i)*(1.-std::cos(kTwoPi*i/count));
            re+=v*std::cos(angle); im-=v*std::sin(angle);
          }
          y[h-1]=std::min(1.,std::hypot(re,im)*2./(count*peak))*(candidate.height-20);
        }
      } else {
        const float span=.45f*candidate.height;
        for(int i=0;i<count;++i) y[i]=sample(i)*span/peak;
      }
    }
    // Mix in display space, including the individual harmonic heights.
    if(shown.mode==mode && shown.height==candidate.height)
      for(int k=0;k<2;++k)
        for(int i=0;i<candidate.size;++i)
          candidate.y[k][i]+=memory*(shown.y[k][i]-candidate.y[k][i]);
    shown=candidate;
  }
  static R prompt(R r) { return r.reduced(10,0).withTrimmedTop(27).withHeight(10); }
  R update(UiContext& ctx,R bounds,int mode) {
    const auto previous=state;
    auto unavailable=[&]() {
      state=State::Unavailable;
      shown.mode=-1;
      last=0;
      return previous==state?R{}:bounds;
    };
    auto& t=ctx.proc.telemetry();
    if(!DisplayPrefs::reactive()) { release(ctx); return unavailable(); }
    const auto a=t.fmScope.write.load(), b=t.wtScope.write.load();
    const auto fs=t.engineRate.load();
    if(!wanted) {
      setNetScopeDemand(ctx.proc,this,true);
      wanted=true; rate=fs; fm=a; wt=b;
      return {};
    }
    if(!ctx.watch.live() || (rate>0 && fs!=rate)) {
      fm=a; wt=b; rate=fs;
      if(!last && !ctx.watch.published()) return {};
      return unavailable();
    }
    rate=fs;
    if(rate<=0 || !std::isfinite(rate)) return unavailable();
    // A second refresh in the same editor tick, or a block in flight,
    // is not a loss of signal. Wait for a complete window.
    if(a!=b || a-fm<count || b-wt<count) return {};
    const auto pitch=t.noteHz.load();
    const double now=juce::Time::getMillisecondCounterHiRes();
    constexpr double persistence=60.;
    const float memory=last>0 ? float(std::exp(-(now-last)/persistence)) : 0.f;
    if(!(pitch>0)) {
      fm=a; wt=b; last=now;
      state=State::Idle;
      if(shown.mode<0) return previous==State::Unavailable?bounds:R{};
      if(previous==State::Playing) tail=now;
      // Five time constants. Stop requesting damage after the final clear.
      if(now-tail>=5*persistence) shown.mode=-1;
      else for(auto& trace:shown.y) for(auto& value:trace) value*=memory;
      return bounds;
    }
    std::array<float,count> frame{};
    // Trigger on a rising zero crossing in the newest complete period.
    // Never use samples older than the start of this capture.
    auto sample=[&](uint32_t pos) { return t.fmScope.data[pos%ScopeRing::kSize].load(); };
    const auto extra=std::min({a-fm-count,uint32_t(ScopeRing::kSize-count),
                               uint32_t(std::min(double(ScopeRing::kSize),std::ceil(rate/pitch)))});
    uint32_t start=a-count;
    for(uint32_t n=1;n<=extra;++n)
      if(sample(a-count-n)<=0 && sample(a-count-n+1)>0) { start=a-count-n+1; break; }
    for(unsigned i=0;i<count;++i) {
      frame[i]=sample(start+i);
      if(!std::isfinite(frame[i])) return unavailable();
    }
    if(t.fmScope.write.load()-start>ScopeRing::kSize || t.wtScope.write.load()-start>ScopeRing::kSize ||
       t.engineRate.load()!=fs || t.noteHz.load()!=pitch) return {};
    fm=a; wt=b; last=now;
    state=State::Playing;
    played=true;
    project(bounds,mode,memory,frame,pitch,rate);
    data=frame; hz=pitch; drawnRate=rate;
    return bounds;
  }
  void paint(G& g,R r,int mode) {
    box(g,r,glass,silver,7);
    text(g,r.translated(12,6).withWidth(76).withHeight(22),"FM WAVE",10,light,true);
    text(g,{r.getRight()-160,r.getY()+6,42,22},"SINE",9,silver,true);
    text(g,{r.getRight()-118,r.getY()+6,79,22},"FM OUTPUT",9,day::orange,true);
    text(g,{r.getRight()-36,r.getY()+6,32,22},"EFF",9,day::orange,true);
    const auto plot=plotArea(r);
    if(state==State::Unavailable) { text(g,plot,S::fromUTF8("—"),15,silver,true,true); return; }
    if(!played) {
      text(g,prompt(r),help::line("fm.no_note",help::Lang::En),11,light,false,true);
    }
    if(shown.mode<0) return;
    // A view change or resize can be painted between two capture ticks.
    if(mode!=shown.mode || plot.getHeight()!=shown.height) {
      if(state==State::Idle) return;
      project(r,mode,0.f,data,hz,drawnRate);
    }
    auto centre=plot.getCentreY();
    g.setColour(silver.withAlpha(.22f));
    g.drawHorizontalLine(centre,plot.getX(),plot.getRight());
    if(mode==1) {
      const int bars=shown.size;
      for(int h=1;h<=bars;++h) {
        const float dx=float(plot.getWidth())/bars;
        for(bool reference:{true,false}) {
          const float height=shown.y[reference][h-1];
          g.setColour(reference?silver:day::orange);
          g.fillRect(plot.getX()+(h-(reference?.9f:.5f))*dx,plot.getBottom()-18.f-height,.34f*dx,height);
        }
        text(g,{plot.getX()+int((h-1)*dx),plot.getBottom()-16,int(dx),16},S(h),9,light,false,true);
      }
      return;
    }
    for(bool reference:{true,false}) {
      juce::Path line;
      for(int i=0;i<count;++i) {
        float x=plot.getX()+plot.getWidth()*float(i)/(count-1);
        float y=centre-shown.y[reference][i];
        if(!i) line.startNewSubPath(x,y); else line.lineTo(x,y);
      }
      g.setColour((reference?silver:day::orange).withAlpha(reference?.58f:1.f));
      g.strokePath(line,juce::PathStrokeType(reference?1.f:1.75f));
    }
  }
};

struct Role {
  S caption,helpKey;
  bool direct=false;
};
class Page final : public OpticalDisplay, public help::Provider {
  UiContext& ctx;
  wtpage::LocalTabs tabs{false,true},views{true,true};
  PathStrip paths;
  MixStage stage;
  Capture capture;
  Group controls;
  std::array<int,kNumParams> owners{};
  std::array<juce::Component*,kNumParams> byId{};
  std::array<int,3> modes{};
  PluginState state{};
  RandomContext useful{};
  std::shared_ptr<const WtBank> bank;
  std::array<Role,4> roles;
  std::array<wtpage::Illustration::Trace,4> sources{};
  int sub=0;
  bool dirty=true;
  R left,right,wave,pitches,grain,loops,grid,selected,card[4];
 public:
  FmInteractionPanel network;
 private:
  // Un changement de visibilité de l'hôte ne déclenche pas forcément
  // visibilityChanged() sur les enfants. Libérer avant le bloc suivant.
  struct Visibility final : juce::ComponentMovementWatcher {
    Page& page;
    explicit Visibility(Page& p):juce::ComponentMovementWatcher(&p),page(p) {}
    void componentVisibilityChanged() override { page.visibilityChanged(); }
    void componentPeerChanged() override {}
    void componentMovedOrResized(bool,bool) override {}
  } visibility{*this};
 public:
  explicit Page(UiContext& c) : OpticalDisplay("FM","Telemetry.fmScope, noteHz and engineRate"),ctx(c),paths(c),stage(c,paths),network(c) {
    setComponentID("u1.fm"); setTitle("FM");
    addAndMakeVisible(tabs); addAndMakeVisible(views); addAndMakeVisible(network);
    addChildComponent(stage);
    addChildComponent(paths);
    paths.setExplicitFocusOrder(4);
    stage.setMouseClickGrabsKeyboardFocus(false);
    network.neural().fmLayer=[this](G& g,bool front){ drawGraph(g,front); };
    tabs.onChange=[this](int n){ select(n); };
    views.onChange=[this](int n){modes[sub]=n; repaint(wave);};
    tabs.setExplicitFocusOrder(1); views.setExplicitFocusOrder(3);
    network.setExplicitFocusOrder(2);
    add(0,P::FmFbMode,"LOOP START");
    add(2,P::FmCharMaster,"GLOBAL GRAIN",true);
    for(int i=0;i<4;i++) {
      add(1,ratios[i],"RATIO",true);
      add(1,tunes[i],"TUNING");
      add(1,op(i,P::Op1Fixed),"FIXED");
      add(1,op(i,P::Op1Coarse),"COARSE");
      add(1,op(i,P::Op1Fine),"FINE");
      add(1,op(i,P::Op1Offset),"OFFSET");
      add(1,op(i,P::Op1Wave),"WAVE",false,"waveform"+suffix(i));
      add(1,op(i,P::Op1WtX),"WT X");
      add(1,op(i,P::Op1WtY),"WT Y");
      add(2,op(i,P::Op1Mode),"MOD",false,"mode"+suffix(i));
      add(2,op(i,P::Op1Ac),"COUPL.");
      add(2,op(i,P::Op1Char),"CHAR",false,"char"+suffix(i));
      add(2,op(i,P::Op1PhaseMode),"PH MODE",false,"phase_mode"+suffix(i));
      add(2,op(i,P::Op1Sync),"SYNC");
      add(2,op(i,P::Op1Enable),"ENABLE");
      add(2,levels[i],"LVL");
      add(2,panIds[i],"PAN");
      add(2,op(i,P::Op1Mute),"MUTE");
    }
  }
  ~Page() override { close(); }
  S title(int i) const { return tabs.name(std::clamp(i,0,2)); }
  int pageFor(P id) const { return owners[idx(id)]; }
  juce::Component* control(P id) const {return byId[idx(id)];}
  void add(int page,P id,const char* caption,bool moog=false,S key={}) {
    const auto type=paramSpec(id).type;
    if(type==ParamType::Choice || type==ParamType::Bool) {
      auto track=std::make_unique<SynapticTrack>(ctx,id);
      track->getProperties().set("u1Fm",true);
      track->wavetableStyle(caption,S(caption)=="WAVE");
      controls.push_back(std::move(track));
    } else {
      auto knob=std::make_unique<ContinuousControl>(ctx,id,Form::Rotary,Density::Micro);
      knob->getProperties().set("u1Moog",moog);
      if(!moog) knob->getProperties().set("u1FmMicro",true);
      knob->setCaption(caption);
      knob->setVividArc(true);
      controls.push_back(std::move(knob));
    }
    auto& c=*controls.back();
    if(key.isNotEmpty()) c.getProperties().set("u1FmHelp",ref(key));
    owners[idx(id)]=page; byId[idx(id)]=&c;
    c.setComponentID(paramSpec(id).stableId);
    c.setExplicitFocusOrder(id==P::FmCharMaster?2:4+int(controls.size()));
    addChildComponent(c); c.setVisible(sub==page);
  }
  void finish() {
    paths.cancel();
    stage.finish();
    network.cancelGestures();
    for(auto& c:controls) {
      if(auto* k=dynamic_cast<ContinuousControl*>(c.get())) k->finishWavetableGesture();
      if(auto* s=dynamic_cast<SynapticTrack*>(c.get())) s->finishTurn();
    }
  }
  void close() { finish(); capture.release(ctx); dirty=true; }
  void background() {
    if(!isShowing() && capture.wanted) close();
    if(!capture.played && ctx.watch.live()) {
      // A short note may be in release before the first display tick.
      const auto& t=ctx.proc.telemetry();
      if(t.noteHz.load()>0 || FlowReader::ampLevel(t)>0) {
        capture.played=true;
        if(isShowing()) repaint(Capture::prompt(wave));
      }
    }
  }
  void visibilityChanged() override { if(!isShowing()) close(); else refresh(); }
  void select(int n) {
    if(n==sub || n<0 || n>=3) return;
    finish();
    sub=n; dirty=true;
    tabs.setCurrent(n); views.setCurrent(modes[n]);
    network.setVisible(!sub); stage.setVisible(sub==2); paths.setVisible(sub==2);
    for(auto& c:controls) c->setVisible(pageFor(asBound(c.get())->boundId())==sub);
    if(ctx.relayout) ctx.relayout();
    resized(); refresh(); repaint();
  }

  bool possible(P id) const {
    if(state.params[id]!=0) return true;
    for(size_t i=0;i<state.mod.routes.size();++i)
      if(state.mod.routes[i].dest==id && useful.modRoutes[i]) return true;
    return false;
  }
  Role role(int i) const {
    Role r;
    r.direct=useful.active(panIds[i]);
    if(r.direct) r.caption="heard in the mix";
    int count=0,last=-1;
    juce::StringArray targets;
    for(int j=0;j<4;++j) {
      auto id=routeSlotInfo(routeSlot(i+1,j+1)).depthParam;
      if(useful.active(id) && possible(id)) {targets.add(name(j)); last=j; ++count;}
    }
    if(count) {
      if(r.direct) r.caption+=S::fromUTF8(" · ");
      r.caption+="transforms ";
      for(int j=0;j<count;++j) {
        if(j) r.caption+=(j==count-1?" and ":", ");
        r.caption+=targets[j];
      }
      r.helpKey=r.direct?"both"+suffix(i):count==1?"target"+suffix(i)+suffix(last):"targets"+suffix(i);
    } else if(r.direct) r.helpKey="heard"+suffix(i);
    else if(!useful.active(tunes[i])) { r.caption="no effect here (see NETWORK)"; r.helpKey="silent"+suffix(i); }
    else r.helpKey="role"+suffix(i);
    return r;
  }
  void silhouette(int n) {
    auto& out=sources[n];
    const auto& v=state.params;
    const auto waveId=v.choice(op(n,P::Op1Wave));
    if(waveId==8) {
      out.fill(0);
      if(bank) out=buildPrism(*bank,v[op(n,P::Op1WtX)],v[op(n,P::Op1WtY)],0,0,0,0).front;
      return;
    }
    static const std::array<std::vector<float>,8> shapes{{
      {},WtGenerator::triangle(),WtGenerator::saw(),WtGenerator::square(),WtGenerator::foldedSine(2.5),
      WtGenerator::additive({1.,.5,.25,.125},{0.,kPi/2,0.,kPi/2}),{},
      WtGenerator::additive({1.,.5,1./3.,.25},{0.,0.,0.,0.})}};
    for(size_t j=0;j<out.size();++j) {
      const auto index=(j*PrismModel::kStep)%WtBank::kLength;
      const double phase=double(index)/WtBank::kLength;
      if(!waveId) out[j]=float(std::sin(kTwoPi*phase));
      else if(waveId==6) out[j]=float(-std::cos(kTwoPi*(phase<.15?.5*phase/.15:.5+.5*(phase-.15)/.85)));
      else out[j]=shapes[waveId][index];
    }
  }
  void refresh() {
    if(!isShowing()) return;
    paths.refresh();
    if(sub==2) stage.refresh();
    const auto damage=capture.update(ctx,wave,modes[sub]);
    if(!damage.isEmpty()) repaint(damage);
    const auto params=ctx.proc.parameters().values();
    const auto routes=ctx.proc.currentRoutes();
    const auto bankId=ctx.proc.currentBank();
    const auto mod=ctx.proc.currentMod();
    const float note=ctx.watch.live()?ctx.proc.telemetry().noteHz.load():0.f;
    if(note!=pitchHz) { pitchHz=note; if(sub==1)repaint(pitches); }
    if(!dirty && paths.data==state.paths && params==state.params && routes==state.routes && mod==state.mod && bankId==state.bank) {
      if(!sub) network.refresh();
      return;
    }
    dirty=false;
    state.params=params; state.routes=routes; state.bank=bankId; state.mod=mod;
    bank=resolveBank(bankId);
    state.paths=paths.data;
    auto presentation=state;
    for(int i=0;i<4;++i) {
      const bool locked=state.paths.has(i);
      if(locked)
        for(auto point:state.paths.loops[i])
          presentation.params[levels[i]]=std::max(presentation.params[levels[i]],point.level/32768.f);
      for(auto id:{levels[i],panIds[i]}) {
        auto& props=control(id)->getProperties();
        if(locked) props.set("u1FmHelp","ui.paths.base");
        else props.remove("u1FmHelp");
      }
    }
    useful=computeRandomContext(presentation);
    if(!sub) {
      for(int i=1;i<=4;++i) for(int j=1;j<=4;++j) {
        const int slot=routeSlot(i,j);
        const auto id=routeSlotInfo(slot).depthParam;
        network.noEffect[size_t(slot)]=!useful.active(id)||!possible(id);
      }
      network.refresh();
    }
    const auto axes=bank?wavetableAxisCapabilities(*bank):WtAxisCapabilities{};
    auto mark=[&](P id,S reason={}) {
      auto& props=control(id)->getProperties();
      const bool dotted=!useful.active(id);
      props.set("u1Dotted",dotted);
      props.set("u1FmReason",dotted?"fm."+(reason.isEmpty()?S("kept"):reason):S());
    };
    for(int i=0;i<4;i++) {
      roles[i]=role(i);
      if(sub!=2) silhouette(i);
      const bool fixed=params.choice(tunes[i])!=0;
      const bool table=params.choice(op(i,P::Op1Wave))==8;
      mark(ratios[i],fixed?"ratio_off":"");
      mark(op(i,P::Op1Fixed),fixed?"":"fixed_off");
      mark(op(i,P::Op1WtX),!table?"not_wt":!axes.x?(!axes.y?"flat":"one_column"):"");
      mark(op(i,P::Op1WtY),!table?"not_wt":!axes.y?(!axes.x?"flat":"one_row"):"");
      mark(op(i,P::Op1Mode),"no_in"+suffix(i));
      mark(op(i,P::Op1Ac),"no_out"+suffix(i));
      mark(levels[i],"no_mix");
      mark(panIds[i],possible(levels[i])?"no_mix":"no_level"+suffix(i));
    }
    mark(P::FmCharMaster,"no_char"); mark(P::FmFbMode);
    repaint();
  }
  static int columns(int w) { return std::clamp((w-4+4)/356,1,4); }
  int required(int w) const {
    const bool stack=w<1330;
    if(!sub) return 775+(stack?740:0)+(w<706?220:0);
    return 401+(stack?364:0)+374*((4+columns(w)-1)/columns(w))+(sub==2 && w<600?32:0);
  }
  void resized() override {
    if(getWidth()<(sub==2?572:600) || getHeight()<500) return;
    auto r=getLocalBounds().reduced(2,0);
    tabs.setBounds(r.removeFromTop(30)); r.removeFromTop(7); r.removeFromBottom(4);
    const bool stack=getWidth()<1330;
    const int extra=std::max(0,getHeight()-required(getWidth()));
    const int topHeight=(sub?358:734)+(stack?extra/2:extra);
    const int width=stack?r.getWidth():std::min(r.getWidth()-708,(r.getWidth()-6)*700/1414);
    const int stripExtra=sub==2?18+(width<596?32:0):0;
    left=r.withWidth(width).withHeight(topHeight+stripExtra);
    right=stack?r.withY(left.getBottom()+6).withHeight(topHeight+(!sub && getWidth()<706?220:0))
               :r.withLeft(left.getRight()+6).withHeight(topHeight);
    wave=right.reduced(18,0).withTrimmedTop(52).withHeight((sub?284:296)+topHeight-(sub?358:734));
    views.setBounds(wave.getX()+90,wave.getY()+5,std::min(288,wave.getWidth()-255),24);
    if(!sub) {
      const int y=wave.getBottom()+12;
      const bool wrap=getWidth()<706;
      selected={right.getX()+14,y,right.getWidth()-28-(wrap?0:236),212};
      grid={wrap?selected.getX():selected.getRight()+8,wrap?selected.getBottom()+8:y,228,212};
      loops={selected.getX(),grid.getBottom()+8,right.getWidth()-28,88};
      network.setBounds(getLocalBounds());
      network.arrange(left,selected);
      control(P::FmFbMode)->setBounds(loops.getX()+170,loops.getY()+6,178,76);
      return;
    }
    if(sub==1) pitches=left.reduced(36,0).withTrimmedTop(52).withHeight(wave.getHeight());
    else {
      const auto widthStage=std::min(466,left.getWidth()-208);
      stage.setBounds(left.getX()+std::min(36,left.getWidth()-widthStage-198),left.getY()+52,widthStage,284);
      grain={stage.getRight()+12,stage.getY(),170,284};
      paths.setBounds(left.getX()+12,stage.getBottom()+4,left.getWidth()-24,stripExtra+14);
      control(P::FmCharMaster)->setBounds(grain.getX()+14,grain.getY()+18,142,176);
    }
    const int cols=columns(getWidth()),cell=(r.getWidth()+4)/cols;
    for(int i=0;i<4;i++) {
      const bool compact=sub==2 && i<cols;
      const int y=right.getBottom()+6+(i/cols)*374+(stack?0:stripExtra)-(sub==2&&!compact?18:0);
      const auto b=card[i]=R(r.getX()+(i%cols)*cell,y,cell-4,compact?352:370);
      auto set=[&](P p,int x,int y,int w=64,int h=74) {
        control(op(i,p))->setBounds(b.getX()+(b.getWidth()-352)/2+x,b.getY()+y,w,h);
      };
      if(sub==1) {
        set(P::Op1Ratio,9,65,126,169);
        set(P::Op1Tune,140,68,118,78);
        set(P::Op1Fixed,272,82);
        set(P::Op1Coarse,140,156); set(P::Op1Fine,206,156); set(P::Op1Offset,272,156);
        set(P::Op1Wave,16,276,170,52); set(P::Op1WtX,200,266); set(P::Op1WtY,272,266);
      } else {
        if(compact) {
          set(P::Op1Mode,8,54,160,84); set(P::Op1Ac,168,54,100,84); set(P::Op1Char,276,65);
          set(P::Op1PhaseMode,8,157,122,82); set(P::Op1Sync,132,157,96,82); set(P::Op1Enable,236,157,100,82);
          set(P::Op1Level,16,270); set(P::Op1Pan,96,270); set(P::Op1Mute,182,258,100,84);
          continue;
        }
        set(P::Op1Mode,8,64,160,84); set(P::Op1Ac,168,64,100,84); set(P::Op1Char,276,78);
        set(P::Op1PhaseMode,8,168,122,82); set(P::Op1Sync,132,168,96,82); set(P::Op1Enable,236,168,100,82);
        set(P::Op1Level,16,280); set(P::Op1Pan,96,280); set(P::Op1Mute,182,268,100,84);
      }
    }
  }
 private:
  float pitchHz=0;
  double ratio(int i) const {
    const auto& v=state.params;
    const auto read=[&](P id){return v[op(i,id)];};
    const bool fixed=v.choice(tunes[i])==1;
    if(pitchHz<=0 && (fixed || read(P::Op1Offset)!=0)) return NAN;
    const double base=fixed?read(P::Op1Fixed)/pitchHz:v[ratios[i]];
    return base*std::exp2((read(P::Op1Coarse)+read(P::Op1Fine)/100.)/12.)+
           (pitchHz>0?read(P::Op1Offset)/pitchHz:0.);
  }
  R cellAt(int i,int j) const { return {grid.getX()+48+43*j,grid.getY()+54+37*i,41,35}; }
  int slotAt(juce::Point<int> p) const {
    for(int i=0;i<4;++i) for(int j=0;j<4;++j) if(cellAt(i,j).contains(p)) return routeSlot(i+1,j+1);
    return -1;
  }
  void mouseDown(const juce::MouseEvent& e) override {
    if(!sub && e.mods.isLeftButtonDown() && !e.mods.isPopupMenu()) {
      const int slot=slotAt(e.getPosition());
      if(slot>=0) {network.selectSlot(slot); repaint(grid);}
    }
  }
  bool helpAt(juce::Point<int> p,help::Lang lang,help::Spot& s) const override {
    auto line=[&](S key){s.states.add(help::line(("fm."+key).toRawUTF8(),lang));};
    if(wave.contains(p)) {
      s.ref=ref(modes[sub]==1?"harmonics":"wave");
      if(p.y<wave.getY()+30 && p.x>=wave.getRight()-160) {
        s.ref=ref(p.x<wave.getRight()-118?"sine":"output");
        if(p.x>=wave.getRight()-36) line("effective");
      }
      if(capture.state==Capture::State::Unavailable) line("unavailable");
      else if(!capture.played) line("no_note");
      return true;
    }
    if(!sub) {
      if(grid.contains(p)) {
        const int slot=slotAt(p);
        if(slot<0) s.ref=ref("grid");
        else {
          const auto& info=routeSlotInfo(slot);
          const int i=info.src-1,j=portNode(info.dst)-1;
          s.ref=ref(i==j?"self"+suffix(i):"cell"+suffix(i)+suffix(j));
        }
      } else if(loops.contains(p)) {
        s.ref=ref("loops");
        S example;
        int n=0;
        for(const auto& r:state.routes) {
          if(!r.enabled || r.cls!=CausalClass::Delayed) continue;
          const int slot=routeSlot(r.src,r.dst);
          if(slot<0 || routeSlotInfo(slot).kind!=RouteKind::Internal || network.noEffect[size_t(slot)]) continue;
          ++n;
          example="example"+suffix(r.src-1)+suffix(portNode(r.dst)-1);
        }
        if(n==1) line(example);
      } else if(loops.withY(loops.getBottom()+40).withHeight(14).contains(p)) s.ref=ref("dotted");
      else if(selected.contains(p)) {
        const int slot=network.selectedSlot();
        if(slot<0) return false;
        const auto id=routeSlotInfo(slot).depthParam;
        const bool disabled=std::any_of(state.routes.begin(),state.routes.end(),[&](const Route& r) {
          return !r.enabled && routeSlot(r.src,r.dst)==slot;
        });
        s.ref=ref(!network.isPresent(slot)?"missing":disabled?"disabled":std::abs(state.params[id])<.00001f?"zero":
                  network.noEffect[size_t(slot)]?"dotted":"linked");
      } else if(left.contains(p)) {
        const auto& graph=network.neural();
        const auto q=graph.viewToScene(graph.getLocalPoint(this,p).toFloat());
        const auto& scene=graph.scene();
        const int node=graph.nodeAt(q);
        const int chip=sbd::r2::net::hitValueChip(scene,q);
        const int link=chip>=0?chip:sbd::r2::net::hitLink(scene,q,6.f/graph.zoom());
        if(graph.connecting()) s.ref=ref("drag"+suffix(graph.connectFrom()-1));
        else if(chip<0 && node>=0) s.ref=ref("node"+suffix(scene.nodes[size_t(node)].key-1));
        else if(link>=0) {
          const auto& info=routeSlotInfo(scene.links[size_t(link)].slot);
          const int i=info.src-1,j=portNode(info.dst)-1;
          s.ref=ref(chip>=0?S("intensity"):i==j?"loop"+suffix(i):"arrow"+suffix(i)+suffix(j));
          line("menu"); line("activate");
        } else if(feed().contains(q.roundToInt())) s.ref=ref("feed");
        else s.ref=ref("network");
        line("keys");
      }
      else return false;
      return true;
    }
    if(sub==1 && pitches.contains(p)) {
      int i=(p.y-pitches.getY()-54)/51;
      if(p.y<pitches.getY()+54 || i<0 || i>=4) s.ref=ref(p.y<pitches.getY()+28?"ratio":"note");
      else {
        s.ref=ref("pitch"+suffix(i));
        auto q=ratio(i);
        if(!std::isfinite(q)) line("no_pitch"); else if(q<.25 || q>16) line("outside");
        if(!useful.active(tunes[i])) {line("unused");line("hear");}
      }
      return true;
    }
    for(int i=0;i<4;++i) if(card[i].contains(p) && p.y<card[i].getY()+42) {
      s.ref=ref(roles[i].helpKey);
      if(roles[i].helpKey.startsWith("silent"))line("hear");
      return true;
    }
    return false;
  }

  void paintOverChildren(G& g) override {
    for(const auto& c:controls)
      if(c->isVisible() && bool(c->getProperties()["u1Dotted"])) dash(g,c->getBounds(),day::titanium);
  }
  R feed() const {
    const auto& graph=network.neural();
    const int bottom=int(std::floor(graph.sceneArea().getBottom()))-2;
    return {70,bottom-26,graph.getWidth()-140,26};
  }
  void drawGraph(G& g,bool front) const {
    const auto& scene=network.neural().scene();
    const auto bus=feed();
    if(!front) {
      box(g,bus,juce::Colour(0xff1e2a33),silver);
      text(g,bus.reduced(16,0),"TO THE MIX",9,light,true);
    }
    for(const auto& n:scene.nodes) {
      const int i=n.key-1;
      if(i<0 || i>=4) continue;
      const auto b=n.box.toNearestInt();
      if(!front) {
        if(!roles[i].direct) continue;
        const int x=b.getCentreX(),y=b.getBottom()+4,end=bus.getY()-1;
        g.setColour(day::orange);
        g.drawArrow({float(x),float(y),float(x),float(end)},2.2f,9,9);
        const R tag(x+10,(end+y)/2-10,46,20);
        box(g,tag,glass,silver);
        text(g,tag,S(state.params[levels[i]],2),11,light,true,true);
        continue;
      }
      const bool active=useful.active(tunes[i]);
      const auto tint=active?day::orange:silver;
      box(g,b,juce::Colour(0xff2f434d),active?tint:juce::Colour(0xff2f434d),8);
      if(!active) dash(g,b,silver);
      if(scene.focusNode>=0 && &n==&scene.nodes[size_t(scene.focusNode)]) {
        g.setColour(light); g.drawRoundedRectangle(n.box.expanded(3),9,1);
      }
      text(g,{b.getX()+12,b.getY()+5,40,22},name(i),13,active?light:silver,true);
      text(g,{b.getX()+50,b.getY()+5,56,22},S::fromUTF8("×")+S(state.params[ratios[i]],2),10,silver,true,true);
      wtpage::trace(g,{b.getX()+14,b.getY()+35,b.getWidth()-28,18},sources[i],tint,1.6f,1);
    }
  }
  void drawPitches(G& g) const {
    box(g,pitches,glass,silver);
    text(g,pitches.reduced(12,5).withHeight(22),"RATIOS   RELATIVE TO THE PLAYED NOTE",10,light,true);
    badges(g,pitches);
    const int x=pitches.getX()+130,w=pitches.getWidth()-162;
    auto axis=[&](double v){return x+int(std::round(w*(std::log2(v)+2)/6));};
    for(double n=.25;n<=16;n=n<1?n*2:n+1) {
      auto px=axis(n);
      const bool octave=std::floor(std::log2(n))==std::log2(n);
      auto colour=n==1?day::orange:silver;
      g.setColour(colour.withAlpha(octave?.54f:.16f));
      g.drawVerticalLine(px,pitches.getY()+53,pitches.getBottom()-20);
      if(octave) text(g,{px-24,pitches.getY()+29,48,20},n==1?S("NOTE"):S::fromUTF8("×")+S(n),10,colour,true,true);
    }
    for(int i=0;i<4;i++) {
      auto row=pitches.reduced(9,0).withY(pitches.getY()+54+51*i).withHeight(48);
      const bool active=useful.active(tunes[i]);
      const auto colour=active?day::orange:silver;
      if(!active) dash(g,row,silver);
      text(g,row.withWidth(45),name(i),12,light,true,true);
      wtpage::trace(g,row.withTrimmedLeft(48).withWidth(54).reduced(1,9),sources[i],colour,1.4f,1);
      const auto val=ratio(i);
      if(val>=.25 && val<=16) {
        const auto cx=axis(val);
        g.setColour(colour); g.fillEllipse(float(cx-5),float(row.getCentreY()-5),10,10);
        text(g,{cx+(val>8?-65:9),row.getY(),56,48},S::fromUTF8("×")+S(val,2),11,colour,true,true);
      } else text(g,row.withTrimmedLeft(118),std::isfinite(val)?S(val,2):S::fromUTF8("—"),11,silver);
    }
  }
  void paint(G& g) override {
    auto plate=[&](R b,const S& title,const S& subTitle) {
      box(g,b,paper,silver,8);
      g.setColour(day::orange);
      g.fillRoundedRectangle(b.getX()+12.f,b.getY()+12.f,4,16,2);
      const int tw=title.length()*10+12;
      text(g,{b.getX()+24,b.getY()+5,tw,30},title,14,ink,true);
      text(g,{b.getX()+24+tw,b.getY()+5,b.getWidth()-32-tw,30},subTitle,10,muted);
    };
    plate(left,!sub?"NETWORK":sub==1?"PITCHES":"MIX",
          !sub?"who transforms whom":sub==1?"where each operator sounds":"who is heard, where, with what grain");
    plate(right,"WAVE","what the network does to the sound");
    capture.paint(g,wave,modes[sub]);
    auto section=[&](R b,int y,S t) {
      text(g,{b.getX()+16,b.getY()+y,b.getWidth()-32,18},t,10,muted,true);
      g.setColour(silver);
      g.drawHorizontalLine(b.getY()+y+9,float(b.getX()+26+t.length()*7),float(b.getRight()-16));
    };
    if(!sub) {
      for(auto b:{selected,grid,loops}) box(g,b,light,silver);
      text(g,selected.reduced(12,4).withHeight(20),"SELECTED LINK",11,ink,true);
      text(g,grid.reduced(10,4).withHeight(20),"ALL LINKS",11,ink,true);
      text(g,grid.reduced(10,0).withY(grid.getY()+21).withHeight(16),S::fromUTF8("rows: source · columns: transformed"),9,muted);
      for(int i=0;i<4;i++) {
        const auto first=cellAt(i,0),top=cellAt(0,i);
        text(g,{grid.getX()+5,first.getY(),41,first.getHeight()},name(i),10,ink,true,true);
        text(g,{top.getX(),grid.getY()+36,41,17},name(i),10,ink,true,true);
        for(int j=0;j<4;j++) {
          const int slot=routeSlot(i+1,j+1);
          const auto id=routeSlotInfo(slot).depthParam;
          const bool set=network.isPresent(slot), focus=slot==network.selectedSlot();
          const auto b=cellAt(i,j);
          box(g,b,focus?ink:paper,focus?day::orange:silver,4);
          if(set && (!useful.active(id)||!possible(id))) dash(g,b,muted);
          text(g,b,set?S(state.params[id],2):S::fromUTF8("—"),11,focus?day::orange:ink,true,true);
        }
      }
      text(g,loops.reduced(16,6).withHeight(20),"LOOPS",11,ink,true);
      text(g,loops.reduced(12,0).withTrimmedLeft(352),"acts on the loops of the network",10,muted);
      text(g,{loops.getX(),loops.getBottom()+8,loops.getWidth(),14},"Drag from one operator to another to link them. Click an arrow or a cell to select it.",10,muted);
      text(g,{loops.getX(),loops.getBottom()+24,loops.getWidth(),14},"Thickness shows intensity. A line down shows the feed to the mix.",10,muted);
      text(g,{loops.getX(),loops.getBottom()+40,loops.getWidth(),14},"Dotted: no effect here.",10,muted);
      return;
    }
    if(sub==1) drawPitches(g);
    else {
      box(g,grain,light,silver);
      text(g,grain.withHeight(20),"CHARACTER",10,ink,true,true);
      text(g,grain.withTrimmedTop(199).withHeight(18),"Scales the operators' CHAR.",10,muted,false,true);
      text(g,grain.withTrimmedTop(217).withHeight(18),"All at 0: no grain added.",10,muted,false,true);
    }
    auto note=left.reduced(12,0).withTrimmedTop(337).withHeight(18);
    if(sub==1) text(g,note,"On a line: harmonic. Between lines: metallic. Dotted: no effect here.",10,muted,false,true);
    else {
      text(g,grain.withTrimmedTop(242).withHeight(16),"A path can raise LVL",10,ink,true,true);
      text(g,grain.withTrimmedTop(258).withHeight(16),"even from zero.",10,ink,true,true);
    }
    for(int i=0;i<4;i++) {
      const auto b=card[i];
      plate(b,name(i),roles[i].caption);
      const bool compact=b.getHeight()==352;
      section(b,compact?36:47,sub==1?"TUNING":"INTERACTIONS");
      if(sub==1) section(b,239,"SOURCE");
      else {
        section(b,compact?139:149,"START");
        section(b,compact?240:249,state.paths.has(i)?"TO THE MIX  /  PATH  /  PAN + LVL BASE STORED":"TO THE MIX");
      }
    }
  }
};
}  // namespace fmpage
