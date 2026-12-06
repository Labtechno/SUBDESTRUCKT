#!/usr/bin/env python3
"""Instrument an exported tree for a NON-DELIVERABLE static-background study.

The temporary process-wide map intentionally does not qualify cache lifetime,
multiple editors or a native memory budget. Never integrate this map into product.
Run this BEFORE diagnose_render.py, which supplies the da05Skip helper.
"""
from pathlib import Path
import argparse


def instrument(root):
    root = Path(root).resolve()
    if (root / '.git').exists() or root == Path(__file__).resolve().parents[2]:
        raise ValueError('An isolated exported tree is required')
    s=(root/'ui/Components.cpp').read_text()
    if '// DA-05: bounded native plate partition at unit zoom.' in s:
        raise ValueError('Historical cache study: use the source revision recorded in its report, before plate partition integration')
    a=s.index('  if (day::active(*this)) {',s.index('void Plate::paint('));b=s.index('\n  auto r = getLocalBounds()',a)
    old=s[a:b]
    body=old[old.index('    day::painter().panel'):old.rindex('    return;')]
    new=r'''  if (day::active(*this)) {
        const auto r = getLocalBounds().toFloat().reduced(1);
        const auto c = day::plateAccent(title_, accent_);
        juce::Graphics::ScopedSaveState restore(g);
        for (const auto& covered : day::coveredPlateRegions(*this)) g.excludeClipRegion(covered);
        const auto draw = [&](juce::Graphics& g) {
    BODY
        };
        if (!da05Skip("background") && !da05Skip("background-rgb")) {draw(g);return;}
        struct Entry { juce::WeakReference<juce::Component> owner; juce::String key; juce::Image image; };
        // PROTOTYPE ONLY: lifetime is not suitable for product integration.
        static std::map<Plate*,Entry> cache;
        for (auto it=cache.begin();it!=cache.end();) {
          auto* owner=it->second.owner.get();
          bool visible=owner!=nullptr;
          for(auto* node=owner;node;node=node->getParentComponent()) visible=visible&&node->isVisible();
          if(!visible) it=cache.erase(it);else ++it;
        }
        auto* root=getTopLevelComponent();
        const auto origin=root->getLocalPoint(this,juce::Point<float>(0,0));
        const auto dx=root->getLocalPoint(this,juce::Point<float>(1,0))-origin;
        const auto dy=root->getLocalPoint(this,juce::Point<float>(0,1))-origin;
        const float scale=g.getInternalContext().getPhysicalPixelScaleFactor();
        if (dx.x<=0 || std::abs(dx.y)>0.0001f || std::abs(dy.x)>0.0001f || std::abs(dx.x-dy.y)>0.0001f) {draw(g);return;}
        const auto fraction=[](float x) {const auto n=std::round(x);return std::abs(x-n)<0.0001f ? 0.0f : x-std::floor(x);};
        const float phaseX=fraction(origin.x*scale/dx.x), phaseY=fraction(origin.y*scale/dx.x);
        juce::String key=getLocalBounds().toString()+"|"+title_+"|"+note_+"|"+juce::String(c.getARGB())+"|"+juce::String(int(active_))
          +"|"+juce::String(scale,6)+"|"+juce::String(phaseX,6)+"|"+juce::String(phaseY,6)+"|"+content().toString();
        for(auto* child:getChildren()) key+="|"+child->getBounds().toString()+juce::String(int(child->isVisible()));
        if(auto* editor=findParentComponentOfClass<juce::AudioProcessorEditor>())
          for(auto* child:editor->getChildren()) if(dynamic_cast<juce::ResizableCornerComponent*>(child))
            key+="|"+getLocalArea(child,child->getLocalBounds()).toString()+juce::String(int(child->isVisible()));
        for(const auto& region:day::coveredPlateRegions(*this)) key+="|opaque:"+region.toString();
        auto& entry=cache[this];
        if(entry.key!=key || !entry.image.isValid()) {
          auto imageType=g.getInternalContext().getPreferredImageTypeForTemporaryImages();
          entry.image=juce::Image(da05Skip("background-rgb") ? juce::Image::RGB : juce::Image::ARGB,std::max(1,int(std::ceil(getWidth()*scale+phaseX))),std::max(1,int(std::ceil(getHeight()*scale+phaseY))),true,*imageType);
          juce::Graphics buffer(entry.image);
          buffer.addTransform(juce::AffineTransform::scale(scale).translated(phaseX,phaseY));
          buffer.reduceClipRegion(getLocalBounds());
          for(const auto& covered:day::coveredPlateRegions(*this)) buffer.excludeClipRegion(covered);
          draw(buffer);
          entry.owner=this;entry.key=key;
        }
        juce::RectangleList<int> opaque;
        opaque.add(getLocalBounds().reduced(6,18));
        opaque.add(getLocalBounds().reduced(18,6));
        opaque.add(getLocalBounds().reduced(7).withTrimmedTop(29).withTrimmedBottom(5));
        // Le coin biseauté et son agrafe sont toujours dessinés directement.
        opaque.subtract(juce::Rectangle<int>(getWidth()-18,getHeight()-18,18,18));
        {
          juce::Graphics::ScopedSaveState edge(g);
          for(const auto& region:opaque) g.excludeClipRegion(region);
          if(!g.isClipEmpty()) draw(g);
        }
        if(g.reduceClipRegion(opaque)) {
          g.setOpacity(1.0f);
          g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
          g.drawImageTransformed(entry.image,juce::AffineTransform::scale(1.0f/scale).translated(-phaseX/scale,-phaseY/scale));
        }
        return;
      }'''.replace('BODY',body)
    s='#include <map>\n'+s[:a]+new+s[b:]
    (root/'ui/Components.cpp').write_text(s)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exported_tree', type=Path)
    instrument(parser.parse_args().exported_tree)
