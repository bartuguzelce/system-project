#!/usr/bin/env bash
#
# test.sh - Run the unit and integration tests inside the running app container
#
# The tests are compiled into the application image (see Dockerfile).
# Integration tests use a separate database (sis_test), so real data is never touched.
#
# Usage: ./scripts/test.sh [unit|integration|all]   (default: all)
#        Start the system first: ./scripts/start.sh
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if present
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck source=/dev/null
    source "$PROJECT_ROOT/.env"
fi

APP_CONTAINER="${APP_CONTAINER:-sis-app}"
SUITE="${1:-all}"

log() {
    echo "[test.sh] $*"
}

err() {
    echo "[test.sh] ERROR: $*" >&2
}

check_container() {
    if [[ "$(docker container inspect -f '{{.State.Running}}' "$APP_CONTAINER" 2>/dev/null)" != "true" ]]; then
        err "container '$APP_CONTAINER' is not running. Start the system with ./scripts/start.sh"
        exit 1
    fi
}

run_ctest() {
    # ctest returns a non-zero exit code if any test fails, so set -e stops the script
    docker exec "$APP_CONTAINER" ctest --test-dir /app/build --output-on-failure "$@"
}

main() {
    check_container
    case "$SUITE" in
        unit)
            log "Running unit tests..."
            run_ctest -L unit
            ;;
        integration)
            log "Running integration tests..."
            run_ctest -L integration
            ;;
        all)
            log "Running all tests..."
            run_ctest
            ;;
        *)
            err "unknown suite '$SUITE' (use: unit, integration or all)"
            exit 1
            ;;
    esac
    log "All tests passed."
}

main
