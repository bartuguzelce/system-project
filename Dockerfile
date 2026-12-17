# Dockerfile - C++ application image for the Student Information System
#
# The CLI and its tests are compiled with CMake during the build, and the unit
# tests run as part of the build (a failing unit test fails the image build).
# The container stays running in the background (CMD sleep infinity) and CLI
# commands are executed inside it with `docker exec` (see the ./sis wrapper).

FROM ubuntu:22.04

# Avoid interactive prompts (e.g. tzdata) during package installation
ENV DEBIAN_FRONTEND=noninteractive

# Build tools, the PostgreSQL C++ client library and GoogleTest
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        libpqxx-dev \
        libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy the project source code into the image
COPY . .

# Build the application and the tests, then run the unit tests
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel \
    && ctest --test-dir build -L unit --output-on-failure

# Make the "sis" binary available as a command
ENV PATH="/app/build:${PATH}"

# Keep the container alive so the CLI can be run with `docker exec`
CMD ["sleep", "infinity"]
