// SUBDESTRUCKT — ARCH-UI-04-R2-B2-05 : interactions, accessibilité et textes du moteur (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure : B2-ACCEPTANCE-CRITERIA.md, addendum B2-05 (2026-11-29).
//  MICRO-COLON  aucun littéral anglais de ui/ ne garde l'espace française avant le deux-points (hors clés de recherche de
//               nomenclatureText et DiagnosticEditor).
//  ENG-TEXT     EC-29 = A : chaque littéral des fichiers du moteur et du processeur qui alimentent l'interface est inventorié
//               (B2-05-ENGINE-TEXT.csv) ; une fois traduit par engineText, il ne contient aucun mot français (audit de
//               M1-APPLY) ; les lignes traduites du fichier sont celles de la table compilée ; messages réels provoqués
//               (état refusé, autorisation, modulation ajoutée, Undo) affichés en anglais par la barre.
//  AX-01, AX-03, AX-MENU, NX-08, RS-01 : voir plus bas.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/Parameters.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/EngineText.h"
#include "ui/MainEditor.h"

using namespace sbd;
using namespace sbd::ui;

bool b2FrenchLiteral(const std::string& s);
bool b2LookupKeyBefore(const std::string& pre);

namespace {

std::string fileText(const std::string& path) {
  const juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(juce::String(path));
  return f.existsAsFile() ? f.loadFileAsString().toStdString() : std::string();
}

// littéraux d'un fichier source, hors commentaires (même découpe que l'audit de M1-APPLY), avec le code qui les précède
struct Lit {
  int line;
  std::string text, before;
};
std::vector<Lit> literalsOf(const std::string& content) {
  std::vector<Lit> out;
  std::istringstream in(content);
  std::string line;
  int ln = 0;
  bool block = false;
  while (std::getline(in, line)) {
    ++ln;
    std::string code;
    bool q = false;
    for (size_t i = 0; i < line.size(); ++i) {
      if (block) {
        if (line.compare(i, 2, "*/") == 0) block = false, ++i;
        continue;
      }
      if (line[i] == '"' && (i == 0 || line[i - 1] != '\\')) q = !q;
      if (!q && line.compare(i, 2, "//") == 0) break;
      if (!q && line.compare(i, 2, "/*") == 0) {
        block = true;
        ++i;
        continue;
      }
      code += line[i];
    }
    for (size_t a = code.find('"'); a != std::string::npos;) {
      if (a > 0 && code[a - 1] == '\'') {  // caractère '"'
        a = code.find('"', a + 1);
        continue;
      }
      size_t b = a + 1;
      while (b < code.size() && !(code[b] == '"' && code[b - 1] != '\\')) ++b;
      if (b >= code.size()) break;
      out.push_back({ln, code.substr(a + 1, b - a - 1), code.substr(0, a)});
      a = code.find('"', b + 1);
    }
  }
  return out;
}

std::vector<std::vector<std::string>> readSemi(const std::string& path) {  // CSV « ; » avec guillemets
  std::vector<std::vector<std::string>> rows;
  const std::string s = fileText(path);
  std::vector<std::string> row;
  std::string field;
  bool quoted = false;
  for (size_t i = 0; i < s.size(); ++i) {
    const char c = s[i];
    if (quoted) {
      if (c == '"' && i + 1 < s.size() && s[i + 1] == '"') field += '"', ++i;
      else if (c == '"') quoted = false;
      else field += c;
    } else if (c == '"') quoted = true;
    else if (c == ';') row.push_back(field), field.clear();
    else if (c == '\n' || c == '\r') {
      if (c == '\r' && i + 1 < s.size() && s[i + 1] == '\n') ++i;
      row.push_back(field), field.clear();
      rows.push_back(row), row.clear();
    } else field += c;
  }
  if (!field.empty() || !row.empty()) row.push_back(field), rows.push_back(row);
  return rows;
}

const char* kEngineFiles[] = {"plugin/PluginProcessor.cpp", "source/engine/AutonomyGate.cpp", "source/core/ModMatrix.cpp", "source/core/StateCodec.cpp",
                              "source/core/Topology.cpp",   "source/core/WtAssets.cpp",       "source/core/WtLibrary.cpp", "source/core/PresetOps.cpp",
                              "source/dsp/WtBank.cpp",      "source/engine/Engine.cpp"};

// texte d'un libellé de la barre (le premier dont le texte est égal à t)
bool barShows(MainEditor& m, const juce::String& t) {
  std::function<bool(juce::Component&)> find = [&](juce::Component& c) {
    if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && l->getText() == t) return true;
    for (auto* ch : c.getChildren())
      if (find(*ch)) return true;
    return false;
  };
  return find(m.barComponent());
}

}  // namespace

void testB205Microcopy() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-05 : microcopie et textes du moteur]\n");
  // ---- MICRO-COLON
  {
    int scanned = 0, bad = 0;
    std::string first;
    juce::Array<juce::File> files;
    for (const char* d : {"ui", "ui/r2"})
      for (const char* pat : {"*.cpp", "*.h"}) files.addArray(juce::File::getCurrentWorkingDirectory().getChildFile(d).findChildFiles(juce::File::findFiles, false, pat));
    for (const auto& f : files) {
      if (f.getFileName().startsWith("DiagnosticEditor")) continue;  // hors produit
      for (const auto& l : literalsOf(f.loadFileAsString().toStdString())) {
        ++scanned;
        if (b2LookupKeyBefore(l.before)) continue;
        // espace avant le deux-points dans un texte (lettre ou chiffre, espace, deux-points)
        for (size_t k = 1; k + 1 < l.text.size(); ++k)
          if (l.text[k] == ' ' && l.text[k + 1] == ':' && std::isalnum(static_cast<unsigned char>(l.text[k - 1]))) {
            ++bad;
            if (first.empty()) first = f.getFileName().toStdString() + ":" + std::to_string(l.line) + " " + l.text;
            tk::info("MICRO-COLON : %s:%d %s", f.getFileName().toRawUTF8(), l.line, l.text.c_str());
            break;
          }
      }
    }
    const bool ok = scanned > 0 && bad == 0;
    TK_CHECK(ok);
    tk::result("MICRO-COLON", ok, "%d litteraux de ui/ examines : espace francaise avant le deux-points %d%s%s", scanned, bad, first.empty() ? "" : " premier ",
               first.c_str());
  }
  // ---- ENG-TEXT
  {
    const auto csv = readSemi("docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-05/B2-05-ENGINE-TEXT.csv");
    std::set<std::string> notShown;
    std::vector<std::pair<std::string, std::string>> translated;
    for (size_t i = 1; i < csv.size(); ++i) {
      const auto& r = csv[i];
      if (r.size() < 3) continue;
      if (r[2].rfind("non affich", 0) == 0) notShown.insert(r[0]);
      else translated.push_back({r[0], r[1]});
    }
    // table compilée = lignes traduites du fichier, et chaque fragment se traduit en lui-même
    const auto& table = engineTextTable();
    int tableBad = 0;
    std::string firstTable;
    if (table.size() != translated.size()) ++tableBad, firstTable = "tailles " + std::to_string(table.size()) + " / " + std::to_string(translated.size());
    for (size_t k = 0; k < translated.size() && k < table.size(); ++k)
      if (table[k] != translated[k] || engineText(translated[k].first).toStdString() != translated[k].second) {
        ++tableBad;
        if (firstTable.empty()) firstTable = translated[k].first;
      }
    // inventaire : chaque littéral des fichiers du moteur, traduit, sans mot français (sauf « non affiché »)
    int lits = 0, leftFr = 0, files = 0;
    std::string firstFr;
    for (const char* path : kEngineFiles) {
      const auto content = fileText(path);
      if (content.empty()) continue;
      ++files;
      for (const auto& l : literalsOf(content)) {
        ++lits;
        if (notShown.count(l.text) > 0) continue;
        const auto en = engineText(l.text).toStdString();
        if (b2FrenchLiteral(en)) {
          ++leftFr;
          if (firstFr.empty()) firstFr = std::string(path) + ":" + std::to_string(l.line) + " " + l.text;
          tk::info("ENG-TEXT : non traduit %s:%d %s -> %s", path, l.line, l.text.c_str(), en.c_str());
        }
      }
    }
    // messages réels : état refusé, autorisation, modulation ajoutée, Undo de la matrice ; barre de l'éditeur
    int live = 0, liveFr = 0, liveNotShown = 0;
    std::string firstLive;
    {
      SubdestrucktProcessor p;
      p.prepareToPlay(48000.0, 256);
      std::unique_ptr<juce::AudioProcessorEditor> ed(p.createEditorIfNeeded());
      auto* m = dynamic_cast<MainEditor*>(ed.get());
      auto check = [&](const char* what) {
        ++live;
        const auto msg = engineMessage(p.lastMessage());
        const bool fr = b2FrenchLiteral(msg.toStdString()) || msg.isEmpty();
        liveFr += fr ? 1 : 0;
        if (m != nullptr) {
          m->refreshNow();
          liveNotShown += barShows(*m, msg) ? 0 : 1;
        }
        if (fr && firstLive.empty()) firstLive = std::string(what) + " : " + msg.toStdString();
        tk::info("ENG-TEXT : %s -> %s", what, msg.toRawUTF8());
      };
      const std::string bad = "SUBDESTRUCKT_STATE 99\nparam wt.x 0.5\nend\n";  // format futur : refusé
      p.setStateInformation(bad.data(), static_cast<int>(bad.size()));
      check("etat refuse");
      p.authorizeAutonomy();
      check("autorisation");
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = ParamId::WtX;
      r.depth = 0.5f;
      p.modAdd(r);
      check("modulation ajoutee");
      if (m != nullptr) {
        if (auto* b = [&]() -> BoundControl* {
              for (auto* c : m->visibleControls())
                if (paramSpec(c->boundId()).type == ParamType::Float) return c;
              return nullptr;
            }())
          b->userSet(paramSpec(b->boundId()).minValue);
        ++live;
        const auto undo = juce::String("Undo: ") + engineText(p.undoLabel());
        const bool fr = b2FrenchLiteral(undo.toStdString());
        liveFr += fr ? 1 : 0;
        if (fr && firstLive.empty()) firstLive = undo.toStdString();
        tk::info("ENG-TEXT : infobulle Undo -> %s", undo.toRawUTF8());
      }
      if (ed) p.editorBeingDeleted(ed.get());
    }
    const bool ok = files == static_cast<int>(std::size(kEngineFiles)) && tableBad == 0 && leftFr == 0 && liveFr == 0 && liveNotShown == 0 && live > 0;
    TK_CHECK(ok);
    tk::result("ENG-TEXT", ok,
               "EC-29 = A : table %zu traductions (fichier %zu, ecarts %d%s%s), %zu lignes non affichees ; %d fichiers du moteur et du processeur, %d litteraux, "
               "francais restant apres traduction %d%s%s ; messages reels %d : francais %d, absents de la barre %d%s%s",
               table.size(), translated.size(), tableBad, firstTable.empty() ? "" : " premier ", firstTable.c_str(), notShown.size(), files, lits, leftFr,
               firstFr.empty() ? "" : " premier ", firstFr.c_str(), live, liveFr, liveNotShown, firstLive.empty() ? "" : " premier ", firstLive.c_str());
  }
}
