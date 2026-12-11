// verify: string/lyndon_factorization
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/LyndonFactorization.cpp"
int main() { string s; cin >> s; int p = 0; cout << 0;
  for (auto& w : duval(s)) cout << ' ' << (p += size(w));
  cout << '\n'; }
