#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
OBSERVER_DIR="$REPO_ROOT/thornfield-observer"

if ! command -v cargo >/dev/null 2>&1; then
    echo "Cargo was not found in PATH."
    exit 1
fi

echo "=== Thornfield: Observer ==="
cd "$OBSERVER_DIR"
cargo run
