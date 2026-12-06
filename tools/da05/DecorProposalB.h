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
        stroke(g,p,k==0?Colour(0xff596c7a):Colour(0xff4d606d),1.75f);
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
            stroke(g,p,ink,3.8f);stroke(g,p,k==1||k==2?Colour(0xffa9b7c0):Colour(0xff677b89),2.8f);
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
