#include <bits/stdc++.h>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

void solve() {
  int n;
  cin >> n;

  vector<ll> nums(n);
  for (auto &x : nums)
    cin >> x;

  ll count = 0;

  for (int i = 0; i < n - 1; i++) {
    if (nums[i] > nums[i + 1]) {
      ll diff = nums[i] - nums[i + 1];
      nums[i + 1] += diff;
      count += diff;
    }
  }

  cout << count;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;   // uncomment when the problem has multiple test cases
  while (t--)
    solve();
}
