# Retour aux menus SOUND DESIGN — 13 décembre 2026

Le propriétaire demande d'annuler la demande du mercredi 9 décembre à 07:55 concernant le remplacement des menus déroulants, et toutes les demandes qui la suivent, en conservant tout ce qui précède.

## Résultat

- Les menus et commandes de choix antérieurs de WAVETABLE, FM, CROSS, PROCESS, MODULATION et MATRIX sont rétablis, avec leurs dispositions d'origine.
- Les sélecteurs mécaniques à cinq positions sont retirés. Le chantier non publié des choix toujours visibles et de la limite portée à sept est annulé ; ses réagencements et gestes supplémentaires sont retirés.
- Les 39 leviers CROSS restent présents. Ils activent les liaisons séparément du dosage, conservent leurs identités, profondeurs et modulations, et ne changent pas d'état lors d'un passage du dosage par zéro.
- La bibliothèque de presets, les modèles de tables d'ondes, le Random, les potards OFF verrouillés, les indicateurs de modulation et les autres modifications antérieures sont conservés.

Le commit `be4efd7` mélangeait les leviers CROSS et les sélecteurs. Le retour est donc ciblé ; il ne revient pas globalement au commit précédent, ce qui aurait également supprimé les leviers. Les fichiers exclusivement consacrés aux menus sont restaurés depuis `12261a2`. Dans les fichiers communs, seuls les changements de sélecteurs sont retirés. Les paramètres et le format des états avec routes OFF restent compatibles avec la version à leviers.

Les anciennes captures de sélecteurs sont historiques et ne constituent plus une référence active. Ce retour arrière est un nouveau commit, sans réécriture de l'historique GitHub.

## Vérification

Compilation Release GCC 14.2 / JUCE 9.0.6 réussie. **877 contrôles ciblés réussis, aucun échec**, tous les processus terminés avec code 0 :

| Banc | Contrôles |
|---|---:|
| Cœur : leviers, persistance, transition audio, modulation à base nulle | 108 |
| Éditeur : menus restaurés, six pages, 39 leviers, Undo/Redo, mémorisation OFF | 446 |
| PROCESS : 18 clics vers les neuf menus, choix et gestes hôte | 2 |
| Régression disponibilité CROSS | 185 |
| Régression potards OFF verrouillés | 136 |

Les cinq fichiers exclusivement consacrés aux menus et la section SYNAPTIC TRACK des deux fichiers Components ont été comparés octet pour octet avec `12261a2`. Le moteur, le Random, les réseaux et les composants de leviers restent identiques à la révision précédant ce retour arrière. Les changements non publiés du chantier des sept positions ont été retirés. `tools/soundbanks/`, préexistant et indépendant, n'est pas touché.

Captures natives du véritable éditeur, à 1440 × 900 :

- [WAVETABLE](retour-menus-2026-12-13/1440x900-sound-design-0.png)
- [FM](retour-menus-2026-12-13/1440x900-sound-design-1.png)
- [CROSS, leviers conservés](retour-menus-2026-12-13/1440x900-cross-levers.png)
- [PROCESS](retour-menus-2026-12-13/1440x900-sound-design-3.png)
- [MODULATION](retour-menus-2026-12-13/1440x900-sound-design-4.png)
- [MATRIX](retour-menus-2026-12-13/1440x900-sound-design-5.png)

Les journaux sont conservés dans le même dossier. Cette validation Linux ne constitue pas un essai sur le Mac physique ni une clôture de la qualification générale DA-05/GC-01. Le script d'essai Mac est épinglé à la révision de code de ce retour arrière.
