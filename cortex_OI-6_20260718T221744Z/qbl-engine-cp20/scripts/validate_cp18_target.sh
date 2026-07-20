#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-route-cli -- demo
cargo run -p phase-route-cli -- corrupt
cargo run -p phase-route-cli -- provision
make benchmark
