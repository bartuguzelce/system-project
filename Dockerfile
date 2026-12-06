# Dockerfile - C++ application image for the Student Information System
#
# The container stays running in the background (CMD sleep infinity) and
# CLI commands are executed inside it with `docker exec`.
# Week 3: build the C++ CLI with CMake.

FROM ubuntu:22.04

# Avoid interactive prompts (e.g. tzdata) during package installation
ENV DEBIAN_FRONTEND=noninteractive

# Build tools and the PostgreSQL C++ client library
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy the project source code into the image
COPY . .

# TODO (Week 3): build the application
# RUN cmake -S . -B build && cmake --build build

# Keep the container alive so the CLI can be run with `docker exec`
CMD ["sleep", "infinity"]
