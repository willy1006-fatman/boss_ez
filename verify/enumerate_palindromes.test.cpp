// verify: string/enumerate_palindromes
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/Manacher.cpp"
int main() { string s; cin >> s; auto r = manacher(s);
  for (int i = 0; i < ssize(r); i++) cout << r[i] << " \n"[i + 1 == ssize(r)]; }
