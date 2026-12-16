#!/usr/bin/env bash
#
# reset.sh - Reset the Student Information System to a clean state
#
# Steps:
#   1. Ask for confirmation (skip with --yes)
#   2. Stop and remove containers and network (runs stop.sh)
#   3. Remove the data volume -> ALL student data is deleted
#
# Usage: ./scripts/reset.sh [--yes]
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if present
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck source=/dev/null
    source "$PROJECT_ROOT/.env"
fi

VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
ASSUME_YES=false

log() {
    echo "[reset.sh] $*"
}

err() {
    echo "[reset.sh] ERROR: $*" >&2
}

usage() {
    echo "Usage: $0 [--yes]"
    echo "  --yes, -y   do not ask for confirmation"
}

parse_args() {
    while [[ $# -gt 0 ]]; do
        case "$1" in
            -y|--yes)
                ASSUME_YES=true
                ;;
            -h|--help)
                usage
                exit 0
                ;;
            *)
                err "unknown option '$1'"
                usage >&2
                exit 1
                ;;
        esac
        shift
    done
}

check_docker() {
    if ! docker info >/dev/null 2>&1; then
        err "Docker is not running. Start Docker Desktop and try again."
        exit 1
    fi
}

confirm() {
    if [[ "$ASSUME_YES" == true ]]; then
        return
    fi
    if [[ ! -t 0 ]]; then
        err "no terminal to ask for confirmation; run with --yes to reset"
        exit 1
    fi
    local answer
    read -r -p "[reset.sh] This deletes ALL student data in volume '$VOLUME_NAME'. Continue? [y/N] " answer
    if [[ ! "$answer" =~ ^[Yy]$ ]]; then
        log "Aborted, nothing was changed."
        exit 0
    fi
}

remove_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        docker volume rm "$VOLUME_NAME" >/dev/null
        log "Removed volume '$VOLUME_NAME'"
    else
        log "Volume '$VOLUME_NAME' does not exist, skipping"
    fi
}

main() {
    parse_args "$@"
    check_docker
    confirm
    "$SCRIPT_DIR/stop.sh"
    remove_volume
    log "Done. Run ./scripts/start.sh to start with an empty database."
}

main "$@"
