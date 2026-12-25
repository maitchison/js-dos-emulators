"""drop.py COMMENT REGEX [EXCEPT]: add the sources matching REGEX to FURY_LITE's list"""
import re,sys,textwrap,os
os.chdir(os.path.dirname(os.path.abspath(__file__))+'/..')
p='targets/fury-lite.cmake'; s=open(p).read(); src=open('targets/dosbox-x-sdl2.cmake').read()
have=set(re.findall(r'[\w/]+/[\w]+',s.split('set(LITE_DROP')[1].split('\n            )')[0]))
f=[m for m in re.findall(r'^\s*"\$\{DBX_PATH\}/src/([^"]+)\.(?:c|cpp)"',src,re.M) if re.fullmatch(sys.argv[2],m) and m not in have]
if len(sys.argv)>3: f=[m for m in f if not re.fullmatch(sys.argv[3],m)]
if sys.argv[1].startswith('libs'): pass
b='            # '+sys.argv[1]+'\n'+textwrap.fill(' '.join(f),100,initial_indent=' '*12,subsequent_indent=' '*12,break_on_hyphens=False)+'\n'
s=s.replace('            # replaced by lite/',b+'            # replaced by lite/'); open(p,'w').write(s); print(len(f),'files')
