// R2-O (O-2a) : page MATRIX du SOUND DESIGN, tableau en lecture et réseau (voir MatrixPage.h).
#include "ui/MatrixPage.h"
#include "FocusVisible.h"  // O-1k (UI-FOCUS-01)

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <vector>

#include "ui/DesignTokens.h"
#include "ui/r2/R2Network.h"

namespace sbd::ui {

namespace {

constexpr int kHeadH = 26;   // ligne du compteur
constexpr int kColH = 20;    // en-têtes de colonnes
constexpr int kRowH = 32;    // rangée d'une liaison
constexpr int kSideBySideW = 1424;  // même seuil que les pages du SOUND DESIGN (page des maquettes) : côte à côte, sinon en pile
constexpr int kNetStackH = 520;     // hauteur du réseau en pile

// quantité signée en pourcentage, vrai signe moins (règle des valeurs signées du produit, comme le menu d'O-1d)
juce::String signedPercent(float v) {
  const int pct = juce::roundToInt(v * 100.0f);
  return (pct > 0 ? juce::String("+") : (pct < 0 ? juce::String::fromUTF8("\xe2\x88\x92") : juce::String())) + juce::String(std::abs(pct)) + " %";
}

juce::String dash() { return juce::String::fromUTF8("\xe2\x80\x94"); }

}  // namespace

// O-2b : identifiants des menus des cellules
constexpr int kMenuSource = 100;    // + source
constexpr int kMenuDest = 1000;     // + indice du paramètre
constexpr int kMenuCurve = 300;     // + courbe
constexpr int kMenuVia = 400;       // + source (400 : None)
constexpr int kMenuViaPart = 480;   // + 1..4 : 25, 50, 75, 100 %
constexpr int kMenuSmooth = 600;    // + 0..4 : 0, 5, 20, 50, 200 ms
constexpr int kMoreAudio = 610, kMoreLock = 611, kMoreRemove = 612;
constexpr float kSmoothMs[5] = {0.0f, 5.0f, 20.0f, 50.0f, 200.0f};

struct MatrixPage::Impl {
  struct Row {
    ModRoute r;
    std::array<juce::String, kColumns> cells;
  };

  // ---- tableau des rangées (dessiné ; un clic choisit une rangée)
  class Table : public juce::Component {
   public:
    explicit Table(Impl& o) : o_(o) {
      setTitle("Modulation links");
      setWantsKeyboardFocus(true);
    }
    ~Table() override { closeGesture(); }
    void paint(juce::Graphics& g) override { o_.paintRows(g, getLocalBounds()); }
    // O-2b : clic sur une cellule = son réglage ; quantité = glisser horizontal dans le geste de la matrice
    void mouseDown(const juce::MouseEvent& e) override {
      grabKeyboardFocus();
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row < 0) return;
      o_.focusRow = row;
      o_.focusCol = std::max(0, col);
      if (row == static_cast<int>(o_.rows.size())) {  // « + Add link »
        o_.showMenu(row, 1);
        return;
      }
      o_.page.selectLink(o_.rows[static_cast<size_t>(row)].r.id);
      if (e.getNumberOfClicks() > 1) return;  // double-clic : saisie (mouseDoubleClick)
      switch (col) {
        case 0: o_.page.toggleOn(row); break;
        case 1: o_.showMenu(row, 1); break;
        case 2: beginGesture(row, e); break;
        case 3:
          if (e.x >= o_.cellRect(row, 3).getRight() - 18) o_.showMenu(row, 3);  // « ▾ » : liste des destinations
          else o_.page.revealRow(row);                                          // le nom : sa page (O-2d)
          break;
        case 4: o_.page.toggleMode(row); break;
        case 5: o_.showMenu(row, 5); break;
        case 6: o_.showMenu(row, 6); break;
        case 7: o_.showMenu(row, 7); break;
        default: break;
      }
      repaint();
    }
    void mouseDrag(const juce::MouseEvent& e) override {
      if (dragRow_ < 0) return;
      // même règle que l'anneau (O-1j) : le déplacement jusqu'à cet événement compte au rythme d'avant
      const double fine = dragFine_ ? tok::fineFactor : 1.0;
      const float raw = juce::jlimit(-1.0f, 1.0f, dragStartDepth_ + static_cast<float>((e.position.x - dragStart_.x) * perPx_ * fine));
      if (e.mods.isShiftDown() != dragFine_) {
        dragFine_ = e.mods.isShiftDown();
        dragStart_ = e.position;
        dragStartDepth_ = raw;
      }
      if (raw == dragDepth_) return;
      dragDepth_ = raw;
      auto r = o_.rows[static_cast<size_t>(dragRow_)].r;
      r.depth = raw;
      o_.ctx.proc.modUpdateLive(r);
      o_.rows[static_cast<size_t>(dragRow_)].r.depth = raw;  // aperçu de la rangée pendant le geste
      o_.rows[static_cast<size_t>(dragRow_)].cells[2] = signedPercent(raw);
      repaint();
    }
    void mouseUp(const juce::MouseEvent&) override { closeGesture(); }
    void mouseDoubleClick(const juce::MouseEvent& e) override {
      const auto [row, col] = o_.cellAt(e.getPosition());
      if (row >= 0 && row < static_cast<int>(o_.rows.size()) && col == 2) beginEntry(row);
    }
    bool keyPressed(const juce::KeyPress& k) override {
      const int n = static_cast<int>(o_.rows.size());
      auto& fr = o_.focusRow;
      auto& fc = o_.focusCol;
      const int code = k.getKeyCode();
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey || code == juce::KeyPress::tabKey || code == juce::KeyPress::leftKey ||
          code == juce::KeyPress::rightKey)
        sbd::ui::focusNoteKeyboard();  // O-1k (UI-FOCUS-01) : navigation au clavier dans le tableau, cadre montré
      if (code == juce::KeyPress::upKey || code == juce::KeyPress::downKey) {
        fr = juce::jlimit(0, n, fr + (code == juce::KeyPress::upKey ? -1 : 1));
        if (fr < n) o_.page.selectLink(o_.rows[static_cast<size_t>(fr)].r.id);
        repaint();
        return true;
      }
      if (code == juce::KeyPress::tabKey) {
        fc = (fc + (k.getModifiers().isShiftDown() ? 7 : 1)) % 8;
        repaint();
        return true;
      }
      if (fr < 0 || fr > n) return false;
      if (code == juce::KeyPress::returnKey) {
        if (fr == n) o_.showMenu(fr, 1);
        else if (fc == 0) o_.page.toggleOn(fr);
        else if (fc == 2) beginEntry(fr);
        else if (fc == 4) o_.page.toggleMode(fr);
        else o_.showMenu(fr, fc == 3 || fc == 5 || fc == 6 || fc == 7 ? fc : 1);
        return true;
      }
      if (fr == n) return false;
      if (code == juce::KeyPress::spaceKey) return o_.page.toggleOn(fr), true;
      if (code == juce::KeyPress::deleteKey || code == juce::KeyPress::backspaceKey) return o_.chosen(fr, 7, kMoreRemove), true;
      if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey) {  // quantité : un pas, une transaction
        auto r = o_.rows[static_cast<size_t>(fr)].r;
        const float step = static_cast<float>((k.getModifiers().isShiftDown() ? tok::fineFactor : 1.0) * 0.01);
        r.depth = juce::jlimit(-1.0f, 1.0f, r.depth + (code == juce::KeyPress::rightKey ? step : -step));
        o_.apply(r);
        return true;
      }
      return false;
    }
    void focusLost(FocusChangeType) override { repaint(); }
    void closeGesture() {
      if (dragRow_ < 0) return;
      dragRow_ = -1;
      o_.ctx.proc.modGestureEnd();  // une seule transaction si la quantité a changé
      o_.changed();
    }
    void closeEntry() {
      if (entry_ == nullptr) return;
      auto e = std::move(entry_);
      removeChildComponent(e.get());
    }

   private:
    void beginGesture(int row, const juce::MouseEvent& e) {
      const auto bar = o_.amountBar(row);
      perPx_ = 2.0 / std::max(20.0, static_cast<double>(bar.getWidth()));  // barre entière = -100 % à +100 %
      dragRow_ = row;
      dragStart_ = e.position;
      dragFine_ = e.mods.isShiftDown();
      dragStartDepth_ = dragDepth_ = o_.rows[static_cast<size_t>(row)].r.depth;
      o_.ctx.proc.modGestureBegin();
    }
    void beginEntry(int row) {
      closeEntry();
      entry_ = std::make_unique<juce::TextEditor>();
      auto* ed = entry_.get();
      addAndMakeVisible(*ed);
      ed->setBounds(o_.cellRect(row, 2).reduced(2, 4));
      ed->setFont(uiFont(tok::fontLabel));
      ed->setText(juce::String(juce::roundToInt(o_.rows[static_cast<size_t>(row)].r.depth * 100.0f)), false);
      ed->selectAll();
      const auto id = o_.rows[static_cast<size_t>(row)].r.id;
      ed->onReturnKey = [this, id] {
        const auto t = entry_ != nullptr ? entry_->getText() : juce::String();
        closeEntry();
        if (const int r = o_.rowOf(id); r >= 0) o_.page.setAmountText(r, t);
      };
      ed->onEscapeKey = [this] { closeEntry(); };
      ed->onFocusLost = [this] { closeEntry(); };
      ed->grabKeyboardFocus();
    }
    Impl& o_;
    int dragRow_ = -1;
    juce::Point<float> dragStart_;
    bool dragFine_ = false;
    float dragStartDepth_ = 0.0f, dragDepth_ = 0.0f;
    double perPx_ = 0.01;
    std::unique_ptr<juce::TextEditor> entry_;
  };

  Impl(MatrixPage& p, UiContext& c, std::function<juce::String(ParamId)> loc)
      : page(p), ctx(c), locate(std::move(loc)), tablePlate("MATRIX", tok::mod), netPlate("NETWORK", tok::mod), table(*this), counter(c), neural(p, "Modulation links, network") {
    sbd::r2::HudMount m;  // monture plate (grammaire des afficheurs : titre et source) ; textes à valider (O-2e)
    m.domain = sbd::r2::Domain::Mod;
    m.title = juce::String::fromUTF8("MODULATION  \xc2\xb7  NEURAL");  // titre existant de la vue d'ENGINEERING
    m.source = "matrix of this instance, sources on the left, controls on the right";
    m.flat = true;
    neural.setMount(m);
    viewport.setViewedComponent(&table, false);
    viewport.setScrollBarsShown(true, false);
    for (auto* c2 : std::initializer_list<juce::Component*>{&tablePlate, &netPlate, &viewport, &counter, &neural}) p.addAndMakeVisible(c2);
  }

  MatrixPage& page;
  UiContext& ctx;
  std::function<juce::String(ParamId)> locate;
  Plate tablePlate, netPlate;
  Table table;
  juce::Viewport viewport;
  ModLinksCounter counter;
  NeuralView neural;
  sbd::r2::net::MatrixLayout layout;
  ModMatrixState state;
  std::vector<Row> rows;
  std::uint64_t revision = ~std::uint64_t(0);
  std::uint32_t selected = 0, hover = 0;
  int focusKey = -1, focusDomain = -1;
  juce::Rectangle<int> header;  // en-têtes de colonnes, coordonnées de la page

  const ModRoute* find(std::uint32_t id) const {
    for (const auto& r : state.routes)
      if (r.id == id) return &r;
    return nullptr;
  }

  juce::String destinationText(ParamId id) const {
    const auto t = locate ? locate(id) : juce::String();
    return t.isNotEmpty() ? t : juce::String(paramSpec(id).name);
  }

  // ---- géométrie des cellules (coordonnées du composant des rangées)
  juce::Rectangle<int> cellRect(int row, int column) const {
    const auto c = columns({0, row * lay.rowH, table.getWidth(), lay.rowH});
    return c[static_cast<size_t>(juce::jlimit(0, 7, column))];
  }
  juce::Rectangle<int> amountBar(int row) const {
    auto b = cellRect(row, 2).reduced(4, 0);
    b.removeFromRight(50);
    return b.withSizeKeepingCentre(std::max(10, b.getWidth() - 6), 6);
  }
  std::pair<int, int> cellAt(juce::Point<int> p) const {
    const int n = static_cast<int>(rows.size());
    if (p.y < 0 || p.y >= n * lay.rowH + kRowH) return {-1, -1};
    const int row = p.y < n * lay.rowH ? p.y / lay.rowH : n;  // « + Add link » : dernière ligne, une seule hauteur
    for (int c = 0; c < 8; ++c)
      if (cellRect(row, c).contains(p)) return {row, c};
    return {row, -1};
  }
  int rowOf(std::uint32_t id) const {
    for (size_t k = 0; k < rows.size(); ++k)
      if (rows[k].r.id == id) return static_cast<int>(k);
    return -1;
  }

  // ---- transactions : chaque réglage passe par la matrice du processeur (une transaction Undo), puis la page relit
  void changed() {
    ctx.mod = ctx.proc.currentMod();
    ++ctx.modRevision;
    page.refresh();
  }
  void apply(const ModRoute& r) {
    if (ctx.proc.modUpdate(r).ok) changed();
  }
  void showMenu(int row, int column) {
    juce::Component::SafePointer<MatrixPage> safe(&page);
    page.cellMenu(row, column).showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&table), [safe, row, column](int res) {
      if (safe != nullptr && res != 0) safe->cellMenuChosen(row, column, res);
    });
  }
  void chosen(int row, int column, int res) { page.cellMenuChosen(row, column, res); }
  ModSource pendingSource = ModSource::None;  // « + Add link » : source choisie, destination à choisir
  std::function<bool(ParamId)> reveal;        // O-2d : page de la commande d'une destination
  std::uint32_t noteId = 0;                   // O-2d : rangée qui dit « not shown on a page », jusqu'à noteUntil
  juce::uint32 noteUntil = 0;
  bool noteShown() const { return noteId != 0 && juce::Time::getMillisecondCounter() < noteUntil; }
  int focusRow = 0, focusCol = 1;

  void rebuildRows() {
    rows.clear();
    for (const auto& r : state.routes) {
      Row row;
      row.r = r;
      row.cells[0] = r.enabled ? "on" : "off";
      row.cells[1] = modSourceLabel(r.source);
      row.cells[2] = signedPercent(r.depth);
      row.cells[3] = destinationText(r.dest);
      const auto sp = modSpan(r);
      row.cells[4] = sp == ModSpan::Bipolar ? juce::String("Bipolar") : (sp == ModSpan::Unipolar ? juce::String("Unipolar") : dash());
      row.cells[5] = modCurveName(r.curve);
      row.cells[6] = r.via == ModSource::None ? dash() : juce::String(modSourceLabel(r.via)) + juce::String::fromUTF8(" \xc2\xb7 ") + signedPercent(r.viaAmount).trimCharactersAtStart("+");
      rows.push_back(std::move(row));
    }
    if (selected != 0 && find(selected) == nullptr) selected = 0;  // liaison retirée ailleurs
    const Lay before = lay;
    relayoutTable(viewport.getMaximumVisibleWidth());
    if ((lay.two != before.two || lay.colH != before.colH) && page.getWidth() > 0) page.resized();  // en-têtes : autre hauteur
    // en pile, la hauteur de la page suit les rangées : remise en page du parent (même règle que PROCESS)
    if (page.getWidth() > 0 && !MatrixPage::sideBySide(page.getWidth()) && page.stackedHeight(page.getWidth()) != page.getHeight() && ctx.relayout) ctx.relayout();
    table.repaint();
  }

  void rebuildScene() {
    sbd::r2::net::MatrixData data;
    data.state = state;
    data.status = modRouteStatus(state);
    layout.sync(state);
    sbd::r2::net::ViewState v;
    v.focusKey = focusKey;
    v.focusDomain = focusDomain;
    v.focusRoute = selected;
    v.plainWords = true;  // O-2e (MX-NET-01) : mots du tableau, libellé hors des nœuds
    auto s = sbd::r2::net::matrixScene(neural.sceneArea(), data, layout, v);
    s.hoverLink = -1;
    for (size_t k = 0; k < s.links.size(); ++k)
      if (hover != 0 && s.links[k].id == hover) s.hoverLink = static_cast<int>(k);
    neural.setScene(std::move(s));
  }

  // O-2e (MX-LAY-01) : largeurs calculées sur le contenu des rangées (auparavant fixes : VIA coupait « Random Smooth ·
  // 100 % » à toutes les tailles) ; la quantité cède jusqu'à 104 px, puis, si une ligne ne suffit pas, chaque rangée passe
  // sur deux lignes : marche, source, quantité, mode, courbe, « … » en haut ; destination et via en bas
  struct Lay {
    std::array<int, 8> w{36, 122, 150, 0, 76, 58, 116, 22};
    bool two = false;
    int rowH = kRowH, colH = kColH;
  };
  Lay lay;
  Lay computeLayout(int width) const {
    Lay L;
    const auto f = cellFont();
    const auto hf = headerFont();
    const auto sw = [](const juce::Font& ft, const juce::String& t) { return juce::GlyphArrangement::getStringWidthInt(ft, t); };
    int S = std::max(96, sw(hf, "SOURCE") + 8), D = std::max({140, sw(hf, "DESTINATION") + 8, sw(f, "not shown on a page") + 28}),
        V = std::max(60, sw(hf, "VIA") + 8);
    for (const auto& row : rows) {
      S = std::max(S, sw(f, row.cells[1]) + 38);  // pastille, marges et « ▾ »
      D = std::max(D, sw(f, row.cells[3]) + 28);  // marges et « ▾ »
      V = std::max(V, sw(f, row.cells[6]) + 8);
    }
    const int M = std::max({76, sw(f, "Unipolar") + 8, sw(f, "Bipolar") + 8, sw(hf, "MODE") + 8});
    constexpr int kOn = 36, kCurve = 58, kMore = 22, kAmt = 150, kAmtMin = 104;
    const int fixed = kOn + M + kCurve + kMore;
    const int A = width - fixed - S - D - V;
    if (A >= kAmtMin) {  // une ligne : la destination prend le reste
      L.w = {kOn, S, std::min(A, kAmt), 0, M, kCurve, V, kMore};
      L.w[3] = width - (kOn + S + L.w[2] + M + kCurve + V + kMore);
      return L;
    }
    L.two = true;
    L.rowH = 52;
    L.colH = 34;
    L.w = {kOn, S, std::max(kAmtMin, width - fixed - S), 0, M, kCurve, V, kMore};
    L.w[3] = std::max(60, width - kOn - V);
    return L;
  }
  int rowsHeight() const { return static_cast<int>(rows.size()) * lay.rowH + kRowH; }  // rangées et « + Add link »
  void relayoutTable(int width) {
    lay = computeLayout(width);
    table.setSize(std::max(1, width), rowsHeight());
  }

  std::array<juce::Rectangle<int>, 8> columns(juce::Rectangle<int> row) const {
    std::array<juce::Rectangle<int>, 8> c;
    if (!lay.two) {
      for (size_t k = 0; k < c.size(); ++k) c[k] = row.removeFromLeft(lay.w[k]);
      return c;
    }
    auto top = row.removeFromTop(row.getHeight() / 2);
    for (size_t k : {size_t(0), size_t(1), size_t(2), size_t(4), size_t(5), size_t(7)}) c[k] = top.removeFromLeft(lay.w[k]);
    row.removeFromLeft(lay.w[0]);
    c[6] = row.removeFromRight(lay.w[6]);
    c[3] = row;
    return c;
  }

  static juce::Font cellFont() { return uiFont(tok::fontLabel); }
  static juce::Font headerFont() { return uiFont(tok::fontMicro + 0.5f, true); }
  static constexpr const char* kHeaderNames[8] = {"ON", "SOURCE", "AMOUNT", "DESTINATION", "MODE", "CURVE", "VIA", ""};
  juce::String addLinkText() const {
    return pendingSource == ModSource::None ? juce::String("+  Add link")
                                            : juce::String("+  ") + modSourceLabel(pendingSource) + juce::String::fromUTF8(" \xe2\x86\x92 \xe2\x80\xa6");
  }

  void paintHeader(juce::Graphics& g) const {
    if (header.isEmpty()) return;
    const auto c = columns(header);
    g.setFont(headerFont());
    g.setColour(tok::textMute);
    for (size_t k = 0; k < c.size(); ++k) g.drawText(kHeaderNames[k], c[k].reduced(4, 0), juce::Justification::centredLeft, false);
    g.setColour(tok::panelEdge);
    g.fillRect(header.getX(), header.getBottom() - 1, header.getWidth(), 1);
  }

  void paintRows(juce::Graphics& g, juce::Rectangle<int> area) const {
    for (size_t i = 0; i < rows.size(); ++i) {
      const auto& row = rows[i];
      const auto& r = row.r;
      const juce::Rectangle<int> rr(area.getX(), static_cast<int>(i) * lay.rowH, area.getWidth(), lay.rowH);
      if (r.id == selected) {
        g.setColour(tok::mod.withAlpha(0.13f));
        g.fillRect(rr);
        g.setColour(tok::mod);
        g.fillRect(rr.withWidth(3));
      } else if (focusKey > 0 && static_cast<int>(r.source) == focusKey) {  // O-2c : source choisie dans le réseau
        g.setColour(tok::mod.withAlpha(0.07f));
        g.fillRect(rr);
        g.setColour(tok::mod.withAlpha(0.6f));
        g.fillRect(rr.withWidth(2));
      }
      const auto c = columns(rr);
      const auto col = modSourceColour(r.source);
      {  // marche : interrupteur
        auto b = c[0].withSizeKeepingCentre(22, 12).toFloat();
        g.setColour(r.enabled ? tok::mod.withAlpha(0.35f) : tok::track);
        g.fillRoundedRectangle(b, 6.0f);
        g.setColour(r.enabled ? tok::text : tok::textMute);
        g.fillEllipse((r.enabled ? b.removeFromRight(12.0f) : b.removeFromLeft(12.0f)).reduced(2.0f));
      }
      g.setFont(cellFont());
      {  // source : pastille de la famille, nom
        auto b = c[1].reduced(4, 0);
        g.setColour(col);
        g.fillEllipse(b.removeFromLeft(9).withSizeKeepingCentre(9, 9).toFloat());
        b.removeFromLeft(7);
        g.setColour(tok::textMute);  // « ▾ » : liste des sources (O-2b)
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(14), juce::Justification::centred, false);
        g.setColour(tok::text);
        g.drawText(row.cells[1], b, juce::Justification::centredLeft, true);
      }
      {  // quantité : barre centrée sur zéro et valeur signée
        auto b = c[2].reduced(4, 0);
        const auto val = b.removeFromRight(50);
        const auto bar = b.withSizeKeepingCentre(std::max(10, b.getWidth() - 6), 6).toFloat();
        g.setColour(tok::track);
        g.fillRoundedRectangle(bar, 3.0f);
        const float mid = bar.getCentreX(), w = bar.getWidth() * 0.5f * juce::jlimit(-1.0f, 1.0f, r.depth);
        g.setColour(col);
        g.fillRoundedRectangle(juce::Rectangle<float>(std::min(mid, mid + w), bar.getY(), std::abs(w), bar.getHeight()), 3.0f);
        g.setColour(tok::textMute);
        g.fillRect(juce::Rectangle<float>(mid - 0.5f, bar.getY() - 3.0f, 1.0f, bar.getHeight() + 6.0f));
        g.setColour(tok::text);
        g.drawText(row.cells[2], val, juce::Justification::centredRight, true);
      }
      {  // destination : nom (O-2d : clic = sa page), « ▾ » à droite = liste des destinations (O-2b)
        auto b = c[3].reduced(8, 0);
        g.setColour(tok::textMute);
        g.drawText(juce::String::fromUTF8("\xe2\x96\xbe"), b.removeFromRight(12), juce::Justification::centred, false);
        const bool note = noteShown() && r.id == noteId;  // O-2d : aucune commande visible ne la montre
        g.setColour(note ? tok::warn : tok::text);
        g.drawText(note ? juce::String("not shown on a page") : row.cells[3], b, juce::Justification::centredLeft, true);
      }
      g.setColour(tok::textDim);
      g.drawText(row.cells[4], c[4].reduced(4, 0), juce::Justification::centredLeft, true);
      {  // courbe : vignette de la courbe du moteur
        const auto b = c[5].withSizeKeepingCentre(44, 22);
        g.setColour(tok::glass);
        g.fillRoundedRectangle(b.toFloat(), 2.0f);
        g.setColour(tok::glassEdge);
        g.drawRoundedRectangle(b.toFloat().reduced(0.5f), 2.0f, 1.0f);
        const auto in = b.toFloat().reduced(4.0f, 3.0f);
        juce::Path p;
        for (int k = 0; k <= 32; ++k) {
          const float x = static_cast<float>(k) / 32.0f;
          const float y = modCurveValue(r.curve, r.numPoints, r.px.data(), r.py.data(), x);
          const juce::Point<float> pt(in.getX() + x * in.getWidth(), in.getBottom() - juce::jlimit(0.0f, 1.0f, y) * in.getHeight());
          if (k == 0) p.startNewSubPath(pt);
          else p.lineTo(pt);
        }
        g.setColour(col);
        g.strokePath(p, juce::PathStrokeType(1.3f));
      }
      g.setColour(r.via == ModSource::None ? tok::textMute : tok::textDim);
      g.drawText(row.cells[6], c[6].reduced(4, 0), juce::Justification::centredLeft, true);
      g.setColour(tok::textMute);
      g.setFont(uiFont(tok::fontTitle, true));
      g.drawText(juce::String::fromUTF8("\xe2\x80\xa6"), c[7], juce::Justification::centred, false);  // réglages sous « … » (O-2b)
      g.setColour(tok::panelEdge.withAlpha(0.6f));
      g.fillRect(rr.getX(), rr.getBottom() - 1, rr.getWidth(), 1);
    }
    // O-2b : « + Add link » (source, puis destination ; ajout à 25 %, comme le dépôt d'O-1)
    const juce::Rectangle<int> add(area.getX(), static_cast<int>(rows.size()) * lay.rowH, area.getWidth(), kRowH);
    g.setFont(uiFont(tok::fontLabel, true));
    g.setColour(tok::mod);
    g.drawText(addLinkText(), add.withTrimmedLeft(10), juce::Justification::centredLeft, true);
    // cellule courante du clavier (focus)
    if (sbd::ui::focusShown(table, true) && focusRow >= 0 && focusRow <= static_cast<int>(rows.size())) {
      g.setColour(tok::focus);
      const auto f = focusRow == static_cast<int>(rows.size()) ? add : cellRect(focusRow, focusCol);
      g.drawRect(f.reduced(1), 1);
    }
  }
};

MatrixPage::MatrixPage(UiContext& ctx, std::function<juce::String(ParamId)> locate) : ctx_(ctx) {
  d_ = std::make_unique<Impl>(*this, ctx, std::move(locate));
  setTitle("MATRIX");
}

MatrixPage::~MatrixPage() = default;

bool MatrixPage::sideBySide(int width) { return width >= kSideBySideW; }

int MatrixPage::stackedHeight(int width) const {
  const auto L = d_->computeLayout(width - 2 * tok::pad);  // largeur du tableau en pile : contenu de la plaque
  const int rowsH = static_cast<int>(d_->rows.size()) * L.rowH + kRowH;  // rangées et « + Add link »
  return tok::pad * 2 + tok::sectionHead + kHeadH + L.colH + rowsH + 10 + kNetStackH;
}

void MatrixPage::refresh() {
  auto& o = *d_;
  o.counter.refresh();
  if (o.noteId != 0 && !o.noteShown()) {  // O-2d : fin de la note de rangée
    o.noteId = 0;
    o.table.repaint();
  }
  if (ctx_.modRevision == o.revision) return;
  o.revision = ctx_.modRevision;
  o.state = ctx_.mod;
  o.rebuildRows();
  o.rebuildScene();
}

void MatrixPage::resized() {
  auto& o = *d_;
  auto r = getLocalBounds();
  juce::Rectangle<int> left, right;
  const bool side = sideBySide(r.getWidth());
  if (side) {
    left = r.removeFromLeft(juce::roundToInt(static_cast<float>(r.getWidth()) * 0.59f));
    r.removeFromLeft(10);
    right = r;
  } else {  // en pile : le tableau entier (sans défilement interne), puis le réseau
    o.lay = o.computeLayout(r.getWidth() - 2 * tok::pad);
    left = r.removeFromTop(tok::pad * 2 + tok::sectionHead + kHeadH + o.lay.colH + o.rowsHeight());
    r.removeFromTop(10);
    right = r.withHeight(std::min(r.getHeight(), kNetStackH));
  }
  o.tablePlate.setBounds(left);
  o.netPlate.setBounds(right);
  auto tc = o.tablePlate.content() + left.getPosition();
  auto top = tc.removeFromTop(kHeadH);
  o.counter.setBounds(top.removeFromRight(160));
  if (side) {  // côte à côte : défilement interne ; la barre verticale est réservée si les rangées ne tiennent pas
    o.lay = o.computeLayout(tc.getWidth());
    if (o.rowsHeight() > tc.getHeight() - o.lay.colH) o.lay = o.computeLayout(tc.getWidth() - o.viewport.getScrollBarThickness());
  }
  o.header = tc.removeFromTop(o.lay.colH);
  o.viewport.setBounds(tc);
  o.relayoutTable(o.viewport.getMaximumVisibleWidth());
  o.neural.setBounds(o.netPlate.content() + right.getPosition());
  o.rebuildScene();
  repaint();
}

void MatrixPage::paintOverChildren(juce::Graphics& g) { d_->paintHeader(g); }

int MatrixPage::rowCount() const { return static_cast<int>(d_->rows.size()); }

std::uint32_t MatrixPage::rowId(int row) const { return row >= 0 && row < rowCount() ? d_->rows[static_cast<size_t>(row)].r.id : 0; }

juce::String MatrixPage::cell(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return {};
  return d_->rows[static_cast<size_t>(row)].cells[static_cast<size_t>(column)];
}

bool MatrixPage::cellFits(int row, int column) const {
  if (row < 0 || row >= rowCount() || column < 0 || column >= kColumns) return false;
  if (column == 0 || column == 5) return true;  // interrupteur et vignette : aucun texte dessiné
  const auto c = d_->columns({0, 0, d_->table.getWidth(), d_->lay.rowH});
  int room = c[static_cast<size_t>(column)].getWidth() - (column == 3 ? 16 + 12 : 8);  // destination : marges et « ▾ »
  if (column == 1) room -= 16 + 14;  // pastille de la source et « ▾ »
  if (column == 2) room = 50;   // valeur à droite de la barre
  const auto f = Impl::cellFont();
  return juce::GlyphArrangement::getStringWidthInt(f, cell(row, column)) <= room;
}

bool MatrixPage::headerFits(int column) const {
  if (column < 0 || column >= 8 || d_->header.isEmpty()) return false;
  const auto c = d_->columns(d_->header);
  return juce::GlyphArrangement::getStringWidthInt(Impl::headerFont(), Impl::kHeaderNames[column]) <= c[static_cast<size_t>(column)].getWidth() - 8;
}

bool MatrixPage::addLinkFits() const {
  return juce::GlyphArrangement::getStringWidthInt(uiFont(tok::fontLabel, true), d_->addLinkText()) <= d_->table.getWidth() - 10;
}

juce::Rectangle<int> MatrixPage::rowBounds(int row) const {
  if (row < 0 || row >= rowCount()) return {};
  return getLocalArea(&d_->table, juce::Rectangle<int>(0, row * d_->lay.rowH, d_->table.getWidth(), d_->lay.rowH));
}

juce::Rectangle<int> MatrixPage::tableBounds() const { return d_->tablePlate.content() + d_->tablePlate.getPosition(); }

juce::Rectangle<int> MatrixPage::networkBounds() const { return d_->neural.getBounds(); }

std::uint32_t MatrixPage::selectedLink() const { return d_->selected; }

void MatrixPage::selectLink(std::uint32_t id) {
  auto& o = *d_;
  if (id != 0 && o.find(id) == nullptr) return;
  o.selected = id;
  o.focusKey = -1;
  o.focusDomain = -1;
  if (const int row = o.rowOf(id); row >= 0) {  // O-2c : la rangée choisie est amenée dans la vue
    o.focusRow = row;
    const int y0 = row * o.lay.rowH, y1 = y0 + o.lay.rowH, top = o.viewport.getViewPositionY(), h = o.viewport.getMaximumVisibleHeight();
    if (y0 < top) o.viewport.setViewPosition(0, y0);
    else if (y1 > top + h) o.viewport.setViewPosition(0, y1 - h);
  }
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::setReveal(std::function<bool(ParamId)> reveal) { d_->reveal = std::move(reveal); }

bool MatrixPage::revealRow(int row) {
  auto& o = *d_;
  if (row < 0 || row >= rowCount()) return false;
  const auto& r = o.rows[static_cast<size_t>(row)].r;
  if (o.reveal && o.reveal(r.dest)) return true;
  o.noteId = r.id;  // rien ne bouge ; la rangée le dit pendant 3 s
  o.noteUntil = juce::Time::getMillisecondCounter() + 3000;
  o.table.repaint();
  return false;
}

juce::String MatrixPage::rowNote(int row) const {
  if (row < 0 || row >= rowCount() || !d_->noteShown() || d_->rows[static_cast<size_t>(row)].r.id != d_->noteId) return {};
  return "not shown on a page";
}

bool MatrixPage::rowMarked(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  return d_->focusKey > 0 && static_cast<int>(d_->rows[static_cast<size_t>(row)].r.source) == d_->focusKey;
}

bool MatrixPage::rowVisible(int row) const {
  if (row < 0 || row >= rowCount()) return false;
  const int y0 = row * d_->lay.rowH, top = d_->viewport.getViewPositionY();
  return y0 >= top && y0 + d_->lay.rowH <= top + d_->viewport.getMaximumVisibleHeight();
}

NeuralView& MatrixPage::network() { return d_->neural; }

// ---- réglages (O-2b, MX-EDIT-01)
juce::PopupMenu MatrixPage::cellMenu(int row, int column) {
  auto& o = *d_;
  juce::PopupMenu m;
  const bool add = row == rowCount();
  if (row < 0 || row > rowCount()) return m;
  const ModRoute* r = add ? nullptr : &o.rows[static_cast<size_t>(row)].r;
  const auto sourcesMenu = [](int base, ModSource current, bool none) {
    juce::PopupMenu sm;
    if (none) sm.addItem(base, "None", true, current == ModSource::None);
    static const struct {
      const char* family;
      ModSource first, last;
    } fam[] = {{"MIDI", ModSource::Velocity, ModSource::Sustain},       {"ENV", ModSource::EnvAmp, ModSource::EnvAux2},
               {"LFO", ModSource::Lfo1, ModSource::Lfo4},               {"RANDOM / CHAOS", ModSource::RandomHold, ModSource::Chaos},
               {"MACRO", ModSource::Macro1, ModSource::Macro4},         {"FOLLOWER", ModSource::Follower1, ModSource::Follower3},
               {"Y2", ModSource::Y2Wt1, ModSource::Y2Gl2}};
    for (const auto& f : fam) {
      sm.addSectionHeader(f.family);
      for (int s = static_cast<int>(f.first); s <= static_cast<int>(f.last); ++s)
        sm.addItem(base + s, modSourceLabel(static_cast<ModSource>(s)), true, current == static_cast<ModSource>(s));
    }
    return sm;
  };
  switch (column) {
    case 1:
      if (add && o.pendingSource != ModSource::None) return cellMenu(row, 3);  // source déjà choisie : la destination
      return sourcesMenu(kMenuSource, r != nullptr ? r->source : ModSource::None, false);
    case 3: {  // destinations modulables, rangées par page (commande dans le SOUND DESIGN), puis les autres
      std::map<juce::String, juce::PopupMenu> pages;
      std::vector<juce::String> order;
      for (int i = 0; i < kNumParams; ++i) {
        const auto id = static_cast<ParamId>(i);
        if (!paramModulatable(id)) continue;
        const auto where = o.locate ? o.locate(id) : juce::String();
        const auto page = where.isNotEmpty() ? where.upToFirstOccurrenceOf(juce::String::fromUTF8(" \xe2\x80\xba "), false, false) : juce::String("OTHER");
        if (pages.find(page) == pages.end()) order.push_back(page);
        pages[page].addItem(kMenuDest + i, paramSpec(id).name, true, r != nullptr && r->dest == id);
      }
      for (const auto& pg : order) m.addSubMenu(pg, pages[pg]);
      return m;
    }
    case 5:
      if (r == nullptr) return m;
      for (int c = 0; c < static_cast<int>(ModCurve::Count); ++c) m.addItem(kMenuCurve + c, modCurveName(static_cast<ModCurve>(c)), true, r->curve == static_cast<ModCurve>(c));
      return m;
    case 6:
      if (r == nullptr) return m;
      m = sourcesMenu(kMenuVia, r->via, true);
      m.addSeparator();
      for (int k = 1; k <= 4; ++k) m.addItem(kMenuViaPart + k, juce::String(k * 25) + " %", r->via != ModSource::None, std::abs(r->viaAmount - static_cast<float>(k) * 0.25f) < 1e-4f);
      return m;
    case 7:
      if (r == nullptr) return m;
      {
        juce::PopupMenu sm;
        for (int k = 0; k < 5; ++k) sm.addItem(kMenuSmooth + k, juce::String(juce::roundToInt(kSmoothMs[k])) + " ms", true, std::abs(r->smoothMs - kSmoothMs[k]) < 1e-3f);
        m.addSubMenu("Smooth", sm);
      }
      m.addItem(kMoreAudio, "Audio rate", true, r->rate == ModRate::Audio);
      m.addItem(kMoreLock, "Lock (Randomize)", true, r->locked);
      m.addSeparator();
      m.addItem(kMoreRemove, "Remove");
      return m;
    default: return m;
  }
}

void MatrixPage::cellMenuChosen(int row, int column, int res) {
  auto& o = *d_;
  if (res == 0 || row < 0 || row > rowCount()) return;
  if (row == rowCount()) {  // « + Add link »
    if (res >= kMenuSource && res < kMenuSource + kNumModSources && o.pendingSource == ModSource::None) {
      o.pendingSource = static_cast<ModSource>(res - kMenuSource);
      o.table.repaint();
      if (isShowing()) o.showMenu(row, 3);  // à la souris : la liste des destinations suit
      return;
    }
    if (res >= kMenuDest && res < kMenuDest + kNumParams && o.pendingSource != ModSource::None) {
      ModRoute r;
      r.source = o.pendingSource;
      r.dest = static_cast<ParamId>(res - kMenuDest);
      r.depth = 0.25f;  // décision du propriétaire pour O-1 : 25 % au dépôt
      o.pendingSource = ModSource::None;
      if (const auto id = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest); id != 0) {  // O-1k (MO-DUP-01)
        selectLink(id);  // l'existante est reprise
        o.table.repaint();
        return;
      }
      const auto tx = ctx_.proc.modAdd(r);
      if (tx.ok) {
        o.changed();
        selectLink(tx.id);
      } else {
        o.table.repaint();
      }
    }
    return;
  }
  auto r = o.rows[static_cast<size_t>(row)].r;
  if (column == 7 && res == kMoreRemove) {
    if (ctx_.proc.modRemove(r.id).ok) o.changed();
    return;
  }
  if (res >= kMenuSource && res < kMenuSource + kNumModSources) {  // le mode de la liaison est gardé
    const bool bip = modSpan(r) == ModSpan::Bipolar;
    r.source = static_cast<ModSource>(res - kMenuSource);
    r = modWithSpan(r, bip);
  } else if (res >= kMenuDest && res < kMenuDest + kNumParams) {
    r.dest = static_cast<ParamId>(res - kMenuDest);
  } else if (res >= kMenuCurve && res < kMenuCurve + static_cast<int>(ModCurve::Count)) {
    r.curve = static_cast<ModCurve>(res - kMenuCurve);
  } else if (res >= kMenuVia && res < kMenuVia + kNumModSources) {
    r.via = static_cast<ModSource>(res - kMenuVia);
  } else if (res > kMenuViaPart && res <= kMenuViaPart + 4) {
    r.viaAmount = static_cast<float>(res - kMenuViaPart) * 0.25f;
  } else if (res >= kMenuSmooth && res < kMenuSmooth + 5) {
    r.smoothMs = kSmoothMs[res - kMenuSmooth];
  } else if (res == kMoreAudio) {
    r.rate = r.rate == ModRate::Audio ? ModRate::Control : ModRate::Audio;
  } else if (res == kMoreLock) {
    r.locked = !r.locked;
  } else {
    return;
  }
  // Q-2 (MO-DUP-02) : vers un couple source -> destination déjà relié, pas de doublon ; l'existante est reprise
  if (const auto& was = o.rows[static_cast<size_t>(row)].r; r.source != was.source || r.dest != was.dest) {
    const auto other = modLinkedId(ctx_.proc.currentMod(), r.source, r.dest);
    if (other != 0 && other != was.id) {
      selectLink(other);
      o.table.repaint();
      return;
    }
  }
  if (!(r == o.rows[static_cast<size_t>(row)].r)) o.apply(r);  // un choix déjà en place : aucune transaction
}

void MatrixPage::toggleOn(int row) {
  if (row < 0 || row >= rowCount()) return;
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.enabled = !r.enabled;
  d_->apply(r);
}

void MatrixPage::toggleMode(int row) {
  if (row < 0 || row >= rowCount()) return;
  const auto& r = d_->rows[static_cast<size_t>(row)].r;
  d_->apply(modWithSpan(r, modSpan(r) != ModSpan::Bipolar));
}

void MatrixPage::setAmountText(int row, const juce::String& text) {
  if (row < 0 || row >= rowCount()) return;
  const auto t = text.retainCharacters("0123456789.,-+").replaceCharacter(',', '.') + (text.containsChar(juce::juce_wchar(0x2212)) ? "" : "");
  if (t.isEmpty()) return;
  double v = t.getDoubleValue();
  if (text.containsChar(juce::juce_wchar(0x2212))) v = -std::abs(v);  // vrai signe moins accepté
  auto r = d_->rows[static_cast<size_t>(row)].r;
  r.depth = juce::jlimit(-1.0f, 1.0f, static_cast<float>(v / 100.0));
  if (r.depth != d_->rows[static_cast<size_t>(row)].r.depth) d_->apply(r);
}

juce::Component& MatrixPage::tableComponent() { return d_->table; }
juce::Rectangle<int> MatrixPage::headerBounds() const { return d_->header; }

bool MatrixPage::helpAt(juce::Point<int> local, help::Lang, help::Spot& out) const {
  using help::Gest;
  static const char* refs[8] = {"ui.mx.on", "ui.mx.source", "ui.mx.amount", "ui.mx.dest", "ui.mx.mode", "ui.mx.curve", "ui.mx.via", "ui.mx.more"};
  static const Gest gests[8] = {Gest::MxOn, Gest::MxList, Gest::MxAmount, Gest::MxDest, Gest::MxMode, Gest::MxList, Gest::MxList, Gest::MxList};
  if (d_->header.contains(local)) {
    out.ref = "ui.mx.table";
    out.gest = Gest::MxHeaders;
    return true;
  }
  const auto& t = d_->table;
  if (!t.isVisible()) return false;
  const auto p = t.getLocalPoint(this, local);
  if (!t.getLocalBounds().contains(p)) return false;
  const auto [row, col] = d_->cellAt(p);
  if (row < 0) return false;
  if (row == rowCount()) {  // dernière ligne : « + Add link »
    out.ref = "ui.mx.add";
    out.gest = Gest::MxAdd;
    out.caption = "+ Add link";
    return true;
  }
  if (col < 0 || col > 7) return false;
  out.ref = refs[col];
  out.gest = gests[col];
  out.caption = col == 7 ? juce::String::fromUTF8("\xe2\x80\xa6") : juce::String(Impl::kHeaderNames[col]);
  return true;
}

juce::Rectangle<int> MatrixPage::cellBounds(int row, int column) const { return d_->cellRect(row, column); }

int MatrixPage::focusRow() const { return d_->focusRow; }

int MatrixPage::focusColumn() const { return d_->focusCol; }

// ---- hôte de la vue NEURAL (mêmes règles que l'outil MODULATION d'ENGINEERING)
void MatrixPage::hostFocusNode(int key) {
  auto& o = *d_;
  if (key >= 20000) {
    o.focusDomain = key - 20000;
    o.focusKey = -1;
  } else {
    o.focusKey = key;
    o.focusDomain = -1;
  }
  o.selected = 0;
  o.table.repaint();  // O-2c : rangées de la source marquées
  o.rebuildScene();
}

void MatrixPage::hostSelectLink(int linkIndex, bool keepNode) {
  juce::ignoreUnused(keepNode);
  const auto& sc = d_->neural.scene();
  if (linkIndex < 0 || linkIndex >= static_cast<int>(sc.links.size())) return;
  const auto& l = sc.links[static_cast<size_t>(linkIndex)];
  if (l.id == 0 || l.bundle > 1) {  // faisceau : sa source au focus (dépliage, NN-13)
    hostFocusNode(sc.nodes[static_cast<size_t>(l.from)].key);
    return;
  }
  selectLink(l.id);
}

void MatrixPage::hostClearLink() { selectLink(0); }

void MatrixPage::hostClearSelection() {
  auto& o = *d_;
  o.selected = 0;
  o.focusKey = -1;
  o.focusDomain = -1;
  o.table.repaint();
  o.rebuildScene();
}

void MatrixPage::hostSetHover(int linkIndex) {
  auto& o = *d_;
  const auto& sc = o.neural.scene();
  const std::uint32_t id = linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) ? sc.links[static_cast<size_t>(linkIndex)].id : 0;
  if (id == o.hover) return;
  o.hover = id;
  auto s = sc;
  s.hoverLink = id != 0 ? linkIndex : -1;
  o.neural.setScene(std::move(s));
}

bool MatrixPage::hostLinkPresent(int linkIndex) const {
  const auto& sc = d_->neural.scene();
  return linkIndex >= 0 && linkIndex < static_cast<int>(sc.links.size()) && sc.links[static_cast<size_t>(linkIndex)].id != 0;
}

void MatrixPage::hostActivate(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  selectLink(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);
}

void MatrixPage::hostRemove(int linkIndex) {
  if (!hostLinkPresent(linkIndex)) return;
  ctx_.proc.modRemove(d_->neural.scene().links[static_cast<size_t>(linkIndex)].id);  // transaction de la matrice (Undo)
  selectLink(0);
}

}  // namespace sbd::ui
