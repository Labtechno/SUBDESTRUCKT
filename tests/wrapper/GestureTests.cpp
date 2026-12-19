// SUBDESTRUCKT — ARCH-UI-04-R2-B2-01 : reproduction des défauts de geste PB-01 / PB-02 (OD-10) et contrôle de prise en main
// des PLASMA (DB2-02), exécutés par subdestruckt_wrapper_tests. Tests PERMANENTS (CE-B2-01) : ils ne sont jamais retirés ;
// après une correction autorisée, l'assertion du scénario devient le critère BE (docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION).
//
// Méthode (enregistrée avant mesure, B2-TEST-PLAN.md §2-3 ; banc précisé dans PB/README.md) :
//  - l'éditeur réel est placé dans un composant hôte de test, posé sur le bureau avec un PAIR DE TEST (TestPeer) qui remplace
//    seulement la couche fenêtre de l'OS (empilement des fenêtres, rendu à l'écran). Les événements souris sont injectés par
//    ComponentPeer::handleMouseEvent / handleMouseWheel : tout le dispatch est celui de JUCE 9.0.6 (MouseInputSource :
//    comptage des clics, ordre mouseDown / mouseUp / mouseDoubleClick, ciblage, contrôles modaux) ;
//  - un AudioProcessorListener compte, par paramètre, les begin/end de geste, la profondeur courante et maximale, et les
//    écritures hors geste ; un MouseListener journalise l'ordre des événements effectivement reçus par le composant ;
//  - les transactions Undo sont comptées par l'API publique (undo() jusqu'à épuisement), sur un processeur neuf ; les valeurs
//    de départ sont posées par l'hôte (setValueNotifyingHost, hors geste : aucune transaction Undo) ;
//  - aucun scénario ne vaut sans preuve que l'action a atteint le composant (événements « ui » au journal) : sinon BLOCKED.
// Statuts : REPRODUIT, NON REPRODUIT, BLOCKED (jamais un PASS sur lecture statique). Critère de chaque RESULT :
//  le scénario est exécuté par le dispatch JUCE réel sans plantage et ses observations sont consignées ; pour les scénarios où
//  0.4.1 doit déjà satisfaire BE-01..BE-05, l'assertion BE est exigée (non-régression).
// Journaux : si la variable d'environnement SBD_B2_OUT désigne un dossier, pb-events.csv, pb-summary.csv et pb-platform.txt
// y sont écrits.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "support/HeadlessPeer.h"
#include "plugin/PluginProcessor.h"
#include "ui/CurveEditors.h"
#include "ui/ModEditors.h"
#include "ui/MainEditor.h"
#include "ui/TensorView.h"
#include "ui/MicroChoice.h"
#include "SoundTabs.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

// ---------------------------------------------------------------- journal commun
struct Journal {
  std::vector<std::string> events;   // scenario;seq;source;event;param;value;depth
  std::vector<std::string> summary;  // une ligne par scénario
  std::string scenario;
  int seq = 0;
  void add(const std::string& src, const std::string& ev, const std::string& param, double value, int depth) {
    char b[512];
    std::snprintf(b, sizeof b, "%s;%d;%s;%s;%s;%.6f;%d", scenario.c_str(), ++seq, src.c_str(), ev.c_str(), param.c_str(), value, depth);
    events.push_back(b);
  }
  int uiEvents(const std::string& scen) const {
    int n = 0;
    for (auto& e : events)
      if (e.rfind(scen + ";", 0) == 0 && e.find(";ui;") != std::string::npos) ++n;
    return n;
  }
} gJournal;

using sbd::testsupport::TestHost;  // pair de test commun : tests/support/HeadlessPeer.h

// ---------------------------------------------------------------- sonde de geste (thread message)
struct Probe : juce::AudioProcessorListener {
  juce::AudioProcessor& p;
  std::map<int, int> depth, maxDepth, begins, ends, writes, outside;
  bool userPhase = true;  // les écritures hors geste ne comptent que pendant les actions utilisateur simulées
  explicit Probe(juce::AudioProcessor& proc) : p(proc) { p.addListener(this); }
  ~Probe() override { p.removeListener(this); }
  std::string id(int i) const {
    if (auto* w = dynamic_cast<juce::AudioProcessorParameterWithID*>(p.getParameters()[i])) return w->paramID.toStdString();
    return std::to_string(i);
  }
  void audioProcessorParameterChanged(juce::AudioProcessor*, int i, float v) override {
    ++writes[i];
    if (depth[i] == 0 && userPhase) ++outside[i];
    gJournal.add("host", "write", id(i), v, depth[i]);
  }
  void audioProcessorChanged(juce::AudioProcessor*, const ChangeDetails&) override {}
  void audioProcessorParameterChangeGestureBegin(juce::AudioProcessor*, int i) override {
    ++begins[i];
    maxDepth[i] = std::max(maxDepth[i], ++depth[i]);
    gJournal.add("host", "begin", id(i), 0.0, depth[i]);
  }
  void audioProcessorParameterChangeGestureEnd(juce::AudioProcessor*, int i) override {
    ++ends[i];
    --depth[i];
    gJournal.add("host", "end", id(i), 0.0, depth[i]);
  }
  int maxD() const {
    int m = 0;
    for (auto& kv : maxDepth) m = std::max(m, kv.second);
    return m;
  }
  int open() const {  // gestes résiduels (begin non refermés), tous paramètres
    int n = 0;
    for (auto& kv : begins) n += std::max(0, kv.second - (ends.count(kv.first) ? ends.at(kv.first) : 0));
    return n;
  }
  static int total(const std::map<int, int>& m) {
    int n = 0;
    for (auto& kv : m) n += kv.second;
    return n;
  }
};

// ---------------------------------------------------------------- journal des événements reçus par un composant
struct UiLog : juce::MouseListener {
  std::string name;
  explicit UiLog(std::string n) : name(std::move(n)) {}
  void mouseDown(const juce::MouseEvent& e) override { gJournal.add("ui", "mouseDown clicks=" + std::to_string(e.getNumberOfClicks()), name, 0.0, 0); }
  void mouseUp(const juce::MouseEvent& e) override { gJournal.add("ui", "mouseUp clicks=" + std::to_string(e.getNumberOfClicks()), name, 0.0, 0); }
  void mouseDoubleClick(const juce::MouseEvent&) override { gJournal.add("ui", "mouseDoubleClick", name, 0.0, 0); }
  void mouseDrag(const juce::MouseEvent&) override { gJournal.add("ui", "mouseDrag", name, 0.0, 0); }
  void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override { gJournal.add("ui", "mouseWheelMove", name, 0.0, 0); }
};

// ---------------------------------------------------------------- éditeur réel dans un hôte de test + injection
struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<TestHost> host = std::make_unique<TestHost>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  juce::ComponentPeer* peer = nullptr;
  juce::int64 t = 0;
  bool bankSet = false;  // phase 3 : table Harmonic posée à la préparation (transaction Undo « banque », hors mesure)
  explicit Rig(int x = 40, int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    // Remise en ordre, phase 3 (adaptation declaree, decision du proprietaire du 2026-12-08 : « Tous les potards off doivent
    // etre dans cette position avec impossibilite de tourner le potard ») : avec la table Saw par defaut, WT X et WT Y sont
    // OFF donc verrouilles ; les reproductions (PB-01, RS-01) et l'edition de controle (undoAfterReopen) visent WT X. Elles
    // se font sur une table dont les axes X et Y sont disponibles (Harmonic), comme les bancs R2-O. Criteres inchanges.
    bankSet = p->setBank("factory:harmonic");
    TK_CHECK(bankSet);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(x, 40, w, h);
    m->setBounds(0, 0, w, h);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
    peer = host->getPeer();
    t = juce::Time::currentTimeMillis();
  }
  ~Rig() {
    destroyEditor();
    host->removeFromDesktop();
  }
  // R2-J : sujets PLASMA posés par le test dans l'éditeur réel (voir plasmaSubject) ; détruits avant l'éditeur
  std::vector<std::unique_ptr<ContinuousControl>> subjects;
  void destroyEditor() {
    subjects.clear();
    if (ed) {
      p->editorBeingDeleted(ed.get());  // protocole de l'hôte (wrapper VST3)
      ed.reset();
      m = nullptr;
    }
  }
  bool ok() const { return m != nullptr && peer != nullptr; }
  juce::Point<float> toPeer(juce::Component& c, juce::Point<float> local) const { return peer->globalToLocal(c.localPointToGlobal(local)); }
  void at(juce::Point<float> peerPos, juce::ModifierKeys mods, int dtMs = 40) {
    t += dtMs;
    // touches clavier : JUCE les lit dans ModifierKeys::currentModifiers (tenu à jour par les pairs natifs depuis le clavier
    // de l'OS) et ne garde que les boutons dans l'événement souris injecté (MouseInputSource::handleEvent)
    juce::ModifierKeys::currentModifiers = mods.withoutMouseButtons();
    peer->handleMouseEvent(juce::MouseInputSource::InputSourceType::mouse, peerPos, mods, juce::MouseInputSource::defaultPressure,
                           juce::MouseInputSource::defaultOrientation, t);
  }
  void mouse(juce::Component& c, juce::Point<float> local, juce::ModifierKeys mods, int dtMs = 40) { at(toPeer(c, local), mods, dtMs); }
  void move(juce::Component& c, juce::Point<float> l) { mouse(c, l, juce::ModifierKeys()); }
  void down(juce::Component& c, juce::Point<float> l, int extra = 0) { mouse(c, l, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | extra)); }
  void drag(juce::Component& c, juce::Point<float> l, int extra = 0) { down(c, l, extra); }
  void up(juce::Component& c, juce::Point<float> l, int extra = 0) { mouse(c, l, juce::ModifierKeys(extra)); }
  void wheel(juce::Component& c, juce::Point<float> l, float dy) {
    t += 20;
    juce::MouseWheelDetails w{};
    w.deltaY = dy;
    peer->handleMouseWheel(juce::MouseInputSource::InputSourceType::mouse, toPeer(c, l), t, w);
  }
  void pause() { t += 800; }  // au-delà du délai de double-clic : aucun regroupement avec l'action suivante
  // dispatch JUCE réel d'un double-clic : down, up, down (2 clics), up -> mouseDoubleClick émis dans internalMouseUp
  void doubleClick(juce::Component& c, juce::Point<float> l) {
    move(c, l);
    down(c, l);
    up(c, l);
    down(c, l);
    up(c, l);
  }
  float base(ParamId id) const { return p->parameters().base(idx(id)); }
  void hostSet(ParamId id, float plain) {  // valeur de départ posée par l'hôte (aucune transaction Undo)
    if (auto* rp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) rp->setValueNotifyingHost(rp->convertTo0to1(plain));
    if (m != nullptr) m->refreshNow();
  }
  int countUndo() {  // transactions Undo produites depuis la création (phase 3 : la préparation de la table n'en fait pas partie)
    int n = 0;
    while (n < 400 && !(bankSet && p->undoLabel() == "banque") && p->undo()) ++n;
    return n;
  }
};

void collect(juce::Component& c, std::vector<juce::Component*>& out) {
  for (auto* ch : c.getChildren()) {
    out.push_back(ch);
    collect(*ch, out);
  }
}

ContinuousControl* findControl(MainEditor& m, ParamId id) {
  for (auto* b : m.visibleControls())
    if (b->boundId() == id)
      if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent())) return cc;
  return nullptr;
}

// R2-J (mise en place déclarée, docs/ARCH-UI-04-R2/J-PERFORMANCE) : depuis la nouvelle PERFORMANCE, OUT GAIN et BALANCE
// sont des NEXUS S ; la glissière verticale (PLASMA V) et la glissière horizontale (PLASMA H) n'ont plus d'occurrence
// pour ces paramètres dans l'éditeur. Les tests permanents du composant PLASMA (DB2-08, DB2-09, EC-19) gardent leur
// sujet : une commande de production réelle, liée au même paramètre du même processeur, posée par le test dans la vue
// réelle (donc sous le zoom de l'éditeur), aux dimensions qu'elle avait dans PERFORMANCE. Critères inchangés.
ContinuousControl* findPlasma(MainEditor& m, ParamId id);
ContinuousControl* plasmaSubject(Rig& r, ParamId id) {
  if (auto* c = findPlasma(*r.m, id)) return c;
  if (id != ParamId::OutGain && id != ParamId::PerfBalance) return nullptr;
  auto* view = r.m->currentView();
  if (view == nullptr) return nullptr;
  const bool horizontal = id == ParamId::PerfBalance;
  auto c = std::make_unique<ContinuousControl>(r.m->context(), id, horizontal ? Form::LinearH : Form::LinearV, Density::S);
  c->setCaption(horizontal ? juce::String::fromUTF8("WT ‹ › FM") : juce::String("Output Gain"));
  view->addAndMakeVisible(*c);
  c->setBounds(horizontal ? juce::Rectangle<int>(330, 60, 356, 48) : juce::Rectangle<int>(340, 60, 96, 150));
  c->toFront(false);
  r.subjects.push_back(std::move(c));
  return r.subjects.back().get();
}

template <class T>
T* findShowing(juce::Component& root) {
  std::vector<juce::Component*> all;
  collect(root, all);
  for (auto* c : all)
    if (auto* x = dynamic_cast<T*>(c))
      if (c->isShowing()) return x;
  return nullptr;
}

// R2-M : éditeur d'enveloppe de la vue montée (ancien SOUND DESIGN : EnvelopeEditor ; nouveau : TimeEnvelopeEditor, en vrai
// temps, mêmes poignées 0 à 3 et 5 et mêmes règles de fermeture des gestes)
struct EnvAny {
  juce::Component* c = nullptr;
  EnvelopeEditor* a = nullptr;
  TimeEnvelopeEditor* b = nullptr;
  juce::Point<float> handlePosition(int h) const { return a != nullptr ? a->handlePosition(h) : b->handlePosition(h); }
  bool inGesture() const { return a != nullptr ? a->inGesture() : b->inGesture(); }
  void setEnvelope(int k) {
    if (a != nullptr) a->setEnvelope(k);
    else b->setEnvelope(k);
  }
};
EnvAny findEnvelope(juce::Component& root) {
  EnvAny e;
  if ((e.a = findShowing<EnvelopeEditor>(root)) != nullptr) e.c = e.a;
  else if ((e.b = findShowing<TimeEnvelopeEditor>(root)) != nullptr) e.c = e.b;
  return e;
}

juce::Point<float> centre(juce::Component& c) { return {c.getWidth() * 0.5f, c.getHeight() * 0.5f}; }

// Remise en ordre, phase 3 (adaptation declaree) : decision du proprietaire du 2026-12-07, « je ne veux de zoom auto je
// prefere controler le zoom manuellement pour chaque enveloppe » puis « je valide » (zoom manuel par enveloppe, « Tout
// voir » ponctuel). La fenetre de temps n'est plus cadree automatiquement : un banc qui saisit les poignees d'une
// enveloppe longue appuie d'abord sur « Tout voir », comme l'utilisateur. Rend vrai si le bouton a ete trouve.
bool fitWholeEnvelope(juce::Component& env) {
  juce::Button* fit = nullptr;
  std::function<void(juce::Component&)> find = [&](juce::Component& c) {
    if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && b->getButtonText() == (dynamic_cast<TimeEnvelopeEditor*>(&env) ? juce::String("SHOW ALL") : juce::String::fromUTF8("Tout voir"))) fit = b;
    for (auto* ch : c.getChildren()) find(*ch);
  };
  find(env);
  if (fit == nullptr || !fit->onClick) return false;
  fit->onClick();
  return true;
}

// Conséquence d'un geste resté ouvert : après destruction de l'éditeur, un nouvel éditeur effectue UNE édition complète de
// wt.x ; renvoie le nombre de transactions Undo produites par cette seule édition (1 attendu sans défaut).
int undoAfterReopen(SubdestrucktProcessor& p) {
  int before = 0;
  {
    std::unique_ptr<juce::AudioProcessorEditor> e2(p.createEditorIfNeeded());
    auto* m2 = dynamic_cast<MainEditor*>(e2.get());
    if (m2 == nullptr) return -1;
    m2->setSize(1440, 900);
    m2->showSpace(0);
    m2->refreshLayout();
    ContinuousControl* c = nullptr;
    for (auto* b : m2->visibleControls())
      if (b->boundId() == ParamId::WtX) c = dynamic_cast<ContinuousControl*>(&b->asComponent());
    if (c == nullptr) {
      p.editorBeingDeleted(e2.get());
      return -1;
    }
    while (before < 400 && p.undo()) ++before;  // historique vidé jusqu'à l'origine
    for (int k = 0; k < before; ++k) p.redo();
    c->userSet(c->shownBase() > 0.5f ? 0.2f : 0.9f);
    p.editorBeingDeleted(e2.get());
  }
  int after = 0;
  while (after < 400 && p.undo()) ++after;
  return after - before;
}

void summarize(const std::string& id, const Probe* pr, const std::string& status, const std::string& detail, int undo, double value, double expected) {
  char b[1400];
  std::snprintf(b, sizeof b, "%s;%s;%d;%d;%d;%d;%d;%d;%.6f;%.6f;%s", id.c_str(), status.c_str(), pr ? Probe::total(pr->begins) : -1,
                pr ? Probe::total(pr->ends) : -1, pr ? pr->maxD() : -1, pr ? pr->open() : -1, pr ? Probe::total(pr->outside) : -1, undo, value,
                expected, detail.c_str());
  gJournal.summary.push_back(b);
}

void blocked(const char* id, const std::string& why) {
  summarize(id, nullptr, "BLOCKED", why, -1, 0, 0);
  tk::result(id, false, "[REPRODUCTION] BLOCKED : %s", why.c_str());
}

bool near(double a, double b, double span) { return std::abs(a - b) <= 1e-4 * std::max(1.0, span); }

// ---------------------------------------------------------------- PB-01 : double-clic hors zone de valeur
// PB-01a NEXUS rotatif wt.x ; PB-01b PLASMA vertical out.gain. Départ hors défaut (sinon le retour au défaut ne fait rien).
// valeurs écrites pour un paramètre pendant un scénario (journal de la sonde)
std::vector<double> writesOf(const std::string& scen, const std::string& param) {
  std::vector<double> v;
  for (auto& e : gJournal.events)
    if (e.rfind(scen + ";", 0) == 0 && e.find(";host;write;" + param + ";") != std::string::npos) {
      // scenario;seq;host;write;param;value;depth : 6e champ
      size_t pos = 0;
      for (int k = 0; k < 5; ++k) pos = e.find(';', pos) + 1;
      v.push_back(std::atof(e.substr(pos, e.find(';', pos) - pos).c_str()));
    }
  return v;
}

void runDoubleClick(const char* id, ParamId pid, float start) {
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, pid);
  if (c == nullptr) return blocked(id, std::string("commande introuvable : ") + paramSpec(pid).stableId);
  r.hostSet(pid, start);
  UiLog log(paramSpec(pid).stableId);
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  r.doubleClick(*c, centre(*c));
  c->removeMouseListener(&log);
  pr.userPhase = false;
  const auto& s = paramSpec(pid);
  const double v = r.base(pid);
  const bool atDefault = near(v, s.defaultValue, s.maxValue - s.minValue);
  const int ui = gJournal.uiEvents(id), maxd = pr.maxD(), open = pr.open();
  const auto w = writesOf(id, s.stableId);  // écritures de la phase utilisateur (avant les Undo du comptage)
  // forme lue AVANT la destruction de l'éditeur : le composant appartient à l'éditeur (correctif : lecture après
  // destruction, comportement indéfini, échec intermittent de PB-01a au run macOS 14)
  const bool rotary = c->form() == Form::Rotary;
  r.destroyEditor();
  c = nullptr;
  const int undo = r.countUndo();
  if (ui == 0) return blocked(id, "aucun evenement recu par le composant");
  const bool nested = maxd > 1;
  const std::string status = nested || open > 0 ? "REPRODUIT" : "NON REPRODUIT";
  const std::string detail = std::string("double-clic dispatche par JUCE ; ") + std::to_string(ui) + " evenements ui ; valeur finale " +
                             (atDefault ? "= defaut" : "!= defaut");
  summarize(id, &pr, status, detail, undo, v, s.defaultValue);
  const bool be = !nested && open == 0 && Probe::total(pr.outside) == 0 && Probe::total(pr.begins) == Probe::total(pr.ends);
  if (rotary) {  // NEXUS : double-clic = défaut (contrat inchangé)
    tk::result(id, be && atDefault,
               "[PERMANENT, dispatch JUCE reel] %s ; double-clic hors valeur sur %s (depart %.3f) : %d evenements ui, begin %d / end %d, "
               "profondeur max %d, residuel %d, hors geste %d, transactions Undo %d, valeur finale = defaut : %d",
               status.c_str(), s.stableId, start, ui, Probe::total(pr.begins), Probe::total(pr.ends), maxd, open, Probe::total(pr.outside), undo,
               atDefault);
    return;
  }
  // PLASMA, DB2-09 (B) : scénario historique conservé, assertion corrigée : position absolue au premier clic, aucun retour
  // au défaut, aucune valeur intermédiaire, une seule écriture, une seule transaction Undo (preuve avant : PB/*/pb-summary.csv)
  bool defWritten = false;
  for (double x : w) defWritten = defWritten || near(x * (s.maxValue - s.minValue) + s.minValue, s.defaultValue, s.maxValue - s.minValue);
  const bool ok = be && !atDefault && w.size() == 1 && !defWritten && undo == 1;
  tk::result(id, ok,
             "[PERMANENT DB2-09, dispatch JUCE reel] %s ; double-clic dans le canal de %s (depart %.3f) : %d evenements ui, begin %d / end %d, "
             "profondeur max %d, residuel %d, hors geste %d, ecritures %zu, defaut ecrit %d, transactions Undo %d (attendu : 1 ecriture, 0, 1)",
             status.c_str(), s.stableId, start, ui, Probe::total(pr.begins), Probe::total(pr.ends), maxd, open, Probe::total(pr.outside), w.size(),
             defWritten, undo);
}

// Séquence HYPOTHÉTIQUE de l'audit statique H-04 (down, up, down, mouseDoubleClick, up) par appel direct des gestionnaires :
// documente ce que donnerait cet ordre. Ce n'est PAS une reproduction : JUCE 9.0.6 n'émet pas cet ordre. Information seule.
void hypotheticalH04() {
  gJournal.scenario = "H04-HYPOTHESE";
  Rig r;
  if (!r.ok()) return;
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, ParamId::WtX);
  if (c == nullptr) return;
  r.hostSet(ParamId::WtX, 0.8f);
  Probe pr(*r.p);
  auto src = juce::Desktop::getInstance().getMainMouseSource();
  const auto pt = centre(*c);
  const auto now = juce::Time::getCurrentTime();
  auto ev = [&](int clicks, juce::ModifierKeys mods) {
    return juce::MouseEvent(src, pt, mods, juce::MouseInputSource::defaultPressure, juce::MouseInputSource::defaultOrientation,
                            juce::MouseInputSource::defaultRotation, juce::MouseInputSource::defaultTiltX, juce::MouseInputSource::defaultTiltY, c, c,
                            now, pt, now, clicks, false);
  };
  const juce::ModifierKeys btn(juce::ModifierKeys::leftButtonModifier);
  c->mouseDown(ev(1, btn));
  c->mouseUp(ev(1, {}));
  c->mouseDown(ev(2, btn));
  c->mouseDoubleClick(ev(2, btn));
  c->mouseUp(ev(2, {}));
  pr.userPhase = false;
  summarize("H04-HYPOTHESE", &pr, "INFORMATION", "ordre suppose par H-04 (appel direct des gestionnaires), non emis par JUCE 9.0.6", -1,
            r.base(ParamId::WtX), paramSpec(ParamId::WtX).defaultValue);
  tk::info("H04-HYPOTHESE (appel direct, ordre non emis par JUCE) : profondeur max %d, begin %d, end %d", pr.maxD(), Probe::total(pr.begins),
           Probe::total(pr.ends));
}

// PB-01c : PLASMA horizontal perf.balance, double-clic sur la zone de valeur (ouverture de la saisie numérique)
void runLinearHValueDoubleClick() {
  const char* id = "PB-01c";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, ParamId::PerfBalance);
  if (c == nullptr) return blocked(id, "perf.balance introuvable");
  r.hostSet(ParamId::PerfBalance, 0.5f);
  const double v0 = r.base(ParamId::PerfBalance);
  UiLog log("perf.balance");
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  // zone de valeur du PLASMA horizontal (ContinuousControl::valueArea) : centre de la fenêtre de valeur réellement peinte
  // (B2-04 : sans l'unité « bip », la valeur tient dans le gabarit R1, dont la fenêtre n'est plus au tiers droit)
  r.doubleClick(*c, c->valueBox().getCentre());
  c->removeMouseListener(&log);
  const double v = r.base(ParamId::PerfBalance);
  bool entry = false;
  for (auto* ch : c->getChildren()) entry = entry || dynamic_cast<juce::TextEditor*>(ch) != nullptr;
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id), maxd = pr.maxD(), open = pr.open();
  r.destroyEditor();
  const int undo = r.countUndo();
  if (ui == 0) return blocked(id, "aucun evenement recu par le composant");
  const bool jumped = std::abs(v - v0) > 1e-4;
  const std::string status = (maxd > 1 || open > 0 || jumped) ? "REPRODUIT" : "NON REPRODUIT";
  summarize(id, &pr, status, std::string(jumped ? "valeur modifiee par les clics avant la saisie (saut)" : "valeur inchangee") +
                                 (entry ? " ; saisie ouverte" : " ; saisie absente"),
            undo, v, v0);
  // DB2-08 : assertion corrigée (saut reproduit avant correction : PB/*/pb-summary.csv)
  const bool ok = !jumped && entry && Probe::total(pr.begins) == 0 && Probe::total(pr.writes) == 0 && open == 0 && undo == 0;
  tk::result(id, ok,
             "[PERMANENT DB2-08, dispatch JUCE reel] %s ; double-clic sur la valeur de perf.balance : %.4f -> %.4f, %d evenements ui, gestes %d, ecritures %d, "
             "residuel %d, saisie ouverte %d, transactions Undo %d (attendu : aucun saut, saisie, 0 geste, 0 ecriture)",
             status.c_str(), v0, v, ui, Probe::total(pr.begins), Probe::total(pr.writes), open, entry, undo);
}

// PB-01d : autres retours au défaut et saisie numérique (NEXUS wt.x)
void runDefaultPaths() {
  const char* id = "PB-01d";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, ParamId::WtX);
  if (c == nullptr) return blocked(id, "wt.x introuvable");
  const float def = paramSpec(ParamId::WtX).defaultValue;
  UiLog log("wt.x");
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  pr.userPhase = false;
  r.hostSet(ParamId::WtX, 0.8f);
  pr.userPhase = true;
  r.move(*c, centre(*c));
  r.down(*c, centre(*c), juce::ModifierKeys::altModifier);  // Alt+clic, dispatch réel
  r.up(*c, centre(*c), juce::ModifierKeys::altModifier);
  const bool alt = near(r.base(ParamId::WtX), def, 1.0);
  pr.userPhase = false;
  r.hostSet(ParamId::WtX, 0.8f);
  pr.userPhase = true;
  c->keyPressed(juce::KeyPress(juce::KeyPress::deleteKey));  // Suppr : gestionnaire clavier
  const bool del = near(r.base(ParamId::WtX), def, 1.0);
  pr.userPhase = false;
  r.hostSet(ParamId::WtX, 0.8f);
  pr.userPhase = true;
  c->resetToDefault();  // chemin du menu contextuel « Réinitialiser » (rappel asynchrone du menu)
  const bool menu = near(r.base(ParamId::WtX), def, 1.0);
  c->beginNumericEntry();
  bool entry = false;
  for (auto* ch : c->getChildren())
    if (auto* te = dynamic_cast<juce::TextEditor*>(ch)) {
      te->setText("0.3", false);
      if (te->onReturnKey) te->onReturnKey();  // la touche Entrée de JUCE passe par un message asynchrone : rappel direct
      entry = true;
    }
  const bool typed = near(r.base(ParamId::WtX), 0.3, 1.0);
  c->removeMouseListener(&log);
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const bool be = pr.maxD() <= 1 && pr.open() == 0 && Probe::total(pr.begins) == Probe::total(pr.ends) && Probe::total(pr.outside) == 0;
  const std::string status = be ? "NON REPRODUIT" : "REPRODUIT";
  r.destroyEditor();
  const int undo = r.countUndo();
  summarize(id, &pr, status, "Alt+clic " + std::to_string(alt) + ", Suppr " + std::to_string(del) + ", menu " + std::to_string(menu) +
                                 ", saisie " + std::to_string(entry && typed) + ", " + std::to_string(ui) + " evenements ui",
            undo, r.base(ParamId::WtX), 0.3);
  tk::result(id, be && alt && del && menu && entry && typed && ui > 0,
             "[REPRODUCTION] %s ; wt.x : Alt+clic (dispatch reel) %d, Suppr %d, menu defaut %d, saisie numerique %d ; begin %d / end %d, profondeur "
             "max %d, residuel %d, hors geste %d, transactions Undo %d (attendu 4)",
             status.c_str(), alt, del, menu, entry && typed, Probe::total(pr.begins), Probe::total(pr.ends), pr.maxD(), pr.open(),
             Probe::total(pr.outside), undo);
}

// PB-01e : molette (geste ouvert, fin différée de 450 ms) puis clic avant l'échéance
void runWheelThenClick() {
  const char* id = "PB-01e";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, ParamId::WtX);
  if (c == nullptr) return blocked(id, "wt.x introuvable");
  UiLog log("wt.x");
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  const auto pt = centre(*c);
  r.move(*c, pt);
  r.wheel(*c, pt, 0.2f);
  r.down(*c, pt);  // moins de 450 ms après la molette : la fin du geste molette n'a pas eu lieu
  const int depthAtClick = pr.maxD();
  r.drag(*c, pt + juce::Point<float>(0.0f, -11.0f));
  r.up(*c, pt + juce::Point<float>(0.0f, -11.0f));
  const int openAfterUp = pr.open();
  c->removeMouseListener(&log);
  // le minuteur de fin de geste molette exige la boucle de messages (absente du banc) : fermeture par destruction de l'éditeur
  r.destroyEditor();
  const int openAfterDestroy = pr.open();
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const int undo = r.countUndo();
  if (ui < 3) return blocked(id, "evenements ui insuffisants");
  const std::string status = depthAtClick > 1 ? "REPRODUIT" : "NON REPRODUIT";
  summarize(id, &pr, status, "profondeur au clic " + std::to_string(depthAtClick) + ", ouverts apres relachement " + std::to_string(openAfterUp) +
                                 ", apres destruction " + std::to_string(openAfterDestroy) + " (minuteur 450 ms remplace par la destruction)",
            undo, 0, 0);
  // CE-B2-01 : scénario permanent ; depuis la correction B2-03.1, assertion corrigée (le geste molette est refermé au clic) :
  // profondeur 1, aucun geste résiduel, deux transactions (molette, glisser). Preuve historique du défaut : PB/*/pb-summary.csv.
  const bool fixedOk = depthAtClick <= 1 && openAfterUp == 0 && openAfterDestroy == 0 && undo == 2;
  tk::result(id, fixedOk, "[PERMANENT, dispatch JUCE reel] %s ; molette puis clic avant 450 ms sur wt.x : %d evenements ui, profondeur max %d, ouverts apres "
             "relachement %d, apres destruction %d, transactions Undo %d (attendu : profondeur 1, 0, 0, 2)",
             status.c_str(), ui, depthAtClick, openAfterUp, openAfterDestroy, undo);
}

// PB-01f : molette puis touche clavier avant l'échéance (autre geste incompatible couvert par la correction de PB-01e)
void runWheelThenKey() {
  const char* id = "PB-01f";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = findControl(*r.m, ParamId::WtX);
  if (c == nullptr) return blocked(id, "wt.x introuvable");
  UiLog log("wt.x");
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  const auto pt = centre(*c);
  r.move(*c, pt);
  r.wheel(*c, pt, 0.2f);
  c->keyPressed(juce::KeyPress(juce::KeyPress::upKey));  // touche pendant le geste molette (gestionnaire clavier)
  const int depth = pr.maxD();
  const int openAfterKey = pr.open();
  c->removeMouseListener(&log);
  r.destroyEditor();
  const int openAfterDestroy = pr.open();
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const int undo = r.countUndo();
  if (ui == 0) return blocked(id, "molette non recue");
  const bool ok = depth <= 1 && openAfterKey == 0 && openAfterDestroy == 0 && undo == 2;
  summarize(id, &pr, depth > 1 ? "REPRODUIT" : "NON REPRODUIT", "molette puis fleche haut : profondeur " + std::to_string(depth) + ", ouverts apres touche " +
                                                                    std::to_string(openAfterKey) + ", apres destruction " + std::to_string(openAfterDestroy),
            undo, 0, 0);
  tk::result(id, ok, "[PERMANENT, dispatch JUCE reel] molette puis touche avant 450 ms sur wt.x : profondeur max %d, ouverts apres touche %d, apres destruction %d, "
             "transactions Undo %d (attendu : 1, 0, 0, 2)", depth, openAfterKey, openAfterDestroy, undo);
}

// PB-01m : deux instances simultanées (CE-B2-01) : double-clic dans chacune, sondes indépendantes
void runMultiInstance() {
  const char* id = "PB-01m";
  gJournal.scenario = id;
  Rig a(40), b(1600);
  if (!a.ok() || !b.ok()) return blocked(id, "pair de test indisponible");
  for (Rig* r : {&a, &b}) {
    r->m->showSpace(0);
    r->m->refreshLayout();
  }
  auto* ca = findControl(*a.m, ParamId::WtX);
  auto* cb = findControl(*b.m, ParamId::WtX);
  if (!ca || !cb) return blocked(id, "wt.x introuvable");
  a.hostSet(ParamId::WtX, 0.8f);
  b.hostSet(ParamId::WtX, 0.7f);
  UiLog la("A wt.x"), lb("B wt.x");
  ca->addMouseListener(&la, false);
  cb->addMouseListener(&lb, false);
  Probe pa(*a.p), pb(*b.p);
  a.doubleClick(*ca, centre(*ca));
  const bool isolated = Probe::total(pb.begins) == 0 && near(b.base(ParamId::WtX), 0.7, 1.0);
  b.t = a.t + 1000;
  b.doubleClick(*cb, centre(*cb));
  ca->removeMouseListener(&la);
  cb->removeMouseListener(&lb);
  pa.userPhase = pb.userPhase = false;
  const float def = paramSpec(ParamId::WtX).defaultValue;
  const bool both = near(a.base(ParamId::WtX), def, 1.0) && near(b.base(ParamId::WtX), def, 1.0);
  const int ui = gJournal.uiEvents(id);
  if (ui == 0) return blocked(id, "aucun evenement recu");
  const bool ok = isolated && both && pa.open() == 0 && pb.open() == 0 && pa.maxD() <= 1 && pb.maxD() <= 1;
  summarize(id, &pa, ok ? "NON REPRODUIT" : "REPRODUIT",
            std::string("instances ") + (isolated ? "isolees" : "NON isolees") + ", A profondeur " + std::to_string(pa.maxD()) + ", B profondeur " +
                std::to_string(pb.maxD()) + ", defauts " + std::to_string(both),
            -1, a.base(ParamId::WtX), def);
  tk::result(id, ok, "[REPRODUCTION, dispatch JUCE reel] %s ; deux instances : isolement %d, defaut atteint dans les deux %d, A profondeur %d residuel %d, B profondeur %d residuel %d",
             ok ? "NON REPRODUIT" : "REPRODUIT", isolated, both, pa.maxD(), pa.open(), pb.maxD(), pb.open());
}

// ---------------------------------------------------------------- PB-02 : SYMBIOTIC CORE (a, b, c, e) et enveloppe (d)
juce::Component* findCore(MainEditor& m) {
  std::vector<juce::Component*> all;
  collect(m, all);
  for (auto* c : all)
    if (dynamic_cast<CorePad*>(c) != nullptr && c->isShowing()) return c;
  return nullptr;
}
// centre du pavé : géométrie publiée par le Core (R2-C : la disposition de PERFORMANCE fixe le plan XY, CorePad::padBox)
juce::Point<float> padCentre(juce::Component& core) {
  if (auto* cp = dynamic_cast<CorePad*>(&core)) return cp->padBox().getCentre();
  return core.getLocalBounds().toFloat().getCentre();
}

enum class Cut { Destroy, HideSpace, Modal, Resize };

// R2-C (CORE-11) : après la correction de PB-02a, la reproduction devient une assertion. Résultats des quatre coupures,
// agrégés par le critère CORE-11.
struct CoreCut {
  bool ran = false;
  int began = 0, openAfterCut = -1, openAfterRelease = -1, openAfterDestroy = -1, undoNext = -1, ends = 0, writesAfterCut = 0;
};
std::map<std::string, CoreCut> gCoreCuts;

void runCore(const char* id, Cut cut) {
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* core = findCore(*r.m);
  if (core == nullptr) return blocked(id, "SYMBIOTIC CORE introuvable");
  UiLog log("core");
  core->addMouseListener(&log, false);
  Probe pr(*r.p);
  const auto pc = padCentre(*core);
  const auto releasePeer = r.toPeer(*core, pc + juce::Point<float>(12.0f, -8.0f));
  r.move(*core, pc);
  r.down(*core, pc);
  r.drag(*core, pc + juce::Point<float>(12.0f, -8.0f));
  const int began = Probe::total(pr.begins);
  std::string what;
  int openAfterCut = 0, openAfterRelease = -1, writesAtCut = 0, writesLate = 0;
  std::unique_ptr<juce::Component> dlg;
  const auto writesNow = [&pr] { return Probe::total(pr.writes); };
  switch (cut) {
    case Cut::Destroy:
      what = "destruction de l'editeur sans relachement";
      core->removeMouseListener(&log);
      r.destroyEditor();
      openAfterCut = pr.open();
      break;
    case Cut::HideSpace:
      what = "changement d'espace (vue masquee), puis relachement";
      r.m->showSpace(1);
      r.m->refreshLayout();
      openAfterCut = pr.open();
      writesAtCut = writesNow();
      r.at(releasePeer, juce::ModifierKeys());
      writesLate = writesNow() - writesAtCut;  // un relâchement tardif, vue masquée, n'écrit rien
      openAfterRelease = pr.open();
      core->removeMouseListener(&log);
      break;
    case Cut::Modal:
      what = "composant modal ouvert pendant le glisser, puis relachement";
      dlg = std::make_unique<juce::Component>();
      r.host->addAndMakeVisible(*dlg);
      dlg->setBounds(600, 300, 200, 120);
      dlg->enterModalState(false);
      openAfterCut = pr.open();
      r.at(releasePeer, juce::ModifierKeys());
      openAfterRelease = pr.open();
      dlg->exitModalState(0);
      core->removeMouseListener(&log);
      break;
    case Cut::Resize:
      what = "redimensionnement et zoom 75 % pendant le glisser, puis relachement";
      r.m->setSize(1200, 800);
      r.m->setZoomPercent(75);
      r.m->refreshLayout();
      openAfterCut = pr.open();
      r.at(releasePeer, juce::ModifierKeys());
      openAfterRelease = pr.open();
      core->removeMouseListener(&log);
      break;
  }
  r.destroyEditor();
  const int openAfterDestroy = pr.open();
  const int endsAtDestroy = Probe::total(pr.ends);  // avant l'édition de contrôle (undoAfterReopen ouvre ses propres gestes)
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const int undo = r.countUndo();
  const int undoNext = undoAfterReopen(*r.p);  // conséquence sur l'historique de la session
  if (ui == 0 || began == 0) return blocked(id, "glisser non recu par le Core");
  {
    CoreCut c;
    c.ran = true;
    c.began = began;
    c.openAfterCut = openAfterCut;
    c.openAfterRelease = openAfterRelease;
    c.openAfterDestroy = openAfterDestroy;
    c.undoNext = undoNext;
    c.ends = endsAtDestroy;
    c.writesAfterCut = writesLate;
    gCoreCuts[id] = c;
  }
  // défaut PB-02 : un geste reste ouvert côté hôte après la coupure, et n'est refermé ni par le relâchement ni par la fin de vie
  const bool defect = (cut == Cut::Destroy) ? openAfterCut > 0 : (openAfterRelease > 0 || openAfterDestroy > 0);
  const std::string status = defect ? "REPRODUIT" : "NON REPRODUIT";
  const std::string detail = what + " : begin au glisser " + std::to_string(began) + ", ouverts apres coupure " + std::to_string(openAfterCut) +
                             ", apres relachement " + std::to_string(openAfterRelease) + ", apres destruction finale " + std::to_string(openAfterDestroy);
  summarize(id, &pr, status, detail + " ; edition suivante (nouvel editeur) : " + std::to_string(undoNext) + " transaction(s) Undo (1 attendue) ; corrige en R2-C (CORE-11)", undo, 0, 0);
  // R2-C : assertion (PB-02a corrigé) : aucun geste ouvert, et l'historique de la session n'est pas bloqué
  const bool pass = !defect && undoNext == 1;
  TK_CHECK(pass);
  tk::result(id, pass, "[ASSERTION apres correction R2-C, dispatch JUCE reel] %s ; Core (cross.fwd, cross.rev), %s ; edition suivante : %d transaction(s) Undo (1 attendue)",
             status.c_str(), detail.c_str(), undoNext);
}

void runEnvelope() {
  const char* id = "PB-02d";
  gJournal.scenario = id;
  // repérage d'une poignée par balayage, sur une instance d'exploration (aucune mesure retenue)
  juce::Point<float> handle{-1.0f, -1.0f};
  {
    Rig x;
    if (!x.ok()) return blocked(id, "pair de test indisponible");
    x.m->showSubTab(1, sbd::testsupport::soundTabOld(*x.m, 2));
    x.m->refreshLayout();
    if (auto* env = findEnvelope(*x.m).c) {
      Probe px(*x.p);
      for (int gy = 1; gy < 40 && handle.x < 0; ++gy)
        for (int gx = 1; gx < 120 && handle.x < 0; ++gx) {
          const juce::Point<float> pt{env->getWidth() * gx / 120.0f, env->getHeight() * gy / 40.0f};
          const int b0 = Probe::total(px.begins);
          x.move(*env, pt);
          x.down(*env, pt);
          x.up(*env, pt);
          x.pause();
          if (Probe::total(px.begins) > b0) handle = pt;
        }
    }
  }
  gJournal.events.erase(std::remove_if(gJournal.events.begin(), gJournal.events.end(), [&](const std::string& e) { return e.rfind(std::string(id) + ";", 0) == 0; }),
                        gJournal.events.end());  // le balayage n'est pas une mesure
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  if (handle.x < 0) return blocked(id, "poignee d'enveloppe introuvable par balayage");
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 2));
  r.m->refreshLayout();
  auto* env = findEnvelope(*r.m).c;
  if (env == nullptr) return blocked(id, "EnvelopeEditor introuvable");
  UiLog log("envelope");
  env->addMouseListener(&log, false);
  Probe pr(*r.p);
  r.move(*env, handle);
  r.down(*env, handle);
  r.drag(*env, handle + juce::Point<float>(6.0f, -4.0f));
  const int began = Probe::total(pr.begins);
  env->removeMouseListener(&log);
  r.destroyEditor();
  const int open = pr.open();
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const int undo = r.countUndo();
  const int undoNext = undoAfterReopen(*r.p);
  if (ui == 0 || began == 0) return blocked(id, "glisser non recu par l'editeur d'enveloppe");
  const std::string status = open > 0 ? "REPRODUIT" : "NON REPRODUIT";
  summarize(id, &pr, status, "poignee (" + std::to_string(handle.x) + ", " + std::to_string(handle.y) + ") glissee puis destruction de l'editeur : begin " +
                                 std::to_string(began) + ", gestes ouverts " + std::to_string(open) + " ; edition suivante (nouvel editeur) : " +
                                 std::to_string(undoNext) + " transaction(s) Undo (1 attendue) ; corrige en R2-D (ENV-11)",
            undo, 0, 0);
  // R2-D : assertion (PB-02d corrigé)
  const bool pass = open == 0 && undoNext == 1;
  TK_CHECK(pass);
  tk::result(id, pass, "[ASSERTION apres correction R2-D, dispatch JUCE reel] %s ; editeur d'enveloppe : begin %d, gestes ouverts apres destruction %d ; edition suivante : %d transaction(s) Undo (1 attendue)",
             status.c_str(), began, open, undoNext);
}

// R2-D (ENV-11) : fermeture garantie des gestes de l'éditeur d'enveloppe, pour les cinq poignées et quatre coupures.
void runEnvelopeClose() {
  const char* id = "ENV-11";
  gJournal.scenario = id;
  enum class C { Destroy, HideSpace, HideTab, SetEnvelope, Normal };
  static const char* kC[] = {"destruction", "changement d'espace", "changement de sous-onglet", "changement d'enveloppe", "glisser normal"};
  int cases = 0, bad = 0, twoGesture = 0, blockedCases = 0;
  std::set<int> picked;
  std::string first;
  for (int handle : {0, 1, 2, 3, 5})
    for (C cut : {C::Destroy, C::HideSpace, C::HideTab, C::SetEnvelope, C::Normal}) {
      Rig r;
      if (!r.ok()) return blocked(id, "pair de test indisponible");
      // valeurs de départ posées par l'hôte, hors geste : poignées séparées (delay et hold non nuls)
      for (ParamId pid : EnvelopeEditor::paramsOf(0))
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*>(r.p->getParameters()[idx(pid)])) rp->setValueNotifyingHost(0.4f);
      r.m->refreshNow();
      r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 2));
      r.m->refreshLayout();
      r.m->showSubContext(1,4,0);r.m->refreshLayout();
      auto envA = findEnvelope(*r.m);
      auto* env = envA.c;
      if (env == nullptr) return blocked(id, "EnvelopeEditor introuvable");
      envA.setEnvelope(0);
      fitWholeEnvelope(*env);  // phase 3 : zoom manuel des enveloppes (decision du 2026-12-07), cadrage ponctuel « Tout voir »
      r.m->refreshNow();
      const auto h = envA.handlePosition(handle);
      const auto to = h + juce::Point<float>(6.0f, handle == 3 ? 5.0f : 0.0f);
      const auto releasePeer = r.toPeer(*env, to);
      Probe pr(*r.p);
      r.move(*env, h);
      r.down(*env, h);
      r.drag(*env, to);
      const int began = Probe::total(pr.begins);
      if (began == 0 || !envA.inGesture()) {
        ++blockedCases;
        continue;
      }
      ++cases;
      twoGesture += began == 2 ? 1 : 0;
      picked.insert(handle);
      int openAtCut = 0, openEnd = 0, endsLate = 0, undoNext = 1, undoOwn = 1;
      const auto endsNow = [&pr] { return Probe::total(pr.ends); };
      switch (cut) {
        case C::Destroy:
          r.destroyEditor();
          openAtCut = openEnd = pr.open();
          pr.userPhase = false;
          r.countUndo();
          undoNext = undoAfterReopen(*r.p);
          break;
        case C::HideSpace:
        case C::HideTab:
        case C::SetEnvelope: {
          if (cut == C::HideSpace) r.m->showSpace(0);
          else if (cut == C::HideTab) r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 0));
          else envA.setEnvelope(1);
          r.m->refreshLayout();
          openAtCut = pr.open();
          const int e0 = endsNow();
          r.at(releasePeer, juce::ModifierKeys());  // relâchement tardif : aucune fin en double
          endsLate = endsNow() - e0;
          openEnd = pr.open();
          pr.userPhase = false;
          undoOwn = r.countUndo();
          break;
        }
        case C::Normal:
          r.up(*env, to);
          openAtCut = openEnd = pr.open();
          pr.userPhase = false;
          undoOwn = r.countUndo();
          break;
      }
      const bool paired = Probe::total(pr.begins) == Probe::total(pr.ends) && pr.maxD() <= 1;
      const bool ok = openAtCut == 0 && openEnd == 0 && endsLate == 0 && paired && undoNext == 1 && undoOwn == 1;
      if (!ok) {
        ++bad;
        if (first.empty())
          first = std::string("poignee ") + std::to_string(handle) + ", " + kC[static_cast<int>(cut)] + " : debuts " + std::to_string(began) + ", ouverts a la coupure " +
                  std::to_string(openAtCut) + ", a la fin " + std::to_string(openEnd) + ", fins tardives " + std::to_string(endsLate) + ", Undo du geste " +
                  std::to_string(undoOwn) + ", Undo suivant " + std::to_string(undoNext);
      }
    }
  const bool ok = cases == 25 && bad == 0 && blockedCases == 0 && twoGesture == 5 && picked.size() == 5;
  TK_CHECK(ok);
  tk::result(id, ok,
             "editeur d'enveloppe, dispatch JUCE reel : %d cas (5 poignees x destruction, changement d'espace, de sous-onglet, d'enveloppe, glisser normal), non recus %d, "
             "cas a deux gestes (decay/sustain) %d ; gestes ouverts, fins en double, debuts != fins ou Undo incorrect : %d%s%s",
             cases, blockedCases, twoGesture, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// ---------------------------------------------------------------- R2-D (D-04) : colonne en cours de SOUND DESIGN
// SD-FOCUS et SD-RESIZE (critères enregistrés avant mesure : docs/ARCH-UI-04-R2/D-SOUND-DESIGN/README.md), dispatch JUCE réel.
// R2-I (INC-13, décision du propriétaire du 2026-12-01) : clauses (a), (c) et (d) de SD-FOCUS remplacées, (b) et (e)
// conservées (tableau : docs/ARCH-UI-04-R2/I-CORRECTIONS/README.md). La colonne survolée, ou qui reçoit le focus clavier,
// est marquée sans délai ; elle n'est élargie que si son contenu défile ; rien ne bouge pendant un geste. Le détail de la
// règle est jugé par RI-COL-01 à RI-COL-05 (tests/wrapper/R2ITests.cpp).
// R2-M (M-6) : nouvelle vue SOUND DESIGN (quatre pages, sans colonnes). Clauses générales de SD-FOCUS remesurées : rien
// ne bouge pendant un glisser ni juste après (WS-S02), double-clic = valeur par défaut sans mouvement. Clauses de colonne
// ((a) survol et colonne marquée, (d) focus clavier qui active une colonne, (e) colonne par onglet) sans objet : retrait
// déclaré au basculement, remplacées par RM-TAB-01 (aucune colonne ni sous-contexte).
void runSoundFocusV2(Rig& r, const char* id) {
  int bad = 0, cases = 0;
  std::string first;
  const auto fail = [&](const std::string& w) {
    ++bad;
    if (first.empty()) first = w;
  };
  // bornes, dans la vue, de tout composant affiché. Adaptation déclarée le 2026-12-04 (Q-DEFAUTS-4-DEC, Q-4) : les
  // losanges de courbure de MM-3 (CurveHandle) sont des repères posés sur le tracé, qu'ils suivent comme le tracé
  // lui-même ; ils sont hors de la disposition. Leur place est jugée par MM3-04 (c) et (f).
  const auto layoutNow = [&] {
    std::vector<std::pair<juce::Component*, juce::Rectangle<int>>> v;
    if (auto* view = r.m->currentView()) {
      std::vector<juce::Component*> all;
      collect(*view, all);
      for (auto* c : all)
        if (c->isShowing() && dynamic_cast<CurveHandle*>(c) == nullptr) v.push_back({c, view->getLocalArea(c, c->getLocalBounds())});
    }
    return v;
  };
  // Remise en ordre, phase 3 (adaptation declaree) : decision du proprietaire du 2026-12-07 (« Dans sound design , je veux
  // un onglet pour la wavetable et un onglet pour la fm ») : les pages a commandes rotatives sont WAVETABLE, FM, CROSS,
  // PROCESS et MODULATION (MATRIX n'en a pas), retrouvees par leur nom. Decision du 2026-12-08 (« Tous les potards off
  // doivent etre dans cette position avec impossibilite de tourner le potard ») : premiere et derniere commande rotative
  // manipulable de chaque page (un potard OFF ne se tourne pas). Criteres inchanges.
  static const char* kPage[5] = {"WAVETABLE", "FM", "CROSS", "PROCESS", "MODULATION"};
  for (int page = 0; page < 5; ++page) {
    const int tab = sbd::testsupport::soundTab(*r.m, kPage[page]);
    if (tab < 0) {
      fail(std::string("page introuvable : ") + kPage[page]);
      continue;
    }
    if(page==3) {
      r.hostSet(ParamId::FltWtType,1.0f);
      r.m->showSubContext(1,tab,0);
    } else r.m->showSubTab(1, tab);
    r.m->refreshLayout();
    for (int i = 0; i < 4; ++i) r.m->refreshNow();
    // première et dernière commande rotative manipulable de la page (en haut à gauche, en bas à droite)
    std::vector<ContinuousControl*> knobs;
    {
      std::vector<juce::Component*> all;
      collect(*r.m->currentView(), all);
      // phase 3 (correction du banc, déclarée) : depuis l'alignement sur les maquettes (658ad30), les pages sont plus hautes
      // que la fenêtre (défilement) et les commandes rotatives ne sont plus carrées : on prend les commandes dont la zone de
      // manipulation est entièrement visible, et on appuie au centre de cette zone (et non au centre du composant, qui
      // peut tomber sur le libellé ou la valeur)
      const auto visibleArea = r.m->getLocalArea(&r.m->viewport(), r.m->viewport().getLocalBounds());
      for (auto* c : all)
        if (auto* cc = dynamic_cast<ContinuousControl*>(c); cc != nullptr && cc->isShowing() && cc->form() == Form::Rotary && cc->isValueEditable() &&
                                                           visibleArea.contains(r.m->getLocalArea(cc, cc->manipulationBox().getSmallestIntegerContainer())))
          knobs.push_back(cc);
    }
    if (knobs.empty()) {
      fail(std::string("aucune commande rotative : ") + kPage[page]);
      continue;
    }
    for (auto* knob : {knobs.front(), knobs.back()}) {
      ++cases;
      const std::string where = std::string(kPage[page]) + " " + knob->getTitle().toStdString();
      const auto l0 = layoutNow();
      const auto pc = knob->manipulationBox().getCentre();
      const float v0 = r.base(knob->boundId());
      const auto& sp = paramSpec(knob->boundId());
      const float dy = (v0 - sp.minValue) > 0.5f * (sp.maxValue - sp.minValue) ? 24.0f : -24.0f;  // vers la borne la plus lointaine
      r.move(*knob, pc);
      r.down(*knob, pc);
      r.drag(*knob, pc + juce::Point<float>(0.0f, dy));
      r.m->refreshNow();
      if (layoutNow() != l0) fail("glisser : disposition changee pendant le geste (" + where + ")");
      r.up(*knob, pc + juce::Point<float>(0.0f, dy));
      for (int i = 0; i < 3; ++i) r.m->refreshNow();
      if (layoutNow() != l0) fail("glisser : disposition changee juste apres le relachement (" + where + ")");
      if (r.base(knob->boundId()) == v0) fail("glisser : valeur non modifiee (" + where + ")");
      r.pause();
      r.doubleClick(*knob, pc);
      for (int i = 0; i < 2; ++i) r.m->refreshNow();
      float expected = paramSpec(knob->boundId()).defaultValue;
      if (knob->boundId() == ParamId::FltWtCutoff) {
        auto* param = r.p->parameters().param(idx(knob->boundId()));
        const float position = param->convertTo0to1(1000.f);
        if (expected != 1000.f || param->getDefaultValue() != position || param->getValue() != position)
          fail("(b) defaut ou position normalisee de flt.wt.cutoff");
        expected = param->convertFrom0to1(position);
        tk::info("SD-FOCUS flt.wt.cutoff : defaut %.9f Hz, position %.12g, lue %.12g, aller-retour %.9f Hz, ecart au nominal %+.9f Hz",
                 sp.defaultValue, position, param->getValue(), expected, r.base(knob->boundId()) - 1000.f);
      }
      if (std::abs(r.base(knob->boundId()) - expected) > 1.0e-6f) fail("(b) double-clic sans retour a la valeur par defaut (" + where + ")");
      if (layoutNow() != l0) fail("(b) disposition changee par le double-clic (" + where + ")");
      r.pause();
    }
  }
  const bool pass = cases == 10 && bad == 0;
  TK_CHECK(pass);
  tk::result(id, pass,
             "nouvelle vue (5 pages a commandes rotatives depuis la decision du 2026-12-07, dispatch JUCE reel) : %d commandes (premiere et derniere commande rotative manipulable de chaque page) : glisser : disposition inchangee pendant et juste apres, "
             "valeur modifiee ; (b) double-clic = valeur par defaut sans mouvement ; ecarts %d%s%s ; clauses de colonne (a : survol et colonne marquee, d, e) sans objet : retrait "
             "declare au basculement (remplacees par RM-TAB-01)",
             cases, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

// R2-M (M-6) : SD-RESIZE sur la nouvelle vue : le seuil est la largeur des maquettes (pleine largeur -> pile)
void runSoundResizeV2(Rig& r, const char* id) {
  r.hostSet(ParamId::FltWtType, 1.0f);  // un filtre WT en service (processeur neuf : modules à OFF), posé par l'hôte (sans Undo)
  const auto drag = [&](bool isolated) {
    r.host->setSize(isolated ? 1440 : 1920, isolated ? 900 : 1200);
    r.m->setSize(r.host->getWidth(), r.host->getHeight());
    r.m->showSubContext(1,sbd::testsupport::soundTab(*r.m,"PROCESS"),0);
    r.m->refreshLayout();
    for (int i = 0; i < 4; ++i) r.m->refreshNow();
    ContinuousControl* knob=nullptr;
    juce::Component* position=nullptr;
    std::vector<juce::Component*> all;
    collect(*r.m->currentView(),all);
    for(auto* c:all) if(c->isShowing()){
      if(c->getComponentID()=="flt.wt.pos")position=c;
      if(auto* cc=dynamic_cast<ContinuousControl*>(c);cc && cc->boundId()==ParamId::FltWtCutoff)knob=cc;
    }
    if(!knob || !position || position->getParentComponent()!=knob->getParentComponent())return false;
    const auto columns=[&]{return position->getX()>knob->getRight() && position->getBounds().getVerticalRange().contains(knob->getBounds().getCentreY());};
    const bool sideBySide=columns();
    juce::Component::SafePointer<ContinuousControl> original(knob);
    auto* parent = knob->getParentComponent();
    Probe pb(*r.p);
    const auto pc = knob->manipulationBox().getCentre();
    const float v0 = r.base(knob->boundId());
    r.move(*knob, pc);
    r.down(*knob, pc);
    r.drag(*knob, pc + juce::Point<float>(0.0f, -12.0f));
    const auto peerPos = r.toPeer(*knob, pc + juce::Point<float>(0.0f, -30.0f));
    r.host->setSize(isolated ? 1000 : 1440, isolated ? 700 : 900);
    r.m->setSize(r.host->getWidth(), r.host->getHeight());
    r.m->refreshLayout();
    const bool stackedNow = original && position->getY()>original->getBottom();
    r.at(peerPos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier));
    const auto same = [&] { return original && original->getParentComponent() == parent && original->isShowing(); };
    const bool atMinimum = same() && columns();
    if (!isolated) {
      r.host->setSize(1920, 1200);
      r.m->setSize(1920, 1200);
      r.m->refreshLayout();
    }
    r.at(peerPos, juce::ModifierKeys());
    if (!same()) return false;
    const bool layout = isolated ? stackedNow : atMinimum;
    const int begins = Probe::total(pb.begins), ends = Probe::total(pb.ends), open = pb.open();
    const bool moved = r.base(knob->boundId()) != v0;
    pb.userPhase = false;
    const int undo = r.countUndo();
    r.host->setSize(1440, 900);
    r.m->setSize(1440, 900);
    tk::info("SD-RESIZE %s disposition %d/%d, debuts %d, fins %d, ouverts %d, valeur modifiee %d, Undo %d",
             isolated ? "isole" : "production", sideBySide, layout, begins, ends, open, moved, undo);
    return sideBySide && layout && begins == 1 && ends == 1 && open == 0 && moved && undo == 1;
  };
  const bool isolated = drag(true);
  r.pause();
  const bool production = drag(false);
  const bool pass = isolated && production;
  TK_CHECK(pass);
  tk::result(id, pass, "PROCESS, pile isolee 1440 -> 1000 : %d, fenetre 1920 -> 1440 -> 1920 : %d", isolated, production);
}

void runSoundFocus() {
  const char* id = "SD-FOCUS";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->setInspectorOpen(false);
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 0));
  r.m->refreshLayout();
  r.m->refreshNow();
  auto* pr = dynamic_cast<SoundProbe*>(r.m->currentView());
  if (pr == nullptr) return runSoundFocusV2(r, id);  // R2-M : nouvelle vue
  if (pr->soundSolo()) return blocked(id, "trois colonnes attendues a 1440 x 900");
  pr->setSoundFocus(0);
  const auto knobIn = [&](int k) -> ContinuousControl* {
    std::vector<juce::Component*> all;
    collect(*pr->soundColumn(k), all);
    for (auto* c : all)
      if (auto* cc = dynamic_cast<ContinuousControl*>(c); cc != nullptr && cc->isShowing() && cc->form() == Form::Rotary) return cc;
    return nullptr;
  };
  const auto bounds = [&] { return std::array<juce::Rectangle<int>, 3>{pr->soundColumn(0)->getBounds(), pr->soundColumn(1)->getBounds(), pr->soundColumn(2)->getBounds()}; };
  const auto marked = [&](int k) {
    auto* pl = dynamic_cast<Plate*>(pr->soundColumn(k));
    return pl != nullptr && pl->active();
  };
  const auto settle = [&] {  // au-delà de la durée de la transition (120 ms), puis rafraîchissements
    juce::Thread::sleep(170);
    for (int i = 0; i < 4; ++i) r.m->refreshNow();
  };
  int bad = 0;
  std::string first;
  const auto fail = [&](const std::string& w) {
    ++bad;
    if (first.empty()) first = w;
  };
  settle();
  // (a) survol de la colonne de droite : contour dans le traitement de l'événement ; élargie seulement si elle défile
  auto* knob = knobIn(2);
  if (knob == nullptr) return blocked(id, "commande rotative introuvable dans la colonne de droite");
  const auto b0 = bounds();
  const int availH = r.m->currentView()->getHeight() - pr->soundColumnsTop() - tok::gap;
  const bool scrolled = pr->soundColumns()[2].neededHeight(b0[2].getWidth()) > availH;
  r.move(*knob, centre(*knob));
  const bool markNow = pr->soundActive() == 2 && marked(2) && !marked(0) && !marked(1);
  if (!markNow) fail("(a) contour de la colonne survolee non immediat");
  settle();
  const auto b1 = bounds();
  const bool widened = b1 != b0;
  if (widened && !(scrolled && pr->soundFocus() == 2 && b1[2].getWidth() > b0[2].getWidth())) fail("(a) colonnes deplacees sans necessite");
  if (!widened && pr->soundFocus() != 0) fail("(a) colonne servie changee sans changement de largeur");
  if (pr->soundPending()) fail("(a) changement encore en attente apres la transition");
  // puis glisser dans cette colonne : rien ne bouge pendant le geste ni juste après
  knob = knobIn(2);
  if (knob == nullptr) return blocked(id, "commande rotative introuvable apres le survol");
  const auto pc = centre(*knob);
  const float v0 = r.base(knob->boundId());
  r.move(*knob, pc);
  r.down(*knob, pc);
  r.drag(*knob, pc + juce::Point<float>(0.0f, -24.0f));
  r.m->refreshNow();
  const bool duringSame = bounds() == b1;
  r.up(*knob, pc + juce::Point<float>(0.0f, -24.0f));
  for (int i = 0; i < 3; ++i) r.m->refreshNow();
  const bool afterSame = bounds() == b1;
  const bool moved = r.base(knob->boundId()) != v0;
  if (!duringSame) fail("(a) colonnes deplacees pendant le glisser");
  if (!afterSame) fail("(a) colonnes deplacees juste apres le relachement");
  if (!moved) fail("(a) valeur non modifiee par le glisser");
  // (b) double-clic : retour à la valeur par défaut, colonnes immobiles
  r.doubleClick(*knob, pc);
  for (int i = 0; i < 2; ++i) r.m->refreshNow();
  const float def = paramSpec(knob->boundId()).defaultValue;
  if (std::abs(r.base(knob->boundId()) - def) > 1.0e-6f) fail("(b) double-clic sans retour a la valeur par defaut");
  if (bounds() != b1) fail("(b) colonnes deplacees pendant le double-clic");
  // (d) focus clavier amené dans une autre colonne : active au rafraîchissement suivant
  bool kbChecked = false;
  if (auto* k1 = knobIn(1)) {
    k1->grabKeyboardFocus();
    if (juce::Component::getCurrentlyFocusedComponent() == k1) {
      kbChecked = true;
      r.m->refreshNow();
      if (!(pr->soundActive() == 1 && marked(1))) fail("(d) focus clavier sans effet");
    }
  }
  // (e) colonne servie et colonne active conservées par onglet
  pr->setSoundFocus(2);
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 2));
  r.m->refreshLayout();
  auto* pr2 = dynamic_cast<SoundProbe*>(r.m->currentView());
  const int f2 = pr2 != nullptr ? pr2->soundFocus() : -1;
  if (pr2 != nullptr) pr2->setSoundFocus(1);
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 0));
  r.m->refreshLayout();
  const int f0 = pr->soundFocus(), a0 = pr->soundActive();
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 2));
  r.m->refreshLayout();
  const int f2b = pr->soundFocus(), a2b = pr->soundActive();
  if (!(f2 == 0 && f0 == 2 && a0 == 2 && f2b == 1 && a2b == 1)) fail("(e) colonne non conservee par onglet");
  const bool pass = bad == 0 && kbChecked;
  TK_CHECK(pass);
  tk::result(id, pass, "trois colonnes, dispatch JUCE reel (clauses remplacees par INC-13, lot R2-I) : (a) survol : contour immediat %d, colonne qui defile %d, elargie %d ; glisser : bornes inchangees "
                       "pendant %d et juste apres %d ; (b) double-clic = valeur par defaut ; (d) focus clavier verifie %d ; (e) par onglet %d/%d/%d ; ecarts %d%s%s",
             markNow, scrolled, widened, duringSame, afterSame, kbChecked, f2, f0, f2b, bad, first.empty() ? "" : " ; premier : ", first.c_str());
}

void runSoundResize() {
  const char* id = "SD-RESIZE";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  r.m->setInspectorOpen(false);
  r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 0));
  r.m->refreshLayout();
  auto* pr = dynamic_cast<SoundProbe*>(r.m->currentView());
  if (pr == nullptr) return runSoundResizeV2(r, id);  // R2-M : nouvelle vue
  if (pr->soundSolo()) return blocked(id, "trois colonnes attendues a 1440 x 900");
  pr->setSoundFocus(0);
  ContinuousControl* knob = nullptr;
  {
    std::vector<juce::Component*> all;
    collect(*pr->soundColumn(0), all);
    for (auto* c : all)
      if (auto* cc = dynamic_cast<ContinuousControl*>(c); knob == nullptr && cc != nullptr && cc->isShowing() && cc->form() == Form::Rotary) knob = cc;
  }
  if (knob == nullptr) return blocked(id, "commande rotative introuvable");
  Probe pb(*r.p);
  const auto pc = centre(*knob);
  const float v0 = r.base(knob->boundId());
  r.move(*knob, pc);
  r.down(*knob, pc);
  r.drag(*knob, pc + juce::Point<float>(0.0f, -12.0f));
  const auto peerPos = r.toPeer(*knob, pc + juce::Point<float>(0.0f, -30.0f));
  r.host->setSize(1000, 700);  // franchit le seuil : un moteur à la fois
  r.m->setSize(1000, 700);
  r.m->refreshLayout();
  const bool soloNow = pr->soundSolo();
  r.at(peerPos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier));
  r.at(peerPos, juce::ModifierKeys());
  const int begins = Probe::total(pb.begins), ends = Probe::total(pb.ends), open = pb.open();
  const bool moved = r.base(knob->boundId()) != v0;
  pb.userPhase = false;
  const int undo = r.countUndo();
  r.host->setSize(1440, 900);
  r.m->setSize(1440, 900);
  const bool pass = soloNow && begins == 1 && ends == 1 && open == 0 && moved && undo == 1;
  TK_CHECK(pass);
  tk::result(id, pass, "redimensionnement 1440 x 900 -> 1000 x 700 pendant un glisser (trois colonnes -> SOLO %d) : debuts %d, fins %d, ouverts %d, valeur modifiee %d, transactions Undo %d (1 attendue)",
             soloNow, begins, ends, open, moved, undo);
}

// R2-D (D-05) : SD-TYPE-GEST — l'hôte change le type d'un panneau pendant le glisser d'une de ses commandes (WS-S02).
void runSoundTypeGesture() {
  const char* id = "SD-TYPE-GEST";
  gJournal.scenario = id;
  int bad = 0;
  std::string first, detail;
  for (int variant = 0; variant < 2; ++variant) {  // 0 : paramètre qui reste (Cutoff) ; 1 : paramètre qui quitte le panneau (Res)
    Rig r;
    if (!r.ok()) return blocked(id, "pair de test indisponible");
    r.m->setInspectorOpen(false);
    r.hostSet(ParamId::FltWtType, 1.0f);
    r.m->showSubTab(1, sbd::testsupport::soundTabOld(*r.m, 1));
    r.m->refreshLayout();
    for (int i = 0; i < 8; ++i) r.m->refreshNow();
    const auto target = static_cast<ParamId>(idx(ParamId::FltWtType) + static_cast<int>(variant == 0 ? FltOff::Cutoff : FltOff::Res));
    const auto ids = [&r] {
      std::vector<int> v;
      for (auto* b : r.m->visibleControls()) v.push_back(idx(b->boundId()));
      std::sort(v.begin(), v.end());
      return v;
    };
    juce::Component* knob = nullptr;
    for (auto* b : r.m->visibleControls())
      if (b->boundId() == target) knob = &b->asComponent();
    if (knob == nullptr) return blocked(id, "commande du filtre WT introuvable");
    const juce::Component::SafePointer<juce::Component> safe(knob);  // une adresse réutilisée ne passe pas pour le même composant
    const auto alive = [&safe] { return safe.getComponent() != nullptr; };
    Probe pb(*r.p);
    const auto pc = centre(*knob);
    const auto p1 = r.toPeer(*knob, pc + juce::Point<float>(0.0f, -10.0f)), p2 = r.toPeer(*knob, pc + juce::Point<float>(0.0f, -30.0f));
    const auto down = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier);
    r.move(*knob, pc);
    r.down(*knob, pc);
    r.at(p1, down);
    const auto ids0 = ids();
    const float v1 = r.base(target);
    const int ends0 = Probe::total(pb.ends);
    r.hostSet(ParamId::FltWtType, 2.0f);  // automation de l'hôte : aucune transaction Undo
    for (int i = 0; i < 8; ++i) r.m->refreshNow();
    const bool survived = alive();
    const bool sameDuring = ids() == ids0;
    const int endsDuring = Probe::total(pb.ends) - ends0;
    r.at(p2, down);
    const bool continued = r.base(target) != v1;
    r.at(p2, juce::ModifierKeys());
    for (int i = 0; i < 8; ++i) r.m->refreshNow();
    const bool recomposed = ids() != ids0;
    const int begins = Probe::total(pb.begins), ends = Probe::total(pb.ends), open = pb.open();
    pb.userPhase = false;
    const int undo = r.countUndo();
    const bool ok = survived && sameDuring && endsDuring == 0 && continued && recomposed && begins == 1 && ends == 1 && open == 0 && undo == 1;
    detail += std::string(variant == 0 ? "parametre qui reste : " : " ; parametre qui quitte le panneau : ") + "meme composant " + std::to_string(survived) + ", composition inchangee pendant le geste " +
              std::to_string(sameDuring) + ", fins pendant le geste " + std::to_string(endsDuring) + ", geste poursuivi " + std::to_string(continued) + ", recomposition apres relachement " +
              std::to_string(recomposed) + ", debuts " + std::to_string(begins) + ", fins " + std::to_string(ends) + ", Undo " + std::to_string(undo);
    if (!ok) {
      ++bad;
      if (first.empty()) first = variant == 0 ? "parametre qui reste" : "parametre qui quitte le panneau";
    }
  }
  const bool pass = bad == 0;
  TK_CHECK(pass);
  tk::result(id, pass, "automation du type de filtre WT (1 -> 2) pendant un glisser, dispatch JUCE reel : %s ; ecarts %d", detail.c_str(), bad);
}

// ---------------------------------------------------------------- PB-N : NEXUS pendant un glisser
// RS-01 (B2-05, enregistré avant mesure) : fermeture de l'éditeur et redimensionnement pendant un glisser NEXUS et PLASMA ;
// gestes hôte appariés (aucun geste ouvert), édition suivante = une transaction Undo, aucun plantage. Glisser commencé au
// centre de la zone de manipulation (NEXUS) ou du canal (PLASMA).
void runResizeCloseDuringGesture() {
  const char* id = "RS-01";
  gJournal.scenario = id;
  int cases = 0, bad = 0;
  std::string first, detail;
  for (ParamId pid : {ParamId::WtX, ParamId::OutGain})
    for (int cut = 0; cut < 2; ++cut) {  // 0 : fermeture, 1 : redimensionnement 1200 x 800 et zoom 75 %, puis relâchement
      Rig r;
      if (!r.ok()) return blocked(id, "pair de test indisponible");
      r.m->showSpace(0);
      r.m->refreshLayout();
      auto* c = findControl(*r.m, pid);
      if (c == nullptr) return blocked(id, std::string("commande introuvable : ") + paramSpec(pid).stableId);
      const bool plasma = c->form() != Form::Rotary;
      const auto pt = plasma ? c->channelBox().getCentre() : centre(*c);
      const auto to = pt + juce::Point<float>(0.0f, -10.0f);
      const auto releasePeer = r.toPeer(*c, to);
      Probe pr(*r.p);
      r.move(*c, pt);
      r.down(*c, pt);
      r.drag(*c, to);
      const int began = Probe::total(pr.begins);
      int openCut = 0, openRelease = 0;
      if (cut == 0) {
        r.destroyEditor();
        openCut = pr.open();
      } else {
        r.m->setSize(1200, 800);
        r.m->setZoomPercent(75);
        r.m->refreshLayout();
        r.at(releasePeer, juce::ModifierKeys());
        openRelease = pr.open();
      }
      r.destroyEditor();
      const int openEnd = pr.open();
      pr.userPhase = false;
      const int undoNext = undoAfterReopen(*r.p);
      ++cases;
      const bool good = began > 0 && openCut == 0 && openRelease == 0 && openEnd == 0 && pr.maxD() <= 1 && undoNext == 1;
      const std::string tag = std::string(plasma ? "PLASMA " : "NEXUS ") + paramSpec(pid).stableId + (cut == 0 ? " fermeture" : " redimensionnement");
      detail += (detail.empty() ? "" : " ; ") + tag + " : begin " + std::to_string(began) + ", ouverts " + std::to_string(openCut + openRelease) + "/" +
                std::to_string(openEnd) + ", Undo suivant " + std::to_string(undoNext);
      if (!good) {
        ++bad;
        if (first.empty()) first = tag;
      }
    }
  tk::result(id, bad == 0, "fermeture et redimensionnement pendant un glisser : %d cas, defauts %d%s%s ; %s", cases, bad, first.empty() ? "" : " premier ",
             first.c_str(), detail.c_str());
}

void runNexusCut(const char* id, int mode) {
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  ParamId pid = ParamId::WtX;
  ContinuousControl* c = nullptr;
  if (mode == 3) {  // NEXUS d'un panneau contextuel : DST WT1 D2 Playback (type D2 GLITCH)
    pid = ParamId::DstWt1D2Speed;
    r.hostSet(ParamId::DstWt1Type, 6.0f);
    for (int t = 0; t < r.m->numTabs(1) && c == nullptr; ++t)
      for (int k = 0; k < r.m->numSubContexts(1, t) && c == nullptr; ++k) {
        r.m->showSubContext(1, t, k);
        r.m->refreshLayout();
        c = findControl(*r.m, pid);
      }
  } else {
    r.m->showSpace(0);
    r.m->refreshLayout();
    c = findControl(*r.m, pid);
  }
  if (c == nullptr) return blocked(id, std::string("commande introuvable : ") + paramSpec(pid).stableId);
  juce::Component::SafePointer<juce::Component> alive(c);
  UiLog log(paramSpec(pid).stableId);
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  const auto pt = centre(*c);
  const auto releasePeer = r.toPeer(*c, pt + juce::Point<float>(0.0f, -10.0f));
  r.move(*c, pt);
  r.down(*c, pt);
  r.drag(*c, pt + juce::Point<float>(0.0f, -10.0f));
  const int began = Probe::total(pr.begins);
  std::string what;
  int openAfterCut = 0, openAfterRelease = -1;
  bool destroyed = false;
  if (mode == 1) {
    what = "destruction de l'editeur pendant le glisser";
    c->removeMouseListener(&log);
    r.destroyEditor();
    openAfterCut = pr.open();
  } else if (mode == 2) {
    what = "changement d'espace pendant le glisser, puis relachement";
    r.m->showSpace(1);
    r.m->refreshLayout();
    openAfterCut = pr.open();
    r.at(releasePeer, juce::ModifierKeys());
    openAfterRelease = pr.open();
    if (alive != nullptr) c->removeMouseListener(&log);
  } else {
    what = "type DST WT1 change par l'hote pendant le glisser (panneau contextuel), puis relachement";
    pr.userPhase = false;
    r.hostSet(ParamId::DstWt1Type, 1.0f);  // N1 FOLD
    r.m->refreshLayout();
    pr.userPhase = true;
    destroyed = alive == nullptr;
    openAfterCut = pr.open();
    r.at(releasePeer, juce::ModifierKeys());
    openAfterRelease = pr.open();
    if (alive != nullptr) c->removeMouseListener(&log);
  }
  r.destroyEditor();
  const int openAfterDestroy = pr.open();
  pr.userPhase = false;
  const int ui = gJournal.uiEvents(id);
  const int undo = r.countUndo();
  if (ui == 0 || began == 0) return blocked(id, "glisser non recu par la commande");
  const bool defect = pr.maxD() > 1 || (mode == 1 ? openAfterCut > 0 : (openAfterRelease > 0 || openAfterDestroy > 0));
  const std::string status = defect ? "REPRODUIT" : "NON REPRODUIT";
  const std::string detail = what + (mode == 3 ? std::string(destroyed ? " (commande detruite par la reconstruction)" : " (commande conservee)") : std::string()) +
                             " : begin " + std::to_string(began) + ", ouverts apres coupure " + std::to_string(openAfterCut) + ", apres relachement " +
                             std::to_string(openAfterRelease) + ", apres destruction finale " + std::to_string(openAfterDestroy);
  summarize(id, &pr, status, detail + " ; lot : B2 (gestes NEXUS)", undo, 0, 0);
  // PB-N1 : 0.4.1 referme le geste dans le destructeur (BE-05 attendu) : assertion de non-régression ; N2, N3 : caractérisation
  tk::result(id, mode == 1 ? !defect : true, "[REPRODUCTION, dispatch JUCE reel] %s ; %s : %s, profondeur max %d, transactions Undo %d", status.c_str(),
             paramSpec(pid).stableId, detail.c_str(), pr.maxD(), undo);
}

// ---------------------------------------------------------------- PB-J : prise en main des PLASMA (DB2-02 : aucun saut involontaire)
void runJump(const char* id, ParamId pid, float start, const char* where, juce::Point<float> (*at)(juce::Component&), bool outsideManipulation) {
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  // R2-I (INC-01) : Inspector ouvert explicitement (il l'était par défaut à l'écriture de ce test) : les points de clic
  // relatifs (labelLeft, valueRight) valent pour cette disposition ; critère inchangé
  r.m->setInspectorOpen(true);
  r.m->showSpace(0);
  r.m->refreshLayout();
  auto* c = plasmaSubject(r, pid);  // R2-J : sujet PLASMA posé par le test (PERFORMANCE n'a plus ces glissières)
  if (c == nullptr) return blocked(id, std::string("commande introuvable : ") + paramSpec(pid).stableId);
  r.hostSet(pid, start);
  UiLog log(paramSpec(pid).stableId);
  c->addMouseListener(&log, false);
  Probe pr(*r.p);
  const double v0 = r.base(pid);
  const auto pt = at(*c);
  r.move(*c, pt);
  r.down(*c, pt);
  r.up(*c, pt);
  const double v1 = r.base(pid);
  r.pause();
  r.down(*c, pt);  // seconde prise au même point
  r.up(*c, pt);
  const double v2 = r.base(pid);
  c->removeMouseListener(&log);
  pr.userPhase = false;
  const auto& s = paramSpec(pid);
  const double span = s.maxValue - s.minValue;
  const int ui = gJournal.uiEvents(id);
  r.destroyEditor();
  const int undo = r.countUndo();
  if (ui == 0) return blocked(id, "aucun evenement recu par le composant");
  const bool jump1 = std::abs(v1 - v0) > 0.02 * span, regrab = std::abs(v2 - v1) > 0.01 * span;
  // hors zone de manipulation : aucun changement attendu ; dans le canal : position absolue au premier clic (DB2-02), stable ensuite
  const bool defect = outsideManipulation ? (jump1 || regrab) : regrab;
  const std::string status = defect ? "REPRODUIT" : "NON REPRODUIT";
  char d[300];
  std::snprintf(d, sizeof d, "%s : %.4f -> %.4f (2e prise %.4f) ; %s", where, v0, v1, v2,
                outsideManipulation ? "aucun changement attendu (hors zone de manipulation)" : "position absolue attendue au 1er clic, stable au 2e");
  summarize(id, &pr, status, d, undo, v1, outsideManipulation ? v0 : v1);
  // DB2-08 : assertions corrigées (sauts reproduits avant correction : PB/*/pb-summary.csv). Hors zone : aucun changement,
  // aucun geste, aucune écriture, aucune transaction ; dans le canal : stable à la reprise, gestes appariés.
  const bool ok = outsideManipulation ? (!defect && Probe::total(pr.begins) == 0 && Probe::total(pr.writes) == 0 && undo == 0)
                                      : (!defect && pr.open() == 0 && Probe::total(pr.begins) == Probe::total(pr.ends) && pr.maxD() <= 1);
  tk::result(id, ok, "[PERMANENT DB2-08, dispatch JUCE reel] %s ; %s %s ; gestes %d, ecritures %d, profondeur max %d, residuel %d, transactions Undo %d", status.c_str(),
             s.stableId, d, Probe::total(pr.begins), Probe::total(pr.writes), pr.maxD(), pr.open(), undo);
}


// ================================================================ B2-03.2 : contrat PLASMA (DB2-02, DB2-08, DB2-09)
// Critères enregistrés avant mesure : PLAS-Z (B2-ACCEPTANCE-CRITERIA.md) et EC19-FIX (B2-00-ADDENDUM-B2-03.md §4).
// Les trois PLASMA de production : out.gain (vertical), cross.master (Z du Core, vertical), perf.balance (horizontal). Rendu
// R1 ou 0.4.1 selon le gabarit (CE-B2-02) ; le rendu observé à chaque zoom est publié dans le résultat (B2-03 : out.gain et
// perf.balance en 0.4.1 ; B2-04 : les trois en R1). Le contrat d'interaction est le même pour tous.

// R2-K (K-7, 2026-12-02) : PLAS-Z et EC19-FIX retirés de la barrière et des sources : plus aucun PLASMA dans le produit
// (la famille n'existait que dans la PERFORMANCE de R2-J ; elle reste au laboratoire). Raison : K-PERFORMANCE-2/
// K-RETIRED-CRITERIA.csv ; code de mesure : historique git (commit 6f76b55). Le composant PLASMA reste jugé par PB-J1 à
// PB-J4 (DB2-08, permanents) sur les sujets posés par le test (plasmaSubject, méthode de R2-J).

ContinuousControl* findPlasma(MainEditor& m, ParamId id) {
  for (auto* b : m.visibleControls())
    if (b->boundId() == id)
      if (auto* cc = dynamic_cast<ContinuousControl*>(&b->asComponent()); cc != nullptr && cc->form() != Form::Rotary) return cc;
  return nullptr;
}

// fenêtre du banc : 1440 x 900 à 75 et 100 % (configurations UI04 : surface logique 1920 x 1200 et 1440 x 900) ;
// à 150 %, fenêtre agrandie pour garder une surface logique de 1440 x 900 (la vue PERFORMANCE entière, sans défilement)
int winW(int z) { return z > 100 ? 1440 * z / 100 : 1440; }
int winH(int z) { return z > 100 ? 900 * z / 100 : 900; }

void runPlasmaZones() {
  tk::info("RETIRE PLAS-Z (R2-K) : plus aucun PLASMA dans le produit (nouvelle PERFORMANCE) ; voir K-RETIRED-CRITERIA.csv");
}

void runPlasmaDoubleClickContract() {
  tk::info("RETIRE EC19-FIX (R2-K) : plus aucun PLASMA dans le produit (nouvelle PERFORMANCE) ; voir K-RETIRED-CRITERIA.csv");
}


// ================================================================ B2-03.4 : SYNAPTIC TRACK (critères enregistrés avant mesure)
// TRK-G    couverture : chaque SynapticTrack et chaque TabStrip visible (12 configurations, tous contextes) est rendu en R1
//          dans son mode historique si tous ses textes tiennent sans troncature, sinon garde le rendu 0.4.1 (raison
//          publiée) ; aucun texte tronqué.
// TRK-MAP  pour chaque piste R1 en segments visible (zooms 75, 100 et 150 %), un clic (dispatch réel) au centre du segment k
//          affiché pose l'index k sur l'hôte et à l'écran, pour tous les k (extrémités comprises) ; Origine / Fin
//          donnent la première et la dernière option ; un geste par clic, aucun geste résiduel.
// TRK-TABS pour chaque barre d'onglets R1 visible, un clic au centre de l'onglet k active l'onglet k.
void runTrackContract() {
  // Les pistes et coupes historiques gardent leurs propres compteurs.
  int legacy = 0, t5Layouts = 0, t5LayoutBad = 0, t5Bars = 0, t5Tabs = 0, t5TabBad = 0;
  int t5Keys = 0, t5Menus = 0, t5Moves = 0, t5Bad = 0;
  int seenTracks = 0, r1Tracks = 0, seenTabs = 0, r1Tabs = 0, noReason = 0, clipped = 0;
  std::map<std::string, int> blockedWhy;
  {
    auto p = std::make_unique<SubdestrucktProcessor>();
    p->prepareToPlay(48000.0, 256);
    std::unique_ptr<juce::AudioProcessorEditor> ed(p->createEditorIfNeeded());
    auto& m = *dynamic_cast<MainEditor*>(ed.get());
    for (auto sz : {std::pair<int, int>{1440, 900}, {2560, 1600}, {1920, 1200}})
      for (int z : {75, 100, 125, 150}) {
        m.setSize(sz.first, sz.second);
        m.setZoomPercent(z);
        m.setInspectorOpen(sz.first != 2560);  // J2 : état fermé de la deuxième configuration
        for (int s2 = 0; s2 < 4; ++s2)
          for (int t = 0; t < m.numTabs(s2); ++t)
            for (int k = 0; k < m.numSubContexts(s2, t); ++k) {
              m.showSubContext(s2, t, k);
              m.refreshLayout();
              std::vector<juce::Component*> all;
              collect(m, all);
              if (s2 == 3) {
                ++t5Layouts;
                auto* view = dynamic_cast<TensorView*>(m.viewport().getViewedComponent());
                if (!view || view->tracks().selected() != k) ++t5LayoutBad;
                int segmented = 0, menus = 0;
                for (auto* c : all) {
                  if (!m.isVisibleInEditor(c)) continue;
                  if (auto* tab = dynamic_cast<TabStrip*>(c); tab && m.barComponent().isParentOf(tab)) {
                    ++t5Bars;
                    if (tab->count() != 4 || tab->name(3) != "TENSOR" || tab->current() != 3 || !tab->textFits()) ++t5LayoutBad;
                    for (int i = 0; i < tab->count(); ++i) {
                      const auto box = tab->tabBox(i);
                      if (box.isEmpty() || !tab->getLocalBounds().toFloat().contains(box) ||
                          (i && box.intersects(tab->tabBox(i - 1)))) ++t5LayoutBad;
                    }
                  }
                  if (!view || !view->isParentOf(c)) continue;
                  if (auto* menu = dynamic_cast<MicroChoice*>(c)) {
                    ++menus;
                    if (!menu->textFits() || menu->optionsShown().size() != choiceCount(menu->boundId())) ++t5LayoutBad;
                  }
                  if (auto* keys = dynamic_cast<TensorKeys*>(c);
                      keys && paramSpec(keys->boundId()).type == ParamType::Choice) {
                    ++segmented;
                    const int n = choiceCount(keys->boundId());
                    if (keys->optionsShown().size() != n) ++t5LayoutBad;
                    for (int i = 0; i < n; ++i) {
                      const bool hidden = keys->bank() >= 0 && keys->bank() != i / 8;
                      const auto box = keys->keyBox(i);
                      if (hidden != box.isEmpty() || (!hidden && !keys->getLocalBounds().contains(box))) ++t5LayoutBad;
                    }
                  }
                }
                if (menus != 6 || segmented != 3) ++t5LayoutBad;
                continue;
              }
              ++legacy;
              for (auto* c : all) {
                if (!m.isVisibleInEditor(c)) continue;
                if (auto* tr = dynamic_cast<SynapticTrack*>(c)) {
                  ++seenTracks;
                  if (tr->r1()) ++r1Tracks;
                  else {
                    noReason += tr->r1BlockReason().isEmpty() ? 1 : 0;
                    ++blockedWhy[tr->r1BlockReason().toStdString()];
                  }
                  clipped += tr->textFits() ? 0 : 1;
                } else if (auto* tb = dynamic_cast<TabStrip*>(c)) {
                  ++seenTabs;
                  if (tb->r1()) ++r1Tabs;
                  else ++blockedWhy["onglets : largeur R1 insuffisante"];
                  clipped += tb->textFits() ? 0 : 1;
                }
              }
            }
      }
    p->editorBeingDeleted(ed.get());
  }
  juce::String detail;
  int shown = 0;
  for (const auto& [why, n] : blockedWhy)
    if (shown++ < 10) detail << juce::String::fromUTF8(why.c_str()) << " x" << n << " ; ";
  const bool geometry = legacy == 12 * 99 && t5Layouts == 48 && t5Bars == 48 && t5LayoutBad == 0;
  tk::info("TRK-G T5 : %d contextes, %d barres, %d ecarts", t5Layouts, t5Bars, t5LayoutBad);
  const bool okG = geometry && seenTracks > 0 && r1Tracks > 0 && seenTabs > 0 && noReason == 0 && clipped == 0;
  tk::result("TRK-G", okG, "SYNAPTIC : %d pistes visibles (12 configurations, tous contextes), R1 %d ; %d barres d'onglets, R1 %d ; sans raison %d, "
             "textes tronques %d ; raisons : %s", seenTracks, r1Tracks, seenTabs, r1Tabs, noReason, clipped, detail.toRawUTF8());

  // TRK-MAP et TRK-TABS : dispatch réel
  int segChecks = 0, segFails = 0, keyFails = 0, gestureFails = 0, tabChecks = 0, tabFails = 0, tracksTested = 0;
  std::string firstFail;
  for (int z : {75, 100, 150}) {
    Rig r(40, winW(z), winH(z));
    if (!r.ok()) return blocked("TRK-MAP", "pair de test indisponible");
    r.m->setZoomPercent(z);
    for (int s2 = 0; s2 < 3; ++s2)
      for (int t = 0; t < r.m->numTabs(s2); ++t)
        for (int k = 0; k < r.m->numSubContexts(s2, t); ++k) {
          r.m->showSubContext(s2, t, k);
          r.m->refreshLayout();
          std::vector<juce::Component*> all;
          collect(*r.m, all);
          std::vector<juce::Component::SafePointer<SynapticTrack>> tracks;
          std::vector<juce::Component::SafePointer<TabStrip>> tabs;
          for (auto* c : all) {
            if (auto* tr = dynamic_cast<SynapticTrack*>(c)) tracks.emplace_back(tr);
            if (auto* tb = dynamic_cast<TabStrip*>(c)) tabs.emplace_back(tb);
          }
          // pistes d'abord : un clic peut reconstruire la vue (types, algorithmes) ; pointeurs sûrs
          for (auto& sp : tracks) {
            SynapticTrack* tr = sp.getComponent();
            if (tr == nullptr || !r.m->isVisibleInEditor(tr) || !tr->isShowing() || !tr->r1() || !tr->segmented() || !tr->isEnabled()) continue;
            ++tracksTested;
            const ParamId id = tr->boundId();
            const int n = tr->count();
            Probe pr(*r.p);
            for (int seg = 0; seg < n && sp != nullptr; ++seg) {
              const auto pt = sp->segmentBox(seg).getCentre();
              r.move(*sp, pt);
              r.down(*sp, pt);
              r.up(*sp, pt);
              r.pause();
              ++segChecks;
              const int host = static_cast<int>(std::lround(r.base(id)));
              const int shown = sp != nullptr ? static_cast<int>(std::lround(sp->shownBase())) : host;
              if (host != seg || shown != seg) {
                ++segFails;
                if (firstFail.empty()) firstFail = std::string(paramSpec(id).stableId) + " segment " + std::to_string(seg) + " -> " + std::to_string(host);
              }
            }
            if (sp != nullptr) {
              sp->keyPressed(juce::KeyPress(juce::KeyPress::homeKey));
              keyFails += static_cast<int>(std::lround(r.base(id))) == 0 ? 0 : 1;
            }
            if (sp != nullptr) {
              sp->keyPressed(juce::KeyPress(juce::KeyPress::endKey));
              keyFails += static_cast<int>(std::lround(r.base(id))) == n - 1 ? 0 : 1;
            }
            pr.userPhase = false;
            gestureFails += (pr.open() == 0 && pr.maxD() <= 1 && Probe::total(pr.begins) == Probe::total(pr.ends)) ? 0 : 1;
            r.m->refreshLayout();
          }
          // puis une barre d'onglets : seul l'état de l'onglet est vérifié (la navigation peut reconstruire la vue)
          for (auto& sp : tabs) {
            TabStrip* tb = sp.getComponent();
            if (tb == nullptr || !r.m->isVisibleInEditor(tb) || !tb->isShowing() || !tb->r1() || tb->count() < 2 || !tb->isEnabled()) continue;
            const int before = tb->current();
            const int target = (before + 1) % tb->count();
            const auto pt = tb->tabBox(target).getCentre();
            r.move(*tb, pt);
            r.down(*tb, pt);
            r.up(*tb, pt);
            r.pause();
            ++tabChecks;
            if (sp != nullptr && sp->current() != target) ++tabFails;
            if (sp != nullptr) sp->setCurrent(before);
            r.m->showSubContext(s2, t, k);
            r.m->refreshLayout();
            break;
          }
        }
    // T5. Atteindre la quatrième touche dans la barre réelle depuis
    // PERFORMANCE. Aucune sélection programmatique de l'espace cible.
    r.m->setInspectorOpen(false);
    r.m->showSpace(0);
    r.m->refreshLayout();
    std::vector<juce::Component*> bar;
    collect(r.m->barComponent(), bar);
    for (auto* component : bar) {
      auto* tabs = dynamic_cast<TabStrip*>(component);
      if (!tabs || !tabs->isShowing() || tabs->count() != 4 || tabs->name(3) != "TENSOR") continue;
      const auto pt = tabs->tabBox(3).getCentre();
      const auto before = r.p->snapshotState();
      r.move(*tabs, pt);
      r.down(*tabs, pt);
      r.up(*tabs, pt);
      r.pause();
      ++t5Tabs;
      if (tabs->current() != 3 || r.m->space() != 3 || r.p->snapshotState() != before) ++t5TabBad;
      break;
    }
    auto* view = dynamic_cast<TensorView*>(r.m->viewport().getViewedComponent());
    if (!view || !view->isShowing()) {
      ++t5TabBad;
      continue;
    }
    for (int sub = 0; sub < 4; ++sub) {
      auto& tracks = view->tracks();
      const auto target = tracks.keyBox(sub).toFloat().getCentre();
      r.move(tracks, target);
      r.down(tracks, target);
      r.up(tracks, target);
      r.pause();
      if (tracks.selected() != sub) ++t5Bad;
      for (auto* b : r.m->visibleControls()) {
        auto& control = b->asComponent();
        const auto id = b->boundId();
        if (!view->isParentOf(&control) || !isTensorParam(id) || paramSpec(id).type != ParamType::Choice) continue;
        auto* keys = dynamic_cast<TensorKeys*>(&control);
        auto* menu = dynamic_cast<MicroChoice*>(&control);
        if ((!keys && !menu) || !control.isShowing() || !control.isEnabled()) {
          ++t5Bad;
          continue;
        }
        if (keys) ++t5Keys;
        else ++t5Menus;
        const int n = choiceCount(id);
        const int original = juce::roundToInt(r.base(id));
        if (menu) menu->grabKeyboardFocus();
        // Chaque visite change effectivement l'option. Les listes répondent
        // au clavier via le pair JUCE, les touches au clic sur leur centre.
        for (int step = 1; step <= n; ++step) {
          const int value = (original + step) % n;
          Probe probe(*r.p);
          if (keys) {
            const auto box = keys->keyBox(value);
            if (box.isEmpty()) { ++t5Bad; continue; }
            const auto pt = box.toFloat().getCentre();
            r.move(*keys, pt);
            r.down(*keys, pt);
            r.up(*keys, pt);
            r.pause();
          } else {
            const auto code = value ? juce::KeyPress::rightKey : juce::KeyPress::homeKey;
            if (!menu->hasKeyboardFocus(false) || !r.peer->handleKeyPress(juce::KeyPress(code))) ++t5Bad;
          }
          ++t5Moves;
          // Les seuls choix automatisables sont Pattern et RATE. Les
          // autres documentent une valeur sans fabriquer un geste hôte.
          const int gestures = id == ParamId::TensorPattern || id == ParamId::TensorTimingDivision ? 1 : 0;
          if (juce::roundToInt(r.base(id)) != value || juce::roundToInt(b->shownBase()) != value ||
              Probe::total(probe.writes) != 1 || probe.writes[idx(id)] != 1 || probe.open() ||
              probe.maxD() != gestures || Probe::total(probe.begins) != gestures || Probe::total(probe.ends) != gestures ||
              probe.begins[idx(id)] != gestures || probe.ends[idx(id)] != gestures) ++t5Bad;
        }
      }
    }
  }
  tk::info("TRK-MAP T5 : %d pistes, %d listes, %d choix, %d ecarts. TRK-TABS T5 : %d clics, %d ecarts",
           t5Keys, t5Menus, t5Moves, t5Bad, t5Tabs, t5TabBad);
  const bool tensorMap = geometry && t5Keys == 3 * 4 * 3 && t5Menus == 3 * 4 * 6 && t5Moves == 3 * 4 * 71 && t5Bad == 0;
  const bool okMap = tensorMap && tracksTested > 0 && segChecks > 0 && segFails == 0 && keyFails == 0 && gestureFails == 0;
  tk::result("TRK-MAP", okMap, "pistes R1 en segments (zooms 75/100/150) : %d pistes, %d segments cliques, ecarts segment/hote/affichage %d%s%s, "
             "Origine/Fin en echec %d, gestes non apparies %d", tracksTested, segChecks, segFails, firstFail.empty() ? "" : " : ", firstFail.c_str(),
             keyFails, gestureFails);
  const bool okTabs = t5Tabs == 3 && t5TabBad == 0 && tabChecks > 0 && tabFails == 0;
  tk::result("TRK-TABS", okTabs, "barres d'onglets R1 : %d clics, onglet active different de l'onglet clique %d", tabChecks, tabFails);
}


// PANIC-SAFE (B2-03.6) : comportement fonctionnel historique, aucune activation parasite (dispatch JUCE réel) : un clic
// déclenche exactement un Panic ; un appui relâché hors de la touche, un survol et une molette n'en déclenchent aucun ;
// la touche reste identifiable (libellé PANIC, rendu de sûreté R1).
void runPanicSafety() {
  const char* id = "PANIC-SAFE";
  gJournal.scenario = id;
  Rig r;
  if (!r.ok()) return blocked(id, "pair de test indisponible");
  auto* pb = dynamic_cast<ActionCell*>(&r.m->panicButton());
  if (pb == nullptr) return blocked(id, "bouton PANIC introuvable");
  juce::AudioBuffer<float> buf(2, 256);
  juce::MidiBuffer midi;
  const auto panics = [&] {
    r.p->processBlock(buf, midi);
    return static_cast<int>(r.p->telemetry().panics.load());
  };
  // JUCE tests the live OS pointer during mouseDrag, even for an injected event.
  // Keep this virtual peer off all screens without moving the user's pointer.
  r.host->setTopLeftPosition(juce::Desktop::getInstance().getDisplays().getTotalBounds(false).getRight() + 1, r.host->getY());
  const int p0 = panics();
  const auto c = pb->getLocalBounds().toFloat().getCentre();
  r.move(*pb, c);  // survol
  r.wheel(*pb, c, 0.3f);  // molette
  const int afterHover = panics();
  r.down(*pb, c);  // appui puis relâchement hors de la touche
  r.drag(*pb, {c.x, c.y + 80.0f});
  r.up(*pb, {c.x, c.y + 80.0f});
  r.pause();
  const int afterDragOff = panics();
  r.move(*pb, c);
  r.down(*pb, c);  // clic franc
  r.up(*pb, c);
  r.pause();
  const int afterClick = panics();
  const bool identifiable = pb->getButtonText() == "PANIC" && pb->danger() && pb->r1();
  const bool ok = afterHover == p0 && afterDragOff == p0 && afterClick == p0 + 1 && identifiable;
  tk::result(id, ok, "PANIC : survol et molette %d, appui relache hors touche %d, clic %d (attendu : 0, 0, 1) ; libelle PANIC et rendu de surete R1 %d",
             afterHover - p0, afterDragOff - p0, afterClick - p0, identifiable);
}

juce::Point<float> labelTop(juce::Component& c) { return {c.getWidth() * 0.5f, 4.0f}; }
juce::Point<float> labelLeft(juce::Component& c) { return {c.getWidth() * 0.12f, c.getHeight() * 0.5f}; }
juce::Point<float> valueRight(juce::Component& c) { return {c.getWidth() * 0.86f, c.getHeight() * 0.5f}; }
juce::Point<float> channelCentre(juce::Component& c) { return {c.getWidth() * 0.5f, c.getHeight() * 0.5f}; }

void writeJournal() {
  const char* dir = std::getenv("SBD_B2_OUT");
  if (dir == nullptr || *dir == 0) return;
  const juce::File d(juce::String::fromUTF8(dir));
  d.createDirectory();
  std::ofstream ev(d.getChildFile("pb-events.csv").getFullPathName().toStdString(), std::ios::binary);
  ev << "scenario;seq;source;event;param;value;depth\n";
  for (auto& l : gJournal.events) ev << l << "\n";
  std::ofstream su(d.getChildFile("pb-summary.csv").getFullPathName().toStdString(), std::ios::binary);
  su << "scenario;status;begins;ends;max_depth;residual;outside_writes;undo_transactions;value;expected;detail\n";
  for (auto& l : gJournal.summary) su << l << "\n";
  std::ofstream pl(d.getChildFile("pb-platform.txt").getFullPathName().toStdString(), std::ios::binary);
  pl << "os: " << juce::SystemStats::getOperatingSystemName().toStdString() << "\njuce: " << juce::SystemStats::getJUCEVersion().toStdString()
     << "\ndouble-click timeout ms: " << juce::MouseEvent::getDoubleClickTimeout()
     << "\nbanc: editeur reel dans un hote de test (TestPeer : couche fenetre de l'OS remplacee), evenements injectes par ComponentPeer::handleMouseEvent\n";
}

}  // namespace

void testGestureReproduction() {
  std::fprintf(stderr, "[ARCH-UI-04-R2-B2-01 : reproductions PB-01 / PB-02 / PB-N / PB-J]\n");
  hypotheticalH04();
  runDoubleClick("PB-01a", ParamId::WtX, 0.8f);
  runDoubleClick("PB-01b", ParamId::OutGain, 0.0f);
  runLinearHValueDoubleClick();
  runDefaultPaths();
  runWheelThenClick();
  runWheelThenKey();
  runMultiInstance();
  runCore("PB-02a", Cut::Destroy);
  runCore("PB-02b", Cut::HideSpace);
  runCore("PB-02c", Cut::Modal);
  runEnvelope();
  runEnvelopeClose();
  runCore("PB-02e", Cut::Resize);
  {  // CORE-11 : fermeture garantie des gestes du Core (destruction, masquage ; modal et redimensionnement : au relâchement)
    const auto& a = gCoreCuts["PB-02a"];
    const auto& b = gCoreCuts["PB-02b"];
    const auto& c = gCoreCuts["PB-02c"];
    const auto& e = gCoreCuts["PB-02e"];
    const bool destroyOk = a.ran && a.began == 2 && a.ends == 2 && a.openAfterCut == 0 && a.undoNext == 1;
    const bool hideOk = b.ran && b.began == 2 && b.openAfterCut == 0 && b.openAfterRelease == 0 && b.writesAfterCut == 0 && b.undoNext == 1;
    const bool keepOk = c.ran && e.ran && c.openAfterCut == 2 && e.openAfterCut == 2 && c.openAfterRelease == 0 && e.openAfterRelease == 0 && c.undoNext == 1 && e.undoNext == 1;
    const bool ok = destroyOk && hideOk && keepOk;
    TK_CHECK(ok);
    tk::result("CORE-11", ok,
               "destruction pendant un glisser : debuts %d, fins %d, ouverts %d, Undo suivant %d ; masquage : ouverts au masquage %d, ecritures au relachement tardif %d, "
               "Undo suivant %d ; modal et redimensionnement : geste poursuivi (ouverts %d et %d), referme au relachement (%d et %d), Undo suivant %d et %d",
               a.began, a.ends, a.openAfterCut, a.undoNext, b.openAfterCut, b.writesAfterCut, b.undoNext, c.openAfterCut, e.openAfterCut, c.openAfterRelease, e.openAfterRelease,
               c.undoNext, e.undoNext);
  }
  runNexusCut("PB-N1", 1);
  runNexusCut("PB-N2", 2);
  runNexusCut("PB-N3", 3);
  runJump("PB-J1", ParamId::OutGain, 0.0f, "clic sur le libelle du PLASMA vertical", labelTop, true);
  runJump("PB-J2", ParamId::PerfBalance, 0.5f, "clic sur le libelle du PLASMA horizontal", labelLeft, true);
  runJump("PB-J3", ParamId::PerfBalance, 0.5f, "clic sur la valeur du PLASMA horizontal", valueRight, true);
  runJump("PB-J4", ParamId::OutGain, 0.0f, "clic dans le canal puis reprise au meme point", channelCentre, false);
  runPlasmaZones();
  runPlasmaDoubleClickContract();
  runTrackContract();
  runPanicSafety();
  runResizeCloseDuringGesture();
  runSoundFocus();
  runSoundResize();
  runSoundTypeGesture();
  juce::ModifierKeys::currentModifiers = juce::ModifierKeys();  // aucun état clavier simulé laissé aux tests suivants
  writeJournal();
}
