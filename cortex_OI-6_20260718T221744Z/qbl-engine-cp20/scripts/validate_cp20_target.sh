#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-multigraph-cli -- demo
cargo run -p phase-multigraph-cli -- disjoint
cargo run -p phase-multigraph-cli -- provision
make benchmark
