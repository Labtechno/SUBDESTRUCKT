// T2-RND-01/02 — A et Q3 : une liaison protégée conserve ses réglages et son statut,
// sans réserver son paramètre de destination ni modifier les tirages historiques.
#include "TestKit.h"
#include "core/PresetOps.h"
#include "core/RandomContext.h"

#include <algorithm>
#include <array>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {
using namespace sbd;
constexpr ModSource curves[]{ModSource::TensorA, ModSource::TensorB, ModSource::TensorC, ModSource::TensorD};
constexpr RandomLinkMode modes[]{RandomLinkMode::Depths, RandomLinkMode::Rewire, RandomLinkMode::Generate};
constexpr RandomProfile profiles[]{RandomProfile::Controlled, RandomProfile::Industrial, RandomProfile::Experimental,
                                   RandomProfile::Custom};

ModRoute& add(PluginState& s, ModSource src, ParamId dest, ModSource via = ModSource::None) {
  ModRoute r;
  r.source = src;
  r.dest = dest;
  r.depth = 0.375f;
  r.via = via;
  TK_CHECK(modAdd(s.mod, r).ok);
  return s.mod.routes.back();
}

// Chaque ligne encodée contient son identifiant et les bits flottants.
// Oracle indépendant des prédicats utilisés par le générateur et de l'égalité C++.
using Evidence = std::vector<std::pair<std::string, ModInactive>>;
Evidence evidence(const PluginState& s) {
  Evidence result;
  std::istringstream input(encodeState(s, "T2-RND"));
  const auto status = modRouteStatus(s.mod);
  size_t i = 0;
  for (std::string line; std::getline(input, line);) {
    if (line.compare(0, 4, "mod ") != 0) continue;
    if (line.find("tensor.") != std::string::npos && TK_CHECK(i < status.size()))
      result.emplace_back(line, status[i]);
    ++i;
  }
  TK_CHECK(i == s.mod.routes.size());
  return result;
}

PluginState protectedOnly() {
  auto s = defaultState();
  s.bank = "factory:basic";
  s.params[ParamId::AmpDelay] = 0.25f;
  for (int i = 0; i < 4; ++i) {
    auto& source = add(s, curves[i], ParamId::WtLevel);
    source.invert = true;
    source.enabled = i != 1;
    source.locked = i == 2;
    source.depth = i == 3 ? -0.0f : -0.5f;
    auto& via = add(s, ModSource::Lfo1, ParamId::DepthOp2Op1, curves[i]);
    via.viaAmount = i == 0 ? 0.0f : i == 1 ? 0.25f : 1.0f;
    auto& both = add(s, curves[i], i == 0 ? ParamId::VoiceMode : ParamId::AmpDelay, curves[(i + 1) % 4]);
    both.polarity = ModPolarity::Free;
    both.offset = 0.25f;
    both.smoothMs = 7.5f;
    both.curve = ModCurve::Custom;
    both.numPoints = 3;
    both.px = {0, 0.375f, 1};
    both.py = {0, -0.5f, 1};
  }
  return s;
}

PluginState mixed() {
  auto s = protectedOnly();
  add(s, ModSource::Velocity, ParamId::WtLevel);
  add(s, ModSource::Lfo2, ParamId::WtX).depth = 0;
  add(s, ModSource::EnvWt, ParamId::AmpDelay);
  // Les indices changent pendant Generate. Les identifiants n'indiquent pas la position.
  std::rotate(s.mod.routes.begin(), s.mod.routes.end() - 3, s.mod.routes.end());
  return s;
}

PluginState full() {
  auto s = defaultState();
  add(s, ModSource::Velocity, ParamId::WtLevel).rate = ModRate::Audio;
  for (int i = 1; i < kMaxModRoutes; ++i) {
    auto& r = add(s, curves[i % 4], ParamId::WtLevel);
    r.depth = static_cast<float>(i) / 64;
    if (i <= 16) r.rate = ModRate::Audio;
  }
  TK_CHECK(modRouteStatus(s.mod)[16] == ModInactive::AudioRateBudget);
  auto removed = s.mod;
  removed.routes.erase(removed.routes.begin());
  TK_CHECK(modRouteStatus(removed)[15] == ModInactive::Active);
  return s;
}

void exercise(const PluginState& initial, const RandomOptions& opt) {
  const auto original = evidence(initial);
  for (bool mutate : {false, true}) {
    auto s = initial;
    const auto op = mutate ? mutateState(s, opt) : randomizeState(s, opt);
    TK_CHECK(evidence(s) == original && s.mod.nextId >= initial.mod.nextId);
    if (!op.ok || opt.intensity == 0) TK_CHECK(s == initial);
    if (!opt.includeLinks || !opt.linkNetworks[2]) TK_CHECK(s.mod == initial.mod);
    if (!opt.includeEnvelopeDelays) TK_CHECK(s.params[ParamId::AmpDelay] == initial.params[ParamId::AmpDelay]);
    for (auto id : opt.locks) TK_CHECK(s.params[id] == initial.params[id]);
    if (opt.linkMode == RandomLinkMode::Generate) {
      auto next = initial.mod.nextId;
      for (const auto& r : s.mod.routes)
        if (r.id >= initial.mod.nextId) TK_CHECK(r.id == next++);
      TK_CHECK(s.mod.nextId == next);
      if (initial.mod.routes.size() == kMaxModRoutes) TK_CHECK(s.mod == initial.mod);
    }
    TK_CHECK(op.ok);
  }
}

void combinations() {
  const auto base = mixed();
  const auto guarded = evidence(base);
  TK_CHECK(guarded.size() == 12);
  for (const auto& state : {defaultState(), base, protectedOnly(), full()})
    for (bool links : {false, true})
      for (int count : {1, 16})
        for (auto mode : modes)
          for (bool context : {false, true}) {
            RandomOptions opt;
            opt.families.fill(false);
            opt.includeLinks = links;
            opt.linkNetworks = {false, false, true};
            opt.linkMode = mode;
            opt.linkCount = count;
            opt.contextual = context;
            exercise(state, opt);
          }

  constexpr int families = static_cast<int>(RandomFamily::Count);
  for (auto profile : profiles)
    for (int f = 0; f < families + 2; ++f)
      for (bool context : {false, true}) {
        RandomOptions opt;
        opt.profile = profile;
        opt.contextual = context;
        opt.includeLinks = true;
        opt.linkNetworks.fill(true);
        opt.families.fill(f == families);
        if (f < families) opt.families[static_cast<size_t>(f)] = true;
        for (auto mode : modes) {
          opt.linkMode = mode;
          exercise(base, opt);
        }
        for (auto mode : {EvolveMode::Anchored, EvolveMode::Drift}) {
          auto s = base;
          Evolver ev;
          ev.start(s, opt, mode, 2.0f);
          ev.step(0.25);
          ev.reset();
          ev.step(0.125);
          const bool committed = ev.commit(s);
          ev.stop();
          TK_CHECK(evidence(s) == guarded && s.mod == base.mod);
          if (!committed) TK_CHECK(s == base);
          TK_CHECK(committed);
        }
      }

  for (unsigned networks = 0; networks < 8; ++networks)
    for (auto seed : {0u, 1u, 42u, 65535u})
      for (float intensity : {0.0f, 1.0f})
        for (bool delays : {false, true}) {
          auto s = base;
          s.seed = seed;
          RandomOptions opt;
          opt.families.fill(true);
          opt.includeLinks = opt.includeWavetable = true;
          opt.includeEnvelopeDelays = delays;
          opt.locks = {ParamId::WtLevel, ParamId::DepthOp2Op1};
          opt.intensity = intensity;
          for (int i = 0; i < 3; ++i) opt.linkNetworks[i] = (networks & (1u << i)) != 0;
          for (auto mode : modes) {
            opt.linkMode = mode;
            exercise(s, opt);
          }
        }
  // Refus atomique après préparation des valeurs sonores.
  RandomOptions bad;
  bad.includeLinks = true;
  bad.linkMode = static_cast<RandomLinkMode>(255);
  for (bool mutate : {false, true}) {
    auto s = base;
    const auto op = mutate ? mutateState(s, bad) : randomizeState(s, bad);
    TK_CHECK(!op.ok && s == base && evidence(s) == guarded);
  }
}

void dependencies() {
  auto s = defaultState();
  add(s, ModSource::TensorA, ParamId::Macro1).invert = true;
  add(s, ModSource::Macro1, ParamId::Macro2, ModSource::TensorB);
  add(s, ModSource::Macro2, ParamId::DepthOp2Op1);
  add(s, ModSource::Lfo1, ParamId::DepthWtOp1, ModSource::TensorC).viaAmount = 0;
  add(s, ModSource::TensorD, ParamId::WtY);  // axe inactif de la banque Saw
  for (auto purpose : {RandomContextPurpose::Variation, RandomContextPurpose::ResetInactive}) {
    auto inspect = [&](const PluginState& state, bool cascade, bool via) {
      const auto c = computeRandomContext(state, purpose);
      TK_CHECK(c.active(ParamId::Macro1) == cascade && c.active(ParamId::Macro2) == cascade);
      TK_CHECK(c.sources[static_cast<size_t>(ModSource::TensorA)] == cascade);
      TK_CHECK(c.sources[static_cast<size_t>(ModSource::TensorB)] == cascade);
      TK_CHECK(c.sources[static_cast<size_t>(ModSource::TensorC)] == via);
      TK_CHECK(!c.sources[static_cast<size_t>(ModSource::TensorD)]);
      TK_CHECK(c.modRoutes[0] == cascade && c.modRoutes[1] == cascade && c.modRoutes[2] == cascade);
      TK_CHECK(c.modRoutes[3] && !c.modRoutes[4] && c.active(ParamId::Lfo1Rate));
    };
    inspect(s, true, false);
    auto adjusted = s;
    adjusted.mod.routes[3].viaAmount = 1;
    inspect(adjusted, true, true);
    adjusted.mod.routes[0].depth = 0;
    inspect(adjusted, false, true);
    adjusted.mod.routes[0].depth = 0.5f;
    adjusted.mod.routes[0].enabled = false;
    inspect(adjusted, false, true);
  }
  auto base = mixed();
  base.params[ParamId::WtY] = 0.375f;
  RandomOptions opt;
  opt.includeLinks = true;
  opt.linkNetworks = {false, false, true};
  opt.families.fill(false);
  opt.families[static_cast<size_t>(RandomFamily::Wavetable)] = true;
  for (bool mutate : {false, true}) {
    auto changed = base;
    TK_CHECK((mutate ? mutateState(changed, opt) : randomizeState(changed, opt)).ok);
    TK_CHECK(evidence(changed) == evidence(base));
    TK_CHECK(changed.mod.routes[0].depth != base.mod.routes[0].depth && changed.mod.routes[1].depth != 0);
    TK_CHECK(changed.mod.routes[2] == base.mod.routes[2]);  // DELAY protégé
    TK_CHECK(changed.params[ParamId::WtLevel] != base.params[ParamId::WtLevel]);
    TK_CHECK(changed.params[ParamId::WtY] == (mutate ? base.params[ParamId::WtY] : paramSpec(ParamId::WtY).defaultValue));
  }
  opt.includeWavetable = true;
  auto changed = base;
  TK_CHECK(randomizeState(changed, opt).ok && changed.bank != base.bank && evidence(changed) == evidence(base));
}

void historicalCounters() {
  // Témoin T2-REF-01 avant extension de ModSource, Industrial, sans contexte, graine 42.
  constexpr std::uint64_t random[]{0x2ee, 0x44bc, 0x44d3};
  constexpr std::uint64_t mutate[]{0x2f2, 0x44c0, 0x44d5};
  for (auto mode : modes) {
    const auto index = static_cast<size_t>(mode);
    auto s = defaultState();
    s.bank = "factory:basic";
    s.seed = 42;
    s.streamCounters = {7, 11, 13};
    auto& r = add(s, ModSource::Lfo1, ParamId::WtX, ModSource::Velocity);
    r.viaAmount = 0.25f;
    r.smoothMs = 5;
    RandomOptions opt;
    opt.contextual = false;
    opt.includeLinks = true;
    opt.linkNetworks.fill(true);
    opt.linkMode = mode;
    TK_CHECK(randomizeState(s, opt).ok && s.streamCounters[0] == random[index] && evidence(s).empty());
    TK_CHECK(mutateState(s, opt).ok && s.streamCounters[1] == mutate[index] && evidence(s).empty());
  }
}
}  // namespace

void test_tensor_random() {
  int before = tk::state().failures;
  combinations();
  tk::result("T2-RND-01", tk::state().failures == before,
             "matrices vide, mixte, protégée et pleine, 17e Audio, profils, familles, modes, réseaux et graines");
  before = tk::state().failures;
  dependencies();
  historicalCounters();
  tk::result("T2-RND-02", tk::state().failures == before,
             "macros, Via, FM/CROSS, profondeur nulle, DELAY, banque et compteurs historiques");
}
