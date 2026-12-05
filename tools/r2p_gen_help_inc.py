# -*- coding: utf-8 -*-
"""R2-P (étape 5, bulles d'aide) : tables des textes des bulles, côté interface.

Entrées (versionnées) : docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv, écrit par tools/r2p_gen_texts.py et relu par le
propriétaire page par page (colonne « statut ») ; R2P-LIGNES.csv, lignes des gestes et lignes d'état validées.
Sorties : ui/r2/HelpTexts.inc, une entrée SBD_HELP_TEXT(référence, famille, nom fr, phrase fr, nom en, phrase en) par
ligne du CSV, dans l'ordre du fichier ; ui/r2/HelpLines.inc, une entrée SBD_HELP_LINE(clé, fr, en) par ligne validée
(« {} » : partie variable). Les textes français restent ainsi hors des sources de ui/ (audits M1-APPLY et MICRO-COLON).
Seules les lignes « validé » sont écrites : une ligne à relire reste hors de la table (rien n'est livré sans validation)
et le script la signale. Chaînes : octets non ASCII en échappements octaux, comme tools/gen_engine_text.py.

Usage : python3 tools/r2p_gen_help_inc.py           (réécrit le fichier)
        python3 tools/r2p_gen_help_inc.py --check   (identité octet pour octet ; code 1 sinon)
"""
import csv, pathlib, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
CSV = ROOT / 'docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv'
OUT = ROOT / 'ui/r2/HelpTexts.inc'
LCSV = ROOT / 'docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv'
LOUT = ROOT / 'ui/r2/HelpLines.inc'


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


def build():
    with open(CSV, encoding='utf-8', newline='') as f:
        rows = list(csv.reader(f, delimiter=';'))
    head, body = rows[0], rows[1:]
    want = ['ref', 'page', 'cadre', 'libellé', 'famille', 'nom (fr)', 'phrase (fr)', 'nom (en)', 'phrase (en)', 'statut']
    if head != want:
        sys.exit('en-tête inattendu : %r' % head)
    seen = set()
    pending = []
    lines = [
        '// GÉNÉRÉ par tools/r2p_gen_help_inc.py depuis docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-TEXTES.csv — ne pas modifier à la main.',
        '// SBD_HELP_TEXT(référence, famille, nom (fr), phrase (fr), nom (en), phrase (en)) : textes validés par le propriétaire.',
    ]
    for r in body:
        ref, fam, nfr, pfr, nen, pen, st = r[0], r[4], r[5], r[6], r[7], r[8], r[9]
        if ref in seen:
            sys.exit('référence en double : ' + ref)
        seen.add(ref)
        if not st.startswith('validé'):
            pending.append(ref)
            continue
        for v in (nfr, pfr, nen, pen):
            if not v.strip() or '\n' in v:
                sys.exit('texte vide ou sur plusieurs lignes : ' + ref)
        lines.append('SBD_HELP_TEXT(%s, %s, %s, %s, %s, %s)' % tuple(c_str(x) for x in (ref, fam, nfr, pfr, nen, pen)))
    if pending:
        print('à relire, hors de la table : ' + ', '.join(pending))
    return '\n'.join(lines) + '\n', len(body) - len(pending)


def build_lines():
    with open(LCSV, encoding='utf-8', newline='') as f:
        rows = list(csv.reader(f, delimiter=';'))
    if rows[0] != ['clé', 'fr', 'en', 'statut']:
        sys.exit('en-tête inattendu : %r' % rows[0])
    out = [
        '// GÉNÉRÉ par tools/r2p_gen_help_inc.py depuis docs/ARCH-UI-04-R2/P-BULLES-AIDE/R2P-LIGNES.csv — ne pas modifier à la main.',
        '// SBD_HELP_LINE(clé, fr, en) : lignes des gestes et lignes d\'état validées par le propriétaire ; « {} » : partie variable.',
    ]
    seen = set()
    for k, fr, en, st in rows[1:]:
        if k in seen:
            sys.exit('clé en double : ' + k)
        seen.add(k)
        if not st.startswith('validé'):
            sys.exit('ligne non validée : %s (%s)' % (k, st))
        if fr.count('{}') != en.count('{}'):
            sys.exit('parties variables différentes : ' + k)
        out.append('SBD_HELP_LINE(%s, %s, %s)' % (c_str(k), c_str(fr), c_str(en)))
    return '\n'.join(out) + '\n', len(rows) - 1


text, n = build()
ltext, ln = build_lines()
if '--check' in sys.argv:
    bad = False
    for path, want, name in ((OUT, text, 'HelpTexts.inc'), (LOUT, ltext, 'HelpLines.inc')):
        cur = path.read_text(encoding='utf-8') if path.exists() else ''
        if cur != want:
            print('ui/r2/%s ne correspond pas à son CSV : relancer tools/r2p_gen_help_inc.py' % name)
            bad = True
    if bad:
        sys.exit(1)
    print('ui/r2/HelpTexts.inc à jour (%d références), ui/r2/HelpLines.inc à jour (%d lignes)' % (n, ln))
else:
    OUT.write_text(text, encoding='utf-8')
    LOUT.write_text(ltext, encoding='utf-8')
    print('ui/r2/HelpTexts.inc écrit (%d références), ui/r2/HelpLines.inc écrit (%d lignes)' % (n, ln))
