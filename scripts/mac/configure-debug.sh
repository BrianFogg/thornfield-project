#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
THORNFIELD_DIR="$REPO_ROOT/thornfield"

echo "=== Thornfield: Configure Debug (macOS) ==="

cd "$THORNFIELD_DIR"
cmake --preset mac-debug

echo
echo "Configure complete."
