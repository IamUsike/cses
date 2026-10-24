#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
  ll num;
  cin >> num;

  while (1) {
    std::cout << num << " ";
    if (num == 1) {
      return;
    } else if (num % 2 == 1) {
      num = num * 3 + 1;
    } else {
      num /= 2;
    }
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
