#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
THORNFIELD_DIR="$REPO_ROOT/thornfield"

CANDIDATES=(
    "$THORNFIELD_DIR/build/mac/thornfield"
    "$THORNFIELD_DIR/build/mac/Debug/thornfield"
)

GAME_EXE=""
for candidate in "${CANDIDATES[@]}"; do
    if [[ -x "$candidate" ]]; then
        GAME_EXE="$candidate"
        break
    fi
done

if [[ -z "$GAME_EXE" ]]; then
    echo "thornfield executable was not found."
    echo "Run configure-debug.sh and build-debug.sh first."
    exit 1
fi

echo "=== Thornfield: Game ==="
cd "$THORNFIELD_DIR"
"$GAME_EXE"
