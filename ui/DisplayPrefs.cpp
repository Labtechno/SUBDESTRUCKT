// SUBDESTRUCKT — ARCH-UI-04-R2-G (G-03a) — préférence d'affichage de l'ordinateur. Contrat : DisplayPrefs.h.
#include "ui/DisplayPrefs.h"

#include <juce_core/juce_core.h>

namespace sbd::ui {

namespace {

struct PrefState {
  bool loaded = false;
  bool reactive = true;
  unsigned generation = 0;
  std::string override;
};

PrefState& prefs() {
  static PrefState s;
  return s;
}

// « reactive 1 » ou « reactive 0 » ; lignes vides et commentaires ignorés ; tout autre contenu : invalide
bool readPref(const std::string& path, bool& out) {
  const juce::File f(path);
  if (!f.existsAsFile()) return false;
  juce::StringArray lines;
  f.readLines(lines);
  for (const auto& l : lines) {
    const auto t = l.trim();
    if (t.isEmpty() || t.startsWithChar('#')) continue;
    if (t == "reactive 1") {
      out = true;
      return true;
    }
    if (t == "reactive 0") {
      out = false;
      return true;
    }
    return false;
  }
  return false;
}

}  // namespace

std::string DisplayPrefs::defaultPath() {
  return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
      .getChildFile("Labtechno")
      .getChildFile("SUBDESTRUCKT")
      .getChildFile("display.txt")
      .getFullPathName()
      .toStdString();
}

std::string DisplayPrefs::path() { return prefs().override.empty() ? defaultPath() : prefs().override; }

void DisplayPrefs::setPathOverride(const std::string& p) {
  prefs().override = p;
  reload();
}

void DisplayPrefs::reload() {
  bool v = true;
  if (!readPref(path(), v)) v = true;  // sans fichier, illisible ou invalide : REACTIVE
  auto& s = prefs();
  if (!s.loaded || v != s.reactive) {
    s.reactive = v;
    ++s.generation;
  }
  s.loaded = true;
}

bool DisplayPrefs::reactive() {
  if (!prefs().loaded) reload();
  return prefs().reactive;
}

void DisplayPrefs::setReactive(bool on) {
  auto& s = prefs();
  if (!s.loaded) reload();
  const juce::File f(path());
  f.getParentDirectory().createDirectory();
  f.replaceWithText(juce::String("# SUBDESTRUCKT display preference (this computer; never in a preset or a project)\nreactive ") + (on ? "1" : "0") + "\n");
  if (on != s.reactive) {
    s.reactive = on;
    ++s.generation;
  }
}

unsigned DisplayPrefs::generation() {
  if (!prefs().loaded) reload();
  return prefs().generation;
}

}  // namespace sbd::ui
