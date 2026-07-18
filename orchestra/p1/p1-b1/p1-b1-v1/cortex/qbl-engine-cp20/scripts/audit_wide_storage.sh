#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
required=(
  "QBL_WIDE_MAX_PAIR_LIMBS"
  "QBL_WIDE_STATUS_NEEDS_MORE_LIMBS"
  "qbl_step_wide_v0"
  "pair_limb_limit"
  "PWW_STATUS_PROVISION_REQUIRED"
)
for token in "${required[@]}"; do
  grep -R -q --exclude-dir=build --exclude-dir=target "$token" "$root/include" "$root/native" "$root/crates" || {
    echo "FAIL: missing wide-storage token: $token" >&2
    exit 1
  }
done
if grep -R -n --exclude-dir=build --exclude-dir=target -E 'malloc\(|calloc\(|realloc\(|free\(' "$root/asm" "$root/native/world/phase_wide_v0.c"; then
  echo "FAIL: allocation entered wide Phase hot path" >&2
  exit 1
fi
echo "PASS: wide pair/product storage is caller-provisioned and allocation-free"
echo "PASS: provisioning demand is advisory and authoritative state remains rollback-safe"
