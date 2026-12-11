// verify: string/runenumerate
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/Z.cpp"
#include "../codebook/String/MainLorentz.cpp"
int main() {
  string s; cin >> s;
  // squares s[p, p + 2 len) for p in [l, r]; consecutive p with the same len lie in one run
  vec<array<int, 3>> sq; for (auto [l, r, len] : main_lorentz(s)) sq.push_back({len, l, r});
  ranges::sort(sq); map<pii, int> best; // (l, r) -> min period
  for (int i = 0; i < ssize(sq); ) {
    auto [len, l, r] = sq[i]; int j = i + 1;
    while (j < ssize(sq) && sq[j][0] == len && sq[j][1] <= r + 1) r = max(r, sq[j][2]), j++;
    pii key(l, r + 2 * len); auto it = best.find(key);
    if (it == end(best) || it->second > len) best[key] = len;
    i = j;
  }
  vec<array<int, 3>> runs; for (auto [k, t] : best) runs.push_back({t, k.first, k.second});
  ranges::sort(runs); cout << size(runs) << '\n';
  for (auto [t, l, r] : runs) cout << t << ' ' << l << ' ' << r << '\n';
}
