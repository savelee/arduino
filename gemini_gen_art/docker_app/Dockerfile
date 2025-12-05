FROM ubuntu:22.04

# Install build dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    git \
    libcurl4-openssl-dev \
    curl \
    apt-transport-https \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Install Bazel - download binary directly (supports both amd64 and arm64)
RUN ARCH="$(uname -m)" && \
    if [ "$ARCH" = "x86_64" ]; then BAZEL_ARCH="x86_64"; \
    elif [ "$ARCH" = "aarch64" ]; then BAZEL_ARCH="arm64"; \
    else echo "Unsupported architecture: $ARCH" && exit 1; fi && \
    BAZEL_VERSION="7.0.0" && \
    curl -fsSL "https://github.com/bazelbuild/bazel/releases/download/${BAZEL_VERSION}/bazel-${BAZEL_VERSION}-linux-${BAZEL_ARCH}" -o /usr/local/bin/bazel && \
    chmod +x /usr/local/bin/bazel

WORKDIR /app

# Copy source
COPY . .

# Run tests
RUN bazel test //... --test_output=errors

# Build the application
RUN bazel build //:gemini_app

# Copy the binary to a known location
RUN cp bazel-bin/gemini_app /app/gemini_app

# Create output directory
RUN mkdir -p output

# Run
CMD ["/app/gemini_app"]

