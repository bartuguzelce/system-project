# Installation Guide

This document describes how to set up the development environment for the Student Information System (SIS).

> **Status:** Week 2. Build and run instructions will be completed in Week 3.

## Prerequisites

| Tool | Purpose | Tested version |
|---|---|---|
| Git | Version control | 2.x |
| Docker Desktop / Docker Engine | Runs PostgreSQL and application containers | 29.9.3 |
| CMake | C++ build system | 4.5.1 |
| C++ compiler (C++17) | Local compilation | Apple clang 21.0.0 / g++ 11+ |
| ShellCheck | Static analysis for Bash scripts | 0.11.0 |
| libpqxx | PostgreSQL C++ client library | Installed inside the Docker image |

Development machine: macOS on Apple Silicon (arm64).

## macOS (Apple Silicon)

```bash
brew install cmake shellcheck
brew install --cask docker
open -a Docker   # start Docker Desktop and wait until it is running
```

## Ubuntu 22.04

```bash
sudo apt update
sudo apt install -y git build-essential cmake shellcheck libpqxx-dev
```

Install Docker Engine by following the official guide:
https://docs.docker.com/engine/install/ubuntu/

Then allow your user to run Docker without sudo (log out and back in afterwards):

```bash
sudo usermod -aG docker "$USER"
```

## Configuration

All scripts read their settings from a `.env` file in the project root.
Create it from the template and change the password:

```bash
cp .env.example .env
```

| Variable | Description | Default |
|---|---|---|
| `POSTGRES_IMAGE` | Official PostgreSQL image | `postgres:latest` |
| `POSTGRES_USER` / `POSTGRES_PASSWORD` / `POSTGRES_DB` | Database credentials and name | `sis_user` / `change_me` / `sis_db` |
| `DB_PORT` | PostgreSQL port inside the network | `5432` |
| `NETWORK_NAME` | Private Docker bridge network | `sis-network` |
| `VOLUME_NAME` | Named volume for database data | `sis-db-data` |
| `DB_CONTAINER` / `APP_CONTAINER` | Container names | `sis-db` / `sis-app` |
| `APP_IMAGE` | Local application image name | `sis-project-app` |
| `DOCKERHUB_USER` / `IMAGE_TAG` | Docker Hub namespace and image tag | `bartugzlc` / `v0.1` |

> `.env` is listed in `.gitignore` and must never be committed.

## Verify the Installation

```bash
docker --version
docker run hello-world
cmake --version
shellcheck --version
echo 'int main(){}' | c++ -std=c++17 -x c++ - -o /tmp/cpptest && echo "C++17 OK"
```

All commands should complete without errors, and `docker run hello-world` should print `Hello from Docker!`.

## Next Steps

Instructions for building and running the system with `./scripts/start.sh` will be added once the orchestration scripts are complete.
