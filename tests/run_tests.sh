#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-./build/hazy}"
TMPDIR="$(mktemp -d)"
trap 'rm -rf "$TMPDIR"' EXIT

fail() {
  echo "FAIL: $1" >&2
  exit 1
}

assert_eq() {
  local name="$1" expected="$2" actual="$3"
  if [[ "$actual" != "$expected" ]]; then
    fail "$name — expected: [$expected], got: [$actual]"
  fi
  echo "PASS: $name"
}

# 1. Tokenize
cat <<'EOF' > "$TMPDIR/tok.lox"
var x = 42;
EOF
out="$("$BIN" tokenize "$TMPDIR/tok.lox")"
expected=$'VAR var null\nIDENTIFIER x null\nEQUAL = null\nNUMBER 42 42.0\nSEMICOLON ; null\nEOF  null'
assert_eq "tokenize variable declaration" "$expected" "$out"

# 2. Parse expression
cat <<'EOF' > "$TMPDIR/parse.lox"
1 + 2 * 3
EOF
out="$("$BIN" parse "$TMPDIR/parse.lox")"
assert_eq "parse operator precedence" "(+ 1.0 (* 2.0 3.0))" "$out"

# 3. Evaluate expression
cat <<'EOF' > "$TMPDIR/eval.lox"
(5 + 10) * 2
EOF
out="$("$BIN" evaluate "$TMPDIR/eval.lox")"
assert_eq "evaluate arithmetic" "30" "$out"

# 4. Run statements: arithmetic, logic, strings, variables, assignment
cat <<'EOF' > "$TMPDIR/basics.lox"
print 5 + 10 * 2;
print 5 > 3 == true;
print "Hello " + "Hazy!";
var a = 10;
a = a * 2 + 5;
print a;
EOF
out="$("$BIN" run "$TMPDIR/basics.lox")"
expected=$'25\ntrue\nHello Hazy!\n25'
assert_eq "run basics and assignment" "$expected" "$out"

# 5. Run nested lexical scoping
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
out="$("$BIN" run "$SCRIPT_DIR/../examples/scoping.lox")"
expected=$'inner a\nouter b\nglobal c\nouter a\nouter b\nglobal c\nglobal a\nglobal b\nglobal c'
assert_eq "run lexical block scoping" "$expected" "$out"

# 6. Runtime error returns exit code 70
cat <<'EOF' > "$TMPDIR/err.lox"
print 1 + "oops";
EOF
set +e
"$BIN" run "$TMPDIR/err.lox" > /dev/null 2>&1
code=$?
set -e
assert_eq "runtime type error exit code" "70" "$code"

echo "All smoke tests passed."
