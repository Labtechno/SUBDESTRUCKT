// SUBDESTRUCKT — ARCH-UI-04-R2-I — corrections immédiates de l'interface (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure : docs/ARCH-UI-04-R2/I-CORRECTIONS/README.md.
//  RI-TIP-01..03   INC-11 a : bulles d'aide entières (inventaire de toutes les bulles, rendu réel de la bulle).
//  RI-NET-01..03   INC-04 : étiquettes « SOURCE → DESTINATION » du réseau FM / CROSS, arcs distincts.
//  RI-ENV-01       INC-16 a : étiquettes et poignées de l'éditeur d'enveloppe.
//  RI-DIAG-01      R-10 : lignes « Network » de DIAGNOSTICS entières.
//  RI-HOLD-01..06  INC-10 : maintien de crête des lectures en dB.
//  RI-INSP-01..04  INC-01 : Inspector toujours fermé à l'ouverture.
//  RI-COL-01..06   INC-13 : colonnes de SOUND DESIGN (contour immédiat, élargissement au survol seulement si nécessaire).
// Les critères « tests existants inchangés » (RI-NET-04, RI-ENV-02, RI-DIAG-02, RI-HOLD-07, RI-COL-07) sont jugés par la
// barrière sur les identifiants d'origine.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "S7Compat.h"
#include "core/Parameters.h"
#include "core/Topology.h"
#include "plugin/PluginProcessor.h"
#include "support/HeadlessPeer.h"
#include "ui/Components.h"
#include "ui/CurveEditors.h"
#include "ui/DisplayPrefs.h"
#include "ui/FlowPanel.h"
#include "ui/MainEditor.h"
#include "ui/ModEditors.h"
#include "ui/Monitors.h"
#include "ui/NeuralViews.h"
#include "ui/PeakHold.h"
#include "ui/SoundLayout.h"
#include "ui/SymbioticLook.h"
#include "ui/TelemetryWatch.h"
#include "ui/Views.h"
#include "ui/r2/R2Flow.h"
#include "ui/r2/R2Hud.h"
#include "ui/r2/R2Painters.h"
#include "SoundTabs.h"

using namespace sbd;
using namespace sbd::ui;

namespace {

using Clock = std::chrono::steady_clock;
double msBetween(Clock::time_point a, Clock::time_point b) { return std::chrono::duration<double, std::milli>(b - a).count(); }

// éditeur réel dans un hôte de test, dans son ÉTAT D'OUVERTURE (aucun réglage de l'Inspector), événements souris réels
struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  sbd::testsupport::TestHost host;
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  sbd::testsupport::TestPeer* peer = nullptr;
  juce::AudioBuffer<float> buf{2, 256};
  juce::int64 t = 0;
  explicit Rig(int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    host.setBounds(0, 0, w, h);
    host.setVisible(true);
    host.addToDesktop(0);
    peer = dynamic_cast<sbd::testsupport::TestPeer*>(host.getPeer());
    openEditor();
    t = juce::Time::currentTimeMillis();
  }
  ~Rig() {
    closeEditor();
    host.removeFromDesktop();
  }
  void openEditor() {
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    m->setBounds(0, 0, host.getWidth(), host.getHeight());
    host.addAndMakeVisible(*m);
    m->refreshLayout();
    m->refreshNow();
  }
  void closeEditor() {
    if (ed) p->editorBeingDeleted(ed.get());  // protocole de l'hôte
    ed.reset();
    m = nullptr;
  }
  bool ok() const { return m != nullptr && peer != nullptr; }
  void size(int w, int h, int zoom = 100) {
    host.setBounds(0, 0, w, h);
    m->setBounds(0, 0, w, h);
    m->setZoomPercent(zoom);
    m->refreshLayout();
    m->refreshNow();
  }
  void go(int space, int tab, int sub = -1) {
    if (space == 1) tab = sbd::testsupport::soundTabOld(*m, tab);  // R2-M : pages du SOUND DESIGN trouvées par leur nom
    m->showSubTab(space, tab);
    if (sub >= 0) m->showSubContext(space, tab, sub);
    m->refreshLayout();
    m->refreshNow();
  }
  void blocks(int n, bool noteOn = false) {
    for (int k = 0; k < n; ++k) {
      buf.clear();
      juce::MidiBuffer midi;
      if (noteOn && k == 0) midi.addEvent(juce::MidiMessage::noteOn(1, 48, 0.8f), 0);
      p->processBlock(buf, midi);
    }
  }
  void hostSet(ParamId id, float plain) {
    if (auto* rp = dynamic_cast<juce::RangedAudioParameter*>(p->getParameters()[idx(id)])) rp->setValueNotifyingHost(rp->convertTo0to1(plain));
  }
  juce::Point<float> toPeer(juce::Component& c, juce::Point<float> local) const { return peer->globalToLocal(c.localPointToGlobal(local)); }
  void at(juce::Point<float> peerPos, juce::ModifierKeys mods, int dtMs = 40) {
    t += dtMs;
    juce::ModifierKeys::currentModifiers = mods.withoutMouseButtons();
    peer->handleMouseEvent(juce::MouseInputSource::InputSourceType::mouse, peerPos, mods, juce::MouseInputSource::defaultPressure,
                           juce::MouseInputSource::defaultOrientation, t);
  }
  void move(juce::Component& c, juce::Point<float> l) { at(toPeer(c, l), juce::ModifierKeys()); }
  void down(juce::Component& c, juce::Point<float> l) { at(toPeer(c, l), juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier)); }
  void up(juce::Component& c, juce::Point<float> l) { at(toPeer(c, l), juce::ModifierKeys()); }
  void click(juce::Component& c, juce::Point<float> l) {
    move(c, l);
    down(c, l);
    up(c, l);
    t += 800;  // au-delà du délai de double-clic
  }
  void park() {  // souris hors de toute colonne (coin de la barre du haut)
    at({3.0f, 3.0f}, juce::ModifierKeys());
  }
};

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

template <class T>
std::vector<T*> showing(juce::Component& root) {
  std::vector<T*> v;
  walk(root, [&v](juce::Component& c) {
    if (auto* x = dynamic_cast<T*>(&c); x != nullptr && c.isShowing() && !c.getBounds().isEmpty()) v.push_back(x);
  });
  return v;
}

juce::Point<float> centre(juce::Component& c) { return c.getLocalBounds().toFloat().getCentre(); }

bool circleHitsRect(juce::Point<float> c, float r, juce::Rectangle<float> b) {
  const float dx = std::max({b.getX() - c.x, 0.0f, c.x - b.getRight()}), dy = std::max({b.getY() - c.y, 0.0f, c.y - b.getBottom()});
  return dx * dx + dy * dy < r * r;
}

float toDb(float v) { return v > 1e-6f ? 20.0f * std::log10(v) : -120.0f; }

std::string first(const std::string& s) { return s.empty() ? std::string() : " ; premier : " + s; }

const juce::Point<int> kSizes[3] = {{960, 640}, {1440, 900}, {1920, 1200}};

// ================================================================================================ RI-TIP : bulles d'aide
// dernière rangée de pixels portant du texte dans une bulle rendue plus haute que ses bornes (le fond est uni)
int lastInkRow(const juce::Image& img, int w) {
  const auto bg = tok::carbon;
  for (int y = img.getHeight() - 4; y >= 3; --y)
    for (int x = 4; x < w - 4; ++x) {
      const auto c = img.getPixelAt(x, y);
      if (std::abs(static_cast<int>(c.getRed()) - bg.getRed()) + std::abs(static_cast<int>(c.getGreen()) - bg.getGreen()) + std::abs(static_cast<int>(c.getBlue()) - bg.getBlue()) > 60) return y;
    }
  return -1;
}

void testTooltips() {
  Rig rig;
  if (!rig.ok()) {
    for (const char* id : {"RI-TIP-01", "RI-TIP-02", "RI-TIP-03"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  std::set<juce::String> texts;
  int contexts = 0;
  for (const auto sz : kSizes)
    for (bool insp : {false, true}) {
      rig.size(sz.x, sz.y);
      rig.m->setInspectorOpen(insp);
      for (int s = 0; s < 3; ++s)
        for (int tb = 0; tb < rig.m->numTabs(s); ++tb)
          for (int k = 0; k < std::max(1, rig.m->numSubContexts(s, tb)); ++k) {
            rig.go(s, tb, k);
            ++contexts;
            walk(*rig.m, [&texts](juce::Component& c) {
              if (!c.isShowing()) return;
              if (auto* tc = dynamic_cast<juce::TooltipClient*>(&c)) {
                const auto tip = tc->getTooltip();
                if (tip.isNotEmpty()) texts.insert(tip);
              }
            });
          }
    }
  rig.m->setInspectorOpen(false);
  auto& lf = rig.m->getLookAndFeel();
  const juce::Rectangle<int> huge(0, 0, 4000, 4000);
  int cut = 0, boundsBad = 0, oldCut = 0;
  std::string firstCut;
  juce::String longest;
  int longestArea = 0;
  for (const auto& tip : texts) {
    const auto b = lf.getTooltipBounds(tip, {2000, 2000}, huge);
    const int w = b.getWidth(), h = b.getHeight();
    const auto tl = SymbioticLook::tooltipLayout(tip);
    // bornes = mise en page arrondie au pixel supérieur, plus les marges
    if (w != static_cast<int>(std::ceil(tl.getWidth())) + 2 * SymbioticLook::kTooltipPadX || h != static_cast<int>(std::ceil(tl.getHeight())) + 2 * SymbioticLook::kTooltipPadY) ++boundsBad;
    // rendu réel dans une image plus haute que la bulle : aucun texte au-delà de ses bornes
    juce::Image img(juce::Image::ARGB, w, h + 60, true);
    {
      juce::Graphics g(img);
      lf.drawTooltip(g, tip, w, h + 60);
    }
    const int ink = lastInkRow(img, w);
    if (ink < 0 || ink > h - 2) {
      ++cut;
      if (firstCut.empty()) firstCut = tip.substring(0, 60).toStdString();
    }
    if (w * h > longestArea) longestArea = w * h, longest = tip;
    {  // RI-TIP-03 : calcul d'avant correction (bornes tronquées à l'entier inférieur, mise en page refaite à cette largeur)
      juce::AttributedString s;
      s.append(tip, uiFont(tok::fontLabel), tok::text);
      juce::TextLayout a, d;
      a.createLayoutWithBalancedLineLengths(s, 360.0f);
      const int w0 = static_cast<int>(a.getWidth()) + 16, h0 = static_cast<int>(a.getHeight()) + 10;
      d.createLayoutWithBalancedLineLengths(s, static_cast<float>(w0) - 16.0f);
      if (d.getNumLines() > a.getNumLines()) ++oldCut;  // une ligne de plus que la hauteur calculée : dernière ligne coupée
    }
  }
  const bool ok1 = contexts > 0 && texts.size() > 20 && cut == 0 && boundsBad == 0;
  TK_CHECK(ok1);
  tk::result("RI-TIP-01", ok1, "%d bulles distinctes relevees dans %d contextes (3 tailles x Inspector ferme et ouvert) : texte rendu hors de la bulle %d, bornes differentes de la mise en page %d%s",
             static_cast<int>(texts.size()), contexts, cut, boundsBad, first(firstCut).c_str());
  // RI-TIP-02 : la plus grande bulle reste dans la fenêtre de 960 x 640, aux quatre coins et au centre
  int outside = 0;
  const juce::Rectangle<int> area(0, 0, 960, 640);
  juce::Rectangle<int> big;
  for (const auto pt : {juce::Point<int>{2, 2}, {958, 2}, {2, 638}, {958, 638}, {480, 320}}) {
    big = lf.getTooltipBounds(longest, pt, area);
    outside += area.contains(big) ? 0 : 1;
  }
  const bool ok2 = longest.isNotEmpty() && outside == 0;
  TK_CHECK(ok2);
  tk::result("RI-TIP-02", ok2, "plus grande bulle %d x %d px dans une fenetre de 960 x 640, quatre coins et centre : hors de la fenetre %d", big.getWidth(), big.getHeight(), outside);
  tk::result("RI-TIP-03", true, "[CONSTAT, non juge] bulles de l'inventaire dont le calcul d'avant correction coupait la derniere ligne sur cette plate-forme : %d sur %d", oldCut,
             static_cast<int>(texts.size()));
}

// ================================================================================================ RI-NET : réseau FM / CROSS
struct NetCheck {
  int labels = 0, bad = 0, unlabelled = 0, links = 0;
  std::string first;
  void fail(const std::string& w) {
    ++bad;
    if (first.empty()) first = w;
  }
};

void checkLayout(const NetworkLayout& L, const std::vector<Route>& routes, NetCheck& c, const std::string& where) {
  c.links += static_cast<int>(routes.size());
  c.unlabelled += L.unlabelled;
  if (L.unlabelled > 0) {
    std::string miss;
    for (size_t r = 0; r < routes.size(); ++r) {
      bool has = false;
      for (const auto& lb : L.labels) has = has || lb.route == static_cast<int>(r);
      if (!has) miss += (miss.empty() ? "" : ", ") + networkLinkText(routes[r]).toStdString();
    }
    tk::info("RI-NET : %s, contenu %.0f x %.0f : sans etiquette %d : %s", where.c_str(), static_cast<double>(L.content.getWidth()), static_cast<double>(L.content.getHeight()), L.unlabelled, miss.c_str());
  }
  if (L.links.size() != routes.size() || static_cast<int>(L.labels.size()) + L.unlabelled != static_cast<int>(routes.size())) c.fail(where + " : decompte des liaisons");
  const auto arrow = juce::String::fromUTF8(" \xe2\x86\x92 ");
  for (size_t i = 0; i < L.labels.size(); ++i) {
    const auto& lb = L.labels[i];
    ++c.labels;
    if (lb.route < 0 || lb.route >= static_cast<int>(routes.size())) {
      c.fail(where + " : etiquette sans route");
      continue;
    }
    const auto& rt = routes[static_cast<size_t>(lb.route)];
    // R2-K (K-7, déclaré) : forme courte admise (« 2→1 ») quand la forme longue n'a pas de place (réseau réduit)
    if (lb.text != juce::String(nodeName(rt.src)) + arrow + juce::String(portName(rt.dst)) && lb.text != networkLinkTextShort(rt)) c.fail(where + " : texte " + lb.text.toStdString());
    if (!L.content.contains(lb.box)) c.fail(where + " : hors de la zone de contenu : " + lb.text.toStdString());
    if (lb.box.getHeight() < NetworkLayout::kLabelPx) c.fail(where + " : etiquette plus basse que son corps");
    if (juce::GlyphArrangement::getStringWidth(uiFont(NetworkLayout::kLabelPx), lb.text) > lb.box.getWidth()) c.fail(where + " : texte plus large que son etiquette");
    for (const auto& n : L.nodes)
      if (circleHitsRect(n, NetworkLayout::kNodeRadius, lb.box)) c.fail(where + " : sur un rond : " + lb.text.toStdString());
    for (size_t j = i + 1; j < L.labels.size(); ++j)
      if (lb.box.intersects(L.labels[j].box)) c.fail(where + " : chevauchement " + lb.text.toStdString() + " / " + L.labels[j].text.toStdString());
  }
}

void testNetwork() {
  const char* ids[3] = {"RI-NET-01", "RI-NET-02", "RI-NET-03"};
  Rig rig;
  if (!rig.ok()) {
    for (const char* id : ids) tk::result(id, false, "editeur indisponible");
    return;
  }
  NetCheck all, big;  // toutes tailles ; 1440 et 1920 seulement (couverture)
  int views = 0, compactUnlabelled = 0, compactLinks = 0;
  bool contentMatches = true;
  // RI-NET-03 sur la disposition réelle
  int arcPairs = 0, arcBad = 0, skips = 0, skipBad = 0;
  std::string firstArc;
  for (int topo = -1; topo < kNumFmTopologies; ++topo) {
    if (topo >= 0) rig.p->applyFmTopology(topo);
    const auto routes = rig.p->currentRoutes();
    for (const auto sz : kSizes) {
      rig.size(sz.x, sz.y);
      rig.go(0, 0);  // vues réseau de PERFORMANCE : cadre FM (le MONITOR n'en a plus depuis INC-03)
      for (int k = 0; k < 3; ++k) rig.m->refreshNow();
      for (auto* nv : showing<NetworkView>(*rig.m)) {
        ++views;
        const auto& L = nv->layout();
        contentMatches = contentMatches && L.content == sbd::r2::hudMountContent(nv->getLocalBounds());
        {  // la zone de contenu calculée hors du rendu est celle que le peintre de la monture renvoie (cadre en relief et plat)
          juce::Image scratch(juce::Image::ARGB, std::max(1, nv->getWidth()), std::max(1, nv->getHeight()), true);
          juce::Graphics sg(scratch);
          for (const bool flat : {false, true}) {
            sbd::r2::HudMount mt;
            mt.domain = sbd::r2::Domain::Cross;
            mt.title = "FM / CROSS NETWORK";
            mt.source = "source";
            mt.flat = flat;
            contentMatches = contentMatches && sbd::r2::paintHudMount(sg, nv->getLocalBounds(), mt) == L.content;
          }
        }
        const std::string where = std::string(topo < 0 ? "patch initial" : fmTopologyName(topo)) + " " + std::to_string(sz.x) + "x" + std::to_string(sz.y) + " vue " + std::to_string(nv->getWidth()) + "x" +
                                  std::to_string(nv->getHeight());
        checkLayout(L, routes, all, where);
        if (sz.x >= 1440) checkLayout(L, routes, big, where);
        else compactUnlabelled += L.unlabelled, compactLinks += static_cast<int>(routes.size());
        // arcs entre opérateurs
        for (size_t i = 0; i < routes.size(); ++i) {
          const int si = routes[i].src, di = portNode(routes[i].dst);
          const bool opi = si >= kNodeOP1 && si <= kNodeOP4 && di >= kNodeOP1 && di <= kNodeOP4 && si != di;
          if (!opi) continue;
          for (size_t j = i + 1; j < routes.size(); ++j)
            if (routes[j].src == di && portNode(routes[j].dst) == si) {  // aller et retour entre les deux mêmes opérateurs
              ++arcPairs;
              const auto a = L.links[i].at(0.5f), b = L.links[j].at(0.5f);
              const float axis = L.nodes[static_cast<size_t>(si)].x;
              if (!((a.x - axis) * (b.x - axis) < 0.0f && std::abs(a.x - b.x) >= 12.0f)) {
                ++arcBad;
                if (firstArc.empty()) firstArc = where + " aller-retour " + std::to_string(si) + "-" + std::to_string(di);
              }
            }
          if (std::abs(si - di) >= 2) {  // liaison qui saute un opérateur
            for (int mid = std::min(si, di) + 1; mid < std::max(si, di); ++mid) {
              ++skips;
              float best = 1.0e9f;
              for (int s = 0; s <= 200; ++s) best = std::min(best, L.links[i].at(static_cast<float>(s) / 200.0f).getDistanceFrom(L.nodes[static_cast<size_t>(mid)]));
              if (best < NetworkLayout::kNodeRadius + 2.0f) {
                ++skipBad;
                if (firstArc.empty()) firstArc = where + " saut " + std::to_string(si) + "-" + std::to_string(di);
              }
            }
          }
        }
      }
    }
  }
  // deux cas denses de synthèse (fonction pure) : mêmes invariants, couverture constatée
  NetCheck dense;
  {
    std::vector<Route> a, b;
    std::uint32_t id = 1;
    for (const auto pr : {std::pair<int, int>{2, 1}, {3, 1}, {3, 2}, {4, 2}, {4, 3}, {1, 4}}) a.push_back({id++, pr.first, pr.second, CausalClass::Immediate});
    for (int op = 1; op <= 4; ++op) a.push_back({id++, kNodeWT, op, CausalClass::Immediate}), a.push_back({id++, op, kPortWtPhase, CausalClass::Delayed});
    for (int port : {kPortWtPhase, kPortWtFreq, kPortWtX, kPortWtY, kPortWtZ, kPortWtLevel, kPortWtChar})
      for (int op = 1; op <= 4; ++op) b.push_back({id++, op, port, CausalClass::Delayed});
    for (int s = 1; s <= 4; ++s)
      for (int d = 1; d <= 4; ++d) b.push_back({id++, s, d, s == d ? CausalClass::Delayed : CausalClass::Immediate});
    for (const auto& content : {juce::Rectangle<float>(16.0f, 34.0f, 251.0f, 219.0f), juce::Rectangle<float>(16.0f, 34.0f, 420.0f, 360.0f)}) {
      checkLayout(computeNetworkLayout(content, a), a, dense, "cas dense A");
      checkLayout(computeNetworkLayout(content, b), b, dense, "cas dense B");
    }
  }
  const bool ok1 = views > 0 && all.labels > 0 && all.bad == 0 && dense.bad == 0 && contentMatches && NetworkLayout::kLabelPx >= tok::fontMicro;
  TK_CHECK(ok1);
  tk::result("RI-NET-01", ok1,
             "patch initial et 10 topologies FM d'usine, 3 tailles : %d vues reseau (plaque FM de PERFORMANCE ; le MONITOR n'en a plus depuis INC-03), %d etiquettes, corps %.1f px (plancher %.1f) ; texte, zone de contenu, "
             "ronds ou chevauchements en ecart : %d%s ; cas denses de synthese : %d etiquettes, ecarts %d%s",
             views, all.labels, static_cast<double>(NetworkLayout::kLabelPx), static_cast<double>(tok::fontMicro), all.bad, first(all.first).c_str(), dense.labels, dense.bad, first(dense.first).c_str());
  const bool ok2 = big.links > 0 && big.unlabelled == 0 && big.bad == 0;
  TK_CHECK(ok2);
  tk::result("RI-NET-02", ok2, "couverture a 1440 x 900 et 1920 x 1200 : %d liaisons, sans etiquette %d (0 attendu) ; constat : a 960 x 640, %d sans etiquette sur %d ; cas denses, %d sans etiquette sur %d",
             big.links, big.unlabelled, compactUnlabelled, compactLinks, dense.unlabelled, dense.links);
  const bool ok3 = arcPairs > 0 && arcBad == 0 && skips > 0 && skipBad == 0;
  TK_CHECK(ok3);
  tk::result("RI-NET-03", ok3, "arcs entre operateurs : %d allers-retours, du meme cote de l'axe ou a moins de 12 px : %d ; %d passages devant un rond saute, a moins de 2 px : %d%s", arcPairs, arcBad, skips,
             skipBad, first(firstArc).c_str());
}

// ================================================================================================ RI-ENV : enveloppe
// R2-M (M-6) : nouvelle vue SOUND DESIGN : RI-ENV-01 remesuré sur l'éditeur en vrai temps (TimeEnvelopeEditor, cinq
// éditeurs dans la page MODULATION) avec le texte enregistré : poignées hors de la bande d'en-tête ; étiquettes (temps)
// deux à deux disjointes, hors de toute poignée, non traversées par le tracé, dans l'éditeur ; corps >= 9,5 px. Même
// grille de valeurs que la mesure de R2-I, éditeur synchronisé ou non.
void testEnvelopeV2(Rig& rig) {
  int cases = 0, bad = 0, editors = 0;
  std::set<int> widths;
  std::string firstBad;
  static const ParamId kSync[5] = {ParamId::AmpSync, ParamId::EnvWtSync, ParamId::EnvFmSync, ParamId::EnvAux1Sync, ParamId::EnvAux2Sync};
  for (const auto sz : kSizes) {
    rig.size(sz.x, sz.y);
    rig.go(1, 2);  // MODULATION (ancien numérotage, traduit par nom)
    const auto eds = showing<TimeEnvelopeEditor>(*rig.m);
    for (auto* ed : eds) {
      ++editors;
      widths.insert(ed->getWidth());
      const int env = ed->envelope();
      const auto ids = EnvelopeEditor::paramsOf(env);  // delay, attack, hold, decay, sustain, release
      const auto lo = [&](int k) { return paramSpec(ids[static_cast<size_t>(k)]).minValue; };
      const auto hi = [&](int k) { return paramSpec(ids[static_cast<size_t>(k)]).maxValue; };
      std::vector<std::array<float, 6>> grid;
      for (int bits = 0; bits < 32; ++bits)
        for (float sus : {0.0f, 0.5f, 1.0f}) {
          std::array<float, 6> v{};
          const int times[5] = {0, 1, 2, 3, 5};
          for (int b = 0; b < 5; ++b) v[static_cast<size_t>(times[b])] = (bits >> b) & 1 ? hi(times[b]) : lo(times[b]);
          v[4] = lo(4) + (hi(4) - lo(4)) * sus;
          grid.push_back(v);
        }
      {
        std::array<float, 6> v{};
        for (int k = 0; k < 6; ++k) v[static_cast<size_t>(k)] = paramSpec(ids[static_cast<size_t>(k)]).defaultValue;
        grid.push_back(v);
      }
      for (int sync = 0; sync < 2; ++sync) {
        rig.hostSet(kSync[env], static_cast<float>(sync));
        for (const auto& v : grid) {
          for (int k = 0; k < 6; ++k) rig.hostSet(ids[static_cast<size_t>(k)], v[static_cast<size_t>(k)]);
          rig.m->refreshNow();
          ++cases;
          const auto labels = ed->timeLabels();
          const auto header = ed->headerBand();
          const auto inside = ed->getLocalBounds().toFloat();
          const auto lv = ed->traceLevels(200);
          const auto a = ed->plotArea();
          std::vector<juce::Point<float>> trace;
          for (size_t j = 0; j < lv.size(); ++j) trace.push_back({a.getX() + a.getWidth() * static_cast<float>(j) / 200.0f, ed->levelToY(lv[j])});
          std::string why;
          if (labels.size() < 2) why = "moins de deux etiquettes";
          std::vector<juce::Point<float>> handles;
          for (int hnd : {0, 1, 2, 3, 5}) {
            const auto q = ed->handlePosition(hnd);
            if (q.x > a.getRight() + 1.0f) continue;  // hors de la fenêtre : non peint
            handles.push_back(q);
            if (why.empty() && circleHitsRect(q, TimeEnvelopeEditor::kHandleRadius, header)) why = "poignee dans la bande d'en-tete";
          }
          for (size_t i = 0; i < labels.size() && why.empty(); ++i) {
            const auto& l = labels[i];
            if (l.box.intersects(header)) why = "etiquette dans la bande d'en-tete : " + l.text.toStdString();
            else if (!inside.contains(l.box)) why = "etiquette hors de l'editeur : " + l.text.toStdString();
            else if (l.box.getHeight() < tok::fontMicro || juce::GlyphArrangement::getStringWidth(numFont(tok::fontMicro), l.text) > l.box.getWidth()) why = "etiquette trop petite pour son texte";
            for (size_t j = i + 1; j < labels.size() && why.empty(); ++j)
              if (l.box.intersects(labels[j].box)) why = "chevauchement " + l.text.toStdString() + " / " + labels[j].text.toStdString();
            for (const auto& q : handles)
              if (why.empty() && circleHitsRect(q, TimeEnvelopeEditor::kHandleRadius, l.box)) why = "etiquette " + l.text.toStdString() + " sur une poignee";
            for (size_t k = 0; k + 1 < trace.size() && why.empty(); ++k)
              if (l.box.intersects(juce::Line<float>(trace[k], trace[k + 1]))) why = "etiquette " + l.text.toStdString() + " traversee par le trace";
          }
          if (!why.empty()) {
            ++bad;
            if (firstBad.empty())
              firstBad = why + " (" + std::to_string(sz.x) + "x" + std::to_string(sz.y) + ", enveloppe " + std::to_string(env) + (sync ? " synchronisee" : "") + ", editeur " +
                         std::to_string(ed->getWidth()) + " px, valeurs " + std::to_string(v[0]) + " " + std::to_string(v[1]) + " " + std::to_string(v[2]) + " " + std::to_string(v[3]) +
                         " " + std::to_string(v[4]) + " " + std::to_string(v[5]) + ")";
          }
        }
      }
      rig.hostSet(kSync[env], paramSpec(kSync[env]).defaultValue);
      for (int k = 0; k < 6; ++k) rig.hostSet(ids[static_cast<size_t>(k)], paramSpec(ids[static_cast<size_t>(k)]).defaultValue);
    }
  }
  std::string ws;
  for (int w : widths) ws += (ws.empty() ? "" : ", ") + std::to_string(w);
  const bool ok = editors == 15 && cases > 0 && bad == 0 && tok::fontMicro >= 9.5f;
  TK_CHECK(ok);
  tk::result("RI-ENV-01", ok,
             "nouvelle vue (editeur en vrai temps) : 5 enveloppes x 3 tailles (%d editeurs, largeurs %s px), %d cas (minima, maxima, Sustain 0 / 0,5 / 1, valeurs par defaut ; "
             "synchronise ou non), corps %.1f px : bande d'en-tete, chevauchement, poignee, trace ou editeur en ecart : %d%s",
             editors, ws.c_str(), cases, static_cast<double>(tok::fontMicro), bad, first(firstBad).c_str());
}

void testEnvelope() {
  Rig rig;
  if (!rig.ok()) {
    tk::result("RI-ENV-01", false, "editeur indisponible");
    return;
  }
  rig.go(1, 2);
  if (dynamic_cast<SoundProbe*>(rig.m->currentView()) == nullptr) return testEnvelopeV2(rig);  // R2-M : nouvelle vue
  int cases = 0, bad = 0, editors = 0;
  std::set<int> widths;
  std::string firstBad;
  for (const auto sz : kSizes) {
    rig.size(sz.x, sz.y);
    for (int env = 0; env < 5; ++env) {
      rig.go(1, 2, env);
      const auto eds = showing<EnvelopeEditor>(*rig.m);
      if (eds.empty()) continue;
      auto* ed = eds[0];
      ++editors;
      widths.insert(ed->getWidth());
      const auto ids = EnvelopeEditor::paramsOf(env);  // delay, attack, hold, decay, sustain, release
      const auto lo = [&](int k) { return paramSpec(ids[static_cast<size_t>(k)]).minValue; };
      const auto hi = [&](int k) { return paramSpec(ids[static_cast<size_t>(k)]).maxValue; };
      std::vector<std::array<float, 6>> grid;
      for (int bits = 0; bits < 32; ++bits)
        for (float sus : {0.0f, 0.5f, 1.0f}) {
          std::array<float, 6> v{};
          const int times[5] = {0, 1, 2, 3, 5};
          for (int b = 0; b < 5; ++b) v[static_cast<size_t>(times[b])] = (bits >> b) & 1 ? hi(times[b]) : lo(times[b]);
          v[4] = lo(4) + (hi(4) - lo(4)) * sus;
          grid.push_back(v);
        }
      {
        std::array<float, 6> v{};
        for (int k = 0; k < 6; ++k) v[static_cast<size_t>(k)] = paramSpec(ids[static_cast<size_t>(k)]).defaultValue;
        grid.push_back(v);
      }
      for (const auto& v : grid) {
        for (int k = 0; k < 6; ++k) rig.hostSet(ids[static_cast<size_t>(k)], v[static_cast<size_t>(k)]);
        rig.m->refreshNow();
        ++cases;
        const auto labels = ed->handleLabels();
        const auto trace = ed->tracePoints();
        const juce::Rectangle<float> header(0.0f, 0.0f, static_cast<float>(ed->getWidth()), EnvelopeEditor::kHeaderBottom);
        const juce::Rectangle<float> inside(EnvelopeEditor::kFrameInset, EnvelopeEditor::kHeaderBottom, static_cast<float>(ed->getWidth()) - 2.0f * EnvelopeEditor::kFrameInset,
                                            static_cast<float>(ed->getHeight()) - EnvelopeEditor::kHeaderBottom - EnvelopeEditor::kFrameInset);
        std::string why;
        if (labels.size() != 5) why = "nombre d'etiquettes";
        for (int hnd : {0, 1, 2, 3, 5}) {
          const auto q = ed->handlePosition(hnd);
          if (why.empty() && circleHitsRect(q, EnvelopeEditor::kHandleRadius, header)) why = "poignee dans la bande d'en-tete";
        }
        for (size_t i = 0; i < labels.size() && why.empty(); ++i) {
          const auto& l = labels[i];
          if (l.box.intersects(header)) why = "etiquette dans la bande d'en-tete : " + l.text.toStdString();
          else if (!inside.contains(l.box)) why = "etiquette hors de l'encadrement : " + l.text.toStdString();
          else if (l.box.getHeight() < EnvelopeEditor::kLabelPx || juce::GlyphArrangement::getStringWidth(numFont(EnvelopeEditor::kLabelPx), l.text) > l.box.getWidth()) why = "etiquette trop petite pour son texte";
          for (size_t j = i + 1; j < labels.size() && why.empty(); ++j)
            if (l.box.intersects(labels[j].box)) why = "chevauchement " + l.text.toStdString() + " / " + labels[j].text.toStdString();
          for (int hnd : {0, 1, 2, 3, 5})
            if (why.empty() && hnd != l.handle && circleHitsRect(ed->handlePosition(hnd), EnvelopeEditor::kHandleRadius, l.box)) why = "etiquette " + l.text.toStdString() + " sur une autre poignee";
          for (size_t s = 0; s + 1 < trace.size() && why.empty(); ++s)
            if (l.box.intersects(juce::Line<float>(trace[s], trace[s + 1]))) why = "etiquette " + l.text.toStdString() + " traversee par le trace";
        }
        if (!why.empty()) {
          ++bad;
          if (firstBad.empty())
            firstBad = why + " (" + std::to_string(sz.x) + "x" + std::to_string(sz.y) + ", enveloppe " + std::to_string(env) + ", editeur " + std::to_string(ed->getWidth()) + " px, valeurs " +
                       std::to_string(v[0]) + " " + std::to_string(v[1]) + " " + std::to_string(v[2]) + " " + std::to_string(v[3]) + " " + std::to_string(v[4]) + " " + std::to_string(v[5]) + ")";
        }
      }
      for (int k = 0; k < 6; ++k) rig.hostSet(ids[static_cast<size_t>(k)], paramSpec(ids[static_cast<size_t>(k)]).defaultValue);
    }
  }
  std::string ws;
  for (int w : widths) ws += (ws.empty() ? "" : ", ") + std::to_string(w);
  const bool ok = editors == 15 && cases > 0 && bad == 0 && EnvelopeEditor::kLabelPx >= tok::fontMicro;
  TK_CHECK(ok);
  tk::result("RI-ENV-01", ok, "5 enveloppes x 3 tailles (%d editeurs, largeurs %s px), %d cas (minima, maxima, Sustain 0 / 0,5 / 1, valeurs par defaut), corps %.1f px : bande d'en-tete, chevauchement, "
                              "autre poignee, trace ou encadrement en ecart : %d%s",
             editors, ws.c_str(), cases, static_cast<double>(EnvelopeEditor::kLabelPx), bad, first(firstBad).c_str());
}

// ================================================================================================ RI-DIAG : lignes « Network »
void testDiagnostics() {
  Rig rig;
  if (!rig.ok()) {
    tk::result("RI-DIAG-01", false, "editeur indisponible");
    return;
  }
  for (size_t k = 0; k < 3; ++k) {  // statistiques extrêmes des trois vues réseau
    auto& ns = rig.m->context().netPaint[k];
    ns.frames = 9999999;
    ns.lastMs = 999.99;
    ns.maxMs = 999.99;
    ns.sumMs = 999.99 * 9999999.0;
    ns.scale = 2.0f;
  }
  namespace r2 = sbd::r2;
  int configs = 0, shownRows = 0, cut = 0, configsWithRows = 0;
  std::string firstCut;
  const juce::Point<int> sizes[] = {{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}, {1920, 1200}};
  for (const auto sz : sizes)
    for (bool insp : {false, true})
      for (int zoom : {75, 100, 150}) {
        rig.size(sz.x, sz.y, zoom);
        rig.m->setInspectorOpen(insp);
        rig.go(2, 8);
        for (int k = 0; k < 4; ++k) rig.m->refreshNow();
        ++configs;
        int here = 0;
        for (auto* h : showing<HudDisplay>(*rig.m)) {
          if (h->variant() != r2::HudVariant::Diagnostic) continue;
          const auto& d = h->data();
          const auto rl = r2::hudRowsLayout(h->getLocalBounds(), d);
          const float keyW = r2::hudRowsKeyColumn(d, rl);
          for (size_t n = 0; n < rl.shown.size(); ++n) {
            const auto& row = d.rows[rl.shown[n]];
            // R2-S (reprise déclarée) : lignes « FM network drawing », « CROSS network drawing », « MODULATION drawing »
            const bool net = sbd::s7::on() ? (row.key == sbd::s7::diagKey("Network FM") || row.key == sbd::s7::diagKey("Network CROSS") || row.key == sbd::s7::diagKey("Network MOD"))
                                           : (row.key.startsWith("Network") || row.key == "draw");
            if (!net) continue;
            ++here;
            const bool primary = row.level == 0;
            const float more = rl.hidden > 0 && n + 1 == rl.shown.size() ? 24.0f : 0.0f;
            const bool keyCut = r2::draw::textWidth(primary ? r2::draw::hudTitleFont(r2::kHudRowKeyPx) : r2::labelFont(9.5f), row.key) > keyW - 16.0f;
            const bool valueCut = r2::draw::textWidth(r2::valueFont(primary ? r2::kHudRowPrimaryValuePx : 10.0f, primary), row.value) > rl.area.getWidth() - more - keyW;
            if (keyCut || valueCut) {
              ++cut;
              if (firstCut.empty())
                firstCut = std::to_string(sz.x) + "x" + std::to_string(sz.y) + (insp ? " Inspector" : "") + " zoom " + std::to_string(zoom) + " : " + row.key.toStdString() + " = " + row.value.toStdString();
            }
          }
        }
        shownRows += here;
        configsWithRows += here > 0 ? 1 : 0;
      }
  rig.m->setInspectorOpen(false);
  const bool ok = configs == 30 && configsWithRows == configs && cut == 0;
  TK_CHECK(ok);
  tk::result("RI-DIAG-01", ok, "trois vues reseau dessinees, statistiques extremes (999,99 ms, 9 999 999 images, echelle x2,0) : %d configurations (5 fenetres x Inspector x zooms 75, 100, 150), lignes Network "
                               "affichees %d (dans %d configurations) ; cle ou valeur coupee %d%s",
             configs, shownRows, configsWithRows, cut, first(firstCut).c_str());
}

// ================================================================================================ RI-HOLD : maintien de crête
struct HoldRig {
  Rig rig;
  unsigned clock = 100000;
  explicit HoldRig(int w = 1440, int h = 900) : rig(w, h) {
    if (rig.ok()) rig.m->setPeakClock([this] { return clock; });
  }
  // une crête publiée (dernier bloc), puis un rafraîchissement de l'éditeur à l'instant voulu
  void peak(float v, unsigned at) {
    clock = at;
    rig.blocks(1);
    rig.p->telemetry().peakL.store(v);
    rig.p->telemetry().peakR.store(v);
    rig.m->refreshNow();
  }
  HudDisplay* outputPeak() {
    for (auto* h : showing<HudDisplay>(*rig.m))
      if (h != &rig.m->peakDisplay() && h->data().title == "PEAK") return h;
    return nullptr;
  }
  juce::String inspectorText() {
    juce::String s;
    walk(rig.m->inspector(), [&s](juce::Component& c) {
      if (auto* l = dynamic_cast<juce::Label*>(&c); l != nullptr && sbd::s7::isInspectorInfo(l->getText())) s = l->getText();  // R2-S : ligne NOW
    });
    return s;
  }
};

void testPeakHold() {
  // ---- RI-HOLD-01 : règle, horloge injectée
  {
    PeakHold h;
    int bad = 0;
    const auto expect = [&](bool c) { bad += c ? 0 : 1; };
    expect(!h.live && h.value() == PeakHold::kFloorDb);
    h.update(-6.0f, -9.0f, 1000);
    expect(h.live && h.held[0] == -6.0f && h.held[1] == -9.0f && h.value() == -6.0f);  // première mesure prise telle quelle
    h.update(3.5f, -12.0f, 1100);
    expect(h.held[0] == 3.5f && h.held[1] == -9.0f);  // supérieure : aussitôt ; inférieure : tenue (par canal)
    h.update(3.5f, -9.0f, 1200);
    expect(h.held[0] == 3.5f && h.at[0] == 1200 && h.at[1] == 1200);  // égale : reprise (le délai repart)
    h.update(-20.0f, -20.0f, 2200);
    expect(h.held[0] == 3.5f && h.held[1] == -9.0f);  // 1 000 ms exactement après la prise : encore tenue
    h.update(-20.0f, -20.0f, 2201);
    expect(h.held[0] == -20.0f && h.held[1] == -20.0f);  // au-delà de 1 000 ms : la crête courante
    h.update(-30.0f, -30.0f, 2800);
    expect(h.value() == -20.0f);
    h.clear();
    expect(!h.live && h.value() == PeakHold::kFloorDb);  // remise à zéro : rien n'est tenu
    h.update(-30.0f, -31.0f, 2801);
    expect(h.live && h.value() == -30.0f);  // la crête courante dès la mesure suivante
    {  // compteur qui reboucle (différences modulo 2^32)
      PeakHold w;
      w.update(0.0f, 0.0f, 0xFFFFFF00u);
      w.update(-10.0f, -10.0f, 0x00000100u);  // 512 ms plus tard
      expect(w.value() == 0.0f);
      w.update(-10.0f, -10.0f, 0x00000600u);  // 1 792 ms après la prise
      expect(w.value() == -10.0f);
    }
    const bool ok = bad == 0 && PeakHold::kHoldMs == 1000;  // 1 000 ms : décision de l'essai en main du 2026-12-02
    TK_CHECK(ok);
    tk::result("RI-HOLD-01", ok, "regle de maintien, horloge injectee : superieure ou egale aussitot, inferieure tenue %u ms, crete courante au-dela, remise a zero, par canal, compteur reboucle : ecarts %d",
               PeakHold::kHoldMs, bad);
  }
  const char* ids[5] = {"RI-HOLD-02", "RI-HOLD-03", "RI-HOLD-04", "RI-HOLD-05", "RI-HOLD-06"};
  HoldRig hr;
  auto& rig = hr.rig;
  if (!rig.ok()) {
    for (const char* id : ids) tk::result(id, false, "editeur indisponible");
    return;
  }
  auto* m = rig.m;
  auto& bar = m->peakDisplay();
  const auto barValue = [&] { return bar.data().value; };
  int bad2 = 0, bad3 = 0, bad4 = 0, bad5 = 0, bad6 = 0;
  std::string f2, f3, f4, f5, f6;
  const auto fail = [](int& n, std::string& f, const std::string& w) {
    ++n;
    if (f.empty()) f = w;
  };
  // ---- avant tout bloc : NO DATA, rien de tenu (RI-HOLD-03)
  rig.go(0, 0);
  if (!(bar.data().unavailable.isNotEmpty() && !bar.data().held && !m->context().peakHold.live)) fail(bad3, f3, "avant tout bloc : barre");
  rig.blocks(4);
  m->refreshNow();
  // ---- séquence : −6, +3,5, puis −20 (tenu), puis expiration
  hr.peak(0.5f, 100000);
  const auto v6 = displayDbfs(toDb(0.5f)), v35 = displayDbfs(toDb(1.5f)), v20 = displayDbfs(toDb(0.1f)), v0 = displayDbfs(0.0f);
  if (barValue() != v6 || !bar.data().held || bar.data().alert) fail(bad2, f2, "barre a -6 dBFS : " + barValue().toStdString());
  hr.peak(1.5f, 100100);
  if (barValue() != v35 || !bar.data().alert) fail(bad4, f4, "barre a +3,5 dBFS non rouge");
  hr.peak(0.1f, 100200);
  // les quatre lectures tiennent +3,5 dBFS ; les barres suivent −20 dBFS
  const auto readAll = [&](const juce::String& want, bool red, const char* when) {
    // barre du haut
    if (barValue() != want || bar.data().alert != red || !bar.data().held) fail(bad2, f2, std::string(when) + " : barre du haut " + barValue().toStdString());
    // PERFORMANCE › OUTPUT
    rig.go(0, 0);
    // R2-J (INC-12, clause remplacée) : plus de lecture PEAK dans OUTPUT (trois lectures au lieu de quatre)
    if (hr.outputPeak() != nullptr) fail(bad2, f2, std::string(when) + " : une lecture PEAK reste dans OUTPUT");
    // Inspector (paramètre Output Gain)
    m->setInspectorOpen(true);
    m->selectParam(ParamId::OutGain);
    for (int k = 0; k < 4; ++k) m->refreshNow();
    if (!hr.inspectorText().contains("peak hold " + want + " dBFS")) fail(bad2, f2, std::string(when) + " : Inspector");
    m->setInspectorOpen(false);
    // SIGNAL FLOW
    rig.go(1, 1);
    for (int k = 0; k < 2; ++k) m->refreshNow();
    bool flowText = false, flowHold = false;
    for (auto* fp : showing<FlowPanel>(*m)) {
      const auto held = m->context().peakHold.value();
      const juce::String txt = held <= -99.95f ? juce::String("-inf dBFS") : juce::String(held, 1) + " dBFS";
      for (const auto& it : fp->scene().items) {
        if (it.kind != sbd::r2::flow::Item::Kind::Text || it.layer != sbd::r2::flow::Layer::Activity) continue;
        if (it.text == txt && (it.colour == tok::alert) == red) flowText = true;
        if (it.text == "HOLD") flowHold = true;
      }
    }
    if (!flowText || !flowHold) fail(bad2, f2, std::string(when) + " : SIGNAL FLOW (texte " + std::to_string(flowText) + ", HOLD " + std::to_string(flowHold) + ")");
    rig.go(0, 0);
  };
  readAll(v35, true, "tenue apres -20 dBFS");
  {  // RI-HOLD-05 : barres rapides
    // R2-J (INC-12, clause remplacée) : le vumètre d'OUTPUT n'existe plus ; reste la barre du SIGNAL FLOW
    rig.go(1, 1);
    for (int k = 0; k < 2; ++k) m->refreshNow();
    bool barOk = false;
    for (auto* fp : showing<FlowPanel>(*m)) {
      if (std::abs(fp->data().peakDb - toDb(0.1f)) > 0.05f) fail(bad5, f5, "SIGNAL FLOW : crete du dernier bloc");
      for (const auto& it : fp->scene().items)
        if (it.kind == sbd::r2::flow::Item::Kind::Bar && std::string(it.source) == "T-17 peak" && std::abs(it.value - juce::jlimit(0.0f, 1.0f, (toDb(0.1f) + 60.0f) / 60.0f)) < 0.01f && it.colour != tok::alert)
          barOk = true;
    }
    if (!barOk) fail(bad5, f5, "SIGNAL FLOW : barre a la crete du dernier bloc, non rouge");
    rig.go(0, 0);
  }
  hr.peak(0.1f, 100100 + 1000);  // 1 000 ms après la prise : encore tenue
  if (barValue() != v35) fail(bad2, f2, "a 1 000 ms : " + barValue().toStdString());
  hr.peak(0.1f, 100100 + 1001);  // au-delà : crête courante
  readAll(v20, false, "apres expiration");
  // ---- RI-HOLD-04 : 0 dBFS exactement, pas rouge ; ELP sans effet sur la couleur
  hr.peak(1.0f, 110000);
  if (barValue() != v0 || bar.data().alert) fail(bad4, f4, "0 dBFS exactement : " + barValue().toStdString());
  {
    auto& t = rig.p->telemetry();
    const auto elp0 = t.elpHits.load();
    t.elpHits.store(elp0 + 3);
    hr.peak(0.5f, 112000);  // au-delà du maintien : −6 dBFS, compteur ELP non nul
    if (bar.data().alert) fail(bad4, f4, "rouge a -6 dBFS avec un compteur ELP non nul");
    if (bar.data().alert) fail(bad4, f4, "barre rouge a -6 dBFS avec un compteur ELP non nul");
    t.elpHits.store(elp0);
  }
  hr.peak(1.5f, 114000);
  if (!bar.data().alert) fail(bad4, f4, "+3,5 dBFS non rouge");
  // ---- RI-HOLD-06 : clic sur la lecture (dispatch réel) : remise à zéro pour toutes les lectures
  hr.peak(0.1f, 114100);
  if (barValue() != v35) fail(bad6, f6, "avant le clic : " + barValue().toStdString());
  rig.click(bar, centre(bar));
  hr.peak(0.1f, 114200);
  if (barValue() != v20 || bar.data().alert) fail(bad6, f6, "apres le clic sur la barre : " + barValue().toStdString());
  hr.peak(1.5f, 114300);
  hr.peak(0.1f, 114400);
  {  // R2-J (INC-12, clause remplacée) : second clic sur la barre (la lecture d'OUTPUT n'existe plus) ; l'Inspector suit
    if (barValue() != v35) fail(bad6, f6, "avant le second clic : " + barValue().toStdString());
    rig.click(bar, centre(bar));
    hr.peak(0.1f, 114500);
    if (barValue() != v20) fail(bad6, f6, "apres le second clic sur la barre : " + barValue().toStdString());
    m->setInspectorOpen(true);
    m->selectParam(ParamId::OutGain);
    for (int k = 0; k < 4; ++k) m->refreshNow();
    if (!hr.inspectorText().contains("peak hold " + v20 + " dBFS")) fail(bad6, f6, "Inspector apres le clic sur la barre");
    m->setInspectorOpen(false);
  }
  // ---- RI-HOLD-03 : traitement arrêté : NO DATA, rien de tenu ; à la reprise, la crête courante seule
  hr.peak(1.5f, 115000);
  for (int k = 0; k < TelemetryWatch::kStalePolls + 2; ++k) m->refreshNow();
  if (!(bar.data().unavailable.isNotEmpty() && !bar.data().held && bar.data().value == juce::String(kTelNoData) && !bar.data().alert && !m->context().peakHold.live)) fail(bad3, f3, "traitement arrete : barre");
  hr.peak(0.1f, 115050);  // 50 ms d'horloge après le +3,5 dBFS d'avant l'arrêt
  if (barValue() != v20 || bar.data().alert) fail(bad3, f3, "a la reprise : " + barValue().toStdString());
  // ---- mention HOLD dessinée (peintre) : les trois formes de la lecture diffèrent avec et sans la mention
  {
    const auto render = [](sbd::r2::HudVariant v, juce::Rectangle<int> b, bool held) {
      sbd::r2::DisplayData d;
      d.demo = false;
      d.measure = true;
      d.title = "PEAK";
      d.source = "final output";
      d.value = displayDbfs(-10.1f);
      d.unit = "dBFS";
      d.peakL = d.peakR = -20.0f;
      d.holdL = d.holdR = -10.1f;
      d.held = held;
      juce::Image img(juce::Image::ARGB, b.getWidth(), b.getHeight(), true);
      juce::Graphics g(img);
      sbd::r2::paintHud(g, {v, sbd::r2::Domain::Neutral, d, b, false});
      return img;
    };
    const auto differ = [](const juce::Image& a, const juce::Image& b) {
      int n = 0;
      for (int y = 0; y < a.getHeight(); ++y)
        for (int x = 0; x < a.getWidth(); ++x) n += a.getPixelAt(x, y) != b.getPixelAt(x, y) ? 1 : 0;
      return n;
    };
    const juce::Rectangle<int> forms[3] = {{0, 0, 230, 44}, {0, 0, 150, 90}, {0, 0, 150, 220}};
    const sbd::r2::HudVariant vs[3] = {sbd::r2::HudVariant::Numeric, sbd::r2::HudVariant::Numeric, sbd::r2::HudVariant::Meter};
    for (int k = 0; k < 3; ++k)
      if (differ(render(vs[k], forms[k], true), render(vs[k], forms[k], false)) < 20) fail(bad2, f2, "mention HOLD non dessinee, forme " + std::to_string(k));
    // afficheur de barre : la mention est sous le titre, dans la zone du titre (la zone de la valeur ne change pas)
    const auto lines = sbd::r2::hudBarTitleLines(forms[0]);
    if (!(lines.first.getBottom() <= lines.second.getY() + 0.01f && lines.second.getBottom() <= 44.0f - 5.0f && lines.first.getY() >= 5.0f && lines.first.getHeight() >= sbd::r2::kHudBarTitlePx))
      fail(bad2, f2, "places du titre et de la mention HOLD dans l'afficheur de barre");
  }
  TK_CHECK(bad2 == 0);
  tk::result("RI-HOLD-02", bad2 == 0, "[R2-J : lecture d'OUTPUT retiree] meme valeur tenue et mention HOLD sur les trois lectures (barre du haut, ligne measure de l'Inspector, SIGNAL FLOW), tenue puis expiree ; "
                                      "mention dessinee sur les trois formes de la lecture : ecarts %d%s",
             bad2, first(f2).c_str());
  TK_CHECK(bad3 == 0);
  tk::result("RI-HOLD-03", bad3 == 0, "sans mesure courante (avant tout bloc, traitement arrete) : NO DATA, aucune valeur tenue, aucune mention HOLD ; a la reprise, la crete courante seule : ecarts %d%s", bad3,
             first(f3).c_str());
  TK_CHECK(bad4 == 0);
  tk::result("RI-HOLD-04", bad4 == 0, "rouge si et seulement si la valeur affichee depasse 0 dBFS (0 dBFS exactement : pas rouge ; compteur ELP sans effet) : ecarts %d%s", bad4, first(f4).c_str());
  TK_CHECK(bad5 == 0);
  tk::result("RI-HOLD-05", bad5 == 0, "[R2-J : vumetre d'OUTPUT retire] barre rapide : barre du SIGNAL FLOW a la crete du dernier bloc pendant que le chiffre est tenu : ecarts %d%s", bad5, first(f5).c_str());
  TK_CHECK(bad6 == 0);
  tk::result("RI-HOLD-06", bad6 == 0, "[R2-J : lecture d'OUTPUT retiree] clic reel sur la lecture de la barre du haut, deux fois : maintien remis a zero pour toutes les lectures : ecarts %d%s", bad6, first(f6).c_str());
}

// ================================================================================================ RI-INSP : Inspector
juce::Button* inspectorButton(MainEditor& m) {
  juce::Button* found = nullptr;
  walk(m.barComponent(), [&found](juce::Component& c) {
    if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && b->getButtonText().equalsIgnoreCase("INSPECTOR")) found = b;
  });
  return found;
}

void testInspector() {
  const char* ids[3] = {"RI-INSP-01", "RI-INSP-03", "RI-INSP-04"};  // RI-INSP-02 retiré (R2-K, K-7)
  Rig rig;
  if (!rig.ok()) {
    for (const char* id : ids) tk::result(id, false, "editeur indisponible");
    return;
  }
  const juce::File pref{juce::String(DisplayPrefs::path())};
  const bool prefBefore = pref.existsAsFile();
  const auto prefText = prefBefore ? pref.loadFileAsString() : juce::String();
  // ---- RI-INSP-01
  int bad1 = 0;
  std::string f1;
  const auto fail1 = [&](const std::string& w) {
    ++bad1;
    if (f1.empty()) f1 = w;
  };
  auto* btn = inspectorButton(*rig.m);
  if (btn == nullptr) fail1("bouton INSPECTOR introuvable");
  if (rig.m->inspectorOpen() || rig.m->inspector().isVisible() || (btn != nullptr && btn->getToggleState())) fail1("ouvert a la creation");
  if (btn != nullptr) {
    rig.click(*btn, centre(*btn));
    if (!(rig.m->inspectorOpen() && rig.m->inspector().isShowing() && btn->getToggleState())) fail1("le bouton n'ouvre pas");
    rig.click(*btn, centre(*btn));
    if (rig.m->inspectorOpen() || rig.m->inspector().isVisible() || btn->getToggleState()) fail1("le bouton ne referme pas");
    rig.click(*btn, centre(*btn));  // laissé ouvert, puis l'éditeur est fermé et rouvert par l'hôte
  }
  const bool leftOpen = rig.m->inspectorOpen();
  rig.closeEditor();
  rig.openEditor();
  if (!rig.ok()) fail1("editeur non rouvert");
  else {
    auto* b2 = inspectorButton(*rig.m);
    if (rig.m->inspectorOpen() || rig.m->inspector().isVisible() || (b2 != nullptr && b2->getToggleState())) fail1("ouvert apres reouverture de l'editeur");
  }
  {  // autre instance
    Rig other;
    if (!other.ok() || other.m->inspectorOpen()) fail1("ouvert dans une autre instance");
  }
  const bool prefSame = pref.existsAsFile() == prefBefore && (!prefBefore || pref.loadFileAsString() == prefText);
  if (!prefSame) fail1("fichier de preference modifie");
  TK_CHECK(bad1 == 0);
  tk::result("RI-INSP-01", bad1 == 0, "Inspector ferme a la creation, bouton INSPECTOR a l'etat OFF ; le bouton ouvre et referme (clics reels) ; laisse ouvert %d puis editeur ferme et rouvert : ferme ; autre "
                                      "instance : ferme ; fichier de preference inchange %d : ecarts %d%s",
             leftOpen ? 1 : 0, prefSame ? 1 : 0, bad1, first(f1).c_str());
  if (!rig.ok()) {
    for (const char* id : {"RI-INSP-03", "RI-INSP-04"}) tk::result(id, false, "editeur indisponible");
    return;
  }
  // ---- RI-INSP-02 : retiré de la barrière et des sources (R2-K, K-7, 2026-12-02) : « à 960 x 640, PERFORMANCE tient
  // sans défilement » est contraire à la décision « Défilement » du propriétaire ; remplacé par RK-LAY-03
  // (K-PERFORMANCE-2/K-RETIRED-CRITERIA.csv ; code de mesure : historique git, commit 6f76b55)
  tk::info("RETIRE RI-INSP-02 (R2-K) : remplace par RK-LAY-03 (defilement decide par le proprietaire) ; voir K-RETIRED-CRITERIA.csv");
  // ---- RI-INSP-03 : la sélection n'ouvre pas ; ouvert à la demande, il montre le paramètre sélectionné entre-temps
  {
    rig.go(0, 0);
    ContinuousControl* knob = nullptr;
    for (auto* b : rig.m->visibleControls())
      if (b->boundId() == ParamId::WtY) knob = dynamic_cast<ContinuousControl*>(&b->asComponent());
    bool ok = knob != nullptr;
    if (ok) {
      const float v0 = rig.p->parameters().base(idx(ParamId::WtY));
      rig.click(*knob, centre(*knob));
      const bool closedAfterClick = !rig.m->inspectorOpen();
      const bool selected = rig.m->context().inspected == ParamId::WtY && rig.m->inspector().current() == ParamId::WtY;
      rig.m->setInspectorOpen(true);
      for (int k = 0; k < 4; ++k) rig.m->refreshNow();
      const bool shows = rig.m->inspector().isShowing() && rig.m->inspector().current() == ParamId::WtY;
      rig.m->setInspectorOpen(false);
      rig.hostSet(ParamId::WtY, v0);
      ok = closedAfterClick && selected && shows;
      TK_CHECK(ok);
      tk::result("RI-INSP-03", ok, "clic reel sur une commande (WT Y) : Inspector reste ferme %d, parametre selectionne %d ; ouvert ensuite a la demande : il montre ce parametre %d", closedAfterClick ? 1 : 0,
                 selected ? 1 : 0, shows ? 1 : 0);
    } else {
      tk::result("RI-INSP-03", false, "commande WT Y introuvable");
    }
  }
  // ---- RI-INSP-04 : les deux demandes explicites ouvrent l'Inspector sur le paramètre visé
  {
    auto& ctx = rig.m->context();
    rig.m->setInspectorOpen(false);
    const bool hooks = static_cast<bool>(ctx.reveal) && static_cast<bool>(ctx.select);
    if (hooks) ctx.select(ParamId::WtX);
    const bool selectKeepsClosed = !rig.m->inspectorOpen();
    if (hooks) ctx.reveal(ParamId::OutGain);  // chemin de l'entrée « Inspect / modulate » du menu contextuel
    for (int k = 0; k < 2; ++k) rig.m->refreshNow();
    const bool menuOpens = rig.m->inspectorOpen() && rig.m->inspector().isShowing() && rig.m->inspector().current() == ParamId::OutGain;
    rig.m->setInspectorOpen(false);
    // bouton de destination d'une ligne de la matrice : une liaison ajoutée, puis clic réel sur son bouton « › nom »
    bool rowOpens = false, rowFound = false;
    {
      ModRoute r;
      r.source = ModSource::Lfo1;
      r.dest = ParamId::WtZ;
      r.depth = 0.25f;
      const auto added = rig.p->modAdd(r);
      rig.go(2, 2);
      // vue TABLE de l'outil MODULATION (les lignes de la matrice)
      walk(*rig.m, [](juce::Component& c) {
        if (auto* tool = dynamic_cast<MatrixToolApi*>(&c)) tool->setView(1);
      });
      rig.m->refreshLayout();
      for (int k = 0; k < 6; ++k) rig.m->refreshNow();
      if (!added.ok) tk::info("RI-INSP-04 : liaison de test refusee : %s", added.error.c_str());
      juce::Button* dest = nullptr;
      const auto want = juce::String::fromUTF8("\xe2\x80\xba ") + paramSpec(ParamId::WtZ).name;
      walk(*rig.m, [&](juce::Component& c) {
        if (auto* b = dynamic_cast<juce::Button*>(&c); b != nullptr && c.isShowing() && b->getButtonText() == want && b->getTooltip().contains("open in the Inspector")) dest = b;
      });
      rowFound = dest != nullptr;
      if (rowFound) {
        rig.click(*dest, centre(*dest));
        for (int k = 0; k < 2; ++k) rig.m->refreshNow();
        rowOpens = rig.m->inspectorOpen() && rig.m->inspector().current() == ParamId::WtZ;
      }
      rig.m->setInspectorOpen(false);
    }
    const bool ok = hooks && selectKeepsClosed && menuOpens && rowFound && rowOpens;
    TK_CHECK(ok);
    tk::result("RI-INSP-04", ok, "demandes explicites : select seul laisse ferme %d ; entree Inspect / modulate (reveal) : ouvert sur le parametre %d ; bouton de destination d'une ligne de la matrice trouve %d, "
                                 "clic reel : ouvert sur sa destination %d",
               selectKeepsClosed ? 1 : 0, menuOpens ? 1 : 0, rowFound ? 1 : 0, rowOpens ? 1 : 0);
  }
  // ---- RI-INSP-05 [CONSTAT] : coût d'un rendu complet de chaque espace à 1440 x 900, Inspector fermé (nouvel état
  // d'ouverture) et ouvert (configuration que le banc GC-01 continue de mesurer)
  {
    Rig r;
    double ms[3][2] = {};
    if (r.ok())
      for (int space = 0; space < 3; ++space)
        for (int open = 0; open < 2; ++open) {
          r.m->setInspectorOpen(open == 1);
          r.go(space, 0);
          (void)r.m->createComponentSnapshot(r.m->getLocalBounds(), true, 1.0f);
          std::vector<double> v;
          for (int i = 0; i < 5; ++i) {
            const auto t0 = Clock::now();
            (void)r.m->createComponentSnapshot(r.m->getLocalBounds(), true, 1.0f);
            v.push_back(msBetween(t0, Clock::now()));
          }
          std::sort(v.begin(), v.end());
          ms[space][open] = v[2];
        }
    tk::result("RI-INSP-05", r.ok(), "[CONSTAT, non juge] rendu complet a 1440 x 900, mediane de 5, Inspector ferme / ouvert : PERFORMANCE %.1f / %.1f ms ; SOUND DESIGN %.1f / %.1f ms ; ENGINEERING %.1f / %.1f ms",
               ms[0][0], ms[0][1], ms[1][0], ms[1][1], ms[2][0], ms[2][1]);
  }
}

// ================================================================================================ RI-COL : colonnes de SOUND DESIGN
struct ColRig {
  Rig rig;
  explicit ColRig(int w = 1440, int h = 900) : rig(w, h) {}
  SoundProbe* probe() { return dynamic_cast<SoundProbe*>(rig.m->currentView()); }
  std::array<juce::Rectangle<int>, 3> bounds() {
    auto* pr = probe();
    return {pr->soundColumn(0)->getBounds(), pr->soundColumn(1)->getBounds(), pr->soundColumn(2)->getBounds()};
  }
  std::array<int, 3> widths() {
    const auto b = bounds();
    return {b[0].getWidth(), b[1].getWidth(), b[2].getWidth()};
  }
  int availW() { return rig.m->currentView()->getWidth() - 2 * tok::gap; }
  int availH() { return rig.m->currentView()->getHeight() - probe()->soundColumnsTop() - tok::gap; }
  std::array<SoundNeed, 3> needs() {
    const auto cols = probe()->soundColumns();
    return {SoundNeed{cols[0].neededHeight, cols[0].tabsWidth}, SoundNeed{cols[1].neededHeight, cols[1].tabsWidth}, SoundNeed{cols[2].neededHeight, cols[2].tabsWidth}};
  }
  SoundColumns target(int served) { return computeSoundColumnsNeedT(availW(), tok::gap, served, availH(), needs()); }
  // la colonne k défile-t-elle à sa largeur du moment, et y gagnerait-elle à être servie ?
  bool scrolls(int k) { return needs()[static_cast<size_t>(k)].neededHeight(widths()[static_cast<size_t>(k)]) > availH(); }
  bool gains(int k) {
    const auto n = needs();
    return n[static_cast<size_t>(k)].neededHeight(target(k).w[static_cast<size_t>(k)]) < n[static_cast<size_t>(k)].neededHeight(widths()[static_cast<size_t>(k)]);
  }
  bool marked(int k) {
    auto* pl = dynamic_cast<Plate*>(probe()->soundColumn(k));
    return pl != nullptr && pl->active();
  }
  void hover(int k) {  // bandeau de titre de la colonne : la plaque elle-même reçoit l'événement
    auto* c = probe()->soundColumn(k);
    rig.move(*c, {static_cast<float>(c->getWidth()) * 0.5f, 10.0f});
  }
  void settle() {  // au-delà de la durée de la transition, puis rafraîchissements
    juce::Thread::sleep(170);
    for (int i = 0; i < 3; ++i) rig.m->refreshNow();
  }
  void loadChains(bool on) {  // préréglage « chargé » de SD-PT02 : chaînes hautes, colonnes qui défilent
    const auto set = [this](ParamId id, float v) { rig.hostSet(id, v); };
    for (ParamId id : {ParamId::FltWtType, ParamId::FltFmType, ParamId::FltGlType, ParamId::DstWt1Type, ParamId::DstFm1Type, ParamId::DstGl1Type, ParamId::WtZAType, ParamId::WtSync})
      set(id, on ? 1.0f : paramSpec(id).defaultValue);
    for (ParamId id : {ParamId::DstWt2Type, ParamId::DstFm2Type, ParamId::DstGl2Type, ParamId::WtZBType}) set(id, on ? 2.0f : paramSpec(id).defaultValue);
    set(ParamId::OutLimiter, on ? 1.0f : paramSpec(ParamId::OutLimiter).defaultValue);
    for (int k = 0; k < 8; ++k) rig.m->refreshNow();
    settle();
  }
  ContinuousControl* knobIn(int k) {
    ContinuousControl* found = nullptr;
    walk(*probe()->soundColumn(k), [&found](juce::Component& c) {
      if (auto* cc = dynamic_cast<ContinuousControl*>(&c); found == nullptr && cc != nullptr && c.isShowing() && cc->form() == Form::Rotary) found = cc;
    });
    return found;
  }
};

// R2-M (M-6, 2026-12-03) : RI-COL-01 à RI-COL-06 et RI-COL-08 retirés de la barrière et des sources : ils jugeaient les
// colonnes de l'ancien SOUND DESIGN (élargissement au survol, INC-13), hors service depuis la mise en service du nouveau,
// sans colonnes. Raison et remplaçant : docs/ARCH-UI-04-R2/M-SOUND-DESIGN/M-RETIRED-CRITERIA.csv ; code de mesure :
// historique git (commit 79f04322).
void testColumns() {
  for (const char* id : {"RI-COL-01", "RI-COL-02", "RI-COL-03", "RI-COL-04", "RI-COL-05", "RI-COL-06", "RI-COL-08"})
    tk::info("RETIRE %s (R2-M) : colonnes de l'ancien SOUND DESIGN, hors service ; voir M-RETIRED-CRITERIA.csv", id);
}

// ================================================================================================ captures « après » du lot
void savePng(const juce::File& f, const juce::Image& img) {
  f.deleteFile();
  juce::FileOutputStream os(f);
  if (os.openedOk()) juce::PNGImageFormat().writeImageToStream(img, os);
}

void captures() {
  const char* dir = std::getenv("SBD_B2_OUT");
  if (dir == nullptr || *dir == 0) return;
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  const auto whole = [](Rig& r) { return r.m->createComponentSnapshot(r.m->getLocalBounds(), true, 1.0f); };
  const auto close = [](juce::Component& c, float scale) { return c.createComponentSnapshot(c.getLocalBounds(), true, scale); };
  {  // état d'ouverture (Inspector fermé), note tenue : crête tenue, réseau étiqueté
    Rig rig;
    if (!rig.ok()) return;
    rig.blocks(40, true);
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    savePng(out.getChildFile("r2i-performance-ouverture-1440x900.png"), whole(rig));
    savePng(out.getChildFile("r2i-barre-peak-hold-x3.png"), close(rig.m->peakDisplay(), 3.0f));
    for (int topo : {-1, 6, 9}) {  // patch initial, Dual Cross, Hybrid Mesh
      if (topo >= 0) rig.p->applyFmTopology(topo);
      for (int k = 0; k < 3; ++k) rig.m->refreshNow();
      if (auto nv = showing<NetworkView>(*rig.m); !nv.empty())
        savePng(out.getChildFile(juce::String("r2i-reseau-") + (topo < 0 ? "patch-initial" : juce::String(fmTopologyName(topo)).toLowerCase().replaceCharacter(' ', '-')) + "-x2.png"), close(*nv[0], 2.0f));
    }
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    savePng(out.getChildFile("r2i-performance-hybrid-mesh-1440x900.png"), whole(rig));
    // DIAGNOSTICS après ouverture des trois vues réseau
    for (int tool : {0, 1, 2}) {
      rig.go(2, tool);
      (void)whole(rig);
    }
    rig.go(2, 8);
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    savePng(out.getChildFile("r2i-diagnostics-network-1440x900.png"), whole(rig));
    // enveloppe : valeurs par défaut, puis tous les temps au minimum (cas de la capture INC-16)
    rig.go(1, 2, 0);
    if (auto eds = showing<EnvelopeEditor>(*rig.m); !eds.empty()) {
      savePng(out.getChildFile("r2i-enveloppe-defaut-x2.png"), close(*eds[0], 2.0f));
      const auto ids = EnvelopeEditor::paramsOf(0);
      for (int k : {0, 1, 2, 3, 5}) rig.hostSet(ids[static_cast<size_t>(k)], paramSpec(ids[static_cast<size_t>(k)]).minValue);
      rig.hostSet(ids[4], 0.0f);
      for (int k = 0; k < 3; ++k) rig.m->refreshNow();
      savePng(out.getChildFile("r2i-enveloppe-temps-minimaux-x2.png"), close(*eds[0], 2.0f));
      savePng(out.getChildFile("r2i-sound-modulation-temps-minimaux-1440x900.png"), whole(rig));
    }
    // bulle d'aide de la capture INC-11 (commande CROSS Master) : calcul d'avant correction et bulle corrigée
    rig.go(0, 0);
    juce::String tip;
    walk(*rig.m, [&tip](juce::Component& c) {
      if (auto* tc = dynamic_cast<juce::TooltipClient*>(&c); tc != nullptr && c.isShowing() && tip.isEmpty() && tc->getTooltip().startsWith("CROSS Master")) tip = tc->getTooltip();
    });
    if (tip.isNotEmpty()) {
      auto& lf = rig.m->getLookAndFeel();
      const auto b = lf.getTooltipBounds(tip, {2000, 2000}, {0, 0, 4000, 4000});
      juce::Image after(juce::Image::ARGB, b.getWidth() * 2, b.getHeight() * 2, true);
      {
        juce::Graphics g(after);
        g.addTransform(juce::AffineTransform::scale(2.0f));
        lf.drawTooltip(g, tip, b.getWidth(), b.getHeight());
      }
      savePng(out.getChildFile("r2i-bulle-cross-master-apres-x2.png"), after);
      juce::AttributedString as;
      as.append(tip, uiFont(tok::fontLabel), tok::text);
      juce::TextLayout a, d;
      a.createLayoutWithBalancedLineLengths(as, 360.0f);
      const int w0 = static_cast<int>(a.getWidth()) + 16, h0 = static_cast<int>(a.getHeight()) + 10;
      d.createLayoutWithBalancedLineLengths(as, static_cast<float>(w0) - 16.0f);
      juce::Image before(juce::Image::ARGB, w0 * 2, h0 * 2, true);
      {
        juce::Graphics g(before);
        g.addTransform(juce::AffineTransform::scale(2.0f));
        g.setColour(tok::carbon);
        g.fillRoundedRectangle(0.0f, 0.0f, static_cast<float>(w0), static_cast<float>(h0), tok::radiusSmall);
        g.setColour(tok::glassEdge);
        g.drawRoundedRectangle(0.5f, 0.5f, static_cast<float>(w0) - 1.0f, static_cast<float>(h0) - 1.0f, tok::radiusSmall, 1.0f);
        g.reduceClipRegion(0, 0, w0, h0);
        d.draw(g, juce::Rectangle<float>(8.0f, 5.0f, static_cast<float>(w0) - 16.0f, static_cast<float>(h0) - 10.0f));
      }
      savePng(out.getChildFile("r2i-bulle-cross-master-avant-reconstituee-x2.png"), before);
    }
  }
  {  // 960 x 640 à l'ouverture (RI-INSP-02)
    Rig small(960, 640);
    if (small.ok()) savePng(out.getChildFile("r2i-performance-ouverture-960x640.png"), whole(small));
  }
  for (const auto sz : {juce::Point<int>{1920, 1200}, juce::Point<int>{1180, 760}}) {  // autres formes de la lecture d'OUTPUT (vumètre, lecture compacte)
    Rig rig(sz.x, sz.y);
    if (!rig.ok()) continue;
    rig.blocks(40, true);
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    const auto tag = juce::String(sz.x) + "x" + juce::String(sz.y);
    savePng(out.getChildFile("r2i-performance-ouverture-" + tag + ".png"), whole(rig));
    for (auto* h : showing<HudDisplay>(*rig.m))
      if (h != &rig.m->peakDisplay() && h->data().title == "PEAK")
        savePng(out.getChildFile("r2i-output-peak-hold-" + tag + (h->variant() == sbd::r2::HudVariant::Meter ? "-vumetre" : "-compact") + "-x3.png"), close(*h, 3.0f));
  }
  {  // colonnes de SOUND DESIGN › PROCESS, chaînes chargées : avant survol, puis survol de chaque colonne
    ColRig cr;
    if (!cr.rig.ok()) return;
    cr.loadChains(true);
    cr.rig.go(1, 1);
    cr.rig.park();
    if (cr.probe() == nullptr) return;  // R2-M : nouveau SOUND DESIGN sans colonnes
    cr.probe()->setSoundFocus(0);
    cr.settle();
    savePng(out.getChildFile("r2i-process-charge-colonne-0-servie-1440x900.png"), whole(cr.rig));
    for (int k : {1, 2, 0}) {
      const bool before = cr.scrolls(k);
      cr.hover(k);
      cr.settle();
      savePng(out.getChildFile("r2i-process-charge-survol-colonne-" + juce::String(k) + (before ? "-defilait" : "-entiere") + "-servie-" + juce::String(cr.probe()->soundFocus()) + "-1440x900.png"),
              whole(cr.rig));
    }
    cr.loadChains(false);
  }
}

}  // namespace

// ================================================================ RI-MON-01 (INC-03, essai en main du 2026-12-02)
void testMonitor() {
  Rig rig;
  if (!rig.ok()) {
    tk::result("RI-MON-01", false, "editeur indisponible");
    return;
  }
  int bad = 0, panels = 0;
  std::string firstBad, perSize;
  const auto fail = [&](const std::string& w) {
    ++bad;
    if (firstBad.empty()) firstBad = w;
  };
  for (const auto sz : kSizes) {
    rig.size(sz.x, sz.y);
    rig.go(0, 0);
    for (int k = 0; k < 3; ++k) rig.m->refreshNow();
    const std::string where = std::to_string(sz.x) + " x " + std::to_string(sz.y);
    for (auto* mp : showing<MonitorPanel>(*rig.m)) {
      ++panels;
      auto& sel = mp->selector();
      // trois segments : les clics réels sur chacun donnent les modes 0, 1, 2 ; le clavier tourne sur trois positions
      if (ModeSelector::kModes != 2) fail(where + " : nombre de modes");
      if (!sel.listMode())
        for (int k = 0; k < 2; ++k) {
          const auto pt = sel.segmentBox(k).getCentre();
          if (!sel.getLocalBounds().toFloat().contains(pt)) fail(where + " : segment " + std::to_string(k) + " hors du selecteur");
        }
      sel.setIndex(1);
      if (sel.onChange) sel.onChange(1);
      sel.keyPressed(juce::KeyPress(juce::KeyPress::rightKey));
      if (sel.index() != 0) fail(where + " : clavier, apres SPECTRE on revient a SCOPE");
      sel.keyPressed(juce::KeyPress(juce::KeyPress::leftKey));
      if (sel.index() != 1) fail(where + " : clavier, avant SCOPE on revient a SPECTRE");
      for (int k = 0; k < 4; ++k) {  // aucun mode, même hors limites, ne montre un réseau dans le MONITOR
        sel.setIndex(k);
        if (sel.onChange) sel.onChange(k);
        rig.m->refreshNow();
        walk(*mp, [&](juce::Component& c) {
          if (dynamic_cast<NetworkView*>(&c) != nullptr || dynamic_cast<XYView*>(&c) != nullptr) fail(where + " : vue reseau ou XY dans le MONITOR");
        });
      }
      sel.setIndex(0);
      if (sel.onChange) sel.onChange(0);
    }
    perSize += (perSize.empty() ? "" : ", ") + where + " : " + std::to_string(showing<NetworkView>(*rig.m).size());
  }
  const bool ok = bad == 0 && panels > 0;
  TK_CHECK(ok);
  tk::result("RI-MON-01", ok, "[R2-J, INC-02 : XY retire aussi] MONITOR de PERFORMANCE : SCOPE, SPECTRE (2 segments, clavier sur 2 positions), aucune vue reseau ni XY quel que soit le mode : %d panneaux sur 3 tailles, ecarts %d%s%s ; "
                              "constat, vues reseau visibles sur PERFORMANCE : %s",
             panels, bad, firstBad.empty() ? "" : " ; premier : ", firstBad.c_str(), perSize.c_str());
}

void testR2ICorrections() {
  std::fprintf(stderr, "[R2-I : bulles d'aide]\n");
  testTooltips();
  std::fprintf(stderr, "[R2-I : etiquettes du reseau]\n");
  testNetwork();
  std::fprintf(stderr, "[R2-I : etiquettes de l'enveloppe]\n");
  testEnvelope();
  std::fprintf(stderr, "[R2-I : lignes Network de DIAGNOSTICS]\n");
  testDiagnostics();
  std::fprintf(stderr, "[R2-I : MONITOR sans reseau]\n");
  testMonitor();
  std::fprintf(stderr, "[R2-I : maintien de crete]\n");
  testPeakHold();
  std::fprintf(stderr, "[R2-I : Inspector]\n");
  testInspector();
  std::fprintf(stderr, "[R2-I : colonnes de SOUND DESIGN]\n");
  testColumns();
  captures();
}
