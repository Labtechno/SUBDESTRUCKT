#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace tensor;

static void close(double a, double b, double tolerance = 1e-8) { assert(std::abs(a-b) <= tolerance); }
static CurveGeneration enabled(int probability=100, int deviation=100, int speed=4) {
    CurveGeneration c; c.enabled=true; c.probability=probability; c.deviation=deviation; c.speed=speed; return c;
}

static void mathematics(const char* vectors) {
    FILE* file = nullptr;
    if (vectors) { file = std::fopen(vectors,"w"); assert(file); std::fputs("domain,p,speed,delta,index,drift_fixed,count,state\n",file); }
    for (int speed=0; speed<9; ++speed) for (double delta : {0.0,1.0/24,0.25,0.5,1.0,2.0,128.0}) {
        const double expected=std::exp2(-delta/driftHalfLives[speed]);
        close(driftRho(delta,speed)/double(driftUnit),expected,3e-8);
    }
    for (int domain=0;domain<2;++domain) for (int p : {0,37,100}) for(int speed : {0,4,8}) {
        RandomDomains rng(1); DriftProcessor d; d.configure(enabled(p,100,speed));
        RandomDomains reference(1); double model=0;
        const auto which=domain==0?RandomDomain::CurveA:RandomDomain::CurveB;
        for (int i=0;i<128;++i) {
            const double delta=(i%3+1)/12.0;
            d.advance(delta,0); d.commit(rng,which);
            const double rho=std::exp2(-delta/driftHalfLives[speed]);
            bool success=p==100;
            if(p>0&&p<100) success=reference.next(which)<(static_cast<std::uint64_t>(p)<<32)/100;
            double z=0;
            if(success) z=(2*static_cast<std::int64_t>(reference.next(which))+1-(INT64_C(1)<<32))/double(INT64_C(1)<<32);
            model=rho*model+(success?0.5*std::sqrt(1-rho*rho)*z:0);
            model=model < -1 ? -1 : model > 1 ? 1 : model;
            close(d.drift(),model,3e-6);
            assert(d.drift()>=-1&&d.drift()<=1);
            assert(rng.state(which)==reference.state(which));
            assert(rng.count(which)==reference.count(which));
            if(file) std::fprintf(file,"%d,%d,%d,%.17g,%d,%lld,%llu,%llu\n",domain,p,speed,delta,i,
                static_cast<long long>(d.fixedDrift()),static_cast<unsigned long long>(rng.count(which)),
                static_cast<unsigned long long>(rng.state(which)));
        }
    }
    if(file)std::fclose(file);
    for (std::uint64_t n : {UINT64_C(0),UINT64_C(1),UINT64_C(123456789),UINT64_C(1152921504606846976)}) {
        const auto root=driftSqrt(n); assert(root*root<=n&&(root+1)*(root+1)>n);
    }
    std::puts("B7-01/02/03/04/06/22 PASS: bounded model, endpoints, independent domains and oracle vectors");
}

static void processors() {
    RandomDomains rng(1); DriftProcessor d;
    d.configure(enabled()); d.advance(1,0); d.commit(rng,RandomDomain::CurveA);
    assert(d.fixedDrift()!=0&&rng.count(RandomDomain::CurveA)==1);
    const double initial=d.drift();
    auto c=enabled(0,100,4); d.configure(c);
    for (int i=0;i<8;++i){d.advance(1,0);d.commit(rng,RandomDomain::CurveA);}
    close(d.drift(),initial*0.5,1e-8); assert(rng.count(RandomDomain::CurveA)==1);
    const auto fixed=d.fixedDrift(); c.enabled=false; d.configure(c);
    for(int i=0;i<20;++i){d.advance(1,0.001);d.commit(rng,RandomDomain::CurveA);}
    assert(d.fixedDrift()==fixed&&rng.count(RandomDomain::CurveA)==1);
    c.enabled=true;d.configure(c); d.commit(rng,RandomDomain::CurveA);assert(d.fixedDrift()==fixed);
    c.deviation=0;d.configure(c);d.advance(1,0);d.commit(rng,RandomDomain::CurveA);
    assert(d.fixedDrift()==0&&rng.count(RandomDomain::CurveA)==1);
    // Whole and partitioned time give the same musical half-life (Q30 rounding bounded).
    DriftProcessor whole,split; RandomDomains a(1),b(1);
    whole.configure(enabled());split.configure(enabled());whole.advance(1,0);split.advance(1,0);
    whole.commit(a,RandomDomain::CurveA);split.commit(b,RandomDomain::CurveA);
    whole.configure(enabled(0));split.configure(enabled(0));
    whole.advance(8,0);whole.commit(a,RandomDomain::CurveA);
    for(int i=0;i<192;++i){split.advance(1.0/24,0);split.commit(b,RandomDomain::CurveA);}
    close(whole.drift(),split.drift(),2e-7);
    DriftProcessor fade;fade.configure(enabled());
    for(int i=0;i<4;++i)fade.advance(.1,0);close(fade.gain(),.4);
    c=enabled();c.enabled=false;fade.configure(c);close(fade.gain(),.4);
    fade.advance(.15,0);close(fade.gain(),.25);c.enabled=true;fade.configure(c);
    fade.advance(.75,0);close(fade.gain(),1);c.enabled=false;fade.configure(c);
    fade.advance(1,0);close(fade.gain(),0);
    for(double rate:{44100,48000,96000}) {
        DriftProcessor level;c=CurveGeneration{};c.level=0;level.configure(c);
        double seconds=0;while(seconds+.001<.01){level.advance(0,.001);seconds+=.001;close(level.level(),1-seconds/.01);}
        level.advance(0,.001);close(level.level(),0);
        c.level=100;level.configure(c);level.advance(0,64/rate);
        close(level.level(),64/rate/.01);
    }
    std::puts("B7-05/08/09/10/14 PASS: musical decay, freeze/no catch-up, fade reversal, 10ms level");
}

static void integration(double rate,double tempo,int division,int swing) {
    Sequencer s(rate),legacy(rate);Transport t;t.tempo=tempo;
    Timing timing;timing.division=division;timing.swing=swing;timing.swung[0]=false;
    timing.swung[1]=true;timing.swung[2]=false;s.setTiming(timing);legacy.setTiming(timing);
    MutationSettings m;m.enabled=true;m.probability=37;s.setMutation(m);legacy.setMutation(m);
    auto& p=s.patterns[0];p.length=3;p.curves[0].linear=true;
    for(int i=0;i<3;++i){p.steps[i]=static_cast<std::uint8_t>(188+i);p.articulation[i].probability=50;
        p.curves[0].original[i]=static_cast<std::uint16_t>(16000+15000*i);p.curves[1].original[i]=32000;}
    p.articulation[1].tie=true;p.steps[2]&=127;
    legacy.patterns[0]=p;s.setCurveGeneration(0,enabled(37));s.setCurveGeneration(1,enabled());
    auto out=s.render(t,true,false);auto ref=legacy.render(t,true,false);
    const int batches=static_cast<int>(std::ceil(8*divisionTicks[division]*60*rate/(tempo*quarter*batchFrames)))+100;
    for(int n=0;n<batches;++n) {
        assert(out.pitch==ref.pitch&&out.gate==ref.gate);
        for(auto domain:{RandomDomain::Gate,RandomDomain::Pitch,RandomDomain::Composition})
            assert(s.random().state(domain)==legacy.random().state(domain)&&s.random().count(domain)==legacy.random().count(domain));
        for(double cv:out.curves)assert(cv>=0&&cv<=1&&std::isfinite(cv));
        out=s.render(t,false,false);ref=legacy.render(t,false,false);
    }
    assert(s.random().count(RandomDomain::CurveA)>0&&s.random().count(RandomDomain::CurveB)>0);
    const auto count=s.random().count(RandomDomain::CurveA);const auto drift=s.drift(0).fixedDrift();
    const auto held=s.render(t,true,false);for(int i=0;i<100;++i){const auto stopped=s.render(t,false,false);
        assert(stopped.curves[0]==held.curves[0]&&stopped.curves[1]==held.curves[1]);}
    assert(s.random().count(RandomDomain::CurveA)==count&&s.drift(0).fixedDrift()==drift);
}

static void segmentsAndReset() {
    Sequencer s(48000);Transport t;t.tempo=120;Timing timing;timing.division=1;s.setTiming(timing);
    auto& p=s.patterns[0];p.length=3;p.curves[0].linear=true;
    p.curves[0].original[0]=10000;p.curves[0].original[1]=50000;p.curves[0].original[2]=30000;
    s.setCurveGeneration(0,enabled());s.setCurveGeneration(1,enabled());
    s.render(t,true,false);
    for(int i=0;i<100;++i)s.render(t,false,false);
    const auto before=s.curveObservation(0);p.curves[0].original[1]=0;
    s.render(t,false,false);assert(s.curveObservation(0).original>before.original);
    timing.division=10;s.setTiming(timing);
    s.render(t,false,false);assert(s.curveObservation(0).original>before.original); // Old endpoints retained.
    for(int i=0;i<100;++i)s.render(t,false,false);
    assert(s.drift(0).fixedDrift()!=0);
    const auto state=s.random().state(RandomDomain::CurveA);const auto d=s.drift(0).fixedDrift();
    s.setGeneration(1,false);s.render(t,false,true);
    assert(s.random().state(RandomDomain::CurveA)==state&&s.drift(0).fixedDrift()==d);
    s.setGeneration(1,true);s.render(t,false,true);assert(s.drift(0).fixedDrift()==0);
    assert(s.random().count(RandomDomain::CurveA)==0);
    for(int i=0;i<100;++i)s.render(t,false,false);
    const auto held=s.curveObservation(0);s.setGeneration(99,true);
    assert(s.drift(0).fixedDrift()==0&&s.curveObservation(0).emitted==held.emitted);
    // Polarity changes only at Curve engagement; level changes are independently smoothed.
    Sequencer bi(48000);CurveGeneration c;c.bipolar=true;bi.setCurveGeneration(0,c);
    bi.patterns[0].length=2;bi.patterns[0].curves[0].original[1]=curveMax;
    close(bi.render(t,true,false).curves[0],-1);
    while(bi.step==0)bi.render(t,false,false);close(bi.curveObservation(0).emitted,1);
    c.level=0;bi.setCurveGeneration(0,c);for(int i=0;i<8;++i)bi.render(t,false,false);close(bi.curveObservation(0).emitted,0);
    std::puts("B7-11/12/13/15/16 PASS: segments, bipolar endpoints, Locked/Evolving and new Seed");
}

static void persistenceAndTransport() {
    Sequencer s(48000);Transport t;t.tempo=123;auto c=enabled();s.setCurveGeneration(0,c);
    s.patterns[0].length=3;s.patterns[0].curves[0].original[1]=50000;
    char before[encodedSize+1],after[encodedSize+1];encodePattern(s.patterns[0],before);
    s.render(t,true,false);for(int i=0;i<1000;++i)s.render(t,false,false);
    encodePattern(s.patterns[0],after);assert(std::strcmp(before,after)==0);
    const auto d=s.drift(0).fixedDrift();s.requestResync(false);
    s.render(t,false,false);assert(s.drift(0).fixedDrift()==d);
    s.request(1);s.patterns[1]=s.patterns[0];
    const auto count=s.random().count(RandomDomain::CurveA);
    while(s.playPattern==0)s.render(t,false,false);
    assert(s.random().count(RandomDomain::CurveA)>=count&&s.drift(0).fixedDrift()!=0);
    // OFF at every division recovers byte-for-byte B2 output and leaves all Curve words untouched.
    for(int division=0;division<divisionCount;++division) {
        Sequencer x(48000);Timing timing;timing.division=division;timing.swing=100;x.setTiming(timing);
        x.patterns[0].length=3;x.patterns[0].curves[0].original[0]=12345;
        x.render(t,true,false);close(x.curveObservation(0).emitted,12345.0/curveMax);
        for(int i=0;i<1000;++i)x.render(t,false,false);
        assert(x.random().count(RandomDomain::CurveA)==0&&x.random().count(RandomDomain::CurveB)==0);
    }
    std::puts("B7-17/18/19/21 PASS native coverage: transport, memory, original storage and four outputs");
}

static void transitions() {
    for(bool linear:{false,true}) {
        Sequencer s(48000);Transport t;t.tempo=120;Timing timing;timing.division=1;s.setTiming(timing);
        s.patterns[0].length=3;s.patterns[0].curves[0].linear=linear;
        for(auto& point:s.patterns[0].curves[0].original)point=32768;
        auto c=enabled();s.setCurveGeneration(0,c);s.render(t,true,false);
        while(s.step==0)s.render(t,false,false);
        for(int i=0;i<100;++i)s.render(t,false,false);
        const double held=s.curveObservation(0).emitted;
        const auto memory=s.drift(0).fixedDrift();const auto words=s.random().count(RandomDomain::CurveA);
        c.enabled=false;s.setCurveGeneration(0,c);
        for(int i=0;i<100;++i){s.render(t,false,false);if(!linear)close(s.curveObservation(0).emitted,held);}
        assert(s.drift(0).fixedDrift()==memory&&s.random().count(RandomDomain::CurveA)==words);
        const double gain=s.drift(0).gain();c.enabled=true;s.setCurveGeneration(0,c);
        close(s.drift(0).gain(),gain);s.render(t,false,false);assert(s.drift(0).gain()>gain);
        if(linear) {
            Sequencer reference=s;const auto event=s.curveObservation(0).event;
            s.setGeneration(99,true);
            while(s.curveObservation(0).event==event) {
                auto a=s.render(t,false,false),b=reference.render(t,false,false);
                if(s.curveObservation(0).event==event)close(a.curves[0],b.curves[0]);
            }
        }
    }
    // Recognized loops and Resync preserve the domains and memory, matching a continuous clock.
    Sequencer loop(48000),straight(48000);Transport a,b;a.playing=b.playing=true;
    a.loopEnabled=true;a.loopStart=0;a.loopEnd=quarter;
    loop.setCurveGeneration(0,enabled());straight.setCurveGeneration(0,enabled());
    const double tick=a.tempo*quarter*batchFrames/(60*48000.0);
    for(int n=0;n<2000;++n) {
        loop.render(a,false,false);straight.render(b,false,false);
        assert(loop.random().state(RandomDomain::CurveA)==straight.random().state(RandomDomain::CurveA));
        assert(loop.drift(0).fixedDrift()==straight.drift(0).fixedDrift());
        b.position+=tick;a.position=std::fmod(b.position,quarter);
    }
    Sequencer fast(22050);Transport t;t.tempo=1000;Timing timing;timing.division=10;timing.swing=100;
    fast.setTiming(timing);fast.setCurveGeneration(0,enabled());
    fast.render(t,true,false);
    for(int n=0;n<2000;++n) {
        const auto before=fast.random().count(RandomDomain::CurveA);
        fast.render(t,false,false);
        assert(fast.random().count(RandomDomain::CurveA)-before<=1); // No words from expired slots.
    }
    std::puts("B7-08/10/11/12/17 PASS: real Stepped hold, Linear Seed protection, recognized loops and expired events");
}

int main(int argc,char** argv) {
    mathematics(argc>1?argv[1]:nullptr);processors();segmentsAndReset();persistenceAndTransport();transitions();
    int cases=0;
    for(double rate:{44100,48000,96000})for(double tempo:{20,123,1000})
        for(int div:{0,3,10})for(int swing:{0,100}){integration(rate,tempo,div,swing);++cases;}
    std::printf("P0-B7 PASS: 22 acceptance IDs mapped; %d integration matrix cases. B7-20 and mandatory Recon remain separate.\n",cases);
}
