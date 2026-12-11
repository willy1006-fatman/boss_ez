// max-heap vectors as std::push_heap / pop_heap use;
// meld costs O(A (log B - log A + 1)) for sizes A <= B
// => any merge sequence of n items costs O(n log n)
template <class T> void down_heap(vec<T> &h, int u) {
  for (int n = size(h), v; (v = 2*u + 1) < n; u = v) {
    if (v + 1 < n && h[v] < h[v + 1]) v++;
    if (!(h[u] < h[v])) break;
    swap(h[u], h[v]);
  }
}
template <class T> void meld(vec<T> &a, vec<T> &b) {
  if (size(a) < size(b)) swap(a, b);
  int l = size(a), r = l + size(b) - 1;
  a.insert(a.end(), ALL(b)), b.clear();
  while (l) {
    l = (l - 1) / 2, r = (r - 1) / 2;
    for (int i = r; i >= l; i--) down_heap(a, i);
  }
}
