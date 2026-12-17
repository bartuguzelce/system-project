# Student Information System (SIS)

[![CI](https://github.com/bartuguzelce/system-project/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/bartuguzelce/system-project/actions/workflows/ci.yml)

A command-line Student Information System written in C++. It manages student records stored in a PostgreSQL database, and the whole system runs in Docker containers orchestrated with Bash scripts (no Docker Compose).

> **Status:** v1.0 – complete (System Programming term project)

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access with libpqxx, every write in a transaction (commit / rollback)
- Parameterized queries (no SQL injection)
- Input validation before any database access, clear error messages and exit codes
- Timestamped operation and error log (`logs/sis.log`)
- 29 GoogleTest cases (21 unit, 8 integration) and GitHub Actions CI
- Idempotent, ShellCheck-clean Bash orchestration scripts
- Multi-platform image on Docker Hub (amd64 + arm64)

## Quick Start

```bash
cp .env.example .env      # create local configuration (change the password)
./scripts/start.sh        # start the system (safe to run multiple times)

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/test.sh all     # run all tests
./scripts/status.sh       # show system status
./scripts/stop.sh         # stop the system, keep the data
./scripts/reset.sh --yes  # stop and delete all data
```

See [MANUAL.md](MANUAL.md) for all commands, input rules, exit codes and logs, and [INSTALL.md](INSTALL.md) for installation and configuration.

## Architecture

The system consists of two Docker containers connected by a private bridge network:

```
┌──────────────────────── Docker host ────────────────────────┐
│                                                              │
│   ┌───────────────────┐  sis-network  ┌──────────────────┐   │
│   │  sis-app          │ ────────────► │  sis-db          │   │
│   │  C++ CLI          │   libpqxx     │  PostgreSQL      │   │
│   │  (own Dockerfile) │               │  (official image)│   │
│   └─────────┬─────────┘               └────────┬─────────┘   │
│             │                                  │             │
│   ┌─────────▼─────────┐               ┌────────▼─────────┐   │
│   │  ./logs (bind)    │               │  sis-db-data     │   │
│   │  sis.log          │               │  (named volume)  │   │
│   └───────────────────┘               └──────────────────┘   │
└──────────────────────────────────────────────────────────────┘
        ▲
        │  ./sis <command>  →  docker exec sis-app sis <command>
```

1. **Database container (`sis-db`)** – official `postgres` image. Data is stored in the named volume `sis-db-data`, so it survives container removal. The port is not published to the host; only containers on `sis-network` can reach it.
2. **Application container (`sis-app`)** – built from the project's own `Dockerfile`. It reaches the database by its container name (`DB_HOST=sis-db`) through Docker's internal DNS. The `./sis` wrapper runs CLI commands inside it.

**Docker Compose is not used.** Everything is managed by Bash scripts in `scripts/`:

| Script | Purpose |
|---|---|
| `start.sh` | Checks Docker, creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds and runs the app, verifies the connection |
| `stop.sh` | Gracefully stops and removes containers and network, keeps the volume |
| `status.sh` | Shows container, network and volume status and an overall UP/DOWN result |
| `reset.sh` | Removes containers, network and the data volume (asks for confirmation, `--yes` to skip) |
| `test.sh` | Runs unit and/or integration tests inside the app container |
| `push.sh` | Builds a multi-platform image (amd64 + arm64) and pushes it to Docker Hub |

All scripts use `set -euo pipefail`, are idempotent and pass ShellCheck.

## C++ Design

| Component | Responsibility |
|---|---|
| `Cli` | Parses `<command> --option value` arguments |
| `Validator` | Checks ID, names and email before the database is used |
| `Database` | libpqxx connection, schema creation, CRUD with transactions |
| `Logger` | Timestamped INFO/ERROR lines in the log file |
| `TextUtils` | UTF-8 aware length and padding (Turkish names) |
| `main.cpp` | Runs the command and maps errors to exit codes |

Exit codes: `0` success · `1` invalid input · `2` database error · `3` student not found.

## Testing and CI

| Suite | Count | Runs where |
|---|---|---|
| Unit tests (GoogleTest) | 21 | During `docker build` and with `./scripts/test.sh unit` |
| Integration tests (real PostgreSQL, separate `sis_test` database) | 8 | `./scripts/test.sh integration` |

GitHub Actions (`.github/workflows/ci.yml`) runs on pushes and pull requests to `develop` and `main`.
It runs ShellCheck, builds the image, tests startup cleanup and starts the system twice.
It then runs both GoogleTest suites, checks CRUD and rejected updates through `./sis`,
and verifies `stop.sh` and `reset.sh`.

Run `./tests/integration/test_start_cleanup.sh` separately on the Docker host to check
that a failed start removes newly created resources and preserves an existing volume.

## Docker Hub

- **Image:** [bartugzlc/sis-project-app](https://hub.docker.com/r/bartugzlc/sis-project-app)
- **Tags:** `v1.0`, `latest`
- **Platforms:** `linux/amd64`, `linux/arm64`

```bash
docker pull bartugzlc/sis-project-app:v1.0
```

## Tech Stack

- **Language:** C++17 (g++ 11)
- **Database:** PostgreSQL (official image)
- **Database library:** libpqxx 6.4
- **Build system:** CMake
- **Tests:** GoogleTest + CTest
- **Containers:** Docker, Docker Buildx (multi-platform)
- **Orchestration:** Bash scripts (ShellCheck clean)
- **CI:** GitHub Actions

## Repository Structure

```
.
├── src/                  # C++ sources (main, Cli, Database, Validator, Logger, TextUtils)
├── include/              # C++ headers
├── tests/
│   ├── unit/             # GoogleTest unit tests
│   └── integration/      # Tests against PostgreSQL
├── scripts/              # start, stop, status, reset, test, push
├── sis                   # CLI wrapper (docker exec into the app container)
├── .github/              # PR template and CI workflow
├── CMakeLists.txt
├── Dockerfile
├── .dockerignore
├── .env.example          # Configuration template (copy to .env)
├── README.md
├── INSTALL.md            # Installation and configuration
├── MANUAL.md             # User manual
└── LICENSE
```

## Project Management

- **Task board:** GitHub Projects (SIS Project)
- **Weekly progress notes:** GitHub Wiki
- **Milestones:** Week 1 – Planning & Setup, Week 2 – Docker & Bash, Week 3 – C++ App, Tests & Submission
- **Workflow:** `feature/*` branches → Pull Request with self-review checklist → `develop` → release PR → `main`

## References

- libpqxx documentation – https://libpqxx.readthedocs.io/
- PostgreSQL official Docker image – https://hub.docker.com/_/postgres
- Docker documentation (networks, volumes, Buildx) – https://docs.docker.com/
- GoogleTest documentation – https://google.github.io/googletest/
- ShellCheck – https://www.shellcheck.net/

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
