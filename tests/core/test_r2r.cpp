// SUBDESTRUCKT — R2-R (étape 6, BANK LAB) : libération des banques utilisateur (R-4, critères écrits avant le code :
// docs/ARCH-UI-04-R2/R-BANK-LAB/CAHIER-DES-CHARGES.md, validé le 2026-12-05 à 7 h 55)
//  BL-MEM-01a  UserBanks::release ne rend que les banques listées que plus rien ne tient ; une banque tenue (moteur,
//              interface) reste ; un identifiant inconnu est ignoré ; une banque rendue se reconstruit à l'identique depuis
//              ses formes brutes (même identifiant, même contenu).
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

#include "TestKit.h"
#include "core/WtAssets.h"
#include "core/WtLibrary.h"
#include "dsp/WtBank.h"

using namespace sbd;

namespace {

std::shared_ptr<const WtBank> makeBank(std::uint64_t seed) {
  const auto raw = generateProcedural(WtProcedure::RandomSpectra, 4, 2, seed, 0.5);
  std::string err;
  return WtBank::build(userBankId(4, 2, raw), "r2r " + std::to_string(seed), 4, 2, raw, WtBank::Options{}, err);
}

bool listed(const std::string& id) {
  for (const auto& u : UserBanks::ids())
    if (u == id) return true;
  return false;
}

void testBlMem01a() {
  int bad = 0;
  auto check = [&bad](bool ok, const char* what) {
    if (!ok) {
      ++bad;
      tk::info("BL-MEM-01a : %s", what);
    }
  };
  auto a = makeBank(9101), b = makeBank(9102), c = makeBank(9103);
  check(a && b && c, "fabrication");
  if (!(a && b && c)) {
    tk::result("BL-MEM-01a", false, "fabrication impossible");
    return;
  }
  const std::string ida = a->id(), idb = b->id(), idc = c->id();
  const std::vector<float> rawb = b->raw();
  UserBanks::add(a);
  UserBanks::add(b);
  UserBanks::add(c);
  auto held = a;  // tenue ailleurs (comme le moteur ou l'interface)
  a.reset();
  b.reset();
  c.reset();
  const std::size_t n1 = UserBanks::release({ida, idb, "user:0000000000000000"});
  check(n1 == 1, "une seule banque rendue (la non tenue)");
  check(listed(ida) && UserBanks::get(ida) == held, "la banque tenue reste, intacte");
  check(!listed(idb) && UserBanks::get(idb) == nullptr, "la banque non tenue est rendue");
  check(listed(idc), "une banque non listee reste");
  // reconstruite depuis ses formes brutes (ce que fait l'état d'un projet, d'un preset ou d'un pas d'Undo)
  std::string err;
  auto rb = WtBank::build(userBankId(4, 2, rawb), "r2r 9102", 4, 2, rawb, WtBank::Options{}, err);
  check(rb && rb->id() == idb && rb->raw() == rawb, "reconstruction a l'identique");
  held.reset();
  const std::size_t n2 = UserBanks::release({ida, idc});
  check(n2 == 2 && !listed(ida) && !listed(idc), "rendues une fois lachees");
  check(UserBanks::release({ida}) == 0, "deuxieme appel sans effet");
  TK_CHECK(bad == 0);
  tk::result("BL-MEM-01a", bad == 0, "release : rendue 1 sur 2 (tenue gardee), puis 2 une fois lachees, identifiant inconnu ignore, reconstruction identique ; ecarts %d", bad);
}

}  // namespace

void runR2RTests() {
  std::printf("[R2-R : BANK LAB, liberation des banques]\n");
  testBlMem01a();
}
