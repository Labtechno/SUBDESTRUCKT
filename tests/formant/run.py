"""Independent exports. No installation, no writes to the historical tests."""
from hashlib import sha256
from pathlib import Path
import subprocess as sp
import sys

ROOT = Path(__file__).resolve().parents[2]
REF = '145c2eef1bd2eadee7b34f23d03ab5cbabd02c7d'
TREES = {'source': '51b3b0ef1c7dc941644695d57c31fd6a0377c073',
         'plugin': '7e71356ada17bbc4703234684ee377751c5c3ceb'}
RATES = (44100, 48000, 88200, 96000)


def check(ok, where):
    if not ok:
        raise ValueError(where)


def digest(f):
    h = sha256()
    with f.open('rb') as data:
        for chunk in iter(lambda: data.read(1048576), b''):
            h.update(chunk)
    return h.hexdigest()


def manifest(w):
    for folder, tree in TREES.items():
        check(sp.check_output(['git', 'rev-parse', REF+':'+folder], cwd=ROOT, text=True).strip() == tree, folder)
    files = [w/'conditions', w/'bref/CMakeCache.txt',
             w/'bref/SUBDESTRUCKT_artefacts/Release/VST3/SUBDESTRUCKT.vst3/Contents/MacOS/SUBDESTRUCKT']
    for group in ('official', 'inputs', 'legacy', 'variant1', 'variant2', 'variant3', 'variant4',
                  'codec', 'host', 'scenes'):
        files.extend(p for p in (w/group).rglob('*') if p.is_file())
    return ''.join(f'{digest(f)}  {f.relative_to(w)}\n' for f in sorted(files))


def seal(w):
    for folder, glob, n in [('codec', '*.state', 250), ('codec', '*.sdpreset', 250),
                            ('host', '*.blob', 125), ('host', '*.sdpreset', 125),
                            ('legacy/audio', '*.bin', 104), ('legacy/audio/corpus', '*.bin', 84),
                            ('inputs', '*.sdpreset', 7), ('scenes', '*/scenes.bin', 8)]:
        check(len(list((w/folder).glob(glob))) == n, folder)
    for folder in ['legacy/renders'] + ['variant'+str(i) for i in range(1,5)]:
        for pattern in ('*.state', '*.raw'):
            check(len(list((w/folder).glob(pattern))) == 216, folder)
    check(len((w/'host/host.tsv').read_text().splitlines()) == 782+2081+375, 'host inventory')
    proofs = sorted((w/'official').rglob('surete.txt'))
    check(len(proofs) == 4 and sum(f.read_bytes().count(b' SHA256 ') for f in proofs) == 927, 'safety')
    for f in proofs:
        check(digest(f) == ('88f77734eaeaedb6ce1bfeea64ef7901e67d4ad0d1e9632f5cce9d7c31160ca5'
                            if f.parent.name == 't5b' else
                            '228275efcb7bcc47df8f1ddf90358f14689e5d91156c71307d967243b00f10ca'), f)
    for rate in RATES:
        for size in (64,257):
            check((w/'scenes'/f'{rate}-{size}'/'scenes.bin').stat().st_size >= 792*rate*2, rate)
    listing = manifest(w)
    with (w/'section16.sha256').open('x') as out:
        out.write(listing)
    for line in listing.splitlines():
        p = w/line.split('  ',1)[1]
        p.chmod(p.stat().st_mode & ~0o222)
    (w/'section16.sha256').chmod(0o400)
    print('§16', len(listing.splitlines()), digest(w/'section16.sha256'))


def verify(w):
    check(manifest(w) == (w/'section16.sha256').read_text(), 'reference changed')
    print('§16 verified', digest(w/'section16.sha256'))


def bands(w):
    from concurrent.futures import ThreadPoolExecutor
    verify(w)
    w = w/'bands'
    w.mkdir()
    program=w/'Bandes'
    sp.run(['clang++','-std=c++17','-O3','-DNDEBUG','-Wall','-Wextra','-Werror',
            '-I',ROOT/'source', ROOT/'tests/formant/Bandes.cpp','-o',program],check=True)
    def run(pair):
        rate,q=map(str,pair)
        log=w/f'{rate}-{q}.log'
        with log.open('x') as out:
            result=sp.run([program,rate,q],stdout=out,stderr=sp.STDOUT)
        print(log.read_text(),flush=True)
        return result.returncode
    with ThreadPoolExecutor(12) as pool:
        status=list(pool.map(run,((rate,q) for rate in RATES for q in range(3))))
    check(not any(status),status)


if __name__ == '__main__':
    {'seal': seal, 'verify': verify, 'bands': bands}[sys.argv[1]](Path(sys.argv[2]).resolve())
