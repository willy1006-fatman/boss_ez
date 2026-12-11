#!/usr/bin/env bash
# Generate build/ variants of templates that cannot be included as-is. Run from stress/.
set -e
mkdir -p build
C=../codebook
# Poly subsection members are pasted inside struct Poly
awk '/Polynomial subsection members go here/ {
  n = split("Multipoint LinearRec Shift PowerProjection", f, " ")
  for (i = 1; i <= n; i++) print "#include \"../../codebook/Polynomial/" f[i] ".cpp\""
  next } 1' $C/Polynomial/Poly.cpp > build/Poly_full.cpp
# Div.cpp ends with plain-text rules; keep only the code above them
awk '/^a \/ b/ { exit } 1' $C/Basic/Div.cpp > build/Div_code.cpp
# All_LCS only documents how to read h; expose h after each row via a hook
sed 's|// LCS(s\[0, a\], t\[b, c\]) =.*|ALL_LCS_HOOK(a, h);|' $C/Else/All_LCS.cpp > build/All_LCS_hook.cpp
# RotatingSweepLine: hook at "update value here"
sed 's|// update value here|ROT_HOOK(e[i].d, l, r, ord, pos);|' $C/Geometry/RotatingSweepLine.cpp > build/RotatingSweepLine_hook.cpp
# PointInTriangle: user-filled stubs "{  }" become declarations
sed 's|) {  }$|);|' $C/Geometry/PointInTriangle.cpp > build/PointInTriangle_decl.cpp
