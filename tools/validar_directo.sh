#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build-direct
CC="${CC:-cc}"
"$CC" -std=c2x -Wall -Wextra -Werror -pedantic -Iinclude src/homeostasis.c src/bridge.c tests/test.c -lm -o build-direct/test
build-direct/test
