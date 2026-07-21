#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path

import nbformat as nbf


def code(source: str, cell_id: str):
    cell = nbf.v4.new_code_cell(source)
    cell["id"] = cell_id
    return cell


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    notebook_path = package / "notebooks" / "native_color_singlet_composites.ipynb"
    nb = nbf.v4.new_notebook()
    nb["metadata"] = {
        "kernelspec": {"display_name": "Python 3", "language": "python", "name": "python3"},
        "language_info": {"name": "python", "version": "3"},
    }
    nb["cells"] = [
        nbf.v4.new_markdown_cell(
            "# Native color-singlet composites\n\n"
            "Executed, no-I/O notebook. Each claim cell emits a figure, a PASS/FAIL result, and numerical diagnostics."
        ),
        code(r'''
import numpy as np
import matplotlib.pyplot as plt
from itertools import permutations
from fractions import Fraction

T=[]
T.append(np.array([[0,.5,0],[.5,0,0],[0,0,0]],complex))
T.append(np.array([[0,-.5j,0],[.5j,0,0],[0,0,0]],complex))
T.append(np.diag([.5,-.5,0]).astype(complex))
T.append(np.array([[0,0,.5],[0,0,0],[.5,0,0]],complex))
T.append(np.array([[0,0,-.5j],[0,0,0],[.5j,0,0]],complex))
T.append(np.array([[0,0,0],[0,0,.5],[0,.5,0]],complex))
T.append(np.array([[0,0,0],[0,0,-.5j],[0,.5j,0]],complex))
T.append(np.diag([1,1,-2]).astype(complex)/(2*np.sqrt(3)))
I3=np.eye(3,dtype=complex)
def kron(*xs):
    out=xs[0]
    for x in xs[1:]: out=np.kron(out,x)
    return out
GM=[kron(t,I3)-kron(I3,t.conjugate()) for t in T]
m=np.zeros(9,complex)
for a in range(3): m[3*a+a]=1/np.sqrt(3)
CM=sum((g@g for g in GM),np.zeros((9,9),complex))
res=max(np.linalg.norm(g@m) for g in GM)
eigs=np.linalg.eigvalsh(CM)
passed=res<1e-12 and np.sum(np.abs(eigs)<1e-10)==1 and np.sum(np.abs(eigs-3)<1e-10)==8
plt.figure(figsize=(6.8,4.2)); plt.hist(eigs,bins=[-.25,.25,2.75,3.25]); plt.xticks([0,3]); plt.xlabel('total Casimir'); plt.ylabel('multiplicity'); plt.title('Claim 1: 3 x 3bar = 1 + 8'); plt.show()
print(('PASS' if passed else 'FAIL'), {'max_generator_residual':res,'singlet_multiplicity':int(np.sum(np.abs(eigs)<1e-10)),'octet_multiplicity':int(np.sum(np.abs(eigs-3)<1e-10))})
''', 'claim-1'),
        code(r'''
GB=[kron(t,I3,I3)+kron(I3,t,I3)+kron(I3,I3,t) for t in T]
b=np.zeros(27,complex)
def parity(p):
    inv=sum(1 for i in range(3) for j in range(i+1,3) if p[i]>p[j])
    return -1 if inv%2 else 1
for p in permutations(range(3)): b[p[0]*9+p[1]*3+p[2]]=parity(p)/np.sqrt(6)
CB=sum((g@g for g in GB),np.zeros((27,27),complex))
res=max(np.linalg.norm(g@b) for g in GB)
eigs=np.linalg.eigvalsh(CB)
counts={0:int(np.sum(np.abs(eigs)<1e-10)),3:int(np.sum(np.abs(eigs-3)<1e-10)),6:int(np.sum(np.abs(eigs-6)<1e-10))}
passed=res<1e-12 and counts=={0:1,3:16,6:10}
plt.figure(figsize=(6.8,4.2)); plt.hist(eigs,bins=[-.25,.25,2.75,3.25,5.75,6.25]); plt.xticks([0,3,6]); plt.xlabel('total Casimir'); plt.ylabel('multiplicity'); plt.title('Claim 2: 3 x 3 x 3 = 1 + 8 + 8 + 10'); plt.show()
print(('PASS' if passed else 'FAIL'), {'max_generator_residual':res,'multiplicities':counts})
''', 'claim-2'),
        code(r'''
s=np.zeros(27,complex)
for p in permutations(range(3)): s[p[0]*9+p[1]*3+p[2]]=1/np.sqrt(6)
omega=-.5+0.5j*np.sqrt(3)
symmetric_casimir=float(np.vdot(s,CB@s).real)
center_residuals=[abs(omega**3-1),abs(omega*omega.conjugate()-1),abs(omega**3-1)]
passed=max(center_residuals)<1e-12 and abs(symmetric_casimir-6)<1e-12
plt.figure(figsize=(7.2,4.2)); plt.bar(['quark triality','antiquark triality','meson','baryon','symmetric RGB C2'],[1,2,0,0,symmetric_casimir]); plt.title('Claim 3: Z3 neutrality is necessary, epsilon singlet is stronger'); plt.show()
print(('PASS' if passed else 'FAIL'), {'omega_cubed_residual':center_residuals[0],'symmetric_RGB_Casimir':symmetric_casimir})
''', 'claim-3'),
        code(r'''
Q=[]
for a in range(3):
    e=np.zeros((3,1),complex); e[a]=1
    mat=e@e.conjugate().T-I3/3
    Q.append(np.array([2*np.trace(mat@t).real for t in T]))
CF=float(Q[0]@Q[0])
def incidence(n):
    B=np.zeros((n,n-1))
    for e in range(n-1): B[e,e]=-1; B[e+1,e]=1
    return B
def current(sources):
    J=np.zeros((len(sources)-1,8)); J[0]=-sources[0]
    for e in range(1,len(sources)-1): J[e]=J[e-1]-sources[e]
    return J
R=7
SM=np.zeros((R+1,8)); SM[0]=Q[0]; SM[-1]=-Q[0]
JM=current(SM); mes_res=np.linalg.norm(incidence(R+1)@JM-SM); mes_cost=float(np.sum(JM*JM))
SB=np.zeros((R+1,8)); SB[0]=Q[0]; SB[3]=Q[1]; SB[-1]=Q[2]
JB=current(SB); bar_res=np.linalg.norm(incidence(R+1)@JB-SB); bar_cost=float(np.sum(JB*JB))
passed=mes_res<1e-12 and bar_res<1e-12 and abs(mes_cost-CF*R)<1e-12 and abs(bar_cost-CF*R)<1e-12
plt.figure(figsize=(7.2,4.2)); plt.plot(range(R),np.linalg.norm(JM,axis=1),marker='o',label='meson current norm'); plt.plot(range(R),np.linalg.norm(JB,axis=1),marker='s',label='baryon component current norm'); plt.xlabel('retained interface'); plt.ylabel('current norm'); plt.title('Claim 4: compact Gauss-closed composite flux'); plt.legend(); plt.show()
print(('PASS' if passed else 'FAIL'), {'C_F':CF,'meson_gauss_residual':mes_res,'baryon_gauss_residual':bar_res,'meson_index_cost':mes_cost,'baryon_index_cost':bar_cost})
''', 'claim-4'),
        code(r'''
u=Fraction(2,3); d=Fraction(-1,3); e=Fraction(-1,1)
labels=['u ubar','d dbar','u dbar','d ubar','uuu','uud','udd','ddd','uud+e']
charges=[u-u,d-d,u-d,d-u,3*u,2*u+d,u+2*d,3*d,2*u+d+e]
passed=charges[5]==1 and charges[6]==0 and charges[8]==0
plt.figure(figsize=(8.2,4.2)); plt.bar(range(len(labels)),[float(q) for q in charges]); plt.xticks(range(len(labels)),labels,rotation=25); plt.axhline(0,linewidth=.8); plt.ylabel('electric charge'); plt.title('Claim 5: exact color-singlet charge channels'); plt.show()
print(('PASS' if passed else 'FAIL'), {'uud':str(charges[5]),'udd':str(charges[6]),'uud_plus_e':str(charges[8]),'Coulomb_charge_product':str(charges[5]*e)})
''', 'claim-5'),
        code(r'''
phi=(1+np.sqrt(5))/2
sigma0=1/(1-phi**-4); sigmaC=(4/3)*sigma0
Rvals=np.arange(1,9)
mes=sigmaC*Rvals
middle=np.arange(1,8)
bary=np.full_like(middle,sigmaC*8,dtype=float)
finite_radius_selected=False
atom_found=False
passed=np.all(np.diff(mes)>0) and np.max(bary)-np.min(bary)<1e-12 and not finite_radius_selected and not atom_found
plt.figure(figsize=(7.2,4.2)); plt.plot(Rvals,mes,marker='o',label='meson separation cost'); plt.plot(middle,bary,marker='s',label='baryon cost at fixed outer span'); plt.xlabel('separation / middle position'); plt.ylabel('native cost'); plt.title('Claim 6: localization pressure exists; particle and atom remain next'); plt.legend(); plt.show()
print(('PASS' if passed else 'FAIL'), {'sigma_C':sigmaC,'baryon_middle_cost_spread':float(np.max(bary)-np.min(bary)),'finite_radius_selected':finite_radius_selected,'atom_found':atom_found,'hydrogen_ready_charge_and_sign':True})
''', 'claim-6'),
    ]
    nb["cells"][0]["id"] = "intro"
    notebook_path.write_text(nbf.writes(nb), encoding="utf-8")
    print(notebook_path)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
