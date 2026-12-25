#!/usr/bin/env python3
"""syms.py [N]: the largest code symbols and initialised data of build/map2/m.map"""
import re,sys
n=int(sys.argv[1]) if len(sys.argv)>1 else 60
rows=[]
for l in open('build/map2/m.map',errors='replace'):
    r=re.match(r'\s*[0-9a-f-]+\s+[0-9a-f]+\s+([0-9a-f]+)\s+(\S.*)$',l)
    if r and ':(' in r[2]: rows.append((int(r[1],16),r[2].split('/')[-1]))
rows.sort(reverse=True)
D=[r for r in rows if re.search(r':\(\.(ro)?data',r[1])]; C=[r for r in rows if not re.search(r':\(\.(ro)?data|:\(\.t?bss',r[1])]
print('DATA',sum(a for a,_ in D)); [print(a,b[:110]) for a,b in D[:n//3]]
print('CODE',sum(a for a,_ in C)); [print(a,b[:110]) for a,b in C[:n]]
