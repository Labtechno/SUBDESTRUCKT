// Extraction des formes brutes de banques (float32, 2048 échantillons par forme) pour les maquettes de BANK LAB (R2-R).
// Compilation (Linux, après la construction de libsubdestruckt_core.a) :
//   g++ -O2 -std=c++17 -I<dépôt>/source dump_banks.cpp <build>/libsubdestruckt_core.a -lpthread -o dump_banks
// Écrit metal.f32 (banque usine Metal Spectra, 16 x 4) dans le dossier courant.
#include <cstdio>
#include "dsp/WtBank.h"
int main() {
  auto b = sbd::FactoryBanks::get("factory:metal");
  if (!b) return 1;
  std::FILE* f = std::fopen("metal.f32", "wb");
  if (!f) return 1;
  std::fwrite(b->raw().data(), sizeof(float), b->raw().size(), f);
  std::fclose(f);
  std::printf("metal.f32 : %d x %d formes\n", b->nx(), b->ny());
  return 0;
}
