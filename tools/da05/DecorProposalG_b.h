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
    if (b.getWidth()<8 || b.getHeight()<8 || !g.clipRegionIntersects(b.getSmallestIntegerContainer())) return;
    Graphics::ScopedSaveState save(g); if(!g.reduceClipRegion(b.getSmallestIntegerContainer())) return;
    float len=vertical?b.getHeight():b.getWidth(), wid=vertical?b.getWidth():b.getHeight();
    if(len<45 || wid<8) return;
    auto pt=[&](float a,float c) { return vertical ? P{b.getX()+c,b.getY()+a} : P{b.getX()+a,b.getY()+c}; };
    // Cadre titane en retrait, contours et cavité satinée.
    Path frame; frame.startNewSubPath(pt(0,wid*.5f));frame.lineTo(pt(5,0));frame.lineTo(pt(len-5,0));frame.lineTo(pt(len,wid*.5f));frame.lineTo(pt(len-5,wid));frame.lineTo(pt(5,wid));frame.closeSubPath();
    fillMetal(g,frame,b);
    Path recess;recess.startNewSubPath(pt(4,wid*.5f));recess.lineTo(pt(7,2));recess.lineTo(pt(len-7,2));recess.lineTo(pt(len-4,wid*.5f));recess.lineTo(pt(len-7,wid-2));recess.lineTo(pt(7,wid-2));recess.closeSubPath();
    g.setColour(Colour(0xff566b76));g.fillPath(recess);stroke(g,recess,light.withAlpha(.55f),.7f);
    // Faisceau ondulant : double ombre et lumière, tressage suggéré par microsegments.
    const Colour cs[3]={Colour(0xff53aca8),Colour(0xffc97e48),Colour(0xff8e7bb3)};
    int n=wid>=15?3:2; const float gap=(wid-5)/(float)n;
    for(int k=0;k<n;++k) {
      float cy=2.5f+(k+.5f)*gap;float amp=std::min(wid*.13f,1.9f)*(k==1?-1.f:1.f);
      Path p;p.startNewSubPath(pt(7,cy));p.cubicTo(pt(len*.20f,cy),pt(len*.23f,cy+amp),pt(len*.38f,cy+amp));p.cubicTo(pt(len*.53f,cy+amp),pt(len*.59f,cy-amp),pt(len*.70f,cy-amp));p.cubicTo(pt(len*.80f,cy-amp),pt(len*.84f,cy),pt(len-7,cy));
      stroke(g,p,Colour(0xff3d5059),std::max(2.f,gap*.92f));stroke(g,p,cs[(k+scheme)%3],std::max(1.5f,gap*.69f));
      auto shine=p;shine.applyTransform(vertical?juce::AffineTransform::translation(-.55f,0):juce::AffineTransform::translation(0,-.55f));stroke(g,shine,Colour(0xffeff2ec).withAlpha(.62f),.65f);
    }
    for(float a : {8.f,len*.34f,len*.66f,len-8}) {
      Path p;p.startNewSubPath(pt(a-2.2f,1));p.lineTo(pt(a+2.2f,1));p.lineTo(pt(a+2.2f,wid-1));p.lineTo(pt(a-2.2f,wid-1));p.closeSubPath();fillMetal(g,p,p.getBounds());
      line(g,pt(a-.8f,2),pt(a-.8f,wid-2),light,.65f);
    }
}

// Motifs de micro-usinage dans les parties libres de la céramique, séparés de tout contrôle.
inline void ceramicEngineering(Graphics& g,R b,int seed) {
    if(b.getWidth()<100 || b.getHeight()<35 || !g.clipRegionIntersects(b.getSmallestIntegerContainer())) return;
    static const juce::Image surface=[] {
      auto fallback=juce::File::getCurrentWorkingDirectory().getChildFile("tools/da05/DecorDSurface.png").getFullPathName();
      return juce::ImageFileFormat::loadFrom(juce::File(juce::SystemStats::getEnvironmentVariable("SBD_DA05_DECOR_D_IMAGE",fallback)));
    }();
    if(!surface.isValid()) return;
    Graphics::ScopedSaveState save(g); if(!g.reduceClipRegion(b.getSmallestIntegerContainer())) return;
    g.setOpacity(.62f); g.setImageResamplingQuality(juce::Graphics::highResamplingQuality);
    // Le même matériau de céramique usinée est cadré pour la plaque, puis délimité par les masques de contenu.
    const float scale=std::max(b.getWidth()/surface.getWidth(), b.getHeight()/surface.getHeight());
    const float w=surface.getWidth()*scale, h=surface.getHeight()*scale;
    g.drawImageTransformed(surface,juce::AffineTransform::scale(scale).translated(b.getCentreX()-w*.5f,b.getCentreY()-h*.5f));
    juce::ignoreUnused(seed);
}

// Enseigne de châssis intégrée à la plaque : aucun texte, aucun voyant.
inline void chassisHeader(Graphics& g, R r) {
 if(r.getWidth()<100 || r.getHeight()<30) return;
 const float x=r.getX(), y=r.getY(), w=r.getWidth();
 Path p;p.startNewSubPath(x+9,y+3);p.lineTo(x+w-4,y+3);p.lineTo(x+w-4,y+23);p.lineTo(x+7,y+23);p.lineTo(x+7,y+9);p.closeSubPath();
 juce::ColourGradient grad(Colour(0xffaab9c5),x,y+3,Colour(0xff93a6b3),x,y+23,false);
 grad.addColour(.52,Colour(0xffb1c1cb));g.setGradientFill(grad);g.fillPath(p);
 line(g,{x+9,y+3.5f},{x+w-5,y+3.5f},light.withAlpha(.95f),.8f);
 line(g,{x+8,y+22.4f},{x+w-5,y+22.4f},Colour(0xff738693).withAlpha(.68f),.8f);
 // Griffes d'usinage immobiles en fin de sérigraphie, matière neutre et aucun symbole.
 for(float xx=x+w-25;xx<x+w-7;xx+=5.f) {
   line(g,{xx,y+7},{xx-4,y+19},Colour(0xff78909b).withAlpha(.65f),1.2f);
   line(g,{xx+1,y+7},{xx-3,y+19},light.withAlpha(.6f),.6f);
 }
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
    exposedBay(g,b,false,0);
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
