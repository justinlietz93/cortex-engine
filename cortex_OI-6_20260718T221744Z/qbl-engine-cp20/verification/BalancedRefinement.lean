namespace QBL

def B (pair : Nat × Nat) : Nat × Nat :=
  (pair.2, pair.1 + pair.2)

def BPlus (pair : Nat × Nat) : Nat × Nat :=
  (pair.2, pair.1 + pair.2 + 1)

def iterateB : Nat → Nat × Nat → Nat × Nat
  | 0, pair => pair
  | n + 1, pair => iterateB n (B pair)

def iterateBPlus : Nat → Nat × Nat → Nat × Nat
  | 0, pair => pair
  | n + 1, pair => iterateBPlus n (BPlus pair)

theorem b_definition (u v : Nat) : B (u, v) = (v, u + v) := by
  rfl

theorem canonical_anchor : iterateB 9 (1, 1) = (55, 89) := by
  decide

theorem canonical_product : 55 * 89 = 4895 := by
  decide

theorem next_refinement : B (55, 89) = (89, 144) := by
  decide

theorem perturbed_law_misses_anchor :
    iterateBPlus 9 (1, 1) ≠ (55, 89) := by
  decide

end QBL
