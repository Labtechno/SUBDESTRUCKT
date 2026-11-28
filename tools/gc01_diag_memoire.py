"""ARCH-UI-04-R2-B2 — GC-01 : diagnostic mémoire de DB2-12 (clause A-4), critère enregistré avant mesure
(GC01/README.md §13). Lit les fichiers gc01-summary-diag-*.csv d'un dossier de run (r2b2-evidence.yml, marqueur
[gc01-diag-memoire]) : trois variantes du même binaire, alternées — témoin complet, sans ENG-0/3/8 (grandes montures),
contrôle sans ENG-4/5/6. Écarts = médiane du témoin − médiane de la variante (surcoût mémoire de l'éditeur ouvert, MiB).

Verdict : ATTRIBUÉE si écart(sans 0/3/8) >= 10 MiB et écart(sans 0/3/8) − écart(sans 4/5/6) >= 8 MiB ;
NON ATTRIBUÉE si écart(sans 0/3/8) < 5 MiB ; PARTIELLE sinon.
Usage : python3 tools/gc01_diag_memoire.py <dossier du run>
"""
import csv, glob, pathlib, statistics, sys

d = pathlib.Path(sys.argv[1])


def surcouts(variant):
    v = []
    for f in sorted(glob.glob(str(d / f'gc01-summary-diag-{variant}-*.csv'))):
        for r in csv.DictReader(open(f, encoding='utf-8'), delimiter=';'):
            if r['metric'] == 'GP-05' and r['scenario'] == 'diag-surcout-editeur':
                v.append(float(r['median']))
    return v


full, s038, s456 = surcouts('complet'), surcouts('sans-eng038'), surcouts('sans-eng456')
print('GC-01 diagnostic memoire (DB2-12, clause A-4) :', d.name)
for name, v in (('temoin complet', full), ('sans ENG-0/3/8', s038), ('sans ENG-4/5/6', s456)):
    print(f'  {name:16} surcout editeur (MiB) : ' + (' '.join(f'{x:.2f}' for x in v) if v else 'NON MESURE'))
if not (full and s038 and s456):
    print('verdict : NON EXECUTE (variantes manquantes)')
    sys.exit(0)
if statistics.median(full) <= 0.0:
    print('verdict : NON EXECUTE (memoire residente non mesuree sur cette plateforme)')
    sys.exit(0)
m = statistics.median
e038, e456 = m(full) - m(s038), m(full) - m(s456)
print(f'  ecart sans ENG-0/3/8 : {e038:.2f} MiB ; ecart sans ENG-4/5/6 (controle) : {e456:.2f} MiB')
if e038 >= 10.0 and e038 - e456 >= 8.0:
    verdict = 'ATTRIBUEE aux grandes montures (DB2-12 bascule sur B)'
elif e038 < 5.0:
    verdict = 'NON ATTRIBUEE aux grandes montures (DB2-12 = A maintenu)'
else:
    verdict = 'PARTIELLE (A maintenu provisoirement ; rapport au proprietaire)'
print('verdict :', verdict)
