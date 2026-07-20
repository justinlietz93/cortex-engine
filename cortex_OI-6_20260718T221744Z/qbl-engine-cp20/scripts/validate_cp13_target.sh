#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-effects-cli -- demo
cargo run -p phase-effects-cli -- stale
cargo run -p phase-effects-cli -- future
make benchmark
