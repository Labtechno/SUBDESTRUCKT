from pathlib import Path
import gzip, hashlib, shutil
import sys
import struct
assert __debug__
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
dest=Path("resultats")
dest.mkdir()
counts=[0]*8
unequal=0
first={}
files=sorted(p for p in Path("observe-traces").glob("*.tsv") if p.name[0] in "cr")
assert len(files)==34
with (dest/"bilan.tsv").open('w') as log, (dest/"SHA256SUMS").open('w') as sums:
    print("scene\tcanal\ttrames\tentrees_identiques\tchaines\tA_B_produit\tC_temoin\tB_temoin_produit\tpremier_x\tpremier_x1\tpremier_y1\tpremier_double\tpremier_float32\tecarts_float32",file=log)
    for p in files:
        scene=p.stem
        bad_case=scene=="coupure-44100-Source-B"
        before=[[-1]*5 for _ in range(2)]
        stat=[[0]*6 for _ in range(2)]
        nrows=0
        with p.open('rb') as raw:
            header=raw.readline().strip().split(b'\t')
            assert len(header)==39
            for line in raw:
                v=line.rstrip().split(b'\t')
                i,h=divmod(nrows,2)
                assert len(v)==39 and int(v[0])==i and v[1]==[b'G',b'D'][h]
                nrows+=1
                results=[v[3]==v[8]==v[34],v[35]==b'1',
                         v[3:8]==v[13:18]==v[18:23] and v[36]==b'1',
                         v[8:13]==v[23:28] and v[37]==b'1',
                         v[3:8]==v[28:33] and v[38]==b'1']
                for j,test in enumerate(results):
                    stat[h][j]+=int(test)
                    if not test: first.setdefault(j,(scene,h,i,v[3],v[8]))
                for j in range(5):
                    if v[3+j]!=v[8+j] and before[h][j]<0:
                        before[h][j]=i
                        if bad_case: print(scene, v[1].decode(),header[3+j].decode(),i,v[3+j].decode(),v[8+j].decode())
                if v[7]!=v[12]:
                    stat[h][5]+=1
                    unequal+=1
                if i==8488 and bad_case:
                    print('8488',v[1].decode(),*[v[j].decode() for j in (7,12,17,22,27,32)])
                    counts[7]+=int(v[7]==v[17]==v[22]==v[32]==b'0x363782e5' and v[12]==v[27]==b'0x363782e4')
        assert nrows==2*14336
        zipped=dest/(p.name+".gz")
        with p.open('rb') as raw, gzip.GzipFile(filename=str(zipped),mode="wb",mtime=0,compresslevel=5) as f:
            shutil.copyfileobj(raw,f)
        assert hashlib.sha256(gzip.decompress(zipped.read_bytes())).hexdigest()==sha(p)
        print(sha(zipped),zipped.name,sep="  ",file=sums)
        for h in range(2):
            print(scene,"GD"[h],14336,*stat[h][:5],*before[h],stat[h][5],sep="\t",file=log)
            counts[0]+=14336
            for j in range(6): counts[j+1]+=stat[h][j]
            if bad_case: assert before[h][4]==8488
print("Trames, entrees, etats, A=B=produit, C=temoin, B_temoin=produit, ecarts initiaux, 8488 conformes :",*counts)
print("Premiers refus :",first)
print("SHA256SUMS",sha(dest/"SHA256SUMS"))
if counts != [974848]*6+[2,2] or first or unequal!=2: sys.exit(1)
