#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

static MutationSettings enabled(int probability = 100)
{
    MutationSettings settings;
    settings.enabled = true;
    settings.probability = probability;
    return settings;
}
static void scalesAndBounds()
{
    // Independently frozen pitch-class masks, not reconstructed from production intervals.
    const unsigned masks[]{0xAB5,0x6AD,0x5AB,0xAD5,0x6B5,0x5AD,0x56B,
        0x295,0x4A9,0x4E9,0x9AD,0xAAD,0x555,0x6DB,0xB6D};
    static_assert(scaleCount == 15, "Authoritative inventory has fifteen scales");
    auto settings = enabled();
    for (int s = 0; s < scaleCount; ++s) {
        unsigned mask = 0;
        const auto& scale = scales[s];
        for (int i = 0; i < scale.count; ++i) {
            assert(scale.intervals[i] >= 0 && scale.intervals[i] < 12);
            assert(i == 0 || scale.intervals[i] > scale.intervals[i-1]);
            mask |= 1u << scale.intervals[i];
        }
        assert(mask == masks[s]);
        settings.scale = static_cast<ScaleId>(s);
        for (int root = 0; root < 12; ++root) {
            settings.root = root;
            for (int note = 0; note < 128; ++note) {
                int closest = 0, distance = 1000;
                for (int n = -24; n < 152; ++n) {
                    const int pc = (n - root + 240) % 12;
                    if (!(mask & (1u << pc))) continue;
                    const int gap = std::abs(n - note);
                    if (gap < distance) { closest = n; distance = gap; }
                }
                const int degree = nearestDegree(note, settings);
                assert(degreeNote(degree, settings) == closest);
                for (int d = -12; d <= 12; ++d) {
                    const int mutated = transposeDegree(note, d, settings);
                    assert(mask & (1u << ((mutated - root + 240) % 12)));
                    assert(transposeDegree(note, d + scale.count, settings) == mutated + 12);
                }
                settings.range = 12;
                const auto candidates = mutationCandidates(&note, 1, settings);
                for (int i = 0; i < candidates.count; ++i) {
                    assert(candidates.offsets[i] != 0);
                    const int result = transposeDegree(note, candidates.offsets[i], settings);
                    assert(result >= 0 && result <= 127);
                }
            }
        }
    }
    settings = enabled();
    assert(transposeDegree(60, 2, settings) == 64);
    assert(transposeDegree(61, 1, settings) == 62); // C# anchors to C, not D.
    assert(transposeDegree(63, -1, settings) == 60); // D# anchors to D.
    const int extremes[]{0,127};
    assert(mutationCandidates(extremes, 2, settings).count == 0);
}

static void fixedVectorsAndDistribution()
{
    const int original[]{60,64};
    const int expected100[]{62,57,62,59,62,57,57,59,62,62,62,62,57,57,59,64,
        57,62,64,64,64,59,59,62,62,59,62,62,62,62,62,62};
    const int expected37[]{60,57,60,62,60,59,59,60,60,60,60,60,57,57,59,60,
        59,60,60,60,60,60,60,60,60,59,60,60,60,60,60,60};
    const std::uint32_t words[]{0xa600978e,0x06ab1d87,0xbb970f30,0x3554b71a,
        0xb5755c2d,0x19002715,0x2067ba44,0x7a9e9122};
    for (int probability : {37,100}) {
        RandomDomains rng;
        const auto settings = enabled(probability);
        for (int i = 0; i < 32; ++i) {
            const auto choice = selectMutation(original,2,settings,rng);
            if (i < 8) assert(choice.word == words[i]);
            const int note = choice.selected ? transposeDegree(60,choice.displacement,settings) : 60;
            assert(note == (probability == 100 ? expected100[i] : expected37[i]));
        }
        assert(rng.count(RandomDomain::Pitch) == 32);
        assert(rng.state(RandomDomain::Pitch) == UINT64_C(0x541f45cddb740345));
        for (auto domain : {RandomDomain::Gate,RandomDomain::CurveA,RandomDomain::CurveB,RandomDomain::Composition})
            assert(rng.count(domain) == 0);
    }
    const auto candidates = mutationCandidates(original,2,enabled());
    assert(candidates.count == 4 && candidates.total == 6144);
    const int offsets[]{-2,-1,1,2};
    const unsigned weights[]{1024,2048,2048,1024};
    for (int i=0;i<4;++i) assert(candidates.offsets[i]==offsets[i] && candidates.weights[i]==weights[i]);
    for (int probability : {37,100}) {
        RandomDomains rng(123456789);
        int counts[4]{}, accepted=0;
        for (int i=0;i<1000000;++i) {
            auto choice=selectMutation(original,2,enabled(probability),rng);
            if (!choice.selected) continue;
            ++accepted;
            for(int d=0;d<4;++d) if(choice.displacement==offsets[d]) ++counts[d];
        }
        assert(std::abs(accepted-probability*10000)<3000);
        for(int d=0;d<4;++d) assert(std::abs(counts[d]-accepted*weights[d]/6144.0)<2500);
        std::printf("Near %d%%: accepted=%d offsets[-2,-1,+1,+2]=%d,%d,%d,%d\n",
            probability,accepted,counts[0],counts[1],counts[2],counts[3]);
    }
}

static void noConsumption()
{
    const int note[]{61};
    RandomDomains rng;
    auto settings=enabled();
    settings.enabled=false;
    assert(!selectMutation(note,1,settings,rng).selected);
    settings=enabled(0);
    assert(!selectMutation(note,1,settings,rng).selected);
    settings=enabled();settings.range=0;
    assert(!selectMutation(note,1,settings,rng).selected);
    const int extremes[]{0,127};
    assert(!selectMutation(extremes,2,enabled(),rng).selected);
    assert(rng.count(RandomDomain::Pitch)==0);
    for(int gate : {0,50,100}) {
        Sequencer s(48000); s.setMutation(enabled());
        s.patterns[0].length=1;
        s.patterns[0].steps[0]=188;
        s.patterns[0].articulation[0].probability=static_cast<unsigned char>(gate);
        auto out=s.render(Transport{},true,false);
        assert(s.random().count(RandomDomain::Pitch)==(gate==100?1:0)); // Seed1 rejects Gate50.
        if(gate!=100) assert(out.pitch==0 && out.gate==0);
        if(gate!=100) assert(!s.pitchObservation().choice.selected && !s.pitchObservation().applied);
    }
    Sequencer rest(48000);rest.setMutation(enabled());
    rest.render(Transport{},true,false);
    for(int i=0;i<1000;++i) rest.render(Transport{},false,false);
    assert(rest.random().count(RandomDomain::Pitch)==0);
}

static Output visit(Sequencer& s,const Transport& t)
{
    const int old=s.step;
    double phase=s.stepFraction();
    for(int i=0;i<2000000;++i) {
        auto out=s.render(t,false,false);
        if(s.step!=old || s.stepFraction()<phase) return out;
        phase=s.stepFraction();
    }
    assert(false);return {};
}
static void tied(Sequencer& s,int a=60,int b=64,bool cyclic=true)
{
    auto& p=s.patterns[0];p.length=2;
    p.steps[0]=static_cast<unsigned char>(128+a);p.steps[1]=static_cast<unsigned char>(128+b);
    p.articulation[0].tie=true;p.articulation[1].tie=cyclic;
}
static int midi(Output out) { return static_cast<int>(std::lround(out.pitch*127)); }

static void phrasesAndCycles()
{
    Transport t;
    for(double rate : {44100,48000,96000}) {
        Sequencer s(rate);s.setMutation(enabled());tied(s,60,64,false);
        auto out=s.render(t,true,false);assert(midi(out)==62);
        auto params=enabled(0);params.root=5;params.scale=ScaleId::MinorBlues;params.range=12;
        s.setMutation(params);s.patterns[0].steps[1]=128+100;
        out=visit(s,t);assert(midi(out)==65 && out.gate==100/127.0);
        const auto obs=s.pitchObservation();
        assert(obs.recorded==100 && obs.snapshot==64 && obs.computed==65 && obs.emitted==65);
        assert(s.random().count(RandomDomain::Pitch)==1);
        out=visit(s,t);assert(midi(out)==60); // New phrase rejects mutation at 0%.
        assert(s.random().count(RandomDomain::Pitch)==1);
        char data[encodedSize+1];encodePattern(s.patterns[0],data);
        Pattern decoded;assert(decodePattern(data,encodedSize,decoded));
        assert((decoded.steps[0]&127)==60 && (decoded.steps[1]&127)==100);

        Sequencer cycle(rate);cycle.setMutation(enabled());tied(cycle);
        out=cycle.render(t,true,false);assert(midi(out)==62);
        const auto state=cycle.random().state(RandomDomain::Pitch);
        cycle.patterns[0].steps[1]=255; // +1 would exceed MIDI127 at next cycle.
        out=visit(cycle,t);assert(midi(out)==65); // Old immutable snapshot.
        out=visit(cycle,t);assert(midi(out)==60 && !cycle.pitchObservation().applied);
        assert(cycle.pitchObservation().choice.displacement==1);
        assert(cycle.pitchObservation().choice.reason==MutationReason::CycleFallback);
        out=visit(cycle,t);assert(midi(out)==127 && out.gate==100/127.0);
        cycle.patterns[0].steps[1]=128+64;
        out=visit(cycle,t);assert(midi(out)==62 && cycle.pitchObservation().applied);
        out=visit(cycle,t);assert(midi(out)==65);
        assert(cycle.random().count(RandomDomain::Pitch)==1 && cycle.random().state(RandomDomain::Pitch)==state);
        cycle.setGeneration(9,false); // Seed live must not change the committed displacement.
        out=visit(cycle,t);assert(midi(out)==62);
        assert(cycle.random().count(RandomDomain::Pitch)==0);
        auto nextSettings=enabled();nextSettings.root=1;nextSettings.scale=ScaleId::MinorPentatonic;
        nextSettings.probability=0;nextSettings.range=0;
        cycle.setMutation(nextSettings);
        out=visit(cycle,t);assert(midi(out)==65); // Same version until logical step1.
        out=visit(cycle,t);assert(midi(out)==61); // 60 anchors to59 (lower tie), then +1 ->61.
        assert(cycle.pitchObservation().choice.displacement==1 && cycle.random().count(RandomDomain::Pitch)==0);
        nextSettings.enabled=false;cycle.setMutation(nextSettings);
        visit(cycle,t);out=visit(cycle,t);assert(midi(out)==60);
        nextSettings.enabled=true;cycle.setMutation(nextSettings);
        visit(cycle,t);out=visit(cycle,t);assert(midi(out)==61);
        assert(cycle.random().count(RandomDomain::Pitch)==0);

        Sequencer impossible(rate);impossible.setMutation(enabled());tied(impossible,0,127,false);
        out=impossible.render(t,true,false);assert(midi(out)==0);
        out=visit(impossible,t);assert(midi(out)==127);
        assert(impossible.random().count(RandomDomain::Pitch)==0);

        Sequencer refused(rate);refused.setMutation(enabled(37));tied(refused,61,65,false);
        out=refused.render(t,true,false);assert(midi(out)==61);
        refused.setMutation(enabled());
        out=visit(refused,t);assert(midi(out)==65); // Refusal preserves off-scale original.
        assert(refused.random().count(RandomDomain::Pitch)==1);

        Sequencer isolated(rate);isolated.setMutation(enabled());tied(isolated,60,64,false);
        isolated.patterns[0].length=4;
        isolated.patterns[0].steps[2]=0;isolated.patterns[0].steps[3]=255;
        out=isolated.render(t,true,false);assert(midi(out)==62);
        assert(isolated.random().count(RandomDomain::Pitch)==1); // Other, unreachable notes cannot veto.

        Sequencer gateRefusal(rate);gateRefusal.setMutation(enabled());
        gateRefusal.patterns[0].length=1;gateRefusal.patterns[0].steps[0]=188;
        out=gateRefusal.render(t,true,false);assert(midi(out)==62);
        assert(gateRefusal.pitchObservation().choice.selected);
        gateRefusal.patterns[0].articulation[0].probability=0;
        visit(gateRefusal,t);
        assert(!gateRefusal.pitchObservation().choice.selected && !gateRefusal.pitchObservation().applied);
        assert(gateRefusal.pitchObservation().emitted==62 && gateRefusal.random().count(RandomDomain::Pitch)==1);
    }
}

static void deterministicIntegration()
{
    const int expected[]{62,57,62,59,62,57,57,59,62,62,62,62,57,57,59,64,
        57,62,64,64,64,59,59,62,62,59,62,62,62,62,62,62};
    for(double rate:{44100,48000,96000}) for(double tempo:{20,123,721}) for(int division:{0,3,10}) {
        Sequencer s(rate);s.setMutation(enabled());
        auto& p=s.patterns[0];p.length=1;p.steps[0]=188;p.articulation[0].lengthPercent=1;
        Timing timing;timing.division=division;timing.swing=100;s.setTiming(timing);
        Transport t;t.tempo=tempo;
        int observed=0;auto out=s.render(t,true,false);
        assert(midi(out)==expected[observed++]);
        for(int batches=0;observed<32;++batches) {
            assert(batches<10000000);
            const auto count=s.random().count(RandomDomain::Pitch);
            out=s.render(t,false,false);
            if(s.random().count(RandomDomain::Pitch)!=count) assert(midi(out)==expected[observed++]);
        }
        assert(s.random().state(RandomDomain::Pitch)==UINT64_C(0x541f45cddb740345));
        assert(s.random().count(RandomDomain::Gate)==0);
        for(int i=0;i<10;++i) s.render(t,false,false);
        s.render(t,false,true);assert(s.random().count(RandomDomain::Pitch)==0);
        for(int b=0;s.random().count(RandomDomain::Pitch)==0;++b) {
            assert(b<1000000);out=s.render(t,false,false);
        }
        assert(midi(out)==62);
        s.setGeneration(1,false);
        for(int i=0;i<10;++i) s.render(t,false,false);
        const auto count=s.random().count(RandomDomain::Pitch);
        RandomDomains oracle=s.random();
        const int original=60;
        const auto next=selectMutation(&original,1,enabled(),oracle);
        const int expectedNext=transposeDegree(original,next.displacement,enabled());
        s.render(t,false,true);assert(s.random().count(RandomDomain::Pitch)==count);
        for(int b=0;s.random().count(RandomDomain::Pitch)==count;++b) {
            assert(b<1000000);out=s.render(t,false,false);
        }
        assert(midi(out)==expectedNext);
        assert(s.random().count(RandomDomain::Gate)==0);
    }
    // Mutation ON/OFF cannot change Gate's sequence or consumption.
    Sequencer plain(48000),mutated(48000);mutated.setMutation(enabled(37));
    for(auto* s:{&plain,&mutated}) {
        s->patterns[0].length=1;s->patterns[0].steps[0]=188;
        s->patterns[0].articulation[0].probability=50;
    }
    for(int b=0;b<20000;++b) {
        const auto a=plain.render(Transport{},b==0,false);
        const auto c=mutated.render(Transport{},b==0,false);
        assert(a.gate==c.gate);
        assert(plain.random().state(RandomDomain::Gate)==mutated.random().state(RandomDomain::Gate));
        assert(plain.random().count(RandomDomain::Gate)==mutated.random().count(RandomDomain::Gate));
        for(auto d:{RandomDomain::CurveA,RandomDomain::CurveB,RandomDomain::Composition})
            assert(mutated.random().count(d)==0);
    }
}

static void transportAndTemporal()
{
    for(double rate:{44100,48000,96000}) {
        Sequencer s(rate);s.setMutation(enabled());tied(s);
        Transport t;t.playing=true;
        const double tick=t.tempo*quarter*batchFrames/(60*rate);
        auto out=s.render(t,false,false);assert(midi(out)==62);
        const auto state=s.random().state(RandomDomain::Pitch);
        t.loopEnabled=true;t.loopStart=0;t.loopEnd=quarter;
        for(int b=1;b<3000;++b) {
            t.position=std::floor(std::fmod(b*tick,t.loopEnd));t.barStart=0;
            if(b==100)s.requestResync(false);
            s.render(t,false,false);
            assert(s.random().count(RandomDomain::Pitch)==1 && s.random().state(RandomDomain::Pitch)==state);
        }
        t.position=10*quarter;s.render(t,false,false);
        assert(s.random().count(RandomDomain::Pitch)==1 && s.random().state(RandomDomain::Pitch)==state);
        s.render(t,true,false); // Local pause under host.
        assert(s.random().state(RandomDomain::Pitch)==state);
        s.render(t,true,false);
        for(int b=0;s.random().count(RandomDomain::Pitch)==1;++b) {
            assert(b<1000);t.position+=tick;s.render(t,false,false);
        }
        assert(s.random().count(RandomDomain::Pitch)==2); // Resume advances, never reseeds.
        const auto continued=s.random().state(RandomDomain::Pitch);
        s.request(15); // A Rest destination must not reset the RNG at its bar boundary.
        for(int i=0;i<2;++i)s.patterns[0].steps[i]&=127;
        for(int b=0;b<2000;++b) {
            t.position+=tick;t.barStart=std::floor(t.position/t.barLength())*t.barLength();
            s.render(t,false,false);
        }
        assert(s.playPattern==15 && s.random().count(RandomDomain::Pitch)==2);
        assert(s.random().state(RandomDomain::Pitch)==continued);
    }
    // B4's old Gate deadline makes subsequent fast visits inadmissible.
    for(double rate:{22050,44100,48000,96000}) {
        Sequencer s(rate);s.setMutation(enabled());auto& p=s.patterns[0];
        p.length=2;p.steps[0]=188;p.steps[1]=193;p.articulation[0].lengthPercent=99;
        Transport t;t.tempo=20;s.render(t,true,false);
        const auto before=s.random().state(RandomDomain::Pitch);
        const auto count=s.random().count(RandomDomain::Pitch);
        t.tempo=1000;Timing timing;timing.division=10;s.setTiming(timing);
        for(int i=0;i<100;++i) {
            const auto out=s.render(t,false,false);
            assert(midi(out)==62 && s.random().count(RandomDomain::Pitch)==count && s.random().state(RandomDomain::Pitch)==before);
            if(s.pitchObservation().choice.reason==MutationReason::TemporalSuppression)
                assert(!s.pitchObservation().choice.selected && !s.pitchObservation().applied);
        }
    }
}

static void independentCombinedOracle()
{
    // Python reference enumerates chromatic scale members and advances two separate streams.
    const int expected[]{-1,60,57,-1,-1,60,62,-1,-1,-1,-1,-1,-1,-1,60,59,
        59,60,-1,60,60,-1,60,60,57,-1,57,59,-1,60,-1,-1,59,-1,60,60,60,-1,
        60,-1,-1,-1,60,60,60,60,-1,59,-1,-1,60,60,-1,-1,60,60,-1,-1,60,60,-1,64,62,-1};
    for(double rate:{44100,48000,96000}) {
        Sequencer s(rate);s.setMutation(enabled(37));
        auto& p=s.patterns[0];p.length=1;p.steps[0]=188;p.articulation[0].probability=50;
        Transport t;int count=0;
        auto check=[&](Output out){assert((out.gate>0?midi(out):-1)==expected[count++]);};
        check(s.render(t,true,false));
        for(int b=0;count<64;++b){
            assert(b<1000000);
            const auto before=s.random().count(RandomDomain::Gate);
            const auto out=s.render(t,false,false);
            if(s.random().count(RandomDomain::Gate)!=before)check(out);
        }
        assert(s.random().count(RandomDomain::Gate)==64);
        assert(s.random().state(RandomDomain::Gate)==UINT64_C(0x4e47d090b683a9db));
        assert(s.random().count(RandomDomain::Pitch)==34);
        assert(s.random().state(RandomDomain::Pitch)==UINT64_C(0x876795ad21181857));
    }
}

int main()
{
    scalesAndBounds();fixedVectorsAndDistribution();noConsumption();
    phrasesAndCycles();deterministicIntegration();transportAndTemporal();independentCombinedOracle();
    std::puts("P0-B6 pitch mutation tests passed");
    return 0; // Also permits reuse under a renamed entry point; assertions unchanged.
}
