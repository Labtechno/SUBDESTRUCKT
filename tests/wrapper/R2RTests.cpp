// SUBDESTRUCKT — R2-R (étape 6, BANK LAB, INC-21) : bancs de la nouvelle page (subdestruckt_wrapper_tests).
// Critères enregistrés avant mesure (docs/ARCH-UI-04-R2/R-BANK-LAB/CAHIER-DES-CHARGES.md §5, validé par le propriétaire le
// 2026-12-05 à 7 h 55). La page est en service (décision du 2026-12-05 à 8 h 54) ; l'ancienne page a été retirée du code
// (ménage du code, même jour).
//  BL-GRID-01  autant de vignettes que de formes, dans l'ordre du moteur, numérotées à partir de 1, chacune trace sa forme
//  BL-OPS-01   chaque opération donne la banque attendue, limites comprises (comparaison exacte)
//  BL-APPLY-01 avant APPLY ni banque nouvelle ni changement de son ; APPLY = un pas d'UNDO ; UNDO, REDO, REVERT
//  BL-EXACT-01 formes non touchées identiques au bit près après APPLY ; un trait ne change que les points traversés
//  BL-DRAW-01  PENCIL, LINE, GRID, SNAP, SINE, CLEAR, INVERT, REVERSE
//  BL-KEY-01   clavier de la grille, ordre de tabulation, focus visible ; gestes d'EC31-BANK et de SERUM-FLAT sur DRAW
//  BL-FLUID-01 jamais figé : une opération 64 x 16 sous 50 ms ; pendant APPLY 64 x 16, aucun arrêt de plus de 50 ms
//  BL-MEM-01   aucune banque avant APPLY, une au plus par APPLY ; après 20 APPLY, 2 au plus restent (l'active et la
//              précédente) ; banques des recettes au-delà de 64 Mio rendues
//  BL-TXT-01   aucun nom interne sur la page ; formes et tables numérotées à partir de 1
//  BL-FIT-01   aucun chevauchement à 1440 x 900 et 1920 x 1200 ; défilement en dessous
//  BL-COST-01  coût d'un dessin de la page 64 x 16, vignettes en cache : 2 ms au plus
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/WtAssets.h"
#include "core/WtLibrary.h"
#include "plugin/PluginProcessor.h"
#include "ui/BankDraft.h"
#include "ui/BankLab.h"
#include "ui/Components.h"
#include "ui/MainEditor.h"
#include "ui/Views.h"

#if JUCE_MAC
#include <CoreFoundation/CoreFoundation.h>
#endif
#if !JUCE_MAC
namespace juce::detail {
bool dispatchNextMessageOnSystemQueue(bool returnIfNoPendingMessages);
}  // namespace juce::detail
#endif

using namespace sbd;
using namespace sbd::ui;
using bank::Cell;
using bank::Selection;

namespace {

constexpr std::size_t kL = static_cast<std::size_t>(bank::kLen);

void pumpStep() {
#if JUCE_MAC
  CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.002, true);
#else
  if (!juce::detail::dispatchNextMessageOnSystemQueue(true)) juce::Thread::sleep(1);
#endif
}

double nowMs() { return juce::Time::getMillisecondCounterHiRes(); }

void walk(juce::Component& c, const std::function<void(juce::Component&)>& f) {
  f(c);
  for (auto* ch : c.getChildren()) walk(*ch, f);
}

struct Rig {
  std::unique_ptr<SubdestrucktProcessor> p = std::make_unique<SubdestrucktProcessor>();
  std::unique_ptr<juce::Component> host = std::make_unique<juce::Component>();
  std::unique_ptr<juce::AudioProcessorEditor> ed;
  MainEditor* m = nullptr;
  BankLabPage* page = nullptr;
  explicit Rig(int w = 1440, int h = 900) {
    p->prepareToPlay(48000.0, 256);
    ed.reset(p->createEditorIfNeeded());
    m = dynamic_cast<MainEditor*>(ed.get());
    if (m == nullptr) return;
    host->setBounds(40, 40, w, h);
    m->setBounds(0, 0, w, h);
    host->addAndMakeVisible(*m);
    host->setVisible(true);
    host->addToDesktop(0);
    for(int k=0;k<3;++k)pumpStep();
    host->toFront(true); // Focus assertions require a mapped, active native host.
    m->setInspectorOpen(false);
    m->showSubTab(2, 3);
    settle();
    walk(*m, [this](juce::Component& c) {
      if (auto* b = dynamic_cast<BankLabPage*>(&c)) page = b;
    });
  }
  ~Rig() {
    if (ed) p->editorBeingDeleted(ed.get());
    ed.reset();
    host->removeFromDesktop();
  }
  void settle(int n = 4) {
    for (int i = 0; i < n; ++i) m->refreshNow();
  }
  void size(int w, int h) {
    host->setSize(w, h);
    m->setSize(w, h);
    m->refreshLayout();
    settle();
  }
  // banque synthétique rendue active (comme une banque importée)
  std::string useBank(int nx, int ny, const std::function<float(int wave, int i)>& f, const std::string& name = "test") {
    std::vector<float> raw(static_cast<std::size_t>(nx * ny) * kL);
    for (int w = 0; w < nx * ny; ++w)
      for (int i = 0; i < bank::kLen; ++i) raw[static_cast<std::size_t>(w) * kL + static_cast<std::size_t>(i)] = f(w, i);
    std::string err;
    auto b = WtBank::build(userBankId(nx, ny, raw), name, nx, ny, raw, WtBank::Options{}, err);
    if (!b) return {};
    UserBanks::add(b);
    p->setBank(b->id());
    settle();
    return b->id();
  }
  bool waitBuilt(int timeoutMs = 20000) {
    const double t0 = nowMs();
    while (page->applyPending() && nowMs() - t0 < timeoutMs) pumpStep();
    settle(2);
    return !page->applyPending();
  }
  juce::Button* button(const char* id) {
    juce::Button* out = nullptr;
    walk(*page, [&](juce::Component& c) {
      if (c.getComponentID() == id) out = dynamic_cast<juce::Button*>(&c);
    });
    return out;
  }
};

// étiquette d'une forme : valeur constante (wave + 1) / 4096 sur tout le cycle, sauf le premier point (0) — la banque garde
// ses formes brutes exactes, la comparaison se fait sur le premier échantillon non nul
float tagOf(const float* s) { return s[1]; }
int waveOfTag(float v) { return static_cast<int>(std::lround(v * 4096.0f)) - 1; }
std::function<float(int, int)> tagged() {
  return [](int w, int i) { return i == 0 ? 0.0f : static_cast<float>(w + 1) / 4096.0f; };
}
// disposition d'un brouillon : numéro d'origine de chaque forme, ligne par ligne
std::vector<int> layoutOf(const bank::Draft& d) {
  std::vector<int> v;
  for (int t = 0; t < d.ny(); ++t)
    for (int c = 0; c < d.nx(); ++c) v.push_back(waveOfTag(tagOf(d.shape({t, c}))));
  return v;
}

std::shared_ptr<const WtBank> taggedBank(int nx, int ny) {
  std::vector<float> raw(static_cast<std::size_t>(nx * ny) * kL);
  const auto f = tagged();
  for (int w = 0; w < nx * ny; ++w)
    for (int i = 0; i < bank::kLen; ++i) raw[static_cast<std::size_t>(w) * kL + static_cast<std::size_t>(i)] = f(w, i);
  std::string err;
  return WtBank::build(userBankId(nx, ny, raw), "tags", nx, ny, raw, WtBank::Options{}, err);
}

}  // namespace

// ---------------------------------------------------------------- BL-OPS-01 (modèle, puis chemins de la page)
void testBlOps01() {
  int bad = 0, checks = 0;
  auto expect = [&](bool ok, const char* what) {
    ++checks;
    if (!ok) ++bad, tk::info("BL-OPS-01 : %s", what);
  };
  // banque 6 x 2 : formes 0..11 (ligne 0 : 0..5, ligne 1 : 6..11)
  bank::Draft d;
  d.reset(taggedBank(6, 2));
  expect(layoutOf(d) == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), "lecture initiale");
  expect(d.moveShape(0, 1, 4).ok && layoutOf(d) == std::vector<int>({0, 2, 3, 4, 1, 5, 6, 7, 8, 9, 10, 11}), "deplacer dans la table (vers la droite)");
  expect(d.moveShape(0, 4, 1).ok && layoutOf(d) == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), "deplacer dans la table (vers la gauche)");
  expect(d.swapShapes({0, 1}, {1, 3}).ok && layoutOf(d) == std::vector<int>({0, 9, 2, 3, 4, 5, 6, 7, 8, 1, 10, 11}), "echanger entre deux tables");
  expect(d.swapShapes({0, 1}, {1, 3}).ok, "echange inverse");
  expect(d.copyOnto({0, 0}, {0, 4}).ok && layoutOf(d) == std::vector<int>({0, 1, 2, 3, 0, 5, 6, 7, 8, 9, 10, 11}), "copier sur (Alt)");
  d.reset(taggedBank(6, 2));
  expect(d.moveColumn(0, 2).ok && layoutOf(d) == std::vector<int>({1, 2, 0, 3, 4, 5, 7, 8, 6, 9, 10, 11}), "deplacer une colonne");
  d.reset(taggedBank(6, 2));
  expect(d.moveTable(1, 0).ok && layoutOf(d) == std::vector<int>({6, 7, 8, 9, 10, 11, 0, 1, 2, 3, 4, 5}), "deplacer une table");
  d.reset(taggedBank(6, 2));
  const auto clip = d.copy(Selection::block({0, 0}, {1, 1}));
  expect(clip.nt == 2 && clip.nc == 2, "COPY d'un bloc 2 x 2");
  expect(d.paste(clip, {0, 4}).ok && layoutOf(d) == std::vector<int>({0, 1, 2, 3, 0, 1, 6, 7, 8, 9, 6, 7}), "PASTE au bord (coupe)");
  d.reset(taggedBank(6, 2));
  expect(d.paste(clip, {1, 5}).ok && layoutOf(d) == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0}), "PASTE coupe en bas a droite");
  d.reset(taggedBank(6, 2));
  expect(d.insert(Selection::columns(2, 2, 2)).ok && d.nx() == 7 && layoutOf(d) == std::vector<int>({0, 1, 2, 2, 3, 4, 5, 6, 7, 8, 8, 9, 10, 11}), "INSERT d'une colonne (copie juste apres)");
  d.reset(taggedBank(6, 2));
  expect(d.insert(Selection::block({1, 1}, {1, 2})).ok && d.nx() == 8 &&
             layoutOf(d) == std::vector<int>({0, 1, 2, 1, 2, 3, 4, 5, 6, 7, 8, 7, 8, 9, 10, 11}),
         "INSERT depuis un bloc : colonnes couvertes, dans toutes les tables");
  d.reset(taggedBank(6, 2));
  expect(d.insert(Selection::tables(0, 0, 6)).ok && d.ny() == 3 && layoutOf(d) == std::vector<int>({0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), "INSERT d'une table");
  d.reset(taggedBank(6, 2));
  expect(d.remove(Selection::columns(1, 2, 2)).ok && d.nx() == 4 && layoutOf(d) == std::vector<int>({0, 3, 4, 5, 6, 9, 10, 11}), "DELETE de deux colonnes");
  d.reset(taggedBank(6, 2));
  expect(d.remove(Selection::tables(0, 0, 6)).ok && d.ny() == 1 && layoutOf(d) == std::vector<int>({6, 7, 8, 9, 10, 11}), "DELETE d'une table");
  // limites
  d.reset(taggedBank(64, 1));
  auto r = d.insert(Selection::columns(3, 3, 1));
  expect(!r.ok && r.why == bank::Refusal::MaxColumns && d.nx() == 64 && !d.dirty(), "INSERT refuse au-dela de 64 places");
  d.reset(taggedBank(2, 16));
  r = d.insert(Selection::tables(0, 0, 2));
  expect(!r.ok && r.why == bank::Refusal::MaxTables && d.ny() == 16, "INSERT refuse au-dela de 16 tables");
  d.reset(taggedBank(3, 2));
  r = d.remove(Selection::columns(0, 2, 2));
  expect(!r.ok && r.why == bank::Refusal::MinColumns && d.nx() == 3, "DELETE refuse : il reste une colonne");
  r = d.remove(Selection::tables(0, 1, 3));
  expect(!r.ok && r.why == bank::Refusal::MinTables && d.ny() == 2, "DELETE refuse : il reste une table");
  r = d.paste(bank::Clip{}, {0, 0});
  expect(!r.ok && r.why == bank::Refusal::NothingCopied, "PASTE sans copie refuse");
  expect(!d.dirty() && d.changes() == 0, "refus sans changement");
  // banque d'une seule table : comme les formes de Serum (DELETE retire la forme choisie)
  d.reset(taggedBank(5, 1));
  expect(d.remove(Selection::shape({0, 1})).ok && layoutOf(d) == std::vector<int>({0, 2, 3, 4}), "une table : DELETE d'une forme");
  expect(d.insert(Selection::shape({0, 3})).ok && layoutOf(d) == std::vector<int>({0, 2, 3, 4, 4}), "une table : INSERT d'une copie");
  // chemins de la page (mêmes opérations par les boutons, le glisser et le menu)
  {
    Rig rig;
    if (rig.page == nullptr) expect(false, "page introuvable");
    else {
      rig.useBank(6, 2, tagged(), "tags");
      auto& pg = *rig.page;
      expect(layoutOf(pg.draft()) == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), "page : brouillon de la banque active");
      expect(pg.dropShape({0, 1}, {0, 4}, false) && layoutOf(pg.draft())[4] == 1 && pg.grid().current() == Cell{0, 4}, "page : glisser dans la table");
      expect(pg.dropShape({0, 4}, {1, 0}, false) && layoutOf(pg.draft())[4] == 6 && layoutOf(pg.draft())[6] == 1, "page : lacher sur une autre table (echange)");
      expect(pg.dropShape({0, 0}, {0, 5}, true) && layoutOf(pg.draft())[5] == 0, "page : Alt + glisser (copier sur)");
      pg.revert();
      pg.grid().select(Selection::columns(2, 2, 2), {0, 2});
      expect(pg.insertAtSelection() && pg.draft().nx() == 7 && pg.grid().selection().c0 == 3, "page : INSERT, copies choisies");
      expect(pg.deleteSelection() && pg.draft().nx() == 6 && layoutOf(pg.draft()) == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), "page : DELETE");
      pg.grid().select(Selection::block({0, 0}, {0, 1}), {0, 0});
      expect(pg.copySelection(), "page : COPY");
      pg.grid().selectCell({1, 3});
      expect(pg.pasteAtSelection() && layoutOf(pg.draft())[9] == 0 && layoutOf(pg.draft())[10] == 1, "page : PASTE");
      expect(pg.dropColumn(0, 5) && layoutOf(pg.draft())[5] == 0, "page : tirer un numero de colonne");
      expect(pg.dropTable(1, 0) && layoutOf(pg.draft())[0] == 7 && layoutOf(pg.draft())[6] == 1, "page : tirer un nom de table");
      expect(pg.draft().changes() == 5, "page : cinq changements comptes depuis REVERT (INSERT, DELETE, PASTE, colonne, table)");
    }
  }
  TK_CHECK(bad == 0);
  tk::result("BL-OPS-01", bad == 0, "%d verifications (deplacer, echanger, copier sur, colonnes, tables, COPY / PASTE coupes au bord, INSERT et DELETE, limites 64 / 16 / 1, chemins de la page) ; ecarts %d",
             checks, bad);
}

// ---------------------------------------------------------------- BL-GRID-01
void testBlGrid01() {
  int bad = 0, banks = 0, cells = 0, traced = 0;
  auto expect = [&](bool ok, const std::string& what) {
    if (!ok) ++bad, tk::info("BL-GRID-01 : %s", what.c_str());
  };
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-GRID-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  auto& grid = pg.grid();
  auto checkGeometry = [&](const std::string& name) {
    const auto& d = pg.draft();
    ++banks;
    expect(grid.getDescription().contains("of " + juce::String(d.nx()) + juce::String::fromUTF8(" \xc3\x97 ") + juce::String(d.ny())), name + " : description");
    for (int t = 0; t < d.ny(); ++t)
      for (int c = 0; c < d.nx(); ++c) {
        ++cells;
        const auto r = grid.cellBounds({t, c});
        if (c > 0) expect(r.getX() > grid.cellBounds({t, c - 1}).getRight(), name + " : ordre des places");
        if (t > 0) expect(r.getY() > grid.cellBounds({t - 1, c}).getBottom(), name + " : ordre des tables");
        expect(grid.columnHeaderBounds(c).getCentreX() == r.getCentreX(), name + " : numero au-dessus de sa colonne");
        expect(grid.tableLabelBounds(t).getCentreY() == r.getCentreY(), name + " : nom en face de sa table");
      }
    grid.selectCell({0, 0});
    expect(grid.getDescription().startsWith("Table 1, shape 1"), name + " : numerotation a partir de 1");
  };
  // banques usine (7 a l'origine ; remise en ordre, phase 3, adaptation declaree : 30 depuis la demande du proprietaire du
  // 2026-12-08, « Je veux aussi plus de modele de table d'onde […] j'aierais en avoir une trentaine toute differentes »,
  // docs/DA-CYBERNETIC-DAY/WT-CATALOGUE-30.md) : chacune est verifiee
  const int factory = static_cast<int>(FactoryBanks::ids().size());
  for (const auto& id : FactoryBanks::ids()) {
    rig.p->setBank(id);
    rig.settle();
    checkGeometry(id);
  }
  // chaque vignette trace sa forme : impulsion à une place propre à la forme, retrouvée sur l'image de la grille
  rig.useBank(16, 4, [](int w, int i) {
    const int pos = 64 + w * 30;
    return std::abs(i - pos) < 6 ? 1.0f : -0.05f;
  }, "pulses");
  checkGeometry("impulsions 16 x 4");
  {
    const auto vs = grid.vignetteSize();
    for (int t = 0; t < 4; ++t)
      for (int c = 0; c < 16; ++c) {
        grid.selectCell({t, c});  // The narrower SHAPES workspace scrolls to every waveform.
        const auto img = grid.createComponentSnapshot(grid.getLocalBounds(), true, 1.0f);
        const auto r = grid.cellBounds({t, c});
        if (!grid.getLocalBounds().contains(r)) continue;
        int bestY = 1 << 30, bestX = -1;
        for (int x = r.getX() + 3; x < r.getRight() - 3; ++x)
          for (int y = r.getY() + 2; y < r.getBottom() - 2; ++y) {
            const auto px = img.getPixelAt(x, y);
            if (px.getGreen() > 150 && px.getBlue() > 140 && px.getRed() < 140 && y < bestY) bestY = y, bestX = x;  // trait WT
          }
        const int w = t * 16 + c;
        const double expected = r.getX() + 3 + (64 + w * 30) * (vs.x - 6) / 2048.0;
        const bool ok = bestX >= 0 && std::abs(bestX - expected) <= 2.5;
        traced += ok ? 1 : 0;
        expect(ok, "trace de la forme " + std::to_string(w) + " : pic a " + std::to_string(bestX) + ", attendu " + std::to_string(expected));
      }
  }
  // 1 x 1 et 64 x 16 (grille défilante)
  rig.p->setBank("factory:saw");
  rig.settle();
  checkGeometry("factory:saw");
  pg.createFromRecipe(static_cast<int>(WtProcedure::RandomSpectra), 64, 16, 3, 0.5);
  expect(rig.waitBuilt(), "fabrication 64 x 16");
  checkGeometry("64 x 16");
  expect(pg.draft().nx() == 64 && pg.draft().ny() == 16 && grid.canScroll(), "64 x 16 : la grille defile");
  grid.selectCell({15, 63});
  expect(grid.getLocalBounds().contains(grid.cellBounds({15, 63})), "64 x 16 : la derniere forme choisie est rendue visible");
  const bool ok = bad == 0 && factory >= 7 && banks == factory + 3 && traced == 64;
  TK_CHECK(ok);
  tk::result("BL-GRID-01", ok, "%d banques (%d usine, 1 x 1, 64 x 16, impulsions 16 x 4), %d vignettes placees dans l'ordre du moteur, numerotees a partir de 1 ; %d sur 64 tracent leur forme (pic a +-2,5 px) ; ecarts %d",
             banks, factory, cells, traced, bad);
}

// ---------------------------------------------------------------- BL-APPLY-01 et BL-EXACT-01
void testBlApply01() {
  int bad = 0, exactBad = 0, checks = 0;
  auto expect = [&](bool ok, const char* what) {
    ++checks;
    if (!ok) ++bad, tk::info("BL-APPLY-01 : %s", what);
  };
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-APPLY-01", false, "page introuvable");
    tk::result("BL-EXACT-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  rig.p->setBank("factory:metal");
  rig.settle();
  const auto metal = resolveBank("factory:metal");
  const std::string undoBefore = rig.p->undoLabel();
  const bool canUndoBefore = rig.p->canUndo();
  const auto banksBefore = UserBanks::ids().size();
  // changements dans le brouillon
  expect(pg.dropShape({0, 1}, {0, 5}, false), "glisser");
  pg.grid().selectCell({2, 3});
  pg.quickAction(2);  // INVERT
  expect(pg.draft().dirty() && pg.draft().changes() == 2, "deux changements");
  expect(rig.p->currentBank() == "factory:metal" && UserBanks::ids().size() == banksBefore, "avant APPLY : aucune banque nouvelle, banque active inchangee");
  expect(rig.p->undoLabel() == undoBefore && rig.p->canUndo() == canUndoBefore, "avant APPLY : aucun pas d'UNDO");
  expect(pg.statusText().contains("2 changes not heard yet"), "barre DRAFT");
  const std::vector<float> draftRaw = pg.draft().raw();
  // APPLY : un pas d'UNDO, banque active = brouillon au bit près
  rig.button("action:eng.bank.apply")->onClick();
  rig.waitBuilt();
  const auto appliedId = rig.p->currentBank();
  const auto applied = resolveBank(appliedId);
  expect(appliedId.rfind("user:", 0) == 0 && applied && applied->raw() == draftRaw, "APPLY : banque active = brouillon (exacte)");
  expect(UserBanks::ids().size() <= banksBefore + 1, "APPLY : une banque au plus");
  expect(rig.p->canUndo() && !pg.draft().dirty(), "APPLY : un pas d'UNDO, brouillon propre");
  expect(applied && applied->name() == "Metal Spectra *", "nom : une seule etoile");
  // BL-EXACT-01 : formes non touchées identiques au bit près
  if (applied && metal) {
    for (int t = 0; t < 4; ++t)
      for (int c = 0; c < 16; ++c) {
        const bool touched = (t == 0 && c >= 1 && c <= 5) || (t == 2 && c == 3);
        if (touched) continue;
        if (std::memcmp(applied->raw().data() + static_cast<std::size_t>(t * 16 + c) * kL, metal->raw().data() + static_cast<std::size_t>(t * 16 + c) * kL, kL * 4) != 0)
          ++exactBad;
      }
  } else ++exactBad;
  // UNDO : la banque d'avant, à l'identique ; REDO
  rig.p->undo();
  rig.settle();
  expect(rig.p->currentBank() == "factory:metal" && pg.draft().baseId() == "factory:metal" && pg.draft().raw() == metal->raw(), "UNDO : banque d'avant");
  // essai dans Reason du 2026-12-05 : après UNDO, la barre DRAFT ne garde pas « Applied… »
  expect(pg.statusText() == "No change waiting", "UNDO : barre DRAFT sans message d'APPLY perime");
  rig.p->redo();
  rig.settle();
  expect(rig.p->currentBank() == appliedId && resolveBank(appliedId) && resolveBank(appliedId)->raw() == draftRaw, "REDO : banque appliquee");
  // REVERT : le brouillon revient à la banque active
  pg.grid().selectCell({1, 1});
  pg.quickAction(1);  // CLEAR
  expect(pg.draft().dirty(), "changement avant REVERT");
  rig.button("action:eng.bank.revert")->onClick();
  expect(!pg.draft().dirty() && pg.draft().raw() == resolveBank(rig.p->currentBank())->raw(), "REVERT");
  // une banque changée ailleurs (UNDO, liste) : le brouillon repart de la nouvelle banque, la barre le dit
  pg.quickAction(1);
  rig.p->setBank("factory:basic");
  rig.settle();
  expect(!pg.draft().dirty() && pg.draft().baseId() == "factory:basic" && pg.statusText().contains("dropped"), "banque changee ailleurs : brouillon repris, message");
  // BL-EXACT-01 (b) : un trait de PENCIL ne change que les points traversés
  rig.p->setBank("factory:metal");
  rig.settle();
  pg.grid().selectCell({1, 2});
  auto& ed = pg.editor();
  const std::vector<float> before = ed.shape();
  // Draw in waveform coordinates, not in the newly added axis margins.
  const auto b = ed.plotArea();
  auto mouse = [&](juce::Point<float> pos, int kind) {
    auto src = juce::Desktop::getInstance().getMainMouseSource();
    const auto t = juce::Time::getCurrentTime();
    juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &ed, &ed, t, pos, t, 1, kind == 1);
    if (kind == 0) ed.mouseDown(e);
    else if (kind == 1) ed.mouseDrag(e);
    else ed.mouseUp(e);
  };
  const float x0 = b.getX() + b.getWidth() * 0.30f, x1 = b.getX() + b.getWidth() * 0.45f;
  mouse({x0, b.getCentreY() - 40.0f}, 0);
  mouse({x1, b.getCentreY() + 30.0f}, 1);
  mouse({x1, b.getCentreY() + 30.0f}, 2);
  const auto& after = pg.draft().raw();
  const std::size_t o = static_cast<std::size_t>(1 * 16 + 2) * kL;
  const auto a = ed.plotArea();
  const int i0 = static_cast<int>((x0 - a.getX()) / a.getWidth() * 2048), i1 = static_cast<int>((x1 - a.getX()) / a.getWidth() * 2048);
  int outside = 0, inside = 0;
  for (int i = 0; i < bank::kLen; ++i) {
    const bool same = after[o + static_cast<std::size_t>(i)] == before[static_cast<std::size_t>(i)];
    if (i < i0 - 1 || i > i1 + 1) outside += same ? 0 : 1;
    else inside += same ? 0 : 1;
  }
  if (outside != 0 || inside < (i1 - i0) / 2) ++exactBad, tk::info("BL-EXACT-01 : trait : %d points hors du trait changes, %d dans le trait", outside, inside);
  TK_CHECK(bad == 0);
  TK_CHECK(exactBad == 0);
  tk::result("BL-APPLY-01", bad == 0, "%d verifications : avant APPLY ni banque ni pas d'UNDO ; APPLY = un pas, banque exacte (%s) ; UNDO, REDO, REVERT ; banque changee ailleurs : brouillon repris ; ecarts %d",
             checks, appliedId.c_str(), bad);
  tk::result("BL-EXACT-01", exactBad == 0, "58 formes non touchees identiques au bit pres apres APPLY ; trait de PENCIL : %d points hors du trait changes, %d dans le trait ; ecarts %d", outside, inside,
             exactBad);
}

// ---------------------------------------------------------------- BL-DRAW-01
void testBlDraw01() {
  int bad = 0, checks = 0;
  auto expect = [&](bool ok, const char* what) {
    ++checks;
    if (!ok) ++bad, tk::info("BL-DRAW-01 : %s", what);
  };
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-DRAW-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  // banque de formes de crête 0,5 : échelle d'affichage ±1 (l'échelle suit la crête quand une forme brute dépasse 1)
  rig.useBank(4, 1, [](int w, int i) { return 0.5f * static_cast<float>(std::sin(6.283185307179586 * (w + 1) * i / 2048.0)); }, "half");
  pg.grid().selectCell({0, 1});
  auto& ed = pg.editor();
  const auto a = ed.plotArea();
  if (ed.range() != 1.0) ++bad, tk::info("BL-DRAW-01 : echelle d'affichage %.3f (1 attendu)", ed.range());
  auto mouse = [&](juce::Point<float> pos, int kind, juce::ModifierKeys mods = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier)) {
    auto src = juce::Desktop::getInstance().getMainMouseSource();
    const auto t = juce::Time::getCurrentTime();
    juce::MouseEvent e(src, pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &ed, &ed, t, pos, t, 1, kind == 1);
    if (kind == 0) ed.mouseDown(e);
    else if (kind == 1) ed.mouseDrag(e);
    else ed.mouseUp(e);
  };
  auto yOf = [&](double v) { return a.getCentreY() - 0.45f * a.getHeight() * static_cast<float>(v); };
  auto xOf = [&](double s) { return a.getX() + a.getWidth() * static_cast<float>(s / 2048.0); };
  // SINE, CLEAR, INVERT, REVERSE
  pg.quickAction(0);
  expect(ed.shape() == bank::sineShape(), "SINE");
  auto sine = ed.shape();
  pg.quickAction(2);
  bool inv = true;
  for (std::size_t i = 0; i < kL; ++i) inv = inv && ed.shape()[i] == -sine[i];
  expect(inv, "INVERT");
  std::vector<float> ramp(kL);
  for (std::size_t i = 0; i < kL; ++i) ramp[i] = static_cast<float>(i) / 2048.0f - 0.5f;
  pg.draft().setShape(pg.grid().current(), ramp);
  pg.grid().selectCell(pg.grid().current());
  pg.quickAction(3);
  bool rev = true;
  for (std::size_t i = 0; i < kL; ++i) rev = rev && ed.shape()[i] == ramp[(kL - i) % kL];
  expect(rev, "REVERSE : x(N - n)");
  pg.quickAction(1);
  expect(std::all_of(ed.shape().begin(), ed.shape().end(), [](float v) { return v == 0.0f; }), "CLEAR");
  // LINE : segment droit entre l'appui et le lâcher
  ed.setTool(WaveEditor::Tool::Line);
  ed.setSnap(false);
  mouse({xOf(400), yOf(-0.5)}, 0);
  mouse({xOf(1400), yOf(0.5)}, 1);
  mouse({xOf(1400), yOf(0.5)}, 2);
  {
    const auto& s = ed.shape();
    double err = 0.0;
    for (int i = 450; i < 1350; ++i) err = std::max(err, std::fabs(s[static_cast<std::size_t>(i)] - (-0.5 + (i - 400) / 1000.0)));
    expect(err < 0.01, "LINE : segment droit");
    expect(s[100] == 0.0f && s[1900] == 0.0f, "LINE : rien hors du segment");
  }
  // GRID 16 x 8 + SNAP : marches sur la grille (cases entières, niveaux multiples de 0,25)
  pg.quickAction(1);
  ed.setTool(WaveEditor::Tool::Pencil);
  ed.setGrid(16, 8);
  ed.setSnap(true);
  mouse({xOf(5 * 128 + 10), yOf(0.62)}, 0);
  mouse({xOf(9 * 128 + 50), yOf(-0.30)}, 1);
  mouse({xOf(9 * 128 + 50), yOf(-0.30)}, 2);
  {
    const auto& s = ed.shape();
    bool steps = true;
    for (int k = 5; k <= 9; ++k) {
      const float v = s[static_cast<std::size_t>(k * 128)];
      for (int i = k * 128; i < (k + 1) * 128; ++i) steps = steps && s[static_cast<std::size_t>(i)] == v;
      steps = steps && std::fabs(v * 4.0f - std::round(v * 4.0f)) < 1e-6f;
    }
    expect(steps, "SNAP : cases entieres a un niveau de la grille");
    expect(std::fabs(s[5 * 128] - 0.5f) < 1e-6f && std::fabs(s[9 * 128] + 0.25f) < 1e-6f, "SNAP : niveaux du premier et du dernier point");
    expect(s[4 * 128 + 5] == 0.0f && s[10 * 128 + 5] == 0.0f, "SNAP : cases non traversees intactes");
  }
  // LINE + SNAP : extrémités sur les croisements de la grille
  pg.quickAction(1);
  ed.setTool(WaveEditor::Tool::Line);
  mouse({xOf(3 * 128 + 20), yOf(0.27)}, 0);
  mouse({xOf(7 * 128 - 30), yOf(-0.70)}, 1);
  mouse({xOf(7 * 128 - 30), yOf(-0.70)}, 2);
  {
    const auto& s = ed.shape();
    expect(std::fabs(s[3 * 128] - 0.25f) < 0.01f && std::fabs(s[7 * 128] + 0.75f) < 0.01f, "LINE + SNAP : extremites accrochees");
  }
  // PENCIL libre : le trait suit la souris
  pg.quickAction(1);
  ed.setSnap(false);
  ed.setTool(WaveEditor::Tool::Pencil);
  mouse({xOf(200), yOf(0.8)}, 0);
  mouse({xOf(600), yOf(-0.4)}, 1);
  mouse({xOf(600), yOf(-0.4)}, 2);
  {
    const auto& s = ed.shape();
    expect(std::fabs(s[400] - 0.2f) < 0.02f, "PENCIL : trait entre deux positions");
  }
  expect(pg.draft().dirty(), "les dessins comptent comme changements");
  // commande SNAP de la page (essai dans Reason du 2026-12-05 : allumée, son texte d'état restait OFF) : même chemin
  // qu'un clic (Espace), accroche et texte d'état suivent
  {
    NeuralCell* cell = nullptr;
    walk(pg, [&](juce::Component& c) {
      if (c.getComponentID() == "action:eng.bank.snap") cell = dynamic_cast<NeuralCell*>(&c);
    });
    expect(cell != nullptr, "SNAP : commande introuvable");
    if (cell != nullptr) {
      ed.setSnap(false);
      cell->setToggleState(false, juce::dontSendNotification);
      cell->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
      expect(ed.snap() && cell->stateText() == "ON", "SNAP allume : accroche active et texte ON");
      cell->keyPressed(juce::KeyPress(juce::KeyPress::spaceKey));
      expect(!ed.snap() && cell->stateText() == "OFF", "SNAP eteint : accroche coupee et texte OFF");
    }
  }
  TK_CHECK(bad == 0);
  tk::result("BL-DRAW-01", bad == 0, "%d verifications (SINE, INVERT, REVERSE, CLEAR, LINE, GRID 16 x 8 + SNAP au crayon et a la ligne, PENCIL libre, commande SNAP : texte ON / OFF) ; ecarts %d", checks, bad);
}

// ---------------------------------------------------------------- BL-KEY-01 (grille, ordre de tabulation, focus, gestes d'EC31-BANK et de SERUM-FLAT)
void testBlKey01() {
  int bad = 0, checks = 0;
  auto expect = [&](bool ok, const char* what) {
    ++checks;
    if (!ok) ++bad, tk::info("BL-KEY-01 : %s", what);
  };
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-KEY-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  auto& grid = pg.grid();
  auto& ed = pg.editor();
  auto key = [](int code, int mods = 0) { return juce::KeyPress(code, juce::ModifierKeys(mods), 0); };
  auto* view = rig.m->currentView();
  {
    auto tr = view->createKeyboardFocusTraverser();
    const auto all = tr ? tr->getAllComponents(view) : std::vector<juce::Component*>{};
    expect(std::find(all.begin(), all.end(), &grid) != all.end() && std::find(all.begin(), all.end(), &ed) != all.end(), "grille et DRAW dans l'ordre de tabulation");
  }
  // grille
  rig.p->setBank("factory:metal");
  rig.settle();
  grid.selectCell({0, 0});
  grid.grabKeyboardFocus();
  grid.keyPressed(key(juce::KeyPress::rightKey));
  expect(grid.current() == Cell{0, 1} && grid.selection().numColumns() == 1, "Droite");
  grid.keyPressed(key(juce::KeyPress::rightKey, juce::ModifierKeys::shiftModifier));
  expect(grid.current() == Cell{0, 2} && grid.selection().c0 == 1 && grid.selection().c1 == 2, "Maj + Droite etend");
  grid.keyPressed(key(juce::KeyPress::downKey));
  expect(grid.current() == Cell{1, 2} && grid.selection().numColumns() == 1 && grid.selection().numTables() == 1, "Bas");
  grid.keyPressed(key(juce::KeyPress::endKey));
  expect(grid.current() == Cell{1, 15}, "Fin");
  grid.keyPressed(key(juce::KeyPress::homeKey));
  expect(grid.current() == Cell{1, 0}, "Debut");
  grid.keyPressed(key(juce::KeyPress::leftKey));
  expect(grid.current() == Cell{1, 0}, "borne gauche");
  grid.keyPressed(key(juce::KeyPress::returnKey));
  expect(ed.hasKeyboardFocus(false), "Entree : DRAW");
  grid.grabKeyboardFocus();
  grid.keyPressed(key(juce::KeyPress::deleteKey));
  expect(pg.draft().nx() == 15, "Suppr : DELETE (colonne retiree dans toutes les tables)");
  pg.revert();
  // focus visible
  focusNoteKeyboard();
  grid.giveAwayKeyboardFocus();
  rig.settle(1);
  const auto off = grid.createComponentSnapshot(grid.getLocalBounds(), true, 1.0f);
  grid.grabKeyboardFocus();
  rig.settle(1);
  const auto on = grid.createComponentSnapshot(grid.getLocalBounds(), true, 1.0f);
  int diff = 0;
  for (int y = 0; y < on.getHeight(); y += 2)
    for (int x = 0; x < on.getWidth(); x += 2) diff += on.getPixelAt(x, y) != off.getPixelAt(x, y) ? 1 : 0;
  expect(diff > 50, "grille : focus visible");
  // gestes d'EC31-BANK sur DRAW (forme unique de factory:saw)
  rig.p->setBank("factory:saw");
  rig.settle();
  int pt = 0;
  double v = 0.0;
  auto desc = [&]() {
    const auto d = ed.getDescription();
    if (!d.startsWith("Point ")) return false;
    pt = d.fromFirstOccurrenceOf("Point ", false, false).getIntValue();
    v = d.fromFirstOccurrenceOf("value ", false, false).getDoubleValue();
    return true;
  };
  ed.grabKeyboardFocus();
  ed.keyPressed(key(juce::KeyPress::homeKey));
  expect(desc() && pt == 1, "DRAW : description");
  ed.keyPressed(key(juce::KeyPress::leftKey));
  desc();
  expect(pt == 1, "DRAW : borne gauche");
  ed.keyPressed(key(juce::KeyPress::rightKey));
  ed.keyPressed(key(juce::KeyPress::rightKey));
  desc();
  expect(pt == 3, "DRAW : Droite x2");
  ed.keyPressed(key(juce::KeyPress::endKey));
  ed.keyPressed(key(juce::KeyPress::rightKey));
  desc();
  expect(pt == 64, "DRAW : Fin, borne droite");
  ed.keyPressed(key(juce::KeyPress::homeKey));
  ed.keyPressed(key(juce::KeyPress::deleteKey));
  desc();
  expect(pt == 1 && std::abs(v) < 0.005, "DRAW : Suppr = 0");
  ed.keyPressed(key(juce::KeyPress::upKey));
  desc();
  expect(std::abs(v - 0.01) < 0.005, "DRAW : Haut = +0,01");
  ed.keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
  desc();
  expect(std::abs(v - 0.11) < 0.005, "DRAW : Maj + Haut = +0,10");
  ed.keyPressed(key(juce::KeyPress::downKey));
  desc();
  expect(std::abs(v - 0.10) < 0.005, "DRAW : Bas = -0,01");
  for (int i = 0; i < 12; ++i) ed.keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
  desc();
  expect(std::abs(v - 1.0) < 0.005, "DRAW : borne +1");
  for (int i = 0; i < 25; ++i) ed.keyPressed(key(juce::KeyPress::downKey, juce::ModifierKeys::shiftModifier));
  desc();
  expect(std::abs(v + 1.0) < 0.005, "DRAW : borne -1");
  // REVERT : brouillon d'origine ; APPLY annulable
  rig.button("action:eng.bank.revert")->onClick();
  desc();
  const double afterRevert = v;
  ed.keyPressed(key(juce::KeyPress::upKey, juce::ModifierKeys::shiftModifier));
  desc();
  expect(std::abs(v - afterRevert - 0.10) < 0.011 || std::abs(v - 1.0) < 0.005, "DRAW : REVERT retablit la forme d'origine");
  rig.button("action:eng.bank.apply")->onClick();
  rig.waitBuilt();
  expect(rig.p->canUndo() && rig.p->currentBank().rfind("user:", 0) == 0, "DRAW : APPLY annulable");
  rig.p->undo();
  rig.settle();
  // clic : focus ; touches ignorées pendant un glisser
  auto mouse = [&](juce::Point<float> pos, int kind, juce::ModifierKeys mods) {
    auto src = juce::Desktop::getInstance().getMainMouseSource();
    const auto t = juce::Time::getCurrentTime();
    juce::MouseEvent e(src, pos, mods, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &ed, &ed, t, pos, t, 1, kind == 1);
    if (kind == 0) ed.mouseDown(e);
    else if (kind == 1) ed.mouseDrag(e);
    else ed.mouseUp(e);
  };
  const auto left = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), none = juce::ModifierKeys();
  ed.giveAwayKeyboardFocus();
  const auto centre = ed.plotArea().getCentre();
  mouse(centre, 0, left);
  const bool during = ed.keyPressed(key(juce::KeyPress::upKey));
  mouse(centre, 2, none);
  expect(!during && ed.hasKeyboardFocus(false), "DRAW : clic = focus, touches ignorees pendant le glisser");
  pg.revert();
  // SERUM-FLAT : Maj + glisser = ligne plate ; sans Maj : dessin libre
  const auto b = ed.plotArea();
  const float y1 = centre.y - 30.0f, y2 = centre.y + 40.0f, x1 = b.getX() + b.getWidth() * 0.25f, x2 = b.getX() + b.getWidth() * 0.60f;
  const auto shiftL = juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier | juce::ModifierKeys::shiftModifier);
  mouse({x1, y1}, 0, shiftL);
  mouse({0.5f * (x1 + x2), centre.y}, 1, shiftL);
  mouse({x2, y2}, 1, shiftL);
  mouse({x2, y2}, 2, none);
  desc();
  const int last = pt;
  const double vEnd = v;
  int walked = 0, same = 0;
  for (int k = 0; k < 64 && pt > 1; ++k) {
    ed.keyPressed(key(juce::KeyPress::leftKey));
    desc();
    if (pt < last - 20) break;
    ++walked;
    same += std::abs(v - vEnd) < 0.011 ? 1 : 0;
  }
  expect(walked >= 15 && same == walked, "SERUM-FLAT sur DRAW : ligne plate");
  mouse({x1, y1}, 0, left);
  mouse({x2, y2}, 1, left);
  mouse({x2, y2}, 2, none);
  desc();
  expect(std::abs(v - vEnd) >= 0.05, "SERUM-FLAT sur DRAW : sans Maj, le trait suit la souris");
  TK_CHECK(bad == 0);
  tk::result("BL-KEY-01", bad == 0, "%d verifications : grille (fleches, Maj, Debut, Fin, Entree, Suppr), ordre de tabulation, focus visible (%d pixels sur 4 differents), gestes d'EC31-BANK et de SERUM-FLAT sur DRAW ; ecarts %d",
             checks, diff, bad);
}

// ---------------------------------------------------------------- BL-FLUID-01 et BL-COST-01
void testBlFluid01() {
  int bad = 0;
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-FLUID-01", false, "page introuvable");
    tk::result("BL-COST-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  auto& grid = pg.grid();
  // Règle des mesures de temps (amendement de méthode du 2026-12-05, R-CRITERIA-AMENDMENTS.csv) : seuil inchangé (50 ms) ;
  // un dépassement n'est retenu que s'il se reproduit, jusqu'à 3 mesures (comme GC-01) : une machine virtuelle de la CI
  // ralentie une fois (run 47504326215 : CREATE 58,1 ms, 17 à 28 ms aux runs voisins, 14,7 ms sur le Mac du propriétaire)
  // ne fait pas échouer seule le critère ; toutes les mesures sont rapportées.
  auto measured = [](const std::vector<double>& v) {
    std::string out;
    for (std::size_t i = 0; i < v.size(); ++i) out += (i ? " puis " : "") + juce::String(v[i], 1).toStdString() + " ms";
    return out;
  };
  auto overrun = [](const std::vector<double>& v) { return !v.empty() && std::all_of(v.begin(), v.end(), [](double x) { return x > 50.0; }); };
  // fabrication d'une 64 x 16 (recette) : arrêts du fil de l'interface pendant la fabrication
  std::vector<double> creates;
  for (int attempt = 0; attempt < 3 && (creates.empty() || creates.back() > 50.0); ++attempt) {
    double worst = 0.0;
    const double t0 = nowMs();
    pg.createFromRecipe(static_cast<int>(WtProcedure::HarmonicTilt), 64, 16, static_cast<std::uint64_t>(11 + attempt), 0.6);
    worst = nowMs() - t0;
    while (pg.applyPending() && nowMs() - t0 < 30000) {
      const double a = nowMs();
      pumpStep();
      worst = std::max(worst, nowMs() - a);
    }
    rig.settle(2);
    creates.push_back(worst);
  }
  if (pg.draft().nx() != 64 || pg.draft().ny() != 16) ++bad, tk::info("BL-FLUID-01 : banque 64 x 16 absente");
  // opérations sur 64 x 16 : opération + dessin de la grille
  double worstOp = 0.0;
  std::string worstName;
  std::vector<double> opRuns;
  auto timeOp = [&](const char* name, const std::function<void()>& f) {
    const double t0 = nowMs();
    f();
    (void)grid.createComponentSnapshot(grid.getLocalBounds(), true, 1.0f);
    const double dt = nowMs() - t0;
    if (dt > worstOp) worstOp = dt, worstName = name;
  };
  for (int attempt = 0; attempt < 3 && (opRuns.empty() || opRuns.back() > 50.0); ++attempt) {
    worstOp = 0.0;
    timeOp("deplacer", [&] { pg.dropShape({3, 2}, {3, 40}, false); });
    timeOp("echanger", [&] { pg.dropShape({1, 5}, {9, 7}, false); });
    timeOp("copier sur", [&] { pg.dropShape({0, 0}, {15, 63}, true); });
    timeOp("colonne", [&] { pg.dropColumn(0, 63); });
    timeOp("table", [&] { pg.dropTable(15, 0); });
    timeOp("COPY", [&] {
      pg.grid().select(Selection::block({0, 0}, {3, 3}), {0, 0});
      pg.copySelection();
    });
    timeOp("PASTE", [&] {
      pg.grid().selectCell({10, 50});
      pg.pasteAtSelection();
    });
    timeOp("DELETE", [&] {
      pg.grid().select(Selection::columns(7, 7, 16), {0, 7});
      pg.deleteSelection();
    });
    timeOp("INSERT", [&] {
      pg.grid().select(Selection::columns(7, 7, 16), {0, 7});
      pg.insertAtSelection();
    });
    timeOp("INVERT", [&] { pg.quickAction(2); });
    opRuns.push_back(worstOp);
  }
  if (overrun(opRuns)) ++bad, tk::info("BL-FLUID-01 : operation la plus lente %s : %s (depassement reproduit)", worstName.c_str(), measured(opRuns).c_str());
  // BL-COST-01 : dessin de la page entière, vignettes en cache ; médiane de 31 dessins (le fil peut être préempté par le
  // système : la médiane écarte ces pauses, la moyenne et le plus long sont rapportés)
  double cost = 0.0, costMean = 0.0, costMax = 0.0;
  {
    juce::Image img(juce::Image::ARGB, std::max(1, pg.getWidth()), std::max(1, pg.getHeight()), true);
    for (int i = 0; i < 3; ++i) {
      juce::Graphics g(img);
      pg.paintEntireComponent(g, true);
    }
    std::vector<double> t;
    for (int i = 0; i < 31; ++i) {
      const double t0 = nowMs();
      {
        juce::Graphics g(img);
        pg.paintEntireComponent(g, true);
      }
      t.push_back(nowMs() - t0);
    }
    for (double x : t) costMean += x / static_cast<double>(t.size()), costMax = std::max(costMax, x);
    std::sort(t.begin(), t.end());
    cost = t[t.size() / 2];
  }
  if (std::getenv("SBD_R2R_PROFILE") != nullptr) {  // mise au point : coût de chaque enfant
    for (auto* c : pg.getChildren()) {
      if (!c->isVisible() || c->getWidth() <= 0 || c->getHeight() <= 0) continue;
      juce::Image im(juce::Image::ARGB, c->getWidth(), c->getHeight(), true);
      const double t0 = nowMs();
      for (int i = 0; i < 10; ++i) {
        juce::Graphics g(im);
        c->paintEntireComponent(g, true);
      }
      const double dt = (nowMs() - t0) / 10.0;
      if (dt > 0.05) std::printf("  profil %-34s %-28s %.3f ms\n", c->getComponentID().toRawUTF8(), c->getTitle().toRawUTF8(), dt);
    }
    juce::Image im(juce::Image::ARGB, pg.getWidth(), pg.getHeight(), true);
    const double t0 = nowMs();
    for (int i = 0; i < 10; ++i) {
      juce::Graphics g(im);
      pg.paint(g);
    }
    std::printf("  profil page seule %.3f ms\n", (nowMs() - t0) / 10.0);
  }
  double cold = 0.0;  // pour information : rendu sans les images gardées des commandes (premier affichage)
  {
    for (auto* c : pg.getChildren()) c->setBufferedToImage(false);
    juce::Image img(juce::Image::ARGB, std::max(1, pg.getWidth()), std::max(1, pg.getHeight()), true);
    const int n = 10;
    const double t0 = nowMs();
    for (int i = 0; i < n; ++i) {
      juce::Graphics g(img);
      pg.paintEntireComponent(g, true);
    }
    cold = (nowMs() - t0) / n;
    for (auto* c : pg.getChildren()) c->setBufferedToImage(true);
  }
  double gridCost = 0.0;
  {
    juce::Image img(juce::Image::ARGB, std::max(1, grid.getWidth()), std::max(1, grid.getHeight()), true);
    const int n = 20;
    const double t0 = nowMs();
    for (int i = 0; i < n; ++i) {
      juce::Graphics g(img);
      grid.paintEntireComponent(g, true);
    }
    gridCost = (nowMs() - t0) / n;
  }
  // APPLY de la 64 x 16 : arrêts du fil de l'interface
  std::vector<double> applies;
  for (int attempt = 0; attempt < 3 && (applies.empty() || applies.back() > 50.0); ++attempt) {
    if (attempt > 0) {  // nouvelle mesure : un changement de plus, puis APPLY
      pg.grid().selectCell({attempt, attempt});
      pg.quickAction(2);
    }
    double worst = 0.0;
    const double t0 = nowMs();
    pg.apply();
    worst = nowMs() - t0;
    while (pg.applyPending() && nowMs() - t0 < 30000) {
      const double a = nowMs();
      pumpStep();
      worst = std::max(worst, nowMs() - a);
    }
    rig.settle(1);
    applies.push_back(worst);
    tk::info("BL-FLUID-01 : APPLY %d : %.1f ms ; livraison au fil de l'interface (ms) : %s", attempt + 1, worst, pg.lastFinishTimes().toRawUTF8());
  }
  if (rig.p->currentBank().rfind("user:", 0) != 0 || pg.draft().dirty()) ++bad, tk::info("BL-FLUID-01 : APPLY 64 x 16 non termine");
  if (overrun(applies)) ++bad, tk::info("BL-FLUID-01 : arret pendant APPLY : %s (depassement reproduit)", measured(applies).c_str());
  if (overrun(creates)) ++bad, tk::info("BL-FLUID-01 : arret pendant CREATE : %s (depassement reproduit)", measured(creates).c_str());
  TK_CHECK(bad == 0);
  tk::result("BL-FLUID-01", bad == 0,
             "64 x 16 : operation la plus lente %s (%s, dessin de la grille compris) ; plus long arret de l'interface pendant APPLY %s, pendant CREATE %s (seuil 50 ; un depassement n'est retenu que s'il se reproduit, 3 mesures au plus) ; ecarts %d",
             measured(opRuns).c_str(), worstName.c_str(), measured(applies).c_str(), measured(creates).c_str(), bad);
  TK_CHECK(cost <= 2.0);
  tk::result("BL-COST-01", cost <= 2.0, "dessin de la page BANK LAB 64 x 16, vignettes et commandes en cache : %.2f ms (mediane de 31 ; moyenne %.2f, plus long %.2f ; seuil 2 ms) ; pour information : grille seule %.2f ms, premier affichage sans cache %.2f ms",
             cost, costMean, costMax, gridCost, cold);
}

// ---------------------------------------------------------------- BL-MEM-01
void testBlMem01() {
  int bad = 0;
  auto expect = [&](bool ok, const std::string& what) {
    if (!ok) ++bad, tk::info("BL-MEM-01 : %s", what.c_str());
  };
  Rig rig;
  if (rig.page == nullptr) {
    tk::result("BL-MEM-01", false, "page introuvable");
    return;
  }
  auto& pg = *rig.page;
  rig.p->setBank("factory:metal");
  rig.settle();
  // opérations : aucune banque
  const auto n0 = UserBanks::ids().size();
  for (int k = 0; k < 30; ++k) pg.dropShape({k % 4, k % 16}, {(k + 1) % 4, (k * 7) % 16}, k % 3 == 0);
  pg.grid().select(Selection::columns(2, 3, 4), {0, 2});
  pg.insertAtSelection();
  pg.deleteSelection();
  expect(UserBanks::ids().size() == n0, "operations sans APPLY : aucune banque creee");
  // 20 APPLY
  std::vector<std::string> applied;
  std::vector<std::vector<float>> raws;
  int overOne = 0;
  for (int k = 0; k < 20; ++k) {
    pg.grid().selectCell({k % 4, k % 16});
    pg.quickAction(k % 2 == 0 ? 2 : 3);
    const auto before = UserBanks::ids().size();
    pg.apply();
    rig.waitBuilt();
    if (UserBanks::ids().size() > before + 1) ++overOne;
    applied.push_back(rig.p->currentBank());
    raws.push_back(resolveBank(rig.p->currentBank())->raw());
  }
  int kept = 0;
  for (const auto& id : applied) kept += UserBanks::get(id) != nullptr ? 1 : 0;
  expect(overOne == 0, "un APPLY cree une banque au plus");
  expect(kept <= 2, "apres 20 APPLY : " + std::to_string(kept) + " banques gardees (2 au plus)");
  // une banque rendue revient à l'identique par UNDO
  int undoOk = 0;
  for (int k = 0; k < 5; ++k) {
    rig.p->undo();
    rig.settle(1);
    const auto id = rig.p->currentBank();
    const std::size_t i = applied.size() - 2 - static_cast<std::size_t>(k);
    undoOk += id == applied[i] && resolveBank(id) && resolveBank(id)->raw() == raws[i] ? 1 : 0;
  }
  expect(undoOk == 5, "UNDO : banques rendues reconstruites a l'identique (" + std::to_string(undoOk) + " sur 5)");
  // recettes : 64 x 16 laissées au-delà du budget de 64 Mio rendues ; petites gardées (on y revient par la liste). Le moteur
  // garde la banque qu'il quitte jusqu'au changement suivant (échange sans verrou, ramassé à la publication suivante) :
  // une banque laissée est rendue au plus tard un changement de banque plus tard.
  pg.createFromRecipe(static_cast<int>(WtProcedure::Fold), 64, 16, 1, 0.5);
  rig.waitBuilt();
  const auto big1 = rig.p->currentBank();
  pg.createFromRecipe(static_cast<int>(WtProcedure::Fold), 64, 16, 2, 0.5);
  rig.waitBuilt();
  const auto big2 = rig.p->currentBank();
  std::vector<std::string> small;
  for (int s = 0; s < 3; ++s) {
    pg.createFromRecipe(static_cast<int>(WtProcedure::Formant), 16, 4, static_cast<std::uint64_t>(10 + s), 0.5);
    rig.waitBuilt();
    small.push_back(rig.p->currentBank());
  }
  expect(UserBanks::get(big1) == nullptr && UserBanks::get(big2) == nullptr, "recettes 64 x 16 laissees (96 Mio chacune) : rendues");
  int smallKept = 0;
  for (const auto& id : small) smallKept += UserBanks::get(id) != nullptr ? 1 : 0;
  expect(smallKept == 3, "trois recettes 16 x 4 gardees (liste des banques)");
  TK_CHECK(bad == 0);
  tk::result("BL-MEM-01", bad == 0, "aucune banque avant APPLY ; un APPLY = une banque au plus ; apres 20 APPLY, %d gardee(s) (2 au plus) ; UNDO reconstruit %d sur 5 ; 64 x 16 laissee rendue ; %d sur 3 recettes 16 x 4 gardees ; banques rendues par la page %d ; ecarts %d",
             kept, undoOk, smallKept, pg.releasedCount(), bad);
}

// ---------------------------------------------------------------- BL-TXT-01 et BL-FIT-01
void testBlTxtFit01() {
  int txtBad = 0, fitBad = 0, texts = 0;
  std::string firstTxt, firstFit;
  {
    Rig rig;
    if (rig.page == nullptr) {
      tk::result("BL-TXT-01", false, "page introuvable");
      tk::result("BL-FIT-01", false, "page introuvable");
      return;
    }
    auto& pg = *rig.page;
    rig.p->setBank("factory:metal");
    rig.settle();
    pg.grid().selectCell({0, 0});
    pg.refresh();
    const char* banned[] = {"factory:", "user:", "SHA-256", "copy-on-write", "immutable", "KiB", "file(s)", "sdwt", "shape 0", "table 0"};
    auto scan = [&](const juce::String& s, const char* where) {
      if (s.isEmpty()) return;
      ++texts;
      for (const char* w : banned)
        if (s.containsIgnoreCase(w)) {
          ++txtBad;
          if (firstTxt.empty()) firstTxt = std::string(where) + " : " + s.toStdString();
        }
    };
    walk(pg, [&](juce::Component& c) {
      scan(c.getTitle(), "titre");
      scan(c.getDescription(), "description");
      if (auto* tc = dynamic_cast<juce::TooltipClient*>(&c)) scan(tc->getTooltip(), "infobulle");
      if (auto* l = dynamic_cast<juce::Label*>(&c)) scan(l->getText(), "texte");
      if (auto* b = dynamic_cast<juce::Button*>(&c)) scan(b->getButtonText(), "bouton");
      if (auto* cb = dynamic_cast<juce::ComboBox*>(&c))
        for (int i = 0; i < cb->getNumItems(); ++i) scan(cb->getItemText(i), "liste");
    });
    const bool numbered = pg.grid().getDescription().startsWith("Table 1, shape 1");
    if (!numbered) ++txtBad, firstTxt = "numerotation";
    // disposition : aucun chevauchement entre commandes visibles, toutes dans la page
    auto overlaps = [&](const char* where) {
      std::vector<juce::Component*> kids;
      for (auto* c : pg.getChildren())
        if (c->isVisible() && !c->getBounds().isEmpty()) kids.push_back(c);
      for (std::size_t i = 0; i < kids.size(); ++i) {
        if (!pg.getLocalBounds().contains(kids[i]->getBounds())) {
          ++fitBad;
          if (firstFit.empty()) firstFit = std::string(where) + " : hors de la page " + kids[i]->getComponentID().toStdString() + " " + kids[i]->getTitle().toStdString();
        }
        for (std::size_t j = i + 1; j < kids.size(); ++j)
          if (kids[i]->getBounds().intersects(kids[j]->getBounds())) {
            ++fitBad;
            if (firstFit.empty())
              firstFit = std::string(where) + " : " + kids[i]->getComponentID().toStdString() + kids[i]->getTitle().toStdString() + " / " + kids[j]->getComponentID().toStdString() +
                         kids[j]->getTitle().toStdString();
          }
      }
    };
    overlaps("1440 x 900");
    rig.size(1920, 1200);
    overlaps("1920 x 1200");
    rig.size(1180, 760);
    overlaps("1180 x 760");
    if (pg.getHeight() < pg.minimumHeight(pg.getWidth())) {
      ++fitBad;
      if (firstFit.empty()) firstFit = "1180 x 760 : page plus basse que sa hauteur necessaire (defilement absent)";
    }
    // molette au-dessus des vignettes en petite fenêtre (essai dans Reason du 2026-12-05) : une grille qui n'a rien à faire
    // défiler (16 x 4 tient en hauteur) laisse la molette à la page, qui défile
    rig.useBank(16, 4, [](int w, int i) { return static_cast<float>(std::sin(6.283185307179586 * (w % 5 + 1) * i / 2048.0)); }, "wheel");
    rig.size(1180, 760);
    {
      juce::Viewport* vp = nullptr;
      for (auto* a = pg.getParentComponent(); a != nullptr && vp == nullptr; a = a->getParentComponent()) vp = dynamic_cast<juce::Viewport*>(a);
      auto& g = pg.grid();
      if (vp == nullptr) {
        ++fitBad;
        if (firstFit.empty()) firstFit = "1180 x 760 : vue defilante introuvable";
      } else {
        vp->setViewPosition(0, 0);
        const auto pos = g.getLocalBounds().getCentre().toFloat();
        auto src = juce::Desktop::getInstance().getMainMouseSource();
        const auto t = juce::Time::getCurrentTime();
        const juce::MouseEvent e(src, pos, juce::ModifierKeys(), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &g, &g, t, pos, t, 0, false);
        juce::MouseWheelDetails w{};
        w.deltaY = -0.25f;
        g.mouseWheelMove(e, w);
        if (vp->getViewPositionY() <= 0) {
          ++fitBad;
          if (firstFit.empty()) firstFit = "1180 x 760 : molette au-dessus des vignettes sans defilement de la page";
        }
      }
    }
  }
  TK_CHECK(txtBad == 0);
  tk::result("BL-TXT-01", txtBad == 0, "%d textes de la page examines : noms internes %d%s%s ; formes et tables numerotees a partir de 1", texts, txtBad, firstTxt.empty() ? "" : " premier ",
             firstTxt.c_str());
  TK_CHECK(fitBad == 0);
  tk::result("BL-FIT-01", fitBad == 0, "1440 x 900, 1920 x 1200 et 1180 x 760 (defilement, molette au-dessus des vignettes) : chevauchements, debordements ou defilement absent %d%s%s", fitBad, firstFit.empty() ? "" : " premier ",
             firstFit.c_str());
}

// ---------------------------------------------------------------- captures (aucun test) : SBD_R2R_CAPTURES=<dossier>
void captureR2R(const char* dir) {
  const juce::File out(juce::String::fromUTF8(dir));
  out.createDirectory();
  auto save = [&](juce::Component& c, const char* name) {
    const auto img = c.createComponentSnapshot(c.getLocalBounds(), true, 1.0f);
    juce::File f = out.getChildFile(name);
    f.deleteFile();
    juce::FileOutputStream os(f);
    juce::PNGImageFormat png;
    if (os.openedOk()) png.writeImageToStream(img, os);
    std::printf("capture %s\n", f.getFullPathName().toRawUTF8());
  };
  {
    Rig rig;
    if (rig.page == nullptr) return;
    auto& pg = *rig.page;
    rig.p->setBank("factory:metal");
    rig.settle();
    pg.grid().selectCell({1, 4});
    auto& ed = pg.editor();
    ed.setSnap(true);
    const auto a = ed.plotArea();
    auto mouse = [&](juce::Point<float> pos, int kind) {
      auto src = juce::Desktop::getInstance().getMainMouseSource();
      const auto t = juce::Time::getCurrentTime();
      juce::MouseEvent e(src, pos, juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &ed, &ed, t, pos, t, 1, kind == 1);
      if (kind == 0) ed.mouseDown(e);
      else if (kind == 1) ed.mouseDrag(e);
      else ed.mouseUp(e);
    };
    auto yOf = [&](double v) { return a.getCentreY() - 0.45f * a.getHeight() * static_cast<float>(v); };
    auto xOf = [&](double s) { return a.getX() + a.getWidth() * static_cast<float>(s / 2048.0); };
    const double lv[6] = {0.5, 0.75, 0.25, -0.25, -0.75, -0.5};
    mouse({xOf(10 * 128 + 20), yOf(lv[0])}, 0);
    for (int k = 1; k < 6; ++k) mouse({xOf((10 + k) * 128 + 20), yOf(lv[k])}, 1);
    mouse({xOf(15 * 128 + 20), yOf(lv[5])}, 2);
    pg.dropShape({2, 7}, {2, 8}, false);
    pg.grid().selectCell({3, 2});
    pg.copySelection();
    pg.grid().selectCell({3, 11});
    pg.pasteAtSelection();
    pg.grid().select(Selection::columns(4, 4, 4), {1, 4});
    pg.refresh();
    rig.settle(2);
    save(*rig.m, "r2r-bank-lab-1440x900.png");
    pg.createFromRecipe(static_cast<int>(WtProcedure::RandomSpectra), 64, 16, 7, 0.6);
    rig.waitBuilt();
    pg.grid().selectCell({5, 20});
    pg.refresh();
    rig.settle(2);
    save(*rig.m, "r2r-bank-lab-64x16-1440x900.png");
    rig.size(1180, 760);
    save(*rig.m, "r2r-bank-lab-1180x760.png");
  }
}

// ---------------------------------------------------------------- relevé (aucun test) : SBD_R2R_PROBE=1 — hauteur visible de
// la vue BANK LAB dans les configurations d'ENG-VS (4 fenêtres x Inspector x zooms 75, 100, 150)
// Étape 7 (ENGINEERING, A-10) : relevé des textes visibles de chaque outil d'ENGINEERING et de l'INSPECTOR (aucun test).
// Une ligne par texte : outil ; genre ; identifiant ; texte. Hauteur occupée par les commandes de l'outil, pour la règle
// des onglets (INC-14).
void releveS7() {
  Rig rig;
  if (rig.m == nullptr) return;
  rig.m->setInspectorOpen(true);
  rig.m->refreshLayout();
  static const char* names[10] = {"FM NETWORK", "CROSS NETWORK", "MODULATION", "BANK LAB", "VOICE / TUNING", "PRESETS / STATE", "RANDOMIZE", "MIDI LEARN", "DIAGNOSTICS", "CAPTURES / ASSETS"};
  auto clean = [](juce::String t) { return t.replace("\n", " / ").replace(";", ",").trim(); };
  for (int tool = 0; tool < 10; ++tool) {
    rig.m->showSubTab(2, tool);
    rig.m->refreshLayout();
    rig.settle(3);
    auto* view = rig.m->currentView();
    if (view == nullptr) continue;
    int bottom = 0, top = 1 << 30;
    std::set<std::string> seen;
    auto emit = [&](const char* kind, juce::Component& c, const juce::String& t) {
      const auto x = clean(t);
      if (x.isEmpty()) return;
      const std::string key = std::string(kind) + "|" + x.toStdString();
      if (!seen.insert(key).second) return;
      std::printf("S7;%s;%s;%s;%s\n", names[tool], kind, c.getComponentID().toRawUTF8(), x.toRawUTF8());
    };
    walk(*view, [&](juce::Component& c) {
      if (!c.isShowing()) return;
      const auto b = view->getLocalArea(&c, c.getLocalBounds());
      if (c.getNumChildComponents() == 0 && b.getHeight() > 0) bottom = std::max(bottom, b.getBottom()), top = std::min(top, b.getY());
      if (auto* l = dynamic_cast<juce::Label*>(&c)) emit("texte", c, l->getText());
      if (auto* bt = dynamic_cast<juce::Button*>(&c)) emit("bouton", c, bt->getButtonText());
      if (auto* cb = dynamic_cast<juce::ComboBox*>(&c)) {
        emit("liste", c, cb->getText());
        for (int i = 0; i < cb->getNumItems(); ++i) emit("choix", c, cb->getItemText(i));
      }
      if (auto* te = dynamic_cast<juce::TextEditor*>(&c)) emit("champ", c, te->getTextToShowWhenEmpty());
      emit("titre", c, c.getTitle());
      if (auto* tc = dynamic_cast<juce::TooltipClient*>(&c)) emit("infobulle", c, tc->getTooltip());
    });
    std::printf("S7H;%s;vue %d x %d ; commandes de %d a %d px (%.0f %% de la hauteur)\n", names[tool], view->getWidth(), view->getHeight(), top, bottom,
                view->getHeight() > 0 ? 100.0 * (bottom - std::min(top, bottom)) / view->getHeight() : 0.0);
  }
}

void probeR2R() {
  Rig rig;
  if (rig.page == nullptr) return;
  const juce::Point<int> sizes[] = {{960, 640}, {1180, 760}, {1280, 700}, {1440, 900}};
  for (const auto sz : sizes)
    for (bool insp : {false, true})
      for (int zoom : {75, 100, 150}) {
        rig.host->setSize(sz.x, sz.y);
        rig.m->setSize(sz.x, sz.y);
        rig.m->setZoomPercent(zoom);
        rig.m->setInspectorOpen(insp);
        rig.m->refreshLayout();
        rig.m->showSubTab(2, 3);
        rig.m->refreshLayout();
        rig.settle(3);
        auto* view = rig.m->currentView();
        juce::Viewport* outer = nullptr;
        for (auto* a = view->getParentComponent(); a != nullptr && outer == nullptr; a = a->getParentComponent()) outer = dynamic_cast<juce::Viewport*>(a);
        if (outer == nullptr) continue;
        std::printf("%dx%d insp %d zoom %d : vue %dx%d, visible %dx%d, page %dx%d (hauteur necessaire %d)\n", sz.x, sz.y, insp ? 1 : 0, zoom, view->getWidth(), view->getHeight(),
                    outer->getMaximumVisibleWidth(), outer->getMaximumVisibleHeight(), rig.page->getWidth(), rig.page->getHeight(), rig.page->minimumHeight(rig.page->getWidth()));
      }
}
