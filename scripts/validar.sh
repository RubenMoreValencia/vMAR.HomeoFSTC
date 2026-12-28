#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release "$@"
cmake --build build-release --parallel 4
ctest --test-dir build-release --output-on-failure
cmake --install build-release --prefix "$PWD/stage"
