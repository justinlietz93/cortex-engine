inductive Primitive where
  | B
  | Q
  | L
  deriving DecidableEq, Repr

structure InspectState where
  A : Nat
  k : Nat
  u : Nat
  v : Nat
  deriving DecidableEq, Repr

def phasePositions (A : Nat) : Nat := 6 * 2 ^ A

def globalPosition (A k : Nat) : Nat := phasePositions A - 5 + k

def capacity (j : Nat) : Nat :=
  if j = 1 then 2 else if j = 2 then 4 else 2 ^ (2 * j)

def canQ (s : InspectState) : Bool := s.k < phasePositions s.A - 1

def canB (s : InspectState) : Bool :=
  let j := globalPosition s.A s.k
  if canQ s then
    s.v * (s.u + s.v) ≤ capacity j
  else
    s.u * s.v < capacity j

def nextPrimitive (s : InspectState) : Primitive :=
  if canB s then Primitive.B else if canQ s then Primitive.Q else Primitive.L

def firstBoundaryStates : List InspectState := [
  ⟨0, 0, 1, 1⟩,
  ⟨0, 0, 1, 2⟩,
  ⟨0, 1, 1, 2⟩,
  ⟨0, 2, 1, 2⟩,
  ⟨0, 2, 2, 3⟩,
  ⟨0, 2, 3, 5⟩,
  ⟨0, 2, 5, 8⟩,
  ⟨0, 3, 5, 8⟩,
  ⟨0, 3, 8, 13⟩,
  ⟨0, 4, 8, 13⟩,
  ⟨0, 4, 13, 21⟩,
  ⟨0, 4, 21, 34⟩,
  ⟨0, 5, 21, 34⟩,
  ⟨0, 5, 34, 55⟩,
  ⟨0, 5, 55, 89⟩,
  ⟨1, 0, 55, 89⟩
]

example : phasePositions 0 = 6 := by native_decide
example : phasePositions 1 = 12 := by native_decide
example : globalPosition 1 0 = 7 := by native_decide
example : capacity 6 = 4096 := by native_decide
example : capacity 7 = 16384 := by native_decide

example : nextPrimitive ⟨0, 5, 34, 55⟩ = Primitive.B := by native_decide
example : 34 * 55 < capacity 6 := by native_decide
example : 55 * 89 > capacity 6 := by native_decide
example : nextPrimitive ⟨0, 5, 55, 89⟩ = Primitive.L := by native_decide
example : nextPrimitive ⟨1, 0, 55, 89⟩ = Primitive.B := by native_decide

example : firstBoundaryStates.map nextPrimitive = [
  Primitive.B,
  Primitive.Q,
  Primitive.Q,
  Primitive.B,
  Primitive.B,
  Primitive.B,
  Primitive.Q,
  Primitive.B,
  Primitive.Q,
  Primitive.B,
  Primitive.B,
  Primitive.Q,
  Primitive.B,
  Primitive.B,
  Primitive.L,
  Primitive.B
] := by native_decide
