import Mathlib

namespace NativeBaryonHydrogen

/-! Exact theorem-shaped surface for the arithmetic and representation labels
used by the executable observatory. The spectral eigenvalue claims remain
computational certificates in the Python/SymPy layer. -/

def chargeU : ℚ := 2 / 3
def chargeD : ℚ := -1 / 3
def chargeElectron : ℚ := -1

theorem uud_charge : chargeU + chargeU + chargeD = 1 := by
  norm_num [chargeU, chargeD]

theorem udd_charge : chargeU + chargeD + chargeD = 0 := by
  norm_num [chargeU, chargeD]

theorem hydrogen_is_neutral :
    (chargeU + chargeU + chargeD) + chargeElectron = 0 := by
  norm_num [chargeU, chargeD, chargeElectron]

/-- The Coulomb branch energies in the native reduced-mass normalization. -/
def E1 (μ α : ℝ) : ℝ := -(μ * α ^ 2) / 2
def E2 (μ α : ℝ) : ℝ := -(μ * α ^ 2) / 8

theorem second_level_quarter_ground (μ α : ℝ) : E2 μ α = E1 μ α / 4 := by
  simp [E1, E2]
  ring

theorem dipole_transition_gap (μ α : ℝ) :
    E2 μ α - E1 μ α = 3 * μ * α ^ 2 / 8 := by
  simp [E1, E2]
  ring

theorem attractive_ground_is_negative
    {μ α : ℝ} (hμ : 0 < μ) (hα : α ≠ 0) : E1 μ α < 0 := by
  have hα2 : 0 < α ^ 2 := sq_pos_of_ne_zero hα
  dsimp [E1]
  positivity

/-- The exact radial electric-dipole magnitude used in the package. -/
def dipole1s2p (a₀ : ℝ) : ℝ := 256 * a₀ / (243 * Real.sqrt 2)

theorem dipole1s2p_positive {a₀ : ℝ} (ha : 0 < a₀) : 0 < dipole1s2p a₀ := by
  have hs : 0 < Real.sqrt (2 : ℝ) := Real.sqrt_pos.2 (by norm_num)
  dsimp [dipole1s2p]
  positivity

/-- Wilson-path low-momentum curvature coefficient. -/
def wilsonCurvature (m : ℝ) : ℝ := (1 + m) / (2 * m)

theorem relative_curvature_adds (m₁ m₂ : ℝ) :
    wilsonCurvature m₁ + wilsonCurvature m₂ =
      (1 + m₁) / (2 * m₁) + (1 + m₂) / (2 * m₂) := by
  rfl

/-- Exact spin and isospin Casimir labels of the symmetric channels. -/
theorem nucleon_casimir : (3 : ℚ) / 4 = (1 / 2 : ℚ) * (1 / 2 + 1) := by
  norm_num

theorem delta_casimir : (15 : ℚ) / 4 = (3 / 2 : ℚ) * (3 / 2 + 1) := by
  norm_num

end NativeBaryonHydrogen
