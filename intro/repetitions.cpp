#include <bits/stdc++.h>
#include <iostream>
#include <string>
using namespace std;

using ll = long long;

void solve() {
  string dna;
  cin >> dna;

  int longest = 1;

  int cur_max = 1;
  for (int i = 0; i < dna.length() - 1; i++) {
    if (dna[i] == dna[i + 1]) {
      cur_max += 1;
    } else {
      cur_max = 1;
    }
    longest = (cur_max > longest) ? cur_max : longest;
  }

  cout << longest;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;   // uncomment when the problem has multiple test cases
  while (t--)
    solve();
}
