# SUBDESTRUCKT

Synthétiseur hybride de LABTECHNO, développé en C++17 avec JUCE 9.0.6. Branche active : **`feature/arch-g4-full-development`**. La branche `main` ne représente pas l’état courant du chantier.

## État du 13 décembre 2026

La direction artistique **CYBERNETIC DAY** et les parcours approuvés sont intégrés à PERFORMANCE, SOUND DESIGN et ENGINEERING. Le dernier changement produit est **`fd260ed98859f170fe482d96c6741812d63e2db2`** : retour aux menus de SOUND DESIGN et à leur disposition antérieure, avec conservation des **39 leviers CROSS** et du travail précédant la demande de sélecteurs du 9 décembre à 07:55. Les variantes de sélecteurs à cinq/sept positions sont annulées. Voir le [rapport du retour aux menus](docs/DA-CYBERNETIC-DAY/RETOUR-MENUS-2026-12-13.md).

La tête distante relevée au début de la remise en ordre est `3e9f4f10d31a83336c8a1829501b3932b68b071e`, après des changements de documentation. Les phases 1 et 2 sont terminées le 13 décembre ; la **phase 3, retrouver une CI verte**, est en cours. Chaque phase suivante nécessite l’accord du propriétaire.

**La qualification complète du code actuel n’est pas acquise.** Les 877 vérifications Linux ciblées du retour aux menus ont réussi ; elles ne remplacent ni la CI macOS complète ni la recette physique. La dernière CI principale entièrement verte vérifiée est [ARCH-G4 #379](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/47675637303), sur `f8926a483921d4d44ad82e4f3333feeb8ccaa6d2`, terminée le **6 décembre 2026 à 18 h 18, heure de Paris**. Le [rapport de phase 1](docs/REMISE-EN-ORDRE-PHASE-1.md) consigne les exécutions plus récentes et leur verdict ; un succès de laboratoire ou de contrôles ciblés ne vaut pas succès du workflow principal et de sa barrière des résultats.

L’[audit du 13 décembre](docs/AUDIT-DEPOT-2026-12-13.md) relève notamment un arrêt de la suite wrapper macOS pendant MO-ALT-02. **Le [rapport de phase 2](docs/REMISE-EN-ORDRE-PHASE-2.md) établit que la cause est dans le banc d’essai, pas dans le plugin** ; la correction du banc doit encore être confirmée par la CI macOS. DA-04 est clôturé ; **DA-05 et ses réserves GC-01 restent ouverts**. Le retour d’usage positif du propriétaire ne permet pas d’attribuer une qualification à un SHA non confirmé.

Visibilité constatée via l’API GitHub le **13 décembre 2026 : publique** (`isPrivate: false`). Le propriétaire conserve la gestion de ce réglage ; aucune modification de visibilité n’est effectuée ici. Les mentions de dépôt privé dans les documents antérieurs décrivent leur contexte de rédaction.

## Références en vigueur

- [Règles pour les agents](AGENTS.md), [consigne de remise en ordre adoptée](docs/CONSIGNE-CODEX-2026-12-13.md), [rapport de phase 1](docs/REMISE-EN-ORDRE-PHASE-1.md) et [rapport de phase 2](docs/REMISE-EN-ORDRE-PHASE-2.md).
- [Audit du dépôt du 13 décembre](docs/AUDIT-DEPOT-2026-12-13.md) et [décisions du propriétaire](docs/DA-CYBERNETIC-DAY/DECISIONS.md).
- [Verrou du DSP](docs/V1-DSP-FINAL-LOCK.md) : les évolutions ultérieures doivent faire l’objet de l’inventaire et de l’arbitrage distincts prévus en phase 4 ; aucune validation de cet amendement n’est déduite.
- [Suivi technique général](docs/V1-ARCH-G4-TRACKER.md), [rapport DA-05](docs/DA-CYBERNETIC-DAY/DA-05-INTEGRATION-PERFORMANCE.md) et [manuel](manual/README.md).
- Archives conservées : [ancienne reprise Codex](docs/DA-CYBERNETIC-DAY/REPRISE-CODEX.md) et [audit GitHub du 6 décembre](docs/DA-CYBERNETIC-DAY/AUDIT-GITHUB-2026-12-06.md). Leurs consignes et références de version ne décrivent pas l’état courant.

## Limites du chantier

L’installation et les soucis de l’installateur sont reportés à la demande du propriétaire. La phase 1 ne modifie ni le produit, ni les workflows, ni l’installateur. Les seuils, oracles et exceptions documentées restent inchangés ; `tests/known_failures.txt` est conservé. Aucun merge automatique vers `main`, force-push non autorisé, achat de licence ou publication de binaire sans autorisation.
