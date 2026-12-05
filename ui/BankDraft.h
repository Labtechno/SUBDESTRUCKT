// SUBDESTRUCKT — R2-R (étape 6, INC-21) : brouillon de BANK LAB (docs/ARCH-UI-04-R2/R-BANK-LAB/CAHIER-DES-CHARGES.md,
// validé par le propriétaire le 2026-12-05 à 7 h 55).
// Copie des formes brutes de la banque active. Les opérations (déplacer, échanger, copier, coller, insérer, supprimer,
// dessiner) ne changent que le brouillon, jamais le son ; APPLY en fabrique une banque (un pas d'Undo, BankLab.cpp).
// Logique pure, sans interface (bancs BL-OPS-01, BL-EXACT-01). Forme (t, c) : table t (rangée, WT Y), place c dans la
// table (colonne, WT X) ; indice du moteur t * nx + c (Engine::spectralUpdate) ; formes brutes rangées dans cet ordre.
#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "dsp/WtBank.h"

namespace sbd::ui::bank {

constexpr int kLen = WtBank::kLength;  // échantillons par forme
constexpr int kMaxX = WtBank::kMaxX;   // formes par table
constexpr int kMaxY = WtBank::kMaxY;   // tables

struct Cell {
  int t = 0, c = 0;
  bool operator==(const Cell& o) const noexcept { return t == o.t && c == o.c; }
  bool operator!=(const Cell& o) const noexcept { return !(*this == o); }
};

// Sélection (bornes incluses, ordonnées) : bloc de formes, colonnes entières (toutes les tables) ou tables entières
struct Selection {
  enum class Kind { Shapes, Columns, Tables };
  Kind kind = Kind::Shapes;
  int t0 = 0, t1 = 0, c0 = 0, c1 = 0;
  static Selection shape(Cell a) { return block(a, a); }
  static Selection block(Cell a, Cell b);
  static Selection columns(int a, int b, int ny);
  static Selection tables(int a, int b, int nx);
  bool contains(Cell x) const noexcept { return x.t >= t0 && x.t <= t1 && x.c >= c0 && x.c <= c1; }
  int numColumns() const noexcept { return c1 - c0 + 1; }
  int numTables() const noexcept { return t1 - t0 + 1; }
  Selection clampedTo(int nx, int ny) const;  // bornes ramenées dans la banque (après un changement de dimensions)
};

// Bloc copié : nt tables x nc places, formes dans l'ordre (table, puis place)
struct Clip {
  int nt = 0, nc = 0;
  std::vector<float> data;
  bool empty() const noexcept { return nt == 0 || nc == 0; }
};

// Raison d'un refus (texte choisi par l'interface)
enum class Refusal { None, MaxColumns, MaxTables, MinColumns, MinTables, NothingCopied, NoChange, BadShape };

struct Result {
  bool ok = true;
  Refusal why = Refusal::None;
  static Result refused(Refusal r) { return {false, r}; }
};

class Draft {
 public:
  // Repart de la banque (nullptr : une forme muette). Le brouillon n'a alors aucun changement.
  void reset(std::shared_ptr<const WtBank> base);
  const std::shared_ptr<const WtBank>& base() const noexcept { return base_; }
  std::string baseId() const { return base_ ? base_->id() : std::string(); }
  int nx() const noexcept { return nx_; }
  int ny() const noexcept { return ny_; }
  int waves() const noexcept { return nx_ * ny_; }
  bool valid(Cell x) const noexcept { return x.t >= 0 && x.t < ny_ && x.c >= 0 && x.c < nx_; }
  const std::vector<float>& raw() const noexcept { return raw_; }
  const float* shape(Cell x) const noexcept { return raw_.data() + static_cast<std::size_t>(x.t * nx_ + x.c) * kLen; }
  // forme de la banque d'origine à la même place (nullptr hors de ses dimensions)
  const float* baseShape(Cell x) const noexcept;
  int changes() const noexcept { return changes_; }  // opérations depuis la base (barre DRAFT)
  bool dirty() const noexcept { return changes_ > 0; }
  std::uint64_t version() const noexcept { return version_; }  // change à chaque modification (caches de l'interface)
  // forme différente de celle de la base à la même place, au bit près (point jaune ; dimensions changées comprises)
  bool changed(Cell x) const;

  // ---- opérations (§3.2 du cahier des charges)
  Result moveShape(int t, int from, int to);   // dans la table t : la forme va en `to`, celles d'entre se décalent
  Result moveColumn(int from, int to);         // toute la colonne, dans toutes les tables
  Result moveTable(int from, int to);          // toute la table
  Result swapShapes(Cell a, Cell b);           // échange (deux tables différentes : chaque table garde sa longueur)
  Result copyOnto(Cell src, Cell dst);         // la forme visée est remplacée par une copie
  Clip copy(const Selection& s) const;         // bloc couvert (colonnes : toutes les tables ; tables : toutes les places)
  Result paste(const Clip& clip, Cell at);     // remplace à partir de `at`, bloc coupé au bord (taille inchangée)
  // INSERT (décision du 2026-12-05 : une copie) : tables entières choisies -> copies de ces tables juste après ; sinon
  // copies des colonnes couvertes juste après, dans toutes les tables. 64 places et 16 tables au plus.
  Result insert(const Selection& s);
  // DELETE : tables entières choisies -> ces tables ; sinon les colonnes couvertes, dans toutes les tables. Il reste
  // toujours au moins une colonne et une table.
  Result remove(const Selection& s);
  Result setShape(Cell at, const std::vector<float>& samples);  // DRAW (kLen échantillons finis)
  // ce que changeraient INSERT et DELETE (aperçu au survol) : colonnes ou tables visées
  static bool tablesMode(const Selection& s) noexcept { return s.kind == Selection::Kind::Tables; }

 private:
  void touched();
  float* at(Cell x) noexcept { return raw_.data() + static_cast<std::size_t>(x.t * nx_ + x.c) * kLen; }
  std::shared_ptr<const WtBank> base_;
  int nx_ = 1, ny_ = 1;
  std::vector<float> raw_ = std::vector<float>(kLen, 0.0f);
  int changes_ = 0;
  std::uint64_t version_ = 1;
  mutable std::uint64_t maskVersion_ = 0;
  mutable std::vector<std::uint8_t> mask_;  // formes changées, recalculées à la demande
};

// Formes simples de DRAW (SINE ; INVERT et REVERSE agissent sur une forme donnée)
std::vector<float> sineShape();
void invertShape(std::vector<float>& s);
void reverseShape(std::vector<float>& s);  // x'(n) = x((N - n) mod N) : même cycle, parcouru à l'envers

}  // namespace sbd::ui::bank
