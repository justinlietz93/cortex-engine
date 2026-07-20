import Mathlib

namespace FirstLQGT

def doubledArea (x₁ y₁ x₂ y₂ : ℚ) : ℚ := x₁ * y₂ - y₁ * x₂

example : doubledArea 1 0 0 1 = 1 := by
  norm_num [doubledArea]


def relativeQuarterTurnFidelity (old active : ℝ) : ℝ :=
  (old ^ 2 + active ^ 2) / (old + active) ^ 2


theorem relativeQuarterTurnFidelity_lt_one
    {old active : ℝ}
    (hOld : 0 < old)
    (hActive : 0 < active) :
    relativeQuarterTurnFidelity old active < 1 := by
  have hSum : 0 < old + active := by linarith
  have hDen : 0 < (old + active) ^ 2 := sq_pos_of_pos hSum
  rw [relativeQuarterTurnFidelity, div_lt_iff₀ hDen]
  nlinarith [mul_pos hOld hActive]


def firstLCurvature (oldNorm c : ℝ) : ℝ :=
  (-2 * c * oldNorm) / (oldNorm + 1 + c ^ 2) ^ 2


theorem firstLCurvature_ne_zero
    {oldNorm c : ℝ}
    (hOld : 0 < oldNorm)
    (hC : 0 < c) :
    firstLCurvature oldNorm c ≠ 0 := by
  unfold firstLCurvature
  apply div_ne_zero
  · nlinarith [mul_pos hC hOld]
  · have hBase : 0 < oldNorm + 1 + c ^ 2 := by positivity
    exact ne_of_gt (sq_pos_of_pos hBase)


def gCC (oldNorm c : ℝ) : ℝ :=
  (oldNorm + 1) / (oldNorm + 1 + c ^ 2) ^ 2


def gPhiPhi (oldNorm c : ℝ) : ℝ :=
  ((1 + c ^ 2) * oldNorm) / (oldNorm + 1 + c ^ 2) ^ 2


theorem firstLMetric_positive
    {oldNorm c : ℝ}
    (hOld : 0 < oldNorm) :
    0 < gCC oldNorm c ∧ 0 < gPhiPhi oldNorm c := by
  have hBase : 0 < oldNorm + 1 + c ^ 2 := by positivity
  have hDen : 0 < (oldNorm + 1 + c ^ 2) ^ 2 := sq_pos_of_pos hBase
  constructor
  · unfold gCC
    exact div_pos (by linarith) hDen
  · unfold gPhiPhi
    exact div_pos (mul_pos (by positivity) hOld) hDen

end FirstLQGT
