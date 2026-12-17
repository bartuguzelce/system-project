#!/usr/bin/env bash
#
# stop.sh - Stop the Student Information System
#
# Steps:
#   1. Stop and remove the application container
#   2. Stop and remove the PostgreSQL container
#   3. Remove the Docker network
#   NOTE: The data volume is NOT removed (use reset.sh for that)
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
APP_CONTAINER="${APP_CONTAINER:-sis-app}"

log() {
    echo "[stop.sh] $*"
}

err() {
    echo "[stop.sh] ERROR: $*" >&2
}

check_docker() {
    if ! docker info >/dev/null 2>&1; then
        err "Docker is not running. Start Docker Desktop and try again."
        exit 1
    fi
}

stop_container() {
    local name="$1"
    if docker container inspect "$name" >/dev/null 2>&1; then
        # docker stop sends SIGTERM first, so PostgreSQL can shut down cleanly
        docker stop "$name" >/dev/null
        docker rm "$name" >/dev/null
        log "Stopped and removed container '$name'"
    else
        log "Container '$name' does not exist, skipping"
    fi
}

remove_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        docker network rm "$NETWORK_NAME" >/dev/null
        log "Removed network '$NETWORK_NAME'"
    else
        log "Network '$NETWORK_NAME' does not exist, skipping"
    fi
}

main() {
    check_docker
    stop_container "$APP_CONTAINER"
    stop_container "$DB_CONTAINER"
    remove_network
    log "Done. Data volume '$VOLUME_NAME' was kept."
}

main "$@"
