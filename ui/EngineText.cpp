// SUBDESTRUCKT — UI — textes du moteur traduits côté interface (ARCH-UI-04-R2-B2-05, EC-29 = A). Voir EngineText.h.
#include "ui/EngineText.h"

#include <algorithm>
#include <cctype>

namespace sbd::ui {

const std::vector<std::pair<std::string, std::string>>& engineTextTable() {
  static const std::vector<std::pair<std::string, std::string>> t = {
#define SBD_ENGINE_TEXT(fr, en) {fr, en},
#include "ui/r2/EngineText.inc"
#undef SBD_ENGINE_TEXT
  };
  return t;
}

namespace {
bool letter(unsigned char c) { return std::isalpha(c) != 0 || c >= 0x80; }

// fragments triés du plus long au plus court : à chaque position, le plus long fragment reconnu l'emporte (une passe,
// aucune retraduction d'un texte déjà traduit)
const std::vector<const std::pair<std::string, std::string>*>& byLength() {
  static const std::vector<const std::pair<std::string, std::string>*> v = [] {
    std::vector<const std::pair<std::string, std::string>*> r;
    for (const auto& e : engineTextTable()) r.push_back(&e);
    std::stable_sort(r.begin(), r.end(), [](auto* a, auto* b) { return a->first.size() > b->first.size(); });
    return r;
  }();
  return v;
}
}  // namespace

juce::String engineText(const juce::String& in) {
  const std::string s = in.toStdString();
  std::string out;
  out.reserve(s.size() + 16);
  size_t i = 0;
  while (i < s.size()) {
    const std::pair<std::string, std::string>* hit = nullptr;
    for (const auto* e : byLength()) {
      const auto& fr = e->first;
      if (fr.size() > s.size() - i || s.compare(i, fr.size(), fr) != 0) continue;
      const bool startsWord = letter(static_cast<unsigned char>(fr.front())), endsWord = letter(static_cast<unsigned char>(fr.back()));
      if (startsWord && i > 0 && letter(static_cast<unsigned char>(s[i - 1]))) continue;
      if (endsWord && i + fr.size() < s.size() && letter(static_cast<unsigned char>(s[i + fr.size()]))) continue;
      hit = e;
      break;
    }
    if (hit != nullptr) {
      out += hit->second;
      i += hit->first.size();
    } else {
      out += s[i++];
    }
  }
  return juce::String::fromUTF8(out.c_str());
}

juce::String engineMessage(const std::string& s) {
  auto t = engineText(juce::String(s));
  if (t.isNotEmpty()) t = t.substring(0, 1).toUpperCase() + t.substring(1);
  return t;
}

}  // namespace sbd::ui
