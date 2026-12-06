#!/usr/bin/env bash
#
# status.sh - Show the status of the Student Information System
#
# Shows the state of both containers, the network and the volume,
# checks whether PostgreSQL accepts connections and prints an overall result.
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
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
DB_PORT="${DB_PORT:-5432}"

check_docker() {
    if ! docker info >/dev/null 2>&1; then
        echo "[status.sh] Docker: not running"
        exit 1
    fi
}

# Prints the container state (running, exited, ...) or "not found".
# The output is only used when inspect succeeds, because for a missing
# container docker prints an empty line before failing.
container_state() {
    local state
    if state="$(docker container inspect -f '{{.State.Status}}' "$1" 2>/dev/null)"; then
        echo "$state"
    else
        echo "not found"
    fi
}

# Usage: resource_state network|volume NAME
resource_state() {
    if docker "$1" inspect "$2" >/dev/null 2>&1; then
        echo "exists"
    else
        echo "not found"
    fi
}

main() {
    check_docker

    local app_state db_state db_ready="no"
    app_state="$(container_state "$APP_CONTAINER")"
    db_state="$(container_state "$DB_CONTAINER")"

    if [[ "$db_state" == "running" ]] && docker exec "$DB_CONTAINER" \
            pg_isready -q -h 127.0.0.1 -p "$DB_PORT" -U "$POSTGRES_USER" >/dev/null 2>&1; then
        db_ready="yes"
    fi

    echo "=== Student Information System status ==="
    echo "Containers:"
    printf '  %-14s %s\n' "$APP_CONTAINER" "$app_state"
    printf '  %-14s %s (accepting connections: %s)\n' "$DB_CONTAINER" "$db_state" "$db_ready"
    echo "Network:"
    printf '  %-14s %s\n' "$NETWORK_NAME" "$(resource_state network "$NETWORK_NAME")"
    echo "Volume:"
    printf '  %-14s %s\n' "$VOLUME_NAME" "$(resource_state volume "$VOLUME_NAME")"

    if [[ "$app_state" == "running" && "$db_ready" == "yes" ]]; then
        echo "Overall: UP"
    else
        echo "Overall: DOWN"
    fi
}

main "$@"
