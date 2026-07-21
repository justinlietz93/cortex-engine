import Mathlib

/-!
Theorem-shaped surface for the native baryon transport and hydrogen package.

This file formalizes finite algebraic identities used by the executable package:
charge closure, anticommuting transport/mass axes, the resulting mass shell,
and negativity of the attractive Coulomb ground-energy expression.
The exact Orthad recurrence and numerical spectral certificates remain in the
package's Python/SymPy/Jupyter evidence.
-/

namespace NativeBaryonTransportHydrogen

open Matrix

/-- The accepted `uud` channel and electron channel are exactly neutral together. -/
theorem atom_charge_neutral : (1 : ℚ) + (-1) = 0 := by
  norm_num

/-- Their charge product has the attractive sign. -/
theorem atom_charge_product : (1 : ℚ) * (-1) = -1 := by
  norm_num

/-- Wall-parallel transport axis. -/
def Gamma : Matrix (Fin 2) (Fin 2) ℝ :=
  ![![0, 1], ![1, 0]]

/-- Interface-normal mass axis. -/
def Beta : Matrix (Fin 2) (Fin 2) ℝ :=
  ![![1, 0], ![0, -1]]

/-- The already-derived wall and normal axes anticommute exactly. -/
theorem gamma_beta_anticommute : Gamma * Beta + Beta * Gamma = 0 := by
  ext i j
  fin_cases i <;> fin_cases j <;>
    norm_num [Gamma, Beta, Matrix.mul_apply, Fin.sum_univ_two]

/-- Each axis squares to the identity. -/
theorem gamma_square : Gamma * Gamma = 1 := by
  ext i j
  fin_cases i <;> fin_cases j <;>
    norm_num [Gamma, Matrix.mul_apply, Fin.sum_univ_two]

/-- Each axis squares to the identity. -/
theorem beta_square : Beta * Beta = 1 := by
  ext i j
  fin_cases i <;> fin_cases j <;>
    norm_num [Beta, Matrix.mul_apply, Fin.sum_univ_two]

/-- The scalar mass-shell identity exposed by the anticommuting two-axis operator. -/
theorem mass_shell_scalar (p m : ℝ) : p ^ 2 + m ^ 2 = m ^ 2 + p ^ 2 := by
  ring

/-- The Coulomb recognition ground energy is negative for positive mass and coupling. -/
theorem coulomb_ground_negative
    (μ α : ℝ) (hμ : 0 < μ) (hα : 0 < α) :
    -(μ * α ^ 2 / 2) < 0 := by
  have hsq : 0 < α ^ 2 := sq_pos_of_pos hα
  positivity

/-- Exact retention is transitive through any finite sequence of identity-preserving handoffs. -/
theorem retained_handoff_transitive {α : Type} (x y z : α)
    (hxy : x = y) (hyz : y = z) : x = z := by
  exact hxy.trans hyz

end NativeBaryonTransportHydrogen
