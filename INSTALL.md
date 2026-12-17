# Installation Guide

This document describes how to install, configure, build, run and test the
Student Information System (SIS). For day-to-day usage see [MANUAL.md](MANUAL.md).

## Prerequisites

| Tool | Purpose | Tested version |
|---|---|---|
| Git | Version control | 2.x |
| Docker Desktop / Docker Engine | Runs PostgreSQL and the application | 29.9.3 |
| Bash | Orchestration scripts | 3.2+ (macOS) / 5.x (Linux) |
| ShellCheck (optional) | Static analysis for the Bash scripts | 0.11.0 |

The C++ code is compiled **inside the Docker image** (Ubuntu 22.04, g++ 11,
CMake 3.22, libpqxx 6.4, GoogleTest), so no C++ compiler or library is needed
on the host.

Development machine: macOS on Apple Silicon (arm64). The published image
supports both `linux/amd64` and `linux/arm64`.

## macOS

```bash
brew install --cask docker
brew install shellcheck      # optional
open -a Docker               # start Docker Desktop and wait until it is running
```

Tip: Docker Desktop → Settings → General → "Start Docker Desktop when you sign in".

## Ubuntu 22.04

Install Docker Engine by following the official guide:
https://docs.docker.com/engine/install/ubuntu/

Then allow your user to run Docker without sudo (log out and back in afterwards):

```bash
sudo usermod -aG docker "$USER"
sudo apt install -y git shellcheck
```

## Get the code

```bash
git clone https://github.com/bartuguzelce/system-project.git
cd system-project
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
| `DOCKERHUB_USER` / `IMAGE_TAG` | Docker Hub namespace and image tag | `bartugzlc` / `v1.0` |

`.env` is listed in `.gitignore` and must never be committed. If `.env` is
missing, the scripts print a warning and use the defaults above.

Note: PostgreSQL sets the password only when the data volume is created. After
changing `POSTGRES_PASSWORD`, run `./scripts/reset.sh --yes` (this deletes the data).

## Build and run

```bash
./scripts/start.sh
```

`start.sh` builds the application image (this compiles the C++ code and runs the
unit tests), starts PostgreSQL and the application, and checks the connection.
The first run downloads the base images and takes a few minutes.

Check the result and try the CLI:

```bash
./scripts/status.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
```

## Run the tests

```bash
./scripts/test.sh all
```

Expected result: `100% tests passed` (18 unit tests and 8 integration tests).

## Use the published image (optional)

The application image is also available on Docker Hub:

```bash
docker pull bartugzlc/sis-project-app:v1.0
```

## Stop and clean up

```bash
./scripts/stop.sh          # stop, keep the data
./scripts/reset.sh --yes   # stop and delete all data
```

## Verify the installation

```bash
docker --version
docker run --rm hello-world
shellcheck --version          # optional
shellcheck scripts/*.sh sis   # optional, should print nothing
```
