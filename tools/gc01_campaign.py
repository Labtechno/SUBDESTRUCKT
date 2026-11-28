"""ARCH-UI-04-R2-B2 — GC-01 : analyse d'une campagne comparative ciblée (CE-B2-10).

Lit un dossier de run alterné (gc01-summary-ref-*.csv et gc01-summary-cur-*.csv, même banc, même méthodologie que
tools/gc01_compare.py) et publie, pour chaque série des seuils GS-01 et GS-06 (et, pour information, GS-02 et GS-05) :
  - la mesure de chaque exécution (référence et courant, dans l'ordre d'alternance) ;
  - la dispersion interne de chaque côté et le bruit A/A de la même série (--aa=<dossier A/A>) ;
  - le rapport des médianes, le rapport garanti min(courant) / max(référence) et le rapport extrême
    max(courant) / min(référence) ;
  - une classification :
      DEPASSEMENT REPRODUCTIBLE  chaque exécution courante dépasse le seuil face à chaque exécution de référence ;
      DANS LE SEUIL              chaque exécution courante reste dans le seuil face à chaque exécution de référence ;
      NON CONCLUANT              les appariements chevauchent le seuil.
Verdict d'un seuil : ECHEC si une série est en DEPASSEMENT REPRODUCTIBLE ; PASS si toutes sont DANS LE SEUIL ;
NON CONCLUANT sinon. Les parties absolues (11,1 ms, 16,7 ms) exigent la machine physique M3 : jamais jugées ici.

Usage : py -3.11 tools/gc01_campaign.py <dossier du run> [<csv de sortie>] [--aa=<dossier A/A>]
"""
import csv, glob, pathlib, statistics, sys

aa_dir = next((pathlib.Path(a.split('=', 1)[1]) for a in sys.argv[1:] if a.startswith('--aa=')), None)
args = [a for a in sys.argv[1:] if not a.startswith('--aa=')]
d = pathlib.Path(args[0])
out_csv = pathlib.Path(args[1]) if len(args) > 1 else None


def load(prefix, base):
    runs = []
    for f in sorted(glob.glob(str(base / f'gc01-summary-{prefix}-*.csv')), key=lambda p: int(pathlib.Path(p).stem.rsplit('-', 1)[1])):
        runs.append((pathlib.Path(f).stem.replace('gc01-summary-', ''),
                     {(r['metric'], r['scenario']): r for r in csv.DictReader(open(f, encoding='utf-8'), delimiter=';')}))
    return runs


ref, cur = load('ref', d), load('cur', d)
assert ref and cur, 'run non alterne (ref-* et cur-* attendus)'
aa_ref, aa_cur = (load('ref', aa_dir), load('cur', aa_dir)) if aa_dir else ([], [])

# séries jugées : (seuil, mesure, filtre de scénario, champ, limite)
SERIES = [
    ('GS-01', 'GP-01', lambda s: True, 'median', 1.5),
    ('GS-06', 'GP-07', lambda s: True, 'p95', 1.5),
    ('GS-06', 'GP-06', lambda s: not s.endswith('-info'), 'p95', 1.5),
    ('GS-02 (info)', 'GP-02', lambda s: s.endswith('total'), 'p95', 1.5),
    ('GS-05 (info)', 'GP-05', lambda s: s == 'surcout-editeur', 'median', 1.25),
]


def values(runs, key, field):
    return [float(R[key][field]) for _, R in runs if key in R and R[key].get(field) not in (None, '')]


def aa_dev(key, field):
    if not aa_ref:
        return None
    a, b = values(aa_ref, key, field), values(aa_cur, key, field)
    if not a or not b or statistics.median(a) <= 0:
        return None
    return abs(statistics.median(b) / statistics.median(a) - 1.0)


rows = []
for gs, metric, filt, field, limit in SERIES:
    keys = [k for _, R in ref[:1] for k in R if k[0] == metric and filt(k[1])]
    for k in keys:
        rv, cv = values(ref, k, field), values(cur, k, field)
        if len(rv) != len(ref) or len(cv) != len(cur) or min(rv) <= 0:
            continue
        mr, mc = statistics.median(rv), statistics.median(cv)
        guaranteed, extreme = min(cv) / max(rv), max(cv) / min(rv)
        disp = max(max(rv) / min(rv) - 1.0, max(cv) / min(cv) - 1.0 if min(cv) > 0 else 0.0)
        noise_aa = aa_dev(k, field)
        if guaranteed > limit:
            cls = 'DEPASSEMENT REPRODUCTIBLE'
        elif extreme <= limit:
            cls = 'DANS LE SEUIL'
        else:
            cls = 'NON CONCLUANT'
        rows.append(dict(seuil=gs, metric=metric, scenario=k[1], field=field, limit=limit, ref=rv, cur=cv, med_ref=mr, med_cur=mc,
                         ratio=mc / mr, garanti=guaranteed, extreme=extreme, dispersion=disp, bruit_aa=noise_aa, classe=cls))

print('GC-01 campagne ciblee (CE-B2-10) : %s ; %d execution(s) reference, %d execution(s) courant ; VM : comparatif, NON certifiant'
      % (d.name, len(ref), len(cur)))
print('ordre : ' + ', '.join(l for l, _ in ref) + ' / ' + ', '.join(l for l, _ in cur) + (f' ; bruit A/A : {aa_dir.name}' if aa_dir else ''))
for gs in dict.fromkeys(r['seuil'] for r in rows):
    sel = [r for r in rows if r['seuil'] == gs]
    rep = [r for r in sel if r['classe'] == 'DEPASSEMENT REPRODUCTIBLE']
    nc = [r for r in sel if r['classe'] == 'NON CONCLUANT']
    verdict = 'ECHEC' if rep else ('NON CONCLUANT' if nc else 'PASS')
    if gs.endswith('(info)'):
        verdict = 'INFORMATION'
    print(f'\n{gs} : {verdict} ({len(sel)} series ; depassement reproductible {len(rep)}, non concluant {len(nc)}, dans le seuil {len(sel) - len(rep) - len(nc)})')
    for r in sorted(sel, key=lambda r: -r['ratio'])[:12]:
        print('  %-40s %-6s ratio %.2f  garanti %.2f  extreme %.2f  dispersion %.2f  A/A %s  %-25s ref [%s] cur [%s]'
              % (r['scenario'], r['field'], r['ratio'], r['garanti'], r['extreme'], r['dispersion'],
                 'n/a' if r['bruit_aa'] is None else '%.2f' % r['bruit_aa'], r['classe'],
                 ' '.join('%.2f' % v for v in r['ref']), ' '.join('%.2f' % v for v in r['cur'])))
if out_csv:
    with open(out_csv, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, delimiter=';')
        n_r, n_c = len(ref), len(cur)
        w.writerow(['seuil', 'metric', 'scenario', 'field', 'limite'] + [l for l, _ in ref] + [l for l, _ in cur] +
                   ['mediane_ref', 'mediane_cur', 'ratio', 'garanti', 'extreme', 'dispersion', 'bruit_aa', 'classe'])
        for r in rows:
            w.writerow([r['seuil'], r['metric'], r['scenario'], r['field'], r['limit']] + ['%.4f' % v for v in r['ref']] +
                       ['%.4f' % v for v in r['cur']] + ['%.4f' % r['med_ref'], '%.4f' % r['med_cur'], '%.4f' % r['ratio'],
                                                          '%.4f' % r['garanti'], '%.4f' % r['extreme'], '%.4f' % r['dispersion'],
                                                          '' if r['bruit_aa'] is None else '%.4f' % r['bruit_aa'], r['classe']])
