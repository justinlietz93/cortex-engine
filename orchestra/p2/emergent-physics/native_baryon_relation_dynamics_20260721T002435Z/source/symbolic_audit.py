#!/usr/bin/env python3
from __future__ import annotations

import json
from itertools import permutations
from pathlib import Path

import sympy as sp


def reversal(n: int) -> sp.Matrix:
    return sp.Matrix([[1 if i + j == n - 1 else 0 for j in range(n)] for i in range(n)])


def b_map(n: int, c: sp.Symbol) -> sp.Matrix:
    s = sp.zeros(n + 1, n)
    s[0, 0] = 1
    s[1, 1] = c
    for j in range(1, n):
        s[j + 1, j] = 1
    return s


def excess(n: int, c: sp.Symbol) -> sp.Matrix:
    v = sp.zeros(n + 1, 1)
    v[1] = 1
    for j in range(2, n - 1):
        v[j] = 1 - c
    v[n - 1] = 1
    return v


def su3() -> list[sp.Matrix]:
    I = sp.I
    sqrt3 = sp.sqrt(3)
    return [
        sp.Matrix([[0, sp.Rational(1,2), 0],[sp.Rational(1,2),0,0],[0,0,0]]),
        sp.Matrix([[0,-I/2,0],[I/2,0,0],[0,0,0]]),
        sp.diag(sp.Rational(1,2),-sp.Rational(1,2),0),
        sp.Matrix([[0,0,sp.Rational(1,2)],[0,0,0],[sp.Rational(1,2),0,0]]),
        sp.Matrix([[0,0,-I/2],[0,0,0],[I/2,0,0]]),
        sp.Matrix([[0,0,0],[0,0,sp.Rational(1,2)],[0,sp.Rational(1,2),0]]),
        sp.Matrix([[0,0,0],[0,0,-I/2],[0,I/2,0]]),
        sp.diag(1,1,-2)/(2*sqrt3),
    ]


def kron(*matrices: sp.Matrix) -> sp.Matrix:
    out = matrices[0]
    for matrix in matrices[1:]:
        out = sp.kronecker_product(out, matrix)
    return out


def parity(p: tuple[int,int,int]) -> int:
    inv = sum(1 for i in range(3) for j in range(i+1,3) if p[i] > p[j])
    return -1 if inv % 2 else 1


def main() -> int:
    package = Path(__file__).resolve().parents[1]
    c = sp.symbols('c')
    defect_checks = []
    for n in range(3, 13):
        d = reversal(n+1)*b_map(n,c)-b_map(n,c)*reversal(n)
        chi = excess(n,c)
        residual = [sp.simplify(x) for x in d.T*chi]
        defect_checks.append({
            'n': n,
            'rank_generic': int(d.subs(c, sp.Rational(2,5)).rank()),
            'expected_rank': n-2,
            'source_nullity': n-int(d.subs(c, sp.Rational(2,5)).rank()),
            'target_nullity': n+1-int(d.subs(c, sp.Rational(2,5)).rank()),
            'excess_residual_zero': all(x == 0 for x in residual),
        })

    gens = su3()
    eye = sp.eye(3)
    total = [kron(t,eye,eye)+kron(eye,t,eye)+kron(eye,eye,t) for t in gens]
    eps = sp.zeros(27,1)
    for p in permutations(range(3)):
        eps[p[0]*9+p[1]*3+p[2],0] = sp.Rational(parity(p),1)/sp.sqrt(6)
    actions = [g*eps for g in total]
    color_zero = all(all(sp.simplify(x)==0 for x in action) for action in actions)
    stack = total[0]
    for g in total[1:]:
        stack = stack.col_join(g)
    color_nullity = 27-stack.rank()

    pair_ops=[]
    for slots in [(0,1),(0,2),(1,2)]:
        op=sp.zeros(27,27)
        for t in gens:
            mats=[eye,eye,eye]
            mats[slots[0]]=t
            mats[slots[1]]=t
            op += kron(*mats)
        pair_ops.append(sp.simplify((eps.T.conjugate()*op*eps)[0]))

    payload = {
        'defect_checks': defect_checks,
        'all_symbolic_excess_residuals_zero': all(row['excess_residual_zero'] for row in defect_checks),
        'all_generic_ranks_equal_n_minus_2': all(row['rank_generic']==row['expected_rank'] for row in defect_checks),
        'all_source_nullities_two': all(row['source_nullity']==2 for row in defect_checks),
        'all_target_nullities_three': all(row['target_nullity']==3 for row in defect_checks),
        'color_singlet_generator_actions_zero': color_zero,
        'color_singlet_kernel_dimension': int(color_nullity),
        'baryon_pair_correlations': [str(x) for x in pair_ops],
        'kronecker_sum_kernel_rule': 'dim ker(K1 boxplus K2 boxplus K3) = product dim ker(Ka) for positive-semidefinite Ka',
        'kronecker_sum_result_for_chiral_interiors': 1,
        'status': bool(
            all(row['excess_residual_zero'] and row['rank_generic']==row['expected_rank'] for row in defect_checks)
            and color_zero and color_nullity==1 and pair_ops==[-sp.Rational(2,3)]*3
        ),
    }
    out=package/'results'/'independent_symbolic_audit.json'
    out.write_text(json.dumps(payload,indent=2,sort_keys=True)+'\n',encoding='utf-8')
    print(json.dumps(payload,indent=2,sort_keys=True))
    return 0 if payload['status'] else 1


if __name__=='__main__':
    raise SystemExit(main())
