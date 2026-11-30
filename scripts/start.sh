#!/usr/bin/env bash
#
# start.sh - Start the Student Information System
#
# Planned steps (Week 2):
#   1. Create Docker network (idempotent)
#   2. Create named volume for PostgreSQL data (idempotent)
#   3. Start PostgreSQL container
#   4. Wait for database readiness with pg_isready
#   5. Build the C++ application image
#   6. Run the application container on the same network
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if present
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck source=/dev/null
    source "$PROJECT_ROOT/.env"
fi

NETWORK_NAME="${NETWORK_NAME:-sis-network}"
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_IMAGE="${APP_IMAGE:-sis-project-app}"

log() {
    echo "[start.sh] $*"
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        log "ERROR: start failed (exit code $exit_code)"
    fi
}
trap cleanup EXIT

create_network() {
    log "TODO: create network '$NETWORK_NAME' if it does not exist"
}

create_volume() {
    log "TODO: create volume '$VOLUME_NAME' if it does not exist"
}

start_database() {
    log "TODO: start PostgreSQL container '$DB_CONTAINER'"
}

wait_for_database() {
    log "TODO: wait for '$DB_CONTAINER' with pg_isready"
}

build_app() {
    log "TODO: build application image '$APP_IMAGE'"
}

run_app() {
    log "TODO: run application container on '$NETWORK_NAME'"
}

main() {
    create_network
    create_volume
    start_database
    wait_for_database
    build_app
    run_app
    log "Done (skeleton only)."
}

main "$@"
