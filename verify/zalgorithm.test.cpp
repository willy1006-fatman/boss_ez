// verify: string/zalgorithm
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/Z.cpp"
int main() { string s; cin >> s; auto z = z_algo(s); z[0] = size(s);
  for (int i = 0; i < ssize(z); i++) cout << z[i] << " \n"[i + 1 == ssize(z)]; }
