import json,numpy as np
for g in('air','destruct','player'):
    A={}
    for s in('old','lite'):
        r=json.load(open(f'snd-{g}-{s}.json')); x=np.fromfile(f'net-{s}/{g}.s16',np.int16).astype(float); A[s]=x
        nz=np.flatnonzero(np.abs(x)>30); st=nz[0] if len(nz) else 0
        print(g,s,'rate',r['rate'],'secs of samples %.1f'%(len(x)/r['rate']),'rms %.0f'%np.sqrt((x[st:]**2).mean()),'peak',np.abs(x).max(),'starts at %.2f s'%(st/r['rate']),'pushes over 40 ms apart',len(r['gaps']),r['gaps'][:6])
    a,b=A['old'],A['lite']; w=441
    def al(x):
        nz=np.flatnonzero(np.abs(x)>30); return x[nz[0]:] if len(nz) else x
    a,b=al(a),al(b); n=min(len(a),len(b),44100*12); a,b=a[:n],b[:n]
    if n<44100: print('  short'); continue
    A_=np.fft.rfft(a,2*n);B_=np.fft.rfft(b,2*n); c=np.fft.irfft(A_*np.conj(B_)); k=int(np.argmax(c)); 
    print('  best correlation of the first %.0f s: %.4f at shift %d samples'%(n/44100,c[k]/np.sqrt((a**2).sum()*(b**2).sum()),k if k<n else k-2*n))
    sp=lambda x:np.log10(np.array([np.abs(np.fft.rfft(x[i:i+4096]*np.hanning(4096))) for i in range(0,n-4096,4096)]).mean(0)[4:1800].reshape(-1,4).mean(1)+1)*20
    print('  mean spectrum: largest difference %.1f dB, mean %.2f dB'%(np.abs(sp(a)-sp(b)).max(),np.abs(sp(a)-sp(b)).mean()))
