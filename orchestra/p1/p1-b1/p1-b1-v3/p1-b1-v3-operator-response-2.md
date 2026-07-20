Confirmed and corrected.

* Previous archive: `/workspace/scratch/2fa017aa9a7c/output/cortex_20260718T064033.zip`
* Previous SHA-256: `b1100c76af4389d8ef5bb39fec8aa72af59f7ec18ad35aafa1165367ac2c0463`
* It contained the Rust workspace, but incorrectly placed the Python verifier inside `orthad-engine/`.

New verified archive:

[cortex_OI-1_20260718T143330Z.zip](sandbox:/workspace/scratch/2fa017aa9a7c/output/cortex_OI-1_20260718T143330Z.zip)

SHA-256:

```text
f4b98a92969607e3cb5160c34ca0413297a072e64a876a55ec03d3a090c68fd1
```

Verification:

* Exact current-tree match: 1,908 files.
* ZIP integrity: passed.
* `orthad-engine/` Cargo workspace: present.
* Workspace crates: `orthad-arithmetic` and `orthad-core`.
* Workspace manifest: all 16 files verified.
* Python files inside `orthad-engine/`: zero.
* Python build commands or dependencies inside the engine: zero.
* Reference oracle moved to repository-level `verification/oi1_reference.py`.

I’ll use `project_checkpoint_YYYYMMDDTHHMMSSZ.zip` naming for every future package, always with a fresh UTC timestamp.
