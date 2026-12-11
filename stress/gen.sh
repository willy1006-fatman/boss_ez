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
# PointInTriangle: user-filled stubs "{  }" become declarations
sed 's|) {  }$|);|' $C/Geometry/PointInTriangle.cpp > build/PointInTriangle_decl.cpp
# Treap: hooks at the lazy-tag placeholder, up() and "// operate"
sed -e 's|void down() {} // lazy tag placeholder|TREAP_NODE|' \
    -e 's|size = 1 + sz(l) + sz(r); return this; }|size = 1 + sz(l) + sz(r); TREAP_UP; return this; }|' \
    -e 's|// operate|TREAP_OP;|' $C/DataStructure/Treap.cpp > build/Treap_hook.cpp
# Fwt: skeleton; "// do something" becomes FWT_OP (x = a[j ^ 1 << i], y = a[j]); subs_conv stub dropped
sed 's|// do something|FWT_OP;|' $C/Polynomial/Fwt.cpp | awk '/^vec<int> subs_conv/ { exit } 1' > build/Fwt_hook.cpp
# BitsetLCS: struct Bits (up to "};") and the main-body snippet after it
awk '{ print > (s ? "build/BitsetLCS_body.cpp" : "build/BitsetLCS_bits.cpp") } /^};$/ { s = 1 }' $C/Else/BitsetLCS.cpp
