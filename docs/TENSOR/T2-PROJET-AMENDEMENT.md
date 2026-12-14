# TENSOR · Projet d’amendement au verrou DSP

**14 décembre 2026 · À soumettre au propriétaire. Aucune modification du verrou en vigueur.**

Le [§ 8 du verrou](../V1-DSP-FINAL-LOCK.md) désigne toujours `be4efd7e`. La proposition porte sur l’arbre
`source/` de [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/tree/b1042494d8f2c6763294e4e77e2d378d13c84fb7/source), identifiant Git `1d77242111caf17e8240721bbccddec3f12068cb`.
Elle couvre la copie T1 et le raccordement T2. Le [rapport T2](T2-RAPPORT.md) détaille les seize lignes du plan,
les différences par fichier, les essais et les limites. Le [rapport T1](T1-RAPPORT.md) établit la provenance.

## Comparaison des deux états

| Élément | Référence validée le 13 décembre | Proposition après T2 |
|---|---|---|
| Cœur | `source/` de `be4efd7e` | `source/` de `b1042494`. 18 ajouts T1 et 14 fichiers T2, dont deux nouveaux. Aucun changement dans `source/dsp/`. |
| Paramètres hôte | 735 StableID | 735 identiques dans le même ordre. Les noms tensor.a à tensor.d désignent des sources de modulation. |
| Synthèse | Une voix | Une voix partagée entre clavier et TENSOR. À égalité en Last, le clavier prime. CC64 prolonge le clavier seul. |
| MATRIX | 33 sources, 64 liaisons, 16 Audio au maximum | 37 sources, limites inchangées. Le RANDOM du synthé protège intégralement les liaisons avec TENSOR en Source ou en Via, même à 0 %. |
| État | Lecture v1–v7, écriture v6 ou v7 | Lecture v1–v8. Une référence TENSOR en Source ou Via impose v8. Sinon v7 si une liaison de topologie est OFF, v6 dans les autres cas. |
| Son à vide | Référence du produit avant raccordement, `b4d73b8` | Latence et bits audio identiques sur 84 paires, puis 84 passages forcés à vide. Les 16 mémoires de production restent silencieuses. |

La v8 est incompatible avec l’ancien lecteur. Il la refuse sans modifier l’état courant. Le retrait de la dernière
référence TENSOR rétablit l’écriture v6 ou v7. Les presets et projets conservent les liaisons du son.
Aucune donnée de séquence ni état de transport n’est ajouté aux presets. La sauvegarde des mémoires avec
le morceau, les paramètres TENSOR et la composition relèvent des lots suivants.

## Changements et autorisations

Selon le [classement des amendements précédents](../V1-DSP-LOCK-AMENDEMENTS.md), la classe (a) désigne une
autorisation explicite de toucher au moteur. Le relevé `git log be4efd7e..b1042494 -- source/` contient
exactement les quatre commits ci-dessous, tous du 14 décembre 2026. Leur autorisation de réalisation laisse
la validation de la nouvelle référence au propriétaire.

| Commit | Changement dans le cœur | Décision du propriétaire | Classe |
|---|---|---|---|
| [d8923048](https://github.com/Labtechno/SUBDESTRUCKT/commit/d8923048647f1f751b3884c28c472ef41e9aa2ae) | T1, 17 fichiers de l’amont `54d6786` et un README dans `source/tensor/`. Aucune liaison au plugin à cette étape. | [Vers 10 h 14](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L325-L334), « Valider et autoriser T1 (Recommandé) ». [Sonde réservée aux tests](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L336-L351). | (a) |
| [5766b4c1](https://github.com/Labtechno/SUBDESTRUCKT/commit/5766b4c1066760810eba22834f30801d68e45073) | T2, S01–S02 et transport de S04–S05. Pont par lots de 64 échantillons, contextes de lecture et d’export, moteur T1 lié au cœur avec calcul strict. | [Vers 13 h 39](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L392-L398), « Feu vert (Recommandé) », « Verrou levé pour ces seuls changements ». | (a) |
| [4d53330c](https://github.com/Labtechno/SUBDESTRUCKT/commit/4d53330cbd97700123b8ce53fdc03ead42fef3f5) | T2, S03 et voix de S04–S05. Origines des notes, priorités, Tie, maintien et sécurité. | [Vers 13 h 39](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L392-L398), « Oui, une note à la fois (Recommandé) » et même feu vert. [Q1 et Q2](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L383-L384). | (a) |
| [b1042494](https://github.com/Labtechno/SUBDESTRUCKT/commit/b1042494d8f2c6763294e4e77e2d378d13c84fb7) | T2, modulation de S04–S05 et S06–S14. Courbes, masque de polarité, protection des liaisons et état minimal. | [Même feu vert](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L392-L398), [A et C](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L325-L334), [Q3](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L385) et, vers 16 h 08, [« Oui, corriger et reprendre (Recommandé) »](https://github.com/Labtechno/SUBDESTRUCKT/blob/b1042494d8f2c6763294e4e77e2d378d13c84fb7/docs/DA-CYBERNETIC-DAY/DECISIONS.md#L416-L420) pour le message du test et la reprise. | (a) |

Hors de l’arbre du verrou, P01 et P02 de `5766b4c1` couvrent l’accès ami du banc et la lecture du transport
dans `plugin/PluginProcessor.h` et `.cpp`. L’envoi 1 ne modifie aucun fichier du produit. Le bilan ne modifie
ni le produit ni les seuils. Les 17 empreintes T1 restent conformes.

## Preuves et réserves à conserver

- [ARCH-G4 n° 449](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776122) sur macOS arm64, T2 21/21 et T1 36/36.
  LOCK-ST-01, LOCK-ST-02, LOCK-OFF-01, INV-01, G-18w, G-18rt et son témoin négatif réussissent.
- ARCH-G4 et [R2-B2 n° 214](https://github.com/Labtechno/SUBDESTRUCKT/actions/runs/49320776255) restent en échec sur les 19 critères
  d’interface connus. BL-FLUID-01 passe avec deux pointes non reproduites au n° 212 de R2-B2.
- Les budgets CPU de médiane et de 95ᵉ centile sont tenus sur la VM, avec des pointes hors durée de bloc.
  La recette physique R7 dans Reason n’a pas eu lieu. Les réserves historiques des § 2 et 3 restent ouvertes
  dans les termes du verrou. Aucune diffusion ni validation musicale n’est déduite des essais automatisés.

**Décision à prendre ultérieurement** — Conserver `be4efd7e` ou valider expressément l’arbre `source/` de
`b1042494` comme référence. Une validation éventuelle ne vaut pas autorisation de recette physique ni de lot suivant.
