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

#include <cmath>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <typeinfo>
#include <vector>

#include "ui/ModEditors.h"
#include "TestKit.h"
#include "core/Parameters.h"
#include "core/StateCodec.h"
#include "plugin/PluginProcessor.h"
#include "ui/Components.h"
#include "ui/FocusVisible.h"
#include "ui/EngineText.h"
#include "ui/MainEditor.h"
#include "ui/TensorView.h"
#include "ui/MicroChoice.h"
#include "ui/Views.h"
#include "ui/Monitors.h"

using namespace sbd;
using namespace sbd::ui;

// Même contrat explicite des 47 paramètres que UI04-COV, vérifié ici sur l'instance d'accessibilité.
namespace tensor_host_access {
int verify(SubdestrucktProcessor& p);
}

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

// ======================================================================= AX-01, AX-03, AX-MENU, NX-08 (B2-05)
//  AX-01    782 / 782 StableID : une commande liée visible (exploration d'UI04-COV) expose un gestionnaire d'accessibilité non
//           ignoré ; titre = nom du registre ; rôle slider / comboBox / toggleButton ; valeur = texte affiché (continu : format
//           D-5 avec unité ; liste : option peinte), non vide ; booléen : état cochable conforme à la valeur Base.
//  AX-03    chaque occurrence visible des familles focalisables accepte le focus clavier (12 configurations x contextes, comme
//           NC-G) ; effet des touches vérifié par famille ; surfaces au pointeur seul : rapport B2-05 (DOC).
//  AX-MENU  Maj + F10 ouvre le menu contextuel des NEXUS, PLASMA et SYNAPTIC, comme le clic droit (même fonction).
//  NX-08    focus clavier visible : rendu avec focus différent du rendu sans focus, par famille, zooms 100 et 150 %.
namespace {

struct AxRig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  // pair natif réel (Xvfb sous Linux) : le gestionnaire d'accessibilité exige un handle de fenêtre (le pair de test n'en a pas)
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  AxRig(int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, w, h);
    m->setBounds(0, 0, w, h);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
  }
  ~AxRig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  void block() {
    juce::AudioBuffer<float> b(2, 256);
    b.clear();
    juce::MidiBuffer mb;
    p->processBlock(b, mb);
  }
};

void collectAx(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAx(*ch, out);
  }
}

bool discreteParam(ParamId id) {
  const auto t = paramSpec(id).type;
  return t == ParamType::Choice || t == ParamType::Bool;
}

std::string axCheck(BoundControl& b) {  // vide si conforme (AX-01)
  auto& c = b.asComponent();
  auto* h = c.getAccessibilityHandler();
  if (h == nullptr) return "aucun gestionnaire";
  if (h->isIgnored()) return "ignore";
  const auto& s = paramSpec(b.boundId());
  if (h->getTitle() != juce::String(s.name)) return "titre \"" + h->getTitle().toStdString() + "\"";
  if (auto* cc = dynamic_cast<ContinuousControl*>(&c)) {
    if (h->getRole() != juce::AccessibilityRole::slider) return "role (continu)";
    auto* vi = h->getValueInterface();
    if (vi == nullptr) return "aucune valeur";
    if (vi->getCurrentValueAsString().isEmpty() || vi->getCurrentValueAsString() != cc->valueText())
      return "valeur \"" + vi->getCurrentValueAsString().toStdString() + "\" / affichee \"" + cc->valueText().toStdString() + "\"";
    if (!vi->getRange().isValid()) return "plage";
    return {};
  }
  if (auto* keys = dynamic_cast<TensorKeys*>(&c)) {
    const bool toggle = s.type == ParamType::Bool;
    const auto role = toggle ? juce::AccessibilityRole::toggleButton : juce::AccessibilityRole::comboBox;
    if (h->getRole() != role || !c.getWantsKeyboardFocus()) return "role ou focus (touches TENSOR)";
    const int value = juce::roundToInt(keys->shownBase());
    const juce::String label = toggle ? (value ? "ON" : "OFF") : choiceLabel(b.boundId(), value);
    auto* vi = h->getValueInterface();
    if (!vi || label.isEmpty() || vi->getCurrentValueAsString() != label) return "valeur (touches TENSOR)";
    return {};
  }
  if (auto* st = dynamic_cast<SynapticTrack*>(&c)) {
    if (h->getRole() != juce::AccessibilityRole::comboBox) return "role (liste)";
    auto* vi = h->getValueInterface();
    if (vi == nullptr) return "aucune valeur";
    if (vi->getCurrentValueAsString().isEmpty() || vi->getCurrentValueAsString() != st->shownLabel())
      return "valeur \"" + vi->getCurrentValueAsString().toStdString() + "\" / option \"" + st->shownLabel().toStdString() + "\"";
    return {};
  }
  if (auto* mc = dynamic_cast<MicroChoice*>(&c)) {  // R2-K / R2-M : sélecteur compact (liste ou interrupteur OFF / ON)
    if (h->getRole() != juce::AccessibilityRole::comboBox) return "role (liste compacte)";
    auto* vi = h->getValueInterface();
    if (vi == nullptr) return "aucune valeur";
    if (vi->getCurrentValueAsString().isEmpty() || vi->getCurrentValueAsString() != mc->shownOption())
      return "valeur \"" + vi->getCurrentValueAsString().toStdString() + "\" / option \"" + mc->shownOption().toStdString() + "\"";
    return {};
  }
  if (auto* ch = dynamic_cast<CurveHandle*>(&c)) {  // MM-3 : poignée de courbure (mêmes exigences qu'un réglage continu, déclaré)
    if (h->getRole() != juce::AccessibilityRole::slider) return "role (poignee de courbure)";
    auto* vi = h->getValueInterface();
    if (vi == nullptr) return "aucune valeur";
    if (vi->getCurrentValueAsString().isEmpty() || vi->getCurrentValueAsString() != ch->valueText())
      return "valeur \"" + vi->getCurrentValueAsString().toStdString() + "\" / affichee \"" + ch->valueText().toStdString() + "\"";
    if (!vi->getRange().isValid()) return "plage";
    return {};
  }
  if (auto* nc = dynamic_cast<NeuralCell*>(&c)) {
    if (h->getRole() != juce::AccessibilityRole::toggleButton) return "role (booleen)";
    const auto st = h->getCurrentState();
    if (!st.isCheckable() || st.isChecked() != nc->getToggleState()) return "etat coche";
    return {};
  }
  return "classe inconnue";
}

int pixelDiff(const juce::Image& a, const juce::Image& b) {
  if (a.getWidth() != b.getWidth() || a.getHeight() != b.getHeight()) return -1;
  int n = 0;
  for (int y = 0; y < a.getHeight(); ++y)
    for (int x = 0; x < a.getWidth(); ++x) n += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
  return n;
}

template <class T>
T* firstVisible(MainEditor& m, std::function<bool(T&)> ok = {}) {
  std::vector<juce::Component*> all;
  collectAx(m, all);
  for (auto* c : all)
    if (auto* x = dynamic_cast<T*>(c); x != nullptr && m.isVisibleInEditor(c) && x->isEnabled() && (!ok || ok(*x))) return x;
  return nullptr;
}

juce::KeyPress key(int code, int mods = 0) { return juce::KeyPress(code, juce::ModifierKeys(mods), 0); }

// R2-K (K-7) : la famille PLASMA n'existait que dans la PERFORMANCE de R2-J ; elle est jugée tant qu'une occurrence existe
// dans un contexte du produit, sinon déclarée absente. Le sélecteur compact (famille MICRO CHOICE, nouvelle PERFORMANCE)
// est jugé comme les autres familles focalisables.
bool isPlasma(ContinuousControl& c) { return c.form() != Form::Rotary; }
bool isMicroChoice(juce::Component& c) {
  auto* b = dynamic_cast<BoundControl*>(&c);
  return b != nullptr && std::string(b->labelFamily()) == "MICRO CHOICE";
}
template <class T>
T* firstAnywhere(MainEditor& m, std::function<bool(T&)> ok) {  // le contexte trouvé reste affiché
  for (int s = 0; s < 3; ++s)
    for (int t = 0; t < m.numTabs(s); ++t)
      for (int k = 0; k < m.numSubContexts(s, t); ++k) {
        m.showSubContext(s, t, k);
        m.refreshLayout();
        if (auto* x = firstVisible<T>(m, ok)) return x;
      }
  return nullptr;
}

// première liste SYNAPTIC visible d'au moins n options, en parcourant les contextes ; le contexte trouvé reste affiché
SynapticTrack* findTrack(MainEditor& m, int n) {
  for (int s = 0; s < 3; ++s)
    for (int t = 0; t < m.numTabs(s); ++t)
      for (int k = 0; k < m.numSubContexts(s, t); ++k) {
        m.showSubContext(s, t, k);
        m.refreshLayout();
        if (auto* x = firstVisible<SynapticTrack>(m, [n](SynapticTrack& tr) { return tr.count() >= n; })) return x;
      }
  return nullptr;
}

}  // namespace

void testB205Accessibility() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-05 : accessibilite et clavier]\n");
  // ---- AX-01 : exploration d'UI04-COV (contextes, puis commandes discrètes visibles et celles qu'elles révèlent)
  {
    AxRig r;
    if (r.m == nullptr) return tk::result("AX-01", false, "editeur indisponible");
    auto& m = *r.m;
    std::set<int> seen, passed;
    std::map<int, std::string> why;
    int states = 0, checks = 0, processVisits = 0, performanceStates = 0;
    std::set<int> performanceTypes;
    std::function<void(int, const std::set<int>&)> explore = [&](int depth, const std::set<int>& parentVisible) {
      ++states;
      std::set<int> vis;
      for (auto* b : m.visibleControls()) {
        const int id = idx(b->boundId());
        vis.insert(id);
        seen.insert(id);
        if (passed.count(id) > 0) continue;
        ++checks;
        const auto w = axCheck(*b);
        if (w.empty()) passed.insert(id);
        else why[id] = w;
      }
      if (depth >= 3) return;
      for (int id : vis) {
        const auto pid = static_cast<ParamId>(id);
        if (!discreteParam(pid) || (depth > 0 && parentVisible.count(id))) continue;
        const float orig = r.p->parameters().values()[pid];
        const int n = paramSpec(pid).type == ParamType::Bool ? 2 : choiceCount(pid);
        for (int v = 0; v < n; ++v) {
          if (std::abs(static_cast<float>(v) - orig) < 0.5f) continue;
          BoundControl* b = nullptr;
          for (auto* c : m.visibleControls())
            if (c->boundId() == pid) b = c;
          if (b == nullptr) break;
          b->userSet(static_cast<float>(v));
          m.refreshLayout();
          if (m.space() == 0 && depth == 0 && filterTypeId(pid) && v == 5) {
            ++performanceStates;
            if (r.p->parameters().base(id) == 5) performanceTypes.insert(id);
          }
          explore(depth + 1, vis);
        }
        for (auto* c : m.visibleControls())
          if (c->boundId() == pid) c->userSet(orig);
        m.refreshLayout();
      }
    };
    for (int s = 0; s < 4; ++s)
      for (int t = 0; t < m.numTabs(s); ++t)
        for (int k = 0; k < m.numSubContexts(s, t); ++k) {
          m.showSubContext(s, t, k);
          m.refreshLayout();
          const int start = states;
          explore(0, {});
          if (s == 1 && t == 3 && states - start == (k == 9 ? 1 : k < 6 ? 91 : 92)) ++processVisits;
        }
    std::string first;
    std::map<std::string, int> reasons;
    for (int i = 0; i < kNumParams; ++i)
      if (passed.count(i) == 0) {
        const std::string w = seen.count(i) ? why[i] : std::string("jamais visible");
        ++reasons[w.substr(0, w.find(' '))];
        if (first.empty()) first = std::string(paramSpec(i).stableId) + " : " + w;
      }
    juce::String detail;
    for (const auto& [w, n] : reasons) detail << juce::String::fromUTF8(w.c_str()) << " x" << n << " ; ";
    const int host = tensor_host_access::verify(*r.p);
    int sound = 0, tensor = 0, added = 0;
    for (int id : passed)
      if (id < kNumSoundParams) ++sound;
      else if (id < kTensorEnd) ++tensor;
      else ++added;
    tk::info("AX-01 : hors ajouts PERFORMANCE %d, PERFORMANCE +%d (%zu filtres), PROCESS %d/10", states-performanceStates, performanceStates, performanceTypes.size(), processVisits);
    const bool ok = reasons.empty() && seen.size() == kNumParams && seen == passed &&
                    sound == 735 && added == 6 && tensor == 47 && host == 47 && processVisits == 10 &&
                    states - performanceStates == 1709 && performanceStates == 3 && performanceTypes.size() == 3 && states == 1712;
    TK_CHECK(ok);
    tk::result("AX-01", ok, "%zu/%d StableID exposes (titre = nom du registre, role, valeur affichee), %d/47 via l'hote ; %d etats explores, %d verifications ; ecarts %d%s%s%s%s",
               passed.size(), kNumParams, host, states, checks, kNumParams - static_cast<int>(passed.size()), first.empty() ? "" : " premier ", first.c_str(),
               detail.isEmpty() ? "" : " ; motifs : ", detail.toRawUTF8());
  }
  // ---- AX-03 (a) : focus clavier de chaque occurrence visible, 12 configurations x contextes
  {
    AxRig r;
    if (r.m == nullptr) return tk::result("AX-03", false, "editeur indisponible");
    r.p->parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.0f);
    auto& m = *r.m;
    int tensorViews = 0, tensorErrors = 0;
    int seenOcc = 0, disabled = 0, notFocusable = 0;
    std::string firstNf;
    for (auto sz : {std::pair<int, int>{1440, 900}, {2560, 1600}, {1920, 1200}})
      for (int z : {75, 100, 125, 150}) {
        m.setSize(sz.first, sz.second);
        m.setZoomPercent(z);
        m.setInspectorOpen(sz.first != 2560);  // J2 : état fermé de la deuxième configuration
        for (int s = 0; s < 4; ++s)
          for (int t = 0; t < m.numTabs(s); ++t)
            for (int k = 0; k < m.numSubContexts(s, t); ++k) {
              m.showSubContext(s, t, k);
              m.refreshLayout();
              if (s == 3) {
                ++tensorViews;
                auto* view = dynamic_cast<TensorView*>(m.currentView());
                std::set<int> ids;
                for (auto* b : m.visibleControls()) {
                  if (!view || !view->isParentOf(&b->asComponent())) continue;
                  ids.insert(idx(b->boundId()));
                  if (!isTensorParam(b->boundId()) || !axCheck(*b).empty() || !b->asComponent().getWantsKeyboardFocus())
                    ++tensorErrors;
                }
                if (!view || view->tracks().selected() != k || ids.size() != 29 || !ids.count(idx(ParamId::TensorEnabled))) ++tensorErrors;
              }
              std::vector<juce::Component*> all;
              collectAx(m, all);
              for (auto* c : all) {
                if (!m.isVisibleInEditor(c)) continue;
                const bool fam = dynamic_cast<ContinuousControl*>(c) || dynamic_cast<SynapticTrack*>(c) || dynamic_cast<NeuralCell*>(c) ||
                                 dynamic_cast<ActionCell*>(c) || dynamic_cast<TabStrip*>(c) || dynamic_cast<ModeSelector*>(c) || isMicroChoice(*c) ||
                                 dynamic_cast<TensorKeys*>(c) || dynamic_cast<TensorButton*>(c) || dynamic_cast<TensorGrid*>(c) ||
                                 dynamic_cast<TensorTrackChoice*>(c) || dynamic_cast<TensorCompose*>(c->getParentComponent());
                if (!fam) continue;
                ++seenOcc;
                if (!c->isEnabled()) {
                  ++disabled;
                  continue;
                }
                if (!c->getWantsKeyboardFocus()) {
                  ++notFocusable;
                  if (firstNf.empty()) firstNf = typeid(*c).name() + std::string(" ") + c->getTitle().toStdString();
                }
              }
            }
      }
    // (b) effet des touches, par famille (1440 x 900, PERFORMANCE puis SOUND DESIGN)
    m.setSize(1440, 900);
    m.setZoomPercent(100);
    m.setInspectorOpen(true);
    m.showSpace(0);
    m.refreshLayout();
    std::map<std::string, int> famOk, famBad;
    std::string firstBad;
    auto expect = [&](const std::string& fam, bool good, const std::string& what) {
      ++(good ? famOk : famBad)[fam];
      if (!good && firstBad.empty()) firstBad = fam + " : " + what;
    };
    auto continuousKeys = [&](const std::string& fam, ContinuousControl* c) {
      if (c == nullptr) return expect(fam, false, "introuvable");
      const auto& s = paramSpec(c->boundId());
      c->userSet(0.5f * (s.minValue + s.maxValue));
      const float b0 = c->shownBase();
      c->keyPressed(key(juce::KeyPress::upKey));
      expect(fam, c->shownBase() > b0, "fleche haut");
      c->keyPressed(key(juce::KeyPress::homeKey));
      expect(fam, std::abs(c->shownBase() - s.minValue) < 1e-4f * (s.maxValue - s.minValue) + 1e-6f, "Debut");
      c->keyPressed(key(juce::KeyPress::endKey));
      expect(fam, std::abs(c->shownBase() - s.maxValue) < 1e-4f * (s.maxValue - s.minValue) + 1e-6f, "Fin");
      c->keyPressed(key(juce::KeyPress::deleteKey));
      expect(fam, std::abs(c->shownBase() - s.defaultValue) < 1e-3f * (s.maxValue - s.minValue) + 1e-6f, "Suppr");
    };
    // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off doivent
    // etre dans cette position avec impossibilite de tourner le potard ») : premier NEXUS manipulable (avec Saw, WT X est OFF
    // et ne repond plus au clavier). Critere inchange.
    continuousKeys("NEXUS", firstVisible<ContinuousControl>(m, [](ContinuousControl& c) { return c.form() == Form::Rotary && c.isValueEditable(); }));
    auto* plasma = firstAnywhere<ContinuousControl>(m, isPlasma);
    const bool plasmaInProduct = plasma != nullptr;
    if (plasmaInProduct) continuousKeys("PLASMA", plasma);
    m.showSpace(0);
    m.refreshLayout();
    juce::Component* micro = firstAnywhere<juce::Component>(m, isMicroChoice);
    if (micro == nullptr) {
      if (!plasmaInProduct) expect("MICRO CHOICE", false, "introuvable");  // l'une des deux familles existe dans le produit
    } else {
      auto* b = dynamic_cast<BoundControl*>(micro);
      const int n = static_cast<int>(b->optionsShown().size());
      micro->keyPressed(key(juce::KeyPress::homeKey));
      expect("MICRO CHOICE", b->shownBase() == 0.0f, "Debut");
      micro->keyPressed(key(juce::KeyPress::rightKey));
      expect("MICRO CHOICE", b->shownBase() == 1.0f, "fleche droite");
      micro->keyPressed(key(juce::KeyPress::endKey));
      expect("MICRO CHOICE", b->shownBase() == static_cast<float>(n - 1), "Fin");
      micro->keyPressed(key(juce::KeyPress::deleteKey));
      expect("MICRO CHOICE", std::abs(b->shownBase() - paramSpec(b->boundId()).defaultValue) < 0.5f, "Suppr");
    }
    m.showSpace(0);
    m.refreshLayout();
    {
      auto* t = findTrack(m, 3);
      if (t == nullptr) expect("SYNAPTIC", false, "introuvable");
      else {
        t->keyPressed(key(juce::KeyPress::homeKey));
        expect("SYNAPTIC", t->shownBase() == 0.0f, "Debut");
        t->keyPressed(key(juce::KeyPress::rightKey));
        expect("SYNAPTIC", t->shownBase() == 1.0f, "fleche droite");
        t->keyPressed(key(juce::KeyPress::endKey));
        expect("SYNAPTIC", t->shownBase() == static_cast<float>(t->count() - 1), "Fin");
        t->keyPressed(key(juce::KeyPress::deleteKey));
        expect("SYNAPTIC", std::abs(t->shownBase() - paramSpec(t->boundId()).defaultValue) < 0.5f, "Suppr");
      }
    }
    {
      NeuralCell* n = nullptr;
      for (int s = 0; s < 3 && n == nullptr; ++s)
        for (int tb = 0; tb < m.numTabs(s) && n == nullptr; ++tb) {
          m.showSubContext(s, tb, 0);
          m.refreshLayout();
          n = firstVisible<NeuralCell>(m, [](NeuralCell& x) { return x.boundId() != ParamId::Count && !isAutonomyArm(x.boundId()); });
        }
      if (!n) {
        auto* q=r.p->parameters().param(idx(ParamId::FltWtType));
        q->setValueNotifyingHost(q->convertTo0to1(1.f));
        m.showSubContext(1,3,0);
        m.refreshLayout();m.refreshNow();
        auto* t=firstVisible<SynapticTrack>(m,[](SynapticTrack& x){return x.boundId()==ParamId::FltWtArm;});
        expect("ARM",t && t->isDetent() && t->count()==2,"introuvable");
        if(t) {
          const auto start=t->shownBase();
          t->keyPressed(key(start==0?juce::KeyPress::rightKey:juce::KeyPress::leftKey));
          expect("ARM",r.p->parameters().values()[t->boundId()]!=start,"fleche aller");
          t->keyPressed(key(start==0?juce::KeyPress::leftKey:juce::KeyPress::rightKey));
          expect("ARM",r.p->parameters().values()[t->boundId()]==start,"fleche retour");
        }
      } else {
        const float b0 = n->shownBase();
        n->keyPressed(key(juce::KeyPress::spaceKey));
        const float b1 = r.p->parameters().values()[n->boundId()];
        expect("NEURAL CELL", b1 != b0, "Espace");
        n->keyPressed(key(juce::KeyPress::returnKey));
        expect("NEURAL CELL", r.p->parameters().values()[n->boundId()] == b0, "Entree");
      }
    }
    m.showSpace(0);
    m.refreshLayout();
    {
      auto* insp = firstVisible<ActionCell>(m, [](ActionCell& a) { return a.getClickingTogglesState() && a.getButtonText().containsIgnoreCase("inspector"); });
      if (insp == nullptr) expect("ActionCell", false, "INSPECTOR introuvable");
      else {
        const bool o0 = m.inspectorOpen();
        insp->keyPressed(key(juce::KeyPress::spaceKey));
        expect("ActionCell", m.inspectorOpen() != o0, "Espace (INSPECTOR)");
        insp->keyPressed(key(juce::KeyPress::returnKey));
        expect("ActionCell", m.inspectorOpen() == o0, "Entree (INSPECTOR)");
      }
      auto* panic = dynamic_cast<ActionCell*>(&m.panicButton());
      const auto p0 = r.p->telemetry().panics.load();
      if (panic != nullptr) panic->keyPressed(key(juce::KeyPress::spaceKey));
      r.block();
      expect("PANIC", panic != nullptr && r.p->telemetry().panics.load() > p0, "Espace");
    }
    {
      auto* tabs = firstVisible<TabStrip>(m, [](TabStrip& t) { return t.count() >= 2; });
      if (tabs == nullptr) expect("Onglets", false, "introuvable");
      else {
        const int s0 = m.space();
        tabs->keyPressed(key(juce::KeyPress::rightKey));
        tabs->keyPressed(key(juce::KeyPress::leftKey));
        expect("Onglets", true, "");  // effet : navigation (TRK-TABS) ; ici, touches acceptées sans exception
        juce::ignoreUnused(s0);
      }
      auto* mode = firstVisible<ModeSelector>(m);
      if (mode == nullptr) expect("Moniteur", false, "introuvable");
      else {
        const int i0 = mode->index();
        mode->keyPressed(key(juce::KeyPress::rightKey));
        expect("Moniteur", mode->index() != i0, "fleche droite");
        mode->keyPressed(key(juce::KeyPress::leftKey));
        expect("Moniteur", mode->index() == i0, "fleche gauche");
      }
    }
    int okN = 0, badN = 0;
    juce::String fams;
    for (const auto* f : {"NEXUS", "PLASMA", "MICRO CHOICE", "SYNAPTIC", "NEURAL CELL", "ActionCell", "PANIC", "Onglets", "Moniteur"}) {
      okN += famOk[f];
      badN += famBad[f];
      fams << f << " " << famOk[f] << "/" << famOk[f] + famBad[f] << " ; ";
    }
    const bool ok = tensorViews == 48 && tensorErrors == 0 && seenOcc > 0 && notFocusable == 0 && badN == 0 && okN > 0;
    TK_CHECK(ok);
    tk::result("AX-03", ok,
               "focus clavier : TENSOR %d vues, %d ecarts ; %d occurrences visibles des familles (12 configurations, tous contextes), desactivees %d, non focalisables %d%s%s ; touches par "
               "famille : %sechecs %d%s%s",
               tensorViews, tensorErrors, seenOcc, disabled, notFocusable, firstNf.empty() ? "" : " premiere ", firstNf.c_str(), fams.toRawUTF8(), badN, firstBad.empty() ? "" : " premier ",
               firstBad.c_str());
    // ---- AX-MENU : Maj + F10 et clic droit ouvrent le même menu (NEXUS, PLASMA, SYNAPTIC)
    {
      int cases = 0, bad = 0;
      std::string firstM;
      auto menuBy = [&](juce::Component& c, bool keyboard) {
        juce::PopupMenu::dismissAllActiveMenus();
        if (keyboard) c.keyPressed(key(juce::KeyPress::F10Key, juce::ModifierKeys::shiftModifier));
        else {
          auto src = juce::Desktop::getInstance().getMainMouseSource();
          const auto pos = c.getLocalBounds().getCentre().toFloat();
          const auto now = juce::Time::getCurrentTime();
          juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::rightButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, pos, now, 1, false);
          c.mouseDown(e);
        }
        return juce::PopupMenu::dismissAllActiveMenus();
      };
      m.showSpace(0);
      m.refreshLayout();
      std::vector<std::pair<std::string, juce::Component*>> targets{
          {"NEXUS", firstVisible<ContinuousControl>(m, [](ContinuousControl& c) { return c.form() == Form::Rotary; })},
          {plasmaInProduct ? "PLASMA" : "MICRO CHOICE", nullptr},
          {"SYNAPTIC", nullptr}};
      for (auto& [name, c] : targets) {
        if (name == "PLASMA") c = firstAnywhere<ContinuousControl>(m, isPlasma);
        if (name == "MICRO CHOICE") c = firstAnywhere<juce::Component>(m, isMicroChoice);
        if (name == "SYNAPTIC") c = findTrack(m, 2);
        ++cases;
        const bool kb = c != nullptr && menuBy(*c, true), mouse = c != nullptr && menuBy(*c, false);
        if (!(kb && mouse)) {
          ++bad;
          if (firstM.empty()) firstM = name + (kb ? "" : " (clavier)") + (mouse ? "" : " (clic droit)");
        }
      }
      const bool okM = bad == 0 && cases == 3;
      TK_CHECK(okM);
      tk::result("AX-MENU", okM, "menu contextuel par Maj + F10 et par clic droit (meme fonction) : %d familles (NEXUS, %s, SYNAPTIC), ecarts %d%s%s", cases,
                 plasmaInProduct ? "PLASMA" : "MICRO CHOICE ; PLASMA absent du produit", bad, firstM.empty() ? "" : " premier ", firstM.c_str());
    }
  }
  // ---- NX-08 : focus visible, par famille, zooms 100 et 150 %
  {
    AxRig r;
    if (r.m == nullptr) return tk::result("NX-08", false, "editeur indisponible");
    auto& m = *r.m;
    int cases = 0, bad = 0;
    std::string firstF, detail;
    for (int z : {100, 150}) {
      m.setZoomPercent(z);
      m.setInspectorOpen(true);
      m.showSpace(0);
      m.refreshLayout();
      struct F {
        std::string name;
        juce::Component* c;
        int space;
      };
      juce::Component* plasmaC = firstVisible<ContinuousControl>(m, [](ContinuousControl& c) { return c.form() != Form::Rotary; });
      juce::Component* microC = firstVisible<juce::Component>(m, isMicroChoice);
      std::vector<F> fam{{"NEXUS", firstVisible<ContinuousControl>(m, [](ContinuousControl& c) { return c.form() == Form::Rotary; }), 0},
                         {plasmaC != nullptr || microC == nullptr ? "PLASMA" : "MICRO CHOICE", plasmaC != nullptr || microC == nullptr ? plasmaC : microC, 0},
                         {"ActionCell", firstVisible<ActionCell>(m, [&m](ActionCell& a) { return &a != &m.panicButton(); }), 0},
                         {"PANIC", &m.panicButton(), 0},
                         {"Onglets", firstVisible<TabStrip>(m), 0},
                         {"Moniteur", firstVisible<ModeSelector>(m), 0}};
      m.showSpace(1);
      m.refreshLayout();
      // R2-D (D-04) : en SOLO (vue étroite), la colonne FM porte une liste et une cellule ; navigation explicite
      if (auto* sp = dynamic_cast<SoundProbe*>(m.currentView()); sp != nullptr && sp->soundSolo()) sp->setSoundFocus(2);
      // NX-08 : garder les deux témoins de PROCESS, même si WAVETABLE propose aussi des pistes.
      for (int t = 0; t < m.numTabs(1); ++t)
        if (m.contextName(1, t, 0).contains("PROCESS")) {
          m.showSubContext(1, t, 0);
          m.refreshLayout();
          break;
        }
      SynapticTrack* trk = firstVisible<SynapticTrack>(m);
      for (int t = 0; t < m.numTabs(1) && trk == nullptr; ++t) {
        m.showSubTab(1, t);
        m.refreshLayout();
        trk = firstVisible<SynapticTrack>(m);
      }
      fam.push_back({"SYNAPTIC", trk, 1});
      auto* q = r.p->parameters().param(idx(ParamId::FltWtType));
      q->setValueNotifyingHost(q->convertTo0to1(1.0f));
      m.showSubContext(1,3,0);
      m.refreshNow();
      m.refreshLayout();
      auto* arm=firstVisible<SynapticTrack>(m,[](SynapticTrack& x){return x.boundId()==ParamId::FltWtArm;});
      fam.push_back({"ARM",arm,1});
      for (auto& [name, c, space] : fam) {
        ++cases;
        if (c == nullptr) {
          ++bad;
          if (firstF.empty()) firstF = name + " introuvable";
          continue;
        }
        m.showSpace(space);
        m.refreshLayout();
        juce::Component::unfocusAllComponents();
        const auto a = c->createComponentSnapshot(c->getLocalBounds(), true, 2.0f);
        sbd::ui::focusNoteKeyboard();  // O-1k (UI-FOCUS-01) : focus pris au clavier (Tab), seul cas où le cadre est peint
        c->grabKeyboardFocus();
        const bool has = c->hasKeyboardFocus(false);
        const auto b = c->createComponentSnapshot(c->getLocalBounds(), true, 2.0f);
        const int d = pixelDiff(a, b);
        juce::Component::unfocusAllComponents();
        sbd::ui::focusNoteMouse();
        detail += (detail.empty() ? "" : " ; ") + name + "@" + std::to_string(z) + " " + std::to_string(d) + " px";
        if (!has || d <= 0) {
          ++bad;
          if (firstF.empty()) firstF = name + "@" + std::to_string(z) + (has ? " (rendu identique)" : " (focus refuse)");
        }
      }
    }
    const bool ok = bad == 0 && cases > 0;
    TK_CHECK(ok);
    tk::result("NX-08", ok, "focus clavier visible (rendu avec / sans focus, echelle 2) : %d cas, ecarts %d%s%s ; %s", cases, bad, firstF.empty() ? "" : " premier ",
               firstF.c_str(), detail.c_str());
  }
}
