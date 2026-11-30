FROM ghcr.io/toltec-dev/toolchain:latest

COPY src /src
WORKDIR /src

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    pkg-config \
    gcc \
    && rm -rf /var/lib/apt/lists/*

# Build the project
RUN   gcc -Wall main.c -o app

# Set the entrypoint to the built binary
ENTRYPOINT ["/src/app"]