#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path
import nbformat as nbf

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "notebooks" / "native_multimode_atomic_emission.ipynb"
OUT.parent.mkdir(parents=True, exist_ok=True)

nb = nbf.v4.new_notebook()
nb["metadata"] = {
    "kernelspec": {"display_name": "Python 3", "language": "python", "name": "python3"},
    "language_info": {"name": "python", "version": "3"},
}

cells = []

cells.append(nbf.v4.new_markdown_cell("""# Native Multimode Atomic Emission Observatory

Every code cell is one claim surface. Each cell computes from the Phase Calculus recurrence or already-generated CF descendants, produces one figure, reports numerical values, and ends in `PASS` or `FAIL`. The notebook performs no filesystem I/O."""))

cells.append(nbf.v4.new_code_cell(r'''import io, hashlib, math
import numpy as np
import matplotlib.pyplot as plt
from scipy.linalg import eigh_tridiagonal
from scipy.signal import find_peaks
import sympy as sp

EXPECTED_HASH = "b5dd34b21d8a989ebef29c229cd8f470fd6adbec7075d9c8b1904df65bf32cd5"
PHI=(1+math.sqrt(5))/2; LOGPHI=math.log(PHI); LOGSQRT5=.5*math.log(5); LOG2=math.log(2)
def logF(n):
    if n < 50:
        a,b=0,1
        for _ in range(n): a,b=b,a+b
        return math.log(a)
    return n*LOGPHI-LOGSQRT5
def logprod(b): return logF(b+1)+logF(b+2)
def ratio(b):
    if b < 80:
        fs=[0,1]
        for _ in range(2,b+3): fs.append(fs[-1]+fs[-2])
        return fs[b+1]/fs[b+2]
    return 1/PHI

domain=0;k=0;j=1;bcount=0;s=0.;w=1.;x2=1.;qidx=0;pending=0.;env=None;L=[];tick=0
while True:
    tick+=1; positions=6*(2**domain); terminal=k==positions-1
    logcap=math.log(2. if j==1 else 4.) if j<3 else 2*j*LOG2; lp=logprod(bcount)
    if terminal: primitive='B' if lp < logcap else 'L'
    elif lp >= logcap: primitive='Q'
    else: primitive='B' if logprod(bcount+1) <= logcap else 'Q'
    if primitive=='B':
        r0=ratio(bcount); c0=r0/(1+r0); bcount+=1; c2=c0*c0; w+=c2*x2; x2*=c2
        if domain==16:
            total=s+w; pending += -2*c0*s/(total*total)
    elif primitive=='Q':
        if domain==16: env[qidx]=abs(pending); pending=0.
        qidx+=1;k+=1;j+=1
    else:
        L.append(tick)
        if domain==16: break
        s+=w;w=1.;x2=1.;domain+=1;k=0;j=6*(2**domain)-5;qidx=0
        if domain==16: env=np.zeros(6*(2**domain)-1)

buf=io.BytesIO(); np.save(buf,env); digest=hashlib.sha256(buf.getvalue()).hexdigest()
fft=np.fft.rfft(env); amps=2*np.abs(fft)/len(env); phases=np.angle(fft); freqs=2*np.pi*np.arange(len(fft))/len(env)
idx=np.arange(0,len(env),200)
plt.figure(figsize=(8,4)); plt.plot(idx,env[idx]); plt.xlabel('domain-16 Q advance'); plt.ylabel('source magnitude'); plt.title('Claim 1: exact generated domain-16 envelope'); plt.tight_layout(); plt.show()
passed=digest==EXPECTED_HASH and qidx==393215 and L[-1]==1919210
print({'sha256':digest,'Q_budget':qidx,'L16':L[-1],'harmonic25_amplitude':amps[25]})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''MB=.9430935761049339; me=3/math.sqrt(130); mu=MB*me/(MB+me); alpha=.07191120514956423; h=.125; R=2000.; rgrid=np.arange(h,R,h)
def levels(ell,count):
    diag=np.full(len(rgrid),1/(mu*h*h))+ell*(ell+1)/(2*mu*rgrid*rgrid)-alpha/rgrid
    off=np.full(len(rgrid)-1,-1/(2*mu*h*h))
    vals,vec=eigh_tridiagonal(diag,off,select='i',select_range=(0,count-1)); vec/=np.sqrt(np.sum(vec*vec,axis=0)*h)
    return vals,vec
svals,svec=levels(0,4); pvals,pvec=levels(1,4); one=svec[:,0]
dip=np.array([np.sum(one*pvec[:,j]*rgrid)*h/math.sqrt(3) for j in range(4)]); gaps=pvals-svals[0]
plt.figure(figsize=(8,4)); plt.scatter(gaps,dip)
for j,(x,y) in enumerate(zip(gaps,dip)): plt.annotate(f'{j+2}p_z',(x,y),xytext=(4,4),textcoords='offset points')
plt.xlabel('gap from 1s'); plt.ylabel('native z-dipole'); plt.title('Claim 2: retained radial atom contains several active lines'); plt.tight_layout(); plt.show()
passed=abs(gaps[0]-0.00039893761399323704)<1e-10 and abs(dip[0]-50.35488366343287)<1e-8
print({'1s_2p_gap':gaps[0],'1s_2p_dipole':dip[0],'p_gaps':gaps.tolist()})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''harm=np.arange(1,65); na=4; H=np.zeros((na+len(harm),na+len(harm)),complex); H[:na,:na]=np.diag(gaps); H[na:,na:]=np.diag(freqs[harm])
for a in range(na):
    g=amps[harm]*dip[a]*np.exp(-1j*phases[harm]); H[a,na:]=g; H[na:,a]=g.conj()
evals,evec=np.linalg.eigh(H); psi0=np.zeros(H.shape[0],complex); psi0[0]=1.; coeff=evec.conj().T@psi0
times=np.arange(0.,800001.,250.); P=[]
for start in range(0,len(times),500):
    tt=times[start:start+500]; state=evec@(coeff[:,None]*np.exp(-1j*evals[:,None]*tt)); P.append(np.abs(state)**2)
P=np.hstack(P); p2=P[0]; po=P[1:na].sum(0); pf=P[na:].sum(0)
stateL=evec@(coeff*np.exp(-1j*evals*393215)); probL=np.abs(stateL)**2
plt.figure(figsize=(8,4)); plt.plot(times,pf,label='packet'); plt.plot(times,p2,label='2p_z'); plt.plot(times,po,label='other p'); plt.axvline(393215,linestyle='--',label='L'); plt.xlabel('Q advances'); plt.ylabel('probability'); plt.title('Claim 3: zero-input excited atom generates native packet occupation'); plt.legend(); plt.tight_layout(); plt.show()
passed=pf[0]<1e-24 and probL[na:].sum()>0.998
print({'initial_field':pf[0],'field_at_L':probL[na:].sum(),'2p_at_L':probL[0],'other_p_at_L':probL[1:na].sum()})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''fieldL=probL[na:]; total=fieldL.sum(); centroid=np.sum(fieldL*freqs[harm])/total; width=np.sqrt(np.sum(fieldL*(freqs[harm]-centroid)**2)/total); top=int(harm[np.argmax(fieldL)])
plt.figure(figsize=(8,4)); plt.stem(harm,fieldL); plt.axvline(25,linestyle='--'); plt.xlabel('domain-16 harmonic'); plt.ylabel('probability at L'); plt.title('Claim 4: emitted spectrum selects generated harmonic 25'); plt.tight_layout(); plt.show()
passed=top==25 and abs(centroid-gaps[0])<1e-6
print({'dominant_harmonic':top,'dominant_probability':fieldL.max(),'centroid':centroid,'width':width,'atomic_gap':gaps[0]})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''windows=[(23,27),(20,30),(16,34),(8,42),(1,64)]; vals=[]
for first,last in windows:
    hm=np.arange(first,last+1); M=np.zeros((na+len(hm),na+len(hm)),complex); M[:na,:na]=np.diag(gaps); M[na:,na:]=np.diag(freqs[hm])
    for a in range(na):
        g=amps[hm]*dip[a]*np.exp(-1j*phases[hm]); M[a,na:]=g; M[na:,a]=g.conj()
    ew,ev=np.linalg.eigh(M); init=np.zeros(M.shape[0],complex);init[0]=1;cc=ev.conj().T@init;z=np.abs(ev@(cc*np.exp(-1j*ew*393215)))**2;vals.append(z[na:].sum())
plt.figure(figsize=(8,4)); plt.plot([b-a+1 for a,b in windows],vals,marker='o'); plt.xlabel('retained native mode count'); plt.ylabel('field probability at L'); plt.title('Claim 5: multimode emission survives larger native windows'); plt.tight_layout(); plt.show()
passed=vals[-1]>0.998 and min(vals)>0.95
print({'windows':windows,'field_at_L':vals})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''theta,phi=sp.symbols('theta phi',real=True); sang=1/sp.sqrt(4*sp.pi); pz=sp.sqrt(3/(4*sp.pi))*sp.cos(theta); meas=sp.sin(theta)
ss=sp.simplify(sp.integrate(sp.integrate(sang*sp.cos(theta)*sang*meas,(phi,0,2*sp.pi)),(theta,0,sp.pi)))
spz=sp.simplify(sp.integrate(sp.integrate(sang*sp.cos(theta)*pz*meas,(phi,0,2*sp.pi)),(theta,0,sp.pi)))
spx=sp.simplify(sp.integrate(sp.integrate(sang*sp.sin(theta)*sp.cos(phi)*pz*meas,(phi,0,2*sp.pi)),(theta,0,sp.pi)))
labels=['1s→2s z','1s→2p_z z','1s→2p_z x']; nums=[float(ss),float(spz),float(spx)]
plt.figure(figsize=(8,4)); plt.bar(labels,[abs(v) for v in nums]); plt.ylabel('absolute angular factor'); plt.title('Claim 6: native axis projection resolves polarization and parity'); plt.tight_layout(); plt.show()
passed=ss==0 and spx==0 and sp.simplify(spz-sp.sqrt(3)/3)==0
print({'s_to_s_z':str(ss),'s_to_pz_z':str(spz),'s_to_pz_x':str(spx)})
print('PASS' if passed else 'FAIL')'''))

cells.append(nbf.v4.new_code_cell(r'''peaks,_=find_peaks(pf,height=.95,distance=700); sample=np.linspace(0,800000,801); maxnorm=0.;maxenergy=0.;E0=float(np.vdot(psi0,H@psi0).real)
for start in range(0,len(sample),200):
    tt=sample[start:start+200]; state=evec@(coeff[:,None]*np.exp(-1j*evals[:,None]*tt)); norm=np.sum(np.abs(state)**2,axis=0); energy=np.einsum('it,ij,jt->t',state.conj(),H,state).real; maxnorm=max(maxnorm,float(np.max(abs(norm-1))));maxenergy=max(maxenergy,float(np.max(abs(energy-E0))))
plt.figure(figsize=(8,4)); plt.plot(times,pf); plt.scatter(times[peaks],pf[peaks]); plt.axvline(393215,linestyle='--'); plt.xlabel('Q advances'); plt.ylabel('packet probability'); plt.title('Claim 7: retained state preserves conservation and repeated emission maxima'); plt.tight_layout(); plt.show()
passed=maxnorm<1e-12 and maxenergy<1e-15 and len(peaks)>=2
print({'norm_residual':maxnorm,'energy_residual':maxenergy,'emission_peaks':[(float(times[i]),float(pf[i])) for i in peaks[:5]]})
print('PASS' if passed else 'FAIL')'''))

nb["cells"] = cells
nbf.write(nb, OUT)
print(OUT)
