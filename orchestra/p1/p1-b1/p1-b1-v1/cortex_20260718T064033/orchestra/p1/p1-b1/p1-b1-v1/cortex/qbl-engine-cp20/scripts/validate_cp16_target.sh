#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-traversal-cli -- demo
cargo run -p phase-traversal-cli -- stale
cargo run -p phase-traversal-cli -- provision
make benchmark
