#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-graph-cli -- demo
cargo run -p phase-graph-cli -- canonical
cargo run -p phase-graph-cli -- corrupt
cargo run -p phase-graph-cli -- provision
make benchmark
