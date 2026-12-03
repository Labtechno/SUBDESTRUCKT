// R2-O (O-2a) : page MATRIX du SOUND DESIGN, tableau en lecture et réseau (voir MatrixPage.h).
#include "ui/MatrixPage.h"

#include <algorithm>
#include <array>
#include <cmath>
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

// largeurs des colonnes pour une largeur de tableau (la destination prend le reste)
std::array<int, 8> columnWidths(int width) {
  std::array<int, 8> w{36, 128, 168, 0, 76, 58, 128, 22};
  int fixed = 0;
  for (size_t k = 0; k < w.size(); ++k) fixed += w[k];
  int dest = width - fixed;
  if (dest < 160) {  // tableau étroit : source, quantité et via cèdent d'abord
    const int lack = 160 - dest;
    const int take = std::min(lack, 24 + 40 + 40);
    w[1] -= std::min(24, take);
    w[2] -= std::min(40, std::max(0, take - 24));
    w[6] -= std::min(40, std::max(0, take - 64));
    fixed = 0;
    for (size_t k = 0; k < w.size(); ++k) fixed += w[k];
    dest = std::max(120, width - fixed);
  }
  w[3] = dest;
  return w;
}

}  // namespace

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
      setWantsKeyboardFocus(false);
    }
    void paint(juce::Graphics& g) override { o_.paintRows(g, getLocalBounds()); }
    void mouseDown(const juce::MouseEvent& e) override {
      const int k = e.y / kRowH;
      if (k >= 0 && k < static_cast<int>(o_.rows.size())) o_.page.selectLink(o_.rows[static_cast<size_t>(k)].r.id);
    }

   private:
    Impl& o_;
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
    table.setSize(std::max(1, viewport.getMaximumVisibleWidth()), std::max(1, static_cast<int>(rows.size()) * kRowH));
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
    auto s = sbd::r2::net::matrixScene(neural.sceneArea(), data, layout, v);
    s.hoverLink = -1;
    for (size_t k = 0; k < s.links.size(); ++k)
      if (hover != 0 && s.links[k].id == hover) s.hoverLink = static_cast<int>(k);
    neural.setScene(std::move(s));
  }

  std::array<juce::Rectangle<int>, 8> columns(juce::Rectangle<int> row) const {
    const auto w = columnWidths(row.getWidth());
    std::array<juce::Rectangle<int>, 8> c;
    for (size_t k = 0; k < c.size(); ++k) c[k] = row.removeFromLeft(w[k]);
    return c;
  }

  static juce::Font cellFont() { return uiFont(tok::fontLabel); }

  void paintHeader(juce::Graphics& g) const {
    if (header.isEmpty()) return;
    const auto c = columns(header);
    static const char* names[8] = {"ON", "SOURCE", "AMOUNT", "DESTINATION", "MODE", "CURVE", "VIA", ""};
    g.setFont(uiFont(tok::fontMicro + 0.5f, true));
    g.setColour(tok::textMute);
    for (size_t k = 0; k < c.size(); ++k) g.drawText(names[k], c[k].reduced(4, 0), juce::Justification::centredLeft, false);
    g.setColour(tok::panelEdge);
    g.fillRect(header.getX(), header.getBottom() - 1, header.getWidth(), 1);
  }

  void paintRows(juce::Graphics& g, juce::Rectangle<int> area) const {
    for (size_t i = 0; i < rows.size(); ++i) {
      const auto& row = rows[i];
      const auto& r = row.r;
      const juce::Rectangle<int> rr(area.getX(), static_cast<int>(i) * kRowH, area.getWidth(), kRowH);
      if (r.id == selected) {
        g.setColour(tok::mod.withAlpha(0.13f));
        g.fillRect(rr);
        g.setColour(tok::mod);
        g.fillRect(rr.withWidth(3));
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
      g.setColour(tok::text);
      g.drawText(row.cells[3], c[3].reduced(8, 0), juce::Justification::centredLeft, true);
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
  }
};

MatrixPage::MatrixPage(UiContext& ctx, std::function<juce::String(ParamId)> locate) : ctx_(ctx) {
  d_ = std::make_unique<Impl>(*this, ctx, std::move(locate));
  setTitle("MATRIX");
}

MatrixPage::~MatrixPage() = default;

bool MatrixPage::sideBySide(int width) { return width >= kSideBySideW; }

int MatrixPage::stackedHeight(int width) const {
  juce::ignoreUnused(width);
  const int rowsH = std::max(1, static_cast<int>(d_->rows.size())) * kRowH;
  return tok::pad * 2 + tok::sectionHead + kHeadH + kColH + rowsH + 10 + kNetStackH;
}

void MatrixPage::refresh() {
  auto& o = *d_;
  o.counter.refresh();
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
  if (sideBySide(r.getWidth())) {
    left = r.removeFromLeft(juce::roundToInt(static_cast<float>(r.getWidth()) * 0.57f));
    r.removeFromLeft(10);
    right = r;
  } else {  // en pile : le tableau entier (sans défilement interne), puis le réseau
    const int rowsH = std::max(1, static_cast<int>(o.rows.size())) * kRowH;
    left = r.removeFromTop(tok::pad * 2 + tok::sectionHead + kHeadH + kColH + rowsH);
    r.removeFromTop(10);
    right = r.withHeight(std::min(r.getHeight(), kNetStackH));
  }
  o.tablePlate.setBounds(left);
  o.netPlate.setBounds(right);
  auto tc = o.tablePlate.content() + left.getPosition();
  auto top = tc.removeFromTop(kHeadH);
  o.counter.setBounds(top.removeFromRight(160));
  o.header = tc.removeFromTop(kColH);
  o.viewport.setBounds(tc);
  o.table.setSize(std::max(1, o.viewport.getMaximumVisibleWidth()), std::max(1, static_cast<int>(o.rows.size()) * kRowH));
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
  const auto c = d_->columns({0, 0, d_->table.getWidth(), kRowH});
  int room = c[static_cast<size_t>(column)].getWidth() - (column == 3 ? 16 : 8);
  if (column == 1) room -= 16;  // pastille de la source
  if (column == 2) room = 50;   // valeur à droite de la barre
  const auto f = Impl::cellFont();
  return juce::GlyphArrangement::getStringWidthInt(f, cell(row, column)) <= room;
}

juce::Rectangle<int> MatrixPage::rowBounds(int row) const {
  if (row < 0 || row >= rowCount()) return {};
  return getLocalArea(&d_->table, juce::Rectangle<int>(0, row * kRowH, d_->table.getWidth(), kRowH));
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
  o.table.repaint();
  o.rebuildScene();
}

NeuralView& MatrixPage::network() { return d_->neural; }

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
  o.table.repaint();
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
