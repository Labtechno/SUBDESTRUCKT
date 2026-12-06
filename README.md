# SUBDESTRUCKT

Synthétiseur hybride de LABTECHNO, développé en C++17 avec JUCE 9.0.6. Dépôt privé ; branche active : **`feature/arch-g4-full-development`**. La branche `main` ne représente pas l’état courant du chantier.

## État du 6 décembre 2026

La direction artistique **CYBERNETIC DAY** est intégrée à PERFORMANCE : matière céramique usinée, montures optiques et écrans en verre fumé. DA-04 est clôturé ; **DA-05 reste en qualification**.

Le dernier code produit, `f2ebe47`, inclut une optimisation du dessin des plaques à 100 % sur Mac. Les contrôles visuels ciblés passent, mais **la CI complète échoue sur ROB-ASYNC** et plusieurs seuils graphiques GC-01 restent dépassés. Aucun résultat de recette Reason n’est encore confirmé. Ne pas confondre intégration et validation technique.

- [Audit GitHub et résultats actuels](docs/DA-CYBERNETIC-DAY/AUDIT-GITHUB-2026-12-06.md)
- [Reprise du chantier](docs/DA-CYBERNETIC-DAY/REPRISE-CODEX.md)
- [Rapport DA-05 et preuves](docs/DA-CYBERNETIC-DAY/DA-05-INTEGRATION-PERFORMANCE.md)
- [Décisions du propriétaire](docs/DA-CYBERNETIC-DAY/DECISIONS.md)
- [Essai sur Mac Studio : livraison déjà construite](docs/DA-CYBERNETIC-DAY/DA-05-ESSAI-USAGE-MAC-STUDIO.md)
- [Suivi technique général](docs/V1-ARCH-G4-TRACKER.md)
- [Manuel et construction du manuel](manual/README.md)

## Construction et validation

La [procédure Mac Studio](docs/DA-CYBERNETIC-DAY/DA-05-ESSAI-USAGE-MAC-STUDIO.md) distingue la livraison privée testée `18a5801` de la version de développement plus récente. Le script `tools/local-build/build_local_macos.sh` construit, teste et prépare un installateur ; il n’installe rien automatiquement. Une compilation privée ne constitue pas une autorisation de diffusion.

Les seuils, oracles et exceptions documentées des tests restent inchangés. Aucun merge automatique vers `main`, force-push ou binaire publié dans ce chantier. Les diagnostics sous `tools/da05` travaillent sur des copies exportées et ne constituent pas des binaires à installer.
