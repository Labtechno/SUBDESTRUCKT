// SUBDESTRUCKT — ARCH-UI-04-R2-B2-06 : intégrité de la télémétrie (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure : B2-ACCEPTANCE-CRITERIA.md, addendum B2-06 (2026-11-29).
//  TEL-INV     INV-11, CD-01, TEL-01, TEL-03 : relevé automatique des lectures de Telemetry dans ui/ (fichiers de production)
//              = inventaire B2-06-TELEMETRY-INVENTORY.csv, dans les deux sens ; classes A / B ; aucun accès C ou D.
//  TEL-SRC     CD-01, CD-02, TEL-06 : source non vide pour chaque afficheur de donnée du moteur, dans tous les contextes ;
//              point de prélèvement nommé (oscilloscope, spectre, PEAK, crête de la barre).
//  TEL-AVAIL   INT-10 : NO DATA explicite avant tout bloc et après 1 s sans bloc (crête, oscilloscope, spectre, CPU,
//              Inspector) ; valeurs = télémétrie dès qu'un bloc est traité ; aucune fréquence inventée.
//  TEL-STATES  TEL-05 : transport, exécution et sortie sur trois lignes ; 8 combinaisons, chaque ligne de sa seule source.
//  TEL-PEAK    CD-05 : maintien côté interface ; rouge seulement au-delà de 0 dBFS (ELP sans effet sur la couleur).
//  TEL-CD      CD-03, CD-04, CD-06, CD-07, CD-08 (audit du code et états affichés).
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "TestKit.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "core/WtAssets.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Monitors.h"
#include "ui/PerfScreens.h"
#include "ui/TensorView.h"
#include "ui/Views.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

std::string fileText(const juce::File& f) { return f.loadFileAsString().toStdString(); }
std::string repoText(const std::string& path) { return fileText(juce::File::getCurrentWorkingDirectory().getChildFile(juce::String(path))); }

std::vector<std::vector<std::string>> readSemi(const std::string& path) {  // CSV « ; » avec guillemets
  std::vector<std::vector<std::string>> rows;
  const std::string s = repoText(path);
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
      if (!(row.size() == 1 && row[0].empty())) rows.push_back(row);
      row.clear();
    } else field += c;
  }
  if (!field.empty() || !row.empty()) row.push_back(field), rows.push_back(row);
  return rows;
}

std::string stripComments(const std::string& s) { return std::regex_replace(s, std::regex("//[^\n]*"), ""); }

void collectAll(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collectAll(*ch, out);
  }
}
template <class T>
std::vector<T*> findAll(juce::Component& root) {
  std::vector<juce::Component*> all;
  collectAll(root, all);
  std::vector<T*> v;
  for (auto* c : all)
    if (auto* x = dynamic_cast<T*>(c)) v.push_back(x);
  return v;
}

struct StoppedHead : juce::AudioPlayHead {
  juce::Optional<PositionInfo> getPosition() const override {
    PositionInfo p;
    p.setIsPlaying(false);
    p.setBpm(120.0);
    p.setTimeInSeconds(0.0);
    p.setPpqPosition(0.0);
    return p;
  }
};

struct Fx {
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  explicit Fx(bool prepare = true) {
    if (prepare) p.prepareToPlay(48000.0, 256);
    ed.reset(p.createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m) m->setSize(1440, 900);
  }
  ~Fx() {
    if (ed) p.editorBeingDeleted(ed.get());
  }
  void audio(int blocks, bool note = true) {
    juce::AudioBuffer<float> b(2, 256);
    juce::MidiBuffer midi;
    if (note) midi.addEvent(juce::MidiMessage::noteOn(1, 60, 0.9f), 0);
    for (int k = 0; k < blocks; ++k) {
      b.clear();
      p.processBlock(b, midi);
      midi.clear();
    }
  }
  HudDisplay* hud(sbd::r2::HudVariant v, const char* title = nullptr) {
    // afficheurs des vues : ceux de la barre (crête et état d'autonomie, C-04) sont lus par peakDisplay() et autonomyDisplay()
    for (auto* h : findAll<HudDisplay>(*m))
      if (m->isVisibleInEditor(h) && !m->barComponent().isParentOf(h) && (h->variant() == v || (title != nullptr && h->data().title == title))) return h;
    return nullptr;
  }
  // tables de DIAGNOSTICS montrées (une avant R2-S, cinq après)
  std::vector<HudDisplay*> diagTables() {
    std::vector<HudDisplay*> out;
    for (auto* h : findAll<HudDisplay>(*m))
      if (m->isVisibleInEditor(h) && !m->barComponent().isParentOf(h) && h->variant() == sbd::r2::HudVariant::Diagnostic) out.push_back(h);
    return out;
  }
  ScopeView* scope() {
    for (auto* s : findAll<ScopeView>(*m))
      if (m->isVisibleInEditor(s)) return s;
    return nullptr;
  }
  // R2-J (INC-09, clause remplacée) : la plaque AUTONOMOUS STATES de PERFORMANCE n'existe plus ; les mêmes états publiés
  // sont lus dans ENGINEERING › DIAGNOSTICS (la ligne d'exécution y est la ligne « Authorization »). La vue PERFORMANCE
  // est réaffichée ensuite.
  std::map<juce::String, sbd::r2::DisplayData::Row> diagRows_;
  const sbd::r2::DisplayData::Row* autonomyRow(const juce::String& key) {
    juce::String k = key;
    if (key == nomenclatureText("perf.auth.exec", nomen::kOut, juce::String::fromUTF8("Exécution"))) k = "Authorization";
    else if (key == nomenclatureText("perf.auth.transport", nomen::kOut, "Transport")) k = "Transport";
    m->showSubTab(2, 8);
    for (int i = 0; i < 2; ++i) m->refreshNow();
    const sbd::r2::DisplayData::Row* out = nullptr;
    for (auto* h : diagTables())  // R2-S (reprise déclarée) : lignes lues dans toutes les tables de DIAGNOSTICS
      for (const auto& r : h->data().rows)
        if (r.key == k) {
          diagRows_[key] = r;
          out = &diagRows_[key];
        }
    m->showSubContext(0, 0, 0);
    m->refreshLayout();
    m->refreshNow();
    return out;
  }
  juce::String inspectorText() {
    for (auto* l : findAll<juce::Label>(m->inspector()))
      if (sbd::s7::isInspectorInfo(l->getText())) return l->getText();  // R2-E (E-02) : bloc principal de l'Inspector (repérage seul, critère inchangé) ; R2-S : ligne NOW (mot validé)
    return {};
  }
  juce::String diagCpu() {
    for (auto* h : diagTables())
      for (const auto& r : h->data().rows)
        if (r.key == "CPU") return r.value;
    return {};
  }
};

std::set<std::string> telemetryFields() {
  std::string s = repoText("source/engine/Telemetry.h");
  const auto a = s.find("struct Telemetry {");
  if (a == std::string::npos) return {};
  s = s.substr(a, s.find("\n};", a) - a);
  std::set<std::string> f;
  std::istringstream in(s);
  std::string line;
  const std::regex brace("([A-Za-z_]\\w*)\\{"), group("(?:ScopeRing|TensorPublication)\\s+(\\w+);");
  while (std::getline(in, line)) {
    const std::string code = line.substr(0, line.find("//"));
    if (code.find("atomic") != std::string::npos)
      for (std::sregex_iterator it(code.begin(), code.end(), brace), e; it != e; ++it) f.insert((*it)[1]);
    std::smatch m;
    if (std::regex_search(code, m, group)) f.insert(m[1]);
  }
  return f;
}

std::vector<juce::File> uiFiles() {
  auto dir = juce::File::getCurrentWorkingDirectory().getChildFile("ui");
  const auto a = dir.findChildFiles(juce::File::findFiles, true, "*.cpp;*.h");
  std::vector<juce::File> v(a.begin(), a.end());
  std::sort(v.begin(), v.end(), [](const juce::File& a, const juce::File& b) { return a.getFullPathName() < b.getFullPathName(); });
  return v;
}

bool approx(float a, float b) { return std::abs(a - b) < 0.05f; }
float toDb(float v) { return v > 1e-6f ? 20.0f * std::log10(v) : -120.0f; }

}  // namespace

static const std::string kInv = "docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-06/B2-06-TELEMETRY-INVENTORY.csv";

static bool telemetryInventory(bool publish) {
  // ================================================================ TEL-INV
  {
    auto fields = telemetryFields();
    const auto header = stripComments(repoText("source/engine/Telemetry.h"));
    if (header.find("ObservationChannel observation;") != std::string::npos) fields.insert("observation");
    std::set<std::pair<std::string, std::string>> scanned;
    int filesWithReads = 0, forbidden = 0;
    std::string firstForbidden;
    const std::regex aliasRe("auto&\\s+(\\w+)\\s*=\\s*[\\w.>()-]*telemetry\\(\\)\\s*;"), paramRe("const Telemetry&\\s+(\\w+)"), directRe("telemetry\\(\\)\\.(\\w+)");
    const std::regex bad("testEnvStage|testEffectiveDepth|autonomousActive|\\bfrozen\\(|\\.phase\\(\\)|\\.stage\\(\\)|\\bengine\\s*\\(\\s*\\)");
    auto files = uiFiles();
    for (const auto& file : juce::File::getCurrentWorkingDirectory().getChildFile("ui/u1").findChildFiles(juce::File::findFiles, true, "*.inc"))
      files.push_back(file);
    for (const auto& f : files) {
      const std::string name = f.getFileName().toStdString();
      std::string s = stripComments(fileText(f));
      // Seul accès antérieur au matériel dans EngineeringView. Aucun accès direct pour TENSOR.
      if (name == "EngineeringView.cpp") {
        const std::string setup = "ctx_.proc.engine().setup()";
        const auto pos = s.find(setup);
        if (pos != std::string::npos) s.erase(pos, setup.size());
      }
      std::smatch bm;
      if (std::regex_search(s, bm, bad)) {  // TEL-03 : tous les fichiers de ui/, éditeur hors produit compris
        ++forbidden;
        if (firstForbidden.empty()) firstForbidden = name + " : " + bm.str();
      }
      if (name.rfind("DiagnosticEditor", 0) == 0) continue;  // hors produit (jamais créé par le plugin)
      if (s.find("telemetry()") == std::string::npos && s.find("Telemetry&") == std::string::npos) continue;
      std::set<std::string> aliases;
      for (const auto* re : {&aliasRe, &paramRe})
        for (std::sregex_iterator it(s.begin(), s.end(), *re), e; it != e; ++it) aliases.insert((*it)[1]);
      const size_t before = scanned.size();
      for (const auto& a : aliases) {
        const std::regex use("\\b" + a + "\\.(\\w+)");
        for (std::sregex_iterator it(s.begin(), s.end(), use), e; it != e; ++it)
          if (fields.count((*it)[1])) scanned.insert({name, (*it)[1]});
      }
      for (std::sregex_iterator it(s.begin(), s.end(), directRe), e; it != e; ++it)
        if (fields.count((*it)[1])) scanned.insert({name, (*it)[1]});
      filesWithReads += scanned.size() > before ? 1 : 0;
    }
    // Inventaire à l'entrée de T5, en-tête et 89 lectures avec leurs sources, fins de ligne LF.
    std::istringstream input(repoText(kInv));
    std::string prefix, line;
    for (int i = 0; i < 90 && std::getline(input, line); ++i) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      prefix += line + '\n';
    }
    const bool legacy = sha256Hex(prefix.data(), prefix.size()) == "82583a22cd8636f8b3154934c8e41b9246b96ba9c7eec279afb710bfe7620b81";
    for (int i = 0; i < 2 && std::getline(input, line); ++i) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      prefix += line + '\n';
    }
    const bool a1 = sha256Hex(prefix.data(), prefix.size()) == "01845dc9f9420ac5baddf94738c7ce4cc841645ddbb39b9e1d6d1f6b3ca02638";
    for (int i = 0; i < 2 && std::getline(input, line); ++i) {
      if (!line.empty() && line.back() == '\r') line.pop_back();
      prefix += line + '\n';
    }
    const bool a2 = sha256Hex(prefix.data(), prefix.size()) == "9795f3354ca0baa9a475632d53bb02e3f223afb108a40e1738cebe0d6aa51114";
    for(int i=0;i<4 && std::getline(input,line);++i) prefix+=line+'\n';
    const bool a3=sha256Hex(prefix.data(),prefix.size())=="71335d7e39177d78055e2ed8f7e9c0727c1648e83d2d3348a34d9b68c58c4d0f";
    for (int i=0; i<11 && std::getline(input,line); ++i) prefix+=line+'\n';
    const bool beforeS2 = sha256Hex(prefix.data(),prefix.size()) ==
        "2a8b88b6df57fa79c603f804c9b47669bdb383ff5c04e2e1c630209309005402";
    const bool reduction = std::getline(input,line) && line ==
        "Process.inc;limiterMinGain;SUR-RED;A;PROCESS › GLOBAL CHAIN › REDUCTION;Engine::renderSegment limGain_ appliqué aux deux canaux (last block), avant PANIC et protection finale;mesure;Minimum du bloc hôte et des fenêtres courante et précédente de 1/30 s. Unité sur OFF." &&
        scanned.count({"Process.inc","limiterMinGain"}) == 1;
    const auto csv = readSemi(kInv);
    std::set<std::pair<std::string, std::string>> inv;
    int badClass = 0, cdRows = 0, emptySrc = 0, measNoTap = 0;
    int maskRows = 0;
    bool tensorFrame = false, inspectorPlay = false;
    // données C/D du catalogue (R2-TELEMETRY-FEASIBILITY.md) ; T-10 (phase des LFO) est de classe A depuis R2-M (M-7) :
    // publiée par le moteur, verrou de source/ levé pour cela seul (décision du propriétaire du 2026-12-03, 13 h 19) ;
    // T-08 (étape des enveloppes) de classe A depuis Q-9, même règle (décision du propriétaire du 2026-12-04, 14 h 13)
    const std::set<std::string> cd = {"T-23", "T-24", "T-25", "T-26", "T-27", "T-30"};
    for (size_t i = 1; i < csv.size(); ++i) {
      const auto& r = csv[i];
      if (r.size() < 7) continue;
      inv.insert({r[0], r[1]});
      if (r[0] == "MainEditor.cpp" && r[1] == "tensorBipolarMask") ++maskRows;
      if (r[0] == "MainEditor.cpp" && r[1] == "tensor")
        inspectorPlay = r.size() == 8 && r[2] == "T5-INS-01" && r[3] == "A" && r[6] == "mesure" &&
                        r[5].find("playPattern") != std::string::npos && r[5].find("generation") != std::string::npos &&
                        r[7].find("NOW") != std::string::npos;
      if (r[0] == "TensorView.cpp" && r[1] == "tensor") {
        tensorFrame = r.size() == 8 && r[2] == "T5-LIVE-01" && r[3] == "A" && r[6] == "mesure" &&
                      r[7].find("30") != std::string::npos && r[7].find("—") != std::string::npos;
        for (const char* source : {"TensorBridge::renderBatch", "valid", "Clock::known", "authorized", "Transport::playing",
                                   "localRun", "running", "sounding()", "playPattern", "pendingMemory()", "step",
                                   "generation", "batches", "epoch", "TensorBridge::output().gate", "resyncState"})
          if (r[5].find(source) == std::string::npos) tensorFrame = false;
      }
      badClass += (r[3] != "A" && r[3] != "B") ? 1 : 0;
      cdRows += cd.count(r[2]) ? 1 : 0;
      emptySrc += r[5].empty() || r[4].empty() ? 1 : 0;
      if (r[6] == "mesure" && r[0] != "TelemetryWatch.h")
        measNoTap += (r[5].find("final output") == std::string::npos && r[5].find("last block") == std::string::npos &&
                      r[5].find("network output") == std::string::npos)  // R2-K (M-K5) : troisième point de prélèvement, sortie du réseau
                         ? 1
                         : 0;
    }
    int orphanScan = 0, orphanInv = 0;
    std::string firstOrphan;
    for (const auto& x : scanned)
      if (!inv.count(x)) {
        ++orphanScan;
        if (firstOrphan.empty()) firstOrphan = "lecture sans inventaire " + x.first + ":" + x.second;
      }
    for (const auto& x : inv)
      if (!scanned.count(x)) {
        ++orphanInv;
        if (firstOrphan.empty()) firstOrphan = "inventaire sans lecture " + x.first + ":" + x.second;
      }
    const bool tensor = maskRows == 1 && scanned.count({"MainEditor.cpp", "tensorBipolarMask"}) == 1;
    const bool ok = legacy && a1 && a2 && tensor && tensorFrame && inspectorPlay && fields.size() == 57 && a3 && beforeS2 && reduction && scanned.size() == 109 && scanned.count({"Displays.inc","modulated"}) && scanned.count({"Displays.inc","effective"}) && scanned.count({"MatrixPage.cpp","noteHz"}) && filesWithReads == 19 &&
                    scanned.count({"Wavetable.inc", "observation"}) && scanned.count({"Displays.inc", "observation"}) &&
                    scanned.count({"Fm.inc", "fmScope"}) && scanned.count({"Fm.inc", "wtScope"}) &&
                    scanned.count({"Fm.inc", "engineRate"}) && scanned.count({"Fm.inc", "noteHz"}) &&
                    scanned.count({"Process.inc","observation"}) && !scanned.count({"Process.inc","noteHz"}) &&
                    scanned.count({"Cross.inc","observation"}) && scanned.count({"Cross.inc","noteHz"}) &&
                    scanned.count({"Displays.inc","netScopeWanted"}) && scanned.count({"Displays.inc","fmScope"}) &&
                    scanned.count({"Displays.inc","wtScope"}) && scanned.count({"Modulation.inc","observation"}) && scanned.count({"SoundDesignV2.cpp","lfoPhase"}) && scanned.count({"Modulation.inc","sources"}) && csv.size() == 110 && inv.size() == 109 && orphanScan == 0 && orphanInv == 0 && badClass == 0 && cdRows == 0 &&
                    emptySrc == 0 && measNoTap == 0 && forbidden == 0;
    if (!publish) return ok;
    TK_CHECK(ok);
    tk::result("TEL-INV", ok,
               "%d champs publies ; %d lectures relevees dans %d fichiers ; inventaire %d lignes ; orphelines : lecture %d, inventaire %d%s%s ; classe hors A/B %d ; "
               "donnees C/D %d ; source vide %d ; mesure sans point de prelevement %d ; acces C/D dans ui/ %d%s%s ; 89 lectures initiales intactes %d ; trame TENSOR %d",
               static_cast<int>(fields.size()), static_cast<int>(scanned.size()), filesWithReads, static_cast<int>(inv.size()), orphanScan, orphanInv,
               firstOrphan.empty() ? "" : " premiere ", firstOrphan.c_str(), badClass, cdRows, emptySrc, measNoTap, forbidden, firstForbidden.empty() ? "" : " premier ",
               firstForbidden.c_str(), legacy, tensorFrame);
    return ok;
  }
}

bool testTensorTelemetry() { return telemetryInventory(false); }

void testB206Telemetry() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-06 : integrite de la telemetrie]\n");
  telemetryInventory(true);

  // ================================================================ TEL-AVAIL (et CD-06 sans fréquence connue)
  bool availOk = false;
  {
    auto fx = std::make_unique<Fx>();
    auto& m = *fx->m;
    auto& t = fx->p.telemetry();
    m.setInspectorOpen(true);
    m.inspector().show(ParamId::OutGain);
    m.showSubContext(0, 0, 0);
    m.refreshLayout();
    for (int k = 0; k < 4; ++k) m.refreshNow();
    struct Phase {
      bool bar = false, peak = false, scope = false, spec = false, out = false, insp = false, cpu = false;
    };
    const auto noData = juce::String(kTelNoData);
    auto checkNa = [&](Phase& ph, bool neverPublished) {
      ph.bar = m.peakDisplay().data().value == noData && m.peakDisplay().data().unavailable.isNotEmpty() && m.peakDisplay().data().unit.isEmpty() && !m.peakDisplay().data().alert;
      ph.peak = fx->hud(sbd::r2::HudVariant::Meter, "PEAK") == nullptr;  // R2-J (INC-12, clause remplacée) : plus de lecture PEAK dans OUTPUT
      if (auto* sv = fx->scope()) {
        sv->setSpectrum(false);
        const auto a = sv->hudData();
        ph.scope = a.unavailable.startsWith(noData) && a.samples.empty();
        sv->setSpectrum(true);
        const auto b = sv->hudData();
        ph.spec = b.unavailable.startsWith(noData) && b.spectrumDb.empty();
        sv->setSpectrum(false);
      }
      const auto* o = fx->autonomyRow("Output");
      ph.out = o != nullptr && o->value.startsWith(noData);
      // jamais publié : ni « non modulé » ni crête ; publié puis arrêté : l'état Effective reste, la crête est NO DATA
      ph.insp = fx->inspectorText().contains(noData) && !fx->inspectorText().contains("dBFS") && (!neverPublished || !fx->inspectorText().contains("not modulated"));
    };
    auto checkLive = [&](Phase& ph) {
      const float pk = std::max(t.peakL.load(), t.peakR.load());
      // R2-I (INC-10, clause remplacée) : la barre affiche la valeur tenue du moment, jamais inférieure à la crête du
      // dernier bloc et égale à celle-ci après remise à zéro (auparavant : égale à la crête du dernier bloc)
      const float held = m.context().peakHold.value();
      const bool heldShown = m.peakDisplay().data().value == displayDbfs(held) && held >= toDb(pk) - 1.0e-3f;
      m.resetPeakHold();
      ph.bar = heldShown && m.peakDisplay().data().value == displayDbfs(toDb(pk)) && m.peakDisplay().data().unavailable.isEmpty() && m.peakDisplay().data().measure;
      ph.peak = fx->hud(sbd::r2::HudVariant::Meter, "PEAK") == nullptr;  // R2-J (INC-12, clause remplacée)
      if (auto* sv = fx->scope()) {
        sv->setSpectrum(false);
        const auto a = sv->hudData();
        ph.scope = a.unavailable.isEmpty() && a.samples.size() == 1024;
        sv->setSpectrum(true);
        const auto b = sv->hudData();
        ph.spec = b.unavailable.isEmpty() && b.spectrumDb.size() == 1024 && b.source.contains("12.0 kHz");
        sv->setSpectrum(false);
      }
      const auto* o = fx->autonomyRow("Output");
      ph.out = o != nullptr && (o->value == "SIGNAL" || o->value == "SILENCE");
      ph.insp = !fx->inspectorText().contains(noData) && fx->inspectorText().contains("dBFS (output)");
    };
    // preuves visuelles (jugement du propriétaire, TEL-05 SUBJ, CD-03 SUBJ) : SBD_B2_OUT/tel-*.png
    const auto capture = [&](const char* name) {
      const char* dir = std::getenv("SBD_B2_OUT");
      if (dir == nullptr || *dir == 0) return;
      const juce::File d(juce::String::fromUTF8(dir));
      d.createDirectory();
      const auto img = m.createComponentSnapshot(m.getLocalBounds(), true, 1.0f);
      juce::File f = d.getChildFile(name);
      f.deleteFile();
      juce::FileOutputStream os(f);
      juce::PNGImageFormat png;
      if (os.openedOk()) png.writeImageToStream(img, os);
    };
    Phase before, live, stale, back;
    checkNa(before, true);
    capture("tel-1-before-first-block.png");
    fx->audio(40);
    for (int k = 0; k < 4; ++k) {
      fx->audio(1);
      m.refreshNow();
    }
    checkLive(live);
    capture("tel-2-live.png");
    for (int k = 0; k < TelemetryWatch::kStalePolls + 2; ++k) m.refreshNow();
    checkNa(stale, false);
    capture("tel-3-processing-stopped.png");
    const bool staleReason = m.peakDisplay().getTooltip().contains(kTelStopped);
    fx->audio(1);
    for (int k = 0; k < 4; ++k) m.refreshNow();
    checkLive(back);
    // CPU (ENGINEERING > Diagnostics) : sans bloc, NO DATA ; avec bloc, mesure du dernier bloc
    m.showSubContext(2, 8, 0);
    m.refreshLayout();
    fx->audio(1);
    for (int k = 0; k < 2; ++k) m.refreshNow();
    const bool cpuLive = fx->diagCpu().contains("% of a block");  // R2-S : « % of a block (this computer) » (mot validé)
    for (int k = 0; k < TelemetryWatch::kStalePolls + 2; ++k) m.refreshNow();
    const bool cpuStale = fx->diagCpu().startsWith(noData);
    // processeur non préparé : fréquence inconnue, aucune bande inventée (CD-06), Fs « not prepared », rendu sans plantage
    bool fsUnknown = false, paintOk = false;
    {
      auto fu = std::make_unique<Fx>(false);
      fu->m->showSubContext(0, 0, 0);
      fu->m->refreshLayout();
      for (int k = 0; k < 2; ++k) fu->m->refreshNow();
      if (auto* sv = fu->scope()) {
        sv->setSpectrum(true);
        const auto d = sv->hudData();
        fsUnknown = d.decimatedRate == 0.0f && d.source.contains("unknown") && !d.source.contains("12.0") && d.unavailable.startsWith(noData);
        const auto img = sv->createComponentSnapshot(sv->getLocalBounds());
        paintOk = img.isValid();
        sv->setSpectrum(false);
      }
      fu->m->showSubContext(2, 8, 0);
      fu->m->refreshLayout();
      for (int k = 0; k < 2; ++k) fu->m->refreshNow();
      bool fsDiag = false;
      for (auto* h : fu->diagTables())
        for (const auto& r : h->data().rows)
          if (r.key.contains("Fs") || r.key == sbd::s7::diagKey("host / engine Fs")) fsDiag = r.value.contains("not prepared");
      fsUnknown = fsUnknown && fsDiag;
    }
    // invalidations : aucune invalidation périodique dans l'état NO DATA (seulement au changement d'état)
    int naRepaints = -1;
    {
      sbd::testsupport::TestHost host;
      host.setBounds(10, 10, 400, 300);
      host.setVisible(true);
      host.addToDesktop(0);
      if (auto* peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer())) {
        TelemetryWatch w;
        w.poll(t);  // anneau déjà écrit : en attente
        for (int k = 0; k < TelemetryWatch::kStalePolls + 1; ++k) w.poll(t);
        ScopeView sv(fx->p);
        sv.setWatch(&w);
        sv.setBounds(10, 10, 300, 100);
        host.addAndMakeVisible(sv);
        sv.refresh();  // passage à NO DATA : une invalidation
        const int r0 = peer->repaintCalls;
        for (int k = 0; k < 5; ++k) {
          w.poll(t);
          sv.refresh();
        }
        naRepaints = peer->repaintCalls - r0;
        host.removeChildComponent(&sv);
      }
      host.removeAllChildren();
      host.removeFromDesktop();
    }
    const auto all = [](const Phase& p) { return p.bar && p.peak && p.scope && p.spec && p.out && p.insp; };
    availOk = all(before) && all(live) && all(stale) && staleReason && all(back) && cpuLive && cpuStale && fsUnknown && paintOk && naRepaints == 0;
    TK_CHECK(availOk);
    tk::result("TEL-AVAIL", availOk,
               "[R2-J : PEAK = aucune lecture PEAK dans OUTPUT ; sortie lue dans DIAGNOSTICS] avant bloc (barre %d PEAK %d scope %d spectre %d sortie %d Inspector %d) ; bloc traite (%d %d %d %d %d %d) ; 1 s sans bloc (%d %d %d %d %d %d, motif %d) ; "
               "reprise (%d %d %d %d %d %d) ; CPU courant %d / indisponible %d ; Fs inconnue sans bande %d, rendu %d ; invalidations en NO DATA %d",
               before.bar, before.peak, before.scope, before.spec, before.out, before.insp, live.bar, live.peak, live.scope, live.spec, live.out, live.insp, stale.bar, stale.peak,
               stale.scope, stale.spec, stale.out, stale.insp, staleReason, back.bar, back.peak, back.scope, back.spec, back.out, back.insp, cpuLive, cpuStale, fsUnknown, paintOk,
               naRepaints);
  }

  // ================================================================ TEL-SRC (tous les contextes)
  {
    auto fx = std::make_unique<Fx>();
    auto& m = *fx->m;
    m.refreshLayout();
    int seen = 0, empty = 0;
    std::set<std::string> kinds;
    std::string firstEmpty;
    bool tapPeak = false, tapScope = false, tapSpec = false, tapBar = false, xySeen = false;
    const auto note = [&](const std::string& kind, const juce::String& src) {
      ++seen;
      kinds.insert(kind);
      if (src.trim().isEmpty()) {
        ++empty;
        if (firstEmpty.empty()) firstEmpty = kind;
      }
    };
    for (int s = 0; s < 3; ++s)
      for (int tb = 0; tb < m.numTabs(s); ++tb)
        for (int k = 0; k < std::max(1, m.numSubContexts(s, tb)); ++k) {
          m.showSubContext(s, tb, k);
          m.refreshLayout();
          fx->audio(1);
          for (int r = 0; r < 2; ++r) m.refreshNow();
          std::vector<juce::Component*> all;
          collectAll(m, all);
          for (auto* c : all) {
            if (!m.isVisibleInEditor(c)) continue;
            if (auto* h = dynamic_cast<HudDisplay*>(c)) {
              note(h->data().title == "PEAK" ? std::string("hud:peak") : std::string("hud:") + std::to_string(static_cast<int>(h->variant())), h->data().source);
              if (h->data().title == "PEAK") tapPeak = h->data().source.contains("final output");
            } else if (auto* sv = dynamic_cast<ScopeView*>(c)) {
              for (bool sp : {false, true}) {
                sv->setSpectrum(sp);
                const auto d = sv->hudData();
                note(sp ? "spectrum" : "scope", d.source);
                (sp ? tapSpec : tapScope) = d.source.contains("final output");
              }
              sv->setSpectrum(false);
            } else if (auto* xy = dynamic_cast<XYView*>(c)) {
              note("xy", xy->sourceText());
              xySeen = true;  // R2-J (INC-02) : l'afficheur XY est celui de la plaque WAVETABLE (plus de mode XY au MONITOR)
              xySeen = true;  // R2-J (INC-02) : l'afficheur XY est celui de la plaque WAVETABLE
            } else if (auto* xs = dynamic_cast<XyScope*>(c)) {  // R2-K : écran X-Y de la nouvelle PERFORMANCE
              note("xy", xs->sourceText());
              xySeen = true;
            } else if (auto* pr = dynamic_cast<PrismScreen*>(c)) {  // R2-K : écrans de la nouvelle PERFORMANCE (source non vide)
              note("prism", pr->sourceText());
            } else if (auto* fw = dynamic_cast<FmWaveScreen*>(c)) {
              note("fm wave", fw->sourceText());
            } else if (auto* cf = dynamic_cast<CrossFigure*>(c)) {
              note("cross figure", cf->sourceText());
            } else if (auto* nv = dynamic_cast<NetworkView*>(c)) {
              note("network", nv->sourceText());
            } else if (auto* od = dynamic_cast<OpticalDisplay*>(c)) {
              note("optical", od->tap());
            }
          }
        }
    tapBar = m.peakDisplay().getTooltip().contains("final output") && m.peakDisplay().data().source.isNotEmpty();
    // Remise en ordre, phase 3 (retrait partiel déclaré) : décision du propriétaire du 2026-12-13 à 14 h 23 (« A — Retirer
    // ces vérifications et faire lancer à leur place les tests du panneau FM (Recommandé) ») : la petite vue réseau FM
    // (NetworkView) n'est plus montrée depuis le panneau FM validé le 2026-12-07 ; sa présence n'est plus exigée. Si elle
    // apparaît, sa source reste vérifiée comme celle des autres afficheurs.
    const bool needKinds = kinds.count("scope") && kinds.count("spectrum") && kinds.count("optical") && xySeen &&
                           kinds.count("hud:peak") &&  // R2-J (INC-09) : plus d'afficheur Autonomy dans les vues (états dans DIAGNOSTICS)
                           kinds.count(std::string("hud:") + std::to_string(static_cast<int>(sbd::r2::HudVariant::Diagnostic)));
    // E3 : la vue TENSOR n'est pas encore dans la barre. Contrôler séparément
    // le trajet du lot réel jusqu'aux chiffres peints, sans étoffer le décompte historique.
    juce::TemporaryFile sandbox(".tensor-telemetry");
    const auto directory = sandbox.getFile();
    const char* tensorStage = "ouverture";
    const bool tapTensor = [&] {
      if (directory.createDirectory().failed()) return false;
      StoppedHead host;
      auto processor = std::make_unique<SubdestrucktProcessor>(directory.getChildFile("Presets").getFullPathName().toStdString());
      auto& p = *processor;
      p.setPlayHead(&host);
      p.parameters().param(idx(ParamId::TensorEnabled))->setValueNotifyingHost(1.0f);
      p.prepareToPlay(48000, 64);
      UiContext ctx{p, {}};
      auto view = std::make_unique<TensorView>(ctx);
      view->setSize(1440, view->minimumHeightFor(1440));
      view->setVisible(true);
      const auto poll = [&] {
        ctx.watch.poll(p.telemetry());
        view->tick();
      };
      const auto& d = view->readout();
      const auto dash = juce::String::fromUTF8("—");
      poll();
      if (d.live || d.running || d.play != dash || d.next != dash || d.origin != dash ||
          d.step != dash || d.gate != dash || d.status != dash) return false;

      tensorStage = "lot RUN et Gate avant clavier";
      tensor::Pattern pattern;
      pattern.length = 4;
      pattern.steps[0] = 128 + 54;
      pattern.articulation[0] = {112, 99, false, 100};
      if (!p.editTensor(p.beginTensorEdit(), pattern).changed()) return false;
      juce::AudioBuffer<float> audio(2, 64);
      juce::MidiBuffer midi;
      TensorFrame f;
      const auto block = [&] {
        audio.clear();
        p.processBlock(audio, midi);
        midi.clear();
        poll();
        return p.telemetry().tensor.read(f, 0) && f.valid && f.authorized && f.known && !f.hostPlaying &&
               f.generation == p.beginTensorEdit().revision() && f.localRun && f.running && f.sounding &&
               f.play == 0 && f.step == 0 && f.gate == 112.0 / 127.0 &&
               d.live && d.localRun && d.running && d.origin == "RUN" && d.play == "A1" && d.step == "01" && d.gate == "88%";
      };
      p.requestTensorRun();
      midi.addEvent(juce::MidiMessage::noteOn(1, 72, 0.25f), 1);  // niveau du clavier distinct de Gate
      if (!block() || f.next != -1 || f.resync != tensor::ResyncState::Idle || d.next != dash || d.status != "IDLE") return false;
      tensorStage = "lot NEXT et RESYNC";
      const auto batch = f.batch;
      if (!p.setTensorParameter(ParamId::TensorPattern, 5)) return false;
      p.requestTensorResync();
      if (!block() || f.batch != batch + 1 || f.next != 5 || f.resync != tensor::ResyncState::Pending ||
          d.next != "A6" || d.status != "PENDING") return false;
      tensorStage = "fraicheur a 29 lectures";
      for (int n = 1; n < 30; ++n) poll();
      if (!d.live || d.gate != "88%") return false;
      tensorStage = "peremption a 30 lectures";
      poll();
      return !d.live && !d.running && d.origin == dash && d.step == dash && d.gate == dash;
    }();
    directory.deleteRecursively();
    const bool ok = seen >= 85 && kinds.size() >= 10 && needKinds && empty == 0 && tapPeak && tapScope && tapSpec && tapBar && tapTensor;
    TK_CHECK(ok);
    tk::result("TEL-SRC", ok, "%d occurrences d'afficheurs (%d types) dans tous les contextes : source vide %d%s%s ; types requis presents %d ; point de prelevement : PEAK %d, "
                              "oscilloscope %d, spectre %d, barre %d ; TENSOR hors decompte (lot direct, Gate avant clavier, absence et peremption) %d%s%s",
               seen, static_cast<int>(kinds.size()), empty, firstEmpty.empty() ? "" : " premier ", firstEmpty.c_str(), needKinds,
               tapPeak, tapScope, tapSpec, tapBar, tapTensor, tapTensor ? "" : " echec ", tapTensor ? "" : tensorStage);
  }

  // ================================================================ TEL-STATES (TEL-05) et TEL-PEAK (CD-05)
  {
    auto fx = std::make_unique<Fx>();
    auto& m = *fx->m;
    auto& t = fx->p.telemetry();
    m.showSubContext(0, 0, 0);
    m.refreshLayout();
    fx->audio(20);
    const juce::String transportKey = nomenclatureText("perf.auth.transport", nomen::kOut, "Transport");
    const juce::String execKey = nomenclatureText("perf.auth.exec", nomen::kOut, juce::String::fromUTF8("Exécution"));
    const juce::String granted = nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("autorisée"));
    const juce::String diagGranted = nomenclatureText("state.authorized", nomen::kState, juce::String::fromUTF8("accordée"));
    int combos = 0, good = 0;
    std::string firstBad;
    for (int ts : {1, 2})
      for (bool auth : {true, false})
        for (float pk : {0.0f, 0.5f}) {
          fx->audio(1, false);
          t.transportState.store(ts);
          t.offline.store(false);
          t.autonomyAuthorized.store(auth);
          t.autonomyLatched.store(false);
          t.peakL.store(pk);
          t.peakR.store(pk);
          m.refreshNow();
          ++combos;
          const auto* tr = fx->autonomyRow(transportKey);
          const auto* ex = fx->autonomyRow(execKey);
          const auto* ou = fx->autonomyRow("Output");
          const bool rowsOk = tr != nullptr && ex != nullptr && ou != nullptr && tr != ex && ex != ou && tr != ou;
          // R2-J (clause remplacée) : ligne d'exécution = ligne « Authorization » de DIAGNOSTICS (accordée… / withdrawn…)
          const bool v = rowsOk && tr->value.startsWith(ts == 1 ? "STOPPED" : "PLAYING") && ex->value.startsWith(auth ? diagGranted : juce::String("withdrawn")) &&
                         ou->value == (pk > 0.0f ? "SIGNAL" : "SILENCE");
          good += v ? 1 : 0;
          if (!v && firstBad.empty())
            firstBad = "transport " + std::to_string(ts) + " auth " + std::to_string(auth) + " crete " + std::to_string(pk) + " -> " +
                       (tr ? tr->value.toStdString() : std::string("?")) + " | " + (ex ? ex->value.toStdString() : std::string("?")) + " | " +
                       (ou ? ou->value.toStdString() : std::string("?"));
        }
    // scénario réel : hôte arrêté (playhead), note jouée : transport STOPPED et sortie SIGNAL
    StoppedHead head;
    fx->p.setPlayHead(&head);
    fx->audio(30);
    m.refreshNow();
    const auto* tr = fx->autonomyRow(transportKey);
    const auto* ou = fx->autonomyRow("Output");
    const bool realStopSignal = tr != nullptr && ou != nullptr && t.transportState.load() == 1 && tr->value.startsWith("STOPPED") && ou->value == "SIGNAL" &&
                                std::max(t.peakL.load(), t.peakR.load()) > 1e-6f;
    fx->p.setPlayHead(nullptr);
    const bool ok = combos == 8 && good == 8 && realStopSignal;
    TK_CHECK(ok);
    tk::result("TEL-STATES", ok, "Transport, Execution et Output sur trois lignes : %d / %d combinaisons conformes%s%s ; hote arrete + note : transport STOPPED et sortie SIGNAL %d",
               good, combos, firstBad.empty() ? "" : " premiere ecart ", firstBad.c_str(), realStopSignal);

    // ---- TEL-PEAK : rouge seulement au-delà de 0 dBFS ; ELP sans effet sur la couleur ; maintien côté interface
    auto setPeak = [&](float v, std::uint32_t elp) {
      fx->audio(1, false);
      t.peakL.store(v);
      t.peakR.store(v);
      t.elpHits.store(elp);
      m.refreshNow();
    };
    // R2-J (INC-12, clause remplacée) : plus de lecture PEAK dans OUTPUT ; les clauses portent sur la barre du haut, seule
    // lecture de crête de PERFORMANCE (valeur tenue : contexte de l'éditeur)
    const bool noOutputPeak = fx->hud(sbd::r2::HudVariant::Meter, "PEAK") == nullptr;
    const auto barRed = [&] { return m.peakDisplay().data().alert; };  // C-04 : afficheur HUD compact (rouge = alert)
    m.resetPeakHold();  // R2-I (INC-10) : aucune crête tenue des phases précédentes
    setPeak(0.5f, 3);  // −6 dBFS, ELP 3
    // C-04 : le compteur ELP est dans l'infobulle de la crête et précède le message d'état de la barre
    const bool below = !barRed() && m.peakDisplay().getTooltip().contains("ELP 3") && m.statusLabel().getText().startsWith("ELP 3") && noOutputPeak;
    setPeak(1.5f, 3);  // +3,5 dBFS
    const bool above = barRed();
    setPeak(0.1f, 3);  // −20 dBFS, maintien de la crête précédente (1,5 s)
    // R2-I (INC-10, clause remplacée, docs/ARCH-UI-04-R2/I-CORRECTIONS/README.md) : la barre du haut tient elle aussi
    // +3,5 dBFS en rouge (auparavant : lecture du dernier bloc, « barre non rouge ») ; après remise à zéro du maintien,
    // elle revient à la crête courante, non rouge
    const bool hold = m.context().peakHold.held[0] >= toDb(1.5f) - 0.05f && barRed() && m.peakDisplay().data().value == displayDbfs(toDb(1.5f));
    m.resetPeakHold();
    setPeak(0.1f, 3);
    const bool back = !barRed() && m.peakDisplay().data().value == displayDbfs(toDb(0.1f));
    const bool pOk = below && above && hold && back;
    TK_CHECK(pOk);
    tk::result("TEL-PEAK", pOk, "[R2-J : plus de lecture PEAK dans OUTPUT, barre seule] crete -6 dBFS avec ELP 3 : barre non rouge %d ; +3.5 dBFS : rouges %d ; maintien interface (crete -20, maintien +3.5), barre tenue en rouge %d ; apres remise a "
                                "zero, barre a la crete courante, non rouge %d",
               below, above, hold, back);
  }

  // ================================================================ TEL-CD
  {
    // CD-03 : aucune primitive de trame, balayage, grain ou rémanence dans les peintres (code, commentaires exclus)
    int crt = 0;
    for (const char* f : {"ui/r2/R2Hud.cpp", "ui/r2/R2Painters.cpp", "ui/r2/R2Style.cpp", "ui/Monitors.cpp", "ui/CurveEditors.cpp", "ui/PerfScreens.cpp"}) {
      const std::string s = stripComments(repoText(f));
      std::string low(s);
      std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
      for (const char* w : {"random", "scanline", "noise", "grain", "phosphor", "persist", "afterglow", "flicker"}) crt += low.find(w) != std::string::npos ? 1 : 0;
    }
    // CD-04 : Core STATIC PREVIEW ; aucune donnée B approximative (aucune mention ESTIMATE requise en B2)
    bool coreStatic = nomenclatureText("perf.core.status", nomen::kOut,
                                             juce::String::fromUTF8("RENDU STATIQUE PROVISOIRE · illustratif · moteur 3D : ARCH-UI-05"))
                                .contains("STATIC PREVIEW");
    int estimateRows = 0;
    {
      const auto csv = readSemi(kInv);
      for (size_t i = 1; i < csv.size(); ++i)
        if (csv[i].size() > 2 && csv[i][2] == "T-23") ++estimateRows;
    }
    auto fx = std::make_unique<Fx>();
    auto& m = *fx->m;
    bool coreTip = false;
    m.showSubContext(0, 0, 0);
    m.refreshLayout();
    for (auto* c : findAll<juce::Component>(m))
      if (auto* tc = dynamic_cast<juce::SettableTooltipClient*>(c))
        if (tc->getTooltip().startsWith("SYMBIOTIC CORE")) coreTip = tc->getTooltip().contains("illustrative");
    // R2-K (K-7, clause CD-04 remplacée et déclarée) : la nouvelle PERFORMANCE n'a plus de rendu statique illustratif ; son
    // SYMBIOTIC CORE montre des signaux mesurés, ce que son pied et son infobulle disent, sans le mot « illustrative »
    bool newCore = false;
    for (auto* cf : findAll<CrossFigure>(m)) {
      newCore = true;
      coreStatic = cf->sourceText().startsWith("measured") && !cf->getTooltip().containsIgnoreCase("illustrative") && cf->getTooltip().contains("measured");
      coreTip = coreStatic;
    }
    (void)newCore;
    // CD-06 : INDICATIVE et bande (processeur préparé à 48 kHz : 20 Hz – 12,0 kHz)
    fx->audio(4);
    for (int k = 0; k < 2; ++k) m.refreshNow();
    bool cd06 = false;
    if (auto* sv = fx->scope()) {
      sv->setSpectrum(true);
      const auto d = sv->hudData();
      cd06 = d.source.contains("20 Hz") && d.source.contains("12.0 kHz") && sv->getTooltip().contains("INDICATIVE");
      sv->setSpectrum(false);
    }
    // CD-07 : aucun curseur ni niveau d'étape d'enveloppe (aucune lecture de l'enveloppe, envLevel jamais renseigné)
    // R2-G (G-03b, déclaré dans le README du lot) : le niveau de l'enveloppe AMP (T-06, classe A, publié) est lu par le seul
    // lecteur du SIGNAL FLOW (FlowReader.cpp, inventorié T-06 « gain de l'enveloppe, pas niveau du signal ») : forme du flux
    // enregistrée en G-02 avant mesure et validée par le propriétaire ; aucune étape n'y est montrée. Toute autre lecture de
    // l'enveloppe dans ui/ reste comptée, et envLevel (niveau de l'afficheur d'enveloppe) ne doit jamais être renseigné.
    int envUse = 0;
    auto files = uiFiles();
    for (const auto& file : juce::File::getCurrentWorkingDirectory().getChildFile("ui/u1").findChildFiles(juce::File::findFiles, true, "*.inc"))
      files.push_back(file);
    for (const auto& f : files) {
      const auto name = f.getFileName().toStdString();
      if (name.rfind("DiagnosticEditor", 0) == 0 || name.rfind("R2Hud", 0) == 0) continue;
      const std::string s = stripComments(fileText(f));
      const bool flowReader = name == "FlowReader.cpp";
      envUse += (s.find("envLevel") != std::string::npos || (!flowReader && std::regex_search(s, std::regex("\\b(t|tel)\\.envelope\\b")))) ? 1 : 0;
    }
    // CD-08 : provenance et distinction des domaines sur la chaîne réellement visible.
    sbd::testsupport::TestHost host;
    host.setBounds(m.getBounds());
    host.setVisible(true);
    host.addToDesktop(0);
    host.addAndMakeVisible(m);
    const auto setP = [&](ParamId id, float v) {
      auto* q = fx->p.parameters().param(idx(id));
      q->setValueNotifyingHost(q->convertTo0to1(v));
    };
    const auto readOrder = [&](int a, int b, int order) {
      setP(ParamId::WtZAType, float(a));
      setP(ParamId::WtZBType, float(b));
      setP(ParamId::WtZOrder, float(order));
      m.showSubContext(1, 0, 1);
      m.refreshLayout();
      for (int k = 0; k < 2; ++k) m.refreshNow();
      for (auto* od : findAll<OpticalDisplay>(m))
        if (od->isShowing() && od->getComponentID() == "u1.wavetable") return od->getDescription();
      return juce::String();
    };
    const juce::String stages = "START / SPECTRAL / PHASE / READ / SHAPE. ";
    const auto fixed = stages + "A and B act at different stages: the order is fixed, ORDER has no effect.";
    const bool cross = readOrder(1, 2, 0) == fixed && readOrder(1, 2, 1) == fixed;
    const bool same = readOrder(2, 3, 0) == stages + "In this stage, A comes before B." &&
                      readOrder(2, 3, 1) == stages + "In this stage, B comes before A.";
    const auto warning = juce::String::fromUTF8("  Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated).");
    const bool spectral = readOrder(4, 2, 0) == fixed + warning && readOrder(2, 4, 0) == fixed + warning &&
                          readOrder(1, 2, 0) == fixed;
    bool srcZ = false;
    for (auto* od : findAll<OpticalDisplay>(m))
      if (od->isShowing() && od->getComponentID() == "u1.wavetable")
        srcZ = od->tap().contains("computed from parameters") && !od->tap().contains("0.3.3");
    host.removeChildComponent(&m);
    host.removeFromDesktop();
    const bool ok = crt == 0 && coreStatic && coreTip && estimateRows == 0 && cd06 && envUse == 0 && cross && same && srcZ && spectral;
    TK_CHECK(ok);
    tk::result("TEL-CD", ok,
               "CD-03 primitives CRT dans les peintres %d ; CD-04 Core STATIC PREVIEW %d (infobulle illustrative %d), donnees ESTIMATE %d ; CD-06 INDICATIVE et bande %d ; "
               "CD-07 lectures d'etape ou de niveau d'enveloppe %d ; CD-08 ordre fixe %d, meme domaine dans les deux sens %d, source de l'ordre Z (parametres) %d, SPECTRAL %d",
               crt, coreStatic, coreTip, estimateRows, cd06, envUse, cross, same, srcZ, spectral);
  }
}
