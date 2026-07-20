OI-5 is complete and packaged:

[Download cortex_OI-5_20260718T193344Z.zip](sandbox:/workspace/scratch/2fa017aa9a7c/cortex_OI-5_20260718T193344Z.zip)

* SHA-256: `d6d4de867bdb71c0b8b3c72cb487ad52ce7c30ccaa6f9eebe21c7e9e5c6a6948`
* Exact path: `/workspace/scratch/2fa017aa9a7c/cortex_OI-5_20260718T193344Z.zip`
* Size: 263,405,470 bytes
* ZIP integrity: PASS

OI-5 adds ADR-0020 and the `cortex-world-admission` crate. The production registry remains intentionally empty pending a separately ratified domain mapping. Synthetic policies are test-only, so M5 is not prematurely claimed.

Validation passed:

* 59 Rust unit tests and 7 doctests, no warnings
* CP0–CP20 native and Rust regressions
* All five offline suites; OI-5 passes 17/17 controls
* Frozen CP0–CP20 tree remains byte-identical
* All checksum inventories verify
* Rust workspace and new admission crate confirmed inside the ZIP
* No Python, `target/`, build output, or cache directories inside `orthad-engine/`
* Retained `archive.zip` also passes integrity verification

Rust 1.77 target confirmation remains the final external check. Expected unit counts are `3, 8, 4, 41, 3`, plus 7 doctests.
