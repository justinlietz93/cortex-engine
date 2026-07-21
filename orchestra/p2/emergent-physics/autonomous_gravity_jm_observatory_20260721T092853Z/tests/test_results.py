import csv, json, unittest
from fractions import Fraction
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
RESULTS = ROOT / "results"
class Tests(unittest.TestCase):
    def test_gates(self):
        self.assertTrue(all(json.loads((RESULTS/"gate_matrix.json").read_text()).values()))
    def test_l_indices(self):
        rows=list(csv.DictReader((RESULTS/"l_events.csv").open()))
        self.assertEqual([int(r["tick"]) for r in rows],[15,45,103,220,455])
    def test_first_defect(self):
        c=json.loads((RESULTS/"first_gravity_defect_certificate.json").read_text())
        f=Fraction(int(c["multiplicative_burden_defect"]["numerator"]),int(c["multiplicative_burden_defect"]["denominator"]))
        self.assertEqual(f,Fraction(10233665,3908808)); self.assertEqual(c["first_post_light_closure_desynchronization_tick"],22)
    def test_jm(self):
        c=json.loads((RESULTS/"jm_split_certificate.json").read_text())
        self.assertTrue(c["errors_strictly_decrease"])
        self.assertEqual([r["M_over_J"] for r in c["completed_domains"]],[2.0,19/11,35/23,70/47,28/19])
    def test_phi2(self):
        s=json.loads((RESULTS/"summary.json").read_text())
        self.assertLess(s["mature_defect_scaling"]["max_error_domains_2_to_4"],3e-12)
if __name__ == "__main__": unittest.main()
