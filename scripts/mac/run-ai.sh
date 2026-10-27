#!/usr/bin/env bash
set -euo pipefail

ENTRY_POINT="${1:-main.py}"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"
AI_DIR="$REPO_ROOT/thornfield-ai"

CPP_MODULE_CANDIDATES=(
    "$REPO_ROOT/thornfield/build/mac"
    "$REPO_ROOT/thornfield/build/mac/Debug"
)

CPP_MODULE_DIR=""
for candidate in "${CPP_MODULE_CANDIDATES[@]}"; do
    if compgen -G "$candidate/thornfield_cpp*.so" >/dev/null; then
        CPP_MODULE_DIR="$candidate"
        break
    fi
done

if [[ -z "$CPP_MODULE_DIR" ]]; then
    echo "thornfield_cpp Python module was not found."
    echo "Run configure-debug.sh and build-debug.sh first."
    exit 1
fi

PYTHON_FILE="$AI_DIR/$ENTRY_POINT"
if [[ ! -f "$PYTHON_FILE" ]]; then
    echo "Python entry point not found: $PYTHON_FILE"
    exit 1
fi

if [[ -n "${PYTHONPATH:-}" ]]; then
    export PYTHONPATH="$CPP_MODULE_DIR:$PYTHONPATH"
else
    export PYTHONPATH="$CPP_MODULE_DIR"
fi

export THORNFIELD_ROOT="$REPO_ROOT"

echo "=== Thornfield: AI ==="
echo "Python entry point: $ENTRY_POINT"
cd "$AI_DIR"
python3 "$ENTRY_POINT"
