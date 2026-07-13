#!/usr/bin/env bash
set -euo pipefail

root=${1:-.}
world="$root/crates/world-core/src/lib.rs"

forbidden_patterns=(
  'modulo-4'
  'modulo-64'
  '64 Hz'
  'advance_per_world_transition = true'
  'periodic_carry_scheduler = true'
  'qbl_kernel::step'
  'qbl_step_orthad'
  'record-trace'
  'word_length'
  'word_bytes'
)

for pattern in "${forbidden_patterns[@]}"; do
  if grep -Fq "$pattern" "$world"; then
    echo "FAIL: world-core contains forbidden authority coupling: $pattern" >&2
    exit 1
  fi
done

if ! grep -Fq 'XiPortStatus::NotDerived' "$world"; then
  echo 'FAIL: inert Xi world-admission port is missing' >&2
  exit 1
fi

if ! grep -Fq 'if causes.is_empty()' "$world"; then
  echo 'FAIL: explicit no-work gate is missing' >&2
  exit 1
fi

echo 'PASS: world-core has no imported QBL/Xi scheduler or persistent word dependency'
echo 'PASS: no-work and inert world-admission boundaries are present'
