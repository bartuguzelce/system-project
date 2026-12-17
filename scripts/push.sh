#!/usr/bin/env bash
#
# push.sh - Build and push the application image to Docker Hub
#
# Builds a multi-platform image (linux/amd64 + linux/arm64) so it runs on
# Intel/AMD machines and on Apple Silicon, then pushes it with a version
# tag and the "latest" tag.
#
# Requires: docker login -u <dockerhub-user>
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if present
if [[ -f "$PROJECT_ROOT/.env" ]]; then
    # shellcheck source=/dev/null
    source "$PROJECT_ROOT/.env"
else
    echo "[push.sh] WARNING: .env not found, using default values (see .env.example)" >&2
fi

DOCKERHUB_USER="${DOCKERHUB_USER:-}"
DOCKERHUB_REPO="${DOCKERHUB_REPO:-sis-project-app}"
IMAGE_TAG="${IMAGE_TAG:-v0.1}"
PLATFORMS="${PLATFORMS:-linux/amd64,linux/arm64}"
BUILDER_NAME="${BUILDER_NAME:-sis-builder}"

log() {
    echo "[push.sh] $*"
}

err() {
    echo "[push.sh] ERROR: $*" >&2
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        err "push failed (exit code $exit_code). Are you logged in? Try: docker login -u <user>"
    fi
}
trap cleanup EXIT

check_docker() {
    if ! docker info >/dev/null 2>&1; then
        err "Docker is not running. Start Docker Desktop and try again."
        exit 1
    fi
}

check_config() {
    if [[ -z "$DOCKERHUB_USER" ]]; then
        err "DOCKERHUB_USER is not set (see .env.example)"
        exit 1
    fi
}

ensure_builder() {
    # Multi-platform builds need a buildx builder with the docker-container driver
    if docker buildx inspect "$BUILDER_NAME" >/dev/null 2>&1; then
        log "Builder '$BUILDER_NAME' already exists, skipping"
    else
        docker buildx create --name "$BUILDER_NAME" --driver docker-container >/dev/null
        log "Created builder '$BUILDER_NAME'"
    fi
    docker buildx inspect --bootstrap "$BUILDER_NAME" >/dev/null
}

build_and_push() {
    local remote="$1"
    log "Building '$remote' for $PLATFORMS (this can take a few minutes)..."
    docker buildx build \
        --builder "$BUILDER_NAME" \
        --platform "$PLATFORMS" \
        -t "$remote:$IMAGE_TAG" \
        -t "$remote:latest" \
        --push \
        "$PROJECT_ROOT"
    log "Pushed '$remote:$IMAGE_TAG' and '$remote:latest'"
}

verify_push() {
    local remote="$1"
    log "Platforms published on Docker Hub:"
    docker buildx imagetools inspect "$remote:$IMAGE_TAG" | grep 'Platform:' | sed 's/^/  /'
}

main() {
    check_docker
    check_config
    local remote="$DOCKERHUB_USER/$DOCKERHUB_REPO"
    ensure_builder
    build_and_push "$remote"
    verify_push "$remote"
    log "Done. https://hub.docker.com/r/$remote"
}

main "$@"
