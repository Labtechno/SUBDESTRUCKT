// T3-RNG, T3-SCOPE, T3-COPY. Les oracles appellent les versions natives directement,
// sans les fonctions de dispatch, de préparation des images ni d'édition du produit.
#include "TestKit.h"
#include "core/TensorComposition.h"
#include "tensor/AlterPatternV3.h"

#include <algorithm>
#include <cstring>

namespace {
using namespace sbd;
using tensor::Pattern;
using Action = TensorAction;
using Status = TensorStatus;
constexpr int target = 11;

// Sentinelles sur 64 pas. Avec salt = 0, entrée des vecteurs figés de test_beta05_compose.cpp.
Pattern fixture(int length, unsigned salt = 0) {
  Pattern p;
  p.length = static_cast<std::uint8_t>(length);
  for (int i = 0; i < 64; ++i) {
    p.steps[i] = static_cast<std::uint8_t>((i % 3 ? 128 : 0) | (40 + (5 * i + salt) % 40));
    p.articulation[i] = {static_cast<std::uint8_t>(1 + i), static_cast<std::uint8_t>(1 + (17 * i) % 99),
                         i % 4 == 1, static_cast<std::uint8_t>((13 * i) % 101)};
    for (int c = 0; c < 4; ++c)
      p.curves[c].original[i] = static_cast<std::uint16_t>(i * 2654435761u + c * 977u + salt);
  }
  p.curves[1].linear = p.curves[3].linear = true;
  return p;
}

TensorMemory encode(const Pattern& p) {
  char b[1031], c[517];
  tensor::encodePattern(p, b);
  tensor::encodeExtraCurves(p, c);
  return {b, c};
}

Pattern decode(const TensorMemory& m) {
  Pattern p;
  TK_CHECK(tensor::decodePattern(m.pattern.data(), m.pattern.size(), p));
  TK_CHECK(tensor::decodeExtraCurves(m.curvesCD.data(), m.curvesCD.size(), p));
  return p;
}

std::string counter(std::uint64_t value) {
  char text[19];
  std::snprintf(text, sizeof text, "01%016llX", static_cast<unsigned long long>(value));
  return text;
}

TensorState document(int length) {
  TensorState state;
  for (unsigned i = 0; i < 16; ++i) state.memories[i] = encode(fixture(64, i + 1));
  state.memories[target] = encode(fixture(length));
  state.compositionState = counter(41);
  return state;
}

// Vérification indépendante, y compris les refus. La comparaison porte aussi sur les
// chaînes brutes inchangées, les quinze autres mémoires et les réglages de composition.
Status compare(TensorState& state, Action action, std::uint32_t seed) {
  const bool random = action == Action::Random;
  const int scope = random ? state.randomScope : state.alterScope;
  const bool old = random ? state.randomGenerationVersion != "06" : state.alterGenerationVersion != "03";
  auto expected = state;
  auto& memory = expected.memories[target];
  const auto original = decode(memory);
  const auto canonical = encode(original);
  const auto character = static_cast<tensor::CurveCharacter>(state.curveCharacter);
  const auto mode = static_cast<tensor::AlterMode>(state.alterMode);
  const auto amount = static_cast<unsigned>(state.alterAmount);
  tensor::CompositionState initial{}, next{};
  tensor::RandomV3Config config;
  TK_CHECK(tensor::decodeComposition(state.compositionState.data(), 18, initial));
  TK_CHECK(tensor::decodeRandomV3Config(state.randomV3Config.data(), state.randomV3Config.size(), config));
  Pattern result;
  std::uint64_t derived = 0;
  Status want;
  if (old && scope >= 5) {
    want = Status::OutOfScope;
  } else if (initial.counter == UINT64_MAX) {
    want = Status::Exhausted;
  } else if (random) {
    TK_CHECK(tensor::deriveComposition(seed, initial, derived));
    const bool ok = old ? tensor::generateRandomPatternV5(original, derived, config,
                                           static_cast<tensor::RandomScope>(scope), character, result)
                        : tensor::generateRandomPatternV6(original, derived, config,
                                           static_cast<tensor::CompositionScope>(scope), character, result);
    want = !ok ? Status::NoNote : !old && encode(result) == canonical ? Status::NoChange : Status::Changed;
    next = {initial.counter + 1, 1};
  } else {
    const auto code = old ? tensor::alterPatternV2(original, memory.pattern.size(), seed, initial, config,
                            static_cast<tensor::RandomScope>(scope), mode, character, amount, result, next)
                          : tensor::alterPatternV3(original, memory.pattern.size(), seed, initial, config,
                            static_cast<tensor::CompositionScope>(scope), mode, character, amount, result, next);
    TK_CHECK(code == tensor::AlterResult::Changed || code == tensor::AlterResult::NoChange);
    want = code == tensor::AlterResult::Changed ? Status::Changed : Status::NoChange;
  }
  if (want == Status::Changed) {
    const auto written = encode(result);
    if (old || written.pattern != canonical.pattern) memory.pattern = written.pattern;
    if (written.curvesCD != canonical.curvesCD) memory.curvesCD = written.curvesCD;
    TK_CHECK(next.version == 1 && next.counter == initial.counter + 1);
    expected.compositionState = counter(next.counter);
  }
  const auto got = composeTensor(state, target, seed, action);
  if (!TK_CHECK(got.status == want && got.derived == derived && state == expected))
    tk::info("T3 composition %s version %s, portee %d, longueur %d, graine %u, mode %d, caractere %d, montant %d",
             random ? "RANDOM" : "ALTER", (random ? state.randomGenerationVersion : state.alterGenerationVersion).c_str(),
             scope, int(original.length), static_cast<unsigned>(seed), state.alterMode, state.curveCharacter, state.alterAmount);
  return got.status;
}

void goldenVectors() {
  // T1 BETA-05 C-A1 et C-A2. Ces mots proviennent des vecteurs figés, indépendamment du codec T3.
  constexpr std::uint16_t cv[2][2][16]{
      {{65345, 61028, 55362, 11081, 63669, 34618, 19896, 16560, 35516, 14687, 29298, 5102, 29710, 6598, 8516, 65114},
       {64208, 60691, 45708, 35298, 43259, 38200, 22743, 22133, 25570, 23547, 19596, 17303, 17780, 12856, 22186, 51022}},
      {{5938, 18178, 51231, 25499, 27778, 15042, 60251, 37255, 13290, 11951, 15600, 41415, 42608, 61726, 54568, 7766},
       {9455, 23381, 36535, 32502, 24024, 29528, 43200, 37013, 18947, 13198, 21142, 35260, 47089, 55157, 44657, 19010}}};
  for (int character : {0, 1}) {
    auto state = document(16);
    state.curveCharacter = character;
    const auto draw = composeTensor(state, target, 0x12345678u, Action::Random);
    TK_CHECK(draw.changed() && draw.derived == UINT64_C(0x1cca65d7809a6e0a) && state.compositionState == counter(42));
    const auto result = decode(state.memories[target]);
    for (int c = 0; c < 2; ++c)
      TK_CHECK(std::equal(cv[c][character], cv[c][character] + 16, result.curves[c + 2].original));
  }
  auto state = document(16);
  state.alterScope = 0;
  TK_CHECK(compare(state, Action::Alter, 0x12345678u) == Status::Changed);
  const auto result = decode(state.memories[target]);
  auto expected = fixture(16);
  expected.curves[2].original[7] = 27372;
  expected.curves[2].original[8] = 53138;
  expected.curves[2].original[13] = 16088;
  expected.curves[2].original[15] = 9532;
  expected.curves[3].original[2] = 62323;
  expected.curves[3].original[8] = 52564;
  expected.curves[3].original[12] = 47793;
  expected.curves[3].original[13] = 11424;
  TK_CHECK(encode(result).curvesCD == encode(expected).curvesCD && state.compositionState == counter(42));
}

void randomAndAlter() {
  const int start = tk::state().failures;
  goldenVectors();
  int cases = 0, random = 0, alter = 0, neutral = 0;
  for (int length : {1, 16, 63, 64}) {
    const auto base = document(length);
    for (auto seed : {0u, 1u, 0x89ABCDEFu, 0xFFFFFFFFu})
      for (int scope = 0; scope < 7; ++scope)
        for (int character : {0, 1})
          for (int mode : {0, 1})
            for (int amount : {0, 1, 25, 100})
              for (auto action : {Action::Random, Action::Alter}) {
                auto state = base;
                state.randomScope = state.alterScope = scope;
                state.curveCharacter = character;
                state.alterMode = mode;
                state.alterAmount = amount;
                const auto result = compare(state, action, seed);
                if (result == Status::Changed) {
                  if (action == Action::Random) ++random;
                  else ++alter;
                } else if (result == Status::NoChange) ++neutral;
                ++cases;
              }
  }
  TK_CHECK(cases == 3584 && random > 0 && alter > 0 && neutral > 0 && random + alter + neutral == cases);
  // Repartir ensuite du compteur documentaire et des deux chaînes, sans recopier de moteur.
  auto direct = document(63);
  direct.alterScope = 0;
  for (int i = 0; i < 6; ++i) TK_CHECK(compare(direct, i % 2 ? Action::Alter : Action::Random, 7) == Status::Changed);
  auto restored = document(63);
  restored.alterScope = 0;
  restored.memories[target] = direct.memories[target];
  restored.compositionState = direct.compositionState;
  for (int i = 0; i < 32; ++i) {
    const auto action = i % 2 ? Action::Alter : Action::Random;
    const auto a = compare(direct, action, 7);
    const auto b = composeTensor(restored, target, 7, action);
    TK_CHECK(a == Status::Changed && b.changed() && restored == direct);
  }
  TK_CHECK(restored.compositionState == counter(79));
  tk::result("T3-RNG-01", tk::state().failures == start,
             "%d cas croises, RANDOM V6 %d, ALTER V3 %d, neutres %d, vecteurs T1 C-A1/C-A2, 32 reprises exactes",
             cases, random, alter, neutral);
}

void injectChanges() {
  const auto original = fixture(16);
  // Une altération à la fois, y compris au-delà de la fin de la séquence.
  for (bool historical : {false, true})
    for (int scope = 0; scope < (historical ? 5 : 7); ++scope) {
      auto changed = original;
      ++changed.length;
      TK_CHECK(!tensorChangesWithinScope(original, changed, scope, historical));
      for (int c = 0; c < 4; ++c) {
        changed = original;
        changed.curves[c].linear = !changed.curves[c].linear;
        TK_CHECK(!tensorChangesWithinScope(original, changed, scope, historical));
      }
      for (int i = 0; i < 64; ++i) {
        const auto inject = [&](int field, auto alter) {
          auto candidate = original;
          alter(candidate);
          const bool allowed = i < 16 && (scope == 0 || scope == field) && (!historical || field < 5);
          TK_CHECK(tensorChangesWithinScope(original, candidate, scope, historical) == allowed);
        };
        inject(1, [i](Pattern& p) { p.steps[i] ^= 1; });
        inject(2, [i](Pattern& p) { p.steps[i] ^= 128; });
        inject(2, [i](Pattern& p) { ++p.articulation[i].level; });
        inject(2, [i](Pattern& p) { p.articulation[i].lengthPercent = p.articulation[i].lengthPercent == 1 ? 2 : 1; });
        inject(2, [i](Pattern& p) { p.articulation[i].tie = !p.articulation[i].tie; });
        inject(2, [i](Pattern& p) { p.articulation[i].probability = p.articulation[i].probability == 0 ? 1 : 0; });
        for (int c = 0; c < 4; ++c) inject(3 + c, [=](Pattern& p) { p.curves[c].original[i] ^= 1; });
      }
    }
}

void storedFormats() {
  const auto base = document(16);
  constexpr int lengths[]{0, 132, 646, 902, 1030};
  for (int n = 0; n < 5; ++n)
    for (bool cd : {false, true})
      for (int scope = 0; scope < 7; ++scope) {
        auto state = base;
        auto& m = state.memories[target];
        m.pattern.resize(static_cast<std::size_t>(lengths[n]));
        if (n) m.pattern[1] = "01235"[n];
        if (!cd) m.curvesCD.clear();
        const auto original = m;
        state.alterScope = scope;
        const auto status = compare(state, Action::Alter, 9);
        if (scope == 0 || scope >= 5) TK_CHECK(status == Status::Changed && m.curvesCD != original.curvesCD);
        if (scope >= 5 || !n) TK_CHECK(m.pattern == original.pattern);
        if (scope >= 1 && scope <= 4) {
          TK_CHECK(m.curvesCD == original.curvesCD);
          if (!n || (n == 1 && scope >= 3)) TK_CHECK(status == Status::NoChange);
          else TK_CHECK(status == Status::Changed && m.pattern.size() == 1030);
        }
      }
  // Même contenu décodé, mais les courbes A/B n'existent pour ALTER que sur le B5 écrit ici.
  auto state = base;
  state.alterScope = 3;
  state.memories[target] = {};
  TK_CHECK(compare(state, Action::Alter, 1) == Status::NoChange);
  state.memories[target].pattern = encode(Pattern{}).pattern;
  TK_CHECK(compare(state, Action::Alter, 1) == Status::Changed);
}

void edgeCases() {
  const auto base = document(16);
  for (auto action : {Action::Random, Action::Alter}) {
    const auto refuse = [action](TensorState state, Status reason, int index = target) {
      const auto before = state;
      const auto got = composeTensor(state, index, 1, action);
      TK_CHECK(got.status == reason && !got.changed() && state == before);
    };
    for (int index : {-1, 16}) refuse(base, Status::Invalid, index);
    for (auto version : {"", "00", "1", "07", "006"}) {
      auto state = base;
      state.randomGenerationVersion = state.alterGenerationVersion = version;
      refuse(state, Status::Unsupported);
    }
    for (int scope : {-1, 7}) {
      auto state = base;
      state.randomScope = state.alterScope = scope;
      refuse(state, Status::OutOfScope);
    }
    auto state = base;
    state.randomV3Config[0] = 'a';
    refuse(state, Status::Invalid);
    state = base;
    state.compositionState[1] = '2';
    refuse(state, Status::Invalid);
    state.compositionState.pop_back();
    refuse(state, Status::Invalid);
    state = base;
    state.curveCharacter = 2;
    refuse(state, Status::Invalid);
    state = base;
    state.randomScope = state.alterScope = 5;
    state.memories[target].pattern[0] = 'x';
    refuse(state, Status::Invalid);
    state = base;
    state.memories[target].curvesCD[0] = 'x';
    for (int scope : {0, 5, 6}) {
      state.randomScope = state.alterScope = scope;
      refuse(state, Status::Invalid);
    }
    state.randomScope = state.alterScope = 3;
    const auto malformed = state.memories[target].curvesCD;
    TK_CHECK(composeTensor(state, target, 1, action).changed() && state.memories[target].curvesCD == malformed);
    state = base;
    state.alterScope = 0;
    state.compositionState = counter(UINT64_MAX - 1);
    TK_CHECK(compare(state, action, 1) == Status::Changed && state.compositionState == counter(UINT64_MAX));
    refuse(state, Status::Exhausted);
  }
  auto state = base;
  for (int value : {-1, 101}) {
    state.alterAmount = value;
    const auto before = state;
    TK_CHECK(composeTensor(state, target, 1, Action::Alter).status == Status::Invalid && state == before);
  }
  state.alterAmount = 25;
  state.alterMode = 2;
  const auto before = state;
  TK_CHECK(composeTensor(state, target, 1, Action::Alter).status == Status::Invalid && state == before);
  for (int scope = 0; scope < 7; ++scope) {
    state = base;
    state.randomV3Config = "3D3D00003214";  // 61 seul, hors de la gamme de do majeur.
    state.randomScope = state.alterScope = scope;
    auto alter = state;
    TK_CHECK(compare(state, Action::Random, 1) == (scope <= 1 ? Status::NoNote : Status::Changed));
    TK_CHECK(compare(alter, Action::Alter, 1) == (scope == 1 ? Status::NoChange : Status::Changed));
  }
  state = base;
  state.memories[target] = {};
  state.randomScope = 1;
  state.randomV3Config = "3C3C00000000";
  TK_CHECK(compare(state, Action::Random, 1) == Status::NoChange && state.memories[target].pattern.empty());
  state.randomGenerationVersion = "05";
  TK_CHECK(compare(state, Action::Random, 1) == Status::Changed && state.memories[target].pattern.size() == 1030);
  TK_CHECK(compare(state, Action::Random, 1) == Status::Changed && state.compositionState == counter(43));
}

void imageAndEdit() {
  TensorState state;
  TensorImage image;
  std::string error;
  TK_CHECK(prepareTensorImage(state, 1, image, error) && !image.notes && image.generation == 1);
  TK_CHECK(state.setEditFollow(false, target) && state.editTarget(4) == target);
  TK_CHECK(state.selectEditMemory(3) && state.editTarget(4) == 3);
  TK_CHECK(state.setEditFollow(true, target) && state.editTarget(4) == 4 && state.editMemory == 3);
  const int frozen = state.editTarget(target);
  TK_CHECK(state.editTarget(2) == 2 && frozen == target);
  Pattern p;
  p.steps[63] |= 128;
  TK_CHECK(editTensorMemory(state, frozen, p).changed() && state.memories[target].curvesCD.empty());
  TK_CHECK(prepareTensorImage(state, 2, image, error) && !image.notes && image.patterns[target].steps[63] == 188);
  p.length = 64;
  TK_CHECK(editTensorMemory(state, frozen, p).changed());
  TK_CHECK(prepareTensorImage(state, 3, image, error) && image.notes && image.patterns[target].length == 64);
  const auto before = state;
  TK_CHECK(editTensorMemory(state, frozen, p).status == Status::NoChange && state == before);
  p.articulation[63].lengthPercent = 129;
  TK_CHECK(editTensorMemory(state, frozen, p).status == Status::Invalid && state == before);
  state.memories[15].pattern = "B5";
  TK_CHECK(!prepareTensorImage(state, 4, image, error) && !error.empty() && image.generation == 3 && image.notes);
}

void scopes() {
  const int start = tk::state().failures;
  const auto base = document(16);
  int accepted = 0, rejected = 0;
  for (auto action : {Action::Random, Action::Alter})
    for (int version = 1; version <= (action == Action::Random ? 6 : 3); ++version)
      for (int scope = 0; scope < 7; ++scope) {
        auto state = base;
        (action == Action::Random ? state.randomGenerationVersion : state.alterGenerationVersion) =
            "0" + std::to_string(version);
        state.randomScope = state.alterScope = scope;
        const auto status = compare(state, action, 0x89ABCDEFu);
        if (status == Status::OutOfScope) ++rejected;
        if (status == Status::Changed) ++accepted;
      }
  TK_CHECK(accepted == 49 && rejected == 14);
  injectChanges();
  storedFormats();
  edgeCases();
  imageAndEdit();
  tk::result("T3-SCOPE-01", tk::state().failures == start,
             "9 versions x 7 portees, %d acceptees, %d refus, garde sur 64 pas, B1/B2/B3/B5/C1/vide, compteur 64 bits",
             accepted, rejected);
}

// Recalculer une somme valide pour distinguer les refus de format des refus d'intégrité.
void seal(TensorClipboard& clip) {
  std::uint32_t hash = 0x811C9DC5;
  const auto end = clip.size - 4;
  for (std::size_t i = 0; i < end; ++i) {
    hash ^= clip.bytes[i];
    hash *= 0x01000193;
  }
  for (unsigned k = 0; k < 4; ++k) clip.bytes[end + k] = static_cast<std::uint8_t>(hash >> (24 - 8 * k));
}

void checkClipboard(TensorClipboard clip, int source, const TensorMemory& m) {
  const auto b = m.pattern.size(), c = m.curvesCD.size();
  const auto& p = clip.bytes;
  if (!TK_CHECK(clip.size == 10 + b + c && clip.size <= 1556)) return;
  TK_CHECK(p[0] == 1 && p[1] == source && p[2] == b / 256 && p[3] == b % 256 && p[4] == c / 256 && p[5] == c % 256);
  TK_CHECK(std::memcmp(p.data() + 6, m.pattern.data(), b) == 0);
  TK_CHECK(std::memcmp(p.data() + 6 + b, m.curvesCD.data(), c) == 0);
  const auto original = p;
  seal(clip);
  TK_CHECK(p == original);
}

void invalidClipboard() {
  auto state = document(16);
  TensorClipboard valid;
  if (!TK_CHECK(copyTensorMemory(state, 1, valid).status == Status::Copied && valid.size == 1556)) return;
  const auto reject = [&](const TensorClipboard& clip, int index = target, Status want = Status::Invalid) {
    const auto before = state;
    TK_CHECK(pasteTensorMemory(state, index, clip).status == want && state == before);
  };
  reject({}, target, Status::Empty);
  for (int index : {-1, 16}) reject(valid, index);
  for (unsigned size : {1u, 9u, 10u, 1555u, 1557u}) {
    auto bad = valid;
    bad.size = size;
    reject(bad);
  }
  // Une donnée licite mais altérée, puis la somme elle-même.
  for (int offset : {10, 1555}) {
    auto bad = valid;
    bad.bytes[offset] ^= 1;
    reject(bad);
  }
  for (int offset : {0, 1, 2, 3, 4, 5, 6, 1036}) {
    auto bad = valid;
    bad.bytes[offset] = 0xFF;
    seal(bad);
    reject(bad);
  }
  auto truncated = valid;
  --truncated.bytes[3];  // Longueur interne plus courte, taille totale inchangée.
  seal(truncated);
  reject(truncated);
  for (int index : {-1, 16, target}) {
    if (index == target) state.memories[target].curvesCD[2] = 'G';
    const auto before = state;
    auto previous = valid;
    TK_CHECK(copyTensorMemory(state, index, previous).status == Status::Invalid && state == before);
    TK_CHECK(previous.bytes == valid.bytes && previous.size == valid.size);
  }
  reject(valid);
}

void copyPaste() {
  const int start = tk::state().failures;
  const auto base = document(16);
  int scenarios = 0, pasted = 0, identical = 0, same = 0;
  for (int source = 0; source < 16; ++source)
    for (int dest = 0; dest < 16; ++dest)
      for (int variant = 0; variant < 7; ++variant) {
        auto state = base;
        auto src = encode(fixture(64, static_cast<unsigned>(source + 1)));
        auto dst = encode(fixture(64, static_cast<unsigned>(dest + 101)));
        switch (variant) {
          case 0: dst = {}; break;
          case 1: dst.pattern = src.pattern; break;
          case 2: dst.curvesCD = src.curvesCD; break;
          case 3: src.pattern.clear(); break;
          case 4: src = {}; break;
          case 5: src.pattern.resize(132); src.pattern[1] = '1'; src.curvesCD.clear(); break;
          case 6: dst = src; break;
        }
        state.memories[dest] = dst;
        state.memories[source] = src;
        const auto before = state;
        TensorClipboard clip;
        TK_CHECK(copyTensorMemory(state, state.editTarget(source), clip).status == Status::Copied && state == before);
        checkClipboard(clip, source, src);
        state.memories[source] = encode(fixture(7, 150));
        auto expected = state;
        const auto result = pasteTensorMemory(state, state.editTarget(dest), clip);
        if (source == dest) {
          TK_CHECK(result.status == Status::SameSource);
          ++same;
        } else if (src == dst) {
          TK_CHECK(result.status == Status::NoChange);
          ++identical;
        } else {
          expected.memories[dest] = src;
          TK_CHECK(result.changed());
          ++pasted;
        }
        TK_CHECK(state == expected);
        if (source != dest) TK_CHECK(pasteTensorMemory(state, dest, clip).status == Status::NoChange && state == expected);
        ++scenarios;
      }
  TK_CHECK(scenarios == 16 * 16 * 7 && same == 16 * 7 && identical == 240 && pasted == 1440);
  invalidClipboard();
  tk::result("T3-COPY-01", tk::state().failures == start,
             "16 x 16 x 7, %d collages, %d identiques, %d meme source, capture figee et rejets de format et somme",
             pasted, identical, same);
}
}  // namespace

void runTensorCompositionTests() {
  randomAndAlter();
  scopes();
  copyPaste();
}
