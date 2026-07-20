inductive Primitive where
  | B | Q | L
  deriving DecidableEq, Repr, Inhabited

structure State where
  A : Nat
  u : Nat
  v : Nat
  k : Nat
  quarterTurns : Nat
  deriving DecidableEq, Repr

def phasePositions (A : Nat) : Nat := 6 * 2^A

def globalPosition (s : State) : Nat := phasePositions s.A - 5 + s.k

def capacity (j : Nat) : Nat :=
  if j = 1 then 2 else if j = 2 then 4 else 2^(2*j)

def terminal (s : State) : Bool := s.k = phasePositions s.A - 1

def canB (s : State) : Bool :=
  let c := capacity (globalPosition s)
  if terminal s then
    s.u * s.v < c
  else
    s.v * (s.u + s.v) ≤ c

def canQ (s : State) : Bool := s.k < phasePositions s.A - 1

def step (s : State) : State × Primitive :=
  if canB s then
    ({ s with u := s.v, v := s.u + s.v }, Primitive.B)
  else if canQ s then
    ({ s with k := s.k + 1, quarterTurns := s.quarterTurns + 1 }, Primitive.Q)
  else
    ({ s with A := s.A + 1, k := 0 }, Primitive.L)

def run : Nat → State → List Primitive × State
  | 0, s => ([], s)
  | n+1, s =>
      let (s', p) := step s
      let (word, final) := run n s'
      (p :: word, final)

def init : State := ⟨0,1,1,0,0⟩

example : (run 15 init).1 =
  [Primitive.B, Primitive.Q, Primitive.Q, Primitive.B, Primitive.B,
   Primitive.B, Primitive.Q, Primitive.B, Primitive.Q, Primitive.B,
   Primitive.B, Primitive.Q, Primitive.B, Primitive.B, Primitive.L] := by
  decide

example : (run 15 init).2 = ⟨1,55,89,0,5⟩ := by
  decide

example : (step ⟨1,55,89,0,5⟩).1 = ⟨1,89,144,0,5⟩ := by
  decide

example : (run 64 init).2 = ⟨2,63245986,102334155,8,24⟩ := by
  decide

example : (run 64 init).1.get! 63 = Primitive.B := by
  decide
