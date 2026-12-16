# Dockerfile - C++ application image for the Student Information System
#
# The CLI is compiled with CMake during the build. The container stays running
# in the background (CMD sleep infinity) and CLI commands are executed inside
# it with `docker exec` (see the ./sis wrapper).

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

# Build the application
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

# Make the "sis" binary available as a command
ENV PATH="/app/build:${PATH}"

# Keep the container alive so the CLI can be run with `docker exec`
CMD ["sleep", "infinity"]
