namespace OrthadDeepExecution

structure CompactOrthad where
  completed : List Nat
  activePoints : Nat

def bStep (s : CompactOrthad) : CompactOrthad :=
  { completed := s.completed, activePoints := s.activePoints + 1 }

def qStep (s : CompactOrthad) : CompactOrthad := s

def lStep (s : CompactOrthad) : CompactOrthad :=
  { completed := s.completed ++ [s.activePoints], activePoints := 2 }

def qCount (A : Nat) : Nat := 6 * 2^A - 1

def layerPoints (layerB : Nat) : Nat := layerB + 2

def withinEdges (n : Nat) : Nat := n * (n - 1) / 2

def directedCross (sizes : List Nat) : Nat :=
  let S := sizes.sum
  S*S - (sizes.map (fun n => n*n)).sum

 theorem b_preserves_completed (s : CompactOrthad) :
    (bStep s).completed = s.completed := by rfl

 theorem q_preserves_completed (s : CompactOrthad) :
    (qStep s).completed = s.completed := by rfl

 theorem l_appends_exact_old_layer (s : CompactOrthad) :
    (lStep s).completed = s.completed ++ [s.activePoints] := by rfl

 theorem l_opens_two_point_active (s : CompactOrthad) :
    (lStep s).activePoints = 2 := by rfl

 theorem first_q_count : qCount 0 = 5 := by decide
 theorem second_q_count : qCount 1 = 11 := by decide
 theorem first_layer_points : layerPoints 9 = 11 := by decide
 theorem second_layer_points : layerPoints 18 = 20 := by decide
 theorem first_within_edges : withinEdges 11 = 55 := by decide
 theorem first_mixed_block : 11 * 2 = 22 := by decide
 theorem first_post_L_total_points : 11 + 2 = 13 := by decide
 theorem first_post_L_relation_total : withinEdges 11 + withinEdges 2 + 2*(11*2) = 100 := by decide

#eval qCount 17
#eval layerPoints 1132793

end OrthadDeepExecution
