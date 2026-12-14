#include "test_assertions.h"
#include "../re/TENSOR/CompositionProbe.h"
#include <cstring>
#include <cstdio>
#include <initializer_list>
using namespace tensor;
static bool equal(const Pattern& a, const Pattern& b) {
    char x[encodedSize+1], y[encodedSize+1]; encodePattern(a,x); encodePattern(b,y);
    return std::memcmp(x,y,sizeof x)==0;
}
int main() {
    for(int length : {1,3,64}) for(int s=0;s<5;++s) {
        Pattern p; p.length=static_cast<std::uint8_t>(length);
        for(int i=0;i<64;++i){p.steps[i]=static_cast<std::uint8_t>(128+i);p.curves[0].original[i]=static_cast<std::uint16_t>(i*1000);p.curves[1].original[i]=static_cast<std::uint16_t>(65535-i*1000);p.articulation[i].probability=static_cast<std::uint8_t>(i);}
        Pattern q,again;auto scope=static_cast<CompositionScope>(s);
        assert(fixedCompositionProbe(p,scope,q));assert(fixedCompositionProbe(p,scope,again));assert(equal(q,again));assert(!equal(p,q));assert(q.length==p.length);
        char encoded[encodedSize+1];encodePattern(q,encoded);Pattern roundtrip;assert(decodePattern(encoded,encodedSize,roundtrip));assert(equal(q,roundtrip));
        for(int i=0;i<64;++i){
            assert(q.articulation[i].probability==p.articulation[i].probability);
            if(i>=length){Pattern restored=q;restored.steps[i]=p.steps[i];restored.articulation[i]=p.articulation[i];for(int c=0;c<2;++c)restored.curves[c].original[i]=p.curves[c].original[i];assert(equal(q,restored));}
            if(s!=0&&s!=1)assert((q.steps[i]&127)==(p.steps[i]&127));
            if(s!=0&&s!=2){assert((q.steps[i]&128)==(p.steps[i]&128));assert(q.articulation[i].level==p.articulation[i].level);assert(q.articulation[i].lengthPercent==p.articulation[i].lengthPercent);assert(q.articulation[i].tie==p.articulation[i].tie);}
            for(int c=0;c<2;++c){assert(q.curves[c].linear==p.curves[c].linear);if(s!=0&&s!=3+c)assert(q.curves[c].original[i]==p.curves[c].original[i]);}
        }
    }
    Pattern invalid,out;invalid.length=0;assert(!fixedCompositionProbe(invalid,CompositionScope::All,out));invalid.length=16;invalid.articulation[0].probability=101;assert(!fixedCompositionProbe(invalid,CompositionScope::All,out));
    std::puts("B8-A fixed candidate: 15 scope/length cases, bounds, exact codec and deterministic output PASS");return 0;
}
