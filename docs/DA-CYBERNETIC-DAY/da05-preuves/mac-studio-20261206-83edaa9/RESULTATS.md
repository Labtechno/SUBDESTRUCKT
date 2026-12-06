# DA-05 — mesure physique du Mac Studio

Archive reçue du propriétaire : `DA-05-Mac-Studio-20261206-145227.tar.gz`.
SHA-256 : `60dd585fa5fbc93f194c91b92b85243b040a38a21214e0d648b2309940ccfb58`.

Code testé : `83edaa9a46eb96624cbdc01c7687a114d6197c98`. Référence : `0517426a7cded57321aeaadd99a6883a64c3142d`.
Mac Studio Apple M4 Max, 36 Go, macOS 26.5.2. JUCE 9.0.6 ; rendu natif CoreGraphics à échelle 2 ; audio 48 kHz / 256 échantillons. Cinq alternances référence/courant et deux alternances A/A, toutes en mode complet. Les trois rapports ont été recalculés avec les scripts versionnés : résultats identiques octet pour octet. Données de mesure conservées sans transformation ; le journal de compilation contenant des chemins personnels n'est pas recopié.

Attention : les outils comparatifs impriment automatiquement « VM » dans leur en-tête. Il s'agit ici d'une **machine physique**, comme l'identifie machine.txt. La portée reste complémentaire au minimum matériel M3, et ne constitue pas un essai dans Reason.

| Contrôle | Constat | Verdict |
|---|---|---|
| GS-01 rendu complet | PERFORMANCE à 150 % : 75,216 ms contre 16,729 ms (×4,496). Dépassements reproductibles sur PERFORMANCE aux trois zooms, SD-0 à 75 % et ENG-2 à 100 % | Échec |
| GS-02 rafraîchissement | p95 32,535 ms contre 11,164 ms (×2,914), cible absolue 11,1 ms | Échec |
| GS-03 repos | 0 zone invalidée contre 1 dans la référence | PASS |
| GS-04 / GS-07 audio | p99 après fermeture ×1,369, dispersion A/A 0,482 | Non concluants |
| GS-05 mémoire | Surcoût éditeur 245,453 Mio contre 95,312 Mio (×2,575 ; plafond relatif ×1,25) | Échec |
| GS-06 redimensionnements comparatifs | Quatre tailles en dépassement reproductible, de ×3,55 à ×4,42 | Échec |
| Glisser NEXUS, absolu | p95 0,867 ms ; cible 16,7 ms | PASS complémentaire |
| GS-01-ABS, vues ENG-0/3/8 | Neuf configurations sous 33 ms | PASS complémentaire |

Le PASS absolu GS-06 du script ne couvre que le glisser NEXUS ; il n'annule pas les échecs comparatifs des redimensionnements. Le surcoût mémoire ne démontre pas à lui seul une fuite. La mesure compare toute la version actuelle à 0.4.1 : elle ne permet pas d'attribuer tous les écarts à la dernière décoration H.

**DA-05 reste ouvert, sans validation technique ni passage à DA-06.** La suite technique est d'isoler le coût des fonds de plaques, des montures et du dessin des contrôles sur macOS, puis de vérifier les optimisations sur le rendu retenu. Aucun seuil, oracle, code DSP ou fonctionnement n'est modifié par ce constat.
