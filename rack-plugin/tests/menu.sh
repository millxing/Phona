#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
RACK_DIR=${RACK_DIR:-../sdk/Rack-SDK}
. tests/platform.sh
TEST_TMP=$(mktemp -d "${TMPDIR:-/tmp}/phona-menu.XXXXXX")
trap 'rm -rf "$TEST_TMP"' EXIT HUP INT TERM
c++ -std=c++11 -O2 $TEST_FLAGS -I"$RACK_DIR/include" -I"$RACK_DIR/dep/include" -Irust \
  tests/menu.cpp "$RUST_LIB" -L"$RACK_DIR" -lRack \
  $TEST_LIBS -o "$TEST_TMP/menu-test"
"$TEST_TMP/menu-test"
