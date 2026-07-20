#!/usr/bin/env bash
set -euo pipefail
make clean
make check
make sanitizer
cargo test --workspace
cargo run -p phase-completions-cli -- demo
cargo run -p phase-completions-cli -- duplicate
cargo run -p phase-completions-cli -- mismatch
make benchmark
