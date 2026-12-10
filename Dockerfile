FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY . .
RUN sh build.sh
RUN useradd -m web && chown -R web /app
USER web
CMD ["./server"]
