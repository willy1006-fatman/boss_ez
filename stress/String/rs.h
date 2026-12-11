inline string rstr(int n, int k) { // random over first k letters
  string s(n, 'a');
  for (auto& c : s) c = 'a' + rnd(0, k - 1);
  return s;
}
