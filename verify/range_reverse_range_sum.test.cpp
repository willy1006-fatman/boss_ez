// verify: data_structure/range_reverse_range_sum
#include "../codebook/Basic/DefaultCode.cpp"
// Treap with the lazy tag filled in: rev flag + subtree sum (hooks from stress/gen.sh)
int op_t; i64 op_res;
#define TREAP_NODE bool rev = 0; i64 sum = 0; \
  void down() { if (exchange(rev, 0)) { swap(l, r); for (auto c : {l, r}) if (c) c->rev ^= 1; } }
#define TREAP_UP sum = key + (l ? l->sum : 0) + (r ? r->sum : 0)
#define TREAP_OP if (!b) op_res = 0; else if (op_t == 0) b->rev ^= 1; else op_res = b->sum
#include "../stress/build/Treap_hook.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; cin >> n >> q; Treap<i64> t;
  for (int i = 0; i < n; i++) { i64 a; cin >> a; t.rt = t.merge(t.rt, (new Treap<i64>::node{a})->up()); }
  for (int l, r; q--; ) { cin >> op_t >> l >> r; t.interval(l, r); if (op_t) cout << op_res << '\n'; } }
