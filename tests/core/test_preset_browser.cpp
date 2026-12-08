// Library browsing metadata is independent of the playable patch. Test public
// persistence/import behavior with real preset files and legacy tag manifests.
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/PresetOps.h"

using namespace sbd;
namespace {
namespace fs = std::filesystem;

struct PresetBrowserTemp {
  fs::path path;
  PresetBrowserTemp() {
    const auto stamp = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    for (int n = 0; n < 100; ++n) {
      auto candidate = fs::temp_directory_path() / ("sbd-preset-browser-" + std::to_string(stamp) + "-" + std::to_string(n));
      std::error_code ec;
      if (fs::create_directory(candidate, ec)) { path = std::move(candidate); break; }
    }
  }
  ~PresetBrowserTemp() { if (!path.empty()) { std::error_code ec; fs::remove_all(path, ec); } }
};

std::string readPresetBrowserFile(const fs::path& path) {
  std::ifstream in(path, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

bool writePresetBrowserFile(const fs::path& path, const std::string& contents) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out << contents;
  return bool(out);
}

std::optional<PresetInfo> findPresetBrowserItem(const PresetLibrary& library, const std::string& name, bool factory) {
  for (const auto& item : library.list()) if (item.name == name && item.factory == factory) return item;
  return {};
}

std::optional<PresetInfo> findPresetBrowserIdentity(const PresetLibrary& library, const std::string& identity) {
  for (const auto& item : library.list()) if (presetIdentity(item) == identity) return item;
  return {};
}

std::map<std::string, std::string> presetBrowserFiles(const fs::path& path) {
  std::map<std::string, std::string> files;
  std::error_code ec;
  for (const auto& item : fs::directory_iterator(path, ec))
    if (item.is_regular_file(ec)) files[item.path().filename().string()] = readPresetBrowserFile(item.path());
  return files;
}
} // namespace

void runPresetBrowserTests() {
  const int failuresBefore = tk::state().failures;
  PresetBrowserTemp temporary;
  if (!TK_CHECK(!temporary.path.empty())) return;
  const auto destination = temporary.path / "library", incoming = temporary.path / "incoming";
  std::error_code ec;
  fs::create_directory(incoming, ec);
  if (!TK_CHECK(!ec)) return;
  PresetLibrary library(destination.string());
  std::string error;

  auto factory = findPresetBrowserItem(library, "Cross Metal", true);
  if (!TK_CHECK(factory.has_value())) return;
  TK_CHECK(factory->collection == "FACTORY" && factory->recentOrder == 0);
  PluginState factoryBefore;
  if (!TK_CHECK(library.load(*factory, factoryBefore, error))) return;

  // A user patch bearing the same name must not alias the factory entry.
  PluginState userState = defaultState();
  userState.params[ParamId::WtX] = .37f;
  userState.macroNames[0] = "User macro";
  if (!TK_CHECK(library.save("Cross Metal", userState, {"personal", "bright"}, error))) return;
  auto user = findPresetBrowserItem(library, "Cross Metal", false);
  if (!TK_CHECK(user.has_value())) return;
  const auto factoryKey = presetIdentity(*factory), userKey = presetIdentity(*user);
  TK_CHECK(!factoryKey.empty() && !userKey.empty() && factoryKey != userKey);
  TK_CHECK(user->collection == "Mes presets");
  const auto userBytes = readPresetBrowserFile(user->path);
  PluginState userBefore;
  if (!TK_CHECK(library.load(*user, userBefore, error))) return;
  TK_CHECK(userBefore == userState && !userBefore.hasInstance);

  // Metadata survives a reconstructed library; changing one favorite cannot
  // overwrite the other entry or its existing tags.
  TK_CHECK(library.setFavorite(*factory, true, error));
  TK_CHECK(library.setFavorite(*user, true, error));
  PresetLibrary reopened(destination.string());
  factory = findPresetBrowserIdentity(reopened, factoryKey);
  user = findPresetBrowserIdentity(reopened, userKey);
  if (!TK_CHECK(factory && user)) return;
  TK_CHECK(factory->favorite && user->favorite);
  TK_CHECK(user->tags == std::vector<std::string>({"personal", "bright"}));
  TK_CHECK(reopened.setFavorite(*factory, false, error));
  factory = findPresetBrowserIdentity(PresetLibrary(destination.string()), factoryKey);
  user = findPresetBrowserIdentity(PresetLibrary(destination.string()), userKey);
  if (!TK_CHECK(factory && user)) return;
  TK_CHECK(!factory->favorite && user->favorite);

  // Merely reading an entry does not count as using it. markUsed is explicit
  // so the processor can call it only after its successful load transaction.
  PluginState readOnlyPatch;
  TK_CHECK(reopened.load(*factory, readOnlyPatch, error));
  factory = findPresetBrowserIdentity(reopened, factoryKey);
  if (!TK_CHECK(factory.has_value())) return;
  TK_CHECK(factory->recentOrder == 0);
  TK_CHECK(reopened.markUsed(*factory, error));
  factory = findPresetBrowserIdentity(PresetLibrary(destination.string()), factoryKey);
  if (!TK_CHECK(factory.has_value())) return;
  const auto firstUse = factory->recentOrder;
  TK_CHECK(firstUse > 0);
  TK_CHECK(reopened.markUsed(*user, error));
  user = findPresetBrowserIdentity(PresetLibrary(destination.string()), userKey);
  if (!TK_CHECK(user.has_value())) return;
  const auto secondUse = user->recentOrder;
  TK_CHECK(secondUse > firstUse);
  TK_CHECK(reopened.markUsed(*factory, error));
  factory = findPresetBrowserIdentity(PresetLibrary(destination.string()), factoryKey);
  if (!TK_CHECK(factory.has_value())) return;
  TK_CHECK(factory->recentOrder > secondUse);
  TK_CHECK(readPresetBrowserFile(user->path) == userBytes);
  PluginState factoryAfter, userAfter;
  TK_CHECK(reopened.load(*factory, factoryAfter, error) && factoryAfter == factoryBefore);
  TK_CHECK(reopened.load(*user, userAfter, error) && userAfter == userBefore);

  // Import a genuine bank file with its legacy manifest. A local file with
  // the same name is deliberately present and must remain byte-for-byte intact.
  const std::string incomingName = "PERC01 - 01 - Sub Pulse";
  const auto source = incoming / (incomingName + ".sdpreset");
  PluginState importedState = defaultState();
  importedState.params[ParamId::AmpDecay] = .72f;
  importedState.params[ParamId::AmpSustain] = 0.f;
  importedState.params[ParamId::WtX] = .63f;
  TK_CHECK(writePresetBrowserFile(source, encodeState(importedState, "preset", StateScope::Preset)));
  TK_CHECK(writePresetBrowserFile(incoming / "library.txt", incomingName + ".sdpreset\tPERC01,percussion,Kick\t0\n"));
  TK_CHECK(reopened.save(incomingName, userState, {"existing"}, error));
  const auto collision = findPresetBrowserItem(reopened, incomingName, false);
  if (!TK_CHECK(collision.has_value())) return;
  const auto collisionBytes = readPresetBrowserFile(collision->path);
  PresetInfo imported;
  if (!TK_CHECK(reopened.importPreset(source.string(), imported, error))) return;
  TK_CHECK(!imported.factory && !imported.path.empty() && imported.path != collision->path);
  TK_CHECK(fs::path(imported.path).parent_path() == destination);
  TK_CHECK(readPresetBrowserFile(collision->path) == collisionBytes);
  const auto importedAgain = findPresetBrowserIdentity(PresetLibrary(destination.string()), presetIdentity(imported));
  if (!TK_CHECK(importedAgain.has_value())) return;
  TK_CHECK(importedAgain->tags == std::vector<std::string>({"PERC01", "percussion", "Kick"}));
  TK_CHECK(importedAgain->collection == "PERC01" && importedAgain->recentOrder == 0);
  PluginState importedBack;
  TK_CHECK(reopened.load(*importedAgain, importedBack, error) && importedBack == importedState && !importedBack.hasInstance);

  // A second import is also non-destructive; favorites/recent for existing
  // entries remain attached to their own stable identity.
  const auto firstImportBytes = readPresetBrowserFile(imported.path);
  PresetInfo secondImport;
  TK_CHECK(reopened.importPreset(source.string(), secondImport, error));
  TK_CHECK(secondImport.path != imported.path && secondImport.path != collision->path);
  TK_CHECK(readPresetBrowserFile(imported.path) == firstImportBytes && readPresetBrowserFile(collision->path) == collisionBytes);
  factory = findPresetBrowserIdentity(reopened, factoryKey);
  user = findPresetBrowserIdentity(reopened, userKey);
  if (!TK_CHECK(factory && user)) return;
  TK_CHECK(!factory->favorite && user->favorite && factory->recentOrder > user->recentOrder);

  // Ordinary sound tags are facets, not automatically invented collections.
  const auto ordinarySource = incoming / "Metal Tone.sdpreset";
  TK_CHECK(writePresetBrowserFile(ordinarySource, encodeState(importedState, "preset", StateScope::Preset)));
  TK_CHECK(writePresetBrowserFile(incoming / "library.txt", "Metal Tone.sdpreset\tmetal,bright\t0\n"));
  PresetInfo ordinaryImport;
  TK_CHECK(reopened.importPreset(ordinarySource.string(), ordinaryImport, error));
  const auto ordinary = findPresetBrowserIdentity(PresetLibrary(destination.string()), presetIdentity(ordinaryImport));
  if (!TK_CHECK(ordinary.has_value())) return;
  TK_CHECK(ordinary->collection == "Mes presets" && ordinary->tags == std::vector<std::string>({"metal", "bright"}));

  // Real embedded creative captures can legitimately exceed the former 4 MiB
  // file cap. Loading and importing must preserve their audio, not reject or
  // silently discard it merely to satisfy the browser's file-size bound.
  {
    PluginState captured = defaultState();
    CaptureAsset capture;
    capture.slot = 0;
    capture.kind = 0;
    capture.sampleRate = 48000.0;
    capture.frames = 800000;
    capture.data.assign(static_cast<size_t>(capture.frames) * 2, .1f);
    capture.data.front() = -.25f;
    capture.data.back() = .75f;
    captured.captures.push_back(std::move(capture));
    TK_CHECK(validateState(captured, error));
    const auto capturedText = encodeState(captured, "preset", StateScope::Preset);
    TK_CHECK(capturedText.size() > (4u << 20) && capturedText.size() < (64u << 20));
    const auto capturedFile = incoming / "Long Capture.sdpreset";
    TK_CHECK(writePresetBrowserFile(capturedFile, capturedText));
    PresetInfo externalCapture;
    externalCapture.path = capturedFile.string();
    externalCapture.name = "Long Capture";
    PluginState loadedCapture;
    TK_CHECK(reopened.load(externalCapture, loadedCapture, error));
    TK_CHECK(loadedCapture == captured && !loadedCapture.hasInstance);
    PresetInfo importedCapture;
    TK_CHECK(reopened.importPreset(capturedFile.string(), importedCapture, error));
    PluginState capturedBack;
    TK_CHECK(reopened.load(importedCapture, capturedBack, error));
    TK_CHECK(capturedBack == captured && capturedBack.captures == loadedCapture.captures && !capturedBack.hasInstance);
  }

  // Reject corrupt and oversized imports before touching the destination.
  const auto filesBeforeFailure = presetBrowserFiles(destination);
  const auto badFile = incoming / "corrupt.sdpreset";
  TK_CHECK(writePresetBrowserFile(badFile, "not a SUBDESTRUCKT preset\n"));
  PresetInfo rejected;
  error.clear();
  TK_CHECK(!reopened.importPreset(badFile.string(), rejected, error) && !error.empty());
  TK_CHECK(presetBrowserFiles(destination) == filesBeforeFailure);
  const auto hugeFile = incoming / "oversized.sdpreset";
  {
    // Sparse fixture: exercise the size gate without allocating a 64 MiB string.
    std::ofstream huge(hugeFile, std::ios::binary | std::ios::trunc);
    huge.seekp(static_cast<std::streamoff>(64ull << 20));
    huge.put('x');
    TK_CHECK(bool(huge));
  }
  error.clear();
  TK_CHECK(!reopened.importPreset(hugeFile.string(), rejected, error) && !error.empty());
  TK_CHECK(presetBrowserFiles(destination) == filesBeforeFailure);
  PluginState stillThere;
  TK_CHECK(reopened.load(*user, stillThere, error) && stillThere == userBefore);

  tk::result("PRE-BROWSER-01", tk::state().failures == failuresBefore,
             "favoris usine/utilisateur et recents persistants ; identites distinctes ; imports avec tags legacy et collection PERC01 ; collisions sans ecrasement ; capture >4 MiB conservee ; fichiers invalides ou >64 MiB refuses sans mutation");
}
