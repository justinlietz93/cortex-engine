inductive Primitive where
  | B
  | Q
  | L
  deriving DecidableEq, Repr

namespace Primitive

def code : Primitive → Nat
  | B => 1
  | Q => 2
  | L => 3

 theorem code_pos (p : Primitive) : 0 < code p := by
  cases p <;> decide

 theorem code_le_three (p : Primitive) : code p ≤ 3 := by
  cases p <;> decide

 theorem code_injective : Function.Injective code := by
  intro a b h
  cases a <;> cases b <;> simp [code] at h ⊢

end Primitive

/-- Four two-bit primitive slots fit in one eight-bit byte. -/
theorem four_slots_are_eight_bits : 4 * 2 = 8 := by decide

/-- The live primitive codes reserve zero as the unused-slot witness. -/
theorem zero_is_not_a_primitive_code (p : Primitive) : Primitive.code p ≠ 0 := by
  exact Nat.ne_of_gt (Primitive.code_pos p)
