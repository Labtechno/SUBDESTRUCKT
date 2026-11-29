"""ARCH-UI-04-R2-B2-05 — table de traduction des textes du moteur et du processeur (EC-29 = A), côté interface.

Entrée (versionnée) : docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-05/B2-05-ENGINE-TEXT.csv (séparateur « ; » :
français ; anglais ; statut ; origine). Les lignes « non affiché » sont inventoriées sans traduction.
Sortie : ui/r2/EngineText.inc, une entrée SBD_ENGINE_TEXT("fr", "en") par ligne traduite, dans l'ordre du fichier.
Chaînes : octets non ASCII en échappements octaux. Aucun fichier de source/ ni de plugin/ n'est modifié.

Usage : py -3.11 tools/gen_engine_text.py           (réécrit le fichier)
        py -3.11 tools/gen_engine_text.py --check   (identité octet pour octet ; code 1 sinon)
"""
import csv, pathlib, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
CSV = ROOT / 'docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-05/B2-05-ENGINE-TEXT.csv'
OUT = ROOT / 'ui/r2/EngineText.inc'


def c_str(s):
    out = []
    for b in s.encode('utf-8'):
        if b in (0x22, 0x5C):
            out.append('\\' + chr(b))
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            out.append('\\%03o' % b)
    return '"' + ''.join(out) + '"'


rows = list(csv.reader(open(CSV, encoding='utf-8', newline=''), delimiter=';'))[1:]
lines = ['// Généré par tools/gen_engine_text.py depuis B2-05-ENGINE-TEXT.csv : ne pas modifier à la main.']
n = 0
for fr, en, statut, origine in rows:
    if statut.startswith('non affich'):
        continue
    assert fr and en, (fr, en)
    # le texte français est un fragment littéral du moteur : la séquence « \n » du CSV reste deux caractères
    lines.append(f'SBD_ENGINE_TEXT({c_str(fr)}, {c_str(en)})')
    n += 1
text = '\n'.join(lines) + '\n'
if '--check' in sys.argv:
    cur = OUT.read_text(encoding='utf-8') if OUT.exists() else ''
    print('table des textes du moteur identique' if cur == text else 'table des textes du moteur DIFFERENTE')
    sys.exit(0 if cur == text else 1)
OUT.write_text(text, encoding='utf-8', newline='\n')
print(f'{n} traductions, {len(rows) - n} lignes non affichees')
