import Mathlib

namespace NativeColorSingletComposites

abbrev ColorVec := Fin 2 → ℚ

private def red : ColorVec
  | 0 => 1
  | 1 => 1

private def green : ColorVec
  | 0 => -1
  | 1 => 1

private def blue : ColorVec
  | 0 => 0
  | 1 => -2

private def zeroColor : ColorVec := fun _ => 0

private def addColor (a b : ColorVec) : ColorVec := fun i => a i + b i

private def negColor (a : ColorVec) : ColorVec := fun i => -a i

private theorem red_green_blue_close :
    addColor (addColor red green) blue = zeroColor := by
  funext i
  fin_cases i <;> norm_num [addColor, red, green, blue, zeroColor]

private theorem meson_color_closes (q : ColorVec) :
    addColor q (negColor q) = zeroColor := by
  funext i
  simp [addColor, negColor, zeroColor]

private def triality (nTriplet nAntiTriplet : ℕ) : ℕ :=
  (nTriplet + 2 * nAntiTriplet) % 3

private theorem meson_triality_zero : triality 1 1 = 0 := by
  norm_num [triality]

private theorem baryon_triality_zero : triality 3 0 = 0 := by
  norm_num [triality]

private theorem one_quark_triality_nonzero : triality 1 0 = 1 := by
  norm_num [triality]

private theorem two_quark_triality_nonzero : triality 2 0 = 2 := by
  norm_num [triality]

private def qU : ℚ := 2 / 3
private def qD : ℚ := -1 / 3
private def qE : ℚ := -1

private theorem uud_charge : qU + qU + qD = 1 := by
  norm_num [qU, qD]

private theorem udd_charge : qU + qD + qD = 0 := by
  norm_num [qU, qD]

private theorem charged_meson : qU - qD = 1 := by
  norm_num [qU, qD]

private theorem hydrogen_total_charge : qU + qU + qD + qE = 0 := by
  norm_num [qU, qD, qE]

private theorem baryon_chain_span_telescopes (x₁ x₂ x₃ : ℚ) :
    (x₂ - x₁) + (x₃ - x₂) = x₃ - x₁ := by
  ring

private theorem meson_chain_span_nonnegative
    (x₁ x₂ : ℚ) (h : x₁ ≤ x₂) : 0 ≤ x₂ - x₁ := by
  linarith

private theorem positive_tension_monotone
    (σ r₁ r₂ : ℚ) (hσ : 0 < σ) (hr : r₁ < r₂) :
    σ * r₁ < σ * r₂ := by
  nlinarith

end NativeColorSingletComposites
