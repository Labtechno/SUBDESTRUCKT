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


def calibration(w):
    """F2-only ceilings. Emit integer hundredths of dB for the two independent tables."""
    from math import floor,log10
    from collections import defaultdict
    limits=defaultdict(list)
    for rate in RATES:
        for q in range(3):
            def rows(group,label,expected):
                lines=[s.split() for s in (w/f'{group}-{rate}-{q}.txt').read_text().splitlines()
                       if s.startswith(label+' ')]
                check(len(lines)==expected,(group,rate,q))
                return lines
            for line in rows('fit','ceiling',720):
                _,a,r,m,width,init,excite=line
                key=(int(a),float(r))
                limits[key].extend([(float(init),'Init',rate,q,m,width),
                                    (float(excite),'excite',rate,q,m,width)])
            for line in rows('bounds','limit',1568):
                _,a,r,m,width,shift,key,noise,peak,rms=line
                target=limits[int(a),float(r)]
                target.append((float(peak),'noise' if int(noise) else 'saw',rate,q,m,width))
                if not int(noise):
                    target.append((float(rms),'saw RMS',rate,q,m,width,shift,key))
            for line in rows('noteBase','FO-notes',6):
                check(line[-1]=='PASS',line)
                limits[0,.85].append((-20*log10(float(line[-2])),'notes',rate,q,line[3],line[5]))
    with (w/'limits.tsv').open('w') as proof:
        for r in (0.,.20,.60,.85,1.):
            row=[]
            for a in range(15):
                cap=min(limits[a,r]) if r<1 else (0.,'FO-STABLE')
                gain=floor(100*cap[0]) if r<1 else 0
                check(0<=gain<=3600,(a,r,cap))
                print(a,r,gain,*cap,file=proof,sep='\t')
                row.append(gain)
            print('    {'+', '.join(map(str,row))+'},')


def levels(w):
    base = w/'source'
    check(digest(base/'dsp/Filters.cpp') == '18beedd223bfddfc9281a5e1a0135ec93d3035da398eaea7f7f692f9521c3b39', 'F2 filters')
    check(digest(base/'dsp/Formant.h') == 'f81e4b3d6311eac808abe8fa868b2a6da252c0907d8131087dc7086591636158', 'F2 bank')
    flags = ['clang++','-std=c++17','-O3','-DNDEBUG','-DFO_LEVEL','-Wall','-Wextra',
             '-Werror','-Wno-unused-function','-Wno-unused-variable']
    bench = ROOT/'tests/formant/Bandes.cpp'
    for f in (bench, base/'dsp/Filters.cpp'):
        sp.run(flags+['-I',base,'-Dsbd=frozen','-DFO_RAW','-c',f,'-o',w/(f.stem+'.o')],check=True)
    src = ROOT/'source'
    sp.run(flags+['-I',src,bench,src/'dsp/Filters.cpp',src/'core/Parameters.cpp',
                  w/'Bandes.o',w/'Filters.o','-o',w/'levels'],check=True)
    from concurrent.futures import ThreadPoolExecutor
    def grid(pair):
        rate,q = pair
        log = w/f'level-{rate}-{q}.txt'
        with log.open('x') as out:
            result = sp.run([w/'levels',str(rate),str(q)],stdout=out,stderr=sp.STDOUT)
        rows = [r for r in log.read_text().splitlines() if r.startswith('FO-level ')]
        bad = sum(r.endswith(' FAIL') for r in rows)
        check(len(rows)==2304 and sum(r.endswith(' PASS') for r in rows)+bad==2304, log)
        check(result.returncode == (2 if bad else 0), log)
        print(log,len(rows),'FAIL',bad,flush=True)
        return bad
    with ThreadPoolExecutor(max_workers=6) as pool:
        failures = sum(pool.map(grid, [(r,q) for r in RATES for q in range(3)]))
    check(not failures, f'{failures} FAIL / 27648')


def supplement(w):
    """Run after levels(), against the same candidate and frozen objects."""
    from concurrent.futures import ThreadPoolExecutor
    flags=['clang++','-std=c++17','-O3','-DNDEBUG','-I',ROOT/'source']
    bench=ROOT/'tests/formant/Bandes.cpp'
    sp.run(flags+['-DFO_LEVEL','-DFO_EXTRA',bench,ROOT/'source/dsp/Filters.cpp',
                  ROOT/'source/core/Parameters.cpp',w/'Bandes.o',w/'Filters.o','-o',w/'extra'],check=True)
    sp.run(flags+['-DFO_DYNAMIC','-DFO_MOTION',bench,w/'build/libsubdestruckt_core.a',
                  '-o',w/'motion'],check=True)
    def run(job):
        name,rate,q=job
        log=w/f'{name}-{rate}-{q}.txt'
        with log.open('x') as out:
            result=sp.run([w/name,str(rate),str(q)],stdout=out,stderr=sp.STDOUT)
        verdicts=[s.split()[-1] for s in log.read_text().splitlines() if s.startswith(name+' ')]
        expected=468 if name=='extra' else 24
        bad=verdicts.count('FAIL')
        check(verdicts.count('PASS')+bad==expected and result.returncode==(2 if bad else 0),log)
        print(name,rate,q,len(verdicts),'FAIL',bad,flush=True)
        return bad
    with ThreadPoolExecutor(6) as pool:
        result=list(pool.map(run,((name,r,q) for name in ('motion','extra') for r in RATES for q in range(3))))
    check(not any(result),result)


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


def renders(w):
    from concurrent.futures import ThreadPoolExecutor
    import tempfile
    verify(w)
    build = Path(sys.argv[3]).resolve()
    root = Path(tempfile.mkdtemp(prefix='f2-renders-',dir=w))
    print(root,flush=True)
    def run(job):
        rate, block, move = job
        name = f'{rate}-{block}'
        dest = root/(name+('-motion' if move else '-fixed'))
        sp.run([build/'fo_Rendus',dest,str(rate),str(block)]+(['moving'] if move else []),check=True)
        a = w/'scenes'/name/'scenes.bin'
        b = dest/'scenes.bin'
        def mismatch(left,right):
            if left==right: return None
            return next((i for i,(l,r) in enumerate(zip(left,right)) if l!=r),min(len(left),len(right)))
        with a.open('rb') as prior, b.open('rb') as now:
            offset = 0
            while True:
                left,right = prior.read(1048576),now.read(1048576)
                where=mismatch(left,right)
                if where is not None:
                    raise ValueError(f'{dest.name} byte {offset+where}')
                if not left: break
                offset += len(left)
        if rate==44100 and block==64 and not move:
            import struct
            # int32 scene, quality, bool offline, int32 latency, size_t state.
            with b.open('rb') as f:
                f.seek(9)
                latency,n=struct.unpack('<iQ',f.read(12))
                f.seek(n,1)
                length,events=struct.unpack('<ii',f.read(8))
                check(events==0 and length==64 and latency>0,'negative control header')
                sample=f.tell()
            with b.open('rb') as f: original=f.read(sample+8)
            for pos in (9,sample):
                copy=bytearray(original)
                if pos==9: struct.pack_into('<i',copy,9,latency+1)
                else: copy[pos]^=1
                check(mismatch(original,copy)==pos,'negative')
                print('negative rejected, offset',pos,flush=True)
        print(dest.name,offset,'bytes PASS',flush=True)
    with ThreadPoolExecutor(6) as pool:
        list(pool.map(run,((r,b,m) for r in RATES for b in (64,257) for m in (False,True))))
    verify(w)


def legacy(w):
    import runpy
    import tempfile
    verify(w)
    build = Path(sys.argv[3]).resolve()
    new = Path(tempfile.mkdtemp(prefix='legacy-f2-',dir=w))
    print(new,flush=True)
    old = w/'legacy'
    runpy.run_path(str(ROOT/'tests/trajets/run.py'))['freeze'](build, ROOT, new/'base', w/'inputs')
    types = {'flt.'+ch+'.type' for ch in ('wt','fm','gl')}
    extra = ['flt.'+ch+'.'+v for ch in ('wt','fm','gl') for v in ('vowel','shift')]

    def registry(a,b):
        states = a.name=='states.txt'
        x,y = [f.read_bytes().splitlines(keepends=True) for f in (a,b)]
        start = next(i for i,row in enumerate(x) if row.startswith(b'amp.attack ')) if states else 0
        size = 2 if states else 258
        check(x[:start]==y[:start] and x[start+782*size:]==y[start+788*size:], a)
        changed=set()
        for i in range(788):
            j=start+i*size
            before,after=x[j:j+size],y[j:j+size]
            header=0 if states else 257
            key=after[header].decode().split()[int(not states)]
            if i>=782:
                check(key==extra[i-782],key)
                low,high=(0,1) if key.endswith('vowel') else (-12,12)
                if states:
                    check(after[0].split()[-5:]==[b'0x0p+0' if not low else b'-0x1.8p+3',
                          b'0x1p+0' if high==1 else b'0x1.8p+3',b'0x0p+0',b'0',b'1'],key)
                else:
                    check(after[-1].split(b'\t')[4:7]==[b'Float',b'11',b'1'],key)
                choices=None
            elif key in types:
                changed.add(key)
                choices=(4,5)
                line=before[header].replace(b'0x1p+2',b'0x1.4p+2')
                if not states:
                    line=line.replace(b'F4 Modal\n',b'F4 Modal|F5 Formant\n')
                check(line==after[header],key)
            else:
                check(before==after,key)
                continue
            for data,n in ([(before,4),(after,5)] if choices else [(after,None)]):
                samples=data[1].split() if states else data[:-1]
                end=100 if states else 256
                check(len(samples)==end+1,key)
                for k,row in enumerate(samples):
                    point=k/end
                    # JUCE roundToInt on this Mac rounds half-integers to even.
                    target=round(point*n) if n else low+(high-low)*point
                    vals=[float.fromhex(v.decode()) for v in row.split()]
                    check(vals[0]==target if n else abs(vals[0]-target)<1.e-5,(key,k,vals,target))
                    if not states:
                        check(abs(vals[1]-(target/n if n else point))<1.e-6,(key,k,vals))
        check(changed==types,a)

    def compare(first,second):
        def files(root):
            return {p.relative_to(root) for p in root.rglob('*') if p.is_file()}
        check(files(first)==files(second),str(first))
        for f in sorted(files(first)):
            a,b=first/f,second/f
            if f.name=='host.txt':
                left,right=[p.read_bytes().splitlines(keepends=True) for p in (a,b)]
                check(len(left)==2863 and len(right)==2869,'VST3 totals')
                for i,row in enumerate(left):
                    check(row.startswith(f'{i} '.encode()),i)
                    if i in (261,288,315):
                        check(row.endswith(b'Type 5 0 0x0p+0\n'),row)
                        row=row.replace(b'Type 5 ',b'Type 6 ')
                    if i>=782:
                        row=f'{i+6} '.encode()+row.split(b' ',1)[1]
                    check(row==right[i+(6 if i>=782 else 0)],i)
                ids=[1309096244,1306103729,1976016798,1973024283,683839804,680847289]
                for i,id_ in enumerate(ids):
                    chain=['WT','FM','GLOBAL'][i//2]
                    field,default=('Shift','0x1p-1') if i%2 else ('Vowel','0x0p+0')
                    check(right[782+i]==f'{782+i} {id_} FLT {chain} {field} 2147483647 1 {default}\n'.encode(),id_)
            elif f.name in ('REG.tsv','states.txt'):
                registry(a,b)
            else:
                check(a.read_bytes()==b.read_bytes(),str(b))
        print(first.name, len(files(first)), 'files PASS',flush=True)
    for folder in ('renders','audio'):
        compare(old/folder,new/'base'/folder)
    for v in range(1,5):
        d=new/str(v)
        sp.run([build/'trajets_Rendus',ROOT,d,str(v)],check=True)
        compare(w/('variant'+str(v)),d)
    verify(w)

def cpu_exception(tag, verdict, metrics):
    # 0d9a4751. The original judge and its raw FAIL stay visible.
    allowed = {f'96000-{n}-{preset}-V-3{s}M'
               for n in (64, 512) for preset in (0, 1) for s in 'LD'}
    if tag not in allowed or verdict not in ('PASS', 'FAIL valide'):
        return False
    med, p95 = metrics
    check(med['valid'] and p95['valid'] and med['delta'] <= .849216
          and p95['delta'] <= 1.093650, (tag, metrics))
    return verdict == 'FAIL valide'


def cpu(w):
    from time import monotonic
    import platform, itertools, tempfile
    from types import SimpleNamespace
    from statistics import median
    sys.path.insert(0,str(ROOT/'tests/tensor-integration'))
    import compare as judge
    out=Path(tempfile.mkdtemp(prefix='cpu-f2-',dir=w))
    print(out,flush=True)
    ref,build = w/'b16fo',w/'f2dev'
    budget=judge.CpuBudget()
    args=SimpleNamespace(candidate=build,ref=ref,out=out,budget=budget)
    check(platform.system()=='Darwin' and platform.machine()=='arm64','Mac arm64')
    print(judge.cpu_negative(args,out),flush=True)
    cases={}
    for active,rate,n,preset in itertools.product('VA',(48000,96000),(64,512),(0,1)):
        kind='vide' if active=='V' else 'charge'
        tag=f'{rate}-{n}-{preset}-{active}'
        mode=active+'0LFH'
        cases[tag+'-ref']=(rate,n,preset,kind,((ref/'fo_CPU',mode),(build/'fo_CPU',mode)))
        for number,stereo,motion in itertools.product('13','LD','FM'):
            pair=tuple((build/'fo_CPU',active+i+stereo+motion+number) for i in ('0',number))
            cases[tag+'-'+number+stereo+motion]=(rate,n,preset,kind,pair)
    check(len(cases)==144,'cases')
    exceptions = set()
    def extra(tag,attempt,case,deadline):
        # The two sides here intentionally sound different. Check the actual activity
        # and both complete signals before timing. Use the same T5 statistical judge.
        rate,n,preset,kind,pair=case
        root=out/'cpu'/tag/f'essai-{attempt}'
        root.mkdir(parents=True)
        with (root/'journal.txt').open('x') as log:
            def run(side,action,path):
                program,mode=pair[side]
                cmd=[program,mode,str(preset),str(rate),str(n),action,path]
                print(cmd,budget.digest(program),file=log,flush=True)
                start=monotonic()
                r=sp.run(cmd,check=True,timeout=judge.remaining(deadline),capture_output=True,text=True)
                if deadline is None:
                    budget.base+=monotonic()-start
                print(r.stdout,file=log)
            with tempfile.TemporaryDirectory(dir=out) as d:
                paths=[Path(d)/str(k) for k in (0,1)]
                for k,f in enumerate(paths):
                    run(k,'preuve',f)
                    check(f.stat().st_size==2304*n*8,'length')
                    print(digest(f),file=log)
                check(paths[0].read_bytes()!=paths[1].read_bytes(),tag+' inactive')
            series=[[],[]]
            for i in range(7):
                for k in ((0,1) if i%2==0 else (1,0)):
                    path=root/f'{i+1}-{k}.ns'
                    run(k,'mesure',path)
                    stats,_=judge.cpu_series(path,pair[k][1])
                    series[k].append(stats)
                    print(path.name,*stats,file=log,flush=True)
            metrics=judge.cpu_metrics(series,rate,n,kind)
            verdict=judge.cpu_decision(metrics,kind,False)
            absolute=[fn(values)/2000 for side in series for fn,values in
                      zip((median,median,max),zip(*side))]
            pct=[v*rate/(n*10000) for v in absolute]
            row='\t'.join(f'{v:.6f}' for v in absolute+[m['delta'] for m in metrics]+pct)
            print(metrics,verdict,row,file=log)
            try:
                accepted = cpu_exception(tag, verdict, metrics)
            except ValueError as rejected:
                # A guard violation is always a failure. Keep the unrounded
                # evidence and finish the other cases before returning it.
                print('FAIL guard',rejected,file=log)
                failed.append((tag,'FAIL guard',metrics))
            else:
                if accepted:
                    exceptions.add(tag)
            return verdict,row
    pending=list(cases)
    budget.begin()
    failed=[]
    try:
        with (out/'cpu.tsv').open('x') as log:
            for attempt in range(1,7):
                again=[]
                for tag in pending:
                    now=monotonic()
                    deadline=budget.deadline(now,False) if attempt>1 else None
                    judge.remaining(deadline)
                    try:
                        if tag.endswith('-ref'):
                            verdict,row,_=judge.cpu_attempt(args,out,cases[tag],out/'cpu',tag,attempt,
                                                            deadline,'FO-CPU',platform.platform())
                        else:
                            verdict,row=extra(tag,attempt,cases[tag],deadline)
                    finally:
                        if attempt>1:
                            budget.retries+=monotonic()-now
                    print(tag,attempt,verdict,row,sep='\t',file=log,flush=True)
                    if verdict=='invalide' and attempt<6:
                        again.append(tag)
                    elif verdict!='PASS' and tag not in exceptions:
                        failed.append((tag,verdict))
                pending=again
                if not pending:
                    break
    finally:
        budget.control=budget.controls(monotonic())
        print(budget.report(),flush=True)
    check(budget.control<=30 and budget.retries<=570 and budget.negative<=120,'CPU budget')
    check(not failed,failed)
    print('FO-CPU', 144-len(exceptions), 'PASS, accepted FAIL:', sorted(exceptions), flush=True)

if __name__ == '__main__':
    {'supplement':supplement, 'levels':levels, 'calibration':calibration, 'cpu':cpu, 'legacy': legacy, 'seal': seal, 'verify': verify, 'bands': bands, 'renders': renders}[sys.argv[1]](Path(sys.argv[2]).resolve())
