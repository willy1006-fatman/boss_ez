#!/usr/bin/env bash
# usage: verify/run.sh [x.test.cpp ...]  (default: all *.test.cpp)
# each test file starts with "// verify: <category>/<problem>"
# LCP: library-checker-problems clone (default ../../library-checker-problems)
set -u
cd "$(dirname "$0")"
LCP=${LCP:-$(realpath ../../../library-checker-problems)}
PY=$LCP/.venv/bin/python; [ -x "$PY" ] || PY=python3
ulimit -s unlimited
mkdir -p build
../stress/gen.sh  # Poly_full.cpp for the polynomial tests
fail=0
for t in "${@:-*.test.cpp}"; do
  for f in $t; do
    p=$(sed -n '1s|^// verify: *||p' "$f")
    dir=$LCP/$p; name=$(basename "$p")
    if [ ! -d "$dir/out" ] || [ -z "$(ls -A "$dir/out" 2>/dev/null)" ]; then
      echo "[gen] $name"; (cd "$LCP" && "$PY" generate.py -p "$name" > /dev/null 2>&1) \
        || { echo "  generate failed: $name"; fail=1; continue; }
    fi
    bin=build/${f%.test.cpp}
    g++ -std=c++20 -O2 -o "$bin" "$f" || { echo "CE  $f"; fail=1; continue; }
    tl=$(sed -n 's/^timelimit *= *//p' "$dir/info.toml" | tr -d '\r')
    ok=0 all=0 worst=0
    for in in "$dir"/in/*.in; do
      c=$(basename "$in" .in); all=$((all + 1))
      s=$(date +%s.%N)
      if ! timeout 60 "$bin" < "$in" > build/out.txt 2> /dev/null; then
        echo "  RE/TLE $c"; continue; fi
      e=$(echo "$(date +%s.%N) - $s" | bc)
      (( $(echo "$e > $worst" | bc) )) && worst=$e
      if "$dir/checker" "$in" build/out.txt "$dir/out/$c.out" > /dev/null 2>&1; then
        ok=$((ok + 1)); else echo "  WA $c"; fi
    done
    st=AC; [ $ok -ne $all ] && st=FAIL && fail=1
    (( $(echo "$worst > $tl" | bc) )) && st="$st (TLE? > ${tl}s)"
    printf '%-4s %-28s %d/%d  max %.2fs\n' "$st" "$f" $ok $all $worst
  done
done
exit $fail
