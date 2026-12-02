// SUBDESTRUCKT — ARCH-UI-04-R2-B2-03 (2) : tests d'intégration des PLASMA R1 de production (subdestruckt_wrapper_tests).
//
// PLAS-G (CE-B2-02) jugeait le gabarit des PLASMA visibles dans les 12 configurations d'UI04-CLIP. R2-K (K-7, 2026-12-02) :
// critère retiré de la barrière et des sources ; plus aucun PLASMA dans le produit (la famille n'existait que dans la
// PERFORMANCE de R2-J ; elle reste au laboratoire). Raison : docs/ARCH-UI-04-R2/K-PERFORMANCE-2/K-RETIRED-CRITERIA.csv ;
// une réapparition d'un PLASMA dans le produit est relevée par COV-R1 (famille publiée à 0) ; code de mesure : historique
// git (commit 6f76b55).
#include "TestKit.h"

void testPlasmaGeometry() {
  tk::info("RETIRE PLAS-G (R2-K) : 0 PLASMA dans le produit (nouvelle PERFORMANCE) ; voir K-RETIRED-CRITERIA.csv");
}
