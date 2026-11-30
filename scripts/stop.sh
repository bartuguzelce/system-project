#!/usr/bin/env bash
#
# stop.sh - Stop the Student Information System
#
# Planned steps (Week 2):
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
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"

log() {
    echo "[stop.sh] $*"
}

stop_container() {
    local name="$1"
    log "TODO: stop and remove container '$name' if it exists"
}

remove_network() {
    log "TODO: remove network '$NETWORK_NAME' if it exists"
}

main() {
    stop_container "$APP_CONTAINER"
    stop_container "$DB_CONTAINER"
    remove_network
    log "Done (skeleton only)."
}

main "$@"
