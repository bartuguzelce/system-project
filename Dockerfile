# Dockerfile - C++ application image for the Student Information System
#
# Week 1: skeleton only (base image + build dependencies).
# Week 2/3: build the C++ CLI with CMake and set it as the entrypoint.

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

# TODO (Week 2/3): build the application
# RUN cmake -S . -B build && cmake --build build

# Placeholder command until the CLI is implemented
CMD ["echo", "SIS application image (skeleton) - build steps will be added later"]
