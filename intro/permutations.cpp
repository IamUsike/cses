#include <bits/stdc++.h>
#include <iostream>
using namespace std;

using ll = long long;

void solve() {
  int n;
  cin >> n;

  if (n == 1) {
    cout << 1;
    return;
  }

  if (n < 4) {
    std::cout << "NO SOLUTION";
    return;
  }

  int i = 2;
  while (i <= n) {
    cout << i << " ";
    i += 2;
  }

  i = 1;
  while (i <= n) {
    cout << i << " ";
    i += 2;
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;   // uncomment when the problem has multiple test cases
  while (t--)
    solve();
}
