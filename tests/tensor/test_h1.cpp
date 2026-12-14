#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include <string>
#include <algorithm>

using namespace tensor;
static int checks=0, failures=0;
static void check(bool good, const char* name, double actual=0, double expected=0) {
    ++checks;
    if(!good) {++failures;std::printf("FAIL %s actual=%.17g expected=%.17g\n",name,actual,expected);}
}
static double tick(const Transport& t,double rate=48000) {return t.tempo*quarter*batchFrames/(60*rate);}
static void advance(Transport& t,double rate=48000) {
    t.position+=tick(t,rate);t.barStart=std::floor((t.position+1e-7)/t.barLength())*t.barLength();
}
static void fixture(Sequencer& s,bool tied=true) {
    for(int m:{0,15}) {
        auto& p=s.patterns[m];p.length=3;
        for(int i=0;i<3;++i) {
            p.steps[i]=static_cast<unsigned char>(128+(m?72:60)+i);
            p.articulation[i].tie=tied;
            p.curves[0].original[i]=static_cast<unsigned short>(10000*(i+1));
            p.curves[1].original[i]=static_cast<unsigned short>(15000*(i+1));
        }
    }
}
static void restartSwing() {
    int cases=0;
    for(int swing:{0,25,50,100}) for(int priorVisit=0;priorVisit<6;++priorVisit)
    for(int offset:{0,11}) for(bool host:{false,true}) {
        Sequencer s(48000);fixture(s);Timing timing;timing.swing=swing;s.setTiming(timing);
        Transport t;t.playing=host;
        s.render(t,!host,false);
        while(s.curveObservation(0).event<static_cast<unsigned>(priorVisit+1)) {
            advance(t);s.render(t,false,false);
        }
        for(int i=0;i<offset;++i){advance(t);s.render(t,false,false);}
        t.playing=false;s.render(t,!host,false);
        for(int i=0;i<10;++i)s.render(t,false,false);
        t.playing=host;
        const auto before=s.curveObservation(0).event;
        s.render(t,!host,false);
        int first=0;
        while(s.curveObservation(0).event==before&&first<100) {++first;advance(t);s.render(t,false,false);}
        check(first==0,"F01 first Swing phase after STOP",first,0);
        check(s.curveObservation(0).step==0,"F01 origin step");
        const auto firstEvent=s.curveObservation(0).event;
        int second=first;
        while(s.curveObservation(0).event==firstEvent&&second<250){++second;advance(t);s.render(t,false,false);}
        const double expected=stepTicks*(1+swing/300.0)/tick(t);
        check(std::abs(second-expected)<=1.00001,"F01 long first interval",second,expected);
        ++cases;
    }
    std::printf("F01 STOP cases=%d checks=%d failures=%d\n",cases,checks,failures);
    // An odd-length loop must retain exactly the same event history as a straight clock.
    for(int swing:{0,25,50,100}) {
        Sequencer loop(48000),straight(48000);fixture(loop);fixture(straight);
        Timing timing;timing.swing=swing;loop.setTiming(timing);straight.setTiming(timing);
        Transport a,b;a.playing=b.playing=true;a.loopEnabled=true;a.loopEnd=3*stepTicks;
        for(int n=0;n<2000;++n) {
            auto x=loop.render(a,false,false),y=straight.render(b,false,false);
            check(x.curves[0]==y.curves[0],"F01 odd loop alternation",x.curves[0],y.curves[0]);
            advance(b);a.position=std::fmod(b.position,a.loopEnd);a.barStart=0;
        }
    }
}
static void forcedAttack() {
    int cases=0;
    for(int command:{0,1,2}) for(bool high:{false,true}) for(int probability:{0,37,100})
    for(bool rest:{false,true}) {
        // A low-Gate Seek can visit immediately; only Reset reserves its own batch.
        if(command!=0&&!high)continue;
        Sequencer s(48000);fixture(s);Transport t;t.playing=true;
        s.render(t,false,false);
        for(int n=0;n<10;++n){advance(t);s.render(t,false,false);}
        if(!high) {s.render(t,false,false,true);for(int n=0;n<4;++n){advance(t);s.render(t,false,false,true);}}
        auto& p=s.patterns[0];p.steps[0]=static_cast<unsigned char>((rest?0:128)+70);
        p.articulation[0].probability=static_cast<unsigned char>(probability);
        p.articulation[0].tie=false;
        const double held=s.render(t,false,false).pitch;
        if(command==1) t.position+=4*quarter;
        if(command==2) t.position-=quarter/2;
        t.barStart=std::floor(t.position/t.barLength())*t.barLength();
        const auto released=s.render(t,false,command==0);
        check(released.gate==0,"F02 forced release");
        RandomDomains oracle;const bool accepted=!rest&&oracle.gate(probability);
        int attacks=0,first=-1;double lastGate=0;
        const int delay=high?2:1; // Reset/Seek-high reserves release batch; no attack until two low batches.
        for(int n=1;n<=12;++n) {
            advance(t);auto out=s.render(t,false,false);
            if(out.gate&&!lastGate){++attacks;if(first<0)first=n;}
            if(n<delay) {
                check(out.pitch==held,"F02 no premature Pitch",out.pitch,held);
                check(s.random().count(RandomDomain::Gate)==0,"F02 no RNG while waiting");
            }
            lastGate=out.gate;
        }
        check(attacks==(accepted?1:0),"F02 first valid attack",attacks,accepted?1:0);
        check(s.random().count(RandomDomain::Gate)==static_cast<unsigned>(!rest&&probability==37),"F02 exactly one decision",double(s.random().count(RandomDomain::Gate)),!rest&&probability==37);
        if(accepted)check(first==delay,"F02 bounded attack delay",first,delay);
        ++cases;
    }
    std::printf("F02 forced cases=%d checks=%d failures=%d\n",cases,checks,failures);
}
static void memoryAndCancellation() {
    int cases=0;
    for(double rate:{44100,48000,96000})for(int swing:{0,25,50,100})
    for(bool tied:{false,true})for(int probability:{0,37,100})for(int seed:{1,17}) {
        Sequencer s(rate);fixture(s,tied);s.setGeneration(seed,false);
        s.patterns[0].articulation[0].lengthPercent=99;
        s.patterns[15].articulation[0].probability=static_cast<unsigned char>(probability);
        s.patterns[15].articulation[0].tie=false;
        Timing timing;timing.swing=swing;timing.swung[1]=false;s.setTiming(timing);
        Transport t;t.playing=true;t.numerator=1;t.denominator=16;
        s.render(t,false,false);s.request(15);
        // Destination is edited after the request and before musical engagement.
        s.patterns[15].steps[0]=128+77;
        for(int n=0;s.playPattern!=15&&n<300;++n){advance(t,rate);s.render(t,false,false);}
        check(s.playPattern==15,"F02 memory applied on real frontier");
        RandomDomains oracle(seed);const bool accepted=oracle.gate(probability);
        double last=0;int attacks=0;auto current=s.render(t,false,false);
        const int batches=static_cast<int>(.8*stepTicks/tick(t,rate));
        for(int n=0;n<batches;++n) {
            if(current.gate&&!last) {
                ++attacks;check(current.pitch==77/127.0,"F02 live destination Pitch",current.pitch,77/127.0);
            }
            last=current.gate;advance(t,rate);current=s.render(t,false,false);
        }
        check(attacks==(accepted?1:0),"F02 memory first attack",attacks,accepted?1:0);
        check(s.random().count(RandomDomain::Gate)==static_cast<unsigned>(probability==37),"F02 memory decision count");
        ++cases;
    }
    for(bool stop:{false,true}) {
        Sequencer s(48000);fixture(s);Transport t;
        s.render(t,true,false);s.render(t,false,true);s.render(t,false,false);
        auto out=s.render(t,stop,false,!stop);
        check(out.gate==0,"F02 cancellation silences pending attack");
        for(int n=0;n<12;++n)check(s.render(t,false,false).gate==0,"F02 no latent attack after cancellation");
    }
    // A queued long-step attack must be cancelled after an incompatible live acceleration.
    Sequencer fast(48000);fixture(fast);Transport t;fast.render(t,true,false);
    fast.patterns[0].steps[1]&=127;fast.patterns[0].steps[2]&=127;
    fast.render(t,false,true);fast.render(t,false,false);
    Timing timing;timing.division=10;fast.setTiming(timing);t.tempo=1000;
    for(int n=0;n<3;++n)check(fast.render(t,false,false).gate==0,"F02 deferred attack cannot outlive short slot");
    // While waiting, Mutation must not select Pitch. An accepted restart selects exactly once.
    Sequencer mutated(48000);fixture(mutated);MutationSettings m;m.enabled=true;m.probability=100;
    mutated.setMutation(m);mutated.render(Transport{},true,false);mutated.render(Transport{},false,true);
    mutated.render(Transport{},false,false);
    check(mutated.random().count(RandomDomain::Pitch)==0,"F02 no premature Mutation draw");
    mutated.render(Transport{},false,false);
    check(mutated.random().count(RandomDomain::Pitch)==1,"F02 one Mutation draw at deferred emission");
    for(int n=0;n<10;++n)mutated.render(Transport{},false,false);
    check(mutated.random().count(RandomDomain::Pitch)==1,"F02 no double Mutation draw");
    std::printf("F02 memory cases=%d checks=%d failures=%d\n",cases,checks,failures);
}

struct SlotMeasure {
    unsigned gateWords=0,pitchWords=0,attacks=0;
    int firstPitch=-1,lastPitch=0;
    int lastPlayedPitch=-1;
    unsigned highBatches=0;
    unsigned long long gateState=0,pitchState=0;
};
static void characterize(const char* prefix) {
    const std::string base(prefix);
    FILE* summary=std::fopen((base+"-summary.csv").c_str(),"w");
    FILE* events=std::fopen((base+"-visits.csv").c_str(),"w");
    check(summary&&events,"characterization files open");if(!summary||!events)return;
    std::fputs("kind,rate,tempo,division,length,probability,shape,swing,visits,active,logical_opportunities,attacks,suppressed,gate_words,pitch_words,on_min_batches,on_max_batches,off_min_batches,off_max_batches,on_observed_batches,gate_state,pitch_state,notes\n",summary);
    std::fputs("rate,tempo,division,length,shape,swing,slot,active,tie,logical_opportunity,gate_words,pitch_words,attacks,first_pitch,last_pitch,last_played_pitch,high_batches,gate_draw_accepted,gate_state,pitch_state\n",events);
    int scenarios=0;
    for(int kind:{3,4})for(double rate:{44100,48000,96000})for(double tempo:{60,120,1000})
    for(int division:{3,5,10})for(int length:{97,98,99})for(int shape=0;shape<(kind==4?2:1);++shape)for(int swing:{0,100}) {
        Sequencer s(rate);Transport t;t.tempo=tempo;Timing timing;timing.division=division;timing.swing=swing;s.setTiming(timing);
        const int probability=kind==3?100:37;
        auto& p=s.patterns[0];p.length=shape?4:3;
        for(int i=0;i<p.length;++i) {
            p.steps[i]=static_cast<unsigned char>(128+60+i*2);p.articulation[i].lengthPercent=static_cast<unsigned char>(length);
            p.articulation[i].probability=static_cast<unsigned char>(probability);
        }
        if(shape){p.articulation[0].tie=true;p.steps[2]&=127;}
        MutationSettings m;m.enabled=kind==4;m.probability=37;s.setMutation(m);
        constexpr int visits=64;SlotMeasure slots[visits];
        const double dt=tick(t,rate),duration=divisionTicks[division];
        int on=0,off=0,onMin=1000000,onMax=0,offMin=1000000,offMax=0,onTotal=0;
        bool previous=false,seenOff=false;std::string notes;
        for(int b=0;;++b) {
            const int slot=static_cast<int>(std::floor((b*dt+1e-7)/duration));if(slot>=visits)break;
            const auto gw=s.random().count(RandomDomain::Gate),pw=s.random().count(RandomDomain::Pitch);
            auto out=s.render(t,b==0,false);auto& row=slots[slot];
            row.gateWords+=static_cast<unsigned>(s.random().count(RandomDomain::Gate)-gw);
            row.pitchWords+=static_cast<unsigned>(s.random().count(RandomDomain::Pitch)-pw);
            const int pitch=static_cast<int>(std::lround(out.pitch*127));row.lastPitch=pitch;
            row.gateState=s.random().state(RandomDomain::Gate);row.pitchState=s.random().state(RandomDomain::Pitch);
            if(out.gate) {
                ++onTotal;
                ++row.highBatches;row.lastPlayedPitch=pitch;
                if(!previous){++row.attacks;row.firstPitch=pitch;notes+=std::to_string(pitch)+";";
                    if(seenOff){offMin=std::min(offMin,off);offMax=std::max(offMax,off);}}
                ++on;off=0;
            } else {
                if(previous){onMin=std::min(onMin,on);onMax=std::max(onMax,on);seenOff=true;}
                ++off;on=0;
            }
            previous=out.gate!=0;
        }
        int active=0,opportunities=0,attacks=0;bool continuation=false;
        for(int slot=0;slot<visits;++slot) {
            const int i=slot%p.length;const bool isActive=(p.steps[i]&128)!=0;
            const bool opportunity=isActive&&!continuation;
            continuation=isActive&&p.articulation[i].tie;
            active+=isActive;opportunities+=opportunity;attacks+=slots[slot].attacks;
            if(kind==4)std::fprintf(events,"%.0f,%.0f,%d,%d,%d,%d,%d,%d,%d,%d,%u,%u,%u,%d,%d,%d,%u,%d,%llu,%llu\n",
                rate,tempo,division,length,shape,swing,slot,isActive,p.articulation[i].tie,opportunity,
                slots[slot].gateWords,slots[slot].pitchWords,slots[slot].attacks,slots[slot].firstPitch,
                slots[slot].lastPitch,slots[slot].lastPlayedPitch,slots[slot].highBatches,
                slots[slot].gateWords?static_cast<int>(slots[slot].attacks!=0):-1,slots[slot].gateState,slots[slot].pitchState);
        }
        if(onMin==1000000)onMin=0;if(offMin==1000000)offMin=0;
        std::fprintf(summary,"F%d,%.0f,%.0f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%llu,%llu,%d,%d,%d,%d,%d,%llu,%llu,%s\n",
            kind,rate,tempo,division,length,probability,shape,swing,visits,active,opportunities,attacks,
            opportunities-attacks,static_cast<unsigned long long>(s.random().count(RandomDomain::Gate)),
            static_cast<unsigned long long>(s.random().count(RandomDomain::Pitch)),onMin,onMax,offMin,offMax,
            onTotal,static_cast<unsigned long long>(s.random().state(RandomDomain::Gate)),
            static_cast<unsigned long long>(s.random().state(RandomDomain::Pitch)),notes.c_str());
        ++scenarios;
    }
    std::fclose(summary);std::fclose(events);std::printf("F03/F04 measured scenarios=%d; raw CSV archived\n",scenarios);
    FILE* live=std::fopen((base+"-division-live.csv").c_str(),"w");
    check(live!=nullptr,"live division file opens");if(!live)return;
    std::fputs("rate,from_division,to_division,switch_batch,batch,step,pitch,gate,gate_words,pitch_words\n",live);
    for(double rate:{44100,48000,96000})for(int from:{0,10}) {
        Sequencer s(rate);Transport t;t.tempo=120;Timing timing;timing.division=from;s.setTiming(timing);
        auto& p=s.patterns[0];p.length=3;
        for(int i=0;i<3;++i){p.steps[i]=static_cast<unsigned char>(188+i*2);p.articulation[i].lengthPercent=99;}
        MutationSettings m;m.enabled=true;m.probability=100;s.setMutation(m);
        bool high=false;int previousPitch=-1;
        for(int b=0;b<1600;++b) {
            if(b==5){timing.division=from==0?10:0;s.setTiming(timing);}
            auto out=s.render(t,b==0,false);int note=static_cast<int>(std::lround(out.pitch*127));
            if(b==0||b==5||high!=(out.gate!=0)||note!=previousPitch)
                std::fprintf(live,"%.0f,%d,%d,5,%d,%d,%d,%d,%llu,%llu\n",rate,from,from==0?10:0,b,s.step,note,out.gate!=0,
                    static_cast<unsigned long long>(s.random().count(RandomDomain::Gate)),
                    static_cast<unsigned long long>(s.random().count(RandomDomain::Pitch)));
            high=out.gate!=0;previousPitch=note;
        }
    }
    std::fclose(live);
}

static void backwardSeek() {
    Sequencer s(48000);fixture(s);Transport t;t.playing=true;
    Timing timing;timing.swing=100;s.setTiming(timing);
    for(int n=0;n<170;++n){s.render(t,false,false);advance(t);}
    const double old=s.stepFraction();
    t.position-=10*tick(t);
    auto out=s.render(t,false,false);
    check(out.gate==0,"F06 backward Seek releases Gate");
    advance(t);s.render(t,false,false);
    check(s.step==0&&s.stepFraction()<.03,"F06 backward Seek restarts phase",s.stepFraction(),0);
    check(old>.3,"F06 Seek fixture has displaced phase",old,.3);
}
static void resyncAge() {
    for(bool bar:{false,true}) {
        Sequencer s(48000);Transport t;t.playing=true;t.numerator=1;t.denominator=4;
        t.position=quarter-tick(t);s.render(t,false,false);
        s.requestResync(bar);advance(t);s.render(t,false,false);
        check(s.resyncState==ResyncState::Pending,"F06 Resync refuses too-young frontier");
        for(int n=0;n<377;++n){advance(t);s.render(t,false,false);}
        check(s.resyncState==ResyncState::Applied,"F06 Resync accepts next mature frontier");
    }
}
static void linearDrift() {
    Sequencer s(48000);Transport t;auto& p=s.patterns[0];p.length=3;p.curves[0].linear=true;
    for(auto& v:p.curves[0].original)v=32768;
    CurveGeneration settings;settings.enabled=true;settings.probability=100;settings.deviation=100;
    settings.speed=0;s.setCurveGeneration(0,settings);
    int observed=0;s.render(t,true,false);
    for(int n=0;n<4000;++n) {
        const auto event=s.curveObservation(0).event;const double target=s.drift(0).drift();
        auto out=s.render(t,false,false);
        if(s.curveObservation(0).event!=event && s.drift(0).gain()==1) {
            const double expected=DriftProcessor::generate(32768.0/65535,target);
            check(std::abs(out.curves[0]-expected)<1e-8,"F06 Linear keeps previous Drift endpoint",out.curves[0],expected);
            ++observed;
        }
    }
    check(observed>10,"F06 enough committed endpoints",observed,10);
}
static void offCatchup() {
    DriftProcessor d;RandomDomains rng;CurveGeneration c;
    c.enabled=true;c.probability=100;c.deviation=100;d.configure(c);
    d.advance(1,0);d.commit(rng,RandomDomain::CurveA);const double before=d.drift();
    check(std::abs(before)>.001,"F06 nonzero Drift fixture");
    c.probability=0;d.configure(c);d.advance(.75,0);
    c.enabled=false;d.configure(c);
    for(int i=0;i<10;++i)d.advance(1,0);
    check(d.elapsed()==0,"F06 OFF discards uncommitted elapsed time",d.elapsed(),0);
    c.enabled=true;d.configure(c);d.commit(rng,RandomDomain::CurveA);
    check(d.drift()==before,"F06 ON has no OFF catch-up",d.drift(),before);
    d.advance(.25,0);d.commit(rng,RandomDomain::CurveA);
    const double expected=before*std::exp2(-.25/8);
    check(std::abs(d.drift()-expected)<2e-8,"F06 only new running time decays",d.drift(),expected);
    check(rng.count(RandomDomain::CurveA)==1,"F06 no hidden Curve word");
}

int main(int argc,char** argv) {
    if(argc==3&&!std::strcmp(argv[1],"characterize")){characterize(argv[2]);return failures?1:0;}
    if(argc!=2)return 2;
    if(!std::strcmp(argv[1],"f01"))restartSwing();
    else if(!std::strcmp(argv[1],"f02")){forcedAttack();memoryAndCancellation();}
    else if(!std::strcmp(argv[1],"f06-backward"))backwardSeek();
    else if(!std::strcmp(argv[1],"f06-resync"))resyncAge();
    else if(!std::strcmp(argv[1],"f06-linear"))linearDrift();
    else if(!std::strcmp(argv[1],"f06-off"))offCatchup();
    else return 2;
    std::printf("H1 %s checks=%d failures=%d\n",argv[1],checks,failures);
    return failures?1:0;
}
