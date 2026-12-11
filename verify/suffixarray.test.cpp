// verify: string/suffixarray
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/SAIS-C++20.cpp"
int main() { string s; cin >> s; Suffix sf(s);
  for (int i = 0; i < ssize(sf.sa); i++) cout << sf.sa[i] << " \n"[i + 1 == ssize(sf.sa)]; }
