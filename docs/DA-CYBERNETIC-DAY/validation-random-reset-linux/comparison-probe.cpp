#include <cstdio>
#include "core/PresetOps.h"
int main() {
  for (int fixture = 0; fixture < 8; ++fixture) {
    auto s = sbd::defaultState();
    s.bank = fixture % 2 ? "factory:basic" : "factory:saw";
    s.seed = 0x47A31B03ULL + static_cast<unsigned>(fixture);
    s.streamCounters = {17, 29, 41};
    s.params[sbd::ParamId::WtX] = .37f;
    s.params[sbd::ParamId::WtY] = .63f;
    s.params[sbd::ParamId::AmpDelay] = .75f;
    s.params[sbd::ParamId::EnvAux1Attack] = .72f;
    s.params[sbd::ParamId::Lfo4Rate] = 8.25f;
    sbd::RandomOptions o;
    o.locks.insert(sbd::ParamId::WtFine);
    o.families[static_cast<size_t>(sbd::RandomFamily::Destruction)] = false;
    if (fixture < 2) {
      o.contextual = false;
      const auto r = sbd::randomizeState(s, o);
      std::printf("random-context-off fixture %d ok=%d changed=%d inactive=%d\n",fixture,r.ok,r.changed,r.skippedInactive);
    } else if (fixture < 6) {
      o.contextual = fixture < 4;
      const auto r = sbd::mutateState(s, o);
      std::printf("mutate fixture %d ok=%d changed=%d inactive=%d\n",fixture,r.ok,r.changed,r.skippedInactive);
    } else {
      sbd::Evolver e;
      e.start(s,o,fixture==6?sbd::EvolveMode::Anchored:sbd::EvolveMode::Drift,.5f);
      for(int k=0;k<37;++k) e.step(1./30.);
      const bool ok=e.commit(s);
      std::printf("evolve fixture %d ok=%d counter=%llu\n",fixture,ok,static_cast<unsigned long long>(e.counter()));
    }
    std::printf("%s\n",sbd::encodeState(s,"random-reset-baseline",sbd::StateScope::Daw).c_str());
  }
}
