#include "../common.h"
#include "../../codebook/Graph/Chordal.cpp"
#include "chordal_cycle.h"
// output validated directly (PEO property / induced cycle >= 4); YES/NO vs greedy simplicial elimination
bool brute(int n, const vec<vec<char>> &A) {  // chordal iff simplicial vertices can be removed one by one
  vec<char> gone(n);
  for (int it = 0; it < n; it++) {
    int f = -1;
    for (int v = 0; v < n && f < 0; v++) if (!gone[v]) {
      vec<int> nb; for (int u = 0; u < n; u++) if (!gone[u] && A[v][u]) nb.push_back(u);
      bool ok = 1; for (int a : nb) for (int b : nb) if (a != b && !A[a][b]) ok = 0;
      if (ok) f = v;
    }
    if (f < 0) return 0;
    gone[f] = 1;
  }
  return 1;
}
int main() {
  for (int t = 0; t < 30000; t++) {
    int n = rnd(1, t < 20000 ? 9 : 40), type = t % 4; vec<vec<char>> A(n, vec<char>(n));
    auto add = [&](int a, int b) { if (a != b) A[a][b] = A[b][a] = 1; };
    if (type == 0) { int p = rnd(0, 100); for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rnd(0, 99) < p) add(i, j); }
    else if (type == 1) {  // interval graph (chordal)
      vec<pii> iv(n); for (auto &[l, r] : iv) l = rnd(0, 3 * n), r = l + rnd(0, 6);
      for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (max(iv[i].first, iv[j].first) <= min(iv[i].second, iv[j].second)) add(i, j);
    } else if (type == 2) {  // partial k-tree style: attach to a subset of a clique among earlier vertices (chordal)
      vec<vec<int>> cl(n);
      for (int i = 1; i < n; i++) { int j = rnd(0, i - 1); vec<int> c = cl[j]; c.push_back(j);
        shuffle(ALL(c), rng); c.resize(rnd(1, size(c))); for (int x : c) add(i, x); cl[i] = c; }
    } else {  // long cycle + a few chords
      if (n >= 4) for (int i = 0; i < n; i++) add(i, (i + 1) % n);
      for (int k = rnd(0, 3); k--; ) add(rnd(0, n - 1), rnd(0, n - 1));
    }
    vec<int> perm(n); iota(ALL(perm), 0); shuffle(ALL(perm), rng);  // relabel
    vec<vec<int>> g(n); vec<vec<char>> B(n, vec<char>(n));
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (A[i][j]) g[perm[i]].push_back(perm[j]), B[perm[i]][perm[j]] = 1;
    for (auto &a : g) shuffle(ALL(a), rng);
    auto [ok, r] = chordal(g); bool exp = brute(n, B);
    CHECK(ok == exp, << "t=" << t << " n=" << n);
    if (ok) {
      vec<int> pos(n, -1); CHECK(size(r) == n); for (int i = 0; i < n; i++) CHECK(pos[r[i]] < 0), pos[r[i]] = i;
      for (int v = 0; v < n; v++) for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++)
        if (B[v][a] && B[v][b] && pos[a] > pos[v] && pos[b] > pos[v]) CHECK(B[a][b], << "PEO t=" << t);
      if (n <= 12) {  // the printed comment: w = chi = max(1 + |N+(v)|), greedy colouring on reverse PEO, greedy MIS on PEO
        int w = 0, cl = 0, is = 0; vec<int> isind(1 << n), isclq(1 << n);
        for (int v = 0; v < n; v++) { int c = 1; for (int u = 0; u < n; u++) c += B[v][u] && pos[u] > pos[v]; w = max(w, c); }
        for (int S = 0; S < 1 << n; S++) { bool I = 1, K = 1;
          for (int a = 0; a < n; a++) if (S >> a & 1) for (int b = a + 1; b < n; b++) if (S >> b & 1) (B[a][b] ? I : K) = 0;
          isind[S] = I, isclq[S] = K; if (K) cl = max(cl, popcount(unsigned(S))); if (I) is = max(is, popcount(unsigned(S))); }
        vec<int> dp(1 << n, 99); dp[0] = 0;  // chromatic number: cover by independent sets
        for (int S = 1; S < 1 << n; S++) for (int T = S; T; T = (T - 1) & S) if (isind[T]) dp[S] = min(dp[S], dp[S ^ T] + 1);
        vec<int> col(n, -1); int mxc = 0;
        for (int i = n - 1; i >= 0; i--) { int v = r[i]; vec<char> used(n + 1);
          for (int u = 0; u < n; u++) if (B[v][u] && col[u] >= 0) used[col[u]] = 1;
          while (used[++col[v]]); mxc = max(mxc, col[v] + 1); }
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) if (B[a][b]) CHECK(col[a] != col[b]);
        vec<char> tk(n); int gi = 0;
        for (int v : r) { bool f = 1; for (int u = 0; u < n; u++) if (B[v][u] && tk[u]) f = 0; if (f) tk[v] = 1, gi++; }
        CHECK(w == cl && w == dp[(1 << n) - 1] && mxc == w && gi == is, << "apps t=" << t << " w=" << w << " cl=" << cl << " chi=" << dp[(1 << n) - 1] << " greedy=" << mxc << " mis=" << is << " gmis=" << gi);
      }
    } else {
      CHECK(size(r) == 3, << "t=" << t); r = chordal_cycle(g, r[0], r[1], r[2]);
      int k = size(r); CHECK(k >= 4, << "t=" << t); vec<char> seen(n);
      for (int x : r) CHECK(!seen[x]), seen[x] = 1;
      for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++)
        CHECK(B[r[i]][r[j]] == (j == i + 1 || (i == 0 && j == k - 1)), << "cycle t=" << t);
    }
  }
  return report();
}
