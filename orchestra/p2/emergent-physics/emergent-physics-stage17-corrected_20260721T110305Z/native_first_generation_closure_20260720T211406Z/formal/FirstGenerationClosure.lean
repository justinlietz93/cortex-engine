import Mathlib

namespace NativeFirstGenerationClosure

abbrev X := ℚ

def xL : X := -1
def xQ : X := 1 / 3
def xPhi : X := 1
def xeR : X := -2
def xdR : X := -2 / 3
def xuR : X := 4 / 3
def xnuR : X := 0

 theorem electronYukawaNeutral : -xL + xPhi + xeR = 0 := by
  norm_num [xL, xPhi, xeR]

 theorem downYukawaNeutral : -xQ + xPhi + xdR = 0 := by
  norm_num [xQ, xPhi, xdR]

 theorem upYukawaNeutral : -xQ - xPhi + xuR = 0 := by
  norm_num [xQ, xPhi, xuR]

 theorem neutrinoYukawaNeutral : -xL - xPhi + xnuR = 0 := by
  norm_num [xL, xPhi, xnuR]

 theorem neutrinoCharge : (1 / 2 : ℚ) + xL / 2 = 0 := by
  norm_num [xL]

 theorem electronLeftCharge : (-1 / 2 : ℚ) + xL / 2 = -1 := by
  norm_num [xL]

 theorem upLeftCharge : (1 / 2 : ℚ) + xQ / 2 = 2 / 3 := by
  norm_num [xQ]

 theorem downLeftCharge : (-1 / 2 : ℚ) + xQ / 2 = -1 / 3 := by
  norm_num [xQ]

 theorem electronRightCharge : xeR / 2 = -1 := by
  norm_num [xeR]

 theorem downRightCharge : xdR / 2 = -1 / 3 := by
  norm_num [xdR]

 theorem upRightCharge : xuR / 2 = 2 / 3 := by
  norm_num [xuR]

 theorem su3CubedAnomaly : (2 : ℚ) - 1 - 1 = 0 := by
  norm_num

 theorem su3SquaredU1Anomaly :
    2 * (1 / 2 : ℚ) * (1 / 3) + (1 / 2) * (-4 / 3) + (1 / 2) * (2 / 3) = 0 := by
  norm_num

 theorem su2SquaredU1Anomaly :
    3 * (1 / 2 : ℚ) * (1 / 3) + (1 / 2) * (-1) = 0 := by
  norm_num

 theorem cubicU1Anomaly :
    6 * (1 / 3 : ℚ)^3 + 3 * (-4 / 3 : ℚ)^3 + 3 * (2 / 3 : ℚ)^3 + 2 * (-1 : ℚ)^3 + (2 : ℚ)^3 = 0 := by
  norm_num

 theorem gravitationalU1Anomaly :
    6 * (1 / 3 : ℚ) + 3 * (-4 / 3 : ℚ) + 3 * (2 / 3 : ℚ) + 2 * (-1 : ℚ) + 2 = 0 := by
  norm_num

 theorem weakDoubletParity : (4 : ℕ) % 2 = 0 := by
  norm_num

 theorem unitNormalSquared : (3 : ℚ)^2 / 130 = 9 / 130 := by
  norm_num

end NativeFirstGenerationClosure
