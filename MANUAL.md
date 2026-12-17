# User Manual

This manual explains how to run and use the Student Information System (SIS).
For installation see [INSTALL.md](INSTALL.md).

## Contents

1. [Starting and stopping the system](#1-starting-and-stopping-the-system)
2. [CLI commands](#2-cli-commands)
3. [Input rules](#3-input-rules)
4. [Exit codes and error messages](#4-exit-codes-and-error-messages)
5. [Logs](#5-logs)
6. [Script reference](#6-script-reference)
7. [Running the tests](#7-running-the-tests)
8. [Troubleshooting](#8-troubleshooting)

---

## 1. Starting and stopping the system

```bash
cp .env.example .env      # first time only; change POSTGRES_PASSWORD
./scripts/start.sh        # start everything (safe to run more than once)
./scripts/status.sh       # check that everything is up
./scripts/stop.sh         # stop the system, the data is kept
./scripts/reset.sh        # stop and DELETE all data (asks for confirmation)
```

`start.sh` prints every step and ends with `Done. System is up.`

```
[start.sh] Docker is running
[start.sh] Network 'sis-network' already exists, skipping
[start.sh] Volume 'sis-db-data' already exists, skipping
[start.sh] Container 'sis-db' is already running, skipping
[start.sh] Waiting for PostgreSQL to be ready (timeout 30s)...
[start.sh] PostgreSQL is ready (waited 0s)
[start.sh] Building application image 'sis-project-app'...
[start.sh] Built image 'sis-project-app'
[start.sh] Started container 'sis-app' on 'sis-network'
[start.sh] App container can reach 'sis-db:5432' over 'sis-network'
[start.sh] Done. System is up.
```

If startup fails, `start.sh` removes the containers, network and volume it created
during that attempt. It keeps existing data volumes and restores a previously
stopped database to its stopped state. On a restart, the old application container
is kept until its replacement can reach PostgreSQL. Check `./scripts/status.sh`
after a failure and retry once the cause is resolved.

## 2. CLI commands

All commands are run with the `./sis` wrapper in the project root. It executes the
CLI inside the running `sis-app` container (`docker exec`).

```
Usage: sis <command> [options]
```

| Command | Required options | Optional options |
|---|---|---|
| `add` | `--id --name --surname --dept --email` | – |
| `list` | – | – |
| `update` | `--id` | at least one of `--name --surname --dept --email` |
| `delete` | `--id` | – |
| `help` (also `--help`, `-h`) | – | – |

### add – create a student

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```
```
Student 1001 added.
```

Quote values with spaces, for example `--dept "Computer Engineering"`.
Each option needs its own value. A token starting with `--` is always treated as
an option, so `./sis update --id 1001 --name --surname` exits with code 1 and
leaves the record unchanged. Only the options listed for the command are accepted.

### list – show all students

```bash
./sis list
```
```
ID      NAME            SURNAME         DEPT        EMAIL
1001    Ali             Yilmaz          CSE         ali@school.edu
2001    Ömer            Güzelce         CSE         omer@school.edu
2 student(s)
```

Students are ordered by ID. An empty table prints `No students found.`

### update – change some fields

Only the given fields change; the others stay as they are.

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis update --id 1001 --name Mehmet --dept EE
```
```
Student 1001 updated.
```

The update is a single transaction. If one change fails (for example the new
email already belongs to another student), **none** of the changes are saved.

### delete – remove a student

```bash
./sis delete --id 1001
```
```
Student 1001 deleted.
```

## 3. Input rules

Input is checked **before** the database is used. Invalid input never reaches PostgreSQL.

| Field | Rule | Example of invalid input |
|---|---|---|
| `--id` | Whole number, greater than 0, at most 9 digits | `0`, `-5`, `abc`, `1234567890` |
| `--name`, `--surname`, `--dept` | Not empty, at most 50 characters (Turkish letters allowed) | `""`, `"   "` |
| `--email` | Format `name@domain.tld`, at most 100 characters, unique | `bad-email`, `x@y` |

The student ID and the email address must be unique.

## 4. Exit codes and error messages

| Exit code | Meaning |
|---|---|
| `0` | Success |
| `1` | Invalid input (wrong command, missing or invalid option); the usage text is printed |
| `2` | Database error (duplicate ID/email, connection problem) |
| `3` | Student not found |

Common error messages:

| Message | Cause | Exit code |
|---|---|---|
| `Error: unknown command 'foo'` | Command does not exist | 1 |
| `Error: option '--id' needs a value` | Option without a value | 1 |
| `Error: command 'list' does not accept '--id'` | Option unsupported by this command | 1 |
| `Error: missing required option --email` | Required option not given | 1 |
| `Error: invalid ID '0' (must be greater than 0)` | Invalid ID | 1 |
| `Error: invalid email 'x@y' (expected format: name@domain.com)` | Invalid email | 1 |
| `Error: update needs at least one of --name, --surname, --dept, --email` | Nothing to update | 1 |
| `Error: a student with this ID or email already exists` | Duplicate ID or email | 2 |
| `Error: cannot connect to the database: ...` | Database not running or wrong credentials | 2 |
| `Error: student with ID 9999 not found` | ID does not exist | 3 |
| `[sis] ERROR: container 'sis-app' is not running` | System not started | 1 |

Exit codes can be checked in scripts:

```bash
./sis delete --id 9999; echo "exit code: $?"
```

## 5. Logs

Every command is written to `logs/sis.log` in the project folder (the folder is
mounted into the app container). Passwords are never logged.

```
2026-12-17 10:00:00 [INFO] add id=1001 OK
2026-12-17 10:00:05 [ERROR] add id=1001 FAILED: a student with this ID or email already exists
2026-12-17 10:00:09 [INFO] list OK
```

Times are in UTC (the container's time zone).

## 6. Script reference

All scripts are in `scripts/`, use `set -euo pipefail`, can be run more than once
without errors (idempotent) and pass ShellCheck. Settings come from `.env`
(see [INSTALL.md](INSTALL.md#configuration)).

| Script | What it does |
|---|---|
| `start.sh` | Checks Docker, creates the network and volume if missing, starts PostgreSQL (or reuses it), waits with `pg_isready`, builds the app image, replaces the app container, checks that the app can reach the database |
| `stop.sh` | Stops (SIGTERM) and removes the app and database containers, removes the network, **keeps the volume** |
| `status.sh` | Shows containers, network, volume, whether PostgreSQL accepts connections, and `Overall: UP/DOWN` |
| `reset.sh [--yes]` | Runs `stop.sh` and removes the data volume. Asks for confirmation unless `--yes` is given |
| `test.sh [unit\|integration\|all]` | Runs the tests inside the app container |
| `push.sh` | Builds a multi-platform image (amd64 + arm64) and pushes it to Docker Hub (needs `docker login`) |

Data persistence:

| Action | Containers | Network | Data |
|---|---|---|---|
| `stop.sh` | removed | removed | **kept** |
| `start.sh` after `stop.sh` | recreated | recreated | **still there** |
| `reset.sh` | removed | removed | **deleted** |

## 7. Running the tests

```bash
./scripts/start.sh
./scripts/test.sh all            # 21 unit + 8 integration tests
./scripts/test.sh unit
./scripts/test.sh integration
```

- **Unit tests** (CLI parsing, validation, UTF-8 helpers, log format) also run
  automatically during `docker build`; a failing unit test stops the build.
- **Integration tests** run against PostgreSQL in a separate database
  (`sis_test`), so the real data in `sis_db` is never changed.

## 8. Troubleshooting

| Problem | Solution |
|---|---|
| `Docker is not running` | Start Docker Desktop and wait until it is ready (`docker info` works) |
| `container 'sis-app' is not running` | Run `./scripts/start.sh` |
| `cannot connect to the database` after changing the password in `.env` | The password is only set when the volume is created. Run `./scripts/reset.sh --yes` (deletes data) and start again |
| Build fails in `start.sh` | Run `docker build -t sis-project-app .` to see the full compiler output |
| Want a clean database for a demo | `./scripts/reset.sh --yes && ./scripts/start.sh` |
