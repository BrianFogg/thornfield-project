#!/bin/bash

set -e

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

GAME_SCRIPT="$SCRIPT_DIR/run-game.sh"
OBSERVER_SCRIPT="$SCRIPT_DIR/run-observer.sh"
AI_SCRIPT="$SCRIPT_DIR/run-ai.sh"

GAME_PID=""
OBSERVER_PID=""
AI_PID=""

stop_process_tree() {
    local pid="$1"

    if [ -z "$pid" ]; then
        return
    fi

    local children
    children="$(pgrep -P "$pid" 2>/dev/null || true)"

    for child in $children; do
        stop_process_tree "$child"
    done

    kill "$pid" 2>/dev/null || true
}

force_stop_process_tree() {
    local pid="$1"

    if [ -z "$pid" ]; then
        return
    fi

    local children
    children="$(pgrep -P "$pid" 2>/dev/null || true)"

    for child in $children; do
        force_stop_process_tree "$child"
    done

    kill -9 "$pid" 2>/dev/null || true
}

cleanup() {
    trap - EXIT INT TERM

    echo "Stopping Thornfield stack..."

    stop_process_tree "$AI_PID"
    stop_process_tree "$OBSERVER_PID"
    stop_process_tree "$GAME_PID"

    sleep 1

    force_stop_process_tree "$AI_PID"
    force_stop_process_tree "$OBSERVER_PID"
    force_stop_process_tree "$GAME_PID"

    echo "Thornfield stack stopped."
}

trap cleanup EXIT INT TERM

echo "=== Thornfield: Run Full Stack Hidden (macOS) ==="

echo "Starting Thornfield..."
nohup bash "$GAME_SCRIPT" > /dev/null 2>&1 &
GAME_PID=$!

sleep 1

echo "Starting Observer..."
nohup bash "$OBSERVER_SCRIPT" > /dev/null 2>&1 &
OBSERVER_PID=$!

sleep 1

echo "Starting AI..."
nohup bash "$AI_SCRIPT" > /dev/null 2>&1 &
AI_PID=$!

echo "Thornfield stack launched."
echo "Close Thornfield to stop the full stack."

# Thornfield controls the lifetime of the stack.
wait "$GAME_PID" || true

cleanup