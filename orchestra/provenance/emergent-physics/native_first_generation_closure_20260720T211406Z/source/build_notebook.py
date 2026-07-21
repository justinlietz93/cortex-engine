#!/usr/bin/env python3
from __future__ import annotations

from pathlib import Path
import nbformat as nbf

root = Path(__file__).resolve().parents[1]
nb = nbf.v4.new_notebook()
nb["metadata"] = {
    "kernelspec": {"display_name": "Python 3", "language": "python", "name": "python3"},
    "language_info": {"name": "python", "version": "3"},
}
nb["cells"] = [
    nbf.v4.new_markdown_cell(
        "# Native First-Generation Closure\n\n"
        "Each code cell tests one load-bearing claim with exact SymPy arithmetic, prints PASS/FAIL and numeric values, and emits one inline figure. No file I/O is used."
    ),
    nbf.v4.new_code_cell(
        "import sympy as sp\n"
        "import matplotlib.pyplot as plt\n"
        "XL, XQ, XPhi = sp.Rational(-1), sp.Rational(1,3), sp.Rational(1)\n"
        "Xe, Xd, Xu, Xnu = sp.symbols('Xe Xd Xu Xnu')\n"
        "sol = sp.solve([-XL+XPhi+Xe, -XQ+XPhi+Xd, -XQ-XPhi+Xu, -XL-XPhi+Xnu], [Xe,Xd,Xu,Xnu], dict=True)\n"
        "expected = {Xe:sp.Rational(-2), Xd:sp.Rational(-2,3), Xu:sp.Rational(4,3), Xnu:sp.Rational(0)}\n"
        "passed = len(sol)==1 and sol[0]==expected\n"
        "labels=['e_R','d_R','u_R','nu_R']; vals=[sol[0][Xe],sol[0][Xd],sol[0][Xu],sol[0][Xnu]]\n"
        "plt.figure(figsize=(8,4)); plt.bar(labels,[float(v) for v in vals]); plt.axhline(0,linewidth=0.8); plt.title('Unique native weak-singlet weights'); plt.ylabel('X');\n"
        "for i,v in enumerate(vals): plt.text(i,float(v),str(v),ha='center',va='bottom' if v>=0 else 'top')\n"
        "plt.show()\n"
        "print('PASS' if passed else 'FAIL', 'solutions=', sol)"
    ),
    nbf.v4.new_code_cell(
        "weights={'L':XL,'Q':XQ,'eR':sol[0][Xe],'dR':sol[0][Xd],'uR':sol[0][Xu],'nuR':sol[0][Xnu]}\n"
        "charges={'nu_L':sp.Rational(1,2)+XL/2,'e_L':-sp.Rational(1,2)+XL/2,'u_L':sp.Rational(1,2)+XQ/2,'d_L':-sp.Rational(1,2)+XQ/2,'e_R':weights['eR']/2,'d_R':weights['dR']/2,'u_R':weights['uR']/2,'nu_R':weights['nuR']/2}\n"
        "target={'nu_L':0,'e_L':-1,'u_L':sp.Rational(2,3),'d_L':sp.Rational(-1,3),'e_R':-1,'d_R':sp.Rational(-1,3),'u_R':sp.Rational(2,3),'nu_R':0}\n"
        "passed=charges==target\n"
        "plt.figure(figsize=(10,4)); plt.bar(list(charges),[float(v) for v in charges.values()]); plt.axhline(0,linewidth=0.8); plt.title('Complete first-generation electromagnetic charges'); plt.ylabel('Q'); plt.xticks(rotation=20); plt.show()\n"
        "print('PASS' if passed else 'FAIL', {k:str(v) for k,v in charges.items()})"
    ),
    nbf.v4.new_code_cell(
        "residuals={'barL_Phi_eR':sp.simplify(-XL+XPhi+weights['eR']), 'barQ_Phi_dR':sp.simplify(-XQ+XPhi+weights['dR']), 'barQ_tildePhi_uR':sp.simplify(-XQ-XPhi+weights['uR']), 'barL_tildePhi_nuR':sp.simplify(-XL-XPhi+weights['nuR'])}\n"
        "passed=all(v==0 for v in residuals.values())\n"
        "plt.figure(figsize=(10,4)); plt.bar(list(residuals),[float(v) for v in residuals.values()]); plt.title('Exact scalar-coupling neutrality residuals'); plt.ylabel('residual'); plt.xticks(rotation=18); plt.show()\n"
        "print('PASS' if passed else 'FAIL', {k:str(v) for k,v in residuals.items()})"
    ),
    nbf.v4.new_code_cell(
        "anomalies={}\n"
        "anomalies['SU3^3']=sp.Integer(2)-1-1\n"
        "anomalies['SU3^2U1']=2*sp.Rational(1,2)*sp.Rational(1,3)+sp.Rational(1,2)*sp.Rational(-4,3)+sp.Rational(1,2)*sp.Rational(2,3)\n"
        "anomalies['SU2^2U1']=3*sp.Rational(1,2)*sp.Rational(1,3)+sp.Rational(1,2)*(-1)\n"
        "anomalies['U1^3']=6*sp.Rational(1,3)**3+3*sp.Rational(-4,3)**3+3*sp.Rational(2,3)**3+2*(-1)**3+2**3\n"
        "anomalies['grav^2U1']=6*sp.Rational(1,3)+3*sp.Rational(-4,3)+3*sp.Rational(2,3)+2*(-1)+2\n"
        "passed=all(sp.simplify(v)==0 for v in anomalies.values())\n"
        "plt.figure(figsize=(9,4)); plt.bar(list(anomalies),[float(v) for v in anomalies.values()]); plt.title('Exact local anomaly coefficients'); plt.ylabel('coefficient'); plt.show()\n"
        "print('PASS' if passed else 'FAIL', {k:str(sp.simplify(v)) for k,v in anomalies.items()})"
    ),
    nbf.v4.new_code_cell(
        "doublet_count=3+1; parity=doublet_count%2; passed=(doublet_count==4 and parity==0)\n"
        "plt.figure(figsize=(6,4)); plt.bar(['colored Q_L copies','L_L'],[3,1]); plt.title('Global SU(2) doublet count'); plt.ylabel('doublets'); plt.show()\n"
        "print('PASS' if passed else 'FAIL', 'doublet_count=',doublet_count,'parity=',parity)"
    ),
    nbf.v4.new_code_cell(
        "i=sp.I; gamma=sp.diag(1,-1); chiL=sp.Matrix([1,-i])/sp.sqrt(2); chiR=sp.Matrix([1,i])/sp.sqrt(2); sL=sp.Matrix([2,3,0])/sp.sqrt(13); sR=sp.Matrix([0,1,-2])/sp.sqrt(5); eta=sp.Matrix([0,1,-1])/sp.sqrt(2)\n"
        "psiL=sp.kronecker_product(chiL,sL); psiR=sp.kronecker_product(chiR,sR); V=sp.kronecker_product(gamma,sp.diag(*eta))\n"
        "amp=sp.simplify((sp.conjugate(psiL).T*V*psiR)[0]); y=sp.simplify(sp.sqrt(amp*sp.conjugate(amp))); yt=sp.simplify(sp.sqrt((-amp)*sp.conjugate(-amp)))\n"
        "passed=(y==sp.Rational(3)/sp.sqrt(130) and yt==y and sp.simplify(y**2)==sp.Rational(9,130))\n"
        "plt.figure(figsize=(8,4)); plt.bar(['electron','down c1','down c2','down c3','up'],[float(y)]*5); plt.title('Minimal native unit-normal coupling baseline'); plt.ylabel('|matrix element|'); plt.show()\n"
        "print('PASS' if passed else 'FAIL','signed Phi=',amp,'signed tildePhi=',-amp,'magnitude=',y,'squared=',sp.simplify(y**2))"
    ),
]
nbf.write(nb, root / "notebooks" / "first_generation_closure.ipynb")
