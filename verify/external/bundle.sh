#!/usr/bin/env bash
# Inline every #include "..." (recursively, relative to the including file, once each) for submission.
# Usage: ./bundle.sh abc372g.cpp > submit.cpp   (run ../../stress/gen.sh first for build/ hooks)
python3 - "$1" <<'PY'
import os, re, sys
seen = set()
def go(path):
    path = os.path.realpath(path)
    if path in seen: return
    seen.add(path)
    for line in open(path):
        m = re.match(r'\s*#include\s+"([^"]+)"', line)
        if m: go(os.path.join(os.path.dirname(path), m.group(1)))
        elif not re.match(r'\s*#pragma once', line): sys.stdout.write(line)
    sys.stdout.write('\n')
go(sys.argv[1])
PY
