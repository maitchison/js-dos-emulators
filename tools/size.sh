#!/bin/bash
# size.sh FILE...: raw, gzip -6 and brotli 11 (lgwin 22, as the site) bytes
for f in "$@"; do node -e '
const z=require("zlib"),fs=require("fs"),b=fs.readFileSync(process.argv[1]);
const g=z.gzipSync(b,{level:6}).length;
const r=z.brotliCompressSync(b,{params:{[z.constants.BROTLI_PARAM_QUALITY]:11,[z.constants.BROTLI_PARAM_LGWIN]:22,[z.constants.BROTLI_PARAM_SIZE_HINT]:b.length}}).length;
console.log(b.length,g,r,process.argv[1])' "$f" & done; wait
