#include "test_assertions.h"
#include "../re/TENSOR/Sequencer.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include <array>
using namespace tensor;
static int failures=0,checks=0;
static void check(bool value,const char* name) {++checks;if(!value){++failures;std::printf("FAIL %s\n",name);}}
struct Result {int attacks=0,onMin=1000000,offMin=1000000,visits=0,accepted=0,emitted=0;
    std::uint64_t gate=0,pitch=0,gs=0,ps=0;};
#ifdef TENSOR_H1B_OBSERVER
static void countDecision(const Sequencer::Decision& d,const RandomDomains&,void* context) {
    auto& r=*static_cast<Result*>(context);++r.visits;
    if(d.start&&d.active&&d.accepted){++r.accepted;if(d.emitted)++r.emitted;}
}
#endif
static void setup(Sequencer& s,int length,int probability,bool mutation,bool shape) {
    for(int m=0;m<memoryCount;++m) {
        auto& p=s.patterns[m];p.length=shape?4:3;
        for(int i=0;i<p.length;++i) {
            p.steps[i]=static_cast<unsigned char>(188+i*2);
            p.articulation[i].lengthPercent=static_cast<unsigned char>(length);
            p.articulation[i].probability=static_cast<unsigned char>(probability);
        }
        if(shape){p.articulation[0].tie=true;p.steps[2]&=127;}
    }
    MutationSettings settings;settings.enabled=mutation;settings.probability=37;s.setMutation(settings);
}
static Result scene(double rate,int length,MusicalPolicy policy,int division=3,double tempo=120,
                    int swing=0,int probability=100,bool mutation=false,bool shape=false) {
    Sequencer s(rate);s.setPolicy(policy);setup(s,length,probability,mutation,shape);
    Timing timing;timing.division=division;timing.swing=swing;s.setTiming(timing);
    Transport t;t.tempo=tempo;const double dt=tempo*quarter*batchFrames/(60*rate);
    Result r;bool previous=false,seen=false;int on=0,off=0;
#ifdef TENSOR_H1B_OBSERVER
    s.decisionObserver=countDecision;s.observerContext=&r;
#endif
    for(int b=0;b*dt+1e-7<64*divisionTicks[division];++b) {
        auto out=s.render(t,b==0,false);
        if(out.gate) {
            if(!previous){++r.attacks;if(seen)r.offMin=std::min(r.offMin,off);}
            ++on;off=0;
        } else {
            if(previous){r.onMin=std::min(r.onMin,on);seen=true;}
            ++off;on=0;
        }
        previous=out.gate!=0;
    }
    r.gate=s.random().count(RandomDomain::Gate);r.pitch=s.random().count(RandomDomain::Pitch);
    r.gs=s.random().state(RandomDomain::Gate);r.ps=s.random().state(RandomDomain::Pitch);return r;
}
static void focused() {
    for(int length:{97,98,99}) {
        auto legacy=scene(48000,length,MusicalPolicy::Legacy);
        auto logical=scene(48000,length,MusicalPolicy::LogicalV1);
        check(legacy.attacks==(length==97?64:length==98?49:32),"Legacy F03 immutable reference");
        check(logical.attacks==64,"LogicalV1 F03 preserves admissible attacks");
        check(logical.onMin>=2&&logical.offMin>=2,"LogicalV1 minimum ON/OFF");
        std::printf("F03 length=%d Legacy=%d LogicalV1=%d onMin=%d offMin=%d\n",length,legacy.attacks,logical.attacks,logical.onMin,logical.offMin);
    }
    auto a=scene(44100,99,MusicalPolicy::LogicalV1,10,1000,100,37,true);
    auto b=scene(96000,99,MusicalPolicy::LogicalV1,10,1000,100,37,true);
    check(a.gate==b.gate&&a.pitch==b.pitch&&a.gs==b.gs&&a.ps==b.ps,"LogicalV1 F04 independent logical RNG");
    auto c=scene(44100,99,MusicalPolicy::Legacy,10,1000,100,37,true);
    auto d=scene(96000,99,MusicalPolicy::Legacy,10,1000,100,37,true);
    check(c.gs!=d.gs||c.ps!=d.ps,"Legacy historical multirate divergence retained");
    std::printf("F04 LogicalV1 Gate=%llu/%llu Pitch=%llu/%llu Legacy Gate=%llu/%llu Pitch=%llu/%llu\n",a.gate,b.gate,a.pitch,b.pitch,c.gate,d.gate,c.pitch,d.pitch);
}
#ifdef TENSOR_H1B_OBSERVER
struct Event {
    int memory,step,pitch;bool start,active,accepted;
    std::uint64_t gate,pitchCount,gs,ps;
    std::uint64_t ca,cb,cas,cbs,composition;
    bool operator==(const Event& b) const {return memory==b.memory&&step==b.step&&pitch==b.pitch&&start==b.start&&active==b.active&&accepted==b.accepted&&gate==b.gate&&pitchCount==b.pitchCount&&gs==b.gs&&ps==b.ps;}
};
static void observe(const Sequencer::Decision& d,const RandomDomains& r,void* context) {
    if(d.start&&!d.emitted)check(d.emittedPitch==d.heldPitch,"suppressed attack never changes emitted Pitch");
    if(d.start&&!d.allowed)check(!d.emitted,"expired event cannot attack");
    auto& rows=*static_cast<std::vector<Event>*>(context);
    rows.push_back({d.memory,d.step,d.pitch,d.start,d.active,d.accepted,r.count(RandomDomain::Gate),r.count(RandomDomain::Pitch),r.state(RandomDomain::Gate),r.state(RandomDomain::Pitch),
        r.count(RandomDomain::CurveA),r.count(RandomDomain::CurveB),r.state(RandomDomain::CurveA),r.state(RandomDomain::CurveB),r.state(RandomDomain::Composition)});
    check(r.count(RandomDomain::Composition)==0,"playback never consumes Composition");
}
static std::vector<Event> history(double rate,int division,double tempo,int swing,int probability,
                                 bool mutation,bool shape,bool actions=false,bool curves=false) {
    Sequencer s(rate);s.setPolicy(MusicalPolicy::LogicalV1);setup(s,99,probability,mutation,shape);
    Timing timing;timing.division=division;timing.swing=swing;s.setTiming(timing);
    Transport t;t.tempo=tempo;t.playing=true;
    if(actions){t.loopEnabled=true;t.loopEnd=4*quarter;}
    CurveGeneration c;c.enabled=curves;c.probability=37;c.deviation=100;s.setCurveGeneration(0,c);s.setCurveGeneration(1,c);
    std::vector<Event> rows;s.decisionObserver=observe;s.observerContext=&rows;
    int stage=0;bool reset=false;
    for(int batch=0;rows.size()<256&&batch<2000000;++batch) {
        reset=false;
        if(actions&&rows.size()>=static_cast<unsigned>((stage+1)*32)&&stage<7) {
            ++stage;
            if(stage==1){s.setGeneration(1,false);reset=true;}
            if(stage==2){s.setGeneration(1,true);reset=true;}
            if(stage==3){t.position+=8*quarter;t.barStart=std::floor(t.position/t.barLength())*t.barLength();}
            if(stage==4)s.request(15);
            if(stage==5){s.patterns[s.playPattern].steps[1]=200;s.patterns[s.playPattern].articulation[0].tie=false;}
            if(stage==6){timing.division=5;timing.swing=100;s.setTiming(timing);t.tempo=300;}
            if(stage==7){timing.division=3;timing.swing=0;s.setTiming(timing);t.tempo=120;}
        }
        s.render(t,false,reset);
        t.position+=t.tempo*quarter*batchFrames/(60*rate);
        if(actions&&t.position>=t.loopEnd)t.position=t.loopStart+std::fmod(t.position-t.loopStart,t.loopEnd-t.loopStart);
        t.barStart=std::floor((t.position+1e-7)/t.barLength())*t.barLength();
    }
    check(rows.size()>=256,"complete logical history");rows.resize(256);return rows;
}
static void multirate() {
    FILE* f=std::fopen("decision-v1.csv","w");check(f!=nullptr,"decision vectors open");if(!f)return;
    std::fputs("scene,event,memory,step,start,active,accepted,pitch,gate_count,pitch_count,gate_state,pitch_state\n",f);
    int scenes=0;
    for(int division:{3,5,10})for(double tempo:{120,1000})for(int swing:{0,100})
    for(int probability:{0,37,100})for(bool mutation:{false,true})for(bool shape:{false,true}) {
        auto ref=history(48000,division,tempo,swing,probability,mutation,shape);
        for(double rate:{22050,44100,96000}) {
            auto other=history(rate,division,tempo,swing,probability,mutation,shape);
            check(ref==other,"multirate exact Gate/Pitch events, counts, states and notes");
            if(ref!=other)std::printf("DIFF scene=%d rate=%.0f div=%d bpm=%.0f swing=%d p=%d mutation=%d shape=%d\n",scenes,rate,division,tempo,swing,probability,mutation,shape);
        }
        auto drift=history(48000,division,tempo,swing,probability,mutation,shape,false,true);
        check(ref==drift,"Curve domains cannot perturb Gate/Pitch decisions");
        for(unsigned i=0;i<ref.size();++i){const auto& e=ref[i];std::fprintf(f,"%d,%u,%d,%d,%d,%d,%d,%d,%llu,%llu,%llu,%llu\n",scenes,i,e.memory,e.step,e.start,e.active,e.accepted,e.pitch,e.gate,e.pitchCount,e.gs,e.ps);}
        ++scenes;
    }
    std::fclose(f);
    auto reference=history(48000,3,120,100,37,true,true,true);
    for(double rate:{22050,44100,96000})check(reference==history(rate,3,120,100,37,true,true,true),"matched Reset Evolving/Locked, Seek, Loop, memory, edits and live grid");
    auto quiet=history(48000,10,1000,100,0,false,true,false,true);
    auto busy=history(48000,10,1000,100,37,true,true,false,true);
    for(unsigned i=0;i<quiet.size();++i) {
        const auto& a=quiet[i];const auto& b=busy[i];
        check(a.ca==b.ca&&a.cb==b.cb&&a.cas==b.cas&&a.cbs==b.cbs&&a.composition==b.composition,
            "Gate/Pitch activity cannot perturb CurveA/CurveB/Composition streams");
    }
    std::printf("MULTIRATE scenes=%d histories=%d events_per_history=256 live_histories=4\n",scenes,scenes*5);
}
#endif
static void physical() {
    int scenes=0;
    FILE* file=std::fopen("physical-v1.csv","w");check(file!=nullptr,"physical evidence opens");if(!file)return;
    std::fputs("rate,division,tempo,swing,length,shape,slots,logical_visits_observed,accepted,emitted,suppressed,attacks,on_min,off_min,gate_count,pitch_count,gate_state,pitch_state\n",file);
    for(double rate:{22050,44100,48000,96000})for(int division:{0,3,5,10})
    for(double tempo:{120,1000})for(int swing:{0,100})for(int length:{1,97,98,99})for(bool shape:{false,true}) {
        auto r=scene(rate,length,MusicalPolicy::LogicalV1,division,tempo,swing,100,true,shape);
#ifdef TENSOR_H1B_OBSERVER
        check(r.attacks==r.emitted,"every physical edge maps to one permitted logical onset");
        check(r.accepted>=r.emitted,"physical suppression cannot create extra attacks");
#endif
        std::fprintf(file,"%.0f,%d,%.0f,%d,%d,%d,64,%d,%d,%d,%d,%d,%d,%d,%llu,%llu,%llu,%llu\n",rate,division,tempo,swing,length,shape,r.visits,r.accepted,r.emitted,r.accepted-r.emitted,r.attacks,r.onMin,r.offMin,r.gate,r.pitch,r.gs,r.ps);
        check(r.onMin>=2&&r.offMin>=2,"physical minimum ON/OFF on stable grids");
        if(r.onMin<2||r.offMin<2)std::printf("PHYSICAL rate=%.0f div=%d bpm=%.0f swing=%d length=%d shape=%d on=%d off=%d\n",rate,division,tempo,swing,length,shape,r.onMin,r.offMin);
        if(division==3&&tempo==120&&!shape)check(r.attacks==64,"all feasible consecutive attacks preserved");
        ++scenes;
    }
    std::fclose(file);
    Sequencer s(48000);check(s.policy()==MusicalPolicy::Legacy,"missing/default policy Legacy");
    s.setPolicy(MusicalPolicy::LogicalV1);setup(s,99,100,false,false);Transport t;
    s.render(t,true,false);s.setPolicy(MusicalPolicy::Legacy);
    check(s.policy()==MusicalPolicy::Legacy,"explicit policy switch/Undo value");
    check(s.render(t,false,false).gate==0,"policy switch releases Gate");
    for(double rate:{22050,44100,48000,96000})for(int probability:{0,37,100}) {
        Sequencer restart(rate);restart.setPolicy(MusicalPolicy::LogicalV1);setup(restart,99,100,true,false);
        MutationSettings mutation;mutation.enabled=true;mutation.probability=100;restart.setMutation(mutation);
        Transport clock;restart.render(clock,true,false);
        restart.patterns[0].articulation[0].probability=static_cast<unsigned char>(probability);
        restart.render(clock,false,true);
        RandomDomains expected;const bool accepted=expected.gate(probability);
        auto waiting=restart.render(clock,false,false);
        check(waiting.gate==0,"restart first low batch has no physical attack");
        check(restart.random().count(RandomDomain::Gate)==expected.count(RandomDomain::Gate),"restart consumes Gate at logical visit before emission");
        check(restart.random().count(RandomDomain::Pitch)==static_cast<unsigned>(accepted),"restart consumes Pitch at logical acceptance before emission");
        auto resumed=restart.render(clock,false,false);
        check((resumed.gate!=0)==accepted,"restart recovers one accepted first attack after two low batches");
        for(int n=0;n<10;++n)restart.render(clock,false,false);
        check(restart.random().count(RandomDomain::Gate)==expected.count(RandomDomain::Gate)&&restart.random().count(RandomDomain::Pitch)==static_cast<unsigned>(accepted),"restart deferred emission never redraws");
    }
    std::printf("PHYSICAL scenes=%d\n",scenes);
    for(double rate:{22050,44100,48000,96000})for(int from:{0,10})for(int switchBatch:{1,5,17}) {
        Sequencer live(rate);live.setPolicy(MusicalPolicy::LogicalV1);setup(live,99,100,true,false);
        Timing timing;timing.division=from;live.setTiming(timing);Transport transport;
        bool high=false,seenLow=false;int on=0,off=0;
        for(int batch=0;batch<4000;++batch) {
            if(batch==switchBatch){timing.division=from==0?10:0;timing.swing=100;live.setTiming(timing);transport.tempo=1000;}
            auto out=live.render(transport,batch==0,false);
            if(out.gate) {
                if(!high&&seenLow)check(off>=2,"live grid minimum OFF");
                ++on;off=0;
            } else {
                if(high){check(on>=2,"live grid minimum ON");seenLow=true;}
                ++off;on=0;
            }
            high=out.gate!=0;
        }
    }
}
static volatile double sink=0;
static void liveRest() {
    int cases=0;
    // Owner rule: the Rest is logical NOW; only physical OFF may wait for ON=2.
    FILE* file=std::fopen("live-rest-logical.csv","w");check(file!=nullptr,"live Rest vectors open");if(!file)return;
    std::fputs("rate,division,target,probability,event,step,start,active,accepted,pitch,gate_count,pitch_count,gate_state,pitch_state\n",file);
    for(double rate:{22050,44100,48000,96000})for(int division:{5,10})for(int target=1;target<=8;++target)for(int probability:{37,100}) {
        Sequencer s(rate);s.setPolicy(MusicalPolicy::LogicalV1);
        auto& p=s.patterns[0];p.length=3;p.steps[0]=188;p.articulation[0].tie=true;
        p.articulation[0].probability=static_cast<unsigned char>(probability);
        MutationSettings mutation;mutation.enabled=true;mutation.probability=37;s.setMutation(mutation);
#ifdef TENSOR_H1B_OBSERVER
        std::vector<Event> events;s.decisionObserver=observe;s.observerContext=&events;
#endif
        Timing timing;timing.division=division;timing.swing=100;s.setTiming(timing);
        Transport t;t.tempo=1000;int starts=0,on=0;bool wasHigh=false,edit=false;
        for(int batch=0;batch<1000;++batch) {
            if(edit){timing.swing=0;s.setTiming(timing);edit=false;}
            auto out=s.render(t,batch==0,false);const bool high=out.gate!=0;
            if(high){if(!wasHigh&&++starts==target)edit=true;++on;}
            else if(wasHigh) {
                check(on>=2,"live Swing/Rest cannot violate minimum ON");
                if(on<2)std::printf("LIVE-REST rate=%.0f div=%d onset=%d ON=%d batch=%d\n",rate,division,target,on,batch);
                on=0;
            }
            wasHigh=high;
        }
#ifdef TENSOR_H1B_OBSERVER
        for(unsigned i=0;i<events.size();++i){const auto& e=events[i];std::fprintf(file,"%.0f,%d,%d,%d,%u,%d,%d,%d,%d,%d,%llu,%llu,%llu,%llu\n",rate,division,target,probability,i,e.step,e.start,e.active,e.accepted,e.pitch,e.gate,e.pitchCount,e.gs,e.ps);}
#endif
        ++cases;
    }
    std::fclose(file);
    std::printf("LIVE-REST cases=%d\n",cases);
}
static void benchmark() {
    using Clock=std::chrono::steady_clock;
    FILE* f=std::fopen("benchmark.csv","w");check(f!=nullptr,"benchmark CSV opens");if(!f)return;
    std::fputs("rate,division,mutation,tie,policy,round,blocks,batches_per_block,mean_ns,p50_ns,p95_ns,p99_ns,max_block_mean_ns,max_sampled_batch_ns,clock_pair_mean_ns\n",f);
    double timer=0;for(int i=0;i<10000;++i){auto a=Clock::now();auto b=Clock::now();timer+=std::chrono::duration<double,std::nano>(b-a).count();}timer/=10000;
    for(double rate:{44100,48000,96000})for(int division:{3,10})for(bool mutation:{false,true})for(bool tie:{false,true})
    for(int round=0;round<3;++round)for(int order=0;order<2;++order) {
        const int policy=(order+round)%2;Sequencer s(rate);setup(s,99,37,mutation,tie);
        if(tie)for(auto& p:s.patterns){p.length=64;for(int i=0;i<p.length;++i){p.steps[i]=static_cast<unsigned char>(188+2*(i%3));p.articulation[i].tie=true;}}
        s.setPolicy(policy?MusicalPolicy::LogicalV1:MusicalPolicy::Legacy);
        Timing timing;timing.division=division;timing.swing=100;s.setTiming(timing);Transport t;t.tempo=1000;
        s.render(t,true,false);for(int i=0;i<20000;++i)sink=s.render(t,false,false).gate;
        std::vector<double> samples;double maxBatch=0;constexpr int blocks=128,batches=2048;
        for(int block=0;block<blocks;++block) {
            auto a=Clock::now();double sum=0;
            for(int i=0;i<batches;++i){auto out=s.render(t,false,false);sum+=out.gate+out.pitch;}
            auto b=Clock::now();sink=sum;samples.push_back(std::chrono::duration<double,std::nano>(b-a).count()/batches);
        }
        // Separate pass: batch maxima include two clock reads. Never mix these
        // instrumented samples with uninstrumented amortized throughput.
        for(int i=0;i<4096;++i){auto a=Clock::now();auto out=s.render(t,false,false);auto b=Clock::now();sink=out.gate;maxBatch=std::max(maxBatch,std::chrono::duration<double,std::nano>(b-a).count());}
        double mean=0;for(double n:samples)mean+=n;mean/=samples.size();std::sort(samples.begin(),samples.end());
        std::fprintf(f,"%.0f,%d,%d,%d,%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n",rate,division,mutation,tie,policy,round,blocks,batches,mean,samples[64],samples[121],samples[126],samples.back(),maxBatch,timer);
    }
    std::fclose(f);std::puts("BENCHMARK 144 paired configurations/rounds; production observer disabled required");
}
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    if(!std::strcmp(argv[1],"focused"))focused();
    else if(!std::strcmp(argv[1],"physical"))physical();
    else if(!std::strcmp(argv[1],"live-rest"))liveRest();
#ifdef TENSOR_H1B_OBSERVER
    else if(!std::strcmp(argv[1],"multirate"))multirate();
#else
    else if(!std::strcmp(argv[1],"benchmark"))benchmark();
#endif
    else return 2;
    std::printf("H1B checks=%d failures=%d\n",checks,failures);return failures?1:0;
}
