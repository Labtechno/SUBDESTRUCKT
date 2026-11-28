"""ARCH-UI-04-R2-B2-04 (préparation) — propositions de microcopie anglaise (DB2-03), soumises à validation groupée.

Lit l'inventaire de tools/b204_microcopy_inventory.py et écrit, pour chaque littéral français de ui/, la proposition
anglaise et son groupe. Les fragments concaténés à des valeurs gardent leurs espaces, séparateurs et sauts de ligne.
Un littéral présent dans le référentiel de libellés renvoie à la revue P1 / P2 / P3 (même proposition). AUCUNE
proposition n'est appliquée avant validation explicite du propriétaire.
Usage : py -3.11 tools/b204_microcopy_proposals.py <inventaire.csv> <sortie.csv>
"""
import csv, sys

G_GESTE, G_HUD, G_DIAG, G_INSP, G_ENG, G_SURETE, G_SON, G_ACCES, G_ETAT, G_BLOC = (
    'A Aide aux gestes', 'B Titres et sources HUD', 'C Diagnostics', 'D Inspector', 'E Engineering (banques, presets, MIDI Learn, captures)',
    'F Sûreté et états autonomes', 'G Sound Design (chaîne, flux, notes)', 'H Accessibilité', 'I Mots d\'état', 'J Raisons de blocage (infobulle de diagnostic)')

P = {
    # A — aide aux gestes (infobulles des commandes)
    r'  |  glisser : réglage, Maj : fin, double-clic : défaut, Entrée : saisie': (r'  |  drag: adjust, Shift: fine, double-click: default, Enter: type a value', G_GESTE),
    r'  |  clic ou glisser dans le canal : réglage, Maj : fin, Alt+clic, Suppr ou menu : défaut, ': (r'  |  click or drag in the channel: adjust, Shift: fine, Alt+click, Delete or menu: default, ', G_GESTE),
    r'double-clic sur la valeur ou Entrée : saisie': (r'double-click the value or press Enter: type a value', G_GESTE),
    r'Saisir une valeur...': (r'Type a value…', G_GESTE),
    r'Réinitialiser (défaut ': (r'Reset (default ', G_GESTE),
    r'  |  structurel : non automatisable': (r'  |  structural: not automatable', G_GESTE),
    r'  |  armement autonome : la mise en marche par clic vaut autorisation explicite': (r'  |  autonomous arming: switching on by click counts as explicit authorization', G_GESTE),
    r'Glisser les poignées : Attack, Decay/Sustain, Release, Delay, Hold (gestes hôte, Undo par geste)': (r'Drag the handles: Attack, Decay/Sustain, Release, Delay, Hold (host gestures, one Undo per gesture)', G_GESTE),
    r'Glisser un point ; double-clic : ajouter (vide) ou retirer (sur un point) ; validé au relâchement (Undo)': (r'Drag a point; double-click: add (empty area) or remove (on a point); committed on release (Undo)', G_GESTE),
    r'Glisser : X et Y en un geste ; Maj : fin ; double-clic : défauts ; flèches : pas de 1 %.\n': (r'Drag: X and Y in one gesture; Shift: fine; double-click: defaults; arrow keys: 1 % steps.\n', G_GESTE),
    r'dessiner à la souris  (forme ': (r'draw with the mouse  (shape ', G_GESTE),
    r'Nom de la macro (double-clic pour renommer ; sauvegardé avec le preset)': (r'Macro name (double-click to rename; saved with the preset)', G_GESTE),
    # J — raisons de blocage du rendu R1 (diagnostic)
    r'INACTIF : ': (r'INACTIVE: ', G_BLOC), r' : valeur « ': (r': value “', G_BLOC), r' px) > fenêtre de valeur (': (r' px) > value window (', G_BLOC),
    r' : libellé « ': (r': label “', G_BLOC), r' » > sérigraphie du gabarit': (r'” > template legend', G_BLOC), r'libellé « ': (r'label “', G_BLOC),
    r' » > ligne du gabarit': (r'” > template line', G_BLOC), r'libellé de sûreté > face R1': (r'safety label > R1 key face', G_BLOC),
    r'Saisie : ': (r'Entry: ', G_BLOC),
    # B — HUD
    r'ENVELOPPE ': (r'ENVELOPE ', G_HUD), r'DAHDSR (positions = plage du paramètre)': (r'DAHDSR (positions = parameter range)', G_HUD),
    r'Editeur d\'enveloppe': (r'Envelope editor', G_ACCES),
    r'filtrer (source ou destination)': (r'filter (source or destination)', G_ENG),
    r'Prélèvement : sortie finale du plugin (après gain de sortie, limiteur et rampe PANIC), somme mono (L+R)/2, ':
        (r'Tap: final plugin output (after output gain, limiter and PANIC ramp), mono sum (L+R)/2, ', G_HUD),
    r'une valeur sur deux sans filtre (fs/2). Spectre : FFT côté interface de cette capture, bande 20 Hz – fs/4, ':
        (r'every second sample, unfiltered (fs/2). Spectrum: interface-side FFT of this capture, band 20 Hz – fs/4, ', G_HUD),
    r'repliement possible : INDICATIF.': (r'aliasing possible: INDICATIVE.', G_HUD),
    r'sortie finale, mono (L+R)/2, 1 éch. sur 2, ±1 = 0 dBFS': (r'final output, mono (L+R)/2, 1 of 2 samples, ±1 = 0 dBFS', G_HUD),
    r'FFT interface, sortie finale décimée, 20 Hz – ': (r'interface FFT, decimated final output, 20 Hz – ', G_HUD),
    r'  ○ Base (registre)  ● Effective (moteur)  |  Z': (r'  ○ Base (registry)  ● Effective (engine)  |  Z', G_HUD),
    r'RÉSEAU FM / CROSS': (r'FM / CROSS NETWORK', G_HUD), r'graphe compilé réel ; plein = Immediate, tirets = Delayed (T2)': (r'actual compiled graph; solid = Immediate, dashed = Delayed (T2)', G_HUD),
    r'RÉSEAU': (r'NETWORK', G_HUD), r'ÉTATS AUTONOMES': (r'AUTONOMOUS STATES', G_HUD), r'SORTIE': (r'OUTPUT', G_HUD),
    r'Crête échantillon de la sortie finale (L et R), par bloc ; maintien 1,5 s calculé par l\'interface. ':
        (r'Sample peak of the final output (L and R), per block; 1.5 s hold computed by the interface. ', G_HUD),
    r'Rouge au-delà de 0 dBFS. Mesure, distincte du paramètre Output Gain.': (r'Red above 0 dBFS. A measurement, distinct from the Output Gain parameter.', G_HUD),
    r'États publiés par le moteur : Drone, armements, autorisation d\'exécution, transport.': (r'States published by the engine: Drone, armings, execution authorization, transport.', G_HUD),
    r'télémétrie du moteur (compteurs cumulés, dernier bloc), configuration de l\'instance': (r'engine telemetry (cumulative counters, last block), instance configuration', G_HUD),
    r'télémétrie du moteur et registre (états publiés)': (r'engine telemetry and registry (published states)', G_HUD),
    r'sortie finale': (r'final output', G_HUD), r'  (source ': (r'  (source ', G_HUD), r' (source ': (r' (source ', G_HUD),
    r'Rendu statique provisoire, illustratif : la forme ne mesure pas l\'activité des routes.': (r'Provisional static rendering, illustrative: the shape does not measure route activity.', G_HUD),
    r'ordre réel du moteur': (r'actual engine order', G_HUD),
    # C — diagnostics
    r'   Fs moteur ': (r'   engine Fs ', G_DIAG), r'   [FREQUENCE NON SUPPORTEE : silence]': (r'   [UNSUPPORTED SAMPLE RATE: silence]', G_DIAG),
    r' ech. moteur = ': (r' engine samples = ', G_DIAG), r'fondu de sortie': (r'output fade', G_DIAG), r'   topologie active #': (r'   active topology #', G_DIAG),
    r'Voix : note ': (r'Voice: note ', G_DIAG), r'   enveloppe ': (r'   envelope ', G_DIAG), r'Surete : reinit. non finies ': (r'Safety: non-finite resets ', G_DIAG),
    r'   garde sortie ': (r'   output guard ', G_DIAG), r'Fs hôte        ': (r'host Fs        ', G_DIAG), r'\nFs moteur      ': (r'\nengine Fs      ', G_DIAG),
    r' éch. moteur  ': (r' engine samples  ', G_DIAG), r'\nlatence hôte   ': (r'\nhost latency   ', G_DIAG), r' éch. (décimation ': (r' samples (decimation ', G_DIAG),
    r' % du bloc (dernier bloc, machine courante)\n\n': (r' % of block (last block, this machine)\n\n', G_DIAG), r'SÛRETÉ\nnon-finis      ': (r'SAFETY\nnon-finite     ', G_DIAG),
    r'\névénements perdus ': (r'\nlost events      ', G_DIAG), r'jamais observé': (r'never observed', G_DIAG), r'ARRÊT': (r'STOPPED', G_DIAG),
    r'\n\nAUTORISATION   ': (r'\n\nAUTHORIZATION  ', G_DIAG), r'accordée': (r'granted', G_DIAG), r'retirée': (r'withdrawn', G_DIAG),
    r'  hors temps réel': (r'  outside real time', G_DIAG), r'  révocations ': (r'  revocations ', G_DIAG), r'  génération ': (r'  generation ', G_DIAG),
    r'\njournal fichier : ': (r'\nfile log: ', G_DIAG), r' (présent = actif)': (r' (present = active)', G_DIAG), r'Fs hôte / moteur': (r'host / engine Fs', G_DIAG),
    r'Latence hôte': (r'Host latency', G_DIAG), r' % du bloc (dernier bloc, machine courante)': (r' % of block (last block, this machine)', G_DIAG),
    r'Non-finis': (r'Non-finite', G_DIAG), r'Événements perdus': (r'Lost events', G_DIAG), r'Autorisation': (r'Authorization', G_DIAG),
    r' révocations, génération ': (r' revocations, generation ', G_DIAG), r'événement': (r'event', G_DIAG),
    # D — Inspector
    r' — ouvrir dans l\'Inspector': (r' — open in the Inspector', G_INSP), r'Épinglé : la sélection d\'une autre commande ne remplace pas ce contexte': (r'Pinned: selecting another control does not replace this context', G_INSP),
    r'Remet la valeur Base au défaut du registre (geste hôte, Undo)': (r'Resets the Base value to the registry default (host gesture, Undo)', G_INSP),
    r'\nunité      ': (r'\nunit       ', G_INSP), r'\nplage      ': (r'\nrange      ', G_INSP), r'\ndéfaut     ': (r'\ndefault    ', G_INSP),
    r'  (moteur, échantillon décimé)': (r'  (engine, decimated sample)', G_INSP), r'\nEffective  = Base (non modulé)': (r'\nEffective  = Base (not modulated)', G_INSP),
    r'\nmesure     crête ': (r'\nmeasure    peak ', G_INSP), r' dBFS (sortie)': (r' dBFS (output)', G_INSP), r'\ncadences   ': (r'\nrates      ', G_INSP),
    r'oui': (r'yes', G_INSP), r'non (structurel)': (r'no (structural)', G_INSP),
    r'\nARMEMENT AUTONOME : jamais modulable ; le clic de mise en marche vaut autorisation': (r'\nAUTONOMOUS ARMING: never modulatable; the switch-on click counts as authorization', G_INSP),
    r'\nMIDI       en attente d\'un CC...': (r'\nMIDI       waiting for a CC…', G_INSP), r'Paramètre structurel / discret : jamais destination continue (C25).': (r'Structural / discrete parameter: never a continuous destination (C25).', G_INSP),
    r'(aucun)': (r'(none)', G_INSP), r'en attente d\'un CC pour ': (r'waiting for a CC for ', G_INSP), r'  — non apprenable': (r'  — not learnable', G_INSP),
    # E — Engineering
    r'Retirer la route (transaction validée, Undo)': (r'Remove the route (committed transaction, Undo)', G_ENG), r'Ajouter la route (classe causale B-T2 calculée, Undo)': (r'Add the route (B-T2 causal class computed, Undo)', G_ENG),
    r'route absente : profondeur conservée sans effet': (r'no route: depth kept, no effect', G_ENG), r'COURBE CUSTOM DE LA ROUTE': (r'ROUTE CUSTOM CURVE', G_ENG),
    r'/16  ·  routes spécialisées FM/CROSS : FM Network / Cross Network (distinctes)': (r'/16  ·  specialised FM/CROSS routes: FM Network / Cross Network (separate)', G_ENG),
    r'Remplace la forme sélectionnée dans une copie de la banque (nouvelle banque, annulable)': (r'Replaces the selected shape in a copy of the bank (new bank, undoable)', G_ENG),
    r'nom de la banque': (r'bank name', G_ENG), r'  |  bibliothèque : ': (r'  |  library: ', G_ENG), r' fichier(s)': (r' file(s)', G_ENG),
    r'CAPTURES / ASSETS': (r'CAPTURES / ASSETS', G_ENG),
    r'Classe causale B-T2 sticky (lecture seule) : I = Immediate, D = Delayed (T2). Création/retrait = transaction validée hors RT (Undo). ':
        (r'Sticky B-T2 causal class (read-only): I = Immediate, D = Delayed (T2). Add/remove = committed transaction outside RT (Undo). ', G_ENG),
    r'Une profondeur de route absente est conservée, sans effet.': (r'A depth without a route is kept, with no effect.', G_ENG),
    r'Importer une banque WAV': (r'Import a WAV bank', G_ENG), r'Exporter la banque active': (r'Export the active bank', G_ENG), r'nom du preset': (r'preset name', G_ENG),
    r'Préférence d\'instance : restaure la CONFIGURATION du Drone, jamais son exécution (autorisation requise)': (r'Instance preference: restores the Drone CONFIGURATION, never its execution (authorization required)', G_ENG),
    r'BANQUES (immuables, partagées, Copy-on-Write)\n\n': (r'BANKS (immutable, shared, copy-on-write)\n\n', G_ENG), r'  (double, réf. b5)': (r'  (double, ref. b5)', G_ENG),
    r'\nImport : cycles de N échantillons, jusqu\'à 64 x 16 formes, identifiant SHA-256 ;\nla banque est intégrée à l\'état du projet et aux presets.':
        (r'\nImport: cycles of N samples, up to 64 x 16 shapes, SHA-256 identifier;\nthe bank is embedded in the project state and in presets.', G_ENG),
    r'  (modifié)': (r'  (modified)', G_ENG), r'répertoire  ': (r'folder  ', G_ENG),
    r'Format d\'état : version 4 (inchangé) ; préférences d\'interface (espace, zoom, Inspector) non sauvegardées dans l\'état sonore.':
        (r'State format: version 4 (unchanged); interface preferences (space, zoom, Inspector) are not saved in the sound state.', G_ENG),
    r' paramètre(s) (Inspector › Verrou Randomize)': (r' parameter(s) (Inspector › Randomize lock)', G_ENG), r'EN COURS (couche temporaire, Base inchangée)': (r'RUNNING (temporary layer, Base unchanged)', G_ENG),
    r'arrêté': (r'stopped', G_ENG),
    r'CAPTURES R2 (contenu créatif, sauvegardé avec le preset et le projet ; appliquées seulement si l\'emplacement est armé ET autorisé)\n\n':
        (r'R2 CAPTURES (creative content, saved with the preset and the project; applied only if the slot is armed AND authorized)\n\n', G_ENG),
    r'  aucune capture\n': (r'  no capture\n', G_ENG), r'\nACTIFS\n  banque active  ': (r'\nASSETS\n  active bank  ', G_ENG), r'\n  bibliothèque .sdwt  ': (r'\n  .sdwt library  ', G_ENG),
    r'MIDI Learn : correspondance GLOBALE propre à l\'utilisateur, jamais dans un preset ; CC réservés exclus ; armements autonomes non apprenables.\n':
        (r'MIDI Learn: GLOBAL per-user mapping, never stored in a preset; reserved CCs excluded; autonomous armings cannot be learned.\n', G_ENG),
    r'Applique une topologie FM préréglée (transaction validée, annulable)': (r'Applies a preset FM topology (committed transaction, undoable)', G_ENG),
    r'aucune route FM interne (Engineering › FM Network)': (r'no internal FM route (Engineering › FM Network)', G_ENG), r'pas d\'auto-boucle sur la porteuse': (r'no self-loop on the carrier', G_ENG),
    # F — sûreté et autonomie
    r'PANIC : All Sound Off, désarme le Drone et révoque l\'autorisation des états autonomes': (r'PANIC: All Sound Off, disarms the Drone and revokes the authorization of autonomous states', G_SURETE),
    r'Drone : maintient le gate. Clic = configuration + autorisation explicite ; Panic désarme': (r'Drone: holds the gate. Click = configuration + explicit authorization; Panic disarms', G_SURETE),
    r'États autonomes suspendus (armements ou captures restaurés par le projet, la duplication, un preset ou le Panic) : ':
        (r'Autonomous states suspended (armings or captures restored by the project, duplication, a preset or Panic): ', G_SURETE),
    r'cliquer pour autoriser leur activation dans cette instance': (r'click to authorize their activation in this instance', G_SURETE),
    r'États autonomes suspendus : autoriser leur exécution dans cette instance (action explicite)': (r'Autonomous states suspended: authorize their execution in this instance (explicit action)', G_SURETE),
    r'autorisée': (r'authorized', G_SURETE), r'\nModules armés : ': (r'\nArmed modules: ', G_SURETE),
    r'Master = 0 : contributions continues annulées (sync, Cross Audio et queues non concernés)': (r'Master = 0: continuous contributions cancelled (sync, Cross Audio and tails unaffected)', G_SON),
    # G — Sound Design
    r'Preset courant (* = modifié)': (r'Current preset (* = modified)', G_ENG), r'Bibliothèque de presets (Engineering › Presets / State)': (r'Preset library (Engineering › Presets / State)', G_ENG),
    r'Enregistrer un preset (Engineering › Presets / State)': (r'Save a preset (Engineering › Presets / State)', G_ENG),
    r'Quality : préférence d\'instance/projet (suréchantillonnage), distincte de Clean/Raw': (r'Quality: instance/project preference (oversampling), distinct from Clean/Raw', G_ENG),
    r'Balance audio post-Amp, avant les chaînes ;\nCross Audio (post-chaînes) : Sound Design.': (r'Audio balance post-Amp, before the chains;\nCross Audio (post-chain): Sound Design.', G_SON),
    r'moteur DSP 0.3.3 (verrouillé)': (r'DSP engine 0.3.3 (locked)', G_SON),
    r'A et B dans des domaines différents : l\'ordre A>B / B>A est SANS EFFET (ordre fixe du moteur). ': (r'A and B in different domains: the A>B / B>A order has NO EFFECT (fixed engine order). ', G_SON),
    r'Restriction NON arbitrée (Z-CONTRACT §3 ter).': (r'Restriction NOT arbitrated (Z-CONTRACT §3 ter).', G_SON), r'Même domaine : l\'ordre ': (r'Same domain: the order ', G_SON),
    r' est appliqué.': (r' is applied.', G_SON), r'Un seul emplacement actif : l\'ordre A/B est sans objet.': (r'Only one active slot: the A/B order does not apply.', G_SON),
    r'  Spectral : resynthèse ≤ 1/128 éch. moteur (modulation audio atténuée).': (r'  Spectral: resynthesis ≤ 1/128 engine samples (audio-rate modulation attenuated).', G_SON),
    r'SANS EFFET': (r'NO EFFECT', G_SON), r'DESTRUCTION 1': (r'DESTRUCTION 1', G_SON), r'DESTRUCTION 2': (r'DESTRUCTION 2', G_SON),
    r'après Cross Audio': (r'after Cross Audio', G_SON), r'Niveau audio  (≠ modulation)': (r'Audio level  (≠ modulation)', G_SON),
    r'FORME CUSTOM DU LFO': (r'LFO CUSTOM SHAPE', G_SON), r'Banque active (immuable ; édition : Engineering › Bank Laboratory)': (r'Active bank (immutable; editing: Engineering › Bank Laboratory)', G_SON),
    r'Shape ignoré par Fold, Warp, Mutation': (r'Shape ignored by Fold, Warp, Mutation', G_SON), r'Cross Reset : phases conservées, historiques CROSS purgés (action momentanée)': (r'Cross Reset: phases kept, CROSS history cleared (momentary action)', G_SON),
    r'route absente du réseau (Engineering › Cross Network)': (r'route not in the network (Engineering › Cross Network)', G_SON),
    r'Excitation manuelle des filtres F4 (action momentanée)': (r'Manual excitation of the F4 filters (momentary action)', G_SON),
    r'Capture le contenu Glitch D2 et le spectre Freeze S2 des emplacements actifs (sauvegarde preset/projet)': (r'Captures the Glitch D2 content and the Freeze S2 spectrum of active slots (saved with preset/project)', G_SON),
    r'( WT › balance › [chaîne WT] )  +  ( FM › balance › [chaîne FM] )  ›  Cross Audio (': (r'( WT › balance › [WT chain] )  +  ( FM › balance › [FM chain] )  ›  Cross Audio (', G_SON),
    r')  ›  [chaîne globale]  ›  sortie\nbalance WT/FM post-Amp avant les chaînes  ·  latence déclarée à l\'hôte ': (r')  ›  [global chain]  ›  output\nWT/FM balance post-Amp before the chains  ·  latency reported to the host ', G_SON),
    r' éch.': (r' samples', G_SON), r'Niveau et hauteur': (r'Level and pitch', G_SON), r'WT › opérateurs (phase)': (r'WT › operators (phase)', G_SON),
    r'Bus (somme des opérateurs)': (r'Bus (sum of operators)', G_SON), r'Fréquence WT': (r'WT frequency', G_SON), r'Cross Audio  (post-chaînes)': (r'Cross Audio  (post-chain)', G_SON),
    r'Forme et déclenchement': (r'Shape and trigger', G_SON), r'Aléatoire': (r'Random', G_SON), r'Suiveurs d\'enveloppe': (r'Envelope followers', G_SON),
    # H — accessibilité
    r'Source': (r'Source', G_ACCES), r'Cadence': (r'Rate', G_ACCES), r'Intensité': (r'Intensity', G_ACCES), r'Topologie FM préréglée': (r'Preset FM topology', G_ACCES),
    r'Longueur de cycle à l\'import': (r'Cycle length on import', G_ACCES), r'Cadence Evolve (Hz)': (r'Evolve rate (Hz)', G_ACCES), r'Source de modulation': (r'Modulation source', G_ACCES),
    r'Preset précédent': (r'Previous preset', G_ACCES), r'Zoom': (r'Zoom', G_ACCES), r'Autoriser les états autonomes': (r'Authorize autonomous states', G_ACCES),
    r'Commande directe X/Y du CROSS ; Z = CROSS Master (canal vertical et saisie numérique)': (r'Direct X/Y control of CROSS; Z = CROSS Master (vertical channel and numeric entry)', G_ACCES),
    r'Nom de la macro ': (r'Macro name ', G_ACCES),
    # I — mots d'état hors référentiel
    r'actif': (r'active', G_ETAT), r'inactif': (r'inactive', G_ETAT),
}


# littéraux bruts : l'apostrophe échappée (\') de la table désigne l'apostrophe simple du code source
P = {k.replace("\\'", "'"): (v[0].replace("\\'", "'"), v[1]) for k, v in P.items()}


def main():
    src, dst = sys.argv[1], sys.argv[2]
    rows = [x for x in csv.DictReader(open(src, encoding='utf-8')) if x['langue'] == 'FR']
    out, missing = [], set()
    for x in rows:
        t = x['texte']
        if x['dans_referentiel'] == 'oui':
            out.append([x['fichier'], x['ligne'], x['nature_probable'], t, '(voir R2-CONTROL-LABELS-R1.csv : revue P1 / P2 / P3)', 'Référentiel', ''])
            continue
        if t in P:
            en, g = P[t]
            note = 'chaîne comparée par un test : mettre le test à jour à l\'application' if x['nature_probable'].startswith('identifiant') else ''
            out.append([x['fichier'], x['ligne'], x['nature_probable'], t, en, g, note])
        else:
            missing.add(t)
            out.append([x['fichier'], x['ligne'], x['nature_probable'], t, '', 'À COMPLÉTER', ''])
    with open(dst, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f)
        w.writerow(['fichier', 'ligne', 'nature_probable', 'texte_actuel', 'proposition_anglaise', 'groupe', 'note'])
        w.writerows(out)
    from collections import Counter
    print(f'{len(out)} litteraux FR ; groupes {dict(Counter(o[5] for o in out))} ; sans proposition {len(missing)}')
    for m in sorted(missing):
        print('  MANQUANT :', m[:100])


if __name__ == '__main__':
    main()
