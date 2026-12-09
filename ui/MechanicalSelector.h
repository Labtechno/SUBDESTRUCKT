// SOUND DESIGN — mechanical discrete selectors. Each physical dial has at most five detents.
// This helper has no parameter attachment or modulation interface: callers keep their original commands and IDs.
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
#include "core/Parameters.h"

namespace sbd::ui::mechanical {
struct Node { juce::String label; int option = -1; std::vector<Node> children; };
struct Model { Node root; int count = 0; };
inline bool enabled(const juce::Component& c) {
  for (auto* p = &c; p != nullptr; p = p->getParentComponent())
    if (p->getProperties().contains("soundDesignSelectors")) return static_cast<bool>(p->getProperties()["soundDesignSelectors"]);
  return false;
}
inline Node leaf(const juce::StringArray& labels, int i) { return {labels[i], i, {}}; }
inline Node range(const juce::StringArray& labels, int first, int last) {
  if (last == first + 1) return leaf(labels, first);
  Node n{juce::String(first + 1) + juce::String::fromUTF8("–") + juce::String(last), -1, {}};
  const int step = std::max(1, (last - first + 4) / 5);
  for (int i = first; i < last; i += step) n.children.push_back(range(labels, i, std::min(last, i + step)));
  return n;
}
inline Model makeModel(const juce::StringArray& options, ParamId id = ParamId::Count) {
  Model m; m.count = options.size();
  if (options.size() <= 5) { for (int i = 0; i < options.size(); ++i) m.root.children.push_back(leaf(options, i)); return m; }
  const juce::String stable = id == ParamId::Count ? juce::String() : juce::String(paramSpec(id).stableId);
  const auto group = [&](const char* name, std::initializer_list<int> values) {
    Node n{juce::String(name), -1, {}};
    for (int i : values) if (i < options.size()) n.children.push_back(leaf(options, i));
    if (!n.children.empty()) m.root.children.push_back(std::move(n));
  };
  if (stable.startsWith("dst.") && stable.endsWith(".type") && options.size() == 9) {
    group("OFF", {0}); group("SHAPE", {1,5}); group("DIGITAL", {2,6}); group("DYNAMICS", {3,7}); group("SPECTRAL", {4,8});
  } else if (stable.startsWith("flt.") && stable.endsWith(".f1_mode") && options.size() == 7) {
    group("LP", {0,1}); group("BP", {2,3}); group("HP", {4,5}); group("NOTCH", {6});
  } else if ((stable == "wt.za.type" || stable == "wt.zb.type") && options.size() == 9) {
    group("OFF", {0}); group("HARMONIC", {1,4,7}); group("SPECTRAL", {3,5,6}); group("PHASE", {2,8});
  } else if (stable.startsWith("op") && stable.endsWith(".wave") && options.size() == 9) {
    group("CLASSIC", {0,1,2,3}); group("SHAPED", {4,5,6,7}); group("WT", {8});
  } else if (stable.startsWith("lfo") && stable.endsWith(".shape") && options.size() == 8) {
    group("PERIODIC", {0,1,2,3,4}); group("RANDOM", {5,6}); group("CUSTOM", {7});
  } else if (stable.startsWith("lfo") && stable.endsWith(".div") && options.size() == 15) {
    group("LONG", {0,1,2}); group("STRAIGHT", {3,4,5,6,7}); group("FAST", {8}); group("TRIPLET", {9,10,11}); group("DOTTED", {12,13,14});
  } else m.root = range(options, 0, options.size());
  return m;
}
inline int firstOption(const Node& n) { return n.children.empty() ? n.option : firstOption(n.children.front()); }
inline bool contains(const Node& n, int index) {
  if (n.children.empty()) return n.option == index;
  for (const auto& c : n.children) if (contains(c,index)) return true;
  return false;
}
struct Level { const Node* node = nullptr; int selected = 0; };
inline std::vector<Level> path(const Model& m, int index) {
  std::vector<Level> result;
  const Node* n = &m.root;
  while (!n->children.empty()) {
    int selected = 0;
    for (int i=0; i < static_cast<int>(n->children.size()); ++i) if (contains(n->children[static_cast<size_t>(i)],index)) { selected=i; break; }
    result.push_back({n,selected});
    n = &n->children[static_cast<size_t>(selected)];
  }
  return result;
}
inline int levels(const Model& m,int index) { return static_cast<int>(path(m,index).size()); }
inline int positionCount(const Model& m,int index,int level) {
  const auto p=path(m,index);
  return level>=0 && level<static_cast<int>(p.size()) ? static_cast<int>(p[static_cast<size_t>(level)].node->children.size()) : 0;
}
inline int positionValue(const Model& m,int index,int level,int pos) {
  const auto p=path(m,index);
  return level>=0 && level<static_cast<int>(p.size()) && pos>=0 && pos<static_cast<int>(p[static_cast<size_t>(level)].node->children.size())
    ? firstOption(p[static_cast<size_t>(level)].node->children[static_cast<size_t>(pos)]) : -1;
}
struct Layout { juce::Rectangle<float> caption, controls, value; bool horizontal=false; };
inline Layout layout(juce::Rectangle<float> b,int count) {
  b=b.reduced(1.f); Layout l;
  const bool shortField=b.getHeight()<47.f;
  if (!shortField) l.caption=b.removeFromTop(std::min(18.f,b.getHeight()*.26f));
  // Wide workflow cells have room for a substantial selector beside its readout.
  // Small FM/MATRIX cells keep their existing compact, stacked footprint.
  l.horizontal=shortField || b.getWidth()>=std::max(140.f,float(std::max(1,count))*90.f+50.f);
  if(l.horizontal) {
    const float w=std::min(b.getWidth()*.48f, float(std::max(1,count))*(shortField?30.f:72.f));
    l.controls=b.removeFromLeft(w); l.value=b.reduced(2.f,shortField?1.f:5.f);
  } else {
    l.value=b.removeFromBottom(std::min(22.f,b.getHeight()*.36f));
    l.controls=b.reduced(0.f,1.f);
  }
  return l;
}
inline juce::Rectangle<float> levelArea(juce::Rectangle<float> bounds,const Model& m,int index,int level) {
  const int count=std::max(1,levels(m,index)); auto b=layout(bounds,count).controls;
  const float w=b.getWidth()/float(count);
  return {b.getX()+w*float(level),b.getY(),w,b.getHeight()};
}
inline juce::Rectangle<float> levelBox(juce::Rectangle<float> bounds,const Model& m,int index,int level) {
  auto b=levelArea(bounds,m,index,level);
  if (levels(m,index)>1 && bounds.getHeight()>=47.f && b.getHeight()>=28.f) b.removeFromBottom(9.f);
  return b;
}
inline float angle(int n,int pos) { return n<=1 ? 0.f : (-2.0943951f+4.1887902f*float(pos)/float(n-1)); }
inline juce::Point<float> detent(juce::Rectangle<float> b,int n,int pos) {
  const float r=std::min(b.getWidth()*.45f,b.getHeight()*.47f);
  return b.getCentre()+juce::Point<float>(std::sin(angle(n,pos))*r,-std::cos(angle(n,pos))*r);
}
inline juce::Rectangle<float> positionBox(juce::Rectangle<float> bounds,const Model& m,int index,int level,int pos) {
  const auto b=levelBox(bounds,m,index,level); const int n=positionCount(m,index,level);
  if(pos<0 || pos>=n) return {};
  if(n==2) { auto body=b.withSizeKeepingCentre(std::min(72.f,b.getWidth()-2.f),std::min(28.f,b.getHeight()-2.f)); return {body.getX()+body.getWidth()*.5f*pos,body.getY(),body.getWidth()*.5f,body.getHeight()}; }
  return juce::Rectangle<float>(12.f,12.f).withCentre(detent(b,n,pos)).getIntersection(b);
}
struct Hit { int value=-1; int level=-1; bool leaf=false; };
inline Hit hitInfo(juce::Rectangle<float> bounds,const Model& m,int index,juce::Point<float> point) {
  const auto current=path(m,index);
  for(int level=0;level<static_cast<int>(current.size());++level) {
    const auto b=levelBox(bounds,m,index,level);
    if(!b.contains(point)) continue;
    const auto& children=current[static_cast<size_t>(level)].node->children;
    const int n=static_cast<int>(children.size());
    int closest=0;
    if(n==2) closest=point.x<b.getCentreX()?0:1;
    else {
      float dist=std::numeric_limits<float>::max();
      for(int k=0;k<n;++k) { const float d=detent(b,n,k).getDistanceSquaredFrom(point); if(d<dist) {dist=d;closest=k;} }
    }
    const Node* chosen=&children[static_cast<size_t>(closest)];
    // Families containing one option need no extra confirmation or redundant dial.
    while(chosen->children.size()==1) chosen=&chosen->children.front();
    return {firstOption(*chosen),level,chosen->children.empty()};
  }
  return {};
}
inline int hitValue(juce::Rectangle<float> bounds,const Model& m,int index,juce::Point<float> point) {
  return hitInfo(bounds,m,index,point).value;
}
inline juce::String hoverLabel(juce::Rectangle<float> bounds,const Model& m,int index,juce::Point<float> point) {
  const auto hit=hitInfo(bounds,m,index,point);
  const auto current=path(m,index);
  if(hit.level<0 || hit.level>=static_cast<int>(current.size())) return {};
  for(const auto& child:current[static_cast<size_t>(hit.level)].node->children)
    if(firstOption(child)==hit.value) {
      if(child.children.empty()) return child.label;
      const Node* first=&child; const Node* last=&child;
      while(!first->children.empty()) first=&first->children.front();
      while(!last->children.empty()) last=&last->children.back();
      return child.label + " : " + first->label + (first==last ? juce::String() : juce::String::fromUTF8(" … ") + last->label);
    }
  return {};
}
inline juce::Font font(float size,bool bold=false) { return juce::Font(juce::FontOptions(size,bold?juce::Font::bold:juce::Font::plain)); }
inline void paint(juce::Graphics& g,juce::Rectangle<float> bounds,const Model& m,const juce::StringArray& options,
                  const juce::String& caption,int index,juce::Colour accent,bool available,bool focus,bool hover,const juce::String& displayOverride = {}) {
  if(options.isEmpty()) return;
  const bool selected=index>=0;
  index=juce::jlimit(0,options.size()-1,index);
  const auto p=path(m,index); const auto geo=layout(bounds,static_cast<int>(p.size()));
  const auto ink=juce::Colour(0xff26343e), rim=juce::Colour(0xff637680), silver=juce::Colour(0xffe6ecef), dark=juce::Colour(0xff46545e);
  if(!available) accent=juce::Colour(0xff89959c);
  if(!geo.caption.isEmpty()) { g.setColour(available?ink:rim); g.setFont(font(bounds.getWidth()>=100.f?13.f:11.f,true)); g.drawFittedText(caption,geo.caption.toNearestInt(),juce::Justification::centred,1,.8f); }
  for(int level=0;level<static_cast<int>(p.size());++level) {
    const auto b=levelBox(bounds,m,index,level); const auto& item=p[static_cast<size_t>(level)]; const int n=static_cast<int>(item.node->children.size());
    if(n==1) {
      g.setColour(rim);g.setFont(font(14.f,true));
      g.drawText(juce::String::fromUTF8("—"),b,juce::Justification::centred,false);
    } else if(n==2) {
      const auto body=b.withSizeKeepingCentre(std::max(8.f,std::min(72.f,b.getWidth()-2.f)),std::max(8.f,std::min(28.f,b.getHeight()-2.f)));
      g.setColour(juce::Colours::black.withAlpha(.13f));g.fillRoundedRectangle(body.translated(0.f,1.1f),3.f);
      g.setGradientFill(juce::ColourGradient(silver,body.getTopLeft(),rim,body.getBottomRight(),false));g.fillRoundedRectangle(body,3.f);
      g.setColour(dark);g.fillRoundedRectangle(body.reduced(2.f),2.f);
      for(int k=0;k<2;++k) {
        auto half=body.reduced(3.f).withWidth((body.getWidth()-6.f)*.5f).translated((body.getWidth()-6.f)*.5f*k,0.f);
        if(!selected || k!=item.selected) {g.setGradientFill(juce::ColourGradient(silver,half.getTopLeft(),juce::Colour(0xffaebdc5),half.getBottomRight(),false));g.fillRoundedRectangle(half,1.f);}
        else { g.setColour(accent);g.fillRoundedRectangle(half.withHeight(2.f).withY(half.getBottom()-3.f).reduced(2.f,0.f),.8f); }
        g.setColour(selected && k==item.selected?juce::Colours::white:ink);g.setFont(font(body.getWidth()>=54.f?10.f:8.5f,true));
        auto text=item.node->children[static_cast<size_t>(k)].label;
        if (half.getWidth()<25.f && text.length()>4) {
          if (text=="CLEAN") text="CLN";
          else if (text=="CONTINUOUS") text="CONT";
          else if (text=="NORMALIZED") text="NORM";
          else if (text=="LINEAR") text="LIN";
          else if (text=="EXPONENTIAL") text="EXP";
          else text=text.substring(0,4);
        }
        g.drawFittedText(text,half.toNearestInt(),juce::Justification::centred,1,.7f);
      }
    } else {
      const float size=std::max(7.f,std::min(46.f,std::min(b.getWidth()*.76f,b.getHeight()*.80f)));
      const auto cap=juce::Rectangle<float>(size,size).withCentre(b.getCentre());
      g.setColour(juce::Colours::black.withAlpha(.13f));g.fillEllipse(cap.expanded(1.f).translated(0.f,1.f));
      g.setColour(dark);g.fillEllipse(cap.expanded(1.f));
      g.setGradientFill(juce::ColourGradient(juce::Colours::white,cap.getTopLeft(),juce::Colour(available?0xffa8bac4:0xff7c8b94),cap.getBottomRight(),false));g.fillEllipse(cap.reduced(1.f));
      g.setColour(silver);g.drawEllipse(cap.reduced(1.6f),.7f);
      // A narrow pointer paddle makes this visibly a detented selector, not a continuous level knob.
      const float a=selected?angle(n,item.selected):0.f;const auto centre=cap.getCentre();
      const auto tip=centre+juce::Point<float>(std::sin(a)*size*.36f,-std::cos(a)*size*.36f);
      const auto tail=centre-juce::Point<float>(std::sin(a)*size*.26f,-std::cos(a)*size*.26f);
      g.setColour(dark);g.drawLine({tail,tip},std::max(2.4f,size*.18f));
      g.setColour(available && selected?accent:rim);g.drawLine({centre,tip},1.3f);
      for(int k=0;k<n;++k) {
        auto pos=detent(b,n,k); g.setColour(selected && k==item.selected?accent:rim.withAlpha(.75f));g.fillEllipse(pos.x-1.6f,pos.y-1.6f,3.2f,3.2f);
      }
    }
  }
  if (p.size()>1 && bounds.getHeight()>=47.f) {
    for (int level=0;level<static_cast<int>(p.size());++level) {
      const auto whole=levelArea(bounds,m,index,level); const auto dial=levelBox(bounds,m,index,level);
      if (whole.getHeight()<=dial.getHeight()) continue;
      const auto& selection=p[static_cast<size_t>(level)];
      const auto& node=selection.node->children[static_cast<size_t>(selection.selected)];
      const auto label=node.children.empty()?juce::String("CHOIX"):node.label;
      g.setColour(available?ink:rim);g.setFont(font(9.f,true));
      g.drawFittedText(label,whole.withTop(dial.getBottom()).reduced(.5f,0.f).toNearestInt(),juce::Justification::centred,1,.75f);
    }
  }
  auto value=geo.value;
  g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff7f9fa),value.getTopLeft(),juce::Colour(0xffe4eaed),value.getBottomRight(),false));
  g.fillRoundedRectangle(value,2.f);g.setColour(juce::Colour(0xffa8b5bd));g.drawRoundedRectangle(value.reduced(.5f),2.f,.65f);
  g.setColour(available?ink:rim);g.setFont(font(bounds.getWidth()>=100.f?12.f:10.8f,true));
  g.drawFittedText(displayOverride.isNotEmpty()?displayOverride:options[index],value.reduced(3.f,1.f).toNearestInt(),juce::Justification::centred,geo.horizontal?1:2,.72f);
  if(focus) {g.setColour(accent);g.drawRoundedRectangle(bounds.reduced(.8f),3.f,1.3f);}
  else if(hover && available) {g.setColour(accent.withAlpha(.32f));g.drawRoundedRectangle(bounds.reduced(.8f),3.f,.8f);}
}
} // namespace sbd::ui::mechanical
