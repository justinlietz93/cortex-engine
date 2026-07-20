#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-slice-cli -- demo
cargo run -p phase-slice-cli -- stale
cargo run -p phase-slice-cli -- rollback
make benchmark
