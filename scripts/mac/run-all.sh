#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
AI_ENTRY_POINT="$REPO_ROOT/thornfield-ai/main.py"

echo "=== Thornfield: Configure ==="
"$SCRIPT_DIR/configure-debug.sh"

echo
echo "=== Thornfield: Build ==="
"$SCRIPT_DIR/build-debug.sh"

echo
echo "=== Thornfield: Starting Observer ==="
osascript -e "tell application \"Terminal\" to do script \"cd '$REPO_ROOT' && '$SCRIPT_DIR/run-observer.sh'\""

sleep 1

echo "=== Thornfield: Starting Game ==="
osascript -e "tell application \"Terminal\" to do script \"cd '$REPO_ROOT' && '$SCRIPT_DIR/run-game.sh'\""

if [[ -f "$AI_ENTRY_POINT" ]]; then
    echo "=== Thornfield: Starting AI ==="
    osascript -e "tell application \"Terminal\" to do script \"cd '$REPO_ROOT' && '$SCRIPT_DIR/run-ai.sh'\""
else
    echo
    echo "AI not started because thornfield-ai/main.py does not exist yet."
fi
