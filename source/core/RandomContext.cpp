#include "RandomContext.h"
#include "WtAssets.h"
#include "../dsp/Filters.h"
#include "../dsp/Destruction.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <mutex>

namespace sbd {
namespace {
using Mask = std::array<bool, kNumParams>;
constexpr ParamId levels[] = {ParamId::WtLevel, ParamId::Op1Level, ParamId::Op2Level, ParamId::Op3Level, ParamId::Op4Level};
constexpr ParamId tunes[] = {ParamId::Op1Tune, ParamId::Op2Tune, ParamId::Op3Tune, ParamId::Op4Tune};
constexpr ParamId filters[] = {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType};
constexpr ParamId dsts[] = {ParamId::DstWt1Type, ParamId::DstWt2Type, ParamId::DstFm1Type, ParamId::DstFm2Type, ParamId::DstGl1Type, ParamId::DstGl2Type};
bool starts(const char* x, const char* p) { return std::strncmp(x, p, std::strlen(p)) == 0; }
bool usesVia(const ModRoute& r) { return r.via != ModSource::None && r.viaAmount != 0; }
ParamId at(ParamId p, int off) { return static_cast<ParamId>(idx(p) + off); }
int zDomain(int t) { return t == 0 ? -1 : t == 1 ? 3 : t <= 3 ? 1 : 0; }
using BankAxes = WtAxisCapabilities;
BankAxes axes(const PluginState& s) {
  // Content IDs are immutable. Analyse actual prepared waves, so DC/gain-only raw differences do not count.
  static std::mutex mutex;
  static std::map<std::string, BankAxes> cache;
  std::lock_guard<std::mutex> lock(mutex);
  const auto found = cache.find(s.bank);
  if (found != cache.end()) return found->second;
  auto b = resolveBank(s.bank);
  if (!b && !s.bankRaw.empty()) {
    std::string error;
    b = WtBank::build(s.bank, s.bankName, s.bankNx, s.bankNy, s.bankRaw, WtBank::Options{}, error);
  }
  if (!b) return {}; // malformed/unresolved states are rejected by the creative transaction beforehand
  const auto a = wavetableAxisCapabilities(*b);
  // Bound the analysis cache; it contains only flags, never retains a wavetable or its sample buffers.
  if (cache.size() >= 256) cache.clear();
  cache.emplace(s.bank, a);
  return a;
}
struct Analysis {
  const PluginState& s;
  BankAxes bank;
  Mask varying{};
  std::vector<ModInactive> modStatus;
  std::array<bool, kNumModSources> possible{};
  std::array<bool, kNumNodes> node{};
  bool wtOutput = true, fmOutput = true, wtBalance = true, fmBalance = true, wtInput = false, fmInput = false;
  bool chain[3]{};
  explicit Analysis(const PluginState& state) : s(state), bank(axes(state)), modStatus(modRouteStatus(state.mod)) {
    // TENSOR A–D sont des entrées externes possibles sur la durée d'une note,
    // indépendamment du transport courant. Seuls Y2 et les macros dépendent de l'état.
    possible.fill(true);
    possible[static_cast<size_t>(ModSource::None)] = false;
    for (int slot=0;slot<6;++slot)
      possible[static_cast<size_t>(static_cast<int>(ModSource::Y2Wt1)+slot)] = choice(dsts[slot]) == 7;
    for (int m = 0; m < 4; ++m) possible[static_cast<size_t>(static_cast<int>(ModSource::Macro1) + m)] = p(at(ParamId::Macro1, m)) != 0;
    // Macro dependencies are acyclic in a valid state. MIDI sources are considered over a whole played note.
    for (int pass = 0; pass < 6; ++pass) for (size_t i = 0; i < s.mod.routes.size(); ++i) {
      const auto& r = s.mod.routes[i];
      if (effectiveMod(i)) {
        varying[static_cast<size_t>(idx(r.dest))] = true;
        if (idx(r.dest) >= idx(ParamId::Macro1) && idx(r.dest) <= idx(ParamId::Macro4))
          possible[static_cast<size_t>(static_cast<int>(ModSource::Macro1) + idx(r.dest) - idx(ParamId::Macro1))] = true;
      }
    }
    wtBalance = p(ParamId::PerfBalance) < 1 || var(ParamId::PerfBalance);
    fmBalance = p(ParamId::PerfBalance) > -1 || var(ParamId::PerfBalance);
    if (choice(ParamId::CrossAudioMode) == 1 && !var(ParamId::CrossAudioAmount)) {
      wtOutput = p(ParamId::CrossAudioAmount) < 1;
      fmOutput = p(ParamId::CrossAudioAmount) > 0;
    }
    for (const auto& r : s.routes) if (edgeActive(r)) {
      if (r.dst == kPortWtZ) varying[static_cast<size_t>(idx(ParamId::WtZ))] = true;
      if (r.dst == kPortWtChar) varying[static_cast<size_t>(idx(ParamId::WtChar))] = true;
    }
    wtInput = nonzero(ParamId::WtLevel);
    for (const auto& r : s.routes) if (r.dst == kPortWtLevel && edgeActive(r)) wtInput = true;
    node[0] = wtOutput && wtBalance && wtInput;
    for (int n = 1; n <= 4; ++n) {
      const bool audible = enabled(n) && p(at(tunes[n-1], 9)) < .5 && nonzero(levels[n]);
      fmInput = fmInput || audible;
      node[static_cast<size_t>(n)] = fmOutput && fmBalance && audible;
    }
    for (int pass = 0; pass < kNumNodes + 2; ++pass) {
      for (const auto& r : s.routes) if (edgeActive(r) && node[static_cast<size_t>(portNode(r.dst))]) node[static_cast<size_t>(r.src)] = true;
      if (node[kNodeBUS]) for (int n = 1; n <= 4; ++n)
        if (enabled(n) && nonzero(at(ParamId::CrossBusW1, n-1))) node[static_cast<size_t>(n)] = true;
      if (node[0] && choice(ParamId::WtSync) != 0 && choice(ParamId::WtSyncSrc) > 0)
        node[static_cast<size_t>(choice(ParamId::WtSyncSrc))] = true;
      for (int n = 1; n <= 4; ++n) if (node[static_cast<size_t>(n)] && p(at(tunes[n-1], 15)) >= .5) node[0] = true;
    }
    chain[0] = wtOutput && ((wtBalance && wtInput) || generated(0));
    chain[1] = fmOutput && ((fmBalance && fmInput) || generated(1));
    chain[2] = chain[0] || chain[1] || generated(2);
  }
  double p(ParamId id) const { return s.params[id]; }
  int choice(ParamId id) const { return s.params.choice(id); }
  bool var(ParamId id) const { return varying[static_cast<size_t>(idx(id))]; }
  bool nonzero(ParamId id) const { return p(id) != 0 || var(id); }
  bool enabled(int n) const { return n == 0 || n == kNodeBUS || p(at(tunes[n-1], 10)) >= .5; }
  bool effectiveMod(size_t i) const {
    const auto& r = s.mod.routes[i];
    if (!soundIndex(idx(r.dest)) || modStatus[i] != ModInactive::Active || r.depth == 0) return false;
    if (!possible[static_cast<size_t>(r.source)]) {
      // A zero macro may still contribute through inversion, an offset, or a custom curve's origin.
      const float origin = r.invert ? 1.f : 0.f;
      const float shaped = evalModCurve(r, origin) + (r.polarity == ModPolarity::Free ? r.offset : 0.f);
      if (shaped == 0) return false;
    }
    if (usesVia(r) && r.viaAmount == 1 && !possible[static_cast<size_t>(r.via)]) return false;
    return true;
  }
  bool portUseful(int port) const {
    if (port == kPortWtX) return bank.x;
    if (port == kPortWtY) return bank.y;
    if (port == kPortWtZ) return choice(ParamId::WtZAType) != 0 || choice(ParamId::WtZBType) != 0;
    return true;
  }
  bool edgeAllowed(const Route& r) const {
    if (!r.enabled || !enabled(r.src) || !enabled(portNode(r.dst)) || !portUseful(r.dst)) return false;
    const auto kind = routeSlotInfo(routeSlot(r.src, r.dst)).kind;
    if (kind == RouteKind::Internal) return true;
    if (!nonzero(ParamId::CrossMaster)) return false;
    if (kind == RouteKind::CrossForward) return choice(ParamId::CrossDir) != 2 && nonzero(ParamId::CrossFwd);
    return choice(ParamId::CrossDir) != 1 && nonzero(ParamId::CrossRev);
  }
  bool edgeActive(const Route& r) const { return edgeAllowed(r) && nonzero(routeSlotInfo(routeSlot(r.src,r.dst)).depthParam); }
  bool generated(int location) const {
    const auto f = filters[location];
    if (choice(f) != 0 && nonzero(at(f, static_cast<int>(FltOff::Mix)))) {
      if (choice(at(f, static_cast<int>(FltOff::Exc))) != 0 && nonzero(at(f, static_cast<int>(FltOff::ExcLevel)))) return true;
      if (p(at(f, static_cast<int>(FltOff::Arm))) >= .5) return true;
    }
    for (int k = 0; k < 2; ++k) {
      const auto d = dsts[location*2+k];
      if (choice(d) == 0 || !nonzero(at(d, static_cast<int>(DstOff::Mix)))) continue;
      if (p(at(d, static_cast<int>(DstOff::Arm))) >= .5) return true;
      for (const auto& cap : s.captures) if (cap.slot == location*2+k &&
          ((cap.kind == 0 && choice(d) == 6) || (cap.kind == 1 && choice(d) == 8))) return true;
    }
    return false;
  }
};
} // namespace

RandomContext computeRandomContext(const PluginState& s, RandomContextPurpose purpose) {
  Analysis a(s);
  const bool resetting = purpose == RandomContextPurpose::ResetInactive;
  RandomContext result;
  auto& used = result.parameters;
  auto put = [&](ParamId id, bool yes = true) { used[static_cast<size_t>(idx(id))] = yes; };
  auto group = [&](const char* name, bool yes) {
    for (int i = 0; i < kNumSoundParams; ++i) if (std::strcmp(paramSpec(i).group, name) == 0) used[static_cast<size_t>(i)] = yes;
  };
  group("wt", a.node[0]);
  put(ParamId::WtLevel, a.wtOutput && a.wtBalance); // an eligible zero level may bring a branch into the mix
  for (auto id : {ParamId::WtX, ParamId::WtXBound, ParamId::WtXMorph}) put(id, a.node[0] && a.bank.x);
  for (auto id : {ParamId::WtY, ParamId::WtYBound, ParamId::WtYMorph}) put(id, a.node[0] && a.bank.y);
  // The DSP's spectral reader switch is global, even on an axis with one row/column.
  if (resetting && a.node[0] && a.bank.waves > 1)
    for (auto id : {ParamId::WtXMorph, ParamId::WtYMorph})
      if (a.choice(id) == 2) put(id);
  const int za = a.choice(ParamId::WtZAType), zb = a.choice(ParamId::WtZBType);
  const bool zMaster = a.nonzero(ParamId::WtZ);
  const bool az = za != 0 && zMaster && a.nonzero(ParamId::WtZADepth);
  const bool bz = zb != 0 && zMaster && a.nonzero(ParamId::WtZBDepth);
  const bool spectral = ((a.choice(ParamId::WtXMorph) == 2 || a.choice(ParamId::WtYMorph) == 2) && a.bank.waves > 1) ||
                        (az && za >= 4) || (bz && zb >= 4);
  put(ParamId::WtInterp, a.node[0] && !spectral);
  put(ParamId::WtPhase, a.node[0] && a.choice(ParamId::WtPhaseMode) == 2);
  put(ParamId::WtSyncSrc, a.node[0] && a.choice(ParamId::WtSync) != 0);
  put(ParamId::WtCharMode, a.node[0] && a.nonzero(ParamId::WtChar));
  put(ParamId::WtZ, a.node[0] && (za || zb));
  put(ParamId::WtZADepth, a.node[0] && za != 0 && zMaster);
  put(ParamId::WtZBDepth, a.node[0] && zb != 0 && zMaster);
  put(ParamId::WtZACurve, a.node[0] && az);
  put(ParamId::WtZBCurve, a.node[0] && bz);
  put(ParamId::WtZAShape, a.node[0] && az && za >= 4);
  put(ParamId::WtZBShape, a.node[0] && bz && zb >= 4);
  put(ParamId::WtZOrder, a.node[0] && az && bz && zDomain(za) == zDomain(zb));
  put(ParamId::WtZFund, a.node[0] && ((az && za >= 3) || (bz && zb >= 3)));
  put(ParamId::WtZGain, a.node[0] && (az || bz));
  bool anyOperator = false, anyCharacter = false, feedback = false;
  for (int n = 1; n <= 4; ++n) {
    const auto t = tunes[n-1]; const bool live = a.node[static_cast<size_t>(n)] && a.enabled(n);
    group(("op" + std::to_string(n)).c_str(), live);
    put(levels[n], a.fmOutput && a.fmBalance && a.enabled(n) && a.p(at(t,9)) < .5);
    put(at(t,8), a.fmOutput && a.fmBalance && a.enabled(n) && a.p(at(t,9)) < .5 && a.nonzero(levels[n])); // pan only audio
    put(at(t,1), live && a.choice(t) == 1);
    static constexpr ParamId ratio[] = {ParamId::Op1Ratio,ParamId::Op2Ratio,ParamId::Op3Ratio,ParamId::Op4Ratio};
    put(ratio[n-1], live && a.choice(t) == 0);
    put(at(t,6), live && a.choice(at(t,5)) == 8 && a.bank.x);
    put(at(t,7), live && a.choice(at(t,5)) == 8 && a.bank.y);
    bool incoming = false, outgoing = a.node[kNodeBUS] && a.nonzero(at(ParamId::CrossBusW1,n-1));
    for (const auto& r : s.routes) if (a.edgeActive(r)) {
      if (r.dst == n) incoming = true;
      if (r.src == n && a.node[static_cast<size_t>(portNode(r.dst))]) outgoing = true;
    }
    put(at(t,13), live && outgoing); put(at(t,14), live && incoming);
    anyOperator = anyOperator || live; anyCharacter = anyCharacter || (live && a.nonzero(at(t,11)));
  }
  group("fm", anyOperator);
  put(ParamId::FmCharMaster, anyCharacter);
  put(ParamId::FmVolume, a.fmOutput && a.fmBalance && a.fmInput);
  put(ParamId::PerfBalance, a.wtInput || a.fmInput);
  put(ParamId::OutGain, a.chain[2]);
  put(ParamId::OutLimiter, a.chain[2]);
  put(ParamId::OutCeiling, a.chain[2] && a.p(ParamId::OutLimiter) >= .5);
  bool forward = false, reverse = false, bus = a.node[kNodeBUS];
  for (const auto& r : s.routes) {
    const auto& info = routeSlotInfo(routeSlot(r.src,r.dst));
    const bool target = r.enabled && a.node[static_cast<size_t>(portNode(r.dst))] && a.enabled(r.src) && a.portUseful(r.dst);
    put(info.depthParam, target && a.edgeAllowed(r)); // permits a selected depth to revive an existing zero edge
    if (target && info.kind == RouteKind::CrossForward) forward = true;
    if (target && info.kind == RouteKind::CrossReverse) reverse = true;
    if (target && a.edgeActive(r) && r.cls == CausalClass::Delayed) feedback = true;
  }
  put(ParamId::FmFbMode, feedback);
  put(ParamId::CrossMaster, forward || reverse); put(ParamId::CrossDir, forward || reverse);
  put(ParamId::CrossFwd, forward && a.nonzero(ParamId::CrossMaster) && a.choice(ParamId::CrossDir) != 2);
  put(ParamId::CrossRev, reverse && a.nonzero(ParamId::CrossMaster) && a.choice(ParamId::CrossDir) != 1);
  put(ParamId::CrossBusMode, bus);
  for (int n=1;n<=4;++n) put(at(ParamId::CrossBusW1,n-1), bus && a.enabled(n));
  bool wtFreq = false;
  for (const auto& r : s.routes) if (r.dst == kPortWtFreq && a.edgeActive(r)) wtFreq = true;
  put(ParamId::CrossWtFreqMode, a.node[0] && wtFreq);
  // A crossfade that mutes the only populated input still controls the output.
  const bool crossInput = resetting ? ((a.wtBalance && a.wtInput) || (a.fmBalance && a.fmInput) || a.generated(0) || a.generated(1))
                                    : (a.chain[0] || a.chain[1]);
  put(ParamId::CrossAudioMode, crossInput);
  put(ParamId::CrossAudioAmount, crossInput && a.choice(ParamId::CrossAudioMode) != 0);
  put(ParamId::CrossAmDir, crossInput && a.choice(ParamId::CrossAudioMode) == 3 && a.nonzero(ParamId::CrossAudioAmount));

  for (int location = 0; location < 3; ++location) {
    const auto f = filters[location]; const int type = a.choice(f);
    auto fp = [&](FltOff off) { return at(f,static_cast<int>(off)); };
    auto add = [&](std::initializer_list<FltOff> list) { for (auto off:list) put(fp(off)); };
    const bool output = location == 0 ? a.wtOutput : location == 1 ? a.fmOutput : true;
    const bool signal = a.chain[location];
    put(f, output); // type may select an excitation-capable filter even on a silent branch
    if (type == 0 || !output) continue;
    put(fp(FltOff::Exc)); put(fp(FltOff::ExcLevel), a.choice(fp(FltOff::Exc)) != 0);
    if (!signal) continue;
    add({FltOff::Mix,FltOff::Out});
    // At dry mix, filter Out still multiplies the signal; PRE/POST matters around nonlinear FX.
    if (resetting && a.nonzero(fp(FltOff::Out))) put(fp(FltOff::Pos));
    if (!a.nonzero(fp(FltOff::Mix))) continue;
    add({FltOff::Pos,FltOff::Stereo});
    put(fp(FltOff::Spread), a.choice(fp(FltOff::Stereo)) == 1);
    switch(type) {
      case 1: add({FltOff::F1Mode,FltOff::Cutoff,FltOff::Res,FltOff::Key}); break;
      case 2:
        add({FltOff::CombFb});
        if (a.nonzero(fp(FltOff::CombFb))) {
          add({FltOff::Cutoff,FltOff::CombDamp,FltOff::Key});
          put(fp(FltOff::Detune), a.choice(fp(FltOff::Stereo)) == 1);
        } else put(fp(FltOff::Spread),false);
        break;
      case 3: add({FltOff::F3Mode,FltOff::Cutoff,FltOff::Res,FltOff::Key,FltOff::Drive,FltOff::Bias,FltOff::Char}); break;
      case 5:
        put(vowelFor(f)); put(shiftFor(f)); add({FltOff::Res,FltOff::Key}); break;
      case 4:
        add({FltOff::Cutoff,FltOff::Key,FltOff::Modal,FltOff::Modes,FltOff::Decay,FltOff::Damp,FltOff::Bright,FltOff::Inharm});
        put(fp(FltOff::Freeze), a.p(fp(FltOff::Arm)) >= .5); break;
    }
  }
  for (int slot = 0; slot < 6; ++slot) {
    const auto d = dsts[slot]; const int type=a.choice(d); const int location=slot/2;
    auto dp=[&](DstOff off){return at(d,static_cast<int>(off));};
    put(d,a.chain[location]);
    if(type==0 || !a.chain[location]) continue;
    put(dp(DstOff::Mix)); put(dp(DstOff::Out));
    if(!a.nonzero(dp(DstOff::Mix))) continue;
    static const int first[]={0,4,10,15,23,29,35,42,49}, count[]={0,6,5,8,6,6,7,7,7};
    if(type>0 && type<=8) for(int off=first[type];off<first[type]+count[type];++off) put(at(d,off));
    if(type==4) {
      put(dp(DstOff::S1Freq),a.choice(dp(DstOff::S1Mode))==0);
      put(dp(DstOff::S1Carrier),a.choice(dp(DstOff::S1Mode))==0);
      put(dp(DstOff::S1Shift),a.choice(dp(DstOff::S1Mode))==1);
    }
    if(type==5) {
      if(!a.nonzero(dp(DstOff::N2Fb))) for(auto off:{DstOff::N2Delay,DstOff::N2Damp,DstOff::N2Bias,DstOff::N2Res}) put(dp(off),false);
      put(dp(DstOff::N2SelfOsc),a.p(dp(DstOff::Arm))>=.5);
    }
    if(type==6) put(at(ParamId::DstWt1D2FbMode,slot));
  }
  auto sourceParameters = [&] {
    for(int i=0;i<kNumSoundParams;++i) {
      const auto id=static_cast<ParamId>(i); const auto& spec=paramSpec(i); ModSource source=ModSource::None;
      if(starts(spec.group,"env.") || starts(spec.group,"lfo")) modSourceFromName(spec.group,source);
      else if(std::strcmp(spec.group,"random")==0) {
        if(starts(spec.stableId,"chaos.")) source=ModSource::Chaos;
        else source = id == ParamId::RndHoldRate ? ModSource::RandomHold : ModSource::RandomSmooth;
      } else if(std::strcmp(spec.group,"follower")==0) {
        if(starts(spec.stableId,"fol1.")) source=ModSource::Follower1;
        if(starts(spec.stableId,"fol2.")) source=ModSource::Follower2;
        if(starts(spec.stableId,"fol3.")) source=ModSource::Follower3;
      }
      // Les courbes TENSOR n'ont aucune commande dans le registre des paramètres.
      if (source != ModSource::None && !isTensorSource(source))
        put(id, result.sources[static_cast<size_t>(source)]);
      if(starts(spec.group,"lfo") && used[static_cast<size_t>(i)]) {
        ParamId sync; if(findParam(std::string(spec.group)+".sync",sync)) {
          if(std::string(spec.stableId)==std::string(spec.group)+".rate") put(id,a.p(sync)<.5);
          if(std::string(spec.stableId)==std::string(spec.group)+".div") put(id,a.p(sync)>=.5);
        }
      }
    }
  };
  // Whole-note fixed point includes indirect modulation of another envelope/LFO, macro and Y2 detector.
  result.sources[static_cast<size_t>(ModSource::EnvAmp)] = a.chain[2];
  for(int pass=0;pass<kNumModSources;++pass) {
    const auto previous = result.sources;
    sourceParameters();
    for(size_t i=0;i<s.mod.routes.size();++i) if(a.effectiveMod(i)) {
      const auto& r=s.mod.routes[i];
      if(!result.active(r.dest)) continue;
      result.sources[static_cast<size_t>(r.source)]=true;
      // À 0 %, la Via protège encore la liaison, mais elle ne module plus la destination.
      if (usesVia(r)) result.sources[static_cast<size_t>(r.via)] = true;
    }
    for(int m=0;m<4;++m) put(at(ParamId::Macro1,m),result.sources[static_cast<size_t>(static_cast<int>(ModSource::Macro1)+m)]);
    for(int slot=0;slot<6;++slot) if(a.choice(dsts[slot])==7 && a.chain[slot/2] &&
        result.sources[static_cast<size_t>(static_cast<int>(ModSource::Y2Wt1)+slot)]) {
      for(auto off:{DstOff::Y2Attack,DstOff::Y2Release,DstOff::Y2Sens,DstOff::Y2Curve,DstOff::Y2Hold,DstOff::Y2Detect}) put(at(dsts[slot],static_cast<int>(off)));
    }
    if (result.sources == previous) break;
  }
  sourceParameters();
  for(size_t i=0;i<s.mod.routes.size();++i) result.modRoutes.push_back(a.effectiveMod(i) && result.active(s.mod.routes[i].dest));
  return result;
}

bool randomConnectionRelevant(const PluginState& s,int src,int dst) {
  const int slot=routeSlot(src,dst); if(slot<0) return false;
  PluginState probe=s;
  const auto& info=routeSlotInfo(slot);
  if(std::none_of(probe.routes.begin(),probe.routes.end(),[&](const Route& r){return r.src==src&&r.dst==dst;})) {
    Route r; r.id=probe.nextRouteId++; r.src=src; r.dst=dst; probe.routes.push_back(r);
  }
  // A nonzero probe makes the new edge's source reachable without changing any saved state.
  probe.params[info.depthParam]=paramSpec(info.depthParam).maxValue*.1f;
  return computeRandomContext(probe).active(info.depthParam);
}
} // namespace sbd
