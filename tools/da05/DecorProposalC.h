#pragma once
// DA-05, étude décorative uniquement. Ce fichier n'est lié à aucune cible produit.
// Démo : chemins, traits et dégradés JUCE ; aucun bitmap externe ni composant interactif.
#include <juce_graphics/juce_graphics.h>
#include <algorithm>

namespace day::decor {
using juce::Colour;
using juce::Graphics;
using juce::Path;
using R = juce::Rectangle<float>;
using P = juce::Point<float>;
inline const Colour ink(0xff425362), middle(0xff8596a3), metal(0xffb2bfc8), light(0xffe4e9ed);

inline void stroke(Graphics& g, const Path& p, Colour c, float w) {
    g.setColour(c); g.strokePath(p, {w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded});
}
inline void line(Graphics& g, P a, P b, Colour c, float w=1.0f) {
    g.setColour(c); g.drawLine({a,b},w);
}
inline void fillMetal(Graphics& g, const Path& p, R b) {
    juce::ColourGradient f(light,b.getTopLeft(),middle,b.getBottomLeft(),false);
    f.addColour(0.55,metal); g.setGradientFill(f); g.fillPath(p);
    stroke(g,p,ink.withAlpha(0.68f),0.65f);
}

// Agrafe de maintien : dans les 5 px de la bordure, hors texte et hors contenu.
inline void corner(Graphics& g, R b, bool reverse) {
    auto tr=[&](float x,float y) -> P { return reverse ? P{b.getRight()-x,b.getBottom()-y} : P{b.getX()+x,b.getY()+y}; };
    Path p; p.startNewSubPath(tr(11,0.8f));
    for(auto v : {P{35,0.8f},P{40,3.8f},P{14,3.8f},P{3.8f,14},P{3.8f,40},P{0.8f,35},P{0.8f,11}})
        p.lineTo(tr(v.x,v.y));
    p.closeSubPath(); fillMetal(g,p,p.getBounds());
    line(g,tr(12,1.6f),tr(34,1.6f),light,0.75f);
    line(g,tr(1.6f,12),tr(1.6f,34),light,0.7f);
    line(g,tr(6.5f,6.5f),tr(10.5f,10.5f),ink.withAlpha(0.75f),1.05f);
    line(g,tr(8.5f,4.5f),tr(12.5f,8.5f),light,0.85f);
}
inline void railRib(Graphics& g, R b, bool right, float yc) {
    const float x=right?b.getRight():b.getX(), s=right?-1.f:1.f;
    auto pt=[&](float u,float y){return P{x+s*u,yc+y};};
    Path shape; shape.startNewSubPath(pt(0.7f,-15));
    for(auto v : {P{3.9f,-10},P{3.9f,10},P{0.7f,15},P{0.7f,-15}}) shape.lineTo(pt(v.x,v.y));
    shape.closeSubPath();fillMetal(g,shape,shape.getBounds());
    for(int i=-6;i<=6;i+=4) line(g,pt(1.2f,float(i)),pt(3.3f,float(i+1)),ink.withAlpha(0.65f),0.65f);
}
inline void frameHardware(Graphics& g, R b) {
    if(b.getWidth()<90 || b.getHeight()<65) return;
    corner(g,b,false);corner(g,b,true);
    // Contre-biseaux et rainures inscrits dans la bordure existante.
    for (bool rev : {false,true}) {
      auto p=[&](float x,float y) -> P {return rev?P{b.getRight()-x,b.getBottom()-y}:P{b.getX()+x,b.getY()+y};};
      line(g,p(14,4.2f),p(45,4.2f),ink.withAlpha(.60f),0.8f);
      line(g,p(4.2f,14),p(4.2f,45),ink.withAlpha(.60f),0.8f);
      for(float a : {19.f,23.f,27.f,31.f}) {
        line(g,p(a,0.9f),p(a+2.f,3.8f),ink.withAlpha(.8f),0.8f);
        line(g,p(.9f,a),p(3.8f,a+2.f),ink.withAlpha(.8f),0.8f);
      }
    }
    if(b.getHeight()>150) {railRib(g,b,false,b.getY()+b.getHeight()*0.63f);railRib(g,b,true,b.getY()+b.getHeight()*0.37f);}
}

// Passage étroit dans une jointure existante : 3 conducteurs gainés, pas de flèche ni de témoin.
// L'appelant fournit le rectangle de jointure calculé d'après les vraies plaques.
inline void cableRun(Graphics& g, R slot, bool vertical) {
    const float length=vertical?slot.getHeight():slot.getWidth(), width=vertical?slot.getWidth():slot.getHeight();
    if(length<50 || width<6) return;
    Graphics::ScopedSaveState save(g);if(!g.reduceClipRegion(slot.getSmallestIntegerContainer())) return;
    auto pt=[&](float along,float across)->P {return vertical?P{slot.getCentreX()+across,slot.getY()+along}:P{slot.getX()+along,slot.getCentreY()+across};};
    Path bed;bed.startNewSubPath(pt(2,0));bed.lineTo(pt(length-2,0));
    stroke(g,bed,ink.withAlpha(0.42f),width-.6f);stroke(g,bed,Colour(0xff8c9da9),width-1.8f);
    const float pitch=std::min(1.65f,(width-2.8f)/3.0f);
    for(int k=-1;k<=1;++k) {
        const float d=pitch*k;
        Path p;p.startNewSubPath(pt(3,d));p.lineTo(pt(length*0.32f,d));
        p.cubicTo(pt(length*.38f,d),pt(length*.38f,d+.35f),pt(length*.44f,d+.35f));
        p.lineTo(pt(length*.65f,d+.35f));
        p.cubicTo(pt(length*.72f,d+.35f),pt(length*.72f,d),pt(length*.78f,d));p.lineTo(pt(length-3,d));
        const Colour cable[3]={Colour(0xffd9894b),Colour(0xff57bbb5),Colour(0xffa38bcf)};
        stroke(g,p,cable[k+1],2.0f);
        Path reflection;reflection.startNewSubPath(pt(4,d-.20f));reflection.lineTo(pt(length-4,d-.20f));
        stroke(g,reflection,k==0?light.withAlpha(0.75f):metal.withAlpha(0.6f),0.40f);
    }
    // Bride de fermeture : le profil traverse la jointure et masque les bouts.
    for(float a : {5.0f,length*.27f,length*.50f,length*.73f,length-5.0f}) {
        Path cap;cap.startNewSubPath(pt(a-2.4f,-width*.45f));cap.lineTo(pt(a+2.4f,-width*.45f));
        cap.lineTo(pt(a+2.4f,width*.45f));cap.lineTo(pt(a-2.4f,width*.45f));cap.closeSubPath();
        fillMetal(g,cap,cap.getBounds());line(g,pt(a-1.2f,-width*.36f),pt(a-1.2f,width*.36f),light,0.65f);
    }
}

// Le matériau d'essai est stocké séparément et chargé une seule fois.
// La transformation conserve ses proportions et son alpha, sans création d'un contrôle.
inline void rasterDecor(Graphics& g, R b, bool vertical) {
    static const juce::Image texture=[] {
        const auto fallback=juce::File::getCurrentWorkingDirectory().getChildFile("tools/da05/DecorCTexture.png").getFullPathName();
        const auto path=juce::SystemStats::getEnvironmentVariable("SBD_DA05_DECOR_C_IMAGE",fallback);
        auto source=juce::ImageFileFormat::loadFrom(juce::File(path));
        return source.isValid()?source.getClippedImage({25,145,2120,450}):juce::Image{};
    }();
    if(!texture.isValid() || b.isEmpty()) return;
    g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    if(!vertical) {
        g.drawImage(texture,b,juce::RectanglePlacement::centred);
    } else {
        const float sc=std::min(b.getWidth()/texture.getHeight(),b.getHeight()/texture.getWidth());
        const float h=texture.getHeight()*sc,w=texture.getWidth()*sc;
        auto trans=juce::AffineTransform::scale(sc).rotated(juce::MathConstants<float>::halfPi)
            .translated(b.getCentreX()+h*.5f,b.getCentreY()-w*.5f);
        g.drawImageTransformed(texture,trans);
    }
}

// Élément de châssis exposé : métal anodisé, rainures, faisceau mécanique.
// La zone est déterminée par le parent après exclusion des commandes.
inline void exposedBay(Graphics& g, R b, bool vertical, int scheme=0) {
    if(b.getWidth()<8 || b.getHeight()<8 || !g.clipRegionIntersects(b.getSmallestIntegerContainer())) return;
    Graphics::ScopedSaveState save(g);
    if(!g.reduceClipRegion(b.getSmallestIntegerContainer())) return;
    const float len=vertical?b.getHeight():b.getWidth(), wid=vertical?b.getWidth():b.getHeight();
    if(len<36 || wid<8) return;
    auto pt=[&](float a,float c) {return vertical?P{b.getX()+c,b.getY()+a}:P{b.getX()+a,b.getY()+c};};
    auto quad=[&](float x,float y,float w,float h){return vertical?R{b.getX()+y,b.getY()+x,h,w}:R{b.getX()+x,b.getY()+y,w,h};};
    auto panel=quad(0,0,len,wid);
    // Endosser l'insert dans une armure chanfreinée, jamais un témoin lumineux.
    Path outer;outer.startNewSubPath(pt(0,wid*.24f));outer.lineTo(pt(5,0));
    outer.lineTo(pt(len-5,0));outer.lineTo(pt(len,wid*.24f));outer.lineTo(pt(len,wid*.76f));
    outer.lineTo(pt(len-5,wid));outer.lineTo(pt(5,wid));outer.lineTo(pt(0,wid*.76f));outer.closeSubPath();
    fillMetal(g,outer,panel);
    auto cavity=quad(3,2.4f,len-6,wid-4.8f);
    juce::ColourGradient cut(Colour(0xff485c68),cavity.getTopLeft(),Colour(0xff718794),cavity.getBottomRight(),false);
    g.setGradientFill(cut);g.fillRoundedRectangle(cavity,2.0f);
    g.setColour(Colour(0xff344a57));g.drawRoundedRectangle(cavity,2,.8f);
    // Conducteurs satinés : volumes séparés, courbure et double reflet.
    const int n=wid>=15?3:2;
    const float pitch=(wid-7)/(float)n;
    const Colour colours[4]={Colour(0xff59bcb7),Colour(0xffd98f50),Colour(0xff9a82c6),Colour(0xffbdcad0)};
    for(int k=0;k<n;++k) {
      float c=3.5f+(k+.5f)*pitch;
      const float bend=k==1?1.5f:-1.0f;
      Path lead;lead.startNewSubPath(pt(4,c));
      lead.lineTo(pt(len*.20f,c));
      lead.cubicTo(pt(len*.29f,c),pt(len*.28f,c+bend),pt(len*.38f,c+bend));
      lead.lineTo(pt(len*.62f,c+bend));
      lead.cubicTo(pt(len*.72f,c+bend),pt(len*.72f,c),pt(len*.81f,c));
      lead.lineTo(pt(len-4,c));
      stroke(g,lead,Colour(0xff334752),std::max(2.2f,pitch*.96f));
      stroke(g,lead,colours[(k+scheme)%4],std::max(1.7f,pitch*.68f));
      auto shine=lead;shine.applyTransform(vertical?juce::AffineTransform::translation(-.65f,0):juce::AffineTransform::translation(0,-.65f));
      stroke(g,shine,Colour(0xffe6eef0).withAlpha(.68f),.65f);
    }
    for(float a : {6.f,len*.23f,len*.77f,len-6}) {
      auto br=quad(a-2.6f,1.3f,5.2f,wid-2.6f);Path p;p.addRoundedRectangle(br,1);
      fillMetal(g,p,br);line(g,pt(a-1.6f,2),pt(a-1.6f,wid-2),light.withAlpha(.85f),.7f);
      line(g,pt(a+1.6f,2),pt(a+1.6f,wid-2),ink.withAlpha(.8f),.65f);
    }
    if(vertical && wid>=18 && len>=65) rasterDecor(g,b,true);
    // Gravure mécanique périphérique.
    line(g,pt(8,1),pt(len-8,1),light.withAlpha(.75f),.7f);
    line(g,pt(8,wid-1),pt(len-8,wid-1),ink.withAlpha(.7f),.65f);
}

// Nervures usinées en retrait : pas de voyants, ni marque fonctionnelle.
inline void machinedArmor(Graphics& g, R area) {
    if(area.getWidth()<55 || area.getHeight()<11) return;
    Graphics::ScopedSaveState save(g);if(!g.reduceClipRegion(area.getSmallestIntegerContainer())) return;
    const float x=area.getX(), y=area.getY(), w=area.getWidth(), h=area.getHeight();
    juce::Path shell;shell.startNewSubPath(x+9,y);shell.lineTo(x+w-9,y);shell.lineTo(x+w,y+h*.5f);
    shell.lineTo(x+w-9,y+h);shell.lineTo(x+9,y+h);shell.lineTo(x,y+h*.5f);shell.closeSubPath();
    fillMetal(g,shell,area);
    juce::Path groove;groove.startNewSubPath(x+7,y+h*.5f);groove.lineTo(x+w-7,y+h*.5f);
    stroke(g,groove,Colour(0xff596e7a),std::min(5.f,h*.38f));
    stroke(g,groove,Colour(0xffb2c2c9),std::min(2.f,h*.17f));
    for(float a=x+14;a<x+w-10;a+=10.f) {
      line(g,{a,y+2},{a+5,y+h-2},Colour(0xff627580).withAlpha(.8f),.8f);
      line(g,{a+1,y+2},{a+6,y+h-2},light.withAlpha(.85f),.5f);
    }
}

inline void verticalJoint(Graphics& g, R left, R right, float y, float length) {
    cableRun(g,{left.getRight(),y,right.getX()-left.getRight(),length},true);
}
inline void horizontalJoint(Graphics& g,R upper,R lower,float x,float length) {
    cableRun(g,{x,upper.getBottom(),length,lower.getY()-upper.getBottom()},false);
}

// La gaine plus visible est dans la partie libre de la rangée de navigation.
// Le rectangle libre est calculé d'après les composants réellement visibles, jamais une position fixe.
inline void barHatch(Graphics& g, R free) {
    if(free.getWidth()<132 || free.getHeight()<19) return;
    auto b=free.withSizeKeepingCentre(std::min(360.0f,free.getWidth()-8),std::min(26.0f,free.getHeight()-2));
    if(!g.clipRegionIntersects(b.getSmallestIntegerContainer())) return;
    rasterDecor(g,b,false);
    return;
    const auto x=b.getX(), y=b.getY(), r=b.getRight(), z=b.getBottom(), cy=b.getCentreY();
    auto shape=[&](R a) {
        const float q=std::min(11.f,a.getWidth()*.12f);Path p;
        p.startNewSubPath(a.getX()+q,a.getY());p.lineTo(a.getRight()-q,a.getY());p.lineTo(a.getRight(),a.getCentreY());
        p.lineTo(a.getRight()-q,a.getBottom());p.lineTo(a.getX()+q,a.getBottom());p.lineTo(a.getX(),a.getCentreY());p.closeSubPath();return p;
    };
    auto rim=shape(b);fillMetal(g,rim,b);
    auto hollow=b.reduced(3.0f,3.0f);auto inset=shape(hollow);
    juce::ColourGradient fill(Colour(0xff627583),hollow.getTopLeft(),Colour(0xff9cabb5),hollow.getBottomLeft(),false);
    g.setGradientFill(fill);g.fillPath(inset);stroke(g,inset,ink.withAlpha(0.8f),0.7f);
    {
        Graphics::ScopedSaveState save(g);g.reduceClipRegion(inset);
        const float span=r-x-26;
        // Gaine principale dédoublée ; épaisseur, bord d'ombre, reflet sur la même courbe.
        for(int k=0;k<4;++k) {
            const float gain=(float(k)-1.5f)*4.2f;
            Path p;p.startNewSubPath(x+9,cy+gain);p.lineTo(x+23,cy+gain);
            p.cubicTo(x+38,cy+gain,x+39,cy+gain-2,x+56,cy+gain-2);
            p.lineTo(x+13+span*.52f,cy+gain-2);
            p.cubicTo(x+13+span*.61f,cy+gain-2,x+13+span*.60f,cy+gain+1,x+13+span*.72f,cy+gain+1);
            p.lineTo(r-14,cy+gain+1);p.lineTo(r-5,cy+gain+1);
            const Colour wire[4]={Colour(0xffdb9358),Colour(0xff71c8c3),Colour(0xff9a86ce),Colour(0xff94a9b4)};
            stroke(g,p,Colour(0xff314450),4.6f);stroke(g,p,wire[k],3.2f);
            auto reflection=p;reflection.applyTransform(juce::AffineTransform::translation(0,-.6f));
            stroke(g,reflection,k==1?light.withAlpha(0.9f):metal.withAlpha(.8f),0.65f);
        }
        for(float a : {x+18,x+13+span*.25f,x+13+span*.50f,x+13+span*.75f,r-18}) {
            R bracket(a-3.0f,y+3.0f,6,z-y-6);Path p;p.addRoundedRectangle(bracket,1);
            fillMetal(g,p,bracket);
            line(g,{a-1.4f,bracket.getY()+1},{a-1.4f,bracket.getBottom()-1},light,0.75f);
            line(g,{a+1.4f,bracket.getY()+1},{a+1.4f,bracket.getBottom()-1},ink.withAlpha(.7f),0.55f);
        }
    }
    // Découpes rivetées intégrées au métal, non cliquables et sans texte.
    line(g,{x+13,y+1.2f},{r-13,y+1.2f},light,0.8f);
    line(g,{x+13,z-1.2f},{r-13,z-1.2f},ink.withAlpha(.5f),0.75f);
}
} // namespace day::decor
