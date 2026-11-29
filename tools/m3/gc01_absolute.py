"""ARCH-UI-04-R2-B2-07 — GC-01 : parties ABSOLUES des seuils, sur machine physique (PERF-M3 ; DB2-01 : M3 de base).
Lit les gc01-summary-cur-*.csv d'un dossier de campagne et prend, pour chaque série, la médiane des exécutions du
binaire courant. Seuils enregistrés avant mesure (B2-00-ADDENDUM.md §4 ; DB2-12, clause A-2) :
  GS-01-ABS : GP-01, ENG-0, ENG-3 et ENG-8 à 75, 100 et 150 %, médiane <= 33 ms (deux images à 60 Hz) ;
  GS-02     : GP-02 PERF-dynamique-total, p95 <= 11,1 ms (un tiers du cycle de 30 Hz) ;
  GS-06     : GP-07 (interaction directe : glisser d'un NEXUS, traitement et rendu local), p95 <= 16,7 ms ;
              GP-06 (redimensionnement) rapporté pour information.
Le statut n'est certifiant que sur un M3 de base (« processeur : Apple M3 » dans machine.txt) ; ailleurs il est
COMPLÉMENTAIRE (Mac) ou ESSAI (autre système). Bibliothèque standard seule.
Usage : python3 tools/m3/gc01_absolute.py <dossier de campagne> <machine.txt>
"""
import csv, glob, pathlib, statistics, sys

d = pathlib.Path(sys.argv[1])
machine = pathlib.Path(sys.argv[2]).read_text(encoding='utf-8') if len(sys.argv) > 2 else ''
cpu = next((l.split(':', 1)[1].strip() for l in machine.splitlines() if l.startswith('processeur')), '')
darwin = 'macOS' in machine
scope = 'CERTIFIANT (M3 de base)' if cpu == 'Apple M3' else ('COMPLEMENTAIRE, non certifiant (' + (cpu or '?') + ')' if darwin else 'ESSAI (pas un Mac)')

runs = []
for f in sorted(glob.glob(str(d / 'gc01-summary-cur-*.csv'))):
    runs.append({(r['metric'], r['scenario']): r for r in csv.DictReader(open(f, encoding='utf-8'), delimiter=';')})
if not runs:
    print('aucune execution courante (gc01-summary-cur-*.csv)')
    sys.exit(1)


def med(metric, scen, field):
    v = [float(R[(metric, scen)][field]) for R in runs if (metric, scen) in R]
    return (statistics.median(v), v) if v else (None, [])


print(f'gc01_absolute v1 ; {len(runs)} execution(s) courante(s) ; portee : {scope}')
rows, worst = [], {}


def judge(gs, metric, scen, field, limit, info=False):
    m, v = med(metric, scen, field)
    if m is None:
        st = 'NON EXECUTE'
    elif info:
        st = 'INFORMATION'
    else:
        st = 'PASS' if m <= limit else 'ECHEC'
    rows.append((gs, metric, scen, field, m, limit, st, v))
    if not info and m is not None:
        worst.setdefault(gs, []).append(st)


for view in ('ENG-0', 'ENG-3', 'ENG-8'):
    for z in (75, 100, 150):
        judge('GS-01-ABS', 'GP-01', f'{view}@{z}', 'median', 33.0)
judge('GS-02', 'GP-02', 'PERF-dynamique-total', 'p95', 11.1)
judge('GS-06', 'GP-07', 'NEXUS-glisser-traitement+rendu', 'p95', 16.7)
for size in ('1080x700', '1440x900', '1920x1200', '2560x1440'):
    judge('GS-06 (info)', 'GP-06', size, 'p95', 16.7, info=True)

for gs, metric, scen, field, m, limit, st, v in rows:
    vals = ' '.join(f'{x:.2f}' for x in v)
    print(f'{gs:13} {st:12} {metric} {scen:32} {field:6} mediane des executions {m if m is None else round(m, 3)} ms (limite {limit} ms) [{vals}]')
for gs in ('GS-01-ABS', 'GS-02', 'GS-06'):
    s = worst.get(gs, [])
    overall = 'NON EXECUTE' if not s else ('ECHEC' if 'ECHEC' in s else 'PASS')
    print(f'SYNTHESE {gs} : {overall} ({scope})')
