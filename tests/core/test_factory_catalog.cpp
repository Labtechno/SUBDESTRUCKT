// Factory catalogue: keep the seven legacy assets, validate the expanded XY material.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/StateCodec.h"
#include "core/WtAssets.h"
#include "dsp/DspConstants.h"
#include "dsp/WtBank.h"

using namespace sbd;
namespace {
const std::array<const char*, 7> legacyIds{{"factory:saw", "factory:basic", "factory:pwm", "factory:harmonic",
                                         "factory:metal", "factory:fold", "factory:formant"}};

// Frozen pre-expansion construction. Comparing on the current platform avoids encoding Linux libm rounding
// into a macOS oracle. No new catalogue-generation code is used by this compatibility fixture.
std::shared_ptr<const WtBank> legacyReference(int index) {
  const std::string id = legacyIds[static_cast<size_t>(index)];
  if (index == 0) return WtBank::buildB5Saw(id, "legacy");
  std::vector<float> raw;
  int nx = 16, ny = 1;
  auto append = [&](const std::vector<float>& w) { raw.insert(raw.end(), w.begin(), w.end()); };
  switch (index) {
    case 1:
      nx = 4;
      append(WtGenerator::sine()); append(WtGenerator::triangle()); append(WtGenerator::saw()); append(WtGenerator::square());
      break;
    case 2:
      for (int i = 0; i < 16; ++i) append(WtGenerator::pulse(0.5 - 0.45 * i / 15.0));
      break;
    case 3:
      ny = 4;
      for (int t = 0; t < 4; ++t) for (int i = 0; i < 16; ++i) {
        const int n = 1 + i * 4;
        std::vector<double> a(static_cast<size_t>(n)), p(static_cast<size_t>(n), 0.0);
        for (int h = 1; h <= n; ++h) a[static_cast<size_t>(h - 1)] = std::pow(h, -(0.5 + 0.5 * t));
        append(WtGenerator::additive(a, p));
      }
      break;
    case 4:
      ny = 4;
      for (int t = 0; t < 4; ++t) for (int i = 0; i < 16; ++i)
        append(WtGenerator::randomSpectrum(0x51DE57ULL + 97ULL * t + i, 512, 0.6 + 0.2 * t, 0.05 + 0.06 * i));
      break;
    case 5:
      for (int i = 0; i < 16; ++i) append(WtGenerator::foldedSine(1.0 + 0.6 * i));
      break;
    case 6:
      ny = 4;
      for (int t = 0; t < 4; ++t) for (int i = 0; i < 16; ++i)
        append(WtGenerator::formant(2.0 + i * 1.5, 6.0 + i * 3.0 + t * 6.0, 1.5 + t));
      break;
    default: return nullptr;
  }
  std::string error;
  return WtBank::build(id, "legacy", nx, ny, raw, WtBank::Options{}, error);
}

double spectralDistance(const WtBank& bank, int a, int b) {
  const float* x = bank.specMag(a), *y = bank.specMag(b);
  double xx = 0, yy = 0, xy = 0;
  for (int h = 0; h < WtBank::kHarmonics; ++h) {
    xx += double(x[h]) * x[h]; yy += double(y[h]) * y[h]; xy += double(x[h]) * y[h];
  }
  if (xx < 1e-14 || yy < 1e-14) return 0;
  return std::sqrt(std::max(0.0, 2.0 - 2.0 * xy / std::sqrt(xx * yy)));
}

std::string magnitudeSignature(const WtBank& bank) {
  std::vector<std::int32_t> values;
  values.reserve(static_cast<size_t>(bank.numWaves()) * WtBank::kHarmonics);
  for (int wave = 0; wave < bank.numWaves(); ++wave) {
    const float* mag = bank.specMag(wave);
    double e = 0;
    for (int h = 0; h < WtBank::kHarmonics; ++h) e += double(mag[h]) * mag[h];
    const double scale = 100000.0 / std::sqrt(std::max(e, 1e-30));
    for (int h = 0; h < WtBank::kHarmonics; ++h) values.push_back(static_cast<std::int32_t>(std::llround(mag[h] * scale)));
  }
  return sha256Hex(values.data(), values.size() * sizeof(values[0]));
}
} // namespace

void runFactoryCatalogTests() {
  const auto& ids = FactoryBanks::ids();
  std::set<std::string> uniqueIds(ids.begin(), ids.end()), names;
  bool catalog = ids.size() == 30 && uniqueIds.size() == ids.size();
  for (size_t i = 0; i < legacyIds.size(); ++i) catalog = catalog && i < ids.size() && ids[i] == legacyIds[i];
  for (const auto& id : ids) {
    names.insert(FactoryBanks::displayName(id));
    int nx = 0, ny = 0;
    const bool metadata = FactoryBanks::dimensions(id, nx, ny);
    const auto bank = FactoryBanks::get(id);
    catalog = catalog && metadata && bank && nx == bank->nx() && ny == bank->ny();
  }
  int unknownNx = 0, unknownNy = 0;
  catalog = catalog && !FactoryBanks::dimensions("factory:missing-catalogue-test", unknownNx, unknownNy);
  catalog = catalog && names.size() == ids.size() && !FactoryBanks::get("factory:missing-catalogue-test");
  TK_CHECK(catalog);
  tk::result("WT-CAT-01", catalog, "30 identifiants/noms uniques et dimensions de catalogue exactes ; sept identifiants historiques et ordre conserves");

  bool legacy = true;
  for (size_t i = 0; i < legacyIds.size(); ++i) {
    const auto actual = FactoryBanks::get(legacyIds[i]), expected = legacyReference(static_cast<int>(i));
    bool same = actual && expected && actual->nx() == expected->nx() && actual->ny() == expected->ny() &&
                actual->precise() == expected->precise() && actual->raw() == expected->raw();
    if (same) for (int w = 0; w < actual->numWaves() && same; ++w)
      for (int l = 0; l < WtBank::kLevels && same; ++l) for (int s = 0; s <= WtBank::kLength; ++s) {
        const double a = actual->sample(w, l, s), b = expected->sample(w, l, s);
        if (std::memcmp(&a, &b, sizeof a) != 0) { same = false; break; }
      }
    if (!same) tk::info("legacy mismatch: %s", legacyIds[i]);
    legacy = TK_CHECK(same) && legacy;
  }
  tk::result("WT-CAT-02", legacy, "sept banques historiques : contenu brut et tous les niveaux mip identiques bit a bit a leur construction precedente");

  bool signal = true, axes = true, state = true, unique = true;
  double maxDc = 0, maxPeak = 0, minX = std::numeric_limits<double>::max(), minY = minX;
  std::set<std::string> rawSignatures, magSignatures;
  int added = 0;
  for (size_t k = legacyIds.size(); k < ids.size(); ++k) {
    const auto& id = ids[k];
    auto b = FactoryBanks::get(id);
    if (!TK_CHECK(bool(b))) { signal = axes = state = unique = false; continue; }
    ++added;
    bool clean = b->nx() >= 4 && b->ny() >= 3 && b->raw().size() == static_cast<size_t>(b->numWaves() * WtBank::kLength);
    for (float v : b->raw()) clean = clean && std::isfinite(v) && std::abs(v) <= 64.0f;
    for (int w = 0; w < b->numWaves(); ++w) for (int l = 0; l < WtBank::kLevels; ++l) {
      double dc = 0, peak = 0;
      for (int s = 0; s < WtBank::kLength; ++s) {
        const double v = b->sample(w, l, s);
        clean = clean && std::isfinite(v);
        dc += v; peak = std::max(peak, std::abs(v));
      }
      dc = std::abs(dc / WtBank::kLength);
      maxDc = std::max(maxDc, dc); maxPeak = std::max(maxPeak, peak);
      clean = clean && dc < 1e-6 && peak <= 2.0 && b->sample(w, l, 0) == b->sample(w, l, WtBank::kLength);
      if (l == 0) clean = clean && std::abs(peak - 1.0) < 2e-6;
    }
    if (!clean) tk::info("signal check: %s", id.c_str());
    signal = TK_CHECK(clean) && signal;

    bool xy = true;
    for (int y = 0; y < b->ny(); ++y) {
      double span = 0;
      for (int x = 1; x < b->nx(); ++x) span = std::max(span, spectralDistance(*b, y * b->nx(), y * b->nx() + x));
      minX = std::min(minX, span); xy = xy && span >= 0.1;
      if (span < .1) tk::info("inactive X span: %s row %d = %.6f", id.c_str(), y, span);
    }
    for (int x = 0; x < b->nx(); ++x) {
      double span = 0;
      for (int y = 1; y < b->ny(); ++y) span = std::max(span, spectralDistance(*b, x, y * b->nx() + x));
      minY = std::min(minY, span); xy = xy && span >= 0.1;
      if (span < .1) tk::info("inactive Y span: %s column %d = %.6f", id.c_str(), x, span);
    }
    axes = TK_CHECK(xy) && axes;
    const std::string raw = sha256Hex(b->raw().data(), b->raw().size() * sizeof(float));
    unique = rawSignatures.insert(raw).second && magSignatures.insert(magnitudeSignature(*b)).second && unique;

    PluginState s = defaultState(), roundtrip;
    s.bank = id; s.params[ParamId::WtX] = .37f; s.params[ParamId::WtY] = .63f;
    std::string error;
    const bool saved = validateState(s, error) && decodeState(encodeState(s, "factory-catalog-test", StateScope::Preset), roundtrip, error) &&
                       roundtrip == s && resolveBank(roundtrip.bank).get() == b.get() && FactoryBanks::get(id).get() == b.get();
    if (!saved) tk::info("state check: %s %s", id.c_str(), error.c_str());
    state = TK_CHECK(saved) && state;
  }
  signal = signal && added == 23;
  axes = axes && added == 23;
  unique = unique && rawSignatures.size() == 23 && magSignatures.size() == 23;
  state = state && added == 23;
  TK_CHECK(unique);
  tk::result("WT-CAT-03", signal, "23 banques XY : echantillons finis, DC < 1e-6, niveau0 normalise, gardes exactes ; DC max %.3g ; crete mip max %.4f", maxDc, maxPeak);
  tk::result("WT-CAT-04", axes && unique, "23 contenus et spectres distincts ; variation spectrale normalisee >= 0.1 sur chaque parcours X/Y ; minima X %.4f Y %.4f", minX, minY);
  tk::result("WT-CAT-05", state, "23 presets references charges par le codec natif ; resolution de banque correcte et cache partage sans reconstruction");
}
