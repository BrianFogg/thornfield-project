#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
THORNFIELD_DIR="$REPO_ROOT/thornfield"

echo "=== Thornfield: Build Debug (macOS) ==="

cd "$THORNFIELD_DIR"
cmake --build --preset mac-debug

echo
echo "Build complete."
