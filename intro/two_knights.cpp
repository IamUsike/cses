#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// each attacking pair sits and the corner of either a
// 2x3 or a 3x2 rectangle
void solve() {
  int n;
  std::cin >> n;

  for (ll i = 1; i <= n; i++) {
    // total no of positions that the 2 knights can be placed in
    // k^2 c 2
    ll total_posn = i * i * (i * i - 1) / 2;
    // each of those rectangles can have kights in 2 opp corners
    // so 2 * no of (2x3) * no of (3x2) rectangles
    ll attacking_pair = 2 * 2 * (i - 1) * (i - 2);

    std::cout << total_posn - attacking_pair << "\n";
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
