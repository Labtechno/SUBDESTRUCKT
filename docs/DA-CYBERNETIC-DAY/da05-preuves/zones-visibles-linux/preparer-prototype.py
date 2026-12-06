from pathlib import Path
r=Path('/tmp/da05-visible-pixels');r.mkdir(exist_ok=True)
s=Path('/workspace/SUBDESTRUCKT/ui/Components.cpp').read_text();a=s.index('  if (day::active(*this)) {',s.index('void Plate::paint('));b=s.index('\n  auto r = getLocalBounds()',a);old=s[a:b]
body=old[old.index('    day::painter().panel'):old.rindex('    return;')]
new='''  if (day::active(*this)) {
    const auto r = getLocalBounds().toFloat().reduced(1);
    const auto c = day::plateAccent(title_, accent_);
    const auto covered = day::coveredPlateRegions(*this);
    const auto draw = [&](juce::Graphics& g) {
BODY
    };
    auto* root=getTopLevelComponent();
    const auto origin=root->getLocalPoint(this,juce::Point<float>(0,0));
    const auto dx=root->getLocalPoint(this,juce::Point<float>(1,0))-origin;
    const auto dy=root->getLocalPoint(this,juce::Point<float>(0,1))-origin;
    const float scale=g.getInternalContext().getPhysicalPixelScaleFactor();
    if (covered.isEmpty() || dx.x<=0 || std::abs(dx.y)>0.0001f || std::abs(dy.x)>0.0001f || std::abs(dx.x-dy.y)>0.0001f) {
      juce::Graphics::ScopedSaveState restore(g);
      for(const auto& region:covered) g.excludeClipRegion(region);
      draw(g);return;
    }
    const auto fraction=[](float x) {const auto n=std::round(x);return std::abs(x-n)<0.0001f ? 0.0f : x-std::floor(x);};
    const float phaseX=fraction(origin.x*scale/dx.x), phaseY=fraction(origin.y*scale/dx.x);
    const auto toPixels=juce::AffineTransform::scale(scale).translated(phaseX,phaseY);
    const auto fromPixels=toPixels.inverted();
    juce::RectangleList<int> visible(g.getClipBounds().getIntersection(getLocalBounds()).toFloat().transformedBy(toPixels).getSmallestIntegerContainer());
    for (const auto& region : covered) {
      const auto pixel=region.toFloat().transformedBy(toPixels);
      const int left=int(std::ceil(pixel.getX())), top=int(std::ceil(pixel.getY()));
      const int right=int(std::floor(pixel.getRight())), bottom=int(std::floor(pixel.getBottom()));
      if(right>left && bottom>top) visible.subtract({left,top,right-left,bottom-top});
    }
    for (const auto& area : visible) {
      juce::Graphics::ScopedSaveState restore(g);
      g.addTransform(fromPixels);
      const bool nonempty=g.reduceClipRegion(area);
      g.addTransform(toPixels);
      if (nonempty) draw(g);
    }
    return;
  }'''.replace('BODY',body)
(r/'Components.cpp').write_text(s[:a]+new+s[b:])
