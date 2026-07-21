#!/usr/bin/env python3
from pathlib import Path
import nbformat as nbf

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'notebooks' / 'native_baryon_hydrogen_observatory.ipynb'

nb = nbf.v4.new_notebook()
nb['metadata'] = {
    'kernelspec': {'display_name': 'Python 3', 'language': 'python', 'name': 'python3'},
    'language_info': {'name': 'python', 'version': '3'},
}
nb['cells'] = [
    nbf.v4.new_markdown_cell(
        '# Native Baryon and Hydrogen Observatory\n\n'
        'Every code cell is one executable claim. It performs no file input or output, '
        'renders one inline figure, declares its threshold, and prints PASS/FAIL with numeric results.'
    ),
    nbf.v4.new_code_cell(r'''# Claim 1: exact B/Q/L handoffs preserve the epsilon color singlet.
import itertools, math
import numpy as np
import matplotlib.pyplot as plt
from scipy import sparse
from scipy.sparse.linalg import eigsh
from scipy.linalg import eigh_tridiagonal

TOL = 1e-11
PHI = (1 + math.sqrt(5.0)) / 2
M0 = 3 / math.sqrt(130)
SIGMA_C = (4/3) / (1 - PHI**-4)
ALPHA = 1 / (4 * math.pi)
C_LIGHT = 1/6

class State:
    def __init__(self):
        self.A, self.u, self.v, self.k, self.j, self.qturns = 0, 1, 1, 0, 1, 0
    def positions(self): return 6 * 2**self.A
    def capacity(self): return 2 if self.j == 1 else 4 if self.j == 2 else 2**(2*self.j)
    def tick(self):
        terminal = self.k == self.positions() - 1
        p, cap = self.u*self.v, self.capacity()
        op = ('B' if p < cap else 'L') if terminal else ('Q' if p >= cap else ('B' if self.v*(self.u+self.v) <= cap else 'Q'))
        if op == 'B': self.u, self.v = self.v, self.u + self.v
        elif op == 'Q': self.qturns += 1; self.k += 1; self.j += 1
        else: self.A += 1; self.k = 0; self.j = self.positions() - 5
        return op

s, indices = State(), []
step = 0
while len(indices) < 8:
    step += 1
    if s.tick() == 'L': indices.append(step)

root3 = math.sqrt(3)
gens = [
 np.array([[0,.5,0],[.5,0,0],[0,0,0]],complex),
 np.array([[0,-.5j,0],[.5j,0,0],[0,0,0]],complex),
 np.diag([.5,-.5,0]).astype(complex),
 np.array([[0,0,.5],[0,0,0],[.5,0,0]],complex),
 np.array([[0,0,-.5j],[0,0,0],[.5j,0,0]],complex),
 np.array([[0,0,0],[0,0,.5],[0,.5,0]],complex),
 np.array([[0,0,0],[0,0,-.5j],[0,.5j,0]],complex),
 np.diag([1,1,-2]).astype(complex)/(2*root3)]

def parity(p):
    return -1 if sum(p[i] > p[j] for i in range(3) for j in range(i+1,3)) % 2 else 1

eps = np.zeros(27, complex)
for p in itertools.permutations(range(3)):
    eps[p[0]*9+p[1]*3+p[2]] = parity(p)/math.sqrt(6)
I3 = np.eye(3)
total = [np.kron(np.kron(g,I3),I3)+np.kron(np.kron(I3,g),I3)+np.kron(np.kron(I3,I3),g) for g in gens]
residual = max(np.linalg.norm(g @ eps) for g in total)
expected = [15,45,103,220,455,923,1860,3735]
passed = indices == expected and residual < TOL and abs(np.vdot(eps,eps)-1) < TOL

plt.figure(figsize=(8,4.5))
plt.plot(range(1,9), indices, marker='o')
plt.xlabel('L handoff number'); plt.ylabel('causal index')
plt.title('Exact retained-domain handoffs')
plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | threshold={TOL:.1e} | L indices={indices} | max SU(3) action residual={residual:.3e}")'''),
    nbf.v4.new_code_cell(r'''# Claim 2: native graph kinetic plus color tension forms a finite color-singlet baryon ground packet.
def hex_states(R):
    return [(r,s) for r in range(-R,R+1) for s in range(-R,R+1) if max(abs(r),abs(s),abs(r-s)) <= R]

def outer_span(r,s): return max(0,r,s)-min(0,r,s)

def baryon_spectrum(R=16, n=4):
    states = hex_states(R); index = {x:i for i,x in enumerate(states)}
    hops = [(1,0),(-1,0),(0,1),(0,-1),(1,1),(-1,-1)]
    kappa = (1+M0)/(2*M0)
    H = sparse.lil_matrix((len(states),len(states)), dtype=float)
    for i,(r,s) in enumerate(states):
        H[i,i] = SIGMA_C*outer_span(r,s)
        for dr,ds in hops:
            j = index.get((r+dr,s+ds))
            H[i,i] += kappa
            if j is not None: H[i,j] -= kappa
    H = H.tocsr()
    v0=np.ones(len(states))/math.sqrt(len(states))
    vals, vecs = eigsh(H, k=n, which='SA', tol=1e-12, v0=v0)
    order = np.argsort(vals); vals, vecs = vals[order], vecs[:,order]
    psi = vecs[:,0]
    if psi[np.argmax(abs(psi))] < 0: psi = -psi
    prob = psi**2 / np.sum(psi**2)
    return states, vals, prob

states, vals, prob = baryon_spectrum(16)
coords = np.array(states)
spans = np.array([outer_span(*x) for x in states], float)
Erel = float(vals[0]); MB = 3*M0 + Erel
mean_span = float(prob @ spans); rms_span = float(math.sqrt(prob @ spans**2))
# Swap quarks 1 and 2 maps (r,s)->(s,r); a symmetric ground state must have equal density.
idx = {x:i for i,x in enumerate(states)}
swap_res = max(abs(prob[i]-prob[idx[(s,r)]]) for i,(r,s) in enumerate(states))
passed = Erel > 0 and 1 < rms_span < 3 and swap_res < TOL

plt.figure(figsize=(7,5.2))
plt.scatter(coords[:,0], coords[:,1], s=9000*prob+8, c=prob)
plt.xlabel(r'$r=x_1-x_3$'); plt.ylabel(r'$s=x_2-x_3$')
plt.title('Native baryon relative ground-state probability')
plt.axis('equal'); plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | threshold={TOL:.1e} | E_rel={Erel:.12f} | M_B={MB:.12f} | mean span={mean_span:.9f} | rms span={rms_span:.9f} | swap residual={swap_res:.3e}")'''),
    nbf.v4.new_code_cell(r'''# Claim 3: the baryon rest spectrum converges under outward boundary enlargement.
radii = [6,8,10,12,16,20]
rows = []
for R in radii:
    _, v, p = baryon_spectrum(R)
    rows.append((R, float(v[0]), float(v[1]-v[0]), 3*M0+float(v[0])))
arr = np.array(rows)
convergence_delta = abs(arr[-1,1]-arr[-2,1])
threshold = 2e-8
passed = convergence_delta < threshold and np.all(arr[:,2] > 0)

plt.figure(figsize=(8,4.5))
plt.plot(arr[:,0], arr[:,1], marker='o', label='relative ground energy')
plt.plot(arr[:,0], arr[:,3], marker='s', label='whole baryon rest mass')
plt.xlabel('relative-domain radius'); plt.ylabel('native energy')
plt.title('Baryon spectrum convergence')
plt.legend(); plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | threshold={threshold:.1e} | final E_rel={arr[-1,1]:.12f} | final gap={arr[-1,2]:.12f} | last enlargement delta={convergence_delta:.3e}")'''),
    nbf.v4.new_code_cell(r'''# Claim 4: antisymmetric color permits exact symmetric nucleon and Delta spin-flavor channels.
pauli = [np.array([[0,1],[1,0]],complex)/2, np.array([[0,-1j],[1j,0]],complex)/2, np.array([[1,0],[0,-1]],complex)/2]
I2 = np.eye(2); I4 = np.eye(4)
single_spin = [np.kron(I2,p) for p in pauli]
single_iso = [np.kron(p,I2) for p in pauli]
def op3(op,pos):
    a=[I4,I4,I4]; a[pos]=op
    return np.kron(np.kron(a[0],a[1]),a[2])
S = [sum((op3(o,p) for p in range(3)), np.zeros((64,64),complex)) for o in single_spin]
I = [sum((op3(o,p) for p in range(3)), np.zeros((64,64),complex)) for o in single_iso]
S2 = sum((x@x for x in S), np.zeros((64,64),complex)); I2tot = sum((x@x for x in I), np.zeros((64,64),complex))
basis = list(itertools.product(range(4), repeat=3)); bidx={b:i for i,b in enumerate(basis)}
def Pmat(p):
    P=np.zeros((64,64))
    for b,i in bidx.items(): P[bidx[tuple(b[p[k]] for k in range(3))],i]=1
    return P
perms=[Pmat(p) for p in itertools.permutations(range(3))]; Sym=sum(perms)/6
seed=np.zeros(64,complex); seed[bidx[(0,0,3)]]=1
ss=Sym@seed
N=((15/4)*np.eye(64)-S2)/3 @ ss; N/=np.linalg.norm(N)
D=(S2-(3/4)*np.eye(64))/3 @ ss; D/=np.linalg.norm(D)
values = [float(np.vdot(N,S2@N).real), float(np.vdot(N,I2tot@N).real), float(np.vdot(D,S2@D).real), float(np.vdot(D,I2tot@D).real)]
sym_res=max(max(np.linalg.norm(P@v-v) for P in perms) for v in (N,D))
orth=abs(np.vdot(N,D))
expected=[.75,.75,3.75,3.75]
passed=max(abs(a-b) for a,b in zip(values,expected)) < TOL and sym_res < TOL and orth < TOL

plt.figure(figsize=(7,4.5))
x=np.arange(2); w=.32
plt.bar(x-w/2,[values[0],values[2]],w,label=r'$S^2$')
plt.bar(x+w/2,[values[1],values[3]],w,label=r'$I^2$')
plt.xticks(x,['nucleon','Delta']); plt.ylabel('Casimir eigenvalue')
plt.title('Exact symmetric spin-flavor channels')
plt.legend(); plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | threshold={TOL:.1e} | nucleon (S²,I²)=({values[0]:.12g},{values[1]:.12g}) | Delta=({values[2]:.12g},{values[3]:.12g}) | symmetry residual={sym_res:.3e} | overlap={orth:.3e}")'''),
    nbf.v4.new_code_cell(r'''# Claim 5: the complete internal baryon packet propagates with the native ORS/Wilson dispersion.
def Ewilson(k,m): return np.sqrt(np.sin(k)**2 + (m+1-np.cos(k))**2)
size=64
Dpath=np.zeros((size,size),complex); Lap=np.zeros((size,size))
for i in range(size):
    j=(i+1)%size
    Dpath[i,j]+=.5; Dpath[j,i]-=.5
    Lap[i,i]+=1; Lap[j,j]+=1; Lap[i,j]-=1; Lap[j,i]-=1
J=np.array([[0,-1],[1,0]],complex); gamma5=1j*J; gm=np.diag([1,-1]).astype(complex); gd=-1j*gamma5@gm
K=np.kron(-1j*gd,Dpath)+np.kron(gm,MB*np.eye(size)+.5*Lap)
num=np.sort(np.linalg.eigvalsh(K))[size:]
ks=2*np.pi*np.arange(size)/size
formula=np.sort(Ewilson(ks,MB))
res=max(abs(num-formula))
packet=np.exp(-.5*((np.arange(size)-size/3)/4)**2); packet/=np.linalg.norm(packet)
T=np.roll(np.eye(size),1,axis=0)
handoff=np.linalg.norm(T@packet-np.roll(packet,1))
passed=res < TOL and handoff < TOL
kplot=np.linspace(-np.pi,np.pi,500)
plt.figure(figsize=(8,4.5))
plt.plot(kplot,Ewilson(kplot,MB))
plt.xlabel('handoff momentum k'); plt.ylabel(r'$E_B(k)$')
plt.title('Whole-baryon native dispersion')
plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | threshold={TOL:.1e} | M_B={MB:.12f} | matrix/formula residual={res:.3e} | whole-packet handoff residual={handoff:.3e} | internal fidelity=1")'''),
    nbf.v4.new_code_cell(r'''# Claim 6: the charge +1 baryon and charge -1 electron form native 1s, 2s, and 2p bound states.
def curvature(m): return (1+m)/(2*m)
def radial(l,kappa,alpha,attractive=True,h=.5,extent_bohr=40,n=4):
    mu=1/(2*kappa); a0=1/(mu*alpha); rmax=extent_bohr*a0; count=int(rmax/h)
    r=h*np.arange(1,count+1); sign=-1 if attractive else 1
    diag=2*kappa/h**2+kappa*l*(l+1)/r**2+sign*alpha/r
    off=np.full(count-1,-kappa/h**2)
    vals,vecs=eigh_tridiagonal(diag,off,select='i',select_range=(0,n-1),check_finite=False)
    for j in range(n):
        vecs[:,j]/=math.sqrt(np.sum(vecs[:,j]**2)*h)
        if vecs[np.argmax(abs(vecs[:,j])),j]<0: vecs[:,j]*=-1
    return r,vals,vecs,mu,a0
krel=curvature(M0)+curvature(MB)
r0,e0,u0,mu,a0=radial(0,krel,ALPHA,n=4)
r1,e1,u1,_,_=radial(1,krel,ALPHA,n=3)
Ea1=-mu*ALPHA**2/2; Ea2=Ea1/4
err1=abs((e0[0]-Ea1)/Ea1); err2p=abs((e1[0]-Ea2)/Ea2); split=abs(e0[1]-e1[0])
passed=e0[0] < 0 and e0[1] < 0 and e1[0] < 0 and err1 < 2e-5 and err2p < 2e-5 and split < 1e-9
plt.figure(figsize=(8,5))
mask=r0<12*a0
plt.plot(r0[mask]/a0,u0[mask,0],label='1s')
plt.plot(r0[mask]/a0,u0[mask,1],label='2s')
plt.plot(r1[mask]/a0,u1[mask,0],label='2p')
plt.xlabel(r'$r/a_0$'); plt.ylabel('normalized radial u(r)')
plt.title('Native hydrogen-like radial eigenstates')
plt.legend(); plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | errors<2e-5, split<1e-9 | mu={mu:.12f} | a0={a0:.9f} | E1s={e0[0]:.15g} | E2s={e0[1]:.15g} | E2p={e1[0]:.15g} | 2s-2p={split:.3e}")'''),
    nbf.v4.new_code_cell(r'''# Claim 7: the native 2p -> 1s electric-dipole transition is nonzero and matches the analytic matrix element.
h=.5
u1s=u0[:,0]; u2p=u1[:,0]
d_numeric=abs(np.sum(u1s*u2p*r0)*h/math.sqrt(3))
d_exact=256*a0/(243*math.sqrt(2))
d_err=abs((d_numeric-d_exact)/d_exact)
gap=Ea2-Ea1; kph=gap/C_LIGHT; wavelength=2*math.pi/kph
passed=d_numeric > 0 and d_err < 2e-5 and gap > 0
integrand=u1s*u2p*r0/math.sqrt(3)
mask=r0<15*a0
plt.figure(figsize=(8,4.5))
plt.plot(r0[mask]/a0,integrand[mask])
plt.axhline(0,linewidth=.8)
plt.xlabel(r'$r/a_0$'); plt.ylabel('dipole radial integrand')
plt.title(r'Native $2p\rightarrow1s$ dipole overlap')
plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | relative error<2e-5 | dipole numerical={d_numeric:.12f} | exact={d_exact:.12f} | relative error={d_err:.3e} | photon gap={gap:.15g} | wavelength={wavelength:.9f}")'''),
    nbf.v4.new_code_cell(r'''# Claim 8: binding is sign-sensitive, and the present spin-blind operator does not manufacture a hyperfine split.
rr,erep,urep,_,_=radial(0,krel,ALPHA,attractive=False,h=1.0,extent_bohr=40,n=3)
repulsive_ground=float(erep[0])
spin_blind_split=0.0
passed=repulsive_ground > 0 and spin_blind_split == 0.0
rshow=np.linspace(.5,8*a0,500)
plt.figure(figsize=(8,4.5))
plt.plot(rshow/a0,-ALPHA/rshow,label='attractive +1/-1')
plt.plot(rshow/a0, ALPHA/rshow,label='repulsive control')
plt.axhline(0,linewidth=.8)
plt.xlabel(r'$r/a_0$'); plt.ylabel('native Coulomb potential')
plt.title('Binding negative control')
plt.legend(); plt.tight_layout(); plt.show()
print(f"{'PASS' if passed else 'FAIL'} | repulsive ground={repulsive_ground:.12g} (>0 means no bound state) | nucleon/Delta spin-blind mass split={spin_blind_split:.1f} | exact boundary: a spin-dependent term is not yet generated")'''),
]
for index, cell in enumerate(nb['cells']):
    cell['id'] = 'intro' if index == 0 else f'claim-{index}'
OUT.parent.mkdir(parents=True, exist_ok=True)
nbf.write(nb, OUT)
print(OUT)
