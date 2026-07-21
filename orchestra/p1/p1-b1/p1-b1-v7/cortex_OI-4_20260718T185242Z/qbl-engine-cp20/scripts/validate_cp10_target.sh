#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-region-cli -- region-demo
cargo run -p phase-region-cli -- rollback
cargo run -p phase-region-cli -- disjoint
make benchmark
