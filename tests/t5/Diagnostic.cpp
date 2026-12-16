// T5-DIAG. Seul le choix de l'utilisateur est simulé. Le fichier et la
// transaction de remplacement sont ceux du module de production.
#include "Support.h"
#include "ui/TensorView.h"

#include <cstring>
#include <filesystem>

namespace t5 {
namespace {
namespace diag {
using namespace sbd;
using namespace sbd::ui;
using File = juce::File;

struct Answers {
  std::function<void(File)> choose;
  std::function<void(bool)> replace;
  File destination;
  int choices = 0, confirmations = 0, errors = 0;
  juce::String error;
};

// Garder les rappels même après fermeture, comme une réponse déjà en file.
struct Picker final : TensorDiagnostic::Dialog {
  explicit Picker(Answers& a) : answers(a) {}
  Answers& answers;
  void select(juce::Component&, std::function<void(File)> f) override {
    ++answers.choices;
    answers.choose = std::move(f);
  }
  void confirm(juce::Component&, const File& target, std::function<void(bool)> f) override {
    ++answers.confirmations;
    answers.destination = target;
    answers.replace = std::move(f);
  }
  void failure(juce::Component&, const juce::String& text) override {
    ++answers.errors;
    answers.error = text;
  }
  void cancel() override {}
};

// Témoins fixes calculés à part avec hashlib.sha256, pour chaque bloc b
// précédé de struct.pack(">I", len(b)). Les noms sont hors de l'empreinte.
std::string witness(bool changed, bool legacy = false) {
  constexpr auto empty = "af5570f5a1810b7af78caf4bc70a660f0df51e42baf91d4de5b2328de0e83dfc";
  constexpr auto b1 = "c096e6f9d608753847156b306c02bcfcbf631668c9d02ccf84abf97f04624aeb";
  constexpr auto c1 = "384d4e9a576c23144277574974934e6ccbf511d072c22b2e12965d2e43df5715";
  constexpr auto both = "392f291e4562520c9814f67c3f76379f5098004acc480b63426ad3713a931553";
  constexpr auto edited = "167d6b666ed4689970ecb2d69b2791a07d335f69da566cbb0d4e61f297926937";
  constexpr const char* names[] = {"A1", "A2", "A3", "A4", "A5", "A6", "A7", "A8",
                                   "B1", "B2", "B3", "B4", "B5", "B6", "B7", "B8"};
  const char* hashes[] = {empty, b1, b1, c1, both, empty, empty, empty, empty, empty, empty, empty,
                          empty, empty, empty, changed ? edited : both};
  std::string text = legacy ? "RANDOM stored 04 effective V5 scope KEYS\nALTER stored 01 effective V2 scope GATE\n"
                            : "RANDOM stored 06 effective V6 scope CV C\nALTER stored 03 effective V3 scope CV D\n";
  text += "Composition counter 9920249030899947128\n";
  for (int i = 0; i < 16; ++i) text += std::string(names[i]) + " SHA-256 " + hashes[i] + "\n";
  return text;
}

bool exact(const File& file, const std::string& expected) {
  juce::MemoryBlock raw;
  return file.loadFileAsData(raw) && raw.getSize() == expected.size() &&
         std::memcmp(raw.getData(), expected.data(), expected.size()) == 0;
}

bool exercise(const File& dir) {
  auto owner = std::make_unique<SubdestrucktProcessor>((std::filesystem::current_path() / "diag-presets").string());
  auto& p = *owner;
  UiContext ctx{p, {}};
  juce::Component view;
  Answers a;
  TensorDiagnostic diagnostic(ctx, std::make_unique<Picker>(a));
  auto song = p.snapshotState();
  auto& t = song.tensor;
  t.editFollow = false;
  t.editMemory = 15;
  t.randomScope = 5;
  t.alterScope = 6;
  t.compositionState = "0189ABCDEF12345678";
  const auto b1 = "B110" + std::string(128, '0');
  const auto c1 = "C103" + std::string(512, '0');
  t.memories[1] = t.memories[2] = {b1, {}};
  t.memories[3] = {{}, c1};
  t.memories[4] = t.memories[15] = {b1, c1};
  auto load = [&] {
    const auto bytes = encodeState(song, "T5");
    p.setStateInformation(bytes.data(), static_cast<int>(bytes.size()));
    return p.snapshotState() == song && !p.canUndo() && !p.canRedo();
  };
  T5_CHECK(load());
  auto expected = t;
  const auto next = composeTensor(expected, 15, tensorSeed(song.params), TensorAction::Random);
  T5_CHECK(next.changed());
  const auto rev = p.engine().tensorRevision();
  const auto first = dir.getChildFile("one.txt"), second = dir.getChildFile("two.txt");
  const auto third = dir.getChildFile("three.txt");
  diagnostic.open(view);
  diagnostic.open(view);
  T5_CHECK(diagnostic.pending() && a.choices == 1 && a.choose);
  a.choose(dir.getChildFile("one"));
  T5_CHECK(!diagnostic.pending() && exact(first, witness(false)));
  diagnostic.open(view);
  a.choose(second);
  T5_CHECK(!diagnostic.pending() && exact(second, witness(false)) && !a.confirmations && !a.errors);
  T5_CHECK(p.snapshotState() == song && !p.canUndo() && !p.canRedo() && p.engine().tensorRevision() == rev);

  // L'édition intercalée pendant le choix ne doit pas contaminer la projection.
  diagnostic.open(view);
  const auto edit = p.beginTensorEdit();
  tensor::Pattern pattern;
  T5_CHECK(edit.target() == 15 && edit.read(pattern));
  pattern.curves[3].original[63] = 1;
  T5_CHECK(p.editTensor(edit, pattern).changed());
  const auto changed = p.snapshotState();
  const auto afterEdit = p.engine().tensorRevision();
  const auto label = p.undoLabel();
  a.choose(third);
  T5_CHECK(exact(third, witness(false)));
  diagnostic.open(view);
  a.choose({});
  T5_CHECK(!diagnostic.pending() && !a.confirmations && !a.errors);
  diagnostic.open(view);
  a.choose(dir.getChildFile("three"));
  T5_CHECK(diagnostic.pending() && a.confirmations == 1 && a.destination == third && a.replace);
  a.replace(false);
  T5_CHECK(!diagnostic.pending() && exact(third, witness(false)));
  diagnostic.open(view);
  a.choose(third);
  T5_CHECK(a.confirmations == 2 && exact(third, witness(false)));
  a.replace(true);
  T5_CHECK(!diagnostic.pending() && !a.errors && exact(third, witness(true)));

  // Deux erreurs réelles. Un parent non accessible, puis un nom dépassant
  // PATH_MAX qui empêche le renommage après écriture du fichier temporaire.
  diagnostic.open(view);
  a.choose(first.getChildFile("blocked.txt"));
  T5_CHECK(!diagnostic.pending() && a.errors == 1 && a.error == "Could not save the TENSOR diagnostic file.");
  diagnostic.open(view);
  a.choose(dir.getChildFile(juce::String::repeatedString("x", 1200) + ".txt"));
  T5_CHECK(!diagnostic.pending() && a.errors == 2 && a.error == "Could not save the TENSOR diagnostic file.");

  const auto late = dir.getChildFile("late.txt");
  {
    auto parent = std::make_unique<juce::Component>();
    diagnostic.open(*parent);
    T5_CHECK(diagnostic.pending());
  }
  a.choose(late);
  T5_CHECK(!diagnostic.pending() && !late.exists());
  diagnostic.open(view);
  const auto stale = a.choose;
  diagnostic.cancel();
  diagnostic.open(view);
  stale(late);
  T5_CHECK(diagnostic.pending() && !late.exists());
  a.choose({});
  {
    TensorDiagnostic closed(ctx, std::make_unique<Picker>(a));
    closed.open(view);
    T5_CHECK(closed.pending());
  }
  a.choose(late);
  T5_CHECK(!late.exists());
  {
    TensorDiagnostic closed(ctx, std::make_unique<Picker>(a));
    closed.open(view);
    a.choose(first);
    T5_CHECK(closed.pending() && a.confirmations == 3 && a.destination == first);
  }
  a.replace(true);
  T5_CHECK(a.errors == 2 && exact(first, witness(false)) && exact(second, witness(false)) && exact(third, witness(true)));
  T5_CHECK(dir.getNumberOfChildFiles(File::findFilesAndDirectories) == 3);
  T5_CHECK(p.snapshotState() == changed && p.canUndo() && p.undoLabel() == label && !p.canRedo() &&
           p.engine().tensorRevision() == afterEdit);
  T5_CHECK(p.undo() && p.snapshotState() == song && !p.canUndo() && p.canRedo());
  const auto actual = p.composeTensor(p.beginTensorEdit(), TensorAction::Random);
  T5_CHECK(actual.changed() && actual.derived == next.derived && p.snapshotState().tensor == expected);

  t.randomGenerationVersion = "04";
  t.alterGenerationVersion = "01";
  t.randomScope = 1;
  t.alterScope = 2;
  T5_CHECK(load());
  diagnostic.open(view);
  a.choose(first);
  T5_CHECK(a.confirmations == 4 && a.destination == first);
  a.replace(true);
  T5_CHECK(!diagnostic.pending() && a.errors == 2 && exact(first, witness(false, true)));
  T5_CHECK(p.snapshotState() == song && !p.canUndo() && !p.canRedo());
  T5_CHECK(first.deleteFile() && second.deleteFile() && third.deleteFile());
  T5_CHECK(dir.getNumberOfChildFiles(File::findFilesAndDirectories) == 0);
  return true;
}
}  // namespace diag
}  // namespace

bool diagTest() {
  const auto dir = juce::File::getCurrentWorkingDirectory().getChildFile("diag-" + juce::Uuid().toString());
  T5_CHECK(!dir.exists() && dir.createDirectory().wasOk());
  const bool ok = diag::exercise(dir);
  const bool removed = dir.deleteRecursively();
  T5_CHECK(ok && removed && !dir.exists());
  return true;
}
}  // namespace t5
