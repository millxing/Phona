#!/bin/sh
# Can Windows 7 load the plugin? One function that it does not have stops the whole plugin (error 127).
# Compares the functions that plugin.dll imports with the list in win7-imports.txt.
# Usage: tests/win7.sh [plugin.dll]
set -eu
cd "$(dirname "$0")/.."
DLL=${1:-dist/Spunoza/plugin.dll}
LIST=tests/win7-imports.txt
TEST_TMP=$(mktemp -d "${TMPDIR:-/tmp}/phona-win7.XXXXXX")
trap 'rm -rf "$TEST_TMP"' EXIT HUP INT TERM
objdump -p "$DLL" > "$TEST_TMP/dump"
# Function lines: "hint name" (LLVM objdump) or "address <none> hint name" (GNU objdump).
# An import with no name (by number) is shown as it is, so that it fails the check.
tr -d '\r' < "$TEST_TMP/dump" | awk '
	/DLL Name:/ { dll = $3; next }
	/^[[:space:]]*$/ { dll = ""; next }
	dll == "" || dll == "libRack.dll" || /Hint/ { next }
	{ print dll, $NF }' | LC_ALL=C sort -u > "$TEST_TMP/imports"
COUNT=$(wc -l < "$TEST_TMP/imports" | tr -d ' ')
# A real plugin.dll has about 250. Far fewer means that this script did not understand the objdump output.
if [ "$COUNT" -lt 100 ]; then
	echo "Found only $COUNT imported functions: cannot read the objdump output" >&2
	exit 1
fi
tr -d '\r' < "$LIST" | grep -v '^#' | LC_ALL=C sort -u > "$TEST_TMP/allowed"
LC_ALL=C comm -23 "$TEST_TMP/imports" "$TEST_TMP/allowed" > "$TEST_TMP/new"
if [ -s "$TEST_TMP/new" ]; then
	echo "Not in $LIST, so Windows 7 possibly cannot load the plugin:" >&2
	cat "$TEST_TMP/new" >&2
	exit 1
fi
echo "PASS Windows 7 has all $COUNT imported Windows functions"
