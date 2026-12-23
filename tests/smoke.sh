#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
make >/dev/null

tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

./parseseed --tokens sample.pseed > "$tmp/tokens"
grep -q 'KEYWORD.*input' "$tmp/tokens"
grep -q 'IDENTIFIER.*result' "$tmp/tokens"

./parseseed --ast sample.pseed > "$tmp/ast"
grep -q 'BINARY \*' "$tmp/ast"
grep -q 'LET result' "$tmp/ast"

printf '4\n7\n' | ./parseseed --run sample.pseed > "$tmp/sample"
sed -e 's/input x: //g' -e 's/input y: //g' "$tmp/sample" | diff - <(printf '18\n-9\n')

./parseseed --run priority.pseed > "$tmp/priority"
diff "$tmp/priority" <(printf '14\n20\n5\n')

if ./parseseed --ast invalid.pseed >"$tmp/invalid.out" 2>"$tmp/invalid.err"; then
  echo 'Expected invalid.pseed to fail' >&2
  exit 1
fi
grep -q 'syntax error' "$tmp/invalid.err"

if ./parseseed --tokens lexical_error.pseed >"$tmp/lexical.out" 2>"$tmp/lexical.err"; then
  echo 'Expected lexical_error.pseed to fail' >&2
  exit 1
fi
grep -q 'lexical error' "$tmp/lexical.err"

if ./parseseed --run undefined.pseed >"$tmp/undefined.out" 2>"$tmp/undefined.err"; then
  echo 'Expected undefined.pseed to fail' >&2
  exit 1
fi
grep -q 'undefined variable' "$tmp/undefined.err"

echo 'All ParseSeed smoke tests passed.'
