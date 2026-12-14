#include "../re/TENSOR/PatternStroke.h"
#include "test_assertions.h"

#include <cstdio>
#include <string>

using namespace tensor;

static std::string encoded(const Pattern& pattern)
{
    char data[encodedSize+1]{};
    encodePattern(pattern,data);
    return data;
}

int main()
{
    Pattern initial;
    initial.length=38;
    for(int i=0;i<stepCount;++i) {
        initial.steps[i]=static_cast<std::uint8_t>(128|(55+i%12));
        initial.articulation[i]={67,46,i==35,79};
    }
    initial.steps[34]&=127;
    Pattern data=initial;
    PatternStroke stroke;
    stroke.beginRhythm(2,32,RhythmField::Rest,data,.5f,.5f);
    stroke.add(4.5f,.5f);
    stroke.add(1.5f,.5f);
    assert(stroke.apply(data));
    auto expected=initial;
    for(int i=32;i<37;++i) expected.steps[i]&=127;
    assert(encoded(data)==encoded(expected));
    assert(!stroke.apply(data));

    stroke.beginRhythm(2,32,RhythmField::Rest,data,.5f,.5f);
    stroke.add(1.5f,.5f);
    assert(stroke.apply(data));
    expected.steps[32]|=128;
    expected.steps[33]|=128;
    assert(encoded(data)==encoded(expected));

    data=initial;
    expected=initial;
    stroke.beginRhythm(2,32,RhythmField::Tie,data,.5f,.5f);
    stroke.add(8.5f,.5f);
    bool refused=false;
    assert(stroke.apply(data,&refused) && refused);
    for(int i : {32,36,37}) expected.articulation[i].tie=true;
    assert(encoded(data)==encoded(expected));

    // An existing Tie, including one currently dormant after a Rest, can be erased.
    data.steps[36]&=127;
    expected.steps[36]&=127;
    stroke.beginRhythm(2,32,RhythmField::Tie,data,3.5f,.5f);
    stroke.add(5.5f,.5f);
    stroke.add(3.5f,.5f);
    assert(stroke.apply(data));
    for(int i=35;i<=37;++i) expected.articulation[i].tie=false;
    assert(encoded(data)==encoded(expected));
    assert(!stroke.apply(data));

    stroke.beginRhythm(2,32,RhythmField::Tie,data,2.5f,.5f);
    refused=false;
    assert(!stroke.apply(data,&refused) && refused);
    assert(encoded(data)==encoded(expected));
    std::puts("BETA-03 PASS: constant REST/TIE brushes, reversal, channel isolation, eligibility and no-op");
}
