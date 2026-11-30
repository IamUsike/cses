#include <bits/stdc++.h>
#include <iostream>
using namespace std;

using ll = long long;

const int MOD = 1e9 + 7;
void solve() {
  ll n;
  cin >> n;

  ll res = 1;
  while (n > 0) {
    int div = (n % 62 == 0) ? 62 : n % 62;
    res = res * ((1LL << div) % MOD) % MOD;
    n -= div;
  }
  std::cout << res << "\n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;   // uncomment when the problem has multiple test cases
  while (t--)
    solve();
}
