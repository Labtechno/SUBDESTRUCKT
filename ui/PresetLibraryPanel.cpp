#include "ui/PresetLibraryPanel.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <map>

#include "plugin/PluginProcessor.h"
#include "ui/day/DayStyle.h"

namespace sbd::ui {
namespace {
using Rect = juce::Rectangle<float>;
const juce::Colour ink = day::graphite, paper(0xfff0f3f5), glass(0xff425664), glassText(0xffedf2f5);
juce::String u8(const char* s) { return juce::String::fromUTF8(s); }
void drawLibraryText(juce::Graphics& g, Rect r, const juce::String& s, float size, juce::Colour c,
          bool bold = false, juce::Justification align = juce::Justification::centredLeft) {
  g.setFont(day::painter().font(size, bold ? day::Face::bold : day::Face::label, 0));
  g.setColour(c); g.drawText(s, r, align, true);
}
juce::Path chamfer(Rect b, float cut = 9) {
  juce::Path p;
  p.startNewSubPath(b.getX()+cut,b.getY()); p.lineTo(b.getRight(),b.getY());
  p.lineTo(b.getRight(),b.getBottom()-cut); p.lineTo(b.getRight()-cut,b.getBottom());
  p.lineTo(b.getX(),b.getBottom()); p.lineTo(b.getX(),b.getY()+cut); p.closeSubPath(); return p;
}
void rule(juce::Graphics& g, Rect b, float y, juce::Colour c) {
  g.setColour(c); g.drawLine(b.getX(),y,b.getRight(),y,.8f);
}
void plate(juce::Graphics& g, Rect b, const juce::Image* surface) {
  const auto outside = chamfer(b), inside = chamfer(b.reduced(3),7);
  g.setGradientFill({juce::Colour(0xffb6c2cb),b.getTopLeft(),juce::Colour(0xff8e9da8),b.getBottomRight(),false});
  g.fillPath(outside); g.setColour(ink.withAlpha(.46f)); g.strokePath(outside,juce::PathStrokeType(1));
  g.setGradientFill({paper,b.getTopLeft(),day::ceramic,b.getBottomRight(),false}); g.fillPath(inside);
  if (surface) { juce::Graphics::ScopedSaveState save(g); g.reduceClipRegion(inside); day::decor::ceramicEngineering(g,b,*surface,.18f); }
  g.setColour(juce::Colours::white.withAlpha(.85f)); g.strokePath(inside,juce::PathStrokeType(1));
  day::decor::frameHardware(g,b);
}
void glassFrame(juce::Graphics& g, Rect b) {
  day::painter().bezel(g,b);
  auto inner=b.reduced(6);
  g.setGradientFill({juce::Colour(0xff4a606f),inner.getTopLeft(),juce::Colour(0xff374b58),inner.getBottomRight(),false});
  g.fillRoundedRectangle(inner,2);
  g.setColour(day::titanium.withAlpha(.45f)); g.drawRoundedRectangle(b.reduced(3),4,.8f);
}
void marker(juce::Graphics& g, Rect r, juce::Colour colour) {
  juce::Path p; p.addQuadrilateral(r.getX()+3,r.getY(),r.getRight(),r.getY(),r.getRight()-3,r.getBottom(),r.getX(),r.getBottom());
  g.setColour(ink); g.fillPath(p); g.setColour(colour); g.fillPath(p,juce::AffineTransform::scale(.7f,.7f,r.getCentreX(),r.getCentreY()));
}
void star(juce::Graphics& g, Rect r, bool on, juce::Colour c) {
  juce::Path p; p.addStar(r.getCentre(),5,r.getWidth()*.22f,r.getWidth()*.46f,-juce::MathConstants<float>::halfPi);
  g.setColour(c); if (on) g.fillPath(p); else g.strokePath(p,juce::PathStrokeType(1.5f,juce::PathStrokeType::curved));
}
void icon(juce::Graphics& g, Rect r, int kind, juce::Colour c) {
  if (kind==1) return star(g,r,false,c);
  auto b=r.reduced(3); const auto mid=b.getCentre(); juce::Path p;
  if (kind==0) {
    for (float dy : {-4.f,1.f,6.f}) { p.startNewSubPath(mid.x,b.getY()+dy+4); p.lineTo(b.getRight(),mid.y+dy); p.lineTo(mid.x,b.getBottom()+dy-4); p.lineTo(b.getX(),mid.y+dy); p.closeSubPath(); }
  } else if (kind==2) {
    p.addEllipse(b); p.startNewSubPath(mid.x, b.getY()+3); p.lineTo(mid); p.lineTo(mid.x+4,mid.y+2);
  } else if (kind==3) {
    p.startNewSubPath(b.getX(),b.getBottom()); p.lineTo(b.getX(),mid.y); p.lineTo(mid.x-2,mid.y+3); p.lineTo(mid.x-2,mid.y-3);
    p.lineTo(mid.x+4,mid.y); p.lineTo(mid.x+4,b.getY()); p.lineTo(b.getRight(),b.getY()); p.lineTo(b.getRight(),b.getBottom()); p.closeSubPath();
  } else if (kind==4) {
    p.addEllipse(mid.x-4,b.getY(),8,8); p.startNewSubPath(b.getX(),b.getBottom()); p.quadraticTo(mid.x,b.getY()+4,b.getRight(),b.getBottom());
  } else if (kind==5) {
    p.startNewSubPath(b.getTopLeft()); p.lineTo(b.getBottomRight()); p.startNewSubPath(b.getTopRight()); p.lineTo(b.getBottomLeft());
  }
  g.setColour(c); g.strokePath(p,juce::PathStrokeType(1.5f,juce::PathStrokeType::curved,juce::PathStrokeType::rounded));
}
float chipWidth(const juce::String& s, float font = 12.5f) {
  return juce::GlyphArrangement::getStringWidth(day::painter().font(font,day::Face::label,0),s)+20.f;
}
void chip(juce::Graphics& g, Rect r, const juce::String& s, bool dark, bool accent = false) {
  g.setColour(dark ? glassText.withAlpha(.055f) : paper.withAlpha(.5f)); g.fillRoundedRectangle(r,4);
  const auto colour=accent ? day::cyan : dark ? glassText.withAlpha(.65f) : day::titanium;
  g.setColour(colour); g.drawRoundedRectangle(r.reduced(.5f),4,.85f);
  drawLibraryText(g,r.reduced(6,0),s,12.5f,accent?day::cyan:dark?glassText:ink,false,juce::Justification::centred);
}
juce::String collectionName(const PresetInfo& p) {
  return p.collection.empty() ? (p.factory ? "FACTORY" : "Mes presets") : juce::String(p.collection);
}
}  // namespace

class PresetLibraryPanel::LibraryLook final : public juce::LookAndFeel_V4 {
 public:
  void fillTextEditorBackground(juce::Graphics& g,int w,int h,juce::TextEditor&) override {
    day::painter().value(g,{0,0,float(w),float(h)},{});
  }
  void drawTextEditorOutline(juce::Graphics& g,int w,int h,juce::TextEditor& e) override {
    g.setColour(e.hasKeyboardFocus(true)?day::cyan.darker(.3f):day::titanium);
    g.drawRoundedRectangle(.5f,.5f,float(w)-1,float(h)-1,4,e.hasKeyboardFocus(true)?1.4f:.8f);
  }
  juce::Font getComboBoxFont(juce::ComboBox&) override { return day::painter().font(12.5f); }
  void drawComboBox(juce::Graphics& g,int w,int h,bool down,int,int,int,int,juce::ComboBox&) override {
    day::painter().key(g,{1,1,float(w)-2,float(h)-2},{},down?day::State::pressed:day::State::rest);
    juce::Path p; p.startNewSubPath(float(w)-18,h*.43f); p.lineTo(float(w)-13,h*.59f); p.lineTo(float(w)-8,h*.43f);
    g.setColour(ink); g.strokePath(p,juce::PathStrokeType(1.3f));
  }
  void drawScrollbar(juce::Graphics& g,juce::ScrollBar&,int x,int y,int w,int h,bool vertical,int start,int length,bool over,bool) override {
    g.setColour(day::smoke.withAlpha(.12f)); g.fillRoundedRectangle(float(x),float(y),float(w),float(h),3);
    const auto r=vertical?Rect(float(x+2),float(start),float(w-4),float(length)):Rect(float(start),float(y+2),float(length),float(h-4));
    g.setColour(day::titanium.withAlpha(over?.95f:.65f)); g.fillRoundedRectangle(r,3);
  }
};

class PresetLibraryPanel::ShelfButton final : public juce::Button {
 public:
  enum Style { Action, Navigation, Collection, Tag, Link, Favorite, Close };
  ShelfButton(const juce::String& label,Style s,int symbol=-1):Button(label),style(s),symbol_(symbol) { setButtonText(label); setMouseCursor(juce::MouseCursor::PointingHandCursor); }
  Style style; juce::String subtitle; const juce::Image* artwork=nullptr;
  void paintButton(juce::Graphics& g,bool over,bool down) override {
    auto b=getLocalBounds().toFloat().reduced(1); const bool on=getToggleState();
    const auto col=isEnabled()?ink:ink.withAlpha(.4f);
    if (style==Navigation) {
      if (on || over) { g.setColour(on?day::smoke:juce::Colours::white.withAlpha(.45f)); g.fillRoundedRectangle(b,4); }
      else rule(g,b.reduced(3,0),b.getBottom(),day::titanium.withAlpha(.6f));
      icon(g,b.removeFromLeft(35).withSizeKeepingCentre(23,23),symbol_,on?glassText:ink);
      const auto caption=symbol_==0 && getWidth()<195?juce::String("Tous"):getButtonText();
      drawLibraryText(g,b.reduced(7,0),caption,getWidth()>230?15.f:13.f,on?glassText:ink,on);
    } else if (style==Collection) {
      glassFrame(g,b); auto inner=b.reduced(9);
      if (artwork) { juce::Graphics::ScopedSaveState save(g); g.reduceClipRegion(inner.toNearestInt()); g.setOpacity(.5f); g.drawImage(*artwork,inner.withLeft(inner.getX()+inner.getWidth()*.28f)); }
      if (on) { g.setColour(day::cyan); g.drawRoundedRectangle(b.reduced(4),4,1.3f); }
      drawLibraryText(g,inner.removeFromTop(25).reduced(4,0),getButtonText(),14,glassText,true);
      drawLibraryText(g,inner.removeFromTop(21).reduced(4,0),subtitle,12,glassText.withAlpha(.75f));
    } else if (style==Link) {
      drawLibraryText(g,b,getButtonText(),12.5f,over?day::cyan.darker(.5f):ink,false,juce::Justification::centredLeft);
      if (over) rule(g,b,b.getBottom()-4,ink.withAlpha(.6f));
    } else {
      day::painter().key(g,b,{},!isEnabled()?day::State::disabled:down?day::State::pressed:over?day::State::hover:day::State::rest);
      if (style==Favorite) star(g,b.withSizeKeepingCentre(22,22),on,col);
      else if (style==Close) icon(g,b.withSizeKeepingCentre(23,23),5,col);
      else {
        if (style==Tag && on) { g.setColour(day::smoke); g.fillRoundedRectangle(b.reduced(2),3); }
        if (style==Action && getComponentID()=="preset.library.load") { g.setColour(day::cyan.darker(.15f)); g.fillRoundedRectangle(b.getX()+10,b.getY()+9,4,b.getHeight()-18,2); }
        drawLibraryText(g,b.reduced(style==Action?12.f:6.f,0),getButtonText(),style==Action?14.f:12.5f,
             style==Tag&&on?glassText:col,style==Action,juce::Justification::centred);
      }
    }
    if (hasKeyboardFocus(false)) { g.setColour(day::cyan.darker(.3f)); g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(.6f),4,1.2f); }
  }
 private:
  int symbol_;
};

class PresetLibraryPanel::SearchField final : public juce::TextEditor {
 public:
  explicit SearchField(PresetLibraryPanel& p):owner(p) {}
  void paintOverChildren(juce::Graphics& g) override {
    const float y=getHeight()*.5f;
    g.setColour(ink.withAlpha(.82f)); g.drawEllipse(13,y-7,12,12,1.5f);
    g.drawLine(23,y+3,28,y+8,1.8f);
    // TextEditor hides its standard placeholder while focused. Keep the search
    // purpose visible on opening, without drawing it twice when focus leaves.
    if(getText().isEmpty() && hasKeyboardFocus(true))
      drawLibraryText(g,{40,0,float(getWidth()-48),float(getHeight())},u8("Rechercher un preset ou un tag…"),15,ink.withAlpha(.55f));
  }
  bool keyPressed(const juce::KeyPress& k) override {
    if (k.getKeyCode()==juce::KeyPress::escapeKey || k.getKeyCode()==juce::KeyPress::returnKey ||
        k.getKeyCode()==juce::KeyPress::upKey || k.getKeyCode()==juce::KeyPress::downKey) return owner.keyPressed(k);
    return juce::TextEditor::keyPressed(k);
  }
 private: PresetLibraryPanel& owner;
};
class PresetLibraryPanel::ResultList final : public juce::ListBox {
 public:
  ResultList(PresetLibraryPanel& p,juce::ListBoxModel* model):juce::ListBox("Presets",model),owner(p) {}
  bool keyPressed(const juce::KeyPress& k) override {
    if (k.getKeyCode()==juce::KeyPress::escapeKey || k.getKeyCode()==juce::KeyPress::returnKey ||
        k.getKeyCode()==juce::KeyPress::upKey || k.getKeyCode()==juce::KeyPress::downKey) return owner.keyPressed(k);
    return juce::ListBox::keyPressed(k);
  }
 private: PresetLibraryPanel& owner;
};
class PresetLibraryPanel::Sidebar final : public juce::Component {
 public:
  explicit Sidebar(PresetLibraryPanel& p):owner(p) { setComponentID("preset.library.sidebar"); }
  void arrange(int width) {
    const int row=owner.compact_?33:39; int y=0;
    for (auto& b:owner.sourceButtons_) { b->setBounds(0,y,width,row); y+=row+2; }
    collectionsY=y+13; y=collectionsY+31;
    for (auto& b:owner.collectionButtons_) { b->setBounds(1,y,width-2,owner.compact_?65:82); y+=b->getHeight()+9; }
    tagsY=y+11; y=tagsY+30; int x=0;
    for (auto& b:owner.tagButtons_) {
      const int w=std::min(width,juce::roundToInt(chipWidth(b->getButtonText())+8));
      if (x>0 && x+w>width) { x=0; y+=32; }
      b->setBounds(x,y,w,27); x+=w+5;
    }
    setSize(width,y+(owner.tagButtons_.empty()?0:34));
  }
  void paint(juce::Graphics& g) override {
    const auto width=float(getWidth());
    for (const auto& pair:std::array<std::pair<int,juce::String>,2>{{{collectionsY,"COLLECTIONS"},{tagsY,"TAGS"}}}) {
      rule(g,{0,0,width,0},float(pair.first),day::titanium);
      drawLibraryText(g,{5,float(pair.first+6),width-10,22},pair.second,13,ink,true);
    }
  }
 private: PresetLibraryPanel& owner; int collectionsY=0,tagsY=0;
};
class PresetLibraryPanel::Details final : public juce::Component {
 public:
  explicit Details(PresetLibraryPanel& p):owner(p) { setComponentID("preset.library.details"); }
  void arrange(int width) {
    const int artH=owner.compact_?126:std::min(215,juce::roundToInt(float(width)*.65f));
    art={0,0,width,artH}; title={0,artH+15,width-42,50};
    owner.favorite_->setBounds(width-36,artH+21,34,32);
    tagsY=title.getBottom()+7; const auto* info=owner.selectedPreset();
    int x=0,y=tagsY;
    if (info) for (const auto& t:info->tags) {
      const int w=std::min(width,juce::roundToInt(chipWidth(juce::String(t))));
      if (x>0 && x+w>width) { x=0; y+=30; }
      x+=w+7;
    }
    metadataY=y+42; descriptionY=metadataY+76;
    const int descriptionHeight=info&&!info->description.empty()?(owner.compact_?68:90):0;
    setSize(width,descriptionY+descriptionHeight+8);
  }
  void paint(juce::Graphics& g) override {
    const auto* info=owner.selectedPreset();
    if (!info) { drawLibraryText(g,getLocalBounds().toFloat().reduced(8),u8("Sélectionner un preset\ndans la liste."),14,ink,false,juce::Justification::centred); return; }
    glassFrame(g,art.toFloat());
    g.drawImage(owner.artwork_,art.toFloat().reduced(9));
    marker(g,{13,12,12,11},day::violet);
    drawLibraryText(g,{33,8,float(getWidth()-45),23},collectionName(*info).toUpperCase(),13,glassText,true);
    g.setColour(ink); g.setFont(day::painter().font(owner.compact_?20.f:24.f,day::Face::bold,0));
    g.drawFittedText(juce::String(info->name),title,juce::Justification::centredLeft,2,1.0f);
    float x=0,y=float(tagsY);
    for (const auto& t:info->tags) {
      const auto s=juce::String(t); const float w=std::min(float(getWidth()),chipWidth(s));
      if (x>0 && x+w>getWidth()) { x=0; y+=30; }
      chip(g,{x,y,w,25},s,false); x+=w+7;
    }
    rule(g,{0,0,float(getWidth()),0},float(metadataY-10),day::titanium);
    const float labelW=owner.compact_?77.f:95.f;
    drawLibraryText(g,{3,float(metadataY),labelW,25},"Collection",12.5f,ink);
    drawLibraryText(g,{labelW,float(metadataY),getWidth()-labelW,25},collectionName(*info),12.5f,ink,true);
    drawLibraryText(g,{3,float(metadataY+28),labelW,25},"Origine",12.5f,ink);
    drawLibraryText(g,{labelW,float(metadataY+28),getWidth()-labelW,25},info->factory?"Usine":"Utilisateur",12.5f,ink);
    rule(g,{0,0,float(getWidth()),0},float(metadataY+63),day::titanium);
    if (!info->description.empty()) {
      g.setColour(ink); g.setFont(day::painter().font(13.5f,day::Face::label,0));
      g.drawFittedText(juce::String(info->description),{3,descriptionY,getWidth()-6,getHeight()-descriptionY},juce::Justification::topLeft,4,1.0f);
    }
  }
 private: PresetLibraryPanel& owner; juce::Rectangle<int> art,title; int tagsY=0,metadataY=0,descriptionY=0;
};

PresetLibraryPanel::PresetLibraryPanel(SubdestrucktProcessor& p):proc_(p),look_(std::make_unique<LibraryLook>()),
    search_(std::make_unique<SearchField>(*this)),list_(std::make_unique<ResultList>(*this,static_cast<juce::ListBoxModel*>(this))),
    sidebar_(std::make_unique<Sidebar>(*this)),details_(std::make_unique<Details>(*this)) {
  setComponentID("preset.library"); setName(u8("Bibliothèque de presets")); setOpaque(true); setWantsKeyboardFocus(true);
  setLookAndFeel(look_.get()); day::enable(*this); ceramic_=day::decor::acquireCeramicSurface();
  artwork_=juce::Image(juce::Image::RGB,640,360,true);
  {
    juce::Graphics g(artwork_); g.setGradientFill({juce::Colour(0xff415c6b),0,0,juce::Colour(0xff344956),640,360,false}); g.fillAll();
    g.setColour(day::titanium.withAlpha(.18f));
    for (int x=24;x<640;x+=48) g.drawVerticalLine(x,48,340);
    for (int y=66;y<360;y+=42) g.drawHorizontalLine(y,15,625);
    for (int layer=0;layer<20;++layer) {
      const float phase=float(layer)*.105f; juce::Path wave;
      for (int x=0;x<=640;x+=4) {
        const float u=float(x)/640;
        const float envelope=std::sin(u*juce::MathConstants<float>::pi);
        const float y=185+std::sin(u*6.4f+phase)*envelope*(40+float(layer)*4.8f)+float(layer-10)*3;
        if (!x) wave.startNewSubPath(float(x),y); else wave.lineTo(float(x),y);
      }
      g.setColour((layer<10?day::cyan:day::violet).withAlpha(.35f+float(layer%10)*.04f));
      g.strokePath(wave,juce::PathStrokeType(1.2f));
    }
  }
  const auto button=[&](const juce::String& label,ShelfButton::Style style,const char* id) {
    auto b=std::make_unique<ShelfButton>(label,style); b->setComponentID(id); b->setTitle(label); b->addKeyListener(this); return b;
  };
  close_=button(u8("Fermer"),ShelfButton::Close,"preset.library.close"); close_->setTooltip(u8("Fermer la bibliothèque (Échap)"));
  import_=button(u8("Importer…"),ShelfButton::Action,"preset.library.import");
  load_=button("CHARGER LE PRESET",ShelfButton::Action,"preset.library.load");
  favorite_=button("Favori",ShelfButton::Favorite,"preset.library.favorite");
  reset_=button("Effacer les filtres",ShelfButton::Link,"preset.library.reset");
  emptyReset_=button("Effacer les filtres",ShelfButton::Action,"preset.library.empty.reset");
  close_->onClick=[this]{ if(onClose) onClose(); }; import_->onClick=[this]{ chooseImport(); };
  load_->onClick=[this]{ loadSelected(); }; favorite_->onClick=[this]{ toggleSelectedFavorite(); };
  reset_->onClick=emptyReset_->onClick=[this]{ clearFilters(); };
  for (auto* b:{close_.get(),import_.get(),load_.get(),reset_.get(),emptyReset_.get()}) addAndMakeVisible(*b);
  details_->addAndMakeVisible(*favorite_);
  search_->setComponentID("preset.library.search"); search_->setTitle("Rechercher un preset ou un tag");
  search_->setFont(day::painter().font(15)); search_->setIndents(38,10); search_->setMultiLine(false);
  search_->setTextToShowWhenEmpty(u8("Rechercher un preset ou un tag…"),ink.withAlpha(.65f));
  search_->setColour(juce::TextEditor::textColourId,ink); search_->setColour(juce::TextEditor::highlightColourId,day::cyan.withAlpha(.28f));
  search_->setColour(juce::TextEditor::highlightedTextColourId,ink);
  search_->onTextChange=[this]{ applyFilters(); }; addAndMakeVisible(*search_);
  list_->setComponentID("preset.library.list"); list_->setTitle("Presets"); list_->setRowHeight(66);
  list_->setOutlineThickness(0); list_->setColour(juce::ListBox::backgroundColourId,juce::Colours::transparentBlack);
  list_->setMultipleSelectionEnabled(false); list_->setMouseMoveSelectsRows(false); list_->getViewport()->setScrollBarsShown(true,false);
  list_->setWantsKeyboardFocus(true); list_->getViewport()->setScrollBarThickness(9); addAndMakeVisible(*list_);
  sidebarViewport_.setComponentID("preset.library.sidebar.viewport"); sidebarViewport_.setViewedComponent(sidebar_.get(),false);
  detailViewport_.setComponentID("preset.library.details.viewport"); detailViewport_.setViewedComponent(details_.get(),false);
  for (auto* v:{&sidebarViewport_,&detailViewport_}) { v->setScrollBarsShown(true,false); v->setScrollBarThickness(8); addAndMakeVisible(*v); }
  sortBox_.setComponentID("preset.library.sort"); sortBox_.setTitle("Trier les presets");
  sortBox_.addItem("Trier : Nom",1); sortBox_.addItem(u8("Trier : Récents"),2); sortBox_.setSelectedId(1,juce::dontSendNotification);
  sortBox_.setColour(juce::ComboBox::textColourId,ink); sortBox_.addKeyListener(this);
  sortBox_.onChange=[this]{ setSort(sortBox_.getSelectedId()==2?Sort::Recent:Sort::Name); }; addAndMakeVisible(sortBox_);
  const std::array<const char*,5> labels{{"Tous les presets","Favoris","Récents","Usine","Mes presets"}};
  const std::array<const char*,5> ids{{"all","favorites","recent","factory","user"}};
  for (int i=0;i<5;++i) {
    auto b=std::make_unique<ShelfButton>(u8(labels[size_t(i)]),ShelfButton::Navigation,i);
    b->setComponentID("preset.library.source."+juce::String(ids[size_t(i)])); b->addKeyListener(this);
    b->onClick=[this,i]{ setSource(static_cast<Source>(i)); }; sidebar_->addAndMakeVisible(*b); sourceButtons_.push_back(std::move(b));
  }
  refreshLibrary();
}
PresetLibraryPanel::~PresetLibraryPanel() {
  chooser_.reset(); list_->setModel(nullptr); sidebarViewport_.setViewedComponent(nullptr,false); detailViewport_.setViewedComponent(nullptr,false);
  setLookAndFeel(nullptr);
}
juce::TextEditor& PresetLibraryPanel::searchEditor() { return *search_; }
juce::ListBox& PresetLibraryPanel::resultList() { return *list_; }
void PresetLibraryPanel::focusSearch() { search_->grabKeyboardFocus(); search_->selectAll(); }
void PresetLibraryPanel::refreshLibrary() {
  all_=proc_.presets(); current_=proc_.currentPresetIdentity(); currentName_=juce::String(proc_.presetName()); dirty_=proc_.dirty();
  rebuildSidebar(); applyFilters();
}
void PresetLibraryPanel::refreshCurrentPreset() {
  const auto identity=proc_.currentPresetIdentity();
  if (identity!=current_) { refreshLibrary(); return; }
  const auto name=juce::String(proc_.presetName()); const bool dirty=proc_.dirty();
  if (name!=currentName_ || dirty!=dirty_) { currentName_=name; dirty_=dirty; repaint(footer_); list_->repaint(); }
}
void PresetLibraryPanel::rebuildSidebar() {
  collectionButtons_.clear(); tagButtons_.clear(); std::map<juce::String,int> collections; std::set<juce::String> tags;
  for (const auto& p:all_) { ++collections[collectionName(p)]; for (const auto& t:p.tags) if(!t.empty()) tags.insert(juce::String(t)); }
  for (const auto& c:collections) {
    auto b=std::make_unique<ShelfButton>(c.first,ShelfButton::Collection); b->subtitle=juce::String(c.second)+" presets"; b->artwork=&artwork_;
    b->setComponentID("preset.library.collection."+c.first); b->addKeyListener(this);
    b->onClick=[this,name=c.first]{ setCollection(collection_==name?juce::String():name); };
    sidebar_->addAndMakeVisible(*b); collectionButtons_.push_back(std::move(b));
  }
  for (const auto& t:tags) {
    auto b=std::make_unique<ShelfButton>(t,ShelfButton::Tag); b->setComponentID("preset.library.tag."+t); b->addKeyListener(this);
    b->onClick=[this,t]{ setTagSelected(t,tags_.count(t.toLowerCase())==0); };
    sidebar_->addAndMakeVisible(*b); tagButtons_.push_back(std::move(b));
  }
  resized();
}
bool PresetLibraryPanel::sourceMatches(const PresetInfo& p) const {
  switch(source_) {
    case Source::All:return true;
    case Source::Favorites:return p.favorite;
    case Source::Recent:return p.recentOrder>0;
    case Source::Factory:return p.factory;
    case Source::User:return !p.factory;
  }
  return true;
}
void PresetLibraryPanel::applyFilters() {
  visible_.clear(); juce::StringArray words; words.addTokens(search_->getText().trim().toLowerCase()," \t\r\n",""); words.removeEmptyStrings();
  for (const auto& p:all_) {
    if (!sourceMatches(p) || (collection_.isNotEmpty() && collectionName(p)!=collection_)) continue;
    bool match=true;
    for (const auto& tag:tags_) if(std::none_of(p.tags.begin(),p.tags.end(),[&](const std::string& t){return juce::String(t).equalsIgnoreCase(tag);})) {match=false;break;}
    if(!match) continue;
    juce::String hay=juce::String(p.name)+" "+collectionName(p)+" "+juce::String(p.description);
    for(const auto& tag:p.tags) hay+=" "+juce::String(tag);
    for(const auto& word:words) if(!hay.containsIgnoreCase(word)) {match=false;break;}
    if(match) visible_.push_back(p);
  }
  std::stable_sort(visible_.begin(),visible_.end(),[this](const PresetInfo& a,const PresetInfo& b) {
    if (sort_==Sort::Recent && a.recentOrder!=b.recentOrder) return a.recentOrder>b.recentOrder;
    const int compared=juce::String(a.name).compareIgnoreCase(juce::String(b.name));
    return compared?compared<0:presetIdentity(a)<presetIdentity(b);
  });
  int row=-1;
  for(int i=0;i<resultCount();++i) if(presetIdentity(visible_[size_t(i)])==selected_) {row=i;break;}
  if(row<0 && !visible_.empty()) row=0;
  selected_=row>=0?presetIdentity(visible_[size_t(row)]):std::string();
  rebuilding_=true; list_->updateContent(); list_->deselectAllRows(); if(row>=0) list_->selectRow(row); rebuilding_=false;
  updateSelection(); updateButtons(); repaint();
}
void PresetLibraryPanel::setSource(Source source) {
  source_=source; status_.clear();
  if(source==Source::Recent) { sort_=Sort::Recent; sortBox_.setSelectedId(2,juce::dontSendNotification); }
  applyFilters();
}
void PresetLibraryPanel::setSort(Sort sort) { sort_=sort; sortBox_.setSelectedId(sort==Sort::Name?1:2,juce::dontSendNotification); applyFilters(); }
void PresetLibraryPanel::setSearchText(const juce::String& textValue) { search_->setText(textValue,false); status_.clear(); applyFilters(); }
void PresetLibraryPanel::setTagSelected(const juce::String& tag,bool on) { const auto key=tag.trim().toLowerCase(); if(on && key.isNotEmpty()) tags_.insert(key); else tags_.erase(key); status_.clear(); applyFilters(); }
void PresetLibraryPanel::setCollection(const juce::String& name) { collection_=name; status_.clear(); applyFilters(); }
void PresetLibraryPanel::clearFilters() {
  source_=Source::All; collection_.clear(); tags_.clear(); search_->setText({},false); status_.clear(); applyFilters();
}
const PresetInfo* PresetLibraryPanel::selectedPreset() const {
  for(const auto& p:visible_) if(presetIdentity(p)==selected_) return &p;
  return nullptr;
}
bool PresetLibraryPanel::selectPreset(const std::string& identity) {
  for(int i=0;i<resultCount();++i) if(presetIdentity(visible_[size_t(i)])==identity) {
    selected_=identity; list_->selectRow(i); list_->scrollToEnsureRowIsOnscreen(i); updateSelection(); return true;
  }
  return false;
}
void PresetLibraryPanel::selectedRowsChanged(int row) {
  if(rebuilding_) return;
  selected_=row>=0 && row<resultCount()?presetIdentity(visible_[size_t(row)]):std::string(); updateSelection();
}
void PresetLibraryPanel::updateSelection() {
  const auto* p=selectedPreset(); load_->setEnabled(p!=nullptr); favorite_->setVisible(p!=nullptr);
  favorite_->setToggleState(p && p->favorite,juce::dontSendNotification);
  favorite_->setTitle(p && p->favorite?"Retirer des favoris":"Ajouter aux favoris");
  details_->arrange(std::max(1,detailViewport_.getWidth()-9)); details_->repaint(); list_->repaint();
}
void PresetLibraryPanel::updateButtons() {
  for(size_t i=0;i<sourceButtons_.size();++i) sourceButtons_[i]->setToggleState(int(source_)==int(i),juce::dontSendNotification);
  for(auto& b:collectionButtons_) b->setToggleState(b->getButtonText()==collection_,juce::dontSendNotification);
  for(auto& b:tagButtons_) b->setToggleState(tags_.count(b->getButtonText().toLowerCase())>0,juce::dontSendNotification);
  emptyReset_->setVisible(visible_.empty());
}
void PresetLibraryPanel::setStatus(const juce::String& message) { status_=message; repaint(footer_); }
bool PresetLibraryPanel::loadSelected() {
  const auto* p=selectedPreset(); if(!p) return false; const auto info=*p;
  if(!proc_.loadPreset(info)) { setStatus(juce::String(proc_.lastMessage())); return false; }
  refreshLibrary(); setStatus(u8("Chargé : ")+juce::String(info.name)); return true;
}
bool PresetLibraryPanel::toggleFavorite(const std::string& identity) {
  auto it=std::find_if(all_.begin(),all_.end(),[&](const PresetInfo& p){return presetIdentity(p)==identity;});
  if(it==all_.end()) return false;
  const bool on=!it->favorite;
  if(!proc_.setPresetFavorite(*it,on)) {setStatus(u8("Impossible de modifier ce favori."));return false;}
  refreshLibrary(); setStatus(on?u8("Ajouté aux favoris"):u8("Retiré des favoris")); return true;
}
bool PresetLibraryPanel::toggleSelectedFavorite() { return toggleFavorite(selected_); }
int PresetLibraryPanel::importFiles(const std::vector<std::string>& paths) {
  int imported=0; std::string first,firstError;
  for(const auto& path:paths) {
    PresetInfo info;
    if(proc_.importPreset(path,&info)) { if(first.empty()) first=presetIdentity(info); ++imported; }
    else if(firstError.empty()) firstError=proc_.lastMessage();
  }
  if(imported>0) { source_=Source::All; collection_.clear(); tags_.clear(); search_->setText({},false); selected_=first; }
  refreshLibrary();
  juce::String result=juce::String(imported)+u8(imported==1?" preset importé":" presets importés");
  if(imported<int(paths.size())) result+=" — "+juce::String(int(paths.size())-imported)+u8(" refusé(s) : ")+juce::String(firstError);
  setStatus(result); return imported;
}
void PresetLibraryPanel::chooseImport() {
  if(chooser_) return;
  chooser_=std::make_unique<juce::FileChooser>(u8("Importer des presets SUBDESTRUCKT"),juce::File(),"*.sdpreset");
  juce::Component::SafePointer<PresetLibraryPanel> safe(this);
  chooser_->launchAsync(juce::FileBrowserComponent::openMode|juce::FileBrowserComponent::canSelectFiles|juce::FileBrowserComponent::canSelectMultipleItems,
    [safe](const juce::FileChooser& chooser) {
      if(!safe) return;
      std::vector<std::string> files; for(const auto& f:chooser.getResults()) files.push_back(f.getFullPathName().toStdString());
      if(!files.empty()) safe->importFiles(files);
      juce::MessageManager::callAsync([safe]{if(safe) safe->chooser_.reset();});
    });
}
void PresetLibraryPanel::moveSelection(int delta) {
  if(visible_.empty()) return;
  int row=list_->getSelectedRow(); row=juce::jlimit(0,resultCount()-1,row<0?0:row+delta);
  list_->selectRow(row); list_->scrollToEnsureRowIsOnscreen(row);
}
bool PresetLibraryPanel::keyPressed(const juce::KeyPress& k) {
  if(k.getKeyCode()==juce::KeyPress::escapeKey) { if(onClose) onClose(); return true; }
  if(k.getKeyCode()==juce::KeyPress::returnKey) { loadSelected(); return true; }
  if(k.getKeyCode()==juce::KeyPress::upKey) { moveSelection(-1); return true; }
  if(k.getKeyCode()==juce::KeyPress::downKey) { moveSelection(1); return true; }
  return false;
}
bool PresetLibraryPanel::keyPressed(const juce::KeyPress& k,juce::Component*) {
  // Buttons keep their own Enter/Space activation; Escape remains global inside the library.
  if(k.getKeyCode()==juce::KeyPress::escapeKey) return keyPressed(k);
  return false;
}
void PresetLibraryPanel::returnKeyPressed(int) { loadSelected(); }
void PresetLibraryPanel::listBoxItemClicked(int row,const juce::MouseEvent& e) {
  if(row<0 || row>=resultCount() || e.mods.isPopupMenu()) return;
  const auto identity=presetIdentity(visible_[size_t(row)]);
  if(e.position.x<42) { toggleFavorite(identity); return; }
  selectPreset(identity);
}
void PresetLibraryPanel::listBoxItemDoubleClicked(int row,const juce::MouseEvent& e) {
  if(row<0 || row>=resultCount() || e.position.x<42 || e.mods.isPopupMenu()) return;
  selectPreset(presetIdentity(visible_[size_t(row)])); loadSelected();
}
juce::String PresetLibraryPanel::getNameForRow(int row) {
  if(row<0 || row>=resultCount()) return {};
  const auto& p=visible_[size_t(row)];
  return juce::String(p.name)+(p.favorite?u8(", favori"):juce::String())+(presetIdentity(p)==current_?u8(", chargé"):juce::String());
}
juce::String PresetLibraryPanel::getTooltipForRow(int row) {
  if(row<0 || row>=resultCount()) return {};
  return juce::String(visible_[size_t(row)].name)+u8(" — Double-clic ou Entrée pour charger. Étoile : favori.");
}
void PresetLibraryPanel::paintListBoxItem(int row,juce::Graphics& g,int w,int h,bool selected) {
  if(row<0 || row>=resultCount()) return;
  const auto& p=visible_[size_t(row)]; const bool loaded=presetIdentity(p)==current_; const bool stacked=w<550;
  auto r=Rect(0,0,float(w),float(h));
  if(selected) {
    g.setGradientFill({juce::Colour(0xff687f8c),r.getTopLeft(),juce::Colour(0xff506773),r.getBottomRight(),false}); g.fillRect(r);
    g.setColour(day::cyan); g.fillRect(0,1,4,h-2);
  }
  rule(g,r.reduced(3,0),float(h)-.5f,day::titanium.withAlpha(.45f));
  star(g,{12,float(h)*.5f-11,23,23},p.favorite,glassText);
  const float nameX=49, nameW=stacked?float(w)-65:std::max(175.f,float(w)*.46f-48);
  drawLibraryText(g,{nameX,stacked?4.f:0.f,nameW,stacked?27.f:float(h)},juce::String(p.name),compact_?15.5f:18.f,glassText,true);
  float x=stacked?nameX:nameX+nameW+12, y=stacked?33.f:(h-25.f)*.5f;
  const float right=float(w)-18;
  const float badgeW=loaded?83.f:0;
  for(const auto& tag:p.tags) {
    const auto s=juce::String(tag); const float width=chipWidth(s,12.5f);
    if(x+width>right-badgeW) break;
    chip(g,{x,y,width,23},s,true); x+=width+8;
  }
  if(loaded && x+badgeW<=right) chip(g,{x,y,75,23},u8("CHARGÉ"),true,true);
  else if(loaded) {
    const Rect b(float(w)-86,3,78,20); chip(g,b,u8("CHARGÉ"),true,true);
  }
}
void PresetLibraryPanel::resized() {
  if(!close_) return;
  compact_=getWidth()<1160 || getHeight()<650;
  frame_=getLocalBounds().reduced(6); header_=frame_.reduced(17,0).removeFromTop(compact_?60:68);
  footer_=frame_.reduced(20,0).removeFromBottom(34);
  auto head=header_.reduced(0,13); close_->setBounds(head.removeFromRight(34)); head.removeFromRight(14);
  import_->setBounds(head.removeFromRight(compact_?105:130)); head.removeFromRight(20);
  head.removeFromLeft(compact_?205:275); searchBox_=head; search_->setBounds(searchBox_);
  auto body=frame_.reduced(14,0).withTrimmedTop(header_.getHeight()+8).withTrimmedBottom(43);
  const int gap=10; const int leftW=juce::jlimit(190,290,juce::roundToInt(body.getWidth()*.21f));
  const int rightW=juce::jlimit(242,355,juce::roundToInt(body.getWidth()*.255f));
  left_=body.removeFromLeft(leftW); body.removeFromLeft(gap); right_=body.removeFromRight(rightW); body.removeFromRight(gap); centre_=body;
  sidebarViewport_.setBounds(left_.reduced(15,0).withTrimmedTop(43).withTrimmedBottom(43));
  sidebar_->arrange(std::max(1,sidebarViewport_.getWidth()-9));
  reset_->setBounds(left_.reduced(17,0).removeFromBottom(37).translated(0,-4));
  auto sort=centre_.reduced(16,0).removeFromTop(46).withTrimmedTop(9); sortBox_.setBounds(sort.removeFromRight(compact_?126:145));
  const int listTop=compact_?78:84;
  list_->setBounds(centre_.reduced(12,0).withTrimmedTop(listTop).withTrimmedBottom(43));
  list_->setRowHeight(compact_?58:66);
  detailViewport_.setBounds(right_.reduced(18,0).withTrimmedTop(46).withTrimmedBottom(compact_?83:96));
  details_->arrange(std::max(1,detailViewport_.getWidth()-9));
  auto load=right_.reduced(18,0).removeFromBottom(compact_?77:89); load_->setBounds(load.removeFromTop(compact_?45:53));
  emptyReset_->setBounds(centre_.withSizeKeepingCentre(std::min(210,centre_.getWidth()-35),37).translated(0,43));
}
void PresetLibraryPanel::paint(juce::Graphics& g) {
  g.fillAll(juce::Colour(0xffd0d8de)); plate(g,frame_.toFloat(),ceramic_.get());
  const float titleSize=compact_?17.f:21.f;
  marker(g,{float(header_.getX()+4),float(header_.getCentreY()-9),20,17},day::cyan);
  drawLibraryText(g,{float(header_.getX()+37),float(header_.getY()),compact_?163.f:235.f,float(header_.getHeight())},u8("BIBLIOTHÈQUE"),titleSize,ink,true);
  rule(g,header_.toFloat(),float(header_.getBottom()),day::titanium);
  plate(g,left_.toFloat(),ceramic_.get()); plate(g,right_.toFloat(),ceramic_.get()); glassFrame(g,centre_.toFloat());
  drawLibraryText(g,left_.toFloat().reduced(23,0).removeFromTop(39),"PARCOURIR",14,ink,true);
  rule(g,left_.toFloat().reduced(16,0),float(left_.getY()+37),day::titanium);
  marker(g,{float(right_.getX()+17),float(right_.getY()+14),14,12},day::cyan);
  drawLibraryText(g,right_.toFloat().withTrimmedLeft(40).removeFromTop(39),u8("SÉLECTION"),14,ink,true);
  rule(g,right_.toFloat().reduced(16,0),float(right_.getY()+37),day::titanium);
  marker(g,{float(centre_.getX()+19),float(centre_.getY()+18),14,12},day::violet);
  drawLibraryText(g,{float(centre_.getX()+43),float(centre_.getY()+7),float(std::max(70,centre_.getWidth()-220)),35},
       juce::String(resultCount())+(resultCount()==1?" PRESET":" PRESETS"),14,glassText,true);
  rule(g,centre_.toFloat().reduced(16,0),float(centre_.getY()+50),day::titanium.withAlpha(.65f));
  auto heading=centre_.toFloat().reduced(12,0).withTrimmedTop(52).withHeight(compact_?25.f:29.f);
  star(g,{heading.getX()+13,heading.getY()+6,17,17},false,glassText);
  drawLibraryText(g,heading.withTrimmedLeft(49).withWidth(150),"NOM",11.5f,glassText,true);
  if(list_->getWidth()>=550) drawLibraryText(g,heading.withTrimmedLeft(float(list_->getWidth())*.46f+13),"TAGS",11.5f,glassText,true);
  rule(g,centre_.toFloat().reduced(17,0),float(centre_.getBottom()-40),day::titanium.withAlpha(.55f));
  drawLibraryText(g,centre_.toFloat().reduced(20,0).removeFromBottom(37),compact_?u8("↑ ↓ Parcourir  ·  Entrée Charger  ·  Échap Fermer"):
       u8("↑ ↓  Parcourir     Entrée  Charger     Échap  Fermer"),compact_?10.3f:12.5f,glassText);
  if(visible_.empty()) {
    auto message=centre_.reduced(22).withSizeKeepingCentre(centre_.getWidth()-44,64).translated(0,-28);
    drawLibraryText(g,message.removeFromTop(30).toFloat(),"Aucun preset",17,glassText,true,juce::Justification::centred);
    drawLibraryText(g,message.toFloat(),u8("Modifier la recherche ou les filtres."),12,glassText.withAlpha(.8f),false,juce::Justification::centred);
  }
  drawLibraryText(g,right_.toFloat().reduced(18,0).removeFromBottom(compact_?29:31).translated(0,-8),
       u8("Double-clic dans la liste pour charger"),compact_?10.2f:11.5f,ink,false,juce::Justification::centred);
  rule(g,footer_.toFloat(),float(footer_.getY()),day::titanium);
  auto f=footer_.toFloat().reduced(2,0);
  const float statusWidth=status_.isEmpty()?0.f:std::min(f.getWidth()*.54f,620.f);
  const auto right=f.removeFromRight(statusWidth);
  drawLibraryText(g,f,u8("Son actuel :  ")+currentName_+(dirty_?" *":""),compact_?11.5f:13,ink);
  if(statusWidth>0) drawLibraryText(g,right,status_,11.5f,ink,false,juce::Justification::centredRight);
}

}  // namespace sbd::ui
