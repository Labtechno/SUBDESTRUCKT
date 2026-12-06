from pathlib import Path
import argparse
p=argparse.ArgumentParser();p.add_argument('export');a=p.parse_args();root=Path(a.export).resolve()
assert not (root/'.git').exists()
cpp=root/'ui/day/CeramicPainters.cpp';hdr=root/'ui/day/CeramicPainters.h';bench=root/'tests/perf/Gc01Bench.cpp'
s=cpp.read_text();h=hdr.read_text();b=bench.read_text()
# Run before diagnose_render.py: preserve the existing painter as the reference.
start=s.index('void Paint::panel(');end=s.index('\nvoid Paint::value(',start)
ref=s[start:end].replace('Paint::panel(', 'Paint::panelReference(',1)
# Reference in a separate translation unit avoids the instrumentation anchor.
(root/'ui/day/GrainReference.cpp').write_text(s[:start]+ref+'\n}\n')
h=h.replace('    void panel(Graphics&, Rect, const String&, Colour) const;', '    void panel(Graphics&, Rect, const String&, Colour) const;\n    void panelReference(Graphics&, Rect, const String&, Colour) const;')
# Full prefix repeats earlier Paint methods; keep just the namespace helpers for this TU.
pre=s[:s.index('Paint::Paint(')]
(root/'ui/day/GrainReference.cpp').write_text(pre+ref+'\n}\n')
code=r'''
  if (std::getenv("SBD_DA05_GRAIN_COMPARE") != nullptr) {
    unsigned long long pixels=0, changed=0;
    int maximum=0, cases=0;
    const auto& paint=day::painter();
    for (float scale : {0.75f,1.0f,1.25f,1.5f,1.875f,2.0f,2.5f,3.0f})
      for (float offset : {0.0f,0.25f,0.5f,0.75f})
        for (int width : {180,640,1040}) {
          const int height=width/2;
          const auto render=[&](bool reference) {
            juce::Image image(juce::Image::ARGB,juce::roundToInt((width+32)*scale),juce::roundToInt((height+32)*scale),true,benchImageType());
            {
              juce::Graphics g(image);
              g.fillAll(juce::Colour(0xffcbd3d9));
              g.addTransform(juce::AffineTransform::translation(offset,offset).scaled(scale));
              juce::Rectangle<float> box(16+offset,16+offset,float(width),float(height));
              if (reference) paint.panelReference(g,box,"TEST",day::cyan);
              else paint.panel(g,box,"TEST",day::cyan);
            }
            return image;
          };
          auto before=render(true),after=render(false);
          juce::Image::BitmapData x(before,juce::Image::BitmapData::readOnly),y(after,juce::Image::BitmapData::readOnly);
          unsigned long long different=0;int maxDiff=0;
          for (int row=0;row<x.height;++row) for(int col=0;col<x.width;++col) {
            const auto one=x.getPixelColour(col,row),two=y.getPixelColour(col,row);
            const int d=std::max({std::abs(int(one.getRed())-int(two.getRed())),std::abs(int(one.getGreen())-int(two.getGreen())),std::abs(int(one.getBlue())-int(two.getBlue())),std::abs(int(one.getAlpha())-int(two.getAlpha()))});
            maxDiff=std::max(maxDiff,d);different+=d!=0;
          }
          pixels+=static_cast<unsigned long long>(x.width)*x.height;changed+=different;maximum=std::max(maximum,maxDiff);++cases;
          std::printf("DA05-GRAIN scale=%.3f offset=%.2f width=%d max=%d changed=%llu\n",scale,offset,width,maxDiff,different);
        }
    std::printf("DA05-GRAIN TOTAL cases=%d pixels=%llu changed=%llu max=%d\n",cases,pixels,changed,maximum);
    return 0;
  }
'''
anchor='  const double memBefore = rssMiB();';assert b.count(anchor)==1
b=b.replace(anchor,anchor+code)
bench.write_text(b);hdr.write_text(h)
# Caller adds GrainReference.cpp to the target, then applies diagnose_render.py.
