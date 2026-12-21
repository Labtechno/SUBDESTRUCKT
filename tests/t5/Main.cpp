// T5 — exécutables séparés. Le banc audio reste indépendant de JUCE.
#include "Support.h"
#if defined(T5_UI)
#include "ui/DisplayPrefs.h"
#include "ui/HelpBubbles.h"
#include "ui/MicroChoice.h"
#include <fstream>
#include <map>

namespace t5 {
static std::string pixelFile;

// Exécuter exactement ce dessin sur les deux arbres. Fichiers éphémères,
// sans encodage, tolérance nulle, même moteur logiciel de JUCE.
bool legacyControls() {
  using namespace sbd;
  using namespace sbd::ui;
#if defined(T5_PAINT_REFERENCE)
  std::ofstream pixels(pixelFile, std::ios::binary);
#else
  std::ifstream pixels(pixelFile, std::ios::binary);
  std::vector<char> reference;
  int paired = 0;
#endif
  T5_CHECK(pixels.good());
  SubdestrucktProcessor processor(juce::File::getCurrentWorkingDirectory().getChildFile("legacy-presets")
                                     .getFullPathName().toStdString());
  // S1. Vérifier la création avant de comparer les dessins au même réglage.
  const int limiter = idx(ParamId::OutLimiter);
  auto* key = processor.parameters().param(limiter);
  T5_CHECK(key && key->getDefaultValue() == 0.f && paramSpec(limiter).defaultValue == 0.f);
#if defined(T5_PAINT_REFERENCE)
  T5_CHECK(key->getValue() == 0.f && processor.parameters().base(limiter) == 0.f);
#else
  T5_CHECK(key->getValue() == 1.f && processor.parameters().base(limiter) == 1.f);
  key->setValue(0.f);
#endif
  T5_CHECK(key->getValue() == 0.f && processor.parameters().base(limiter) == 0.f);
  UiContext ctx{processor, {}};
  int count = 0;
  std::uint64_t total = 0;
  auto compare = [&](juce::Component& c, int i, int width, int height, bool workflow) {
    day::enable(c);
    c.getProperties().set("dayWorkflow", workflow);
    c.setSize(width, height);
    c.setVisible(true);
    for (const float scale : {.75f, 1.f, 1.25f, 1.5f}) {
      juce::Image image(juce::Image::ARGB, juce::roundToInt(width * scale), juce::roundToInt(height * scale),
                        true, juce::SoftwareImageType{});
      {
        juce::Graphics g(image);
        g.addTransform(juce::AffineTransform::scale(scale));
        c.paintEntireComponent(g, false);
      }
      const juce::Image::BitmapData data(image, juce::Image::BitmapData::readOnly);
      const auto bytes = static_cast<std::size_t>(data.width * data.pixelStride);
#if !defined(T5_PAINT_REFERENCE)
      // Only the denominator of the list counter varies. Paint both entire expectations.
      const auto id = static_cast<ParamId>(i);
      const bool typeList = !workflow && (id == ParamId::FltWtType || id == ParamId::FltFmType || id == ParamId::FltGlType);
      juce::Image five, six;
      bool changed = false;
      if (typeList) {
        auto* track = dynamic_cast<SynapticTrack*>(&c);
        T5_CHECK(track && track->r1() && !track->segmented() && track->shownBase() == 0.f);
        sbd::r2::TrackView v;
        v.mode = sbd::r2::TrackMode::List;
        v.label = "TYPE";
        v.options = juce::StringArray{"OFF", "F1 MULTI", "F2 COMB", "F3 DRIVE", "F4 MODAL"};
        auto paint = [&] {
          juce::Image expected(juce::Image::ARGB, data.width, data.height, true, juce::SoftwareImageType{});
          juce::Graphics g(expected);
          g.addTransform(juce::AffineTransform::scale(scale));
          day::track(g, c.getLocalBounds(), v, day::componentAccent(c, v.domain));
          return expected;
        };
        five = paint();
        v.options.add("F5 FORMANT");
        T5_CHECK(track->labelShown() == v.label && track->optionsShown() == v.options && track->count() == 6);
        six = paint();
        ++paired;
      }
#endif
      bool visible = false;
      for (int y = 0; y < data.height; ++y) {
        const auto* row = reinterpret_cast<const char*>(data.getLinePointer(y));
        if (!visible) visible = std::any_of(row, row + bytes, [](char v) { return v != 0; });
#if defined(T5_PAINT_REFERENCE)
        pixels.write(row, static_cast<std::streamsize>(bytes));
#else
        reference.resize(bytes);
        pixels.read(reference.data(), static_cast<std::streamsize>(bytes));
        if (typeList) {
          const juce::Image::BitmapData oldImage(five, juce::Image::BitmapData::readOnly);
          const juce::Image::BitmapData newImage(six, juce::Image::BitmapData::readOnly);
          T5_CHECK(pixels.good() && std::memcmp(oldImage.getLinePointer(y), reference.data(), bytes) == 0);
          T5_CHECK(std::memcmp(newImage.getLinePointer(y), row, bytes) == 0);
          changed |= std::memcmp(row, reference.data(), bytes) != 0;
        } else if (!pixels.good() || std::memcmp(row, reference.data(), bytes)) {
          std::fprintf(stderr, "Pixels historiques : %s, zoom %.2f, ligne %d, workflow %d\n",
                       paramSpec(static_cast<ParamId>(i)).stableId, scale, y, int(workflow));
          return false;
        }
#endif
      }
#if !defined(T5_PAINT_REFERENCE)
      T5_CHECK(!typeList || changed);
#endif
      T5_CHECK(visible && pixels.good());
      ++count;
      total += static_cast<std::uint64_t>(data.width) * data.height;
    }
    return true;
  };
  // A1. Les deux moteurs graphiques reçoivent successivement les mêmes
  // légendes. Les noms propres à chaque registre sont contrôlés séparément.
  struct Names { std::string before, after; };
  std::map<std::string, Names> envelopes;
  const char* keys[]{"wt", "fm", "aux1", "aux2"};
  const char* old[]{"WT", "FM", "AUX1", "AUX2"};
  const struct { const char *id, *title; } fields[]{
      {"curve", "Curve"}, {"loop", "Loop"}, {"trigger", "Trigger"}, {"sync", "Tempo Sync"}};
  for (int j = 0; j < 4; ++j) for (const auto& field : fields) {
    envelopes.emplace(std::string("env.") + keys[j] + "." + field.id,
                      Names{std::string("ENV ") + old[j] + " " + field.title,
                            "ENV " + std::to_string(j + 1) + " " + field.title});
  }
  std::map<int, std::string> secondPass;
  for (int i = 0; i < kNumSoundParams; ++i) {
    const auto id = static_cast<ParamId>(i);
    const auto type = paramSpec(id).type;
    auto c = makeControl(ctx, id);
    T5_CHECK(compare(*c, i, 160, 96, false));
    if (type == ParamType::Bool || type == ParamType::Choice) {
      std::string caption = paramSpec(id).name;
      const auto entry = envelopes.find(paramSpec(id).stableId);
      const bool renamed = entry != envelopes.end();
      if (renamed) {
        const auto& names = entry->second;
#if defined(T5_PAINT_REFERENCE)
        T5_CHECK(caption == names.before);
#else
        T5_CHECK(caption == names.after);
#endif
        caption = names.before;
        secondPass.emplace(i, names.after);
        envelopes.erase(entry);
      }
      MicroChoice compact(ctx, id, juce::String(caption), day::graphite);
      if (renamed) T5_CHECK(compact.labelShown().toStdString() == caption);
      T5_CHECK(compare(compact, i, 64, 74, true));
    } else {
      auto compact = makeControl(ctx, id, Density::Micro);
      T5_CHECK(compare(*compact, i, 64, 74, true));
    }
  }
  T5_CHECK(count == 735 * 8 && envelopes.empty() && secondPass.size() == 16);
  for (const auto& [i, caption] : secondPass) {
    MicroChoice compact(ctx, static_cast<ParamId>(i), juce::String(caption), day::graphite);
    T5_CHECK(compact.labelShown().toStdString() == caption);
    T5_CHECK(compare(compact, i, 64, 74, true));
  }
#if defined(T5_PAINT_REFERENCE)
  pixels.flush();
  T5_CHECK(pixels.good());
#else
  T5_CHECK(paired == 12 && count - paired == 5932 && total == 79787040);
  T5_CHECK(pixels.peek() == std::char_traits<char>::eof() && pixels.eof());
#endif
  std::printf("Comparaison historique : %d paramètres, %d dessins, %llu pixels\n",
              kNumSoundParams, count, static_cast<unsigned long long>(total));
  return count == 735 * 8 + 16 * 4;
}
}  // namespace t5
#else
#include "TestKit.h"

#include <cstdlib>
#include <new>

// Même compteur par fil que G-18. RTSan couvre aussi malloc/free et les verrous.
void* operator new(std::size_t n) {
  if (tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  if (void* p = std::malloc(n ? n : 1)) return p;
  throw std::bad_alloc();
}
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete(void* p) noexcept {
  if (p && tk::countingAllocations().load(std::memory_order_relaxed)) tk::allocationCount().fetch_add(1);
  std::free(p);
}
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { operator delete(p); }
#endif

int main(int argc, char** argv) {
#if defined(T5_UI)
  if (argc != 3) return 2;
  juce::ScopedJuceInitialiser_GUI gui;
  const juce::File temp(juce::String::fromUTF8(argv[1]));
  if (temp.createDirectory().failed() || !temp.setAsCurrentWorkingDirectory()) return 2;
  t5::pixelFile = argv[2];
  sbd::ui::DisplayPrefs::setPathOverride(temp.getChildFile("display.txt").getFullPathName().toStdString());
  sbd::ui::help::Prefs::setPathOverride(temp.getChildFile("help.txt").getFullPathName().toStdString());
  sbd::MidiLearnMap::setPathOverride(temp.getChildFile("midi.txt").getFullPathName().toStdString());
#else
  (void)argc;
  (void)argv;
#endif
#if defined(T5_PAINT_REFERENCE)
  return t5::legacyControls() ? 0 : 1;
#else
  constexpr struct {
    const char* id;
    bool (*test)();
    const char* detail;
  } criteria[] = {
#if !defined(T5_UI)
      {"T5-CLOCK-01", t5::clockTest, "transport, horloge et lecture"},
      {"T5-OBS-01", t5::obsTest, "observations et historique des quatre pistes"},
      {"T5-RT-01", t5::rtTest, "publication, export, Panic et suspension"},
#else
      {"T5-TX-01", t5::txTest, "captures, restauration et notifications"},
      {"T5-BIND-01", t5::bindTest, "46 + 1 liaisons et alias, commandes historiques au pixel près"},
      {"T5-MICRO-01", t5::microTest, "17 Micro et graine à deux mots"},
      {"T5-MEM-01", t5::memTest, "16 mémoires, demande, attente, lecture et édition"},
      {"T5-COPY-01", t5::copyTest, "copie et collage sur mémoires figées"},
      {"T5-LIVE-01", t5::liveTest, "lecture réelle, transport, Gate et péremption"},
      {"T5-PAGE-01", t5::pageTest, "longueur, pages et suivi de lecture"},
      {"T5-STROKE-01", t5::strokeTest, "tracés, interpolation, captures et abandon"},
      {"T5-GATE-01", t5::gateTest, "articulations, liaisons et politique"},
      {"T5-CV-01", t5::cvTest, "quatre courbes, deux tours, polarités, modes et sélection"},
      {"T5-PITCH-01", t5::pitchTest, "gammes, mutation et graine"},
      {"T5-DRIFT-01", t5::driftTest, "réglages et sorties des quatre courbes"},
      {"T5-SCOPE-01", t5::scopeTest, "portées et réglages de composition"},
      {"T5-COMPOSE-01", t5::composeTest, "versions, tirages et refus"},
      {"T5-DIAG-01", t5::diagTest, "journal local et fermeture du dialogue"},
      {"T5-UNDO-01", t5::undoTest, "historique commun et abandon des gestes"},
      {"T5-ISOL-01", t5::isolTest, "isolation du son, des instances et des projets"},
      {"T5-BAR-01", t5::barTest, "navigation, états et limites de la barre commune"},
      {"T5-LAY-01", t5::layTest, "géométrie T4 et accès aux deux pages"},
      {"T5-STYLE-01", t5::styleTest, "composants peints, polices, couleurs et géométrie"},
      {"T5-INS-01", t5::insTest, "alias, historique et Pattern effectif"},
      {"T5-KEY-01", t5::keyTest, "gestes JUCE, ordre du focus et fermetures"},
      {"T5-HELP-01", t5::helpTest, "aides approuvées, substitutions et indépendance"},
      {"T5-COST-01", t5::costTest, "rafraîchissement et dessin, 4 séries de 300 ticks"},
#endif
  };
  int checks = 0, failures = 0;
  for (const auto& criterion : criteria) {
    const bool ok = criterion.test();
    ++checks;
    if (!ok) ++failures;
    std::printf("RESULT %s %s %s\n", criterion.id, ok ? "PASS" : "FAIL", criterion.detail);
    std::fflush(stdout);
  }
#if defined(T5_UI)
  constexpr auto name = "t5_ui";
#else
  constexpr auto name = "t5_audio";
#endif
  std::printf("\n%s : %d controles, %d echecs, %d criteres rapportes\n", name, checks, failures, checks);
  return failures ? 1 : 0;
#endif
}
