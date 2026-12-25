"""mapsize.py MAP [N] [--sym REGEX]: code and data bytes per object file from a wasm-ld map"""
import re,sys,collections
rows=collections.defaultdict(lambda:[0,0]);sec=None;syms=[]
rx=re.compile(sys.argv[sys.argv.index('--sym')+1]) if '--sym' in sys.argv else None
top=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2].isdigit() else 90
for l in open(sys.argv[1],errors='replace'):
    m=re.match(r'\s*(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)( +)(.*)',l)
    if not m: continue
    n=int(m[3],16);body=m[5];ind=len(m[4])
    if ind==1 and body.split()[0] in('CODE','DATA','ELEM','TYPE','IMPORT','EXPORT'): sec=body.split()[0];continue
    if sec not in('CODE','DATA'): continue
    m2=re.match(r'(\S+?):\((.*)\)$',body)
    if m2 and not body.startswith('.'):
        f=re.sub(r'.*?/native/|CMakeFiles/','',m2[1]); f=re.sub(r'.*/(lib[\w.+-]+\.a)',r'\1',f)
        rows[f][sec=='DATA']+=n
        syms.append((n,sec,f,m2[2]))
if rx:
    for s in sorted((s for s in syms if rx.search(s[2]) or rx.search(s[3])),reverse=True)[:top]: print(*s)
else:
    print('total',sum(r[0] for r in rows.values()),sum(r[1] for r in rows.values()))
    for f,(c,d) in sorted(rows.items(),key=lambda x:-sum(x[1]))[:top]: print(f'{c:8}{d:8}  {f}')
