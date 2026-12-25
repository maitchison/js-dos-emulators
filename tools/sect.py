#!/usr/bin/env python3
"""sect.py WASM: sections with raw and Brotli 11 sizes; data segments; the longest printable strings by group"""
import sys,subprocess,re
d=open(sys.argv[1],'rb').read()
def leb(p):
    r=s=0
    while 1:
        b=d[p];p+=1;r|=(b&127)<<s;s+=7
        if b<128:return r,p
def br(x):
    return len(subprocess.run(['node','-e','const z=require("zlib"),f=require("fs");process.stdout.write(z.brotliCompressSync(f.readFileSync(0),{params:{[z.constants.BROTLI_PARAM_QUALITY]:11,[z.constants.BROTLI_PARAM_LGWIN]:22}}))'],input=x,capture_output=True).stdout)
N={0:'custom',1:'type',2:'import',3:'function',4:'table',5:'memory',6:'global',7:'export',9:'element',10:'code',11:'data',12:'datacount',13:'tag'}
p=8
while p<len(d):
    i=d[p];n,q=leb(p+1);x=d[q:q+n];print(f"{N.get(i,i):10}{n:9}{br(x):9}")
    if i==11:
        s=[m for m in re.findall(rb'[\x09\x0a\x20-\x7e]{6,}',x)]
        t=b'\0'.join(s);print('  printable strings',len(t),br(t)); open('/tmp/claude-1000/-home-matthew-fury/6544386c-d515-4adf-8fa4-fe63daff28a0/scratchpad/strings.txt','wb').write(b'\n----\n'.join(s))
    p=q+n
