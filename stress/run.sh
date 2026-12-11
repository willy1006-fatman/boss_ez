#!/usr/bin/env bash
# usage: stress/run.sh [Section/Name.cpp ...]  (default: all)
# FAST=1: -O2 only (no sanitizers); default adds ASan/UBSan
set -u
cd "$(dirname "$0")"
flags="-std=c++20 -O2 -g -D_GLIBCXX_ASSERTIONS"
[ "${FAST:-0}" = 1 ] || flags="$flags -fsanitize=address,undefined -fno-sanitize-recover=all"
export ASAN_OPTIONS=detect_leaks=0:handle_abort=1
./gen.sh
files=("$@"); [ $# -eq 0 ] && mapfile -t files < <(find . -path ./build -prune -o -name '*.cpp' -print | sed 's|^\./||' | sort)
fail=0
for f in "${files[@]}"; do
  bin=build/$(echo "${f%.cpp}" | tr / _)
  if ! g++ $flags -o "$bin" "$f" 2> "$bin.log"; then
    printf 'CE    %s\n' "$f"; fail=1; continue; fi
  s=$(date +%s.%N)
  if timeout 300 "$bin" > /dev/null 2> "$bin.err"; then st=OK; else st=FAIL; fail=1; fi
  printf '%-5s %-45s %6.2fs\n' $st "$f" "$(echo "$(date +%s.%N) - $s" | bc)"
  [ $st = FAIL ] && head -5 "$bin.err" | sed 's/^/      /'
done
exit $fail
