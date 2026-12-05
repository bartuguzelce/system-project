#!/usr/bin/env bash
#
# start.sh - Start the Student Information System
#
# Steps:
#   1. Check that Docker is running
#   2. Create Docker network (idempotent)
#   3. Create named volume for PostgreSQL data (idempotent)
#   4. Start PostgreSQL container                   (TODO - #15)
#   5. Wait for database readiness with pg_isready  (TODO - #15)
#   6. Build the C++ application image              (TODO - #16)
#   7. Run the application container               (TODO - #16)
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

err() {
    echo "[start.sh] ERROR: $*" >&2
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        err "start failed (exit code $exit_code)"
    fi
}
trap cleanup EXIT

check_docker() {
    if ! docker info >/dev/null 2>&1; then
        err "Docker is not running. Start Docker Desktop and try again."
        exit 1
    fi
    log "Docker is running"
}

create_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        log "Network '$NETWORK_NAME' already exists, skipping"
    else
        docker network create --driver bridge "$NETWORK_NAME" >/dev/null
        log "Created network '$NETWORK_NAME'"
    fi
}

create_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        log "Volume '$VOLUME_NAME' already exists, skipping"
    else
        docker volume create "$VOLUME_NAME" >/dev/null
        log "Created volume '$VOLUME_NAME'"
    fi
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
    check_docker
    create_network
    create_volume
    start_database
    wait_for_database
    build_app
    run_app
    log "Done."
}

main "$@"
