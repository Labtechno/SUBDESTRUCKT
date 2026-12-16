#include "ui/TensorView.h"
#include "core/WtAssets.h"
#include "tensor/CompositionDispatch.h"

#include <cstdio>
#include <filesystem>

namespace sbd::ui {
namespace {
using File = juce::File;
using Component = juce::Component;
const char* const saveError = "Could not save the TENSOR diagnostic file.";

std::string fingerprint(const TensorMemory& m) {
  std::string bytes;
  bytes.reserve(8 + m.pattern.size() + m.curvesCD.size());
  for (const auto* block : {&m.pattern, &m.curvesCD}) {
    const auto size = static_cast<std::uint32_t>(block->size());
    for (int shift : {24, 16, 8, 0}) bytes.push_back(static_cast<char>((size >> shift) & 255u));
    bytes.append(*block);
  }
  return sha256Hex(bytes.data(), bytes.size());
}

// Liste fermée. Ne jamais sérialiser le morceau ni conserver une référence
// vers les données du processeur dans un rappel du dialogue.
std::string diagnosticText(const TensorState& state) {
  const auto& rv = state.randomGenerationVersion;
  const auto& av = state.alterGenerationVersion;
  const auto random = tensor::randomEngine(rv.data(), rv.size());
  const auto alter = tensor::alterEngine(av.data(), av.size());
  tensor::CompositionState count{};
  constexpr const char* labels[] = {"ALL", "KEYS", "GATE", "CV A", "CV B", "CV C", "CV D"};
  constexpr int scopes = static_cast<int>(tensor::CompositionScope::Count);
  static_assert(std::size(labels) == scopes);
  if (random == tensor::RandomEngine::Unsupported || alter == tensor::AlterEngine::Unsupported ||
      state.randomScope < 0 || state.randomScope >= scopes || state.alterScope < 0 || state.alterScope >= scopes ||
      state.compositionState.size() != tensor::compositionStateSize ||
      !tensor::decodeComposition(state.compositionState.data(), tensor::compositionStateSize, count) ||
      count.version != tensor::compositionVersionV1) return {};

  std::string text = "RANDOM stored " + rv + " effective " + (random == tensor::RandomEngine::V5 ? "V5" : "V6") +
                     " scope " + labels[state.randomScope] + "\n";
  text += "ALTER stored " + av + " effective " + (alter == tensor::AlterEngine::V2 ? "V2" : "V3") +
          " scope " + labels[state.alterScope] + "\n";
  text += "Composition counter " + std::to_string(count.counter) + "\n";
  for (std::size_t i = 0; i < state.memories.size(); ++i) {
    text += i < 8 ? 'A' : 'B';
    text += std::to_string(i % 8 + 1) + " SHA-256 " + fingerprint(state.memories[i]) + "\n";
  }
  return text;
}

// Fichier voisin ouvert en création exclusive. La destination n'est jamais
// ouverte en écriture. Une création concurrente ne vaut pas accord de remplacer.
bool saveDiagnostic(const File& target, const std::string& text, bool replace) {
  if (!target.getParentDirectory().isDirectory() || target.isDirectory() || target.isSymbolicLink()) return false;
  const auto tmp = target.getSiblingFile(".tensor-" + juce::Uuid().toString() + ".tmp");
  namespace fs = std::filesystem;
  const auto from = fs::u8path(tmp.getFullPathName().toStdString());
  const auto to = fs::u8path(target.getFullPathName().toStdString());
 #if JUCE_WINDOWS
  auto* file = _wfopen(from.c_str(), L"wbx");
 #else
  auto* file = std::fopen(from.c_str(), "wbx");
 #endif
  if (!file) return false;
  const bool complete = std::fwrite(text.data(), 1, text.size(), file) == text.size();
  const bool closed = std::fclose(file) == 0;
  bool saved = false;
  if (complete && closed) {
   #if JUCE_MAC
    saved = replace ? std::rename(from.c_str(), to.c_str()) == 0
                    : ::renamex_np(from.c_str(), to.c_str(), RENAME_EXCL) == 0;
   #else
    std::error_code ec;
    if (replace) fs::rename(from, to, ec);
    else fs::create_hard_link(from, to, ec);
    saved = !ec;
   #endif
  }
  if (tmp.existsAsFile()) tmp.deleteFile();
  return saved;
}

class SaveDialog final : public TensorDiagnostic::Dialog {
 public:
  void select(Component& parent, std::function<void(File)> answer) override {
    // Une seule confirmation, sur le nom définitif avec l'extension .txt.
    chooser_ = std::make_unique<juce::FileChooser>("Save TENSOR diagnostic", File{}, "*.txt", false, false, &parent);
    chooser_->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
                          [answer = std::move(answer)](const juce::FileChooser& result) {
                            answer(result.getResult());
                          });
  }
  void confirm(Component& parent, const File& target, std::function<void(bool)> answer) override {
    const auto options = juce::MessageBoxOptions().withAssociatedComponent(&parent)
        .withIconType(juce::MessageBoxIconType::WarningIcon).withTitle("Replace file?")
        .withMessage(target.getFileName() + " already exists. Replace it?")
        .withButton(juce::MessageBoxButtonOptions("Replace", 1).withRole(juce::MessageBoxButtonRole::destroy))
        .withButton(juce::MessageBoxButtonOptions("Cancel", 0).withRole(juce::MessageBoxButtonRole::cancel).withPreferredAction());
    message_ = juce::NativeMessageBox::showScopedAsync(options, [answer = std::move(answer)](int n) { answer(n == 1); });
  }
  void failure(Component& parent, const juce::String& text) override {
    const auto options = juce::MessageBoxOptions().withAssociatedComponent(&parent)
        .withIconType(juce::MessageBoxIconType::WarningIcon).withTitle("TENSOR").withMessage(text).withButton("OK", 0);
    message_ = juce::NativeMessageBox::showScopedAsync(options, {});
  }
  void cancel() override {
    chooser_.reset();
    message_ = {};
  }

 private:
  std::unique_ptr<juce::FileChooser> chooser_;
  juce::ScopedMessageBox message_;
};
}  // namespace

struct TensorDiagnostic::Request {
  enum class Stage { Selecting, Confirming, Done };
  juce::Component::SafePointer<Component> owner;
  Dialog& dialog;
  const std::string text;
  Stage stage = Stage::Selecting;

  void finish(const File& target, bool replace) {
    stage = Stage::Done;
    if (owner && target != File{} && !saveDiagnostic(target, text, replace))
      dialog.failure(*owner, saveError);
  }
};

TensorDiagnostic::TensorDiagnostic(UiContext& c, std::unique_ptr<Dialog> dialog)
    : ctx_(c), dialog_(dialog ? std::move(dialog) : std::make_unique<SaveDialog>()) {}

TensorDiagnostic::~TensorDiagnostic() { cancel(); }

bool TensorDiagnostic::pending() const {
  return request_ && request_->owner && request_->stage != Request::Stage::Done;
}

void TensorDiagnostic::cancel() {
  request_.reset();
  dialog_->cancel();
}

void TensorDiagnostic::open(Component& parent) {
  if (pending()) return;
  cancel();
  const auto edit = ctx_.proc.beginTensorEdit();
  const auto text = validTensorMemory(edit.target()) ? diagnosticText(edit.projection().tensor) : std::string{};
  if (text.empty()) return dialog_->failure(parent, saveError);
  request_ = std::make_shared<Request>(Request{&parent, *dialog_, text});
  const std::weak_ptr<Request> weak = request_;
  dialog_->select(parent, [weak](File choice) {
    const auto req = weak.lock();
    if (!req || !req->owner || req->stage != Request::Stage::Selecting) return;
    if (choice == File{}) return req->finish({}, false);
    const auto target = choice.withFileExtension("txt");
    if (!target.exists()) return req->finish(target, false);
    req->stage = Request::Stage::Confirming;
    req->dialog.confirm(*req->owner, target, [weak, target](bool accepted) {
      const auto current = weak.lock();
      if (current && current->owner && current->stage == Request::Stage::Confirming)
        current->finish(accepted ? target : File{}, accepted);
    });
  });
}
}  // namespace sbd::ui
