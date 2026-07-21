#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-return-cli -- demo
cargo run -p phase-return-cli -- corrupt
cargo run -p phase-return-cli -- provision
make benchmark
