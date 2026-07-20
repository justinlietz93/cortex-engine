#!/usr/bin/env bash
set -euo pipefail

object=${1:?"usage: audit_kernel_object.sh <object-file>"}

undefined=$(nm -u "$object" || true)
if [[ -n "$undefined" ]]; then
    echo "FAIL: assembly object has undefined symbols"
    echo "$undefined"
    exit 1
fi

disassembly=$(objdump -dr "$object")
if grep -Eiq '\b(syscall|sysenter|int[[:space:]])\b' <<<"$disassembly"; then
    echo "FAIL: assembly kernel contains a system-entry instruction"
    echo "$disassembly"
    exit 1
fi

call_count=$(grep -Eic '\bcall[[:space:]]' <<<"$disassembly" || true)
symbols=$(nm --defined-only "$object" | awk '{print $3}' | grep '^qbl_' | sort | tr '\n' ' ')
echo "PASS: no undefined symbols, external calls, or syscalls"
if [[ "$call_count" -gt 0 ]]; then
    echo "internal assembly calls: $call_count"
fi
echo "symbols: $symbols"
