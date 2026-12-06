# Student Information System (SIS)

A command-line Student Information System written in C++. It manages student records stored in a PostgreSQL database, and the whole system runs in Docker containers orchestrated with Bash scripts.

> **Status:** Week 2 – Docker & Bash orchestration complete. C++ application in progress (Week 3).

## Features

- Add a student (ID, name, surname, department, email)
- List students
- Update student information
- Delete a student
- Transaction management (commit / rollback)
- Input validation, error handling and logging
- Unit and integration tests

## Quick Start

```bash
cp .env.example .env      # create local configuration (change the password)
./scripts/start.sh        # start the system (safe to run multiple times)
./scripts/status.sh       # show containers, network, volume and overall status
./scripts/stop.sh         # stop the system, keep the data
```

Planned CLI usage (Week 3):

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
```

## Architecture

The system consists of two Docker containers connected by a private bridge network:

```
┌──────────────────────── Docker host ────────────────────────┐
│                                                              │
│   ┌───────────────────┐  sis-network  ┌──────────────────┐   │
│   │  sis-app          │ ────────────► │  sis-db          │   │
│   │  C++ CLI          │   libpqxx     │  PostgreSQL      │   │
│   │  (own Dockerfile) │               │  (official image)│   │
│   └───────────────────┘               └────────┬─────────┘   │
│                                                │             │
│                                       ┌────────▼─────────┐   │
│                                       │  sis-db-data     │   │
│                                       │  (named volume)  │   │
│                                       └──────────────────┘   │
└──────────────────────────────────────────────────────────────┘
```

1. **Database container (`sis-db`)** – official `postgres` image. Data is stored in the named volume `sis-db-data`, so it survives container removal. The port is not published to the host; only containers on `sis-network` can reach it.
2. **Application container (`sis-app`)** – built from the project's own `Dockerfile`. It reaches the database by its container name (`DB_HOST=sis-db`) through Docker's internal DNS.

**Docker Compose is not used.** Everything is managed by Bash scripts in `scripts/`:

| Script | Purpose | Status |
|---|---|---|
| `start.sh` | Checks Docker, creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds and runs the app, verifies the connection | ✅ |
| `stop.sh` | Gracefully stops and removes containers and network, keeps the volume | ✅ |
| `status.sh` | Shows container, network and volume status and an overall UP/DOWN result | ✅ |
| `push.sh` | Builds a multi-platform image (amd64 + arm64) and pushes it to Docker Hub | ✅ |
| `reset.sh` | Removes containers, network and volume | Week 3 |

All scripts use `set -euo pipefail`, are idempotent and pass ShellCheck.

## Docker Hub

- **Image:** [bartugzlc/sis-project-app](https://hub.docker.com/r/bartugzlc/sis-project-app)
- **Tags:** `v0.1`, `latest`
- **Platforms:** `linux/amd64`, `linux/arm64`

```bash
docker pull bartugzlc/sis-project-app:latest
```

## Tech Stack

- **Language:** C++17
- **Database:** PostgreSQL
- **Database library:** libpqxx
- **Build system:** CMake
- **Containers:** Docker (Buildx for multi-platform images)
- **Orchestration:** Bash scripts (ShellCheck clean)
- **CI:** GitHub Actions (Week 3)

## Repository Structure

```
.
├── src/              # C++ source files (.cpp)
├── include/          # C++ header files (.h)
├── tests/            # Unit and integration tests
├── scripts/          # Bash orchestration scripts
│   ├── start.sh
│   ├── stop.sh
│   ├── status.sh
│   └── push.sh
├── .github/          # PR template and CI workflows
├── Dockerfile        # Application image
├── .dockerignore
├── .env.example      # Configuration template (copy to .env)
├── INSTALL.md        # Installation and configuration guide
├── README.md
└── LICENSE
```

## Installation

See [INSTALL.md](INSTALL.md) for the required tools, configuration variables and setup steps.

## Project Management

- **Task board:** GitHub Projects (SIS Project)
- **Weekly progress notes:** GitHub Wiki
- **Milestones:** Week 1 – Planning & Setup, Week 2 – Docker & Bash, Week 3 – C++ App, Tests & Submission
- **Workflow:** `feature/*` branches → Pull Request (with self-review checklist) → `develop` → `main`

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
