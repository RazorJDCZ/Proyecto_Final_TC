FROM python:3.12-slim
RUN apt-get update \
    && apt-get install -y --no-install-recommends flex bison make g++ g++-mingw-w64-x86-64-posix \
    && rm -rf /var/lib/apt/lists/*
