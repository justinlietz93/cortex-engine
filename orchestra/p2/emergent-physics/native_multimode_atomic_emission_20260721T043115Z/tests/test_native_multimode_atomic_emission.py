from __future__ import annotations

import hashlib
import importlib.util
import unittest
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "native_multimode_atomic_emission",
    ROOT / "source" / "native_multimode_atomic_emission.py",
)
assert SPEC and SPEC.loader
MODULE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MODULE)


class NativeMultimodeAtomicEmissionTests(unittest.TestCase):
    def test_exact_envelope_reconstruction(self) -> None:
        envelope, metadata = MODULE.reconstruct_domain16_envelope()
        path = ROOT / "results" / "_test_envelope.npy"
        np.save(path, envelope)
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        path.unlink()
        self.assertEqual(digest, MODULE.EXPECTED_ENVELOPE_SHA256)
        self.assertEqual(metadata["l_events"], MODULE.EXPECTED_L_EVENTS)
        self.assertEqual(metadata["domain16_q_budget"], MODULE.EXPECTED_Q_BUDGET)

    def test_exchange_hamiltonian_is_hermitian(self) -> None:
        gaps = np.array([1.0, 2.0])
        dipoles = np.array([3.0, -4.0])
        harmonics = np.array([1, 2, 3])
        amplitudes = np.array([0.0, 0.1, 0.2, 0.3])
        phases = np.array([0.0, 0.2, -0.3, 0.4])
        matrix = MODULE.build_exchange_hamiltonian(gaps, dipoles, harmonics, amplitudes, phases, 11)
        self.assertTrue(np.allclose(matrix, matrix.conjugate().T, atol=1e-14))

    def test_zero_field_initial_state_is_normalized(self) -> None:
        matrix = np.diag([1.0, 2.0]).astype(complex)
        values, vectors, coefficients = MODULE.diagonal_evolution(matrix)
        state = MODULE.state_at(values, vectors, coefficients, 0.0)
        self.assertAlmostEqual(float(np.vdot(state, state).real), 1.0, places=14)
        self.assertAlmostEqual(float(abs(state[1]) ** 2), 0.0, places=14)


if __name__ == "__main__":
    unittest.main()
