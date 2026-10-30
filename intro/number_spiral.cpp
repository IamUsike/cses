#include <algorithm>
#include <bits/stdc++.h>
#include <cstdlib>
using namespace std;

using ll = long long;

void solve() {
  int input_count;
  std::cin >> input_count;

  while (input_count--) {
    ll y, x;
    std::cin >> y;
    std::cin >> x;

    ll max = std::max(y, x);

    ll y0, x0;
    if (max % 2 == 1) {
      y0 = 1;
      x0 = max;
    } else {
      y0 = max;
      x0 = 1;
    }

    ll res = (max * max) - (abs(y - y0) + abs(x - x0));

    std::cout << res << "\n";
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
