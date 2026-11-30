#include <bits/stdc++.h>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

void solve() {
  int n;
  cin >> n;

  ll num_sum = 0;
  ll x;

  vector<int> a(n - 1);

  for (int i = 0; i < n - 1; i++) {
    cin >> x;
    num_sum += x;
  }

  ll sum = (1LL * n * n + n) / 2;
  ll res = sum - num_sum;

  std::cout << res;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;   // uncomment when the problem has multiple test cases
  while (t--)
    solve();
}
