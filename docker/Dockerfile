FROM ghcr.io/toltec-dev/toolchain:latest

COPY src /src
COPY docker/entrypoint.sh /src/entrypoint.sh
RUN chmod +x /src/entrypoint.sh
WORKDIR /src

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    pkg-config \
    gcc \
    libevdev-dev \
    libcunit1-dev \
    pkg-config \
    && rm -rf /var/lib/apt/lists/*

# Set the entrypoint to the built binary
CMD ["./entrypoint.sh"]