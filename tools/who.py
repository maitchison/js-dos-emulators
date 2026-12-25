#!/usr/bin/env python3
"""who.py REGEX: the live functions (build/map2/m.map) of our objects that refer to a demangled symbol matching REGEX"""
import re,subprocess,sys,collections,os
from concurrent.futures import ThreadPoolExecutor
rx=re.compile(sys.argv[1]); B=os.path.expanduser('~/emsdk/upstream/bin/')
live=collections.defaultdict(set); path={}
for l in open('build/map2/m.map',errors='replace'):
    r=re.search(r'(\S+\.o):\((.*)\)\s*$',l)
    if r and '.a(' not in r[1]: live[r[1]].add(r[2])
def one(o):
    p=o if o.startswith('/') else 'build/lite/'+o
    t=subprocess.run([B+'llvm-objdump','-dr',p],capture_output=True,text=True).stdout
    f=None;out=collections.defaultdict(set)
    for l in t.split('\n'):
        m=re.match(r'[0-9a-f]+ <(.*)>:',l)
        if m: f=m[1];continue
        m=re.search(r'R_WASM_\S+\s+(\S+?)(\+\S+)?$',l)
        if m and f in live[o]: out[f].add(m[1])
    return o,out
rows=[];names=set()
with ThreadPoolExecutor(6) as ex:
    for o,out in ex.map(one,list(live)):
        for f,ss in out.items():
            for s in ss: rows.append((o,f,s)); names|={f,s}
names=list(names); d=dict(zip(names,subprocess.run(['c++filt'],input='\n'.join(names),capture_output=True,text=True).stdout.split('\n')))
g=collections.defaultdict(set)
for o,f,s in rows:
    if rx.search(d[s]) and not rx.search(d[f].split('(')[0]): g[(os.path.basename(o),d[f][:90])].add(d[s][:70])
for k,v in sorted(g.items()): print(k[0],'|',k[1],'->',len(v),sorted(v)[0])
