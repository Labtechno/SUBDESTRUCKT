"""ARCH-UI-04-R2-B2-04 (préparation) — revue groupée P2/P3 et plan d'application P1.

Entrées (lecture seule) : docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv (2 214 occurrences, révision R1 LAB-A08) et
docs/ARCH-UI-04-R2/B1-R1-FINAL-ARTISTIC-REFINEMENT/P1-TRACEABILITY.csv (statut géométrique des 324 occurrences P1).
Sorties (dossier donné) :
  B2-04-P2P3-TRACEABILITY.csv  les 1 890 occurrences P2/P3, chacune rattachée à une catégorie (sept catégories du brief
                               §9.4), à une famille sémantique (transformation libellé actuel -> proposé) et à ses
                               signaux (ambiguïté, largeur) ;
  B2-04-P2P3-FAMILIES.csv      une ligne par famille sémantique : occurrences, emplacements, exemples ;
  B2-04-P1-APPLICATION.csv     les 324 occurrences P1 : libellé de production actuel, libellé validé, changement requis,
                               statut géométrique ;
et imprime la synthèse. Aucune proposition n'est appliquée.
Usage : py -3.11 tools/b204_review.py <dossier de sortie>
"""
import collections, csv, pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
OUT = pathlib.Path(sys.argv[1])
OUT.mkdir(parents=True, exist_ok=True)
rows = list(csv.DictReader(open(ROOT / 'docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv', encoding='utf-8-sig')))
REF = next(k for k in rows[0] if k.lstrip('﻿').startswith('R'))
trace = {}
for r in csv.DictReader(open(ROOT / 'docs/ARCH-UI-04-R2/B1-R1-FINAL-ARTISTIC-REFINEMENT/P1-TRACEABILITY.csv', encoding='utf-8-sig')):
    k = next(x for x in r if x.lstrip('﻿').startswith('R'))
    trace[(r[k], r['Emplacement'])] = r

FR = re.compile(r"[àâçéèêëîïôûùüÿœ]|\b(charger|enregistrer|ouvrir|importer|exporter|épingler|aucune?|plage|défaut|cadences?|absente|"
                r"filtre|flux|du|signal|enveloppes?|inactif|refus|actif|armé|réseau|traitements|moteurs?|courbe|états?|sortie|"
                r"entrée|réglages?|bibliothèque|fichier|valeur|ordre|effectif|ajout|route absente)\b", re.I)
NUM = re.compile(r"^[\d\s/.:x×+\-−–…]+([a-zA-Z%°]{0,4})?$")
ARCH = re.compile(r"\b(WT|FM|OP\d|CROSS|BUS|XAUDIO|TZFM|PM|DRONE|AUTONOMY|NEURAL|MACRO|M\d|[NDYS][12]|GL\d|WT\d|FM\d|ZA|ZB)\b")
# décisions fonctionnelles : le libellé proposé change le rôle, l'action ou la portée annoncée (jugement du propriétaire)
FUNCTIONAL = {'bar.open', 'bar.save', 'state.refused', 'eng.matrix.preview', 'sound.tab.mod', 'inspector.stableid', 'inspector.range',
              'inspector.cadence', 'eng.state.drone', 'units.lin', 'units.bip', 'units.pos'}


def norm(s):
    return re.sub(r'\s+', ' ', s.replace('›', '>').replace('→', '>').strip())


def is_subseq(short, long):
    it = iter(long)
    return all(c in it for c in short)


def abbreviation(cur, prop):
    cw, pw = re.findall(r'[A-Z0-9&]+', cur.upper()), re.findall(r'[A-Z0-9&]+', prop.upper())
    if not pw or len(prop) >= len(cur):
        return False
    j = 0
    for p in pw:  # chaque mot proposé abrège un mot actuel, dans l'ordre
        while j < len(cw) and not (cw[j].startswith(p[:1]) and is_subseq(p, cw[j])):
            j += 1
        if j == len(cw):
            return False
        j += 1
    return True


def category(r):
    cur, prop, occ, ref = norm(r['Libellé actuel']), norm(r['Libellé court proposé']), r['Occurrence'], r[REF].split('#')[0]
    if ref in FUNCTIONAL:
        return '6 Décision fonctionnelle'
    if occ == 'Unité' or ref.startswith('units.') or (occ.startswith('Option') and NUM.match(cur)):
        return '3 Format numérique ou unité'
    if FR.search(cur):
        return '1 Traduction évidente'
    if cur == prop:
        return '7 Exception (inchangé)'
    if cur.upper() == prop.upper():
        return '2 Harmonisation (casse R1)'
    if ARCH.search(prop) and not ARCH.search(cur.upper()) or ('>' in cur and ARCH.search(prop)):
        return '5 Terme propre à l\'architecture'
    if abbreviation(cur, prop):
        return '4 Abréviation'
    return '2 Harmonisation (synonyme ou retrait de préfixe)'


def flags(r):
    f = []
    amb = r["Risque d'ambiguïté"].strip().lower()
    if amb and not amb.startswith('faible'):
        f.append('ambiguïté ' + amb.split(' ')[0].rstrip(' —'))
    adj = r['Ajustement'].strip()
    if adj and not adj.startswith('OK'):
        f.append('largeur : ' + adj)
    if r['Priorité'] == 'P3':
        f.append('P3')
    return ' ; '.join(f)


rest = [r for r in rows if r['Priorité'] != 'P1']
fam = collections.OrderedDict()
out_rows = []
for r in rest:
    cat = category(r)
    key = (cat, norm(r['Libellé actuel']), norm(r['Libellé court proposé']))
    fam.setdefault(key, []).append(r)
    out_rows.append([r[REF], r['Occurrence'], r['Famille graphique'], r['Emplacement'], r['Libellé actuel'], r['Libellé court proposé'],
                     r['Nom complet (Inspector, infobulle)'], r['Priorité'], cat, f'{key[1]} -> {key[2]}', flags(r), r['Budget px log.'],
                     r['Largeur proposée estimée px log.'], r['Marge estimée px']])
with open(OUT / 'B2-04-P2P3-TRACEABILITY.csv', 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f)
    w.writerow(['reference', 'occurrence', 'famille_graphique', 'emplacement', 'libelle_actuel', 'libelle_propose', 'nom_complet', 'priorite',
                'categorie', 'famille_semantique', 'signaux', 'budget_px', 'largeur_estimee_px', 'marge_px'])
    w.writerows(out_rows)
with open(OUT / 'B2-04-P2P3-FAMILIES.csv', 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f)
    w.writerow(['categorie', 'libelle_actuel', 'libelle_propose', 'occurrences', 'references', 'emplacements', 'signaux', 'exemples'])
    for (cat, cur, prop), rs in sorted(fam.items(), key=lambda kv: (kv[0][0], -len(kv[1]), kv[0][1])):
        sig = sorted({flags(r) for r in rs if flags(r)})
        refs = sorted({r[REF].split('#')[0] for r in rs})
        w.writerow([cat, cur, prop, len(rs), len(refs), len({r['Emplacement'] for r in rs}), ' | '.join(sig)[:200], ', '.join(refs[:6])])

# ---------------------------------------------------------------- P1 : plan d'application
p1 = [r for r in rows if r['Priorité'] == 'P1']
with open(OUT / 'B2-04-P1-APPLICATION.csv', 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f)
    w.writerow(['reference', 'occurrence', 'famille_graphique', 'emplacement', 'libelle_production_actuel', 'libelle_valide_R1', 'nom_complet',
                'changement_requis', 'statut_geometrique_macos', 'statut_lexical'])
    for r in p1:
        t = trace.get((r[REF], r['Emplacement']), {})
        chg = 'oui' if norm(r['Libellé actuel']) != norm(r['Libellé court proposé']) else 'non'
        w.writerow([r[REF], r['Occurrence'], r['Famille graphique'], r['Emplacement'], r['Libellé actuel'], r['Libellé court proposé'],
                    r['Nom complet (Inspector, infobulle)'], chg, t.get('Statut géométrique (cible macOS)', '?'), r['Statut']])

# ---------------------------------------------------------------- synthèse
cats = collections.Counter(x[8] for x in out_rows)
print(f'P2/P3 : {len(rest)} occurrences, {len(fam)} familles semantiques')
for c in sorted(cats):
    fs = [k for k in fam if k[0] == c]
    flagged = sum(1 for x in out_rows if x[8] == c and x[10])
    print(f'  {c:52s} {cats[c]:5d} occurrences  {len(fs):4d} familles  signalees {flagged}')
chg = sum(1 for r in p1 if norm(r['Libellé actuel']) != norm(r['Libellé court proposé']))
geo = collections.Counter(trace.get((r[REF], r['Emplacement']), {}).get('Statut géométrique (cible macOS)', '?') for r in p1)
print(f'P1 : {len(p1)} occurrences, changement requis {chg}, statut geometrique macOS {dict(geo)}')
