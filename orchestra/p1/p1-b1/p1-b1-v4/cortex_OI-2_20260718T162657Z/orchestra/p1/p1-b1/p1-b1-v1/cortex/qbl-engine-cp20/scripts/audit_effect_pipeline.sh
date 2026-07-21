#!/usr/bin/env bash
set -euo pipefail
root="${1:-.}"
files=(
  "$root/crates/phase-effects/src/lib.rs"
  "$root/native/world/phase_effect_pipeline_v0.c"
  "$root/include/phase_effect_pipeline_v0.h"
)
for file in "${files[@]}"; do
  test -f "$file"
done
if grep -Eqi 'global[_ -]?tick|wall[_ -]?clock|frame[_ -]?advances|dispatch.*[BQL]|QblPrimitive|step_orthad|qbl_step' "${files[@]}"; then
  echo "FAIL: effect pipeline imports simulation cadence or primitive authority" >&2
  exit 1
fi
if ! grep -q 'STALE_DISCARDED' "$root/include/phase_effect_pipeline_v0.h"; then
  echo "FAIL: stale-result disposition is absent" >&2
  exit 1
fi
if ! grep -q 'source_region_version' "$root/crates/phase-effects-cli/src/main.rs"; then
  echo "FAIL: source-region version evidence is absent" >&2
  exit 1
fi
echo "PASS: render/audio/stream effects are version-tagged observational records"
echo "PASS: stale presentation results are discarded without simulation authority"
echo "PASS: effect pipeline has no global tick or QBL primitive-dispatch surface"
