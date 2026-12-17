#!/usr/bin/env bash
# Run against Docker without loading the project's .env or touching its resources.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
prefix="sis-test-$$-$RANDOM"
export DB_CONTAINER="$prefix-db" APP_CONTAINER="$prefix-app"
export NETWORK_NAME="$prefix-net" VOLUME_NAME="$prefix-data"
export APP_IMAGE="$prefix-image"
# PostgreSQL listens on 5432. The unused port makes the failure deterministic.
export DB_PORT=65432 DB_WAIT_TIMEOUT=0

cleanup() {
    docker rm -f "$APP_CONTAINER" "$DB_CONTAINER" >/dev/null 2>&1 || true
    docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
    docker volume rm "$VOLUME_NAME" >/dev/null 2>&1 || true
    rm -rf "$tmp"
}

expect_timeout() {
    local result=0
    "$tmp/scripts/start.sh" >"$tmp/start.log" 2>&1 || result=$?
    if [[ $result != 1 ]] || ! grep -q 'PostgreSQL did not become ready' "$tmp/start.log"; then
        cat "$tmp/start.log" >&2
        echo "Expected a PostgreSQL readiness timeout" >&2
        exit 1
    fi
}

assert_missing() {
    if docker "$1" inspect "$2" >/dev/null 2>&1; then
        echo "Expected $1 '$2' to be absent" >&2
        exit 1
    fi
}

docker info >/dev/null
assert_missing container "$DB_CONTAINER"
assert_missing container "$APP_CONTAINER"
assert_missing network "$NETWORK_NAME"
assert_missing volume "$VOLUME_NAME"
tmp="$(mktemp -d)"
trap cleanup EXIT
mkdir "$tmp/scripts"
cp "$root/scripts/start.sh" "$tmp/scripts/"

expect_timeout
assert_missing container "$DB_CONTAINER"
assert_missing container "$APP_CONTAINER"
assert_missing network "$NETWORK_NAME"
assert_missing volume "$VOLUME_NAME"

# Verify the original volume survives, even if startup created the DB container.
docker volume create --label sis.test=existing "$VOLUME_NAME" >/dev/null
expect_timeout
assert_missing container "$DB_CONTAINER"
assert_missing network "$NETWORK_NAME"
if [[ "$(docker volume inspect -f '{{index .Labels "sis.test"}}' "$VOLUME_NAME")" != existing ]]; then
    echo "Existing volume was removed or replaced" >&2
    exit 1
fi
echo "Startup cleanup checks passed."
