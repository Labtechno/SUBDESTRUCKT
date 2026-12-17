# TENSOR T6 — Recette dans Reason 14

17 décembre 2026, heure de Paris · [Fiche et journal](T6-RECETTE.md) · [Consigne T6](CONSIGNE-CODEX-T6.md)

## Bilan

**Les dix points de la recette sont conformes.** TENSOR suit le transport de Reason. L’automatisation et le signal CV pilotent le bouton. Reason retrouve les mémoires et les affectations après réouverture. Le propriétaire confirme notamment l’absence de clic, le maintien des notes du clavier et le retour en douceur de la modulation. Les neuf réponses datées figurent dans la [section d’écoute](#écoute-du-propriétaire). Aucun défaut du produit constaté sur cet essai.

Avant tout geste, j’ai vérifié le SHA-256 du binaire VST3 installé. Il est identique à celui de la [fiche T6](T6-RECETTE.md) pour l’essai arm64 0.5.0-b263501646 de `d1f7f359`, référence du [verrou, § 12](../V1-DSP-FINAL-LOCK.md).

Branche `feature/arch-g4-full-development`, synchronisée sur `384a6aae` avant la recette. Aucun changement du produit, des tests ou des outils. Les constats ci-dessous proviennent de Reason et du VST3 hébergé dans Reason. Les comparaisons de fichiers ont été faites sur le Mac après export.

## Cadre et réponses du propriétaire

**17 décembre, vers 21 h 06 · Point 11, essais personnels**

> « j'ai fais des tests c'est ok pour moi. Apres j'ai pas fais les test que tu souhaitais je pense. Peux tu demander a codex de les faire ? et je repondrais au questionaire codex si jamais il y a des control niveau son que tu voulais faire »

Le propriétaire a fermé son morceau avant la recette. J’ai travaillé uniquement dans un morceau neuf, hors du dépôt. J’ai annoncé les passages audibles et réduit la piste d’essai. Je n’ai pas modifié le volume système, les préférences de Reason ni les autorisations du Mac. J’ai utilisé les menus natifs, le clavier de piano à la souris et les commandes graphiques, sans raccourci clavier. Aucune installation.

## Gestes, résultats et captures

### 1 · Ouverture

**Conforme.**

Dans le morceau neuf sans notes, j’ai ajouté SUBDESTRUCKT par Créer, Modules instrumentaux, puis ouvert le VST3 et son onglet TENSOR. Le modèle de démarrage de Reason contenait une piste instrumentale sans notes. Je l’ai laissée intacte. A1 était vide. Le bouton TENSOR était sur OFF dans TRANSPORT, juste à gauche de HELP.

[defaut](T6-CAPTURES/01-defaut.png)

### 2 · Clavier et OFF

**Conforme.**

J’ai réduit le niveau de la piste d’essai, joué trois touches du piano de la zone d’édition, puis lancé Reason sans clip de notes. Le vumètre de la piste a réagi au clavier. Pendant la lecture, TENSOR est resté sur OFF, sans pas ni gate. Reason expose bien RUN, RESET et RESYNC comme commandes désactivées. Le propriétaire confirme un clavier normal puis le silence.

[clavier](T6-CAPTURES/02-clavier.png) · [lecture](T6-CAPTURES/02-lecture.png) · [off](T6-CAPTURES/02-off.png)

### 3 · Lecture synchronisée

**Conforme.**

J’ai inscrit C2, E2, G2, E2 aux pas 1, 5, 9 et 13 de la mémoire A1 et retiré les quatre repos. La longueur était de 16 pas et la division de 1/16. J’ai basculé sur ON puis lancé Reason à 120 BPM. Sur la reprise, deux relevés de HOST montrent le pas 15 puis le pas 04. Ces images attestent la progression dans l’hôte. Elles ne mesurent pas la précision temporelle à l’échantillon.

[motif](T6-CAPTURES/03-motif.png) · [host 15](T6-CAPTURES/03-host-15.png) · [host 04](T6-CAPTURES/03-host-04.png)

### 4 · Transport et RUN

**Conforme.**

À l’arrêt de Reason, le pas disparaît et RUN est sur OFF. La reprise à 120 BPM retrouve HOST. À 90 BPM, j’ai activé la boucle entre les mesures 1 et 5 et placé la tête à la mesure 4. Le transport est passé de 4.2.3 à 1.4.3 en restant en lecture. Après un saut vers la mesure 2, TENSOR indiquait encore HOST et le pas 06. Les relevés du séquenceur et de l’éditeur sont successifs.

Reason arrêté, RUN a lancé la séquence locale. À 1/16, la première image après RESET montrait déjà le pas 03. Pour voir le retour au début, j’ai refait le geste à 1/2. Le pas est revenu de 02 à 01 avec un gate à 79 %. J’ai arrêté RUN et remis la division à 1/16.

[arret](T6-CAPTURES/04-arret.png) · [reprise](T6-CAPTURES/04-reprise.png) · [avant boucle](T6-CAPTURES/04-avant-boucle.png) · [apres boucle](T6-CAPTURES/04-apres-boucle.png) · [saut](T6-CAPTURES/04-saut.png) · [apres saut](T6-CAPTURES/04-apres-saut.png) · [run](T6-CAPTURES/04-run.png) · [reset](T6-CAPTURES/04-reset.png)

### 5 · Bascules avec clavier

**Conforme.**

J’ai enregistré deux notes longues au clavier du piano roll de Reason. J’ai relu cette prise et actionné manuellement trois fois ON puis OFF. Cela permet de maintenir une touche MIDI pendant que la souris change l’interrupteur. À deux retours sur OFF pendant la tenue, la crête affichait −10,6 dBFS. Il y a aussi des silences dans la prise. L’absence de clic, le relâchement des notes TENSOR et la continuité du clavier sont confirmés par l’écoute du propriétaire.

[prise](T6-CAPTURES/05-prise.png) · [on](T6-CAPTURES/05-on.png) · [off](T6-CAPTURES/05-off.png) · [on b](T6-CAPTURES/05-on-b.png) · [off b](T6-CAPTURES/05-off-b.png)

### 6 · Courbe A

**Conforme.**

Les filtres du son initial étaient désactivés. J’ai choisi la hauteur WT Coarse pour rendre la modulation perceptible. J’ai dessiné une montée puis une descente sur 16 pas en CV A. Dans SOUND DESIGN, MATRIX, j’ai créé la liaison TENSOR A → WAVETABLE › WT Coarse, unipolaire à +25 %, sans Via. J’ai vérifié la carte créée avant de relire la prise et de basculer deux fois ON puis OFF. Le repère de lecture progresse sur la courbe en HOST et disparaît sur OFF. Le tracé reste mémorisé et CV A OUTPUT reste activé. Le propriétaire confirme la variation de hauteur et le retour en douceur.

[courbe](T6-CAPTURES/06-courbe.png) · [matrix](T6-CAPTURES/06-matrix.png) · [on](T6-CAPTURES/06-on.png) · [actif](T6-CAPTURES/06-actif.png) · [off](T6-CAPTURES/06-off.png) · [inactif](T6-CAPTURES/06-inactif.png)

### 7 · Automatisation

**Conforme.**

J’ai enregistré les changements ON, OFF et ON depuis l’onglet. Reason a créé la voie « TENSOR On/Off » sous SUBDESTRUCKT 1. Une première lecture commencée après le clip a été écartée. J’ai repositionné la tête à 2.1.1.0, contrôlé cette position puis relu le clip sans toucher au bouton. Quatre relevés consécutifs sur OFF sont suivis de quatre sur ON. HOST et le pas courant réapparaissent sur ON.

[piste](T6-CAPTURES/07-piste.png) · [off](T6-CAPTURES/07-off.png) · [on](T6-CAPTURES/07-on.png)

### 8 · CV de Reason

**Conforme.**

J’ai ajouté Pulsar Dual LFO. Le premier glisser n’a créé aucun câble. J’ai donc ouvert le menu de la prise Modulation CV In 1 et choisi Pulsar 1, LFO1 SortieCV1. Le câble jaune relie les deux prises. Reason arrêté, j’ai affecté CV 1 à TENSOR Swing, quantité 100, base 0. Le relevé de l’interface fournit douze valeurs successives en pourcentage, 0, 7, 6, 0, 6, 8, 0, 4, 8, 0, 4, 9. Les captures montrent 0 et 7 %. Le texte d’accessibilité et le rafraîchissement graphique ne sont pas simultanés.

J’ai ensuite choisi TENSOR On/Off sur CV 1, quantité 100, base 100, et augmenté le niveau du LFO 1. Sans toucher au bouton, j’ai observé OFF, OFF, ON, ON, OFF, OFF, ON, ON, ON, OFF, ON, ON, ON, OFF. J’ai ramené le niveau du LFO à zéro pour les comparaisons suivantes, en gardant le câble et l’affectation.

[cable](T6-CAPTURES/08-cable.png) · [affectation swing](T6-CAPTURES/08-affectation-swing.png) · [swing 0](T6-CAPTURES/08-swing-0.png) · [swing 7](T6-CAPTURES/08-swing-7.png) · [affectation on off](T6-CAPTURES/08-affectation-on-off.png) · [off](T6-CAPTURES/08-off.png) · [on](T6-CAPTURES/08-on.png) · [off b](T6-CAPTURES/08-off-b.png)

### 9 · RANDOMIZE

**Conforme.**

Dans ENGINEERING, TOOLS, j’ai déclenché RANDOMIZE une fois. Le niveau WT est passé de 0,50 à 0,58, WT Coarse de 0 à +12 demi-tons et le niveau OP1 de 0,50 à 0,53. La liaison de la courbe A est restée à +25 %. Les deux diagnostics exportés depuis le VST3 dans Reason avant et après le tirage sont identiques octet pour octet, y compris les seize empreintes A1 à B8. A1 contient le motif d’essai. Les quinze autres mémoires sont vides.

J’ai d’abord comparé les 29 paramètres lisibles avec la courbe A sélectionnée. Pour couvrir les autres réglages, j’ai lu les quatre vues A à D, annulé le seul RANDOMIZE puis rétabli le même tirage. Les 47 couples identifiant et valeur sont identiques. J’ai joué le même motif en RUN avant et après rétablissement du tirage pour l’écoute comparative.

[randomize](T6-CAPTURES/09-randomize.png) · [wt avant](T6-CAPTURES/09-wt-avant.png) · [wt apres](T6-CAPTURES/09-wt-apres.png) · [avant](T6-CAPTURES/09-avant.png) · [apres](T6-CAPTURES/09-apres.png) · [liaison](T6-CAPTURES/09-liaison.png)

### 10 · Fermeture et réouverture

**Conforme.**

J’ai sauvegardé l’unique morceau d’essai hors dépôt, avec A1 active, TENSOR sur ON et le niveau de Pulsar à zéro. J’ai quitté Reason par son menu. Pendant la fermeture, Computer Use a renvoyé procNotFound après la commande Quitter. La liste des applications a ensuite confirmé Reason arrêté. Cette réponse d’automatisation ne permet pas de conclure à un crash.

Après relance de Reason, j’ai rouvert uniquement le morceau d’essai. Le bouton était sur ON, A1 active, les 47 paramètres identiques et le troisième diagnostic identique aux deux autres. La voie TENSOR On/Off et les segments du clip sont revenus. La prise 1, le câble jaune et l’affectation TENSOR On/Off du CV Programmer étaient conservés. Le niveau du LFO reste volontairement à zéro dans le morceau sauvegardé.

[memoire avant](T6-CAPTURES/10-memoire-avant.png) · [memoire apres](T6-CAPTURES/10-memoire-apres.png) · [automation avant](T6-CAPTURES/10-automation-avant.png) · [automation apres](T6-CAPTURES/10-automation-apres.png) · [cv avant](T6-CAPTURES/10-cv-avant.png) · [cv apres](T6-CAPTURES/10-cv-apres.png) · [cable](T6-CAPTURES/10-cable.png)

## Écoute du propriétaire

Les neuf réponses ci-dessous ont été reçues le **17 décembre 2026 vers 21 h 41, heure de Paris**. Les sept premières concernent les passages joués dans Reason. Les deux dernières concernent les exports WAV de la boucle. Les réponses sont reproduites mot pour mot.

| Question posée | Réponse du propriétaire |
|---|---|
| Point 2, TENSOR sur OFF. Avez-vous entendu les trois notes du clavier de Reason normalement, puis le silence pendant la lecture sans notes ? | « Oui, clavier normal puis silence » |
| Points 3 et 4. Avez-vous entendu le motif de quatre notes suivre Reason à 120 puis 90 BPM, y compris à la reprise et pendant la boucle ? | « Oui, le rythme suivait » |
| Point 4. Reason à l’arrêt, avez-vous entendu RUN lancer TENSOR seul et RESET relancer le motif ? Le dernier essai était volontairement très lent. | « Oui, départ et reprise audibles » |
| Point 5. Pendant les trois bascules de TENSOR que vous venez d’entendre, y a-t-il eu un clic à la coupure ou au retour ? | « Aucun clic » |
| Point 5. Sur OFF, les notes graves de TENSOR se sont-elles éteintes normalement en laissant continuer les notes longues du clavier, en dehors des silences entre les notes ? | « Oui, les notes tenues continuaient » |
| Point 6. Avec TENSOR A relié à WT Coarse, avez-vous entendu la hauteur monter et descendre sur ON, puis retrouver sa valeur de départ en douceur sur OFF ? | « Oui, variation et retour doux » |
| Point 9. Sur les deux passages du même motif TENSOR, le son du synthétiseur vous a-t-il paru différent après RANDOMIZE ? | « Oui, son différent » |
| Point 5, extrait sans courbe. Vers 6,3 s et 9 s, entendez-vous un clic ou une coupure de la note tenue du clavier quand TENSOR s’arrête puis reprend ? | « Aucun clic, clavier maintenu » |
| Point 6, extrait avec courbe. Le son suit-il la montée et la descente de la courbe A puis revient-il en douceur quand TENSOR passe sur OFF ? | « Oui, variation et retour doux » |

### Deux extraits privés pour réécouter les points 5 et 6

J’ai exporté la boucle de quatre mesures de Reason après la réouverture. Ce sont deux rendus distincts du morceau final avec le son du tirage et les changements enregistrés au point 7. Les essais manuels initiaux utilisaient le son précédent. Les WAV donnent un second exemple audible, sans remplacer le jugement sur les gestes en direct.

- Point 5 — liaison de la MATRIX temporairement sur OFF, pour écouter le clavier et les notes TENSOR.
- Point 6 — liaison active, pour écouter l’effet de la courbe A et son retour.

Chaque fichier comporte 470 400 trames stéréo à 44 100 Hz, 16 bits, soit 10,67 s. La voie d’automatisation fait passer TENSOR sur OFF vers 6,3 s et sur ON vers 9 s. Les deux questions à cocher ont aussi été proposées pour ces extraits. Aucun WAV, morceau, diagnostic ou relevé privé n’est joint au dépôt.

## Contrôles de conservation et fermeture

Les trois diagnostics proviennent de DIAG EXPORT dans le VST3. La comparaison binaire avant RANDOMIZE, après le tirage et après réouverture donne trois fichiers identiques. Le compteur de composition reste à zéro. Les 47 réglages ont été comparés séparément par leur identifiant et leur valeur dans l’interface.

Après les exports, j’ai annulé la suspension temporaire de la liaison et vérifié son retour sur ON. J’ai choisi « Ne pas enregistrer » pour le seul document T6 à la fermeture finale. Reason a quitté. L’empreinte du morceau est identique avant réouverture et après fermeture.

Les 50 captures sont des recadrages des seules zones contrôlées. Les métadonnées EXIF et XMP ont été retirées. Les données d’image comprimées des recadrages ont été vérifiées identiques. Seuls le journal, le rapport et les captures sont destinés à la branche de développement.
