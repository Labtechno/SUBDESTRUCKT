// R2-O (O-2a) : page MATRIX du SOUND DESIGN, tableau en lecture et réseau (voir MatrixPage.h).
#include "ui/MatrixPage.h"
#include "ui/CurveEditors.h"
#include "ui/day/DayStyle.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <future>
#include "core/WtAssets.h"
#include "ui/EngineText.h"
#include <vector>

#include "ui/DesignTokens.h"
#include "ui/DisplayPrefs.h"
#include "ui/r2/R2Network.h"

namespace sbd::ui {

namespace {

#define SBD_U1_MATRIX_PREVIEW
#include "ui/u1/Displays.inc"
#undef SBD_U1_MATRIX_PREVIEW
constexpr int kColH=18,kRowH=24,kSideBySideW=1330;

// quantité signée en pourcentage, vrai signe moins (règle des valeurs signées du produit, comme le menu d'O-1d)
juce::String signedPercent(float v) {
  const int pct = juce::roundToInt(v * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}

juce::String dash() { return juce::String::fromUTF8("\xe2\x80\x94"); }

}  // namespace

// O-2b : identifiants des menus des cellules
constexpr int kMenuSource = 100;    // + source
constexpr int kMenuDest = 1000;     // + indice du paramètre
constexpr int kMenuCurve = 300;     // + courbe
constexpr int kMenuVia = 400;       // + source (400 : None)
constexpr int kMenuViaPart = 480;   // + 1..4 : 25, 50, 75, 100 %
constexpr int kMenuSmooth = 600;    // + 0..4 : 0, 5, 20, 50, 200 ms
constexpr int kMoreAudio = 610, kMoreLock = 611, kMoreRemove = 612, kEditCurve = 613, kInspectorDest = 614;
constexpr float kSmoothMs[5] = {0.0f, 5.0f, 20.0f, 50.0f, 200.0f};

struct MatrixPage::Impl {
  struct Row {
    ModRoute r;
    ModInactive reason=ModInactive::Active;
    std::array<juce::String, kColumns> cells;
  };

  // ---- tableau des rangées (dessiné ; un clic choisit une rangée)
  class Table : public juce::Component {
   public:
    explicit Table(Impl& o) : o_(o) {
      setTitle("Modulation links");
      setWantsKeyboardFocus(true);
    }
    ~Table() override { closeGesture(); }
    void paint(juce::Graphics& g) override { o_.paintRows(g, getLocalBounds()); }
    // O-2b : clic sur une cellule = son réglage ; quantité = glisser horizontal dans le geste de la matrice
    void mouseDown(const juce::MouseEvent& e) override {
      grabKeyboardFocus();
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row < 0) return;
      o_.focusRow = row;
      o_.focusCol = std::max(0, col);
      if (row == static_cast<int>(o_.rows.size())) {  // « + Add link »
        o_.showMenu(row, 1);
        return;
      }
      o_.page.selectLink(o_.rows[static_cast<size_t>(row)].r.id);
      if (e.getNumberOfClicks() > 1) return;  // double-clic : dose nulle
      switch (col) {
        case 0: o_.page.toggleOn(row); break;
        case 1: o_.showMenu(row, 1); break;
        case 2: beginGesture(row, e); break;
        case 3:
          if (e.x >= o_.cellRect(row, 3).getRight() - 18) o_.showMenu(row, 3);  // « ▾ » : liste des destinations
          else o_.page.revealRow(row);                                          // le nom : sa page (O-2d)
          break;
        case 4: o_.page.toggleMode(row); break;
        case 5:
          o_.showMenu(row,5);
          break;
        case 6: o_.showMenu(row, 6); break;
        case 7: o_.showMenu(row, 7); break;
        default: break;
      }
      repaint();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
      if (!inGesture()) return;
      if(dragRow_>=int(o_.rows.size()) || o_.rows[dragRow_].r.id!=dragId_ || o_.selected!=dragId_){closeGesture();return;}
      auto r=o_.rows[dragRow_].r;
      const float distance=vertical_?dragStart_.y-e.position.y:e.position.x-dragStart_.x;
      if(field_==Amount){
        const auto scale=dragFine_ ? tok::fineFactor : 1.0;
        r.depth=juce::jlimit(-1.f,1.f,float(dragStartDepth_+distance*scale*2./250.));
        if(e.mods.isShiftDown()!=dragFine_){
          dragFine_=e.mods.isShiftDown();dragStart_=e.position;dragStartDepth_=r.depth;
        }
      }else{
        int crossed=0;
        const int steps=juce::roundToInt(distance/18.f);
        float value=dragStartDepth_;
        const int n=field_==Part?4:5;
        for(int k=0;k<n&&steps;k++){
          int j=steps>0?k:n-1-k;
          float option=field_==Part?.25f*(j+1):kSmoothMs[j];
          if((option-dragStartDepth_)*steps<=0)continue;
          value=option;
          if(++crossed>=std::abs(steps))break;
        }
        if(field_==Part)r.viaAmount=value;else r.smoothMs=value;
      }
      auto& row=o_.rows[dragRow_];
      if(r==row.r)return;
      const auto result=o_.ctx.proc.modUpdateLive(r);
      if(!result.ok){
        o_.refusal=engineText(result.error);o_.page.repaint(o_.footer);
        return; // Keep the grab and retry from the original point on the next movement.
      }
      if(o_.refusal.isNotEmpty()){o_.refusal.clear();o_.page.repaint(o_.footer);}
      row.r=r;
      for(auto& route:o_.state.routes)if(route.id==r.id)route=r;
      // Publish our own edit before the 10 Hz poll. A genuine external
      // revision must still interrupt the gesture.
      o_.ctx.mod=o_.state;
      o_.revision=++o_.ctx.modRevision;
      row.cells[2]=signedPercent(r.depth);
      if(field_==Part)row.cells[6]=juce::String(modSourceLabel(r.via))+u(" · ")+signedPercent(r.viaAmount).trimCharactersAtStart("+");
      auto& control=*o_.buttons[field_];
      control.setDescription(field_==Amount?row.cells[2]:field_==Part?signedPercent(r.viaAmount):S(r.smoothMs)+" ms");
      control.repaint();o_.neural.image={};o_.neural.repaint();repaint();
    }
    void mouseUp(const juce::MouseEvent&) override { closeGesture(); }
    void mouseDoubleClick(const juce::MouseEvent& e) override {
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row >= 0 && row < static_cast<int>(o_.rows.size()) && col == 2) resetAmount(row);
    }
    bool keyPressed(const juce::KeyPress& k) override {
      const int n = static_cast<int>(o_.rows.size());
      auto& fr = o_.focusRow;
      auto& fc = o_.focusCol;
      const int code = k.getKeyCode();
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey || code == juce::KeyPress::tabKey || code == juce::KeyPress::leftKey ||
          code == juce::KeyPress::rightKey)
        sbd::ui::focusNoteKeyboard();  // O-1k (UI-FOCUS-01) : navigation au clavier dans le tableau, cadre montré
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey) {
        fr = juce::jlimit(0, n, fr + (code == juce::KeyPress::upKey ? -1 : 1));
        if (fr < n) o_.page.selectLink(o_.rows[static_cast<size_t>(fr)].r.id);
        else o_.ensureVisible(fr);
        repaint();
        return true;
      }
      if (code == juce::KeyPress::tabKey) {
        fc = (fc + (k.getModifiers().isShiftDown() ? 7 : 1)) % 8;
        repaint();
        return true;
      }
      if (fr < 0 || fr > n) return false;
      if (code == juce::KeyPress::returnKey) {
        if (fr == n) o_.showMenu(fr, 1);
        else if (fc == 0) o_.page.toggleOn(fr);
        else if (fc == 2) beginEntry(fr);
        else if (fc == 4) o_.page.toggleMode(fr);
        else o_.showMenu(fr, fc == 3 || fc == 5 || fc == 6 || fc == 7 ? fc : 1);
        return true;
      }
      if (fr == n) return false;
      if (code == juce::KeyPress::spaceKey) return o_.page.toggleOn(fr), true;
      if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return o_.chosen(fr, 7, kMoreRemove), true;
      if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) {  // quantité : un pas, une transaction
        auto r = o_.rows[static_cast<size_t>(fr)].r;
        const float step = static_cast<float>((k.getModifiers().isShiftDown() ? tok::fineFactor : 1.0) * 0.01);
        r.depth = juce::jlimit(-1.0f, 1.0f, r.depth + (code == juce::KeyPress::rightKey ? step : -step));
        o_.apply(r);
        return true;
      }
      return false;
    }
    void focusLost(FocusChangeType) override { repaint(); }
    bool inGesture() const { return dragRow_ >= 0; }
    void closeGesture() {
      if (dragRow_ < 0) return;
      dragRow_ = -1;
      o_.ctx.proc.modGestureEnd();  // une seule transaction si la quantité a changé
      o_.changed();
    }
    void closeEntry() {
      if (entry_ == nullptr) return;
      auto e = std::move(entry_);
      removeChildComponent(e.get());
    }

   public:
    unsigned dragId_=0;
    void beginGesture(int row,const juce::MouseEvent& e,int field=Amount,bool vertical=false){
      closeGesture();
      const auto& r=o_.rows[row].r;
      if(field==Part&&r.via==ModSource::None)return;
      field_=field;vertical_=vertical;dragRow_=row;dragId_=r.id;
      dragStart_=e.position;dragFine_=e.mods.isShiftDown();
      dragStartDepth_=field==Amount?r.depth:field==Part?r.viaAmount:r.smoothMs;
      o_.ctx.proc.modGestureBegin();
    }
    void resetAmount(int row){
      closeGesture();
      if(row<0||row>=int(o_.rows.size()))return;
      auto r=o_.rows[row].r;
      if(r.depth!=0.f){r.depth=0.f;o_.apply(r);}
    }
    void beginEntry(int row) {
      closeEntry();
      entry_ = std::make_unique<juce::TextEditor>();
      auto* ed = entry_.get();
      addAndMakeVisible(*ed);
      ed->setBounds(o_.cellRect(row, 2).reduced(2, 4));
      ed->setFont(uiFont(tok::fontLabel));
      ed->setText(juce::String(juce::roundToInt(o_.rows[static_cast<size_t>(row)].r.depth * 100.0f)), false);
      ed->selectAll();
      const auto id = o_.rows[static_cast<size_t>(row)].r.id;
      ed->onReturnKey = [this, id] {
        const auto t = entry_ != nullptr ? entry_->getText() : juce::String();
        closeEntry();
        if (const int r = o_.rowOf(id); r >= 0) o_.page.setAmountText(r, t);
      };
      ed->onEscapeKey = [this] { closeEntry(); };
      ed->onFocusLost = [this] { closeEntry(); };
      ed->grabKeyboardFocus();
    }
    Impl& o_;
    int dragRow_ = -1;
    juce::Point<float> dragStart_;
    bool dragFine_ = false;
    float dragStartDepth_ = 0.0f;
    int field_=Amount;
    bool vertical_=false;
    std::unique_ptr<juce::TextEditor> entry_;
  };

  using R=juce::Rectangle<int>;
  using P=juce::Point<float>;
  using S=juce::String;
  using G=juce::Graphics;
  using Layout=sbd::r2::net::MatrixLayout;
  static S u(const char* x){return S::fromUTF8(x);}
  static void text(G& g,R b,S s,float h=11,juce::Colour c=day::graphite,bool centre=false){
    if(b.isEmpty())return;
    g.setColour(c);g.setFont(uiFont(h,true));
    g.drawFittedText(s,b,centre?juce::Justification::centred:juce::Justification::centredLeft,1,.65f);
  }
  static void dotted(G& g,R b,juce::Colour colour){
    juce::Path box,path;box.addRoundedRectangle(b.toFloat().reduced(1),4);
    const float d[]={3,3};
    juce::PathStrokeType(1).createDashedStroke(path,box,d,2);
    g.setColour(colour);g.fillPath(path);
  }
  struct Split : juce::Component {
    Impl& o;
    int start=0;
    explicit Split(Impl& x):o(x){setTitle("Network and list");setWantsKeyboardFocus(true);setMouseCursor(juce::MouseCursor::UpDownResizeCursor);}
    void mouseDown(const juce::MouseEvent&)override{grabKeyboardFocus();start=o.lift;}
    void mouseDrag(const juce::MouseEvent& e)override{o.moveSplit(start-e.getDistanceFromDragStartY());}
    bool keyPressed(const juce::KeyPress& k)override{
      int d=k==juce::KeyPress::upKey?1:k==juce::KeyPress::downKey?-1:0;
      if(d)o.moveSplit(o.lift+d*kRowH);
      return d!=0;
    }
    void focusGained(FocusChangeType)override{repaint();}
    void focusLost(FocusChangeType)override{repaint();}
    void paint(G& g)override{
      auto r=getLocalBounds();auto h=r.withSizeKeepingCentre(72,12);
      g.setColour(day::graphite.withAlpha(.25f));g.fillRect(r.withSizeKeepingCentre(r.getWidth(),1));
      g.setColour(juce::Colour(0xffe6eaed));g.fillRoundedRectangle(h.toFloat(),5);
      g.setColour(hasKeyboardFocus(false)?day::modulation:day::graphite);g.drawRoundedRectangle(h.toFloat(),5,1);
      text(g,h,"I   I   I",9,day::graphite,true);
      text(g,r.withTrimmedLeft(h.getRight()+10),o.lift?"drag down: the network comes back":"drag up: the list grows",10);
    }
  };
  struct Network : NeuralView {
    Impl& o;
    struct Wire {unsigned id;juce::Path path;R badge;int src,dst;bool inactive;};
    std::vector<Wire> wires;
    std::array<R,kNumModSources> ports{};
    std::array<R,8> families{};
    std::array<R,7> zones{},more{};
    std::map<int,R> targets;
    int expanded=-1,offset=0,limit=0,from=0;
    unsigned gesture=0;
    P end;
    bool reduced=false;
    static constexpr int first[]={1,9,14,18,21,25,28,34,38};
    static constexpr const char* names[]={"MIDI","ENV","LFO","RANDOM","MACRO","FOLLOWERS","Y2","TENSOR"};
    static constexpr const char* groups[]={"WT","FM","CROSS","DST","FLT","ENV/LFO","OUT"};
    std::array<int,7> totals{},links{},hidden{};
    juce::Image image;
    std::optional<std::array<float,kNumModSources>> activity;
    decltype(sbd::r2::net::MatrixData{}.destEffective) effective;
    void ring(G& g,P p,float value){
      int steps=std::min(6,int(std::lround(std::abs(value)*6)));
      if(!steps)return;
      juce::Path arc;arc.addCentredArc(p.x,p.y,6,6,0,0,float(steps)*juce::MathConstants<float>::pi/3,true);
      g.setColour(juce::Colours::white);g.strokePath(arc,juce::PathStrokeType(1));
    }
    explicit Network(Impl& v):NeuralView(v.page,"Modulation links, network"),o(v){}
    void geometry(sbd::r2::net::Scene& sc){
      wires.clear();targets.clear();more={};zones={};ports={};hidden={};totals={};links={};families={};image={};
      const int w=getWidth(),h=getHeight();
      if(w<240||h<180)return;
      reduced=h<=180;
      auto r=getLocalBounds().reduced(14,24);
      const auto* pick=o.find(o.selected);
      std::array<std::vector<int>,7> dest;
      for(auto& row:o.rows){
        int k=idx(row.r.dest),d=Layout::domainOf(row.r.dest);
        auto& v=dest[d];
        ++links[d];
        if(std::find(v.begin(),v.end(),k)==v.end())v.push_back(k);
        totals[d]=int(v.size());
      }
      if(reduced){
        if(pick){
          ports[int(pick->source)]={w/3-14,h/2-9,18,18};
          targets[idx(pick->dest)]={2*w/3-4,h/2-9,w/3-18,18};
        }
      } else {
        const int sw=int(w*.40f),dw=int(w*.33f);
        const int top=r.getY(),height=r.getHeight();
        for(int i=0;i<8;i++){
          int a=i==0?0:i+1,b=i+2;
          auto& f=families[i];
          f={14,top+height*a/9,sw,height*b/9-height*a/9-2};
          auto row=f.withTrimmedLeft(63).reduced(1,0);
          const int count=i?first[i+1]-first[i]:4;
          for(int k=first[i];k<first[i+1];k++){
            int j=k-first[i],l=j%count;
            int y=row.getY()+(i?0:j/4*row.getHeight()/2);
            ports[k]={row.getX()+l*row.getWidth()/count,y,(l+1)*row.getWidth()/count-l*row.getWidth()/count,i?row.getHeight():row.getHeight()/2};
          }
        }
        // Keep two slots per family under full load. Spare rows go to the
        // families still needing them, or to the single expanded family.
        std::array<int,7> cap{};
        int unit=std::min(16,std::max(4,(height-14)/28));
        int left=(height-14)/unit-7;
        if(expanded>=0){
          left-=6;
          if(pick&&o.rowOf(o.selected)>=0){
            auto d=Layout::domainOf(pick->dest);
            if(d!=expanded){cap[d]=1;--left;}
          }
          cap[expanded]=std::max(1,left-1);
        } else {
          for(int d=0;d<7;d++){cap[d]=std::min(totals[d],2);left-=cap[d]+int(totals[d]>cap[d]);}
          for(int j=0;j<64;j++)for(int d=0;d<7;d++)
            if(totals[d]>cap[d] && (left>0||totals[d]==cap[d]+1)){
              ++cap[d];if(totals[d]!=cap[d])--left;
            }
        }
        int used=0;
        for(int d=0;d<7;d++)used+=1+cap[d]+int(d==expanded||totals[d]>cap[d]||(expanded>=0&&d!=expanded));
        int y=top;
        for(int d=0;d<7;d++){
          const bool opened=d==expanded;
          const bool group=opened||totals[d]>cap[d]||(expanded>=0&&d!=expanded);
          int slots=1+cap[d]+int(group);
          int bottom=d==6?r.getBottom():y+slots*unit+2+(height-14-used*unit)/7;
          auto& z=zones[d];z={w-14-dw,y,dw,bottom-y-2};y=bottom;
          if(group)more[d]=z.withHeight(unit).withBottomY(z.getBottom()).withTrimmedLeft(55);
          int start=0;
          auto& list=dest[d];
          if(opened){
            limit=std::max(0,int(list.size())-cap[d]);start=offset=juce::jlimit(0,limit,offset);
          }
          hidden[d]=std::max(0,totals[d]-cap[d]);
          auto last=std::min(totals[d],start+cap[d]);
          if(pick && last>start){
            auto pos=std::find(list.begin(),list.end(),idx(pick->dest));
            // Pin the selected label on the edge it left. Keeping it on
            // the opposite edge would hide the final destination forever.
            if(pos<list.begin()+start)std::iter_swap(pos,list.begin()+start);
            else if(pos!=list.end()&&pos>=list.begin()+last)std::iter_swap(pos,list.begin()+last-1);
          }
          for(int j=start;j<last;j++)targets[list[j]]=R(z.getX()+53,z.getY()+unit*(1+j-start),dw-58,unit);
        }
      }
      int ordinal=0;
      for(auto& row:o.rows){
        const auto& m=row.r;
        if(reduced&&m.id!=o.selected)continue;
        int k=idx(m.dest),d=Layout::domainOf(m.dest);
        auto start=socket(int(m.source));
        auto box=targets.count(k)?targets.at(k):more[d];
        P finish(float(box.getX()+5),box.getCentreY());
        Wire wire{m.id,{}, {},int(m.source),k,row.reason!=ModInactive::Active};
        float mid=w*.518f;
        const float by=juce::jlimit(32.f,h-32.f,(start.y+finish.y)*.5f);
        wire.badge=R(int(mid)-25,int(by)-9,50,18);
        if(o.rows.size()<=6&&!reduced){
          const int step=std::max(19,(h-50)/int(o.rows.size()));
          wire.badge.setY(25+step*ordinal+(step-18)/2);
        }
        ++ordinal;
        auto c=wire.badge.getCentre().toFloat();
        wire.path.startNewSubPath(start);
        wire.path.cubicTo(mid-46,start.y,mid-66,c.y,c.x,c.y);
        wire.path.cubicTo(mid+66,c.y,mid+46,finish.y,finish.x,finish.y);
        wires.push_back(std::move(wire));
      }
      for(auto& link:sc.links)for(auto& wire:wires)if(wire.id==link.id){
        link.valueBox=wire.badge.toFloat();link.value=signedPercent(o.find(wire.id)->depth);
      }
    }
    P socket(int k)const{
      auto b=ports[k];return {float(b.getCentreX()),float(b.getCentreY()-(b.getHeight()>=28?5:0))};
    }
    bool shown(const Wire& w)const{return wires.size()<=6||w.id==o.selected||w.id==o.hover;}
    unsigned badgeAt(P p)const{
      for(auto& w:wires)if(shown(w)&&w.badge.contains(p.roundToInt()))return w.id;
      return 0;
    }
    unsigned at(P p)const{
      if(auto id=badgeAt(p))return id;
      float distance=5;unsigned id=0;
      for(auto& w:wires){
        P nearest;w.path.getNearestPoint(p,nearest);
        if(auto d=p.getDistanceFrom(nearest);d<distance){distance=d;id=w.id;}
      }
      return id;
    }
    int groupAt(P p)const{for(int i=0;i<7;i++)if(zones[i].contains(p.roundToInt()))return i;return -1;}
    void mouseWheelMove(const juce::MouseEvent& e,const juce::MouseWheelDetails& wheel) override{
      if(expanded>=0 && groupAt(e.position)==expanded && limit>0){
        offset=juce::jlimit(0,limit,offset+(wheel.deltaY<0?1:-1));o.rebuildScene();
      }else NeuralView::mouseWheelMove(e,wheel);
    }
    void mouseMove(const juce::MouseEvent& e)override{
      auto id=at(e.position);
      if(id!=o.hover){o.hover=id;image={};repaint();}
    }
    void mouseExit(const juce::MouseEvent&)override{if(o.hover){o.hover=0;image={};repaint();}}
    void choose(int src,int dst){
      unsigned id=0;
      for(auto& row:o.rows)if((src&&int(row.r.source)==src)||idx(row.r.dest)==dst){
        if(!id||row.r.id==o.selected)id=row.r.id;
      }
      if(id)o.page.selectLink(id);else if(src)o.page.hostFocusNode(src);
    }
    void mouseDown(const juce::MouseEvent& e)override{
      grabKeyboardFocus();auto pt=e.getPosition();from=0;
      for(int d=0;d<7;d++)if(more[d].contains(pt)&& (hidden[d]||d==expanded)){
        expanded=d==expanded?-1:d;offset=0;o.rebuildScene();return;
      }
      if(auto id=badgeAt(e.position)){
        o.page.selectLink(id);if(e.getNumberOfClicks()==1){gesture=id;o.table.beginGesture(o.rowOf(id),e);}return;
      }
      for(int i=1;i<kNumModSources;i++)if(ports[i].contains(pt)){from=i;end=e.position;return;}
      for(auto& [key,box]:targets)if(box.contains(pt)){choose(0,key);return;}
      if(auto id=at(e.position))o.page.selectLink(id);
      else o.page.hostClearSelection();
    }
    void mouseDrag(const juce::MouseEvent& e)override{
      if(gesture){if(o.selected==gesture)o.table.mouseDrag(e);return;}
      if(from){end=e.position;repaint();}
    }
    void mouseUp(const juce::MouseEvent& e)override{
      if(gesture){gesture=0;o.table.closeGesture();}
      if(!from)return;
      int key=from;from=0;repaint();
      if(e.getDistanceFromDragStart()<4)choose(key,-1);
      else if(int d=groupAt(e.position);d>=0)o.cableMenu(ModSource(key),d);
    }
    void mouseDoubleClick(const juce::MouseEvent& e)override{
      if(auto id=badgeAt(e.position)){gesture=0;o.table.resetAmount(o.rowOf(id));}
      else if(auto id=at(e.position))o.page.selectLink(id);
    }
    bool keyPressed(const juce::KeyPress& key)override{
      if(key==juce::KeyPress::escapeKey&&(from||gesture)){from=0;gesture=0;o.table.closeGesture();repaint();return true;}
      return NeuralView::keyPressed(key);
    }
    void draw(G& g){
      auto b=getLocalBounds();
      auto light=juce::Colour(0xffdae5ed),ink=juce::Colour(0xff293844);
      g.setColour(juce::Colour(0xff384956));g.fillRoundedRectangle(b.toFloat(),8);
      text(g,b.reduced(14,3).withHeight(18),reduced?u("NETWORK · REDUCED"):"NETWORK",11,light);
      text(g,b.reduced(14,3).withHeight(18).removeFromRight(210),reduced?S(int(o.rows.size()))+" cables":"sources on the left, settings on the right",10,light,true);
      if(!reduced){
        for(int i=0;i<8;i++){
          g.setColour(ink);g.fillRoundedRectangle(families[i].toFloat(),4);
          text(g,families[i].withWidth(62).withTrimmedLeft(4),names[i],9,light);
        }
        for(int i=0;i<7;i++){
          auto z=zones[i];auto c=Layout::domainColour(i);
          g.setColour(ink);g.fillRoundedRectangle(z.toFloat(),4);
          g.setColour(c);g.fillRect(z.withWidth(3));
          auto head=z.withHeight(std::min(14,z.getHeight()/std::max(1,1+int(!more[i].isEmpty()))));
          text(g,head.withTrimmedLeft(6).withWidth(49),groups[i],10,c);
          auto label=S(totals[i])+(totals[i]==1?" SETTING":" SETTINGS")+u(" · ")+S(links[i])+(links[i]==1?" LINK":" LINKS");
          text(g,head.withTrimmedLeft(57).withTrimmedRight(14),label,8.5f,light,true);
          text(g,head.removeFromRight(13),"+",10,light,true);
          if(i==expanded||hidden[i])text(g,more[i],i==expanded?S("collapse"):"+ "+S(hidden[i])+" more",10,juce::Colour(0xffffca65));
        }
      }
      for(int pass=0;pass<2;pass++)for(auto& w:wires){
        bool active=w.id==o.selected||w.id==o.hover;
        if(active!=bool(pass))continue;
        g.setColour(modSourceColour(ModSource(w.src)).withAlpha(active?1.f:wires.size()>6?.19f:.69f));
        juce::PathStrokeType stroke(active?2.8f:1.55f);
        if(w.inactive){float ds[]={4,4};juce::Path d;stroke.createDashedStroke(d,w.path,ds,2);g.fillPath(d);}
        else g.strokePath(w.path,stroke);
      }
      auto jack=[&](P pt,juce::Colour c,float radius){
        g.setColour(c);g.fillEllipse(pt.x-radius,pt.y-radius,2*radius,2*radius);
        g.setColour(light);g.drawEllipse(pt.x-radius,pt.y-radius,2*radius,2*radius,.7f);
      };
      for(int i=1;i<kNumModSources;i++){
        auto t=ports[i];if(t.isEmpty())continue;
        bool linked=std::any_of(wires.begin(),wires.end(),[i](const Wire& w){return w.src==i;});
        const float radius=std::min(5.f,t.getHeight()*.21f);
        if(activity)ring(g,socket(i),(*activity)[i]);
        jack(socket(i),linked?modSourceColour(ModSource(i)):juce::Colours::black,radius);
        static constexpr const char* labels[]={"","VELOCITY","NOTE","BEND","MOD WHEEL","BREATH","EXPRESSION","PRESSURE","SUSTAIN",
          "AMP","1","2","3","4","1","2","3","4","HOLD","SMOOTH","CHAOS","1","2","3","4","WT","FM","GLOBAL","WT1","WT2","FM1","FM2","GL1","GL2","A","B","C","D"};
        auto name=S(reduced?modSourceLabel(ModSource(i)):labels[i]).toUpperCase();
        if(reduced)t=R(18,t.getY(),t.getX()-24,18);
        else {
          if(i>=28)name=name.fromLastOccurrenceOf(" ",false,false);
          if(t.getHeight()>=28)t=t.removeFromBottom(12);
          else t=t.withTrimmedLeft(t.getWidth()/2+5);
        }
        text(g,t,name,8,light,true);
      }
      for(auto& [key,box]:targets){
        if(effective.count(key))ring(g,{float(box.getX()+5),float(box.getCentreY())},effective.at(key));
        auto colour=Layout::domainColour(Layout::domainOf(ParamId(key)));
        jack({float(box.getX()+5),float(box.getCentreY())},colour,3.8f);
        text(g,box.withTrimmedLeft(13),S(paramSpec(key).name).toUpperCase(),10,light);
      }
      for(auto& w:wires)if(shown(w)){
        const auto* route=o.find(w.id);
        if(!route)continue;
        g.setColour(w.id==o.selected?modSourceColour(route->source):juce::Colour(0xff16232e));
        g.fillRoundedRectangle(w.badge.toFloat(),8);
        if(w.inactive)dotted(g,w.badge,light);
        text(g,w.badge,(w.inactive?"! ":"")+signedPercent(route->depth),10,juce::Colours::white,true);
      }
      if(!reduced)text(g,b.removeFromBottom(22).withTrimmedLeft(14),wires.size()>6 && o.rowOf(o.selected)>=0?
        S(int(wires.size()))+" cables: the selected link stays bright, the others fade":u("cable: a link · badge: its amount · dotted: inactive link"),10,light);
    }
    void paint(G& g)override{
      if(!image.isValid()){
        image=juce::Image(juce::Image::ARGB,getWidth()*2,getHeight()*2,true);
        G gg(image);gg.addTransform(juce::AffineTransform::scale(2));draw(gg);
      }
      g.drawImage(image,getLocalBounds().toFloat());
      if(from){g.setColour(modSourceColour(ModSource(from)));g.drawLine({socket(from),end},2);}
      if(focusShown(*this,true)){g.setColour(tok::focus);g.drawRect(getLocalBounds(),1);}
    }
  };
  MatrixPage& page;
  UiContext& ctx;
  std::function<S(ParamId)> locate;
  struct Strip:Plate {Strip():Plate("",tok::mod){}void paint(G&)override{}};
  Strip strip;
  Plate tablePlate{"LINKS",day::modulation};
  struct EffectPlate : Plate {
    R window;
    EffectPlate():Plate("EFFECT",day::modulation){}
    void paint(G& g)override{
      Plate::paint(g);
      g.setColour(juce::Colour(0xff3d505e));g.fillRoundedRectangle(window.toFloat(),8);
    }
  } advancedPlate;
  class List:public juce::Viewport {
    Impl& o;
   public:
    explicit List(Impl& v):o(v){}
    void visibleAreaChanged(const R&)override{o.page.repaint(o.footer);}
  };
  Table table;
  List viewport;
  Split split;
  ModLinksCounter counter;
  Network neural;
  MatrixPreview demo;
  int lift=0,maximum=0,view=0,rank=0;
  R footer,header,graph,settings,palette,screen;
  S reason,refusal;
  juce::ComboBox filterMode;
  std::array<juce::TextButton, 4> filterButtons;
  juce::TextEditor search;
  PointCurveEditor curveEditor{"CURVE",tok::mod,false};
  enum {Src,Dest,On,Lock,Remove,Amount,Mode,Via,Part,Smooth,Rate,Time,Curve,Shape,Count=Shape+7};
  static constexpr const char* names[]={"SOURCE","DESTINATION","ON","LOCK","REMOVE","AMOUNT","MODE","VIA","VIA AMT","SMOOTH","RATE","OVER TIME","CURVE",
    "LINEAR","EXPONENTIAL","LOGARITHMIC","S-CURVE","STEPPED","FOLD","CUSTOM"};
  struct Field:juce::Button{
    Impl& o;int index;
    Field(Impl& v,int i):Button(names[i]),o(v),index(i){
      setComponentID("mx."+S(i));setTitle(names[i]);setWantsKeyboardFocus(true);
      onClick=[this]{o.action(index);};
    }
    void paintButton(G& g,bool,bool)override{o.paintField(g,index,getLocalBounds());}
    bool wheel()const{return index==Amount||index==Part||index==Smooth;}
    bool turned=false;
    void mouseDown(const juce::MouseEvent& e)override{
      if(!wheel())return Button::mouseDown(e);
      turned=false;
      grabKeyboardFocus();int row=o.rowOf(o.selected);
      if(row>=0&&e.getNumberOfClicks()==1)o.table.beginGesture(row,e,index,true);
    }
    void mouseDrag(const juce::MouseEvent& e)override{
      if(!wheel())return Button::mouseDrag(e);
      if(std::abs(e.getDistanceFromDragStartY())>=9)turned=true;
      o.table.mouseDrag(e);
    }
    void mouseUp(const juce::MouseEvent& e)override{
      if(!wheel())return Button::mouseUp(e);
      const bool menu=index!=Amount&&o.table.inGesture()&&!turned&&!e.mouseWasDraggedSinceMouseDown()&&getLocalBounds().contains(e.getPosition());
      o.table.closeGesture();
      if(menu)o.action(index);
    }
    void mouseDoubleClick(const juce::MouseEvent&)override{
      if(index==Amount)o.table.resetAmount(o.rowOf(o.selected));
    }
    bool keyPressed(const juce::KeyPress& k)override{
      if(k==juce::KeyPress::returnKey||k==juce::KeyPress::spaceKey){o.action(index);return true;}
      int d=k==juce::KeyPress::rightKey||k==juce::KeyPress::upKey?1:k==juce::KeyPress::leftKey||k==juce::KeyPress::downKey?-1:0;
      if(d&&(index==Rate||index==Mode)){
        auto* r=o.find(o.selected);
        if(r&&(index==Rate?r->rate==ModRate::Audio:modSpan(*r,o.rowMask)==ModSpan::Bipolar)!=(d>0))o.action(index);
        return true;
      }
      if(d&&(index==Part||index==Smooth)){
        const auto* r=o.find(o.selected);
        if(!r||(index==Part&&r->via==ModSource::None))return true;
        int n=index==Part?4:5;
        float value=index==Part?r->viaAmount:r->smoothMs;
        for(int i=0;i<n;i++){
          int q=d>0?i:n-1-i;
          float option=index==Part?.25f*(q+1):kSmoothMs[q];
          if((option-value)*d<=0)continue;
          o.chosen(o.rowOf(o.selected),7,index==Part?kMenuViaPart+q+1:kMenuSmooth+q);break;
        }
        return true;
      }
      if(d&&index==Amount)return o.table.keyPressed(juce::KeyPress(d==1?juce::KeyPress::rightKey:juce::KeyPress::leftKey,k.getModifiers(),0));
      if(d&&index>=Time){
        const int next=index>=Shape?Shape+(index-Shape+7+d)%7:index==Time?Curve:Time;
        o.buttons[next]->grabKeyboardFocus();o.action(next);return true;
      }
      return Button::keyPressed(k);
    }
  };
  std::array<std::unique_ptr<Field>,Count> buttons;
  void moveSplit(int value){lift=juce::jlimit(0,maximum,value);page.resized();}
  void action(int field){
    if(field==Time||field==Curve){page.showEffect(field-Time);return;}
    const int row=rowOf(selected);if(row<0)return;
    const auto r=rows[row].r;
    if(field>=Shape){chosen(row,5,kMenuCurve+field-Shape);return;}
    switch(field){
      case On:return page.toggleOn(row);
      case Lock:return chosen(row,7,kMoreLock);
      case Remove:return chosen(row,7,kMoreRemove);
      case Rate:return chosen(row,7,kMoreAudio);
      case Mode:return page.toggleMode(row);
      case Amount:page.selectLink(r.id);return table.beginEntry(row);
      case Src:return showMenu(row,1);
      case Dest:return showMenu(row,3);
      case Via:return showMenu(row,6);
      default:break;
    }
    if(field==Part&&r.via==ModSource::None)return;
    juce::PopupMenu menu;
    for(int k=0;k<(field==Part?4:5);k++){
      if(field==Part)menu.addItem(kMenuViaPart+1+k,S(25*(1+k))+" %",true,r.viaAmount==.25f*(1+k));
      else menu.addItem(kMenuSmooth+k,S(int(kSmoothMs[k]))+" ms",true,r.smoothMs==kSmoothMs[k]);
    }
    juce::Component::SafePointer<MatrixPage> safe(&page);
    menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(buttons[field].get()),[safe,id=r.id](int res){
      if(safe&&res&&safe->selectedLink()==id)safe->cellMenuChosen(safe->d_->rowOf(id),7,res);
    });
  }
  S rejected(ModSource src,ParamId dest)const{
    auto copy=ctx.proc.currentMod();
    if(modLinkedId(copy,src,dest))return {};
    ModRoute r;r.id=copy.nextId++;r.source=src;r.dest=dest;r.depth=.25f;
    copy.routes.push_back(r);
    std::string err;
    if(!validateModMatrix(copy,err))return engineText(err);
    auto st=modRouteStatus(copy).back();return st==ModInactive::Active?S():engineText(modInactiveText(st));
  }
  juce::PopupMenu cableChoices(ModSource source,int group)const{
    juce::PopupMenu menu;
    for(int k=0;k<kNumParams;k++)if(paramModulatable(ParamId(k))&&Layout::domainOf(ParamId(k))==group){
      S why=rejected(source,ParamId(k));
      menu.addItem(kMenuDest+k,S(paramSpec(k).name)+(why.isNotEmpty()?u(" · ")+why:S()),why.isEmpty());
    }
    return menu;
  }
  void cableMenu(ModSource src,int group){
    juce::Component::SafePointer<MatrixPage> safe(&page);
    cableChoices(src,group).showMenuAsync(juce::PopupMenu::Options(),[safe,src,group](int res){
      if(!safe||res<kMenuDest||res>=kMenuDest+kNumParams)return;
      safe->connectCable(src,group,ParamId(res-kMenuDest));
    });
  }
  void syncAdvanced(){
    const auto* r=find(selected);
    bool visible=r&&rowOf(selected)>=0;
    rank=0;reason.clear();
    for(int k=0;k<Count;k++){
      auto& b=*buttons[k];
      b.setEnabled(k==Time||k==Curve||visible);
      b.repaint();
    }
    if(visible){
      buttons[Part]->setEnabled(r->via!=ModSource::None);
      buttons[Src]->setDescription(modSourceLabel(r->source));
      buttons[Dest]->setDescription(paramSpec(r->dest).name);
      buttons[Via]->setDescription(r->via==ModSource::None?"None":modSourceLabel(r->via));
      buttons[Part]->setDescription(signedPercent(r->viaAmount));
      buttons[Amount]->setDescription(signedPercent(r->depth));
      buttons[Mode]->setDescription(modSpan(*r,rowMask)==ModSpan::Bipolar?"BIPOLAR":"UNIPOLAR");
      buttons[Smooth]->setDescription(S(r->smoothMs)+" ms");
      buttons[On]->setToggleState(r->enabled,juce::dontSendNotification);
      buttons[Lock]->setToggleState(r->locked,juce::dontSendNotification);
      buttons[Rate]->setToggleState(r->rate==ModRate::Audio,juce::dontSendNotification);
      for(int k=Shape;k<Count;k++)buttons[k]->setToggleState(k-Shape==int(r->curve),juce::dontSendNotification);
      rank=int(r-state.routes.data())+1;
      auto st=rows[rowOf(selected)].reason;
      if(st!=ModInactive::Active)reason="Link "+S(rank)+" inactive: "+engineText(modInactiveText(st));
      if(!curveEditor.isMouseButtonDown()&&r->curve==ModCurve::Custom)
        curveEditor.setPoints(r->numPoints,r->px.data(),r->py.data());
    }
    curveEditor.setVisible(visible&&view==1&&r->curve==ModCurve::Custom);
    if(!visible||view||demo.selection!=selected)demo.clear();
    if(!visible)for(int k=0;k<Count;k++)buttons[k]->setDescription({});
    page.repaint();
  }
  static void plot(G& g,R b,const ModRoute& r,int kind,juce::Colour c){
    juce::Path p;
    for(int k=0;k<=128;k++){
      float x=k/128.f,y=modCurveValue(ModCurve(kind),r.numPoints,r.px.data(),r.py.data(),x);
      P pt(b.getX()+x*b.getWidth(),b.getBottom()-y*b.getHeight());
      if(k)p.lineTo(pt);else p.startNewSubPath(pt);
    }
    g.setColour(c);g.strokePath(p,juce::PathStrokeType(1.6f));
  }
  void paintField(G& g,int k,R b)const{
    auto* r=rank?find(selected):nullptr;
    if(focusShown(*buttons[k],true))dotted(g,b,tok::focus);
    b=b.reduced(2);
    if(k==Time||k==Curve){
      day::painter().key(g,b.toFloat(),names[k],day::State::rest,k-Time==view?day::modulation:juce::Colour());return;
    }
    auto dim=juce::Colour(0xff46545e);
    if(k>=Shape){
      bool chosen=r&&int(r->curve)==k-Shape;
      g.setColour(chosen?juce::Colour(0xffd5e0f0):dim);
      g.fillRoundedRectangle(b.toFloat(),5);
      auto c=chosen?day::modulation:juce::Colours::white;
      text(g,b.removeFromTop(17).reduced(3,0),names[k],9,c);
      if(r)plot(g,b.reduced(7,6),*r,k-Shape,c);return;
    }
    if(k==Src||k==Dest||k==Via){
      text(g,b.removeFromTop(15),names[k],10);
      if(k==Via)b.setHeight(29);
      S value=r?(k==Src?S(modSourceLabel(r->source)):k==Dest?S(paramSpec(r->dest).name):
        r->via==ModSource::None?S("None"):S(modSourceLabel(r->via))):u("—");
      g.setColour(juce::Colours::white);g.fillRoundedRectangle(b.toFloat(),4);
      text(g,b.reduced(5,0),value+u("  ▾"),12);return;
    }
    if(k==On||k==Lock||k==Remove){
      bool lit=r&&((k==On&&r->enabled)||(k==Lock&&r->locked));
      day::painter().key(g,b.toFloat(),names[k],day::State::rest,lit?day::modulation:juce::Colour());return;
    }
    bool bipolar=r&&modSpan(*r,rowMask)==ModSpan::Bipolar;
    bool audio=r&&r->rate==ModRate::Audio;
    bool big=k==Amount;
    bool two=k==Mode||k==Rate;
    if(!big)text(g,b.removeFromTop(17),names[k],10,dim,true);
    int size=std::min(b.getWidth()-6,big?std::min(69,b.getHeight()-35):32);
    if(size<1)return;
    auto dial=b.removeFromTop(size+4).withSizeKeepingCentre(size,size).toFloat();
    auto c=dial.getCentre();
    auto val=!r?0.f:big?.5f+.5f*r->depth:k==Mode?float(bipolar):k==Rate?float(audio):
      k==Part?juce::jlimit(0.f,1.f,(r->viaAmount-.25f)/.75f):std::min(1.f,r->smoothMs/200);
    if(k==Smooth&&r)for(int j=0;j<5;j++)if(r->smoothMs==kSmoothMs[j])val=j*.25f;
    g.setColour(juce::Colour(0x44333d42));g.fillEllipse(dial.translated(0,2));
    g.setColour(big?day::graphite:juce::Colours::white);g.fillEllipse(dial);
    g.setColour(dim);g.drawEllipse(dial,1.3f);
    g.setColour(big?juce::Colours::white:day::graphite);
    g.drawLine({c.getPointOnCircumference(size*.19f,(val-.5f)*4.8f),c.getPointOnCircumference(size*.43f,(val-.5f)*4.8f)},2);
    if(big)text(g,b.removeFromTop(15),"AMOUNT",11,dim,true);
    if(two){
      bool second=k==Mode?bipolar:audio;
      text(g,b.removeFromTop(14),k==Mode?"UNIPOLAR":"CONTROL",10,second?juce::Colours::grey:day::graphite,true);
      text(g,b.removeFromTop(14),k==Mode?"BIPOLAR":"AUDIO",10,second?day::graphite:juce::Colours::grey,true);
    }else{
      S value=!r?u("—"):big?signedPercent(r->depth):k==Part?S(r->viaAmount*100.,2).trimCharactersAtEnd("0").trimCharactersAtEnd(".")+" %":S(r->smoothMs,2).trimCharactersAtEnd("0").trimCharactersAtEnd(".")+" ms";
      text(g,b.removeFromTop(16),value,12,day::graphite,true);
    }
    if(k==Part&&r&&r->via==ModSource::None)dotted(g,buttons[k]->getLocalBounds().reduced(2),dim);
  }

  Impl(MatrixPage& p,UiContext& c,std::function<S(ParamId)> loc)
    :page(p),ctx(c),locate(std::move(loc)),table(*this),viewport(*this),split(*this),counter(c),neural(*this){
    viewport.setViewedComponent(&table,false);
    viewport.setScrollBarsShown(true,false);
    viewport.setScrollBarThickness(12);
    for(auto* child:std::initializer_list<juce::Component*>{&strip,&tablePlate,&advancedPlate,&viewport,&counter,&neural,&split,&search})
      p.addAndMakeVisible(child);
    for(int k=0;k<Count;k++){
      buttons[k]=std::make_unique<Field>(*this,k);p.addAndMakeVisible(*buttons[k]);
    }
    curveEditor.setPlain(true);p.addChildComponent(curveEditor);
    p.addChildComponent(filterMode); // model for the four direct filter controls
    const char* filterNames[] = {"ALL", "ACTIVE", "INACTIVE", "MODULATED"};
    for (int i = 0; i < 4; ++i) {
      auto& button = filterButtons[size_t(i)];
      button.setButtonText(filterNames[i]);
      button.setTitle(juce::String("Show ") + filterNames[i] + " links");
      p.addAndMakeVisible(button);
      button.onClick = [this, i] { filterMode.setSelectedId(i + 1); };
    }
    filterMode.addItemList({"ALL", "ACTIVE", "INACTIVE", "MODULATED"}, 1);
    filterMode.setSelectedId(1);
    filterMode.onChange = [this] {
      table.closeGesture();
      rebuildRows();
      page.resized();
      rebuildScene();
    };
    search.setTextToShowWhenEmpty("Filter source / dest...", tok::textMute);
    search.onTextChange = [this] {
      table.closeGesture();
      rebuildRows();
      page.resized();
      rebuildScene();
    };
    curveEditor.onCommit = [this](int n, const float* x, const float* y) {
      if (auto* r = find(selected)) {
        auto copy = *r;
        copy.curve = ModCurve::Custom;
        copy.numPoints = uint8_t(n);
        for (int k = 0; k < n; ++k) {
          copy.px[k] = x[k];
          copy.py[k] = y[k];
        }
        apply(copy);
      }
    };
    syncAdvanced();
  }
  bool accepts(const ModRoute& r, ModInactive st) const {
    const auto q = search.getText().trim();
    if (q.isNotEmpty() && !(juce::String(modSourceLabel(r.source)) + " " + destinationText(r.dest)).containsIgnoreCase(q)) return false;
    const int mode = filterMode.getSelectedId();
    return mode <= 1 || (mode == 2 && st == ModInactive::Active) || (mode == 3 && st != ModInactive::Active) ||
           (mode == 4 && st == ModInactive::Active && ctx.watch.published() && ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() != 0);
  }
  R rowRect(int row)const{return {0,row*kRowH,table.getWidth(),kRowH};}
  void ensureVisible(int row){
    if(row<0)return;
    const auto r=rowRect(row);
    int top=viewport.getViewPositionY(),h=viewport.getMaximumVisibleHeight();
    if(r.getY()<top)viewport.setViewPosition(0,r.getY());
    else if(r.getBottom()>top+h)viewport.setViewPosition(0,r.getBottom()-h);
  }
  sbd::r2::net::MatrixLayout layout;
  ModMatrixState state;
  std::vector<Row> rows;
  std::uint64_t revision = ~std::uint64_t(0);
  unsigned tensorSources = 0, rowMask = 0;
  ParamId lastInspected = ParamId::Count;
  std::vector<int> activitySignature;
  float effectiveNorm(ParamId id) const {
    const auto i = size_t(idx(id));
    auto& t = ctx.proc.telemetry();
    if (!t.modulated[i].load(std::memory_order_relaxed)) return -1;
    auto* p = dynamic_cast<juce::RangedAudioParameter*>(ctx.proc.getParameters()[int(i)]);
    const float e = t.effective[i].load(std::memory_order_relaxed);
    return p && std::isfinite(e) ? juce::jlimit(0.0f, 1.0f, p->convertTo0to1(e)) : -1;
  }
  std::vector<int> readActivity() const {
    const bool published = ctx.watch.published();
    const bool reactive = published && DisplayPrefs::reactive() && ctx.watch.live() && ctx.proc.telemetry().noteHz.load()>0;
    std::vector<int> sig{int(published), int(reactive)};
    sig.reserve(2 + kNumModSources + 2 * state.routes.size());
    const auto quant = [](float v) { return std::isfinite(v) ? int(std::lround(juce::jlimit(0.f, 1.f, std::abs(v)) * 6.f)) : 0; };
    if (reactive)
      for (int k = 0; k < kNumModSources; ++k) sig.push_back(quant(ctx.proc.telemetry().sources[size_t(k)].load()));
    for (const auto& r : state.routes) {
      if (filterMode.getSelectedId() == 4) sig.push_back(published ? ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() : 0);
      if (reactive) sig.push_back(quant(effectiveNorm(r.dest)));
    }
    return sig;
  }
  std::uint32_t selected = 0, hover = 0;
  int focusKey = -1, focusDomain = -1;


  const ModRoute* find(std::uint32_t id) const {
    for (const auto& r : state.routes)
      if (r.id == id) return &r;
    return nullptr;
  }

  juce::String destinationText(ParamId id) const {
    const auto t = locate ? locate(id) : juce::String();
    return t.isNotEmpty() ? t : juce::String(paramSpec(id).name);
  }

  // ---- géométrie des cellules (coordonnées du composant des rangées)
  juce::Rectangle<int> cellRect(int row, int column) const {
    const auto c = columns(rowRect(row));
    return c[static_cast<size_t>(juce::jlimit(0, 7, column))];
  }
  juce::Rectangle<int> amountBar(int row) const {
    const auto b=cellRect(row,2);
    return {b.getX()+6,b.getCentreY()-2,58,4};
  }
  std::pair<int, int> cellAt(juce::Point<int> p) const {
    const int n = static_cast<int>(rows.size());
    if (p.y < 0 || p.y >= rowsHeight()) return {-1, -1};
    int row = n;
    for (int k = 0; k < n; ++k)
      if (rowRect(k).contains(p)) {
        row = k;
        break;
      }

    for (int c = 0; c < 8; ++c)
      if (cellRect(row, c).contains(p)) return {row, c};
    return {row, -1};
  }
  int rowOf(std::uint32_t id) const {
    for (size_t k = 0; k < rows.size(); ++k)
      if (rows[k].r.id == id) return static_cast<int>(k);
    return -1;
  }

  // ---- transactions : chaque réglage passe par la matrice du processeur (une transaction Undo), puis la page relit
  void changed() {
    ctx.mod = ctx.proc.currentMod();
    ++ctx.modRevision;
    page.refresh();
  }
  void apply(const ModRoute& r) {
    auto tx=ctx.proc.modUpdate(r);
    if(tx.ok){refusal.clear();changed();}else{refusal=engineText(tx.error);page.repaint(footer);}
  }
  void showMenu(int row, int column) {
    juce::Component::SafePointer<MatrixPage> safe(&page);
    const auto id = page.rowId(row);
    const bool adding = row == int(rows.size());
    page.cellMenu(row, column).showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&table), [safe, id, adding, column](int res) {
      if (safe != nullptr && res != 0) {
        const int row = adding ? safe->rowCount() : safe->d_->rowOf(id);
        if (row >= 0) safe->cellMenuChosen(row, column, res);
      }else if(safe&&adding&&column==3){
        safe->d_->pendingSource=ModSource::None;safe->d_->table.repaint();
      }
    });
  }
  void chosen(int row, int column, int res) { page.cellMenuChosen(row, column, res); }
  ModSource pendingSource = ModSource::None;  // « + Add link » : source choisie, destination à choisir
  std::function<bool(ParamId)> reveal;        // O-2d : page de la commande d'une destination
  std::uint32_t noteId = 0;                   // O-2d : rangée qui dit « not shown on a page », jusqu'à noteUntil
  juce::uint32 noteUntil = 0;
  bool noteShown() const { return noteId != 0 && juce::Time::getMillisecondCounter() < noteUntil; }
  int focusRow = 0, focusCol = 1;

  void rebuildRows() {
    tensorSources = 0;
    rowMask = ctx.tensorMask;
    rows.clear();
    const auto status = modRouteStatus(state);
    for (size_t routeIndex = 0; routeIndex < state.routes.size(); ++routeIndex) {
      const auto& r = state.routes[routeIndex];
      if (!accepts(r, status[routeIndex])) continue;
      Row row;
      row.r = r;
      row.reason=status[routeIndex];
      row.cells[0] = r.enabled ? "on" : "off";
      row.cells[1] = modSourceLabel(r.source);
      row.cells[2] = signedPercent(r.depth);
      row.cells[3] = destinationText(r.dest);
      tensorSources |= tensorSourceBit(r.source);
      const auto sp = modSpan(r, rowMask);
      row.cells[4] = sp == ModSpan::Bipolar ? juce::String("Bipolar") : (sp == ModSpan::Unipolar ? juce::String("Unipolar") : dash());
      row.cells[5] = modCurveName(r.curve);
      row.cells[6] = r.via == ModSource::None ? dash() : juce::String(modSourceLabel(r.via)) + juce::String::fromUTF8(" \xc2\xb7 ") + signedPercent(r.viaAmount).trimCharactersAtStart("+");
      rows.push_back(std::move(row));
    }
    if (selected != 0 && find(selected) == nullptr) selected = 0;  // liaison retirée ailleurs
    focusRow=juce::jlimit(0,int(rows.size()),focusRow);
    relayoutTable(viewport.getWidth()-viewport.getScrollBarThickness());
    ensureVisible(rowOf(selected));
    syncAdvanced();
    table.repaint();
  }

  void rebuildScene() {
    sbd::r2::net::MatrixData data;
    data.state = state;
    data.status = modRouteStatus(state);
    if (ctx.watch.published()) {
      for (const auto& r : state.routes)
        if (ctx.proc.telemetry().modulated[size_t(idx(r.dest))].load() != 0) data.modulatedDest.push_back(r.dest);
      if (DisplayPrefs::reactive() && ctx.watch.live() && ctx.proc.telemetry().noteHz.load()>0) {
        std::array<float, kNumModSources> sources{};
        for (int k = 0; k < kNumModSources; ++k) sources[size_t(k)] = ctx.proc.telemetry().sources[size_t(k)].load();
        data.sources = sources;
        for (const auto& r : state.routes)
          if (float e = effectiveNorm(r.dest); e >= 0) data.destEffective[idx(r.dest)] = e;
      }
    }
    neural.activity=data.sources;
    neural.effective=data.destEffective;
    layout.sync(state);
    sbd::r2::net::ViewState v;
    v.focusKey = focusKey;
    v.focusDomain = focusDomain;
    v.focusRoute = selected;
    // Use precisely the filtered route IDs and the statuses computed before filtering.
    data.state.routes.clear();data.status.clear();
    for(auto& row:rows){data.state.routes.push_back(row.r);data.status.push_back(row.reason);}
    v.bundleAbove=kMaxModRoutes;v.domainCards=true;
    v.plainWords = true;  // O-2e (MX-NET-01) : mots du tableau, libellé hors des nœuds
    // Keep the automatic framing of the keyboard scene. The family sockets
    // use real screen coordinates even when the underlying graph is scaled.
    int slots=0;for(auto& domain:layout.order())slots+=int(domain.size());
    const float h=neural.sceneArea().getHeight()*neural.zoom();
    const float zoom=juce::jlimit(.05f,1.f,h/(7*48.f+24.f*slots+64.f));
    if(h>0&&std::abs(zoom-neural.zoom())>.0001f)neural.setZoom(zoom);
    auto filteredLayout=layout;
    auto s = sbd::r2::net::matrixScene(neural.sceneArea(), data, filteredLayout, v);
    s.hoverLink = -1;
    for (size_t k = 0; k < s.links.size(); ++k)
      if (hover != 0 && s.links[k].id == hover) s.hoverLink = static_cast<int>(k);
    neural.geometry(s);
    neural.setScene(std::move(s));
  }

  struct Lay { int rowH=kRowH; } lay;
  int rowsHeight() const{return (int(rows.size())+1)*kRowH;}
  void relayoutTable(int width){table.setSize(std::max(1,width),rowsHeight());}
  std::array<R,8> columns(R row)const{
    std::array<R,8> c;
    int widths[]={28,100,112,132,76,80,88,22};
    widths[3]+=row.getWidth()-638;
    for(int k=0;k<8;k++)c[k]=row.removeFromLeft(std::max(0,widths[k]));
    return c;
  }
  static juce::Font cellFont(){return uiFont(10);}
  static juce::Font headerFont(){return uiFont(10,true);}
  static juce::Font fit(S value,int width){
    auto f=cellFont();
    int w=juce::GlyphArrangement::getStringWidthInt(f,value);
    if(w>width)f.setHorizontalScale(std::max(.58f,(width-1.f)/w));
    return f;
  }
  static constexpr const char* kHeaderNames[8] = {"ON", "SOURCE", "AMOUNT", "DESTINATION", "MODE", "CURVE", "VIA", ""};
  juce::String addLinkText() const {
    return pendingSource == ModSource::None ? juce::String("+  Add link")
                                            : juce::String("+  ") + modSourceLabel(pendingSource) + juce::String::fromUTF8(" \xe2\x86\x92 \xe2\x80\xa6");
  }

  void paintHeader(juce::Graphics& g) const {
    if (header.isEmpty()) return;
    const auto c = columns(header);
    g.setFont(headerFont());
    g.setColour(day::graphite);
    for (size_t k = 0; k < c.size(); ++k) g.drawText(kHeaderNames[k], c[k].reduced(4, 0), juce::Justification::centredLeft, false);
    g.setColour(tok::panelEdge);
    g.fillRect(header.getX(), header.getBottom() - 1, header.getWidth(), 1);
  }

  void paintRows(G& g,R area)const{
    for (size_t i = 0; i < rows.size(); ++i) {
      const auto& row = rows[i];
      const auto& r = row.r;
      const juce::Rectangle<int> rr(area.getX(), static_cast<int>(i) * lay.rowH, area.getWidth(), lay.rowH);
      if(!g.clipRegionIntersects(rr))continue;
      if(row.reason!=ModInactive::Active)dotted(g,rr,day::graphite);
      if (r.id == selected) {
        g.setColour(tok::mod.withAlpha(0.13f));
        g.fillRect(rr);
        g.setColour(tok::mod);
        g.fillRect(rr.withWidth(3));
      } else if (focusKey > 0 && static_cast<int>(r.source) == focusKey) {  // O-2c : source choisie dans le réseau
        g.setColour(tok::mod.withAlpha(0.07f));
        g.fillRect(rr);
        g.setColour(tok::mod.withAlpha(0.6f));
        g.fillRect(rr.withWidth(2));
      }
      const auto c = columns(rr);
      const auto col = modSourceColour(r.source);
      {  // marche : interrupteur
        auto b = c[0].withSizeKeepingCentre(22, 12).toFloat();
        g.setColour(r.enabled ? tok::mod.withAlpha(0.35f) : tok::track);
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(r.enabled ? day::graphite : day::graphite.withAlpha(0.65f));
        g.fillEllipse((r.enabled ? b.removeFromRight(12.0f) : b.removeFromLeft(12.0f)).reduced(2.0f));
      }
      g.setFont(cellFont());
      {  // source : pastille de la famille, nom
        auto b = c[1].reduced(4, 0);
        g.setColour(col);
        g.fillEllipse(b.removeFromLeft(9).withSizeKeepingCentre(9, 9).toFloat());
        b.removeFromLeft(7);
        g.setColour(day::graphite.withAlpha(0.65f));  // « ▾ » : liste des sources (O-2b)
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(14), juce::Justification::centred, false);
        g.setColour(day::graphite);
        g.setFont(fit(row.cells[1],b.getWidth()));
        g.drawText(row.cells[1], b, juce::Justification::centredLeft, true);
      }
      {  // quantité : barre centrée sur zéro et valeur signée
        auto b = c[2].reduced(4, 0);
        const auto val = b.removeFromRight(40);
        const auto bar = amountBar(int(i)).toFloat();
        g.setColour(tok::track);
        g.fillRoundedRectangle(bar, 3.0f);
        const float mid = bar.getCentreX(), w = bar.getWidth() * 0.5f * juce::jlimit(-1.0f, 1.0f, r.depth);
        g.setColour(col);
        g.fillRoundedRectangle(juce::Rectangle<float>(std::min(mid, mid + w), bar.getY(), std::abs(w), bar.getHeight()), 3.0f);
        g.setColour(day::graphite.withAlpha(0.65f));
        g.fillRect(juce::Rectangle<float>(mid - 0.5f, bar.getY() - 3.0f, 1.0f, bar.getHeight() + 6.0f));
        g.setColour(day::graphite);
        g.setFont(cellFont());g.drawText(row.cells[2], val, juce::Justification::centredRight, true);
      }
      {  // destination : nom (O-2d : clic = sa page), « ▾ » à droite = liste des destinations (O-2b)
        auto b = c[3].reduced(8, 0);
        g.setColour(day::graphite.withAlpha(0.65f));
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(12), juce::Justification::centred, false);
        const bool note = noteShown() && r.id == noteId;  // O-2d : aucune commande visible ne la montre
        g.setColour(note ? tok::warn : day::graphite);
        g.setFont(fit(note?"not shown on a page":row.cells[3],b.getWidth()));
        g.drawText(note ? juce::String("not shown on a page") : row.cells[3], b, juce::Justification::centredLeft, true);
      }
      g.setColour(day::graphite);
      g.setFont(cellFont());g.drawText(row.cells[4], c[4].reduced(4, 0), juce::Justification::centredLeft, true);
      g.drawText(row.cells[5],c[5].reduced(4,0),juce::Justification::centredLeft,false);
      g.setFont(fit(row.cells[6],c[6].getWidth()-8));
      g.drawText(row.cells[6], c[6].reduced(4, 0), juce::Justification::centredLeft, true);
      g.setColour(day::graphite.withAlpha(0.65f));
      g.setFont(uiFont(tok::fontTitle, true));
      g.drawText(juce::String::fromUTF8("\xe2\x80\xa6"), c[7], juce::Justification::centred, false);  // réglages sous « … » (O-2b)
      g.setColour(tok::panelEdge.withAlpha(0.6f));
      g.fillRect(rr.getX(), rr.getBottom() - 1, rr.getWidth(), 1);
    }
    // O-2b : « + Add link » (source, puis destination ; ajout à 25 %, comme le dépôt d'O-1)
    const juce::Rectangle<int> add(area.getX(), static_cast<int>(rows.size()) * lay.rowH, area.getWidth(), kRowH);
    g.setFont(uiFont(tok::fontLabel, true));
    g.setColour(tok::mod);
    g.drawText(addLinkText(), add.withTrimmedLeft(10), juce::Justification::centredLeft, true);
    // cellule courante du clavier (focus)
    if (sbd::ui::focusShown(table, true) && focusRow >= 0 && focusRow <= static_cast<int>(rows.size())) {
      g.setColour(tok::focus);
      const auto f = focusRow == static_cast<int>(rows.size()) ? add : cellRect(focusRow, focusCol);
      g.drawRect(f.reduced(1), 1);
    }
  }
};

MatrixPage::MatrixPage(UiContext& ctx, std::function<juce::String(ParamId)> locate) : ctx_(ctx) {
  d_ = std::make_unique<Impl>(*this, ctx, std::move(locate));
  setTitle("MATRIX");
}

MatrixPage::~MatrixPage() { closeGestures(); }
void MatrixPage::closeGestures() { d_->neural.gesture=0;d_->neural.from=0;d_->demo.clear();d_->table.closeGesture();d_->table.closeEntry(); }

bool MatrixPage::sideBySide(int width) { return width >= kSideBySideW; }

// Full-size MATRIX uses its own viewport for routes. Keep this minimum below the
// available 1440 x 900 canvas after the compact header and SOUND DESIGN tabs;
// otherwise the parent adds an unnecessary second scrollbar.
int MatrixPage::stackedHeight(int width) const { return sideBySide(width) ? 770 : 1511; }

void MatrixPage::refresh() {
  auto& o = *d_;
  o.counter.refresh();
  if(o.table.inGesture()){
    if(o.revision==ctx_.modRevision)return;
    o.neural.gesture=0;o.table.closeGesture();return;
  }
  if(!isShowing()||o.view||!o.rank)o.demo.clear();
  else if(o.demo.update(ctx_,o.selected))repaint(o.graph);
  if (o.noteId != 0 && !o.noteShown()) {  // O-2d : fin de la note de rangée
    o.noteId = 0;
    o.table.repaint();
  }
  const bool changed = ctx_.modRevision != o.revision;
  if (changed) {
    o.revision = ctx_.modRevision;
    o.state = ctx_.mod;
  }
  bool selectionChanged = false;
  if (o.lastInspected != ctx_.inspected) {
    o.lastInspected = ctx_.inspected;
    std::uint32_t only = 0;
    int count = 0;
    for (const auto& r : o.state.routes)
      if (r.dest == ctx_.inspected) {
        only = r.id;
        ++count;
      }
    if (count == 1 && only != o.selected) {
      o.selected = only;
      o.focusKey = -1;
      o.focusDomain = -1;
      selectionChanged = true;
    }
  }
  auto sig = o.readActivity();
  const bool activeChanged = sig != o.activitySignature;
  const bool spanChanged = ((ctx_.tensorMask ^ o.rowMask) & o.tensorSources) != 0;
  if (!changed && !selectionChanged && !activeChanged && !spanChanged) return;
  o.activitySignature = std::move(sig);
  if (changed || spanChanged || (activeChanged && o.filterMode.getSelectedId() == 4)) o.rebuildRows();
  if (selectionChanged) {
    o.syncAdvanced();
    o.table.repaint();
  }
  o.rebuildScene();
}

void MatrixPage::resized(){
  using R=Impl::R;
  auto& o=*d_;
  auto bounds=getLocalBounds().reduced(2,0);
  if(bounds.getWidth()<240||bounds.getHeight()<400)return;
  auto top=bounds.removeFromTop(30);
  o.strip.setBounds(top);
  auto filters=top.removeFromLeft(std::min(448,top.getWidth()-250));
  for(int k=0;k<4;k++)o.filterButtons[k].setBounds(filters.getX()+k*filters.getWidth()/4,top.getY(),filters.getWidth()/4,30);
  o.counter.setBounds(top.removeFromRight(110));
  o.search.setBounds(top.removeFromLeft(std::min(435,top.getWidth())).reduced(6,2));
  bounds.removeFromTop(7);
  R left;
  if(sideBySide(getWidth())){
    left=bounds.removeFromLeft(700+(bounds.getWidth()-1420)/2);bounds.removeFromLeft(6);
  }else{left=bounds.removeFromTop(734);bounds.removeFromTop(6);}
  o.tablePlate.setBounds(left);
  o.advancedPlate.setBounds(bounds);
  auto area=left.reduced(std::min(36,std::max(10,(left.getWidth()-654)/2)),0).withTrimmedTop(43).withTrimmedBottom(8);
  const int full=std::max(180,area.getHeight()-253);
  o.maximum=full-180;o.lift=juce::jlimit(0,o.maximum,o.lift);
  o.neural.setBounds(area.removeFromTop(full-o.lift));
  o.split.setBounds(area.removeFromTop(24));
  o.footer=area.removeFromBottom(39);
  area.removeFromTop(20);
  o.header=area.removeFromTop(18);
  area.setHeight(area.getHeight()/kRowH*kRowH);
  o.viewport.setBounds(area);
  o.relayoutTable(area.getWidth()-o.viewport.getScrollBarThickness());
  o.header.setWidth(o.table.getWidth());
  o.ensureVisible(o.rowOf(o.selected));
  auto card=bounds.reduced(15,9).withTrimmedTop(38);
  o.palette=card.removeFromBottom(95);
  card.removeFromBottom(7);
  o.settings=card.removeFromBottom(218);
  card.removeFromBottom(7);
  o.screen=card;o.advancedPlate.window=card-o.advancedPlate.getPosition();
  auto view=card.removeFromTop(37).withSizeKeepingCentre(212,29);
  o.buttons[Impl::Time]->setBounds(view.removeFromLeft(106));
  o.buttons[Impl::Curve]->setBounds(view);
  o.graph=card.reduced(14,9).withTrimmedBottom(16);
  o.curveEditor.setBounds(o.graph);
  auto line=o.settings.reduced(9,6).withTrimmedTop(20);
  auto row=line.removeFromTop(48);
  for(int k=Impl::Remove;k>=Impl::On;k--)o.buttons[k]->setBounds(row.removeFromRight(k==Impl::Remove?91:76).withTrimmedTop(15));
  o.buttons[Impl::Src]->setBounds(row.removeFromLeft((row.getWidth()-24)*2/5));
  o.buttons[Impl::Dest]->setBounds(row.withTrimmedLeft(24));
  line.removeFromTop(7);
  auto slot=[&](int i,int n,R b){return R(b.getX()+i*b.getWidth()/n,b.getY(),(i+1)*b.getWidth()/n-i*b.getWidth()/n,b.getHeight());};
  o.buttons[Impl::Amount]->setBounds(line.removeFromLeft(line.getWidth()/5));
  for(int k=0;k<5;k++)o.buttons[Impl::Mode+k]->setBounds(slot(k,5,line.withTrimmedBottom(22)));
  for(int k=0;k<7;k++)o.buttons[Impl::Shape+k]->setBounds(slot(k,7,o.palette.reduced(7,6).withTrimmedTop(21)));
  o.rebuildScene();repaint();
}
void MatrixPage::paintOverChildren(juce::Graphics& g){
  using S=juce::String;
  auto& o=*d_;if(o.header.isEmpty())return;
  auto txt=Impl::text;auto u=Impl::u;
  auto hint=[&](const Plate& p,const char* s){txt(g,p.getBounds().withTrimmedLeft(112).withHeight(34),s,11,day::graphite,false);};
  hint(o.tablePlate,"what moves what");hint(o.advancedPlate,"what the link does to the setting");
  int n=rowCount();
  txt(g,o.header.translated(0,-19),u("LIST · ")+S(n)+(n==1?" LINK":" LINKS"),11,day::graphite,false);
  o.paintHeader(g);
  auto f=o.footer;
  int i=o.viewport.getViewPositionY()/kRowH+1;
  int j=std::min(n,(o.viewport.getViewPositionY()+o.viewport.getMaximumVisibleHeight()+kRowH-1)/kRowH);
  if(i<=j)txt(g,f.removeFromTop(18),"Links "+S(i)+u("–")+S(j)+" of "+S(n)+(j<n?": scroll for the rest.":"."),10,day::graphite,false);
  txt(g,f,o.refusal.isEmpty()?o.reason:o.refusal,11,day::graphite,false);
  auto light=juce::Colour(0xffdce7f1);
  auto r=o.rank?o.find(o.selected):nullptr;

  auto top=o.screen.reduced(12,2).withHeight(32);
  if(r)txt(g,top.removeFromLeft((top.getWidth()-218)/2),S(modSourceLabel(r->source))+u(" → ")+paramSpec(r->dest).name,11,light,false);
  if(!o.view){
    txt(g,top.removeFromRight(173),"-- BASE     EFFECT     DEMO",10,light,true);
    auto& result=o.demo.shown;
    auto b=o.graph;
    if(r&&result.id==r->id&&result.dest==r->dest){
      const auto& spec=paramSpec(r->dest);
      auto x=b.withTrimmedLeft(59);
      for(int pass=0;pass<2;pass++){
        auto& trace=pass?result.effect:result.base;
        juce::Path p;
        for(int k=0;k<int(trace.size());k++){
          float q=juce::jlimit(0.f,1.f,(trace[k]-spec.minValue)/(spec.maxValue-spec.minValue));
          juce::Point<float> pt(x.getX()+k*x.getWidth()/float(trace.size()-1),x.getBottom()-q*x.getHeight());
          if(k)p.lineTo(pt);else p.startNewSubPath(pt);
        }
        if(pass){g.setColour(juce::Colour(0xff88b5ff));g.strokePath(p,juce::PathStrokeType(2));}
        else {float dot[]={4,4};juce::Path dash;juce::PathStrokeType(1.3f).createDashedStroke(dash,p,dot,2);g.setColour(light);g.fillPath(dash);}
      }
      auto label=[&](float v){return S(v,2)+" "+spec.unit;};
      txt(g,b.withWidth(56).withHeight(18),label(spec.maxValue),10,light,false);
      txt(g,b.withWidth(56).removeFromBottom(18),label(spec.minValue),10,light,false);
      for(int k=0;k<5;k++)txt(g,{x.getX()+x.getWidth()*k/4-14,x.getBottom(),30,18},S(k-4)+" s",9,light,true);
    }else txt(g,b,u("—"),14,light,true);
  }else if(r&&r->curve!=ModCurve::Custom)o.plot(g,o.graph.reduced(6),*r,int(r->curve),light);
  g.setColour(day::graphite.withAlpha(.32f));
  for(auto b:{o.settings,o.palette})g.drawRoundedRectangle(b.toFloat(),6,1);
  txt(g,o.settings.reduced(10,4).withHeight(20),o.rank?u("SETTINGS · LINK ")+S(o.rank):S("SETTINGS"),12,day::graphite,false);
  auto from=o.buttons[Impl::Src]->getBounds();
  txt(g,from.withX(from.getRight()).withWidth(24).withTrimmedTop(15),u("→"),16,day::graphite,true);
  txt(g,o.settings.withHeight(18).withBottomY(o.settings.getBottom()-4).withTrimmedLeft(o.settings.getWidth()/4),"VIA AMT: only with a VIA source",10,day::graphite,true);
  auto p=o.palette.reduced(10,5).withHeight(18);
  txt(g,p.removeFromLeft(85),"CURVE",12,day::graphite,false);
  txt(g,p,"CUSTOM: drag the points in the screen (CURVE view)",10,day::graphite,true);
  if(r&&o.reason.isNotEmpty())Impl::dotted(g,o.settings,day::graphite);
}

void MatrixPage::showEffect(int index){
  d_->view=index==1?1:0;d_->syncAdvanced();
}
bool MatrixPage::badgeClear(unsigned id)const{
  auto b=badgeBounds(id);
  const auto& net=d_->neural;
  if(b.isEmpty()||!net.getLocalBounds().reduced(0,21).contains(b))return false;
  for(auto box:net.families)if(box.intersects(b))return false;
  for(auto box:net.zones)if(box.intersects(b))return false;
  for(auto& entry:net.targets)if(entry.second.intersects(b))return false;
  return true;
}
int MatrixPage::effectView()const{return d_->view;}
int MatrixPage::networkLift()const{return d_->lift;}
void MatrixPage::setNetworkLift(int px){d_->moveSplit(px);}
juce::Rectangle<int> MatrixPage::badgeBounds(unsigned id)const{
  for(auto& w:d_->neural.wires)if(w.id==id&&d_->neural.shown(w))return w.badge;
  return {};
}
juce::Rectangle<int> MatrixPage::sourceBounds(ModSource src)const{return d_->neural.ports.at(size_t(src));}
juce::Rectangle<int> MatrixPage::targetBounds(ParamId dest)const{
  const auto& targets=d_->neural.targets;
  const auto it=targets.find(idx(dest));
  return it==targets.end()?juce::Rectangle<int>{}:it->second;
}
juce::Rectangle<int> MatrixPage::moreBounds(int group)const{return d_->neural.more.at(size_t(group));}
unsigned MatrixPage::previewId()const{return d_->demo.shown.id;}
juce::String MatrixPage::inactiveReason()const{return d_->reason;}
void MatrixPage::connectCable(ModSource src,int group,ParamId dest){
  if(!paramModulatable(dest)||Impl::Layout::domainOf(dest)!=group||d_->rejected(src,dest).isNotEmpty())return;
  d_->pendingSource=src;
  cellMenuChosen(rowCount(),3,kMenuDest+idx(dest));
}
juce::PopupMenu MatrixPage::cableChoices(ModSource source,int group)const{return d_->cableChoices(source,group);}
int MatrixPage::rowCount() const { return static_cast<int>(d_->rows.size()); }

std::uint32_t MatrixPage::rowId(int row) const { return row >= 0 && row < rowCount() ? d_->rows[static_cast<size_t>(row)].r.id : 0; }

juce::String MatrixPage::cell(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return {};
  return d_->rows[static_cast<size_t>(row)].cells[static_cast<size_t>(column)];
}

bool MatrixPage::cellFits(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return false;
  if (column == 0) return true;
  const auto c = d_->columns({0, 0, d_->table.getWidth(), d_->lay.rowH});
  int room = c[static_cast<size_t>(column)].getWidth() - (column == 3 ? 16 + 12 : 8);  // destination : marges et « ▾ »
  if (column == 1) room -= 16 + 14;  // pastille de la source et « ▾ »
  if (column == 2) room = 40;   // valeur à droite de la barre
  const auto f = Impl::fit(cell(row,column),room);
  return juce::GlyphArrangement::getStringWidthInt(f, cell(row, column)) <= room;
}

bool MatrixPage::headerFits(int column) const {
  if (column < 0 || column >= 8 || d_->header.isEmpty()) return false;
  const auto c = d_->columns(d_->header);
  return juce::GlyphArrangement::getStringWidthInt(Impl::headerFont(), Impl::kHeaderNames[column]) <= c[static_cast<size_t>(column)].getWidth() - 8;
}

bool MatrixPage::addLinkFits() const {
  return juce::GlyphArrangement::getStringWidthInt(uiFont(tok::fontLabel, true), d_->addLinkText()) <= d_->table.getWidth() - 10;
}

juce::Rectangle<int> MatrixPage::rowBounds(int row) const {
  if (row < 0 || row >= rowCount()) return {};
  return getLocalArea(&d_->table, d_->rowRect(row));
}

juce::Rectangle<int> MatrixPage::tableBounds() const { return d_->viewport.getBounds().getUnion(d_->header); }

juce::Rectangle<int> MatrixPage::networkBounds() const { return d_->neural.getBounds(); }

std::uint32_t MatrixPage::selectedLink() const { return d_->selected; }

void MatrixPage::selectLink(std::uint32_t id) {
  auto& o = *d_;
  if (id != 0 && o.find(id) == nullptr) return;
  if(id!=o.selected){o.neural.gesture=0;o.table.closeGesture();o.table.closeEntry();}
  o.refusal.clear();o.selected = id;
  if (const auto* r = o.find(id); r && ctx_.select) {
    ctx_.select(r->dest);
    o.lastInspected = r->dest;
  }
  o.focusKey = -1;
  o.focusDomain = -1;
  if (const int row = o.rowOf(id); row >= 0) {  // O-2c : la rangée choisie est amenée dans la vue
    o.focusRow = row;
    const int y0 = o.rowRect(row).getY(), y1 = o.rowRect(row).getBottom(), top = o.viewport.getViewPositionY(), h = o.viewport.getMaximumVisibleHeight();
    if (y0 < top) o.viewport.setViewPosition(0, y0);
    else if (y1 > top + h) o.viewport.setViewPosition(0, y1 - h);
  }
  o.syncAdvanced();
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::setReveal(std::function<bool(ParamId)> reveal) { d_->reveal = std::move(reveal); }

bool MatrixPage::revealRow(int row) {
  auto& o = *d_;
  if (row < 0 || row >= rowCount()) return false;
  const auto& r = o.rows[static_cast<size_t>(row)].r;
  if (o.reveal && o.reveal(r.dest)) return true;
  o.noteId = r.id;  // rien ne bouge ; la rangée le dit pendant 3 s
  o.noteUntil = juce::Time::getMillisecondCounter() + 3000;
  o.table.repaint();
  return false;
}

juce::String MatrixPage::rowNote(int row) const {
  if (row < 0 || row >= rowCount() || !d_->noteShown() || d_->rows[static_cast<size_t>(row)].r.id != d_->noteId) return {};
  return "not shown on a page";
}

bool MatrixPage::rowMarked(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  return d_->focusKey > 0 && static_cast<int>(d_->rows[static_cast<size_t>(row)].r.source) == d_->focusKey;
}

bool MatrixPage::rowVisible(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  const int y0 = row * d_->lay.rowH, top = d_->viewport.getViewPositionY();
  return y0 >= top && y0 + d_->lay.rowH <= top + d_->viewport.getMaximumVisibleHeight();
}

NeuralView& MatrixPage::network() { return d_->neural; }

// ---- réglages (O-2b, MX-EDIT-01)
juce::PopupMenu MatrixPage::cellMenu(int row, int column) {
  auto& o = *d_;
  juce::PopupMenu m;
  const bool add = row == rowCount();
  if (row < 0 || row > rowCount()) return m;
  const ModRoute* r = add ? nullptr : &o.rows[static_cast<size_t>(row)].r;
  const auto sourcesMenu = [](int base, ModSource current, bool none) {
    juce::PopupMenu sm;
    if (none) sm.addItem(base, "None", true, current == ModSource::None);
    static const struct {
      const char* family;
      ModSource first, last;
    } fam[] = {{"MIDI", ModSource::Velocity, ModSource::Sustain},       {"ENV", ModSource::EnvAmp, ModSource::EnvAux2},
               {"LFO", ModSource::Lfo1, ModSource::Lfo4},               {"RANDOM / CHAOS", ModSource::RandomHold, ModSource::Chaos},
               {"MACRO", ModSource::Macro1, ModSource::Macro4},         {"FOLLOWER", ModSource::Follower1, ModSource::Follower3},
               {"Y2", ModSource::Y2Wt1, ModSource::Y2Gl2},              {"TENSOR", ModSource::TensorA, ModSource::TensorD}};
    for (const auto& f : fam) {
      sm.addSectionHeader(f.family);
      for (int s = static_cast<int>(f.first); s <= static_cast<int>(f.last); ++s)
        sm.addItem(base + s, modSourceLabel(static_cast<ModSource>(s)), true, current == static_cast<ModSource>(s));
    }
    return sm;
  };
  switch (column) {
    case 1:
      if (add && o.pendingSource != ModSource::None) return cellMenu(row, 3);  // source déjà choisie : la destination
      return sourcesMenu(kMenuSource, r != nullptr ? r->source : ModSource::None, false);
    case 3: {  // destinations modulables, rangées par page (commande dans le SOUND DESIGN), puis les autres
      std::map<juce::String, juce::PopupMenu> pages;
      std::vector<juce::String> order;
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (!paramModulatable(id)) continue;
        const auto where = o.locate ? o.locate(id) : juce::String();
        const auto page = where.isNotEmpty() ? where.upToFirstOccurrenceOf(juce::String::fromUTF8(" \xe2\x80\xba "), false, false) : juce::String("OTHER");
        if (pages.find(page) == pages.end()) order.push_back(page);
        pages[page].addItem(kMenuDest + i, paramSpec(id).name, true, r != nullptr && r->dest == id);
      }
      for (const auto& pg : order) m.addSubMenu(pg, pages[pg]);
      return m;
    }
    case 5:
      if (r == nullptr) return m;
      m.addItem(kEditCurve, "Edit custom curve...");
      m.addSeparator();
      for (int c = 0; c < static_cast<int>(ModCurve::Count); ++c) m.addItem(kMenuCurve + c, modCurveName(static_cast<ModCurve>(c)), true, r->curve == static_cast<ModCurve>(c));
      return m;
    case 6:
      if (r == nullptr) return m;
      m = sourcesMenu(kMenuVia, r->via, true);
      m.addSeparator();
      for (int k = 1; k <= 4; ++k) m.addItem(kMenuViaPart + k, juce::String(k * 25) + " %", r->via != ModSource::None, std::abs(r->viaAmount - static_cast<float>(k) * 0.25f) < 1e-4f);
      return m;
    case 7:
      if (r == nullptr) return m;
      {
        juce::PopupMenu sm;
        for (int k = 0; k < 5; ++k) sm.addItem(kMenuSmooth + k, juce::String(juce::roundToInt(kSmoothMs[k])) + " ms", true, std::abs(r->smoothMs - kSmoothMs[k]) < 1e-3f);
        m.addSubMenu("Smooth", sm);
      }
      m.addItem(kEditCurve, "Edit custom curve...");
      m.addItem(kMoreAudio, "Audio rate", true, r->rate == ModRate::Audio);
      m.addItem(kMoreLock, "Lock (Randomize)", true, r->locked);
      m.addSeparator();
      m.addItem(kMoreRemove, "Remove");
      return m;
    default: return m;
  }
}

void MatrixPage::cellMenuChosen(int row, int column, int res) {
  auto& o = *d_;
  if (res == 0 || row < 0 || row > rowCount()) return;
  if (row == rowCount()) {  // « + Add link »
    if (res >= kMenuSource && res < kMenuSource + kNumModSources && o.pendingSource == ModSource::None) {
      o.pendingSource = static_cast<ModSource>(res - kMenuSource);
      o.table.repaint();
      if (isShowing()) o.showMenu(row, 3);  // à la souris : la liste des destinations suit
      return;
    }
    if (res >= kMenuDest && res < kMenuDest + kNumParams && o.pendingSource != ModSource::None) {
      ModRoute r;
      r.source = o.pendingSource;
      r.dest = static_cast<ParamId>(res - kMenuDest);
      r.depth = 0.25f;  // décision du propriétaire pour O-1 : 25 % au dépôt
      o.pendingSource = ModSource::None;
      if (const auto id = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest); id != 0) {  // O-1k (MO-DUP-01)
        selectLink(id);  // l'existante est reprise
        o.table.repaint();
        return;
      }
      const auto tx = ctx_.proc.modAdd(r);
      if (tx.ok) {
        o.changed();
        selectLink(tx.id);
      } else {
        o.refusal=engineText(tx.error);o.page.repaint(o.footer);o.table.repaint();
      }
    }
    return;
  }
  auto r = o.rows[static_cast<size_t>(row)].r;
  if (res == kEditCurve) {
    selectLink(r.id);
    o.view=1;
    o.syncAdvanced();
    resized();
    return;
  }
  if (column == 7 && res == kMoreRemove) {
    if (ctx_.proc.modRemove(r.id).ok) o.changed();
    return;
  }
  if (res >= kMenuSource && res < kMenuSource + kNumModSources) {  // le mode de la liaison est gardé
    const bool bip = modSpan(r, ctx_.tensorMask) == ModSpan::Bipolar;
    r.source = static_cast<ModSource>(res - kMenuSource);
    r = modWithSpan(r, bip, ctx_.tensorMask);
  } else if (res >= kMenuDest && res < kMenuDest + kNumParams) {
    r.dest = static_cast<ParamId>(res - kMenuDest);
  } else if (res >= kMenuCurve && res < kMenuCurve + static_cast<int>(ModCurve::Count)) {
    r.curve = static_cast<ModCurve>(res - kMenuCurve);
  } else if (res >= kMenuVia && res < kMenuVia + kNumModSources) {
    r.via = static_cast<ModSource>(res - kMenuVia);
  } else if (res > kMenuViaPart && res <= kMenuViaPart + 4) {
    r.viaAmount = static_cast<float>(res - kMenuViaPart) * 0.25f;
  } else if (res >= kMenuSmooth && res < kMenuSmooth + 5) {
    r.smoothMs = kSmoothMs[res - kMenuSmooth];
  } else if (res == kMoreAudio) {
    r.rate = r.rate == ModRate::Audio ? ModRate::Control : ModRate::Audio;
  } else if (res == kMoreLock) {
    r.locked = !r.locked;
  } else {
    return;
  }
  // Q-2 (MO-DUP-02) : vers un couple source -> destination déjà relié, pas de doublon ; l'existante est reprise
  if (const auto& was = o.rows[static_cast<size_t>(row)].r; r.source != was.source || r.dest != was.dest) {
    const auto other = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest);
    if (other != 0 && other != was.id) {
      selectLink(other);
      o.table.repaint();
      return;
    }
  }
  if (!(r == o.rows[static_cast<size_t>(row)].r)) o.apply(r);  // un choix déjà en place : aucune transaction
}

void MatrixPage::toggleOn(int row) {
  if (row < 0 || row >= rowCount()) return;
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.enabled = !r.enabled;
  d_->apply(r);
}

void MatrixPage::toggleMode(int row) {
  if (row < 0 || row >= rowCount()) return;
  const auto& r = d_->rows[static_cast<size_t>(row)].r;
  d_->apply(modWithSpan(r, modSpan(r, ctx_.tensorMask) != ModSpan::Bipolar, ctx_.tensorMask));
}

void MatrixPage::setAmountText(int row, const juce::String& text) {
  if (row < 0 || row >= rowCount()) return;
  const auto t = text.retainCharacters("0123456789.,-+").replaceCharacter(',', '.') + (text.containsChar(juce::juce_wchar(0x2212)) ? "" : "");
  if (t.isEmpty()) return;
  double v = t.getDoubleValue();
  if (text.containsChar(juce::juce_wchar(0x2212))) v = -std::abs(v);  // vrai signe moins accepté
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.depth = juce::jlimit(-1.0f, 1.0f, static_cast<float>(v / 100.0));
  if (r.depth != d_->rows[static_cast<size_t>(row)].r.depth) d_->apply(r);
}

juce::Component& MatrixPage::tableComponent() { return d_->table; }
juce::Rectangle<int> MatrixPage::headerBounds() const { return d_->header; }

bool MatrixPage::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  using help::Gest;
  static const char* refs[8] = {"ui.mx.on", "ui.mx.source", "ui.mx.amount", "ui.mx.dest", "ui.mx.mode", "ui.mx.curve", "ui.mx.via", "ui.mx.more"};
  static const Gest gests[8] = {Gest::MxOn, Gest::MxList, Gest::MxAmount, Gest::MxDest, Gest::MxMode, Gest::MxList, Gest::MxList, Gest::MxList};
  if (d_->header.contains(local)) {
    out.ref = "ui.mx.table";
    out.gest = Gest::MxHeaders;
    return true;
  }
  auto& v=*d_;
  if(v.neural.getBounds().contains(local)){
    auto p=(local-v.neural.getPosition()).toFloat();
    out.ref=v.neural.badgeAt(p)?"ui.u1.mx.badge":v.neural.groupAt(p)>=0?"ui.u1.mx.family":"ui.u1.mx.network";return true;
  }
  if(v.split.getBounds().contains(local))out.ref="ui.u1.mx.split";
  else if(v.footer.contains(local))out.ref="ui.u1.mx.range";
  else if(v.search.getBounds().contains(local))out.ref="ui.u1.mx.search";
  else if(v.counter.getBounds().contains(local))out.ref="ui.u1.mx.count";
  else if(v.screen.contains(local))out.ref="ui.u1.mx.effect";
  else if(v.palette.contains(local))out.ref="ui.mx.curve";
  else if(v.settings.contains(local)){
    const char* keys[]={"ui.mx.source","ui.mx.dest","ui.mx.on","ui.u1.mx.lock","ui.u1.mx.remove","ui.mx.amount","ui.mx.mode","ui.mx.via","ui.u1.mx.via","ui.u1.mx.smooth","ui.u1.mx.rate"};
    for(int i=0;i<=Impl::Rate;i++)if(v.buttons[i]->getBounds().contains(local)){out.ref=keys[i];return true;}
    return false;
  }else if(v.strip.getBounds().contains(local))out.ref="ui.u1.mx.filter";
  else if(!v.viewport.getBounds().contains(local))return false;
  else {
    const auto& t = d_->table;
  if (!t.isVisible()) return false;
  const auto p = t.getLocalPoint(this, local);
  if (!t.getLocalBounds().contains(p)) return false;
  const auto [row, col] = d_->cellAt(p);
  if (row < 0) return false;
  if (row == rowCount()) {  // dernière ligne : « + Add link »
    out.ref = "ui.mx.add";
    out.gest = Gest::MxAdd;
    out.caption = "+ Add link";
    return true;
  }
  if (col < 0 || col > 7) return false;
  out.ref = refs[col];
  out.gest = gests[col];
  out.caption = col == 7 ? juce::String::fromUTF8("\xe2\x80\xa6") : juce::String(Impl::kHeaderNames[col]);
  }
  return true;
}

juce::Rectangle<int> MatrixPage::cellBounds(int row, int column) const { return d_->cellRect(row, column); }

int MatrixPage::focusRow() const { return d_->focusRow; }

int MatrixPage::focusColumn() const { return d_->focusCol; }

// ---- hôte de la vue NEURAL (mêmes règles que l'outil MODULATION d'ENGINEERING)
void MatrixPage::hostFocusNode(int key) {
  auto& o = *d_;
  if (key >= 20000) {
    o.focusDomain = key - 20000;
    o.focusKey = -1;
  } else {
    o.focusKey = key;
    o.focusDomain = -1;
  }
  o.selected = 0;
  o.syncAdvanced();
  o.table.repaint();  // O-2c : rangées de la source marquées
  o.rebuildScene();
}

void MatrixPage::hostSelectLink(int linkIndex, bool keepNode) {
  const auto& sc = d_->neural.scene();
  if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
  const auto& l = sc.links[static_cast<size_t>(linkIndex)];
  if (l.id == 0 || l.bundle > 1) {  // faisceau : sa source au focus (dépliage, NN-13)
    hostFocusNode(sc.nodes[static_cast<size_t>(l.from)].key);
    return;
  }
  const int focusKey = d_->focusKey, focusDomain = d_->focusDomain;
  const auto siblings = sbd::r2::net::nodeLinkOrder(sc, sc.focusNode);
  const bool retainFocus = keepNode && std::find(siblings.begin(), siblings.end(), linkIndex) != siblings.end();
  selectLink(l.id);
  if (retainFocus) {
    d_->focusKey = focusKey;
    d_->focusDomain = focusDomain;
    d_->table.repaint();
    d_->rebuildScene();
  }
}

void MatrixPage::hostClearLink() { selectLink(0); }

void MatrixPage::hostClearSelection() {
  auto& o = *d_;
  o.selected = 0;
  o.focusKey = -1;
  o.focusDomain = -1;
  o.syncAdvanced();
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::hostSetHover(int linkIndex) {
  auto& o = *d_;
  const auto& sc = o.neural.scene();
  const std::uint32_t id = linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) ? sc.links[static_cast<size_t>(linkIndex)].id : 0;
  if (id == o.hover) return;
  o.hover = id;
  auto s = sc;
  s.hoverLink = id != 0 ? linkIndex : -1;
  o.neural.setScene(std::move(s));
}

bool MatrixPage::hostLinkPresent(int linkIndex) const {
  const auto& sc = d_->neural.scene();
  return linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) && sc.links[static_cast<size_t>(linkIndex)].id != 0;
}

void MatrixPage::hostActivate(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  selectLink(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);
}

void MatrixPage::hostRemove(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  ctx_.proc.modRemove(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);  // transaction de la matrice (Undo)
  selectLink(0);
}

}  // namespace sbd::ui
