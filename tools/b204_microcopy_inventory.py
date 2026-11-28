"""ARCH-UI-04-R2-B2-04 (préparation) — inventaire de la microcopie de production hors référentiel de libellés.

Relève les littéraux de chaîne de ui/ (hors tables générées ui/r2/*.inc) et classe chacun :
  - langue : FR (accents ou mots français courants), EN, NEUTRE (symboles, nombres, unités, identifiants) ;
  - nature probable d'après l'appel qui le reçoit : infobulle, texte affiché, titre ou source HUD, accessibilité, journal
    interne / identifiant technique (non affiché) ;
  - couverture : présent comme « Libellé actuel » du référentiel R2-CONTROL-LABELS-R1.csv (alors traité par la revue
    P1 / P2 / P3) ou hors référentiel (microcopie à traiter par la revue groupée de microcopie).
Usage : py -3.11 tools/b204_microcopy_inventory.py <csv de sortie>
"""
import csv, pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
LIT = re.compile(r'(u8\(|fromUTF8\()?"((?:[^"\\]|\\.)*)"')
FR_WORDS = re.compile(r"\b(le|la|les|des|du|une|un|et|ou|aucun|aucune|sans|avec|pour|sur|dans|par|est|sont|plage|défaut|valeur|"
                      r"charger|enregistrer|ouvrir|importer|exporter|épingler|fichier|bibliothèque|réglage|moteur|sortie|entrée|"
                      r"capture|captures|armé|armée|actif|active|inactif|refus|autoriser|autorisation|révoquer|non|oui|mesure|"
                      r"crête|source|cadence|cadences|indicatif|seulement|jamais|toujours|appris|apprendre|clic|double|glisser|"
                      r"molette|saisie|retour|réinitialiser|menu|liste|onglet|espace|zoom|fenêtre|réseau|enveloppe|enveloppes|"
                      r"filtre|flux|signal|ordre|destruction|traitements|modulation|courbe|état|états|notes|note|gel|gelé)\b", re.I)
CALL = re.compile(r'(setTooltip|setText|setButtonText|setCaption|setTitle|setHelpText|setDescription|drawText|drawFittedText|'
                  r'setTabs|addItem|setOptionLabels|title|source|value|unit|rows|label|setName|showMessage|AlertWindow|'
                  r'DBG|jassert|std::printf|fprintf|Logger|logMessage|getEnvironmentVariable|startsWith|contains|'
                  r'paramSpec|stableId|ids::|action:|state:|nav:)', re.I)


def lang(s):
    t = s.replace('\\n', ' ')
    if not re.search(r'[A-Za-zÀ-ÿ]', t):
        return 'NEUTRE'
    if re.search(r'[àâçéèêëîïôûùüÿœÀÂÇÉÈÊËÎÏÔÛÙÜŒ]', t) or FR_WORDS.search(t):
        return 'FR'
    if re.fullmatch(r'[A-Za-z0-9_.:/\-#%+]+', t) and ('.' in t or '_' in t or ':' in t):
        return 'NEUTRE'
    return 'EN'


def nature(code, s):
    m = CALL.findall(code)
    k = ' '.join(x.lower() for x in m)
    if any(x in k for x in ('dbg', 'jassert', 'printf', 'logger', 'logmessage', 'getenvironmentvariable')):
        return 'interne (non affiche)'
    if any(x in k for x in ('stableid', 'paramspec', 'ids::', 'action:', 'state:', 'nav:', 'startswith', 'contains')):
        return 'identifiant ou comparaison (non affiche)'
    if 'settooltip' in k:
        return 'infobulle'
    if 'settitle' in k or 'sethelptext' in k or 'setdescription' in k:
        return 'accessibilite'
    if 'source' in k:
        return 'source HUD'
    if 'title' in k:
        return 'titre'
    return 'texte affiche'


labels = set()
for r in csv.DictReader(open(ROOT / 'docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv', encoding='utf-8-sig')):
    labels.add(r['Libellé actuel'].strip().lower())

rows = []
for p in sorted(list((ROOT / 'ui').glob('*.cpp')) + list((ROOT / 'ui').glob('*.h')) + list((ROOT / 'ui' / 'r2').glob('*.cpp'))):
    for i, line in enumerate(p.read_text(encoding='utf-8').splitlines(), 1):
        code = line.split('//')[0]
        if code.strip().startswith('#include'):
            continue
        for m in LIT.finditer(code):
            s = m.group(2)
            if len(s.strip()) < 2:
                continue
            L = lang(s)
            if L == 'NEUTRE':
                continue
            n = nature(code, s)
            covered = s.strip().lower() in labels
            rows.append([str(p.relative_to(ROOT)).replace('\\', '/'), i, n, L, 'oui' if covered else 'non', s])

out = pathlib.Path(sys.argv[1])
with open(out, 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f)
    w.writerow(['fichier', 'ligne', 'nature_probable', 'langue', 'dans_referentiel', 'texte'])
    w.writerows(rows)
from collections import Counter
print(f'{len(rows)} litteraux textuels ; par langue {dict(Counter(r[3] for r in rows))}')
print('par nature et langue :')
for k, v in sorted(Counter((r[2], r[3]) for r in rows).items()):
    print(f'  {k[0]:42s} {k[1]:3s} {v}')
print('hors referentiel, affiches :', sum(1 for r in rows if r[4] == 'non' and not r[2].startswith(('interne', 'identifiant'))))
