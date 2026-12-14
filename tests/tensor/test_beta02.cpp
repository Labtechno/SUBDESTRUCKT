#include "../re/TENSOR/PatternStroke.h"
#include "test_assertions.h"

#include <cstdio>
#include <string>

using namespace tensor;

static std::string encoded(const Pattern& pattern)
{
    char data[encodedSize + 1]{};
    encodePattern(pattern,data);
    return data;
}

int main()
{
    Pattern source;
    source.length=47;
    for(int i=0;i<stepCount;++i) {
        source.steps[i]=static_cast<std::uint8_t>((i%3 ? 128 : 0) | (48+i%24));
        source.articulation[i]={63,48,i%7==0,50};
        source.curves[0].original[i]=static_cast<std::uint16_t>(i*900);
        source.curves[1].original[i]=static_cast<std::uint16_t>(60000-i*900);
    }
    const auto before=encoded(source);
    const GateField fields[]{GateField::Level,GateField::Length,GateField::Probability};
    const int lows[]{1,1,0}, highs[]{127,99,100};
    const int offsets[]{646,648,902}, widths[]{4,4,2};
    for(int field=0;field<3;++field) {
        PatternStroke stroke;
        stroke.beginGate(2,32,fields[field],.5f,0);
        stroke.add(31.5f,.96f);
        stroke.add(31.5f,1.3f); // Clipping includes the exact bottom value.
        auto data=source;
        assert(stroke.apply(data));
        const auto after=encoded(data);
        auto expected=before;
        for(int col=0;col<32;++col) {
            const int i=col+32;
            const float height=col==31 ? 1.f : .96f*col/31;
            int value=lows[field]+int((1-height)*(highs[field]-lows[field])+.5f);
            if(field==1 && source.articulation[i].tie) value|=128;
            char hex[3];
            std::snprintf(hex,sizeof(hex),"%02X",unsigned(value));
            expected.replace(offsets[field]+widths[field]*i,2,hex);
        }
        assert(after==expected);
        assert(!stroke.apply(data));

        stroke.add(31.5f,.95f);
        stroke.add(9.5f,.1f); // A reverse segment revisits prior columns.
        stroke.add(9.5f,.75f);
        assert(stroke.apply(data));
        const int focusValue=lows[field]+int(.25f*(highs[field]-lows[field])+.5f);
        assert(stroke.focus==41 && stroke.memory==2);
        assert(gateValue(data.articulation[41],fields[field])==focusValue);
        const auto reversed=encoded(data);
        for(std::size_t i=0;i<reversed.size();++i) {
            if(reversed[i]==after[i]) continue;
            assert(i>=std::size_t(offsets[field]+widths[field]*41));
            assert(i<std::size_t(offsets[field]+widths[field]*64));
            assert((i-offsets[field])%widths[field]<2);
        }
    }
    std::puts("BETA-02 Gate PASS: exact encoded fields, bounds, interpolation, reversal, second page, no-op");
}
