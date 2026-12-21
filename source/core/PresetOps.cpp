#include "PresetOps.h"
#include "RandomContext.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <map>
#include <mutex>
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
  if (idx(id) < 0 || idx(id) >= kNumSoundParams) return false;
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
  if (!soundIndex(idx(id))) return false;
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
bool protectedMod(const ModRoute& r, const RandomOptions& opt) {
  return isTensorRoute(r) || r.locked || destinationProtected(r.dest, opt);
}

// Generate peut déplacer les indices des lignes conservées. Comparer les routes
// complètes dans leur ordre relatif, et leur statut à leur indice respectif.
bool preservesTensor(const ModMatrixState& before, const ModMatrixState& after) {
  if (std::none_of(before.routes.begin(), before.routes.end(), isTensorRoute))
    return std::none_of(after.routes.begin(), after.routes.end(), isTensorRoute);
  const auto oldStatus = modRouteStatus(before);
  const auto newStatus = modRouteStatus(after);
  size_t j = 0;
  for (size_t i = 0; i < before.routes.size(); ++i) {
    if (!isTensorRoute(before.routes[i])) continue;
    while (j < after.routes.size() && !isTensorRoute(after.routes[j])) ++j;
    if (j == after.routes.size() || !(before.routes[i] == after.routes[j]) || oldStatus[i] != newStatus[j])
      return false;
    ++j;
  }
  for (; j < after.routes.size(); ++j)
    if (isTensorRoute(after.routes[j])) return false;
  return true;
}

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
      if (!route.enabled || destinationProtected(routeSlotInfo(slot).depthParam, opt) ||
          (opt.contextual && opt.linkMode == RandomLinkMode::Rewire && state.params[routeSlotInfo(slot).depthParam] == 0)) {
        // An explicitly disconnected route keeps its memory and does not consume the active-link budget.
        if (route.enabled) ++protectedCount;
        protectedSlots[static_cast<size_t>(slot)] = true;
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
    // Rewire et ajout conservent les indices. Même une réactivation indirecte est interdite.
    if (isTensorRoute(state.routes[i]) && (i >= before.size() || before[i] != after[i])) return false;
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
  for (int s = 1; s < kNumModSources; ++s) {
    if (isTensorSource(static_cast<ModSource>(s))) continue;  // avant mélange, sans tirage supplémentaire
    for (int d = 0; d < kNumSoundParams; ++d) {
      const auto id = static_cast<ParamId>(d);
      if (paramModulatable(id) && !destinationProtected(id, opt)) endpoints.push_back({static_cast<ModSource>(s), id});
    }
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
    auto kept = matrix;
    kept.routes.erase(std::remove_if(kept.routes.begin(), kept.routes.end(),
                      [&](const ModRoute& route) { return !protectedMod(route, opt); }), kept.routes.end());
    // Par exemple, retirer une ligne Audio ferait entrer la 17e dans le budget.
    if (!preservesTensor(matrix, kept)) return true;
    if (kept.routes.size() != matrix.routes.size()) ++changed;
    matrix = std::move(kept);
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
      return r.enabled && opt.linkNetworks[static_cast<size_t>(linkNetwork(slot))] && !destinationProtected(id,opt) && !context.active(id);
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
    if (!preservesTensor(before.mod, state.mod)) {
      state.mod = before.mod;
      restored = true;
    } else if (opt.linkMode == RandomLinkMode::Rewire) {
      for (size_t i=0;i<state.mod.routes.size();++i)
        if (!(state.mod.routes[i] == before.mod.routes[i]) && !context.modRoutes[i]) {
          state.mod = before.mod; restored = true; break;
        }
    } else if (opt.linkMode == RandomLinkMode::Depths) {
      for (size_t i=0;i<state.mod.routes.size();++i)
        if (!protectedMod(state.mod.routes[i], opt) && !context.modRoutes[i] &&
            state.mod.routes[i].depth != before.mod.routes[i].depth) {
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
  for (int i = 0; i < kNumSoundParams; ++i) {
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
      // Preserve the historical draws, including their order, even on a Formant slot.
      if (filterTypeId(id) && before == 5.f) continue;
      const float top = filterTypeId(id) ? 4.f : s.maxValue;
      if (draw < p) v = static_cast<float>(std::floor(s.minValue + pick * (top - s.minValue + 1.0)));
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
    std::array<bool, kNumSoundParams> skipped{};
    bool restored;
    do {
      restored = false;
      const auto context = computeRandomContext(w, purpose);
      for (int i = 0; i < kNumSoundParams; ++i) {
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
      for (int i = 0; i < kNumSoundParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (eligible(id,opt) && !finalContext.active(id) && w.params[id] == paramSpec(id).defaultValue &&
            state.params[id] != w.params[id]) ++res.resetInactive;
      }
    }
    res.changed = 0;
    if (w.bank != state.bank) ++res.changed;
    for (int i = 0; i < kNumSoundParams; ++i) if (w.params.v[static_cast<size_t>(i)] != state.params.v[static_cast<size_t>(i)]) ++res.changed;
    if (w.routes != state.routes) ++res.changed;
    if (!(w.mod == state.mod)) ++res.changed;
  }
  if (!preservesTensor(state.mod, w.mod)) {
    res.error = "matrice : modification d'une liaison TENSOR interdite";
    res.changed = 0;
    return res;
  }
  w.streamCounters[static_cast<size_t>(stream)] = rng.counter();
  std::string err;
  if (!validateState(w, err)) {  // échec transactionnel : état et compteur inchangés
    res.error = err;
    res.changed = 0;
    return res;
  }
  std::copy_n(w.params.v.begin(), kNumSoundParams, state.params.v.begin());
  state.routes = std::move(w.routes);
  state.nextRouteId = w.nextRouteId;
  state.mod = std::move(w.mod);
  state.bank = std::move(w.bank);
  state.bankRaw = std::move(w.bankRaw);
  state.bankName = std::move(w.bankName);
  state.bankNx = w.bankNx;
  state.bankNy = w.bankNy;
  state.streamCounters = w.streamCounters;
  res.ok = true;
  return res;
}

OpResult randomizeState(PluginState& state, const RandomOptions& opt) { return randomOp(state, opt, false); }
OpResult mutateState(PluginState& state, const RandomOptions& opt) { return randomOp(state, opt, true); }

// ---------------------------------------------------------------- Evolve
bool Evolver::whitelisted(ParamId id) noexcept {
  if (idx(id) < 0 || idx(id) >= kNumSoundParams) return false;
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
  for (int i = 0; i < kNumSoundParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    active_[static_cast<size_t>(i)] = whitelisted(id) && eligible(id, opt, true);
    if (opt.contextual && !context.active(id)) active_[static_cast<size_t>(i)] = false;
    const int slot = depthSlot(id);
    if (slot >= 0) {
      const auto& target = routeSlotInfo(slot);
      const bool present = std::any_of(anchor.routes.begin(), anchor.routes.end(), [&](const Route& route) { return route.enabled && route.src == target.src && route.dst == target.dst; });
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
  for (int i = 0; i < kNumSoundParams; ++i) {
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
  if (idx(id) < 0 || idx(id) >= kNumSoundParams) return base;
  const auto i = static_cast<size_t>(idx(id));
  if (!running_ || !active_[i] || off_[i] == 0.0f) return base;
  const auto& s = paramSpec(id);
  return static_cast<float>(fromNorm(s, toNorm(s, base) + off_[i]));
}

void Evolver::reset() noexcept { off_.fill(0.0f); }

bool Evolver::commit(PluginState& state) const {
  PluginState w = state;
  for (int i = 0; i < kNumSoundParams; ++i) w.params.v[static_cast<size_t>(i)] = sanitize(static_cast<ParamId>(i), apply(static_cast<ParamId>(i), w.params.v[static_cast<size_t>(i)]));
  w.streamCounters[2] = counter_;
  std::string err;
  if (!validateState(w, err)) return false;
  std::copy_n(w.params.v.begin(), kNumSoundParams, state.params.v.begin());
  state.streamCounters[2] = w.streamCounters[2];
  return true;
}

// ---------------------------------------------------------------- Undo / Redo
const Transaction* UndoStack::next(bool redo) const noexcept {
  if (redo ? !canRedo() : !canUndo()) return nullptr;
  return &stack_[static_cast<size_t>(redo ? cursor_ : cursor_ - 1)];
}

void UndoStack::push(const PluginState& before, const PluginState& after, const std::string& cause, HistoryDomain domain) {
  // Capturer uniquement le domaine de l'action. Un changement simultané de l'autre
  // domaine ne doit ni créer une entrée ni supprimer une branche Redo.
  const auto project = [domain](const PluginState& src) {
    PluginState dst;
    if (domain == HistoryDomain::Tensor) {
      dst.tensor = src.tensor;
      std::copy(src.params.v.begin() + kNumSoundParams, src.params.v.begin() + kTensorEnd, dst.params.v.begin() + kNumSoundParams);
    } else {
      dst = src;
      dst.tensor = {};
      dst.tensorSection = false;
      const auto defaults = ParamValues::defaults();
      std::copy(defaults.v.begin() + kNumSoundParams, defaults.v.begin() + kTensorEnd, dst.params.v.begin() + kNumSoundParams);
    }
    return dst;
  };
  Transaction t;
  t.domain = domain;
  t.before = project(before);
  t.after = project(after);
  if (t.before == t.after) return;
  while (static_cast<int>(stack_.size()) > cursor_) stack_.pop_back();
  t.id = next_++;
  t.cause = cause;
  stack_.push_back(std::move(t));
  while (static_cast<int>(stack_.size()) > kCapacity || memoryEstimate() > kMemoryBudget) stack_.pop_front();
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
  for (const auto& t : stack_) {
    b += sizeof(Transaction) + t.cause.size();
    for (const PluginState* s : {&t.before, &t.after}) {
      b += s->routes.size() * sizeof(Route) + s->mod.routes.size() * sizeof(ModRoute) + s->bank.size();
      b += s->bankName.size() + s->bankRaw.size() * sizeof(float);
      for (const auto& name : s->macroNames) b += name.size();
      for (const auto& c : s->captures) b += sizeof(CaptureAsset) + c.data.size() * sizeof(float);
      const auto& d = s->tensor;
      for (const auto& m : d.memories) b += m.pattern.size() + m.curvesCD.size();
      b += d.mutationDistribution.size() + d.randomGenerationVersion.size() + d.alterGenerationVersion.size()
         + d.compositionState.size() + d.randomV3Config.size();
    }
  }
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
    i.collection = "FACTORY";
    if (i.name == "Init (0.1.0-b5)") i.description = "Point de depart pour creer un son.";
    else if (i.name == "Cross Metal") i.description = "Wavetable et FM en interaction.";
    else if (i.name == "FM Bell Bank") i.description = "Deux paires FM et des resonances de cloche.";
    else if (i.name == "Doom Fold Comb") i.description = "Drone lent, filtre en peigne et repetition.";
    else if (i.name == "Glitch Lab") i.description = "Reduction numerique, modulation et fragments inverses.";
    else if (i.name == "Spectral Formants") i.description = "Nappe de formants et diffusion spectrale.";
    else if (i.name == "Ring Destroyer") i.description = "Modulation en anneau et travail des transitoires.";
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
using LegacyMeta = std::map<std::string, std::pair<std::string, bool>>;
// Limites StateCodec : six captures D2 (800000 trames stéréo float32 chacune)
// et une banque 64 x 16 x 2048 float32. Leur base64 occupe 62384828 octets ;
// 64 Mio laisse plus de 4 Mio aux paramètres et autres métadonnées du format.
constexpr std::uintmax_t kMaxPresetFileBytes = 64ull << 20;
static_assert(6ull * ((800000ull * 2 * 4 + 2) / 3 * 4)
              + ((64ull * 16 * 2048 * 4 + 2) / 3 * 4) + (1ull << 20) < kMaxPresetFileBytes,
              "La limite de fichier doit accepter les ressources maximales du codec");
struct BrowserMeta {
  std::uint64_t recentOrder = 0;
  bool favorite = false;
  std::string collection, description;
};
using BrowserMetadata = std::map<std::string, BrowserMeta>;
// Appelé hors RT. Plusieurs instances dans un hôte ne doivent pas perdre leurs mises à jour.
std::mutex libraryMetadataMutex;
std::string plainMetadataText(std::string text) {
  for (auto& c : text) if (c == '\n' || c == '\r' || c == '\t') c = ' ';
  return text.substr(0, 2048);
}
std::string canonicalPresetPath(const std::string& path) {
  std::error_code ec;
  const auto canonical = std::filesystem::weakly_canonical(path, ec);
  if (!ec) return canonical.generic_string();
  const auto absolute = std::filesystem::absolute(path, ec);
  return (ec ? std::filesystem::path(path) : absolute).lexically_normal().generic_string();
}
std::string metadataKey(const PresetInfo& info) {
  // Les clés de disque utilisateur restent relatives si l'utilisateur déplace sa bibliothèque.
  return info.factory ? "factory:" + info.name : "user:" + std::filesystem::path(info.path).filename().string();
}
std::string temporaryMetadataPath(const std::string& path) {
  static std::atomic<std::uint64_t> serial{0};
  const auto now = std::chrono::high_resolution_clock::now().time_since_epoch().count();
  return path + ".tmp-" + std::to_string(now) + "-" + std::to_string(++serial);
}
bool writeAtomic(const std::string& path, const std::string& text, std::string& error) {
  std::error_code ec;
  std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
  if (ec) { error = "creation du dossier impossible : " + ec.message(); return false; }
  const auto tmp = temporaryMetadataPath(path);
  {
    std::ofstream out(tmp, std::ios::trunc | std::ios::binary);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    out.close();
    if (!out) { std::filesystem::remove(tmp, ec); error = "ecriture impossible : " + path; return false; }
  }
  std::filesystem::rename(tmp, path, ec);
  if (ec) {
    error = "renommage impossible : " + ec.message();
    std::filesystem::remove(tmp, ec);
    return false;
  }
  return true;
}
LegacyMeta readMeta(const std::string& dir) {
  LegacyMeta m;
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
bool writeMeta(const std::string& dir, const LegacyMeta& m, std::string& error) {
  std::ostringstream out;
  for (const auto& kv : m) out << plainMetadataText(kv.first) << '\t' << plainMetadataText(kv.second.first) << '\t' << (kv.second.second ? "1" : "0") << '\n';
  return writeAtomic(dir + "/library.txt", out.str(), error);
}
BrowserMetadata readBrowserMeta(const std::string& dir) {
  BrowserMetadata result;
  std::ifstream in(dir + "/library-browser.txt");
  std::string line;
  if (!std::getline(in, line) || line != "SUBDESTRUCKT_LIBRARY 1") return result;
  while (std::getline(in, line)) {
    if (line.size() > 16384) continue;
    std::istringstream row(line);
    std::string key;
    BrowserMeta entry;
    int favorite = 0;
    if (row >> std::quoted(key) >> entry.recentOrder >> favorite >> std::quoted(entry.collection) >> std::quoted(entry.description)) {
      entry.favorite = favorite == 1;
      result[key] = std::move(entry);
    }
  }
  return result;
}
bool writeBrowserMeta(const std::string& dir, const BrowserMetadata& meta, std::string& error) {
  std::ostringstream text;
  text << "SUBDESTRUCKT_LIBRARY 1\n";
  for (const auto& [key, entry] : meta)
    text << std::quoted(plainMetadataText(key)) << ' ' << entry.recentOrder << ' ' << (entry.favorite ? 1 : 0) << ' '
         << std::quoted(plainMetadataText(entry.collection)) << ' ' << std::quoted(plainMetadataText(entry.description)) << '\n';
  return writeAtomic(dir + "/library-browser.txt", text.str(), error);
}
bool isLibraryEntry(const std::string& dir, const PresetInfo& info) {
  if (info.factory) {
    for (const auto& entry : factoryPresets()) if (entry.first.name == info.name) return true;
    return false;
  }
  std::error_code ec;
  const std::filesystem::path file(info.path);
  return !info.path.empty() && file.extension() == ".sdpreset" && std::filesystem::is_regular_file(file, ec)
      && canonicalPresetPath(file.parent_path().string()) == canonicalPresetPath(dir);
}
std::vector<std::string> splitTags(const std::string& t) {
  std::vector<std::string> v;
  std::stringstream ss(t);
  std::string x;
  while (std::getline(ss, x, ','))
    if (!x.empty()) v.push_back(x);
  return v;
}
std::string bankCollection(const std::string& filename, const std::vector<std::string>& tags) {
  for (const auto& tag : tags) {
    bool digit = false;
    if (tag.size() < 3 || tag.size() > 24) continue;
    const bool code = std::all_of(tag.begin(), tag.end(), [&](unsigned char c) {
      digit = digit || std::isdigit(c) != 0;
      return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    });
    if (code && digit && filename.size() > tag.size() && filename.compare(0, tag.size(), tag) == 0
        && (filename[tag.size()] == ' ' || filename[tag.size()] == '-' || filename[tag.size()] == '_')) return tag;
  }
  return "Mes presets";
}
}  // namespace

std::string presetIdentity(const PresetInfo& info) {
  return info.factory ? "factory:" + info.name : "user:" + canonicalPresetPath(info.path);
}

std::vector<PresetInfo> PresetLibrary::list() const {
  const std::lock_guard<std::mutex> lock(libraryMetadataMutex);
  std::vector<PresetInfo> v;
  const auto browserMeta = readBrowserMeta(dir_);
  const auto decorate = [&](PresetInfo& info) {
    const auto it = browserMeta.find(metadataKey(info));
    if (it == browserMeta.end()) return;
    info.recentOrder = it->second.recentOrder;
    if (info.factory) info.favorite = it->second.favorite;
    if (!it->second.collection.empty()) info.collection = it->second.collection;
    if (!it->second.description.empty()) info.description = it->second.description;
  };
  for (auto& f : factoryPresets()) { decorate(f.first); v.push_back(std::move(f.first)); }
  std::error_code ec;
  if (dir_.empty() || !std::filesystem::is_directory(dir_, ec)) return v;
  const auto meta = readMeta(dir_);
  std::vector<PresetInfo> user;
  for (const auto& e : std::filesystem::directory_iterator(dir_, ec)) {
    if (e.path().extension() != ".sdpreset" || !e.is_regular_file(ec)) continue;
    PresetInfo i;
    i.path = e.path().string();
    i.name = e.path().stem().string();
    const auto it = meta.find(e.path().filename().string());
    if (it != meta.end()) {
      i.tags = splitTags(it->second.first);
      i.favorite = it->second.second;
    }
    i.collection = bankCollection(e.path().filename().string(), i.tags);
    decorate(i);
    user.push_back(i);
  }
  std::sort(user.begin(), user.end(), [](const PresetInfo& a, const PresetInfo& b) { return a.name < b.name; });
  v.insert(v.end(), user.begin(), user.end());
  return v;
}

bool PresetLibrary::save(const std::string& name, const PluginState& state, const std::vector<std::string>& tags, std::string& error) const {
  const std::lock_guard<std::mutex> lock(libraryMetadataMutex);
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
  return writeMeta(dir_, meta, error);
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
  std::error_code ec;
  if (!std::filesystem::is_regular_file(info.path, ec)) {
    error = "fichier introuvable : " + info.path;
    return false;
  }
  const auto size = std::filesystem::file_size(info.path, ec);
  if (ec || size > kMaxPresetFileBytes) {
    error = ec ? "lecture impossible : " + ec.message() : "fichier trop volumineux";
    return false;
  }
  std::ifstream in(info.path, std::ios::binary);
  if (!in) {
    error = "fichier introuvable : " + info.path;
    return false;
  }
  // Borne aussi la lecture effective : un fichier modifié après file_size ne peut allouer sans limite.
  std::string text(static_cast<size_t>(size), '\0');
  in.read(text.data(), static_cast<std::streamsize>(text.size()));
  if (static_cast<size_t>(in.gcount()) != text.size() || in.peek() != std::char_traits<char>::eof()) {
    error = "fichier modifie ou lecture interrompue";
    return false;
  }
  if (text.empty()) {
    error = "fichier vide";
    return false;
  }
  PluginState decoded;
  if (!decodeState(text, decoded, error)) return false;
  if (decoded.tensorSection) {
    error = "ligne scope invalide (preset, TENSOR v" + std::to_string(decoded.sourceVersion) + ")";
    return false;
  }
  out = std::move(decoded);
  return true;
}

bool PresetLibrary::setFavorite(const PresetInfo& info, bool fav, std::string& error) const {
  const std::lock_guard<std::mutex> lock(libraryMetadataMutex);
  if (dir_.empty() || !isLibraryEntry(dir_, info)) { error = "preset absent de la bibliotheque"; return false; }
  if (info.factory) {
    auto meta = readBrowserMeta(dir_);
    meta[metadataKey(info)].favorite = fav;
    return writeBrowserMeta(dir_, meta, error);
  }
  auto meta = readMeta(dir_);
  const std::string file = std::filesystem::path(info.path).filename().string();
  meta[file].second = fav;
  return writeMeta(dir_, meta, error);
}

bool PresetLibrary::markUsed(const PresetInfo& info, std::string& error) const {
  const std::lock_guard<std::mutex> lock(libraryMetadataMutex);
  if (dir_.empty() || !isLibraryEntry(dir_, info)) { error = "preset absent de la bibliotheque"; return false; }
  auto meta = readBrowserMeta(dir_);
  std::uint64_t last = 0;
  for (const auto& entry : meta) last = std::max(last, entry.second.recentOrder);
  if (last == std::numeric_limits<std::uint64_t>::max()) {
    // Un compteur externe corrompu ne doit pas faire revenir le dernier preset à zéro.
    std::vector<BrowserMeta*> used;
    for (auto& entry : meta) if (entry.second.recentOrder != 0) used.push_back(&entry.second);
    std::stable_sort(used.begin(), used.end(), [](const auto* a, const auto* b) { return a->recentOrder < b->recentOrder; });
    last = 0;
    for (auto* entry : used) entry->recentOrder = ++last;
  }
  meta[metadataKey(info)].recentOrder = last + 1;
  return writeBrowserMeta(dir_, meta, error);
}

bool PresetLibrary::importPreset(const std::string& sourcePath, PresetInfo& imported, std::string& error) const {
  const std::filesystem::path source(sourcePath);
  if (source.extension() != ".sdpreset") { error = "choisir un fichier .sdpreset"; return false; }
  PresetInfo input;
  input.path = sourcePath;
  PluginState state;
  // Valider avant toute écriture ; importer ne charge jamais le son dans un processeur.
  if (!load(input, state, error)) return false;
  const std::lock_guard<std::mutex> lock(libraryMetadataMutex);
  if (dir_.empty()) { error = "dossier de presets absent"; return false; }
  auto legacy = readMeta(source.parent_path().string());
  const auto sourceMeta = legacy.find(source.filename().string());
  if (sourceMeta != legacy.end()) input.tags = splitTags(sourceMeta->second.first);
  input.collection = bankCollection(source.filename().string(), input.tags);
  // Les métadonnées supplémentaires d'une bibliothèque exportée peuvent également être reprises.
  const auto browser = readBrowserMeta(source.parent_path().string());
  if (const auto it = browser.find(metadataKey(input)); it != browser.end()) {
    if (!it->second.collection.empty()) input.collection = it->second.collection;
    input.description = it->second.description;
  }
  const auto text = encodeState(state, "preset", StateScope::Preset);
  if (text.size() > kMaxPresetFileBytes) {
    error = "fichier trop volumineux";
    return false;
  }
  std::error_code ec;
  std::filesystem::create_directories(dir_, ec);
  if (ec) { error = "creation du dossier impossible : " + ec.message(); return false; }
  const auto stage = temporaryMetadataPath((std::filesystem::path(dir_) / "import").string());
  {
    std::ofstream out(stage, std::ios::binary | std::ios::trunc);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    out.close();
    if (!out) { std::filesystem::remove(stage, ec); error = "ecriture de l'import impossible"; return false; }
  }
  const auto stem = sanitizeName(source.stem().string());
  std::filesystem::path destination;
  for (int suffix = 0; suffix < 10000; ++suffix) {
    destination = std::filesystem::path(dir_) / (stem + (suffix ? " - " + std::to_string(suffix + 1) : "") + ".sdpreset");
    // copy_options::none refuse l'écrasement même si un autre processus a créé le fichier entre-temps.
    if (std::filesystem::copy_file(stage, destination, std::filesystem::copy_options::none, ec)) break;
    if (ec != std::errc::file_exists) {
      error = "import impossible : " + ec.message();
      std::filesystem::remove(stage, ec);
      return false;
    }
    destination.clear();
  }
  std::filesystem::remove(stage, ec);
  if (destination.empty()) { error = "trop de presets de meme nom"; return false; }
  input.name = destination.stem().string();
  input.path = destination.string();
  input.factory = false;
  input.favorite = false;
  input.recentOrder = 0;
  auto meta = readMeta(dir_);
  const auto originalMeta = meta;
  std::string tags;
  for (const auto& tag : input.tags) tags += (tags.empty() ? "" : ",") + tag;
  meta[destination.filename().string()] = {tags, false};
  auto newBrowser = readBrowserMeta(dir_);
  auto& details = newBrowser[metadataKey(input)];
  details.recentOrder = 0;
  details.favorite = false;
  details.collection = input.collection;
  details.description = input.description;
  if (!writeMeta(dir_, meta, error) || !writeBrowserMeta(dir_, newBrowser, error)) {
    // La nouvelle copie nous appartient ; les presets qui existaient avant l'import restent intacts.
    std::filesystem::remove(destination, ec);
    std::string ignored;
    writeMeta(dir_, originalMeta, ignored);
    return false;
  }
  imported = std::move(input);
  return true;
}

}  // namespace sbd
