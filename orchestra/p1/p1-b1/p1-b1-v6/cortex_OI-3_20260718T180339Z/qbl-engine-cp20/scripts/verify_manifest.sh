#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
sha256sum --check PACKAGE_MANIFEST_SHA256.txt
