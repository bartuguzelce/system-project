# Student Information System (SIS)

A command-line Student Information System written in C++. It manages student records stored in a PostgreSQL database, and the whole system runs in Docker containers orchestrated with Bash scripts.

> **Status:** Work in progress (Week 1 – Planning & Setup)

## Features

- Add a student (ID, name, surname, department, email)
- List students
- Update student information
- Delete a student
- Transaction management (commit / rollback)
- Input validation, error handling and logging
- Unit and integration tests

Planned usage:

```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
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
│                                       │  named volume    │   │
│                                       │  (persistent DB) │   │
│                                       └──────────────────┘   │
└──────────────────────────────────────────────────────────────┘
```

1. **Database container** – uses the official `postgres` image. Data is stored in a named volume, so it is not lost when the container is removed.
2. **Application container** – built from the project's own `Dockerfile`. It runs the C++ CLI and connects to the database over the private Docker network.

**Docker Compose is not used.** Containers, the network and the volume are managed by Bash scripts in the `scripts/` folder:

| Script | Purpose |
|---|---|
| `start.sh` | Creates network and volume, starts PostgreSQL, waits for readiness (`pg_isready`), builds and runs the app |
| `stop.sh` | Stops and removes containers and network |
| `reset.sh` | Removes containers, network and volume |
| `status.sh` | Shows container, network and volume status |
| `push.sh` | Pushes the application image to Docker Hub |

## Tech Stack

- **Language:** C++17
- **Database:** PostgreSQL
- **Database library:** libpqxx
- **Build system:** CMake
- **Containers:** Docker
- **Orchestration:** Bash scripts (ShellCheck clean)
- **CI:** GitHub Actions

## Repository Structure

```
.
├── src/          # C++ source files (.cpp)
├── include/      # C++ header files (.h)
├── tests/        # Unit and integration tests
├── scripts/      # Bash orchestration scripts
├── .github/      # PR template and CI workflows
├── INSTALL.md    # Installation guide
├── README.md
└── LICENSE
```

## Getting Started

See [INSTALL.md](INSTALL.md) for the required tools and setup steps.
Instructions for running the system with `./scripts/start.sh` will be added once the orchestration scripts are complete.

## Docker Hub

Application image: *link will be added after the first push*

## Project Management

- **Task board:** GitHub Projects (SIS Project)
- **Weekly progress notes:** GitHub Wiki
- **Milestones:** Week 1 – Planning & Setup, Week 2 – Docker & Bash Orchestration, Week 3 – C++ App, Tests & Submission
- **Workflow:** `feature/*` branches → Pull Request (with self-review checklist) → `develop` → `main`

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
