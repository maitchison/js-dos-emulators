"""refs.py BUILD REGEX...: what the objects outside REGEX use from the objects matching it"""
import subprocess,sys,re,glob,collections,os
NM=os.path.expanduser('~/emsdk/upstream/bin/llvm-nm'); b=sys.argv[1]; rx=re.compile('|'.join(sys.argv[2:]))
objs=[o for o in glob.glob(b+'/CMakeFiles/libdosbox-x-jsdos.dir/**/*.o',recursive=True)+glob.glob(b+'/CMakeFiles/wdosbox-x-jspi.dir/**/*.o',recursive=True)]
out=subprocess.run([NM,'-A','-C']+objs,capture_output=True,text=True).stdout
D=collections.defaultdict(set);U=collections.defaultdict(set)
for l in out.splitlines():
    m=re.match(r'(\S+?):\s*[0-9a-f-]*\s+(\w) (.*)',l)
    if not m: continue
    o,t,s=m[1],m[2],m[3]
    (U if t in 'Uuv' else D)[s].add(o) if t!='t' and t!='d' and t!='r' and t!='b' else None
short=lambda o:os.path.basename(o)[:-2]
n=0
for s in sorted(D):
    if all(rx.search(o) for o in D[s]):
        u=[short(o) for o in U.get(s,()) if not rx.search(o)]
        if u: n+=1; print(f'{s}   <- {", ".join(sorted(u)[:6])}')
print(n,'symbols')
