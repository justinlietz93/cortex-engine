import Mathlib
namespace AutonomousGravityJM

def centeredDefect (a b c : ℚ) : ℚ := c - 2*b + a

theorem affine_centered_defect_zero (a d : ℚ) :
    centeredDefect a (a+d) (a+2*d) = 0 := by
  simp [centeredDefect]
  ring

theorem first_native_defect_factor_nonunit :
    (10233665 : ℚ) / 3908808 ≠ 1 := by
  norm_num

end AutonomousGravityJM
