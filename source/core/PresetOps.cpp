#include "PresetOps.h"
#include "RandomContext.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

#include "../dsp/Rng.h"
#include "../dsp/WtBank.h"

namespace sbd {

namespace {
bool startsWith(const char* s, const char* p) { return std::strncmp(s, p, std::strlen(p)) == 0; }
double profileScale(RandomProfile p) noexcept {
  switch (p) {
    case RandomProfile::Controlled: return 0.3;
    case RandomProfile::Industrial: return 0.6;
    default: return 1.0;
  }
}
bool logDomain(const ParamSpec& s) noexcept { return (s.domain == Domain::Oct || s.domain == Domain::Time) && s.minValue > 0.0f; }
// MM-2 : durée dont la plage commence à 0 (attaques) : 0 à 1 ms sur le premier 1/32 de la course, puis logarithmique
constexpr double kZeroTimeFloor = 0.001, kZeroTimeKnee = 1.0 / 32.0;
bool zeroFloorTime(const ParamSpec& s) noexcept { return s.domain == Domain::Time && s.minValue <= 0.0f && s.maxValue > kZeroTimeFloor; }
// position normalisée [0,1] dans le domaine du paramètre (logarithmique pour fréquences/durées)
double toNorm(const ParamSpec& s, double v) noexcept {
  if (logDomain(s)) return std::log(v / s.minValue) / std::log(s.maxValue / s.minValue);
  if (zeroFloorTime(s)) {
    if (v <= kZeroTimeFloor) return std::max(0.0, v) / kZeroTimeFloor * kZeroTimeKnee;
    return kZeroTimeKnee + (1.0 - kZeroTimeKnee) * std::log(v / kZeroTimeFloor) / std::log(s.maxValue / kZeroTimeFloor);
  }
  return (v - s.minValue) / (s.maxValue - s.minValue);
}
double fromNorm(const ParamSpec& s, double n) noexcept {
  n = std::min(1.0, std::max(0.0, n));
  if (logDomain(s)) return s.minValue * std::pow(s.maxValue / s.minValue, n);
  if (zeroFloorTime(s)) {
    if (n <= kZeroTimeKnee) return n / kZeroTimeKnee * kZeroTimeFloor;
    return kZeroTimeFloor * std::pow(s.maxValue / kZeroTimeFloor, (n - kZeroTimeKnee) / (1.0 - kZeroTimeKnee));
  }
  return s.minValue + n * (s.maxValue - s.minValue);
}
bool envelopeDelay(ParamId id) noexcept {
  return id == ParamId::AmpDelay || id == ParamId::EnvWtDelay || id == ParamId::EnvFmDelay ||
         id == ParamId::EnvAux1Delay || id == ParamId::EnvAux2Delay;
}
int depthSlot(ParamId id) noexcept {
  for (int s = 0; s < kMaxRoutes; ++s) if (routeSlotInfo(s).depthParam == id) return s;
  return -1;
}
int linkNetwork(int slot) noexcept { return routeSlotInfo(slot).kind == RouteKind::Internal ? 0 : 1; }
bool destinationProtected(ParamId id, const RandomOptions& opt) {
  return opt.locks.count(id) || (!opt.includeEnvelopeDelays && envelopeDelay(id));
}
bool eligible(ParamId id, const RandomOptions& opt, bool evolveLinks = false) {
  const auto& s = paramSpec(id);
  if (!s.randomizable || destinationProtected(id, opt)) return false;
  // Préserver le départ des cinq enveloppes par défaut, y compris les délais déjà non nuls.
  // Le même filtre s'applique à Randomize, Mutate et à la liste active d'Evolve.
  // Les quantités des liaisons ne passent jamais par les familles de paramètres ordinaires :
  // Randomize/Mutate les traitent une fois via randomLinks ; Evolve ne dose que les réseaux choisis.
  const int slot = depthSlot(id);
  if (slot >= 0) return evolveLinks && opt.includeLinks && opt.linkNetworks[static_cast<size_t>(linkNetwork(slot))];
  for (int f = 0; f < static_cast<int>(RandomFamily::Count); ++f)
    if (opt.families[static_cast<size_t>(f)] && paramInFamily(id, static_cast<RandomFamily>(f))) return true;
  return false;
}
}  // namespace

const char* randomProfileName(RandomProfile p) noexcept {
  switch (p) {
    case RandomProfile::Controlled: return "Controlled";
    case RandomProfile::Industrial: return "Industrial";
    case RandomProfile::Experimental: return "Experimental";
    case RandomProfile::Custom: return "Custom";
  }
  return "?";
}

const char* randomFamilyName(RandomFamily f) noexcept {
  static const char* k[] = {"Wavetable", "FM", "CROSS", "Filters", "Destruction", "Modulation", "Envelopes", "Topology"};
  return k[static_cast<int>(f)];
}

bool paramInFamily(ParamId id, RandomFamily f) noexcept {
  const char* g = paramSpec(id).group;
  switch (f) {
    case RandomFamily::Wavetable: return std::strcmp(g, "wt") == 0;
    case RandomFamily::Fm: return startsWith(g, "op") || startsWith(g, "fm");
    case RandomFamily::Cross: return std::strcmp(g, "cross") == 0;
    case RandomFamily::Filters: return startsWith(g, "flt.");
    case RandomFamily::Destruction: return startsWith(g, "dst.");
    case RandomFamily::Modulation: return startsWith(g, "lfo") || std::strcmp(g, "random") == 0 || std::strcmp(g, "follower") == 0;
    case RandomFamily::Envelopes: return startsWith(g, "env.");
    case RandomFamily::Topology:
    case RandomFamily::Count: return false;
  }
  return false;
}

namespace {
float randomFloat(const ParamSpec& s, float base, bool mutate, RngStream& rng, double intensity, double scale) {
  const double cur = toNorm(s, base), def = toNorm(s, s.defaultValue);
  const double lo = def - scale * def, hi = def + scale * (1.0 - def);
  const double target = mutate ? cur + intensity * scale * 0.15 * rng.bipolar()
                              : cur + intensity * (lo + rng.uniform() * (hi - lo) - cur);
  return static_cast<float>(fromNorm(s, target));
}
float randomModDepth(float base, bool mutate, RngStream& rng, double intensity, double scale) {
  const double value = mutate ? base + intensity * scale * 0.3 * rng.bipolar()
                              : base + intensity * (scale * rng.bipolar() - base);
  return static_cast<float>(std::clamp(value, -1.0, 1.0));
}
float newLinkDepth(ParamId id, RngStream& rng, double intensity, double scale) {
  const auto& s = paramSpec(id);
  const bool negative = s.minValue < 0.0f && rng.uniform() < 0.5;
  const double limit = negative ? s.minValue : s.maxValue;
  return sanitize(id, static_cast<float>(limit * intensity * scale * (0.05 + 0.95 * rng.uniform())));
}
template <typename T> void shuffleLinks(std::vector<T>& v, RngStream& rng) {
  for (size_t n = v.size(); n > 1; --n) std::swap(v[n - 1], v[static_cast<size_t>(rng.nextU32()) % n]);
}
bool protectedMod(const ModRoute& r, const RandomOptions& opt) { return r.locked || destinationProtected(r.dest, opt); }

bool randomTopologyLinks(PluginState& state, const RandomOptions& opt, bool mutate, RngStream& rng,
                         double intensity, double scale, int& changed, std::string& error) {
  RouteTable table;
  if (!table.assign(state.routes, state.nextRouteId, error)) return false;
  for (int network = 0; network < 2; ++network) {
    if (!opt.linkNetworks[static_cast<size_t>(network)]) continue;
    if (opt.contextual) state.routes = table.routes();
    std::vector<Route> editable;
    std::array<bool,kMaxRoutes> protectedSlots{};
    int protectedCount = 0;
    for (const auto& route : table.routes()) {
      const int slot = routeSlot(route.src, route.dst);
      if (linkNetwork(slot) != network) continue;
      if (destinationProtected(routeSlotInfo(slot).depthParam, opt) ||
          (opt.contextual && opt.linkMode == RandomLinkMode::Rewire && state.params[routeSlotInfo(slot).depthParam] == 0)) {
        ++protectedCount; protectedSlots[static_cast<size_t>(slot)] = true;
      }
      else editable.push_back(route);
    }
    if (opt.linkMode == RandomLinkMode::Depths) {
      const auto context = opt.contextual ? computeRandomContext(state) : RandomContext{};
      for (const auto& route : editable) {
        const auto id = routeSlotInfo(routeSlot(route.src, route.dst)).depthParam;
        if (opt.contextual && !context.active(id)) continue;
        const float value = sanitize(id, randomFloat(paramSpec(id), state.params[id], mutate, rng, intensity, scale));
        if (state.params[id] != value) ++changed;
        state.params[id] = value;
      }
      continue;
    }
    std::vector<int> available;
    for (int slot = 0; slot < kMaxRoutes; ++slot)
      if (linkNetwork(slot) == network && !protectedSlots[static_cast<size_t>(slot)] && !destinationProtected(routeSlotInfo(slot).depthParam, opt) &&
          (!opt.contextual || randomConnectionRelevant(state, routeSlotInfo(slot).src, routeSlotInfo(slot).dst))) available.push_back(slot);
    shuffleLinks(available, rng);
    const bool rewire = opt.linkMode == RandomLinkMode::Rewire;
    const int desired = rewire ? static_cast<int>(editable.size()) : std::max(0, std::clamp(opt.linkCount, 1, 16) - protectedCount);
    // Rebrancher conserve le nombre : sans assez de destinations utiles, garder ce réseau intact.
    if (rewire && available.size() < editable.size()) continue;
    const size_t count = std::min(static_cast<size_t>(desired), available.size());
    // Éviter de retenir la même paire quand une alternative reste disponible.
    if (rewire && available.size() > 1)
      for (size_t i = 0; i < count; ++i)
        if (available[i] == routeSlot(editable[i].src, editable[i].dst)) std::swap(available[i], available[(i + 1) % available.size()]);
    std::vector<RouteTable::Op> ops;
    for (size_t i = 0; i < editable.size(); ++i)
      if (!rewire || available[i] != routeSlot(editable[i].src, editable[i].dst)) ops.push_back(RouteTable::Op::remove(editable[i].id));
    // Lire toutes les quantités avant d'écrire : les destinations peuvent permuter entre elles.
    const auto originalParams = state.params;
    for (size_t i = 0; i < count; ++i) {
      const auto& target = routeSlotInfo(available[i]);
      if (rewire && available[i] == routeSlot(editable[i].src, editable[i].dst)) continue;
      ops.push_back(RouteTable::Op::add(target.src, target.dst));
      const float value = rewire ? sanitize(target.depthParam, originalParams[routeSlotInfo(routeSlot(editable[i].src, editable[i].dst)).depthParam])
                                : newLinkDepth(target.depthParam, rng, intensity, scale);
      if (state.params[target.depthParam] != value) ++changed;
      state.params[target.depthParam] = value;
    }
    const auto result = table.apply(ops);
    if (!result.ok) { error = result.error; return false; }
    if (!ops.empty()) ++changed;
  }
  state.routes = table.routes();
  state.nextRouteId = table.nextRouteId();
  return true;
}

struct ModEndpoints { ModSource source; ParamId dest; };
bool modCandidateAllowed(const ModMatrixState& state, size_t index, const std::vector<ModInactive>& before) {
  std::string error;
  if (!validateModMatrix(state, error)) return false;
  const auto after = modRouteStatus(state);
  // Ne pas produire une liaison inutilisable, ni désactiver une autre liaison par le budget audio.
  for (size_t i = 0; i < after.size(); ++i) {
    if (i == index) {
      if (after[i] != ModInactive::Active && after[i] != ModInactive::Disabled) return false;
    } else if (i < before.size() && before[i] == ModInactive::Active && after[i] != ModInactive::Active) return false;
  }
  return true;
}
bool randomModLinks(PluginState& state, const RandomOptions& opt, bool mutate, RngStream& rng,
                    double intensity, double scale, int& changed, std::string& error) {
  if (!opt.linkNetworks[2]) return true;
  auto& matrix = state.mod;
  if (opt.linkMode == RandomLinkMode::Depths) {
    auto probe = state;
    if (opt.contextual) for (auto& route : probe.mod.routes)
      if (!protectedMod(route,opt) && route.depth == 0) route.depth = .1f;
    const auto context = opt.contextual ? computeRandomContext(probe) : RandomContext{};
    const auto statuses = modRouteStatus(matrix);
    for (auto& route : matrix.routes) if (!protectedMod(route, opt)) {
      const size_t index = static_cast<size_t>(&route - matrix.routes.data());
      if (opt.contextual && (statuses[index] != ModInactive::Active || !context.modRoutes[index])) continue;
      const float depth = randomModDepth(route.depth, mutate, rng, intensity, scale);
      if (depth != route.depth) ++changed;
      route.depth = depth;
    }
    return true;
  }
  std::vector<ModEndpoints> endpoints;
  for (int s = 1; s < kNumModSources; ++s)
    for (int d = 0; d < kNumParams; ++d) {
      const auto id = static_cast<ParamId>(d);
      if (paramModulatable(id) && !destinationProtected(id, opt)) endpoints.push_back({static_cast<ModSource>(s), id});
    }
  shuffleLinks(endpoints, rng);
  const auto choose = [&](ModMatrixState& target, size_t index, const ModRoute& model, bool rewire) {
    const auto statuses = modRouteStatus(target);
    if (endpoints.empty()) return false;
    const size_t start = static_cast<size_t>(rng.nextU32()) % endpoints.size();
    for (size_t offset = 0; offset < endpoints.size(); ++offset) {
      const auto& pair = endpoints[(start + offset) % endpoints.size()];
      if (rewire && pair.source == model.source && pair.dest == model.dest) continue;
      bool occupied = false;
      for (size_t j = 0; j < target.routes.size(); ++j)
        if (j != index && target.routes[j].source == pair.source && target.routes[j].dest == pair.dest) { occupied = true; break; }
      if (occupied) continue;
      auto candidate = target;
      auto route = model;
      route.source = pair.source;
      route.dest = pair.dest;
      if (rewire) candidate.routes[index] = route;
      else {
        route.id = candidate.nextId++;
        candidate.routes.push_back(route);
      }
      if (!modCandidateAllowed(candidate, index, statuses)) continue;
      if (opt.contextual) {
        PluginState probe = state; probe.mod = candidate;
        if (!computeRandomContext(probe).modRoutes[index]) continue;
      }
      target = std::move(candidate);
      return true;
    }
    return false;
  };
  if (opt.linkMode == RandomLinkMode::Rewire) {
    for (size_t i = 0; i < matrix.routes.size(); ++i) {
      const auto original = matrix.routes[i];
      if (!protectedMod(original, opt) && (!opt.contextual || (original.enabled && original.depth != 0)) &&
          choose(matrix, i, original, true)) ++changed;
    }
  } else {
    const size_t before = matrix.routes.size();
    matrix.routes.erase(std::remove_if(matrix.routes.begin(), matrix.routes.end(), [&](const ModRoute& route) { return !protectedMod(route, opt); }), matrix.routes.end());
    if (matrix.routes.size() != before) ++changed;
    const size_t target = std::max(matrix.routes.size(), static_cast<size_t>(std::clamp(opt.linkCount, 1, 16)));
    while (matrix.routes.size() < target) {
      ModRoute route;
      route.depth = static_cast<float>(scale * intensity * (0.05 + 0.95 * rng.uniform()) * (rng.uniform() < 0.5 ? -1.0 : 1.0));
      if (!choose(matrix, matrix.routes.size(), route, false)) break;  // toutes destinations protégées : rien à inventer
      ++changed;
    }
  }
  return validateModMatrix(matrix, error);
}

bool retainUsefulLinks(PluginState& state, const PluginState& before, const RandomOptions& opt) {
  if (!opt.includeLinks) return false;
  const auto context = computeRandomContext(state);
  bool restored = false;
  const bool invalidRewire = opt.linkMode == RandomLinkMode::Rewire && std::any_of(state.routes.begin(), state.routes.end(), [&](const Route& r) {
    const int slot = routeSlot(r.src,r.dst);
    return opt.linkNetworks[static_cast<size_t>(linkNetwork(slot))] &&
      std::find(before.routes.begin(),before.routes.end(),r) == before.routes.end() && !context.active(routeSlotInfo(slot).depthParam);
  });
  // Rewire promises to preserve counts. If the combined replacement loses an audible path, retain the old
  // topology instead of keeping a disconnected subgraph or silently reducing the requested network.
  if (invalidRewire) { state.routes = before.routes; restored = true; }
  if (opt.linkMode == RandomLinkMode::Generate) {
    const auto oldSize = state.routes.size();
    state.routes.erase(std::remove_if(state.routes.begin(),state.routes.end(),[&](const Route& r) {
      const int slot=routeSlot(r.src,r.dst); const auto id=routeSlotInfo(slot).depthParam;
      return opt.linkNetworks[static_cast<size_t>(linkNetwork(slot))] && !destinationProtected(id,opt) && !context.active(id);
    }),state.routes.end());
    restored = restored || oldSize != state.routes.size();
  }
  for (int slot=0;slot<kMaxRoutes;++slot) {
    const auto& info=routeSlotInfo(slot);
    if (!opt.linkNetworks[static_cast<size_t>(linkNetwork(slot))] || destinationProtected(info.depthParam,opt)) continue;
    const bool present=std::any_of(state.routes.begin(),state.routes.end(),[&](const Route& r){return r.src==info.src && r.dst==info.dst;});
    if ((invalidRewire || !present || !context.active(info.depthParam)) && state.params[info.depthParam] != before.params[info.depthParam]) {
      state.params[info.depthParam] = before.params[info.depthParam]; restored = true;
    }
  }
  if (opt.linkNetworks[2]) {
    if (opt.linkMode == RandomLinkMode::Rewire) {
      for (size_t i=0;i<state.mod.routes.size();++i)
        if (!(state.mod.routes[i] == before.mod.routes[i]) && !context.modRoutes[i]) {
          state.mod = before.mod; restored = true; break;
        }
    } else if (opt.linkMode == RandomLinkMode::Depths) {
      for (size_t i=0;i<state.mod.routes.size();++i)
        if (!context.modRoutes[i] && state.mod.routes[i].depth != before.mod.routes[i].depth) {
          state.mod.routes[i].depth = before.mod.routes[i].depth; restored = true;
        }
    }
  }
  return restored;
}
}  // namespace

// ---------------------------------------------------------------- Randomize / Mutate
static OpResult randomOp(PluginState& state, const RandomOptions& opt, bool mutate) {
  OpResult res;
  PluginState w = state;
  const int stream = mutate ? 1 : 0;
  RngStream rng;
  rng.init(w.seed, mutate ? StreamId::Mutate : StreamId::Randomize);
  rng.seek(w.streamCounters[static_cast<size_t>(stream)]);
  const double inten = std::min(1.0, std::max(0.0, static_cast<double>(opt.intensity)));
  const double sc = opt.profile == RandomProfile::Custom ? 1.0 : profileScale(opt.profile);
  if (inten <= 0.0) {  // intensité zéro : neutre, aucun tirage
    res.ok = true;
    return res;
  }
  if (!validateState(w, res.error)) return res;  // refus atomique avant toute lecture de routes invalides
  // This opt-in consumes no extra random draw when disabled. Choose the material
  // before contextual analysis so X/Y and all downstream dependencies use the new bank.
  // Mutate and Evolve retain their gradual, fixed-bank behaviour.
  if (!mutate && opt.includeWavetable && opt.families[static_cast<size_t>(RandomFamily::Wavetable)]) {
    auto banks = FactoryBanks::ids();
    banks.erase(std::remove(banks.begin(), banks.end(), w.bank), banks.end());
    if (!banks.empty()) {
      w.bank = banks[static_cast<size_t>(rng.uniform() * static_cast<double>(banks.size()))];
      // A factory reference has no embedded user asset. The original state,
      // including its samples, stays available to the transaction's Undo record.
      w.bankRaw.clear();
      w.bankName.clear();
      w.bankNx = w.bankNy = 0;
      ++res.changed;
    }
  }
  for (int i = 0; i < kNumParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    if (!eligible(id, opt)) continue;
    const auto& s = paramSpec(i);
    float& v = w.params.v[static_cast<size_t>(i)];
    const float before = v;
    if (s.type == ParamType::Float) {
      v = randomFloat(s, v, mutate, rng, inten, sc);
    } else {
      const double p = mutate ? inten * sc * 0.1 : inten * sc;
      const double draw = rng.uniform(), pick = rng.uniform();
      if (draw < p) v = static_cast<float>(std::floor(s.minValue + pick * (s.maxValue - s.minValue + 1.0)));
    }
    v = sanitize(id, v);
    if (v != before) ++res.changed;
  }
  // La famille historique Topology ne peut plus contourner l'autorisation explicite des liaisons.
  if (opt.includeLinks) {
    if (static_cast<int>(opt.linkMode) > static_cast<int>(RandomLinkMode::Generate)) {
      res.error = "mode aleatoire des liaisons invalide";
      res.changed = 0;
      return res;
    }
    if (!randomTopologyLinks(w, opt, mutate, rng, inten, sc, res.changed, res.error) ||
        !randomModLinks(w, opt, mutate, rng, inten, sc, res.changed, res.error)) {
      res.changed = 0;
      return res;
    }
  }
  if (opt.contextual) {
    // Propose structure and permitted links first, then normalize unused eligible controls.
    // Randomize returns them to factory defaults; Mutate retains the incoming values.
    // Each value is normalized at most once, never re-randomized. Recheck dependencies after every wave.
    const auto purpose = mutate ? RandomContextPurpose::Variation : RandomContextPurpose::ResetInactive;
    std::array<bool, kNumParams> skipped{};
    bool restored;
    do {
      restored = false;
      const auto context = computeRandomContext(w, purpose);
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (!eligible(id, opt) || context.active(id)) continue;
        skipped[static_cast<size_t>(i)] = true;
        const float target = mutate ? state.params[id] : paramSpec(id).defaultValue;
        if (w.params[id] != target) {
          w.params[id] = target;
          restored = true;
        }
      }
      restored = retainUsefulLinks(w,state,opt) || restored;
    } while (restored);
    res.skippedInactive = static_cast<int>(std::count(skipped.begin(), skipped.end(), true));
    if (!mutate) {
      const auto finalContext = computeRandomContext(w, purpose);
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (eligible(id,opt) && !finalContext.active(id) && w.params[id] == paramSpec(id).defaultValue &&
            state.params[id] != w.params[id]) ++res.resetInactive;
      }
    }
    res.changed = 0;
    if (w.bank != state.bank) ++res.changed;
    for (int i = 0; i < kNumParams; ++i) if (w.params.v[static_cast<size_t>(i)] != state.params.v[static_cast<size_t>(i)]) ++res.changed;
    if (w.routes != state.routes) ++res.changed;
    if (!(w.mod == state.mod)) ++res.changed;
  }
  w.streamCounters[static_cast<size_t>(stream)] = rng.counter();
  std::string err;
  if (!validateState(w, err)) {  // échec transactionnel : état et compteur inchangés
    res.error = err;
    res.changed = 0;
    return res;
  }
  state = std::move(w);
  res.ok = true;
  return res;
}

OpResult randomizeState(PluginState& state, const RandomOptions& opt) { return randomOp(state, opt, false); }
OpResult mutateState(PluginState& state, const RandomOptions& opt) { return randomOp(state, opt, true); }

// ---------------------------------------------------------------- Evolve
bool Evolver::whitelisted(ParamId id) noexcept {
  const auto& s = paramSpec(id);
  return s.type == ParamType::Float && s.randomizable && (s.rates & (kRateControl | kRateAudio)) != 0;
}

void Evolver::start(const PluginState& anchor, const RandomOptions& opt, EvolveMode mode, float rateHz) {
  opt_ = opt;
  mode_ = mode;
  rate_ = std::max(0.01f, rateHz);
  seed_ = anchor.seed;
  counter_ = anchor.streamCounters[2];
  const auto context = opt.contextual ? computeRandomContext(anchor) : RandomContext{};
  for (int i = 0; i < kNumParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    active_[static_cast<size_t>(i)] = whitelisted(id) && eligible(id, opt, true);
    if (opt.contextual && !context.active(id)) active_[static_cast<size_t>(i)] = false;
    const int slot = depthSlot(id);
    if (slot >= 0) {
      const auto& target = routeSlotInfo(slot);
      const bool present = std::any_of(anchor.routes.begin(), anchor.routes.end(), [&](const Route& route) { return route.src == target.src && route.dst == target.dst; });
      active_[static_cast<size_t>(i)] = active_[static_cast<size_t>(i)] && present;
    }
  }
  running_ = true;
}

void Evolver::step(double dt) {
  if (!running_) return;
  RngStream rng;
  rng.init(seed_, StreamId::Evolve);
  rng.seek(counter_);
  const double sc = opt_.profile == RandomProfile::Custom ? 1.0 : profileScale(opt_.profile);
  const double bound = std::min(1.0, std::max(0.0, static_cast<double>(opt_.intensity))) * sc * 0.25;
  const double sigma = bound * std::sqrt(std::max(dt, 0.0) * rate_);
  for (int i = 0; i < kNumParams; ++i) {
    const auto ii = static_cast<size_t>(i);
    if (!active_[ii]) continue;
    double o = off_[ii];
    if (mode_ == EvolveMode::Anchored)
      o += -rate_ * dt * o + sigma * rng.bipolar();  // rappel vers l'ancre (processus d'Ornstein-Uhlenbeck)
    else
      o += sigma * rng.bipolar();  // dérive bornée
    off_[ii] = static_cast<float>(std::min(bound, std::max(-bound, o)));
  }
  counter_ = rng.counter();
}

float Evolver::apply(ParamId id, float base) const noexcept {
  const auto i = static_cast<size_t>(idx(id));
  if (!running_ || !active_[i] || off_[i] == 0.0f) return base;
  const auto& s = paramSpec(id);
  return static_cast<float>(fromNorm(s, toNorm(s, base) + off_[i]));
}

void Evolver::reset() noexcept { off_.fill(0.0f); }

bool Evolver::commit(PluginState& state) const {
  PluginState w = state;
  for (int i = 0; i < kNumParams; ++i) w.params.v[static_cast<size_t>(i)] = sanitize(static_cast<ParamId>(i), apply(static_cast<ParamId>(i), w.params.v[static_cast<size_t>(i)]));
  w.streamCounters[2] = counter_;
  std::string err;
  if (!validateState(w, err)) return false;
  state = std::move(w);
  return true;
}

// ---------------------------------------------------------------- Undo / Redo
void UndoStack::push(const PluginState& before, const PluginState& after, const std::string& cause) {
  if (before == after) return;
  while (static_cast<int>(stack_.size()) > cursor_) stack_.pop_back();  // une nouvelle transaction efface le Redo
  Transaction t;
  t.id = next_++;
  t.cause = cause;
  t.before = before;
  t.after = after;
  stack_.push_back(std::move(t));
  while (static_cast<int>(stack_.size()) > kCapacity || (memoryEstimate() > kMemoryBudget && stack_.size() > 1)) stack_.pop_front();
  cursor_ = static_cast<int>(stack_.size());
}

const PluginState* UndoStack::undo() noexcept {
  if (!canUndo()) return nullptr;
  --cursor_;
  return &stack_[static_cast<size_t>(cursor_)].before;
}

const PluginState* UndoStack::redo() noexcept {
  if (!canRedo()) return nullptr;
  ++cursor_;
  return &stack_[static_cast<size_t>(cursor_ - 1)].after;
}

std::string UndoStack::undoCause() const { return canUndo() ? stack_[static_cast<size_t>(cursor_ - 1)].cause : std::string(); }
std::string UndoStack::redoCause() const { return canRedo() ? stack_[static_cast<size_t>(cursor_)].cause : std::string(); }

std::size_t UndoStack::memoryEstimate() const noexcept {
  std::size_t b = 0;
  for (const auto& t : stack_)
    for (const PluginState* s : {&t.before, &t.after})
      b += sizeof(PluginState) + s->routes.size() * sizeof(Route) + s->mod.routes.size() * sizeof(ModRoute) + s->bank.size();
  return b;
}

// ---------------------------------------------------------------- presets usine
namespace {
PluginState basePreset(const char* bank) {
  PluginState s = defaultState();
  s.bank = bank;
  return s;
}
void route(PluginState& s, std::initializer_list<std::pair<int, int>> r) {
  RouteTable t;
  std::string err;
  t.assign(s.routes, s.nextRouteId, err);
  std::vector<RouteTable::Op> ops;
  for (auto p : r) ops.push_back(RouteTable::Op::add(p.first, p.second));
  t.apply(ops);
  s.routes = t.routes();
  s.nextRouteId = t.nextRouteId();
}
void mod(PluginState& s, ModSource src, ParamId dst, float depth, ModRate rate = ModRate::Control) {
  ModRoute r;
  r.source = src;
  r.dest = dst;
  r.depth = depth;
  r.rate = rate;
  modAdd(s.mod, r);
}
}  // namespace

std::vector<std::pair<PresetInfo, PluginState>> factoryPresets() {
  std::vector<std::pair<PresetInfo, PluginState>> v;
  auto add = [&v](const char* name, std::vector<std::string> tags, PluginState s) {
    PresetInfo i;
    i.name = name;
    i.tags = std::move(tags);
    i.factory = true;
    // presets d'usine antérieurs à ARCH-G4.3 : Feedback D2 historique explicite (rendu inchangé, RF-04)
    for (ParamId m : {ParamId::DstWt1D2FbMode, ParamId::DstWt2D2FbMode, ParamId::DstFm1D2FbMode, ParamId::DstFm2D2FbMode,
                      ParamId::DstGl1D2FbMode, ParamId::DstGl2D2FbMode})
      s.params[m] = 0.0f;
    v.emplace_back(i, std::move(s));
  };
  add("Init (0.1.0-b5)", {"init"}, defaultState());
  {
    PluginState s = basePreset("factory:metal");
    auto& p = s.params;
    p[ParamId::WtX] = 0.2f;
    p[ParamId::WtY] = 0.4f;
    p[ParamId::Op1Level] = 0.35f;
    p[ParamId::Op2Ratio] = 3.5f;
    p[ParamId::DepthOp2Op1] = 2.0f;
    p[ParamId::DepthWtOp1] = 1.2f;
    p[ParamId::DepthOp1Wt] = 0.9f;
    p[ParamId::DstGl1Type] = 1.0f;
    p[ParamId::DstGl1N1Drive] = 9.0f;
    p[ParamId::DstGl1N1Fold] = 0.6f;
    p[ParamId::DstGl1Mix] = 0.6f;
    p[ParamId::Lfo1Rate] = 0.2f;
    mod(s, ModSource::Lfo1, ParamId::WtX, 0.3f);
    s.macroNames[0] = "Metal X";
    mod(s, ModSource::Macro1, ParamId::WtY, 0.6f);
    add("Cross Metal", {"cross", "metal"}, std::move(s));
  }
  {
    PluginState s = basePreset("factory:saw");
    auto& p = s.params;
    p[ParamId::WtLevel] = 0.0f;
    p[ParamId::Op1Level] = 0.45f;
    p[ParamId::Op3Level] = 0.25f;
    p[ParamId::Op2Ratio] = 3.5f;
    p[ParamId::Op4Ratio] = 7.0f;
    p[ParamId::DepthOp2Op1] = 1.6f;
    p[ParamId::DepthOp4Op3] = 2.2f;
    p[ParamId::AmpDecay] = 2.0f;
    p[ParamId::AmpSustain] = 0.0f;
    p[ParamId::AmpRelease] = 2.5f;
    p[ParamId::FltGlType] = 4.0f;
    p[ParamId::FltGlModal] = 1.0f;
    p[ParamId::FltGlCutoff] = 220.0f;
    p[ParamId::FltGlKey] = 1.0f;
    p[ParamId::FltGlMix] = 0.4f;
    s.routes.clear();
    s.nextRouteId = 1;
    route(s, {{kNodeOP2, kNodeOP1}, {kNodeOP4, kNodeOP3}});
    add("FM Bell Bank", {"fm", "bell"}, std::move(s));
  }
  {
    PluginState s = basePreset("factory:saw");
    auto& p = s.params;
    p[ParamId::WtZAType] = 1.0f;
    p[ParamId::WtZ] = 0.35f;
    p[ParamId::AmpAttack] = 1.5f;
    p[ParamId::AmpRelease] = 6.0f;
    p[ParamId::FltWtType] = 2.0f;
    p[ParamId::FltWtCutoff] = 55.0f;
    p[ParamId::FltWtKey] = 1.0f;
    p[ParamId::FltWtCombFb] = 0.85f;
    p[ParamId::FltWtMix] = 0.5f;
    p[ParamId::DstGl1Type] = 6.0f;
    p[ParamId::DstGl1D2Size] = 400.0f;
    p[ParamId::DstGl1D2Repeat] = 0.3f;
    p[ParamId::DstGl1Mix] = 0.35f;
    p[ParamId::Lfo2Rate] = 0.05f;
    mod(s, ModSource::Lfo2, ParamId::WtZ, 0.2f);
    add("Doom Fold Comb", {"doom", "drone"}, std::move(s));
  }
  {
    PluginState s = basePreset("factory:pwm");
    auto& p = s.params;
    p[ParamId::DstWt1Type] = 2.0f;
    p[ParamId::DstWt1D1Bits] = 6.0f;
    p[ParamId::DstWt1D1Rate] = 6.0f;
    p[ParamId::DstWt1D1Jitter] = 0.4f;
    p[ParamId::DstGl1Type] = 6.0f;
    p[ParamId::DstGl1D2Size] = 90.0f;
    p[ParamId::DstGl1D2Repeat] = 0.6f;
    p[ParamId::DstGl1D2Speed] = -1.0f;
    p[ParamId::Lfo1Shape] = 5.0f;
    p[ParamId::Lfo1Rate] = 6.0f;
    mod(s, ModSource::Lfo1, ParamId::WtX, 0.5f);
    add("Glitch Lab", {"glitch"}, std::move(s));
  }
  {
    PluginState s = basePreset("factory:formant");
    auto& p = s.params;
    p[ParamId::AmpAttack] = 0.8f;
    p[ParamId::AmpRelease] = 3.0f;
    p[ParamId::WtZBType] = 2.0f;
    p[ParamId::WtZ] = 0.25f;
    p[ParamId::Lfo1Rate] = 0.15f;
    p[ParamId::DstGl2Type] = 8.0f;
    p[ParamId::DstGl2S2Decay] = 0.7f;
    p[ParamId::DstGl2S2Blur] = 0.3f;
    p[ParamId::DstGl2Mix] = 0.4f;
    mod(s, ModSource::Lfo1, ParamId::WtY, 0.5f);
    add("Spectral Formants", {"pad", "spectral"}, std::move(s));
  }
  {
    PluginState s = basePreset("factory:basic");
    auto& p = s.params;
    p[ParamId::WtX] = 0.66f;
    p[ParamId::DstGl1Type] = 4.0f;
    p[ParamId::DstGl1S1Freq] = 73.0f;
    p[ParamId::DstGl1Mix] = 0.7f;
    p[ParamId::DstGl2Type] = 3.0f;
    p[ParamId::DstGl2Y1Transient] = 0.8f;
    p[ParamId::DstGl2Y1Thresh] = -18.0f;
    add("Ring Destroyer", {"ring", "aggressive"}, std::move(s));
  }
  return v;
}

// ---------------------------------------------------------------- bibliothèque
std::string PresetLibrary::sanitizeName(const std::string& name) {
  std::string o;
  for (char c : name)
    o += (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') ? c : '_';
  if (o.empty()) o = "preset";
  return o.substr(0, 64);
}

namespace {
std::map<std::string, std::pair<std::string, bool>> readMeta(const std::string& dir) {
  std::map<std::string, std::pair<std::string, bool>> m;
  std::ifstream in(dir + "/library.txt");
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream ls(line);
    std::string file, tags, fav;
    if (!std::getline(ls, file, '\t') || !std::getline(ls, tags, '\t')) continue;
    std::getline(ls, fav, '\t');
    m[file] = {tags, fav == "1"};
  }
  return m;
}
void writeMeta(const std::string& dir, const std::map<std::string, std::pair<std::string, bool>>& m) {
  std::ofstream out(dir + "/library.txt", std::ios::trunc);
  for (const auto& kv : m) out << kv.first << '\t' << kv.second.first << '\t' << (kv.second.second ? "1" : "0") << '\n';
}
std::vector<std::string> splitTags(const std::string& t) {
  std::vector<std::string> v;
  std::stringstream ss(t);
  std::string x;
  while (std::getline(ss, x, ','))
    if (!x.empty()) v.push_back(x);
  return v;
}
}  // namespace

std::vector<PresetInfo> PresetLibrary::list() const {
  std::vector<PresetInfo> v;
  for (auto& f : factoryPresets()) v.push_back(f.first);
  std::error_code ec;
  if (dir_.empty() || !std::filesystem::is_directory(dir_, ec)) return v;
  const auto meta = readMeta(dir_);
  std::vector<PresetInfo> user;
  for (const auto& e : std::filesystem::directory_iterator(dir_, ec)) {
    if (e.path().extension() != ".sdpreset") continue;
    PresetInfo i;
    i.path = e.path().string();
    i.name = e.path().stem().string();
    const auto it = meta.find(e.path().filename().string());
    if (it != meta.end()) {
      i.tags = splitTags(it->second.first);
      i.favorite = it->second.second;
    }
    user.push_back(i);
  }
  std::sort(user.begin(), user.end(), [](const PresetInfo& a, const PresetInfo& b) { return a.name < b.name; });
  v.insert(v.end(), user.begin(), user.end());
  return v;
}

bool PresetLibrary::save(const std::string& name, const PluginState& state, const std::vector<std::string>& tags, std::string& error) const {
  std::error_code ec;
  std::filesystem::create_directories(dir_, ec);
  const std::string file = sanitizeName(name) + ".sdpreset";
  const std::string path = dir_ + "/" + file, tmp = path + ".tmp";
  {
    std::ofstream out(tmp, std::ios::trunc | std::ios::binary);
    if (!out) {
      error = "ecriture impossible : " + path;
      return false;
    }
    out << encodeState(state, "preset", StateScope::Preset);
    if (!out) {
      error = "ecriture interrompue";
      return false;
    }
  }
  std::filesystem::rename(tmp, path, ec);  // sauvegarde résistante aux interruptions (fichier temporaire + renommage)
  if (ec) {
    error = "renommage impossible : " + ec.message();
    return false;
  }
  auto meta = readMeta(dir_);
  std::string t;
  for (size_t k = 0; k < tags.size(); ++k) t += (k ? "," : "") + tags[k];
  meta[file] = {t, meta.count(file) ? meta[file].second : false};
  writeMeta(dir_, meta);
  return true;
}

bool PresetLibrary::load(const PresetInfo& info, PluginState& out, std::string& error) const {
  if (info.factory) {
    for (auto& f : factoryPresets())
      if (f.first.name == info.name) {
        out = f.second;
        out.hasInstance = false;
        return true;
      }
    error = "preset usine inconnu";
    return false;
  }
  std::ifstream in(info.path, std::ios::binary);
  if (!in) {
    error = "fichier introuvable : " + info.path;
    return false;
  }
  std::stringstream ss;
  ss << in.rdbuf();
  if (ss.str().size() > (4u << 20)) {  // import borné (fichier non fiable)
    error = "fichier trop volumineux";
    return false;
  }
  return decodeState(ss.str(), out, error);
}

bool PresetLibrary::setFavorite(const PresetInfo& info, bool fav, std::string& error) const {
  if (info.factory) {
    error = "preset usine : favori non persistant";
    return false;
  }
  auto meta = readMeta(dir_);
  const std::string file = std::filesystem::path(info.path).filename().string();
  meta[file].second = fav;
  writeMeta(dir_, meta);
  return true;
}

}  // namespace sbd
