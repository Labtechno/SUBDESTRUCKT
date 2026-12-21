// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03b) — lecteur du SIGNAL FLOW. Contrat : FlowReader.h. Lectures inventoriées
// (B2-06-TELEMETRY-INVENTORY.csv, fichier FlowReader.cpp).
#include "ui/FlowReader.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "core/Parameters.h"
#include "core/Topology.h"
#include "dsp/Destruction.h"
#include "dsp/Filters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"

namespace sbd::ui {

namespace fl = sbd::r2::flow;

namespace {

int fltParam(int loc, FltOff o) { return idx(ParamId::FltWtType) + loc * static_cast<int>(FltOff::Count) + static_cast<int>(o); }
int dstParam(int loc, int slot, DstOff o) { return idx(ParamId::DstWt1Type) + (2 * loc + slot) * static_cast<int>(DstOff::Count) + static_cast<int>(o); }

float normOf(const SubdestrucktProcessor& p, int i, float v) {
  const auto& ps = p.getParameters();
  if (auto* hp = i < ps.size() ? dynamic_cast<juce::RangedAudioParameter*>(ps[i]) : nullptr) return std::isfinite(v) ? juce::jlimit(0.0f, 1.0f, hp->convertTo0to1(v)) : 0.0f;
  return 0.0f;
}

}  // namespace

float FlowReader::sceneValue(SubdestrucktProcessor& p, int op, int index, float base, float previous,
                             std::uint64_t revision, bool published) {
  if (!published) return base;
  const auto playback=p.scenePlayback();
  if (playback.revision!=revision) return previous;
  const auto& t=p.telemetry();
  if (playback.mask & (1u << op))
    return t.effective[static_cast<size_t>(index)].load(std::memory_order_relaxed);
  return publishedValue(t,index,base,true);
}

float FlowReader::ampLevel(const Telemetry& t) {
  return juce::jlimit(0.0f, 1.0f, t.envelope.load(std::memory_order_relaxed));
}

float FlowReader::publishedValue(const Telemetry& t, int index, float base, bool published) {
  const auto i = static_cast<size_t>(index);
  return published && t.modulated[i].load(std::memory_order_relaxed) != 0
             ? t.effective[i].load(std::memory_order_relaxed) : base;
}

fl::Data FlowReader::read(SubdestrucktProcessor& p, const TelemetryWatch& watch) {
  fl::Data d;
  auto& t = p.telemetry();
  const auto pv = p.parameters().values();
  const bool pub = watch.published();
  // valeur lue par le moteur : Effective si la destination est publiée modulée, sinon valeur de base
  const auto engineValue = [&](int i) {
    return publishedValue(t,i,pv.v[static_cast<size_t>(i)],pub);
  };
  const auto stage = [&](int typeId, const char* slot, int principalOff, int count) {
    fl::Stage s;
    s.slot = slot;
    const int ty = static_cast<int>(engineValue(typeId) + 0.5f);
    s.off = ty == 0;
    s.type = s.off ? juce::String("OFF") : juce::String(choiceLabel(static_cast<ParamId>(typeId), ty)).upToFirstOccurrenceOf(" ", false, false);
    if (pub) {  // Effective montrée : premier paramètre de l'étage publié modulé, principal d'abord (Cutoff, Mix)
      const auto type = static_cast<ParamId>(typeId);
      std::vector<int> cand{typeId + principalOff};
      if (filterTypeId(type) && ty == 5) cand = {idx(vowelFor(type)),idx(shiftFor(type))};
      for (int k = 0; k < count; ++k)
        if (k != principalOff) cand.push_back(typeId + k);
      for (const int i : cand)
        if (t.modulated[static_cast<size_t>(i)].load(std::memory_order_relaxed) != 0) {
          s.effParam = i;
          s.eff = normOf(p, i, t.effective[static_cast<size_t>(i)].load(std::memory_order_relaxed));
          break;
        }
    }
    return s;
  };
  for (int loc = 0; loc < 3; ++loc) {
    const bool post = engineValue(fltParam(loc, FltOff::Pos)) >= 0.5f;  // Chain.cpp : filtre avant (Pre) ou après (Post)
    const auto f = stage(fltParam(loc, FltOff::Type), "FLT", static_cast<int>(FltOff::Cutoff), static_cast<int>(FltOff::Count));
    const auto d1 = stage(dstParam(loc, 0, DstOff::Type), "DST1", static_cast<int>(DstOff::Mix), static_cast<int>(DstOff::Count));
    const auto d2 = stage(dstParam(loc, 1, DstOff::Type), "DST2", static_cast<int>(DstOff::Mix), static_cast<int>(DstOff::Count));
    auto& st = loc == 0 ? d.wt : loc == 1 ? d.fm : d.gl;
    st = post ? std::array<fl::Stage, 3>{d1, d2, f} : std::array<fl::Stage, 3>{f, d1, d2};
  }
  d.crossMode = pv.choice(ParamId::CrossAudioMode);
  d.amWtToFm = pv.choice(ParamId::CrossAmDir) == 0;
  d.crossAmount = pv[ParamId::CrossAudioAmount];
  d.balance = pv[ParamId::PerfBalance];
  d.outGainDb = pv[ParamId::OutGain];
  d.limiter = pv.flag(ParamId::OutLimiter);
  std::vector<int> fmSlots, crossSlots;
  for (const auto& r : p.currentRoutes()) {
    const int s = routeSlot(r.src, r.dst);
    if (s >= 0) (routeSlotInfo(s).kind == RouteKind::Internal ? fmSlots : crossSlots).push_back(s);
  }
  d.fmRoutes = !fmSlots.empty();
  d.crossRoutes = !crossSlots.empty();
  d.published = pub;
  d.live = watch.live();
  d.unavailable = availReason(watch.state());
  if (pub) {
    d.note = t.currentNote.load(std::memory_order_relaxed);
    d.gate = t.gate.load(std::memory_order_relaxed);
    d.env = ampLevel(t);
    d.wtPos = {normOf(p, idx(ParamId::WtX), t.wtX.load(std::memory_order_relaxed)), normOf(p, idx(ParamId::WtY), t.wtY.load(std::memory_order_relaxed)),
               normOf(p, idx(ParamId::WtZ), t.wtZ.load(std::memory_order_relaxed))};
    for (const int s : fmSlots) d.fmDepth = std::max(d.fmDepth, std::fabs(t.effectiveDepth[static_cast<size_t>(s)].load(std::memory_order_relaxed)) / 8.0f);
    for (const int s : crossSlots) {
      const auto& spec = paramSpec(routeSlotInfo(s).depthParam);
      const float range = std::max(std::fabs(spec.minValue), std::fabs(spec.maxValue));
      d.crossDepth = std::max(d.crossDepth, std::fabs(t.effectiveDepth[static_cast<size_t>(s)].load(std::memory_order_relaxed)) / std::max(1e-6f, range));
    }
    d.fmDepth = std::isfinite(d.fmDepth) ? juce::jlimit(0.0f, 1.0f, d.fmDepth) : 0.0f;
    d.crossDepth = std::isfinite(d.crossDepth) ? juce::jlimit(0.0f, 1.0f, d.crossDepth) : 0.0f;
    if (t.transitionPhase.load(std::memory_order_relaxed) != 0)
      for (int s = 0; s < kMaxRoutes; ++s) {
        const float g = t.edgeGain[static_cast<size_t>(s)].load(std::memory_order_relaxed);
        if (g > 0.0f && g < 0.999f) (routeSlotInfo(s).kind == RouteKind::Internal ? d.fmFade : d.crossFade) = true;
      }
    const auto effN = [&](ParamId id) -> std::optional<float> {
      const int i = idx(id);
      if (t.modulated[static_cast<size_t>(i)].load(std::memory_order_relaxed) == 0) return std::nullopt;
      return normOf(p, i, t.effective[static_cast<size_t>(i)].load(std::memory_order_relaxed));
    };
    d.balanceEff = effN(ParamId::PerfBalance);
    d.crossAmountEff = effN(ParamId::CrossAudioAmount);
    d.outGainEff = effN(ParamId::OutGain);
  }
  const float pk = std::max(t.peakL.load(std::memory_order_relaxed), t.peakR.load(std::memory_order_relaxed));
  if (d.live) {
    d.peakDb = pk > 1e-6f ? juce::Decibels::gainToDecibels(pk) : -120.0f;
    const auto L = t.limiterHits.load(std::memory_order_relaxed), E = t.elpHits.load(std::memory_order_relaxed), C = t.outputClampHits.load(std::memory_order_relaxed);
    if (primed_) {
      d.limHit = L != lim_;
      d.elpHit = E != elp_;
      d.clipHit = C != clip_;
    }
    lim_ = L;
    elp_ = E;
    clip_ = C;
    primed_ = true;
  }
  // TEL-05 : trois états distincts, chacun de sa seule source, mêmes libellés qu'AUTONOMOUS STATES
  static const char* const tn[] = {"never observed", "STOPPED", "PLAYING"};
  d.transportKey = nomenclatureText("perf.auth.transport", nomen::kOut, "Transport");
  d.executionKey = nomenclatureText("perf.auth.exec", nomen::kOut, juce::String::fromUTF8("Exécution"));
  d.outputKey = "Output";
  d.transport = juce::String::fromUTF8(tn[juce::jlimit(0, 2, t.transportState.load(std::memory_order_relaxed))]) +
                (t.offline.load(std::memory_order_relaxed) ? "  " + nomenclatureText("state.render", nomen::kState, juce::String::fromUTF8("hors temps réel (transport)"))
                                                           : juce::String());
  d.authorized = t.autonomyAuthorized.load(std::memory_order_relaxed);
  d.execution = d.authorized ? nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autorisée"))
                             : (t.autonomyLatched.load(std::memory_order_relaxed) ? nomenclatureText("state.revoked", nomen::kState, juce::String::fromUTF8("révoquée (Panic)"))
                                                                                  : nomenclatureText("state.suspended", nomen::kState, "suspendue"));
  d.output = !d.live ? juce::String(kTelNoData) : (pk > 1e-6f ? juce::String("SIGNAL") : juce::String("SILENCE"));
  return d;
}

}  // namespace sbd::ui
