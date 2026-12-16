#!/usr/bin/env bash
#
# start.sh - Start the Student Information System
#
# Steps:
#   1. Check that Docker is running
#   2. Create Docker network (idempotent)
#   3. Create named volume for PostgreSQL data (idempotent)
#   4. Start PostgreSQL container (idempotent)
#   5. Wait for database readiness with pg_isready
#   6. Build the C++ application image
#   7. Run the application container on the same network
#   8. Verify that the application container can reach the database
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if present
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck source=/dev/null
    source "$PROJECT_ROOT/.env"
else
    echo "[start.sh] WARNING: .env not found, using default values (see .env.example)" >&2
fi

NETWORK_NAME="${NETWORK_NAME:-sis-network}"
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"
APP_IMAGE="${APP_IMAGE:-sis-project-app}"

POSTGRES_IMAGE="${POSTGRES_IMAGE:-postgres:latest}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_PASSWORD="${POSTGRES_PASSWORD:-change_me}"
POSTGRES_DB="${POSTGRES_DB:-sis_db}"
DB_PORT="${DB_PORT:-5432}"
DB_WAIT_TIMEOUT="${DB_WAIT_TIMEOUT:-30}"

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
    local state
    state="$(docker container inspect -f '{{.State.Running}}' "$DB_CONTAINER" 2>/dev/null || echo "missing")"

    case "$state" in
        true)
            log "Container '$DB_CONTAINER' is already running, skipping"
            ;;
        false)
            docker start "$DB_CONTAINER" >/dev/null
            log "Started existing container '$DB_CONTAINER'"
            ;;
        *)
            docker run -d \
                --name "$DB_CONTAINER" \
                --network "$NETWORK_NAME" \
                -v "$VOLUME_NAME":/var/lib/postgresql \
                -e POSTGRES_USER="$POSTGRES_USER" \
                -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
                -e POSTGRES_DB="$POSTGRES_DB" \
                "$POSTGRES_IMAGE" >/dev/null
            log "Created and started container '$DB_CONTAINER' ($POSTGRES_IMAGE)"
            ;;
    esac
}

wait_for_database() {
    local elapsed=0
    log "Waiting for PostgreSQL to be ready (timeout ${DB_WAIT_TIMEOUT}s)..."

    # Check over TCP (-h 127.0.0.1): during first-time initialization PostgreSQL
    # runs a temporary server on the Unix socket only, so this avoids a false "ready".
    until docker exec "$DB_CONTAINER" \
            pg_isready -q -h 127.0.0.1 -p "$DB_PORT" -U "$POSTGRES_USER" -d "$POSTGRES_DB" \
            >/dev/null 2>&1; do
        if (( elapsed >= DB_WAIT_TIMEOUT )); then
            err "PostgreSQL did not become ready within ${DB_WAIT_TIMEOUT}s. Last log lines:"
            docker logs --tail 20 "$DB_CONTAINER" >&2 || true
            exit 1
        fi
        sleep 1
        elapsed=$((elapsed + 1))
    done

    log "PostgreSQL is ready (waited ${elapsed}s)"
}

build_app() {
    log "Building application image '$APP_IMAGE'..."
    docker build -q -t "$APP_IMAGE" "$PROJECT_ROOT" >/dev/null
    log "Built image '$APP_IMAGE'"
}

run_app() {
    # The app is stateless, so an old container is replaced to pick up a new image
    if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
        docker rm -f "$APP_CONTAINER" >/dev/null
        log "Removed old container '$APP_CONTAINER'"
    fi

    # Logs are written to ./logs on the host so they survive container replacement
    mkdir -p "$PROJECT_ROOT/logs"

    docker run -d --init \
        --name "$APP_CONTAINER" \
        --network "$NETWORK_NAME" \
        -v "$PROJECT_ROOT/logs":/app/logs \
        -e LOG_FILE=/app/logs/sis.log \
        -e DB_HOST="$DB_CONTAINER" \
        -e DB_PORT="$DB_PORT" \
        -e DB_NAME="$POSTGRES_DB" \
        -e DB_USER="$POSTGRES_USER" \
        -e DB_PASSWORD="$POSTGRES_PASSWORD" \
        "$APP_IMAGE" >/dev/null
    log "Started container '$APP_CONTAINER' on '$NETWORK_NAME'"
}

verify_app_connection() {
    # Opens a TCP connection from the app container to the database by container name
    if docker exec "$APP_CONTAINER" bash -c "exec 3<>/dev/tcp/$DB_CONTAINER/$DB_PORT" >/dev/null 2>&1; then
        log "App container can reach '$DB_CONTAINER:$DB_PORT' over '$NETWORK_NAME'"
    else
        err "App container cannot reach '$DB_CONTAINER:$DB_PORT'"
        exit 1
    fi
}

main() {
    check_docker
    create_network
    create_volume
    start_database
    wait_for_database
    build_app
    run_app
    verify_app_connection
    log "Done. System is up."
}

main "$@"
