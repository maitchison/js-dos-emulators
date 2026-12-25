#!/usr/bin/env python3
"""fnbr.py [N]: what the code of build/map2/m.wasm costs after Brotli, by object file: each file's bodies left out in turn
is slow, so each file's bodies are compressed together, alone. Sums to more than the whole; good for ranking."""
import re,subprocess,sys,collections
from concurrent.futures import ThreadPoolExecutor
JS='const z=require("zlib"),f=require("fs");console.log(z.brotliCompressSync(f.readFileSync(0),{params:{[z.constants.BROTLI_PARAM_QUALITY]:9,[z.constants.BROTLI_PARAM_LGWIN]:22}}).length)'
def br(b): return int(subprocess.run(['node','-e',JS],input=b,capture_output=True).stdout)
g=collections.defaultdict(bytearray);n=0
# the object files before wasm-opt: the section contents by function, from the map's objects
import os
live=collections.defaultdict(dict)
for l in open('build/map2/m.map',errors='replace'):
    r=re.match(r'\s*[0-9a-f-]+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+(\S+\.o):\((.*)\)\s*$',l)
    if r and '.a(' not in r[3] and not r[4].startswith('.') : live[r[3]][r[4]]=int(r[2],16)
m=open('build/map2/m.nolto.wasm','rb').read() if os.path.exists('build/map2/m.nolto.wasm') else None
w=open('build/map2/raw.wasm','rb').read()
for l in open('build/map2/m.map',errors='replace'):
    r=re.match(r'\s*[0-9a-f-]+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+(\S+):\((.*)\)\s*$',l)
    if not r or r[4].startswith('.bss') or r[4].startswith('.tbss'): continue
    off,size=int(r[1],16),int(r[2],16); f=re.sub(r'.*/','',r[3]); f=re.sub(r'.*?(lib[\w+-]+\.a).*',r'\1',f)
    if '.lto.' in r[3]: f='lto '+re.sub(r'\(.*','',re.sub(r'.*lto\.','',r[3]))
    g[f]+=w[off:off+size]; n+=size
items=sorted(g.items(),key=lambda x:-len(x[1]))[:120]
with ThreadPoolExecutor(8) as ex: sizes=list(ex.map(lambda x:br(bytes(x[1])),items))
rows=sorted(zip(sizes,(len(b) for _,b in items),(k for k,_ in items)),reverse=True)
print('sum',sum(sizes))
for r in rows[:int(sys.argv[1]) if len(sys.argv)>1 else 50]: print(*r)
