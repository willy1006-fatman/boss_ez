#include <bits/stdc++.h>
#define rep(a,b,c) for(ll a=b;a<=c;++a) 
#define per(a,b,c) for(ll a=b;a>=c;--a) 
#define ff first 
#define ss second 
#define mp make_pair 
#define ALL(X) begin(X), end(X)
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
using ll = long long;
using namespace std;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

template <class T> using vec = vector<T>;
template <class T> istream& operator>>(istream&, vec<T>&);
template <class T, size_t N> istream& operator>>(istream&, array<T, N>&);

template <class T> istream& operator>>(istream& is, vec<T>& X) {
  for (auto& x : X) is >> x;
  return is;
}
template <class T, size_t N> istream& operator>>(istream& is, array<T, N>& X) {
  for (auto& x : X) is >> x;
  return is;
}

template <class T> constexpr T infty = 0;
template <> constexpr int infty<int> = 1'000'000'000;
template <> constexpr i64 infty<i64> = 1'000'000'000'000'000'000;
