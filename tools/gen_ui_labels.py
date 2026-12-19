"""ARCH-UI-04-R2-B2 — générateur reproductible du registre d'identifiants de composants et de la table des libellés.

Entrées (versionnées, lecture seule) : docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv (nomenclature R1 figée, LAB-A08) et
docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/B2-04-AMENDMENTS.csv (amendements de la validation groupée B2-04).
Validation (« validé » = 1) : lexique P1 (LAB-A08) et propositions P2 / P3 validées en bloc le 2026-11-28 (DB2-03,
B2-00-ADDENDUM-B2-04-APPLICATION.md §4 : D-1 à D-8, avec les amendements du fichier ci-dessus, qui remplacent le libellé
proposé de leurs références). Chaque amendement doit désigner au moins une occurrence (--check et écriture le vérifient).
Ajouts (R2-C) : docs/ARCH-UI-04-R2/C-PERFORMANCE/C-LABEL-ADDITIONS.csv ajoute des occurrences au référentiel R1, qui reste
figé (aucune ligne de R1 n'est modifiée ni retirée). Un ajout ne crée pas de vocabulaire : sa référence et son libellé
court doivent déjà exister, validés, dans R1 ; seuls la famille graphique et l'emplacement sont nouveaux, et la clé
(référence, famille, libellé actuel) ne doit pas déjà exister. Les ajouts sont émis après les occurrences de R1.
Ajouts (R2-K) : docs/ARCH-UI-04-R2/K-PERFORMANCE-2/K-LABEL-ADDITIONS.csv ajoute les occurrences de la nouvelle PERFORMANCE
(NEXUS Micro, sélecteurs compacts MICRO CHOICE, types de filtre SYNAPTIC). Leur libellé peut être nouveau (ex. ATTACK, L1
RATE) : il est validé par le propriétaire (2026-12-02, tableau des libellés de la nouvelle page, case « Ceux de la nouvelle
page ») ; la référence doit exister dans R1, l'occurrence est une variante d'emplacement, le statut nomme cette validation,
la clé (référence, famille, libellé actuel) ne doit pas déjà exister. Ces ajouts sont validés (validé = 1) par cette décision.
Ajouts (R2-M) : docs/ARCH-UI-04-R2/M-SOUND-DESIGN/M-LABEL-ADDITIONS.csv ajoute les occurrences du nouveau SOUND DESIGN
(NEXUS Micro, sélecteurs compacts MICRO CHOICE), mêmes règles que R2-K ; seules les lignes dont le statut nomme la
validation du propriétaire (« Validé par le propriétaire le … (R2-M ») sont lues, les lignes « Proposé » sont ignorées
(liste préparée avant la décision, sans effet sur la table). Amendements (R2-M) : M-AMENDMENTS.csv remplace le libellé
validé d'une référence (ex. option LOG), même règle de statut.
Ajouts (MM-4) : docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm4/MM4-LABEL-ADDITIONS.csv ajoute les occurrences des nouveaux
paramètres des LFO (lfoN.delay, lfoN.rise, lfoN.smooth, lfoN.oneshot) et des boutons OPTIONS (sound.mod.lfoN.options). Seul
cas où la référence est nouvelle : elle ne doit pas exister dans R1 (nouveau vocabulaire, validé par le propriétaire le
2026-12-04) ; occurrence canonique (paramètre) ou hors registre (bouton) ; seules les lignes dont le statut nomme cette
validation (« Validé par le propriétaire le 2026-12-04 (MM-4 ») sont lues ; clé unique, libellé non vide.
Ajouts (R2-T) : docs/ARCH-UI-04-R2/T-PERFORMANCE-3/T-LABEL-ADDITIONS.csv ajoute les occurrences de la troisième PERFORMANCE
(réglages du type choisi, FLT MIX, MOD TYPE, OP1 à OP4 WAVE, CHAR MODE, FM VOLUME) : variante d'emplacement d'une référence
de R1, ou, pour un paramètre nouveau du moteur (fm.volume), occurrence canonique d'une référence absente de R1 mais
présente au registre des paramètres (source/core/ParamTable.inc) ; seules les lignes dont le statut nomme la validation du
propriétaire (« Validé par le propriétaire le 2026-12-05 (R2-T ») sont lues ; clé unique, libellé non vide.
Ajouts T5 : docs/TENSOR/T5-LABEL-ADDITIONS.csv, liste fermée de la maquette T4. Le type explicite distingue
les navigations des actions, des indicateurs et des textes fixes. Le titre space.tensor ne crée pas de navigation.
Arrêts ciblés : B2-04-HOLDS.csv liste les occurrences validées dont l'application est suspendue jusqu'à l'arbitrage du
propriétaire (validé = 0 dans la table générée : le libellé de production est conservé).
Sorties :
  ui/r2/ComponentIds.inc  identifiants stables non paramétriques (OD-01, règles ID-01..ID-08) : action:<réf>, state:<réf>,
                          nav:<réf>. Les identifiants param:<StableID> se déduisent du registre (703) et ne sont pas listés.
                          Registre en AJOUT SEUL : un identifiant publié n'est jamais retiré ni renommé (--check le vérifie).
  ui/r2/Labels.inc        alias d'affichage : une entrée par occurrence du CSV (référence, occurrence, emplacement, libellé
                          court, nom complet, priorité, validé, famille graphique, libellé de production actuel ; B2-04 : la
                          famille et le libellé actuel identifient l'occurrence à laquelle l'alias validé s'applique).
Chaînes : octets non ASCII en échappements octaux (aucune dépendance à l'encodage du compilateur).

Usage : py -3.11 tools/gen_ui_labels.py           (réécrit les deux fichiers)
        py -3.11 tools/gen_ui_labels.py --check   (identité octet pour octet et ajout seul ; code 1 sinon)
"""
import csv, hashlib, pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
CSV = ROOT / 'docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv'
AMEND = ROOT / 'docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/B2-04-AMENDMENTS.csv'
HOLDS = ROOT / 'docs/ARCH-UI-04-R2/B2-PRODUCTION-INTEGRATION/B2-04/B2-04-HOLDS.csv'
ADDS = ROOT / 'docs/ARCH-UI-04-R2/C-PERFORMANCE/C-LABEL-ADDITIONS.csv'
KADDS = ROOT / 'docs/ARCH-UI-04-R2/K-PERFORMANCE-2/K-LABEL-ADDITIONS.csv'
MADDS = ROOT / 'docs/ARCH-UI-04-R2/M-SOUND-DESIGN/M-LABEL-ADDITIONS.csv'
MAMEND = ROOT / 'docs/ARCH-UI-04-R2/M-SOUND-DESIGN/M-AMENDMENTS.csv'
M_VALIDE = re.compile(r'^Validé par le propriétaire le 2026-\d\d-\d\d.*\(R2-M')
# R2-S (étape 7) : amendements des mots simples d'ENGINEERING (A4 REFERENCE, BEND DOWN), validés le 2026-12-05 à 12 h 15 ;
# lus seulement quand le statut nomme aussi la mise en service de la nouvelle ENGINEERING (« mis en service le … »)
SAMEND = ROOT / 'docs/ARCH-UI-04-R2/S-ENGINEERING/S-AMENDMENTS.csv'
S_VALIDE = re.compile(r'^Validé par le propriétaire le 2026-\d\d-\d\d.*\(R2-S.*mis en service le 2026-\d\d-\d\d')
MM4ADDS = ROOT / 'docs/ARCH-UI-04-R2/N-MISSION-MOTEUR/mm4/MM4-LABEL-ADDITIONS.csv'
MM4_VALIDE = re.compile(r'^Validé par le propriétaire le 2026-12-04 \(MM-4')
TADDS = ROOT / 'docs/ARCH-UI-04-R2/T-PERFORMANCE-3/T-LABEL-ADDITIONS.csv'
T_VALIDE = re.compile(r'^Validé par le propriétaire le 2026-12-05 \(R2-T')
PARAMS = ROOT / 'source/core/ParamTable.inc'
IDS = ROOT / 'ui/r2/ComponentIds.inc'
LAB = ROOT / 'ui/r2/Labels.inc'
CHECK = '--check' in sys.argv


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


rows = list(csv.DictReader(open(CSV, encoding='utf-8-sig')))
REF = next(k for k in rows[0] if k.lstrip('﻿').startswith('R'))
amend = {a['reference']: a['libelle_valide'] for a in csv.DictReader(open(AMEND, encoding='utf-8-sig'))}
m_amend_pending = 0
if MAMEND.exists():  # R2-M : amendements validés par le propriétaire seulement (voir l'en-tête)
    for a in csv.DictReader(open(MAMEND, encoding='utf-8-sig')):
        if M_VALIDE.match(a['statut']):
            amend[a['reference']] = a['libelle_valide']
        else:
            m_amend_pending += 1
s_amend_pending = 0
if SAMEND.exists():  # R2-S : amendements validés et mis en service seulement (voir plus haut)
    for a in csv.DictReader(open(SAMEND, encoding='utf-8-sig')):
        if S_VALIDE.match(a['statut']):
            amend[a['reference']] = a['libelle_valide']
        else:
            s_amend_pending += 1
n_r1 = len(rows)
adds = list(csv.DictReader(open(ADDS, encoding='utf-8-sig')))
for a in adds:  # un ajout reprend une référence et un libellé déjà validés dans R1 : il n'ajoute qu'une forme et un emplacement
    same = [r for r in rows[:n_r1] if r[REF] == a['Référence']]
    assert same, f"ajout sans reference dans R1 : {a['Référence']}"
    assert a['Occurrence'] == "Variante d'emplacement" and '#' not in a['Référence'], f"ajout : variante de commande attendue ({a['Référence']})"
    assert any(r['Libellé court proposé'] == a['Libellé court proposé'] and r['Priorité'] == a['Priorité'] and r['Statut'].startswith('Lexique validé')
               for r in same), f"ajout : libelle non valide dans R1 ({a['Référence']} / {a['Libellé court proposé']})"
    assert a['Statut'].startswith('Lexique validé'), a['Statut']
    assert not any(r[REF] == a['Référence'] and r['Famille graphique'] == a['Famille graphique'] and r['Libellé actuel'] == a['Libellé actuel']
                   for r in rows), f"ajout : occurrence deja presente ({a['Référence']} / {a['Famille graphique']})"
    rows.append({**{k: '' for k in rows[0]}, REF: a['Référence'], **{k: v for k, v in a.items() if k != 'Référence' and k in rows[0]}})
kadds = list(csv.DictReader(open(KADDS, encoding='utf-8-sig')))
K_STATUT = 'Validé par le propriétaire le 2026-12-02 (R2-K'
for a in kadds:  # R2-K : occurrences de la nouvelle PERFORMANCE, libellés validés par le propriétaire (voir l'en-tête)
    assert any(r[REF] == a['Référence'] for r in rows[:n_r1]), f"ajout R2-K sans reference dans R1 : {a['Référence']}"
    assert a['Occurrence'] == "Variante d'emplacement" and '#' not in a['Référence'], f"ajout R2-K : variante de commande attendue ({a['Référence']})"
    assert a['Statut'].startswith(K_STATUT), f"ajout R2-K : statut sans la validation du proprietaire ({a['Référence']})"
    assert a['Libellé court proposé'].strip() != '', a['Référence']
    assert not any(r[REF] == a['Référence'] and r['Famille graphique'] == a['Famille graphique'] and r['Libellé actuel'] == a['Libellé actuel']
                   for r in rows), f"ajout R2-K : occurrence deja presente ({a['Référence']} / {a['Famille graphique']} / {a['Libellé actuel']})"
    rows.append({**{k: '' for k in rows[0]}, REF: a['Référence'], **{k: v for k, v in a.items() if k != 'Référence' and k in rows[0]}, '_k': '1'})
madds, m_pending = [], 0
if MADDS.exists():
    for a in csv.DictReader(open(MADDS, encoding='utf-8-sig')):
        if not M_VALIDE.match(a['Statut']):
            m_pending += 1  # proposé : sans effet tant que le propriétaire n'a pas validé
            continue
        assert any(r[REF] == a['Référence'] for r in rows[:n_r1]), f"ajout R2-M sans reference dans R1 : {a['Référence']}"
        assert a['Occurrence'] == "Variante d'emplacement" and '#' not in a['Référence'], f"ajout R2-M : variante de commande attendue ({a['Référence']})"
        assert a['Libellé court proposé'].strip() != '', a['Référence']
        assert not any(r[REF] == a['Référence'] and r['Famille graphique'] == a['Famille graphique'] and r['Libellé actuel'] == a['Libellé actuel']
                       for r in rows), f"ajout R2-M : occurrence deja presente ({a['Référence']} / {a['Famille graphique']} / {a['Libellé actuel']})"
        madds.append(a)
        rows.append({**{k: '' for k in rows[0]}, REF: a['Référence'], **{k: v for k, v in a.items() if k != 'Référence' and k in rows[0]}, '_k': '1'})
mm4adds, mm4_pending = [], 0
if MM4ADDS.exists():  # MM-4 : nouvelles références (paramètres des LFO, boutons OPTIONS), validées par le propriétaire
    for a in csv.DictReader(open(MM4ADDS, encoding='utf-8-sig')):
        if not MM4_VALIDE.match(a['Statut']):
            mm4_pending += 1
            continue
        assert not any(r[REF] == a['Référence'] for r in rows[:n_r1]), f"ajout MM-4 : reference deja dans R1 ({a['Référence']})"
        assert (a['Occurrence'], a['Famille graphique'] == 'Hors registre') in (('Paramètre (canonique)', False), ('Hors registre', True)) and \
            '#' not in a['Référence'], f"ajout MM-4 : parametre canonique ou bouton hors registre attendu ({a['Référence']})"
        assert a['Libellé court proposé'].strip() != '', a['Référence']
        assert not any(r[REF] == a['Référence'] and r['Famille graphique'] == a['Famille graphique'] and r['Libellé actuel'] == a['Libellé actuel']
                       for r in rows), f"ajout MM-4 : occurrence deja presente ({a['Référence']})"
        mm4adds.append(a)
        rows.append({**{k: '' for k in rows[0]}, REF: a['Référence'], **{k: v for k, v in a.items() if k != 'Référence' and k in rows[0]}, '_k': '1'})
tadds, t_pending = [], 0
if TADDS.exists():  # R2-T : occurrences de la troisième PERFORMANCE, validées par le propriétaire (voir l'en-tête)
    registered = set(re.findall(r'SBD_PARAM\(\w+,\s*"([^"]+)"', PARAMS.read_text(encoding='utf-8')))
    for a in csv.DictReader(open(TADDS, encoding='utf-8-sig')):
        if not T_VALIDE.match(a['Statut']):
            t_pending += 1
            continue
        in_r1 = any(r[REF] == a['Référence'] for r in rows[:n_r1])
        if in_r1:
            assert a['Occurrence'] == "Variante d'emplacement", f"ajout R2-T : variante d'emplacement attendue ({a['Référence']})"
        else:
            assert a['Occurrence'] == 'Paramètre (canonique)' and a['Référence'] in registered, \
                f"ajout R2-T : reference hors R1 qui n'est pas un parametre du registre ({a['Référence']})"
        assert '#' not in a['Référence'] and a['Libellé court proposé'].strip() != '', a['Référence']
        assert '(R2-T)' in a['Emplacement'], f"ajout R2-T : emplacement sans (R2-T) ({a['Référence']})"
        assert not any(r[REF] == a['Référence'] and r['Famille graphique'] == a['Famille graphique'] and r['Libellé actuel'] == a['Libellé actuel']
                       for r in rows), f"ajout R2-T : occurrence deja presente ({a['Référence']} / {a['Famille graphique']} / {a['Libellé actuel']})"
        tadds.append(a)
        rows.append({**{k: '' for k in rows[0]}, REF: a['Référence'], **{k: v for k, v in a.items() if k != 'Référence' and k in rows[0]}, '_k': '1'})
# T5 : figer le préfixe historique avant tout ajout. Les six variantes sont
# les sélecteurs compacts de l'Inspector remplaçant des touches de la vue.
legacy_rows = len(rows)
assert legacy_rows == 2957
t5_csv = ROOT / 'docs/TENSOR/T5-LABEL-ADDITIONS.csv'
prefix = b''.join(t5_csv.read_bytes().splitlines(keepends=True)[:1 + 230])
assert hashlib.sha256(prefix).hexdigest() == '2a3ff846addf7f57c92c78ada0e23636f82fba598ef9a9a9c73a25ad9f7a3c16'
t5 = list(csv.DictReader(open(t5_csv, encoding='utf-8-sig')))
t5b = t5.pop()
t5_params = [next(csv.reader([line[10:-1]], skipinitialspace=True)) for line in PARAMS.read_text(encoding='utf-8').splitlines()
             if line.startswith("SBD_PARAM(Tensor")]
t5_options = [(p[1] + '#' + str(i), lab) for p in t5_params if p[3] == 'ParamType::Choice'
              for i, lab in enumerate(p[-3].split('|'))]
assert len(t5_params) == 47 and len(t5_options) == 104
t5b_param = t5_params.pop()
assert t5b_param[:4] == ['TensorEnabled', 'tensor.enabled', 'TENSOR On/Off', 'ParamType::Bool']
assert [(a['Référence'], a['Nom complet (Inspector, infobulle)']) for a in t5 if a['Type'] == 'param'] == [
    (p[1], p[2]) for p in t5_params]
assert [(a['Référence'], a['Libellé actuel']) for a in t5 if a['Type'] == 'option'] == t5_options
assert [a['Référence'] for a in t5 if a['Type'] == 'variant'] == [p[1] for p in t5_params
    if p[1] in ('tensor.pattern', 'tensor.seed_mode') or p[1].endswith('_polarity')]
assert [sum(a['Type'] == kind for a in t5) for kind in ('action', 'state', 'nav', 'static')] == [54, 5, 10, 5]
assert len(t5) == 230
t5_keys = set()
for a in t5:
    ref, kind, lab, fam = a['Référence'], a['Type'], a['Libellé actuel'], a['Famille graphique']
    title = ref == 'space.tensor'
    assert a['Statut'] == 'T4 V1 validée le 2026-12-15, plan T5 § 5 et § 6' and a['Emplacement'].endswith(' (T5)')
    assert lab.strip() and lab == a['Libellé court proposé'] and a['Nom complet (Inspector, infobulle)']
    assert a['Priorité'] == ('P3' if title else 'P2') and (kind == 'option') == ('#' in ref)
    assert (ref, fam) not in t5_keys and all(r[REF] != ref for r in rows[:legacy_rows]), ref
    t5_keys.add((ref, fam))
    if kind in ('action', 'state', 'nav', 'static'):
        assert (title and kind == 'static' and fam == 'Titre' and lab == 'TENSOR') or (
            ref.startswith('t5.') and fam == 'Hors registre')
    else:
        assert fam in ('NEXUS Micro', 'SYNAPTIC TRACK', 'NEURAL CELL', 'MICRO CHOICE')
        assert kind != 'variant' or (fam == 'MICRO CHOICE' and a['Occurrence'] == "Variante d'emplacement")
        assert kind != 'option' or fam == 'SYNAPTIC TRACK'
    rows.append({**a, REF: ref, '_t5': kind})
# T5b ne crée qu'une occurrence, en fin de table.
assert list(t5b.values()) == [
    'tensor.enabled', 'Paramètre (canonique)', 'NEURAL CELL', 'TENSOR / TRANSPORT (T5b)',
    'TENSOR', 'TENSOR', 'TENSOR On/Off', 'P2', 'Validé par le propriétaire le 2026-12-16 (T5b § 4)', 'param']
assert all(r[REF] != t5b['Référence'] for r in rows)
rows.append({**t5b, REF: t5b['Référence'], '_t5': 'param'})
unused = sorted(set(amend) - {r[REF] for r in rows})
assert not unused, f'amendements sans occurrence : {unused}'
holds = {h['reference'] for h in csv.DictReader(open(HOLDS, encoding='utf-8-sig'))}
unused = sorted(holds - {r[REF] for r in rows})
assert not unused, f'arrets cibles sans occurrence : {unused}'

# Classification explicite des éléments hors registre (ID-02) : un identifiant n'est attribué qu'à un composant que l'on
# teste ou que l'on navigue. Les afficheurs sont des indicateurs (state:) ; les libellés statiques (intitulés d'axe ou de
# ligne, notes, légendes de commandes qui portent déjà param:<StableID>) n'ont pas d'identifiant ; tout le reste de la
# famille « Hors registre » est interactif (bouton, liste, champ, sélecteur) : action:. La famille « État » est le
# vocabulaire des textes d'état (OFF, ON, ARMED...), pas des composants : aucun identifiant.
STATE_REFS = {'bar.peak', 'perf.core.status', 'sound.wtz.order', 'eng.matrix.preview'}
STATIC_REFS = {'perf.core.x-axis', 'perf.core.y-axis', 'perf.auth.armed', 'perf.auth.exec', 'perf.auth.transport', 'perf.fm.index',
               'perf.fm.feedback', 'perf.balance.note', 'eng.matrix.self', 'eng.matrix.port'}


def nav_id(base):  # sound.cross.tab.bus -> nav:sound/cross/bus (schéma nav:<espace>/<groupe>/<outil>)
    return 'nav:' + base.replace('.tab.', '.').replace('.', '/')


ids = []
for r in rows:
    fam = r['Famille graphique']
    base = r[REF].split('#')[0]
    if '_t5' in r:
        kind = r['_t5']
        if kind not in ('action', 'state', 'nav'):
            continue
        ident = nav_id(base) if kind == 'nav' else kind + ':' + base
        assert ident not in ids, ident
    elif fam == 'Hors registre':
        if base in STATIC_REFS:
            continue
        ident = ('state:' if base in STATE_REFS else 'action:') + base
    elif fam == 'Titre' and '.tab.' in base:
        ident = nav_id(base)
    else:
        continue
    if ident not in ids:
        ids.append(ident)
assert STATE_REFS | STATIC_REFS <= {r[REF].split('#')[0] for r in rows if r['Famille graphique'] == 'Hors registre'}
pat = re.compile(r'^(action|state|nav):[a-z0-9][a-z0-9._/-]*$')  # ASCII, indépendant du texte visible (ID-01)
assert all(pat.match(i) for i in ids), [i for i in ids if not pat.match(i)]

head = ('// GÉNÉRÉ par tools/gen_ui_labels.py depuis docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv — ne pas modifier à la main.\n'
        '// Registre en ajout seul des identifiants de composants non paramétriques (OD-01, ID-02 / ID-03).\n')
ids_txt = head + ''.join(f'SBD_UI_COMPONENT_ID({c_str(i)})\n' for i in ids)

lab_txt = ('// GÉNÉRÉ par tools/gen_ui_labels.py depuis docs/ARCH-UI-04-R2/R2-CONTROL-LABELS-R1.csv — ne pas modifier à la main.\n'
           '// SBD_UI_LABEL(référence, occurrence, option, emplacement, libellé court, nom complet, priorité, validé, famille graphique,\n'
           '//              libellé de production actuel)\n'
           '// Suffixe #k du CSV : indice d\'option (0..n-1) pour les options de liste (famille SYNAPTIC TRACK). occurrence : 1 pour\n'
           '// l\'entrée canonique et les textes hors registre, rang (>= 2) pour les variantes d\'emplacement (colonne « Occurrence »).\n'
           '// option = -1 : libellé de commande.\n')
n_valid = 0
variant_rank = {}  # rang des variantes d'emplacement d'une même référence (colonne « Occurrence »), dans l'ordre du CSV
for r in rows:
    ref = r[REF]
    base, suffix = (ref.split('#') + [''])[:2]
    is_option = r['Famille graphique'] == 'SYNAPTIC TRACK' and suffix != ''
    occ = 1 if (is_option or suffix == '') else int(suffix)
    if not is_option and r['Occurrence'] == "Variante d'emplacement":
        variant_rank[base] = variant_rank.get(base, 1) + 1
        occ = variant_rank[base]  # >= 2 : la variante prime sur l'entrée canonique à clé égale (Labels.h)
    opt = int(suffix) if is_option else -1
    # P1 : lexique validé (LAB-A08) ; P2 / P3 : validation groupée B2-04 (DB2-03, addendum §4)
    validated = 1 if (r['Priorité'] == 'P1' and r['Statut'].startswith('Lexique validé')) or r['Priorité'] in ('P2', 'P3') else 0
    if r.get('_k') == '1':
        validated = 1  # R2-K, R2-M, MM-4, R2-T : validé par le propriétaire (fichiers d'ajouts, voir l'en-tête)
    if ref in holds:
        validated = 0  # arrêt ciblé : application suspendue (B2-04-HOLDS.csv)
    n_valid += validated
    label = amend.get(ref, r['Libellé court proposé'])
    lab_txt += 'SBD_UI_LABEL({}, {}, {}, {}, {}, {}, {}, {}, {}, {})\n'.format(c_str(base), occ, opt, c_str(r['Emplacement']),
                                                                               c_str(label), c_str(r['Nom complet (Inspector, infobulle)']),
                                                                               c_str(r['Priorité']), validated, c_str(r['Famille graphique']),
                                                                               c_str(r['Libellé actuel']))

# Préfixes publiés avant T5 et avant T5b, en-têtes compris.
for text, count, signature in (
    (ids_txt, 2 + 74, 'f58b62efe1d0d59b2109daa6cf3650a68d3e9d15ea95332869b7f9d1f46e5f07'),
    (lab_txt, 6 + legacy_rows, '40546268bdf0109122519b67f71d3084d2f213ec94dd40671ff57e0df9d00c5f'),
    (lab_txt, 6 + legacy_rows + len(t5), 'cb83d42812f743627457b76553345220782a84d7785e7508721715fc922bad8c')):
    prefix = ''.join(text.splitlines(keepends=True)[:count])
    assert hashlib.sha256(prefix.encode('utf-8')).hexdigest() == signature, 'préfixe historique modifié'
# U1 A1. Les préfixes ci-dessus sont ceux du catalogue historique intact.
# Seuls l'emplacement et le nom complet peuvent contenir ces libellés.
def envelope_labels(text):
    renamed = {'WT': '1', 'FM': '2', 'AUX1': '3', 'AUX2': '4'}
    result = []
    for line in text.splitlines(keepends=True):
        if line.startswith('SBD_UI_LABEL('):
            fields = line.split('"')
            for i in (3, 7):
                fields[i] = re.sub(r'\bENV (WT|FM|AUX1|AUX2)\b', lambda m: 'ENV ' + renamed[m[1]], fields[i])
            line = '"'.join(fields)
        result.append(line)
    return ''.join(result)


lab_txt = envelope_labels(lab_txt)
assert hashlib.sha256(lab_txt.encode('utf-8')).hexdigest() == '1c91f94571028a6b51dab78e441fd356184157dd69b91a709b3c556ebc2270a2'
# U1 : les variantes sont ajoutées après la vérification intégrale du catalogue A1.
with (ROOT / 'docs/REFONTE-UI/U1-LABEL-ADDITIONS.csv').open(encoding='utf-8', newline='') as stream:
    u1 = list(csv.reader(stream, delimiter=';'))[1:]
assert len(u1) == 100 + 156 + 54 + 402 + 198
assert hashlib.sha256(b''.join((s + '\0').encode() for row in u1[:100] for s in row)).hexdigest() == \
       'e908b21f85913a0f5e18a4522a7112c1feb9b15c06290bca2390bd5e4e8596f3'
assert hashlib.sha256(b''.join((s + '\0').encode() for row in u1[100:256] for s in row)).hexdigest() == '64a46c123abc48ad9bd73a1aa876e1df15fe2d6a8dade692a630a8961292c5f8'
assert hashlib.sha256(b''.join((s + '\0').encode() for row in u1[256:310] for s in row)).hexdigest() == 'b010b916093acaaa55f54185f2369b9fc56c806083b710d9e3bec8a3d3c3372b'
assert hashlib.sha256(b''.join((s + '\0').encode() for row in u1[310:712] for s in row)).hexdigest() == '9345edfee6b28b56cab2cfb241cec46d61268ff1b6f40be345369fa9c1ffe0ee'
assert hashlib.sha256(b''.join((s + '\0').encode() for row in u1[712:] for s in row)).hexdigest() == '089ed39b5abb472400d1cb16497ffe8b7d1697dd44d734c57db6671e878d169c'
u1_keys = set()
for ref, rank, opt, loc, label, full, priority, valid, family, current in u1:
    key = ref, family, int(opt), current
    assert valid == '1' and label and key not in u1_keys and int(rank) >= 1
    u1_keys.add(key)
    if family == 'Titre':
        ident = nav_id(ref)
        assert pat.match(ident) and ident not in ids
        ids.append(ident)
        ids_txt += f'SBD_UI_COMPONENT_ID({c_str(ident)})\n'
    lab_txt += 'SBD_UI_LABEL({}, {}, {}, {}, {}, {}, {}, {}, {}, {})\n'.format(
        c_str(ref), int(rank), int(opt), c_str(loc), c_str(label), c_str(full),
        c_str(priority), int(valid), c_str(family), c_str(current))
assert len(ids) == 151 and sum(int(row[2]) >= 0 for row in u1) == 63 + 106 + 14 + 296 + 159
if CHECK:
    ok = True
    for p, txt in [(IDS, ids_txt), (LAB, lab_txt)]:
        cur = p.read_bytes() if p.exists() else b''
        if cur != txt.encode('utf-8'):
            print(f'DIFFERENT : {p.relative_to(ROOT)}')
            ok = False
    old = re.findall(r'SBD_UI_COMPONENT_ID\("([^"]*)"\)', IDS.read_text(encoding='utf-8')) if IDS.exists() else []
    missing = [i for i in old if i not in ids]
    if missing or old != ids[:len(old)]:
        print('IDENTIFIANTS RETIRES (interdit, ajout seul) :', missing)
        ok = False
    print('identifiants et libelles identiques octet pour octet' if ok else 'ECHEC')
    sys.exit(0 if ok else 1)
IDS.write_bytes(ids_txt.encode('utf-8'))
LAB.write_bytes(lab_txt.encode('utf-8'))
print(f'{len(ids)} identifiants ({sum(i.startswith("action:") for i in ids)} action, {sum(i.startswith("state:") for i in ids)} state, '
      f'{sum(i.startswith("nav:") for i in ids)} nav) ; {len(rows) + len(u1)} libelles dont {len(adds)} ajouts R2-C, {len(kadds)} ajouts R2-K et {len(madds)} ajouts R2-M ({n_valid + len(u1)} valides, '
      f'{len(amend)} amendements, {len(holds)} arrets cibles) ; R2-M en attente de validation : {m_pending} ajouts, {m_amend_pending} amendements ; '
      f'ajouts MM-4 : {len(mm4adds)} (en attente {mm4_pending}) ; ajouts R2-T : {len(tadds)} (en attente {t_pending}) ; '
      f'R2-S en attente de mise en service : {s_amend_pending} amendements. T5 : {len(t5)} ajouts, T5b : 1 ajout, U1 : {len(u1)} ajouts')
