# C++ for CP: a reference for someone who knows Rust

Don't read this top to bottom. Keep it open in a tab, solve problems, and look things up here when you hit them. Sections are ordered roughly by when you'll need them.

---

## 1. Setup and running

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o sol sol.cpp && ./sol
```

Feed input from a file instead of typing it:

```bash
./sol < in.txt
```

Debug build (catches out-of-bounds, overflow, uninitialized-ish bugs that C++ otherwise ignores silently):

```bash
g++ -std=c++17 -g -fsanitize=address,undefined -o sol sol.cpp && ./sol < in.txt
```

On macOS, the default compiler may not have `bits/stdc++.h`. Install GCC via Homebrew (`brew install gcc`) and use `g++-14` (or whatever version you got).

---

## 2. The template (copy this for every problem)

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    // one test case
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;   // uncomment when the problem has multiple test cases
    while (t--) solve();
}
```

- `#include <bits/stdc++.h>` pulls in the whole standard library. Fine for CP, never do this in real projects.
- `using namespace std;` lets you write `vector` instead of `std::vector`.
- `using ll = long long;` is a type alias so you can write `ll`.
- The two `ios` / `cin.tie` lines make input/output fast. After them, don't mix `cin/cout` with `scanf/printf`.

---

## 3. Types and the number-one source of bugs: overflow

| Type          | Range (approx)       | Use for                      |
| ------------- | -------------------- | ---------------------------- |
| `int`         | ±2.1 × 10^9          | small counts, indices        |
| `long long`   | ±9.2 × 10^18         | sums, products, anything big |
| `double`      | ~15 digits precision | decimals                     |
| `long double` | more precision       | when `double` isn't enough   |
| `char`        | one character        | letters, digits              |
| `bool`        | true / false         | flags                        |
| `string`      | text                 | strings                      |

**Rule: if a value, a sum, or a product might exceed ~2 × 10^9, use `long long`. When in doubt, use `long long`.**

Overflow in C++ is silent. No panic, just garbage. This is the reason Weird Algorithm needs `long long`.

```cpp
int a = 1000000000, b = 1000000000;
long long wrong = a * b;        // overflows BEFORE it's assigned
long long right = 1LL * a * b;  // 1LL makes the multiplication 64-bit
```

Other number gotchas:

- **Integer division truncates toward zero.** `7 / 2 == 3`, `-7 / 2 == -3`.
- **`%` can be negative.** `-7 % 3 == -1`. Safe non-negative mod: `((a % m) + m) % m`.
- **`1e9` is a double,** not an int. `int x = 1e9;` works (converts), but be careful when mixing.
- **Variables are mutable by default.** Write `const` to make something immutable.
- **Uninitialized local variables hold garbage.** `int x;` is not zero. Global variables, however, start at zero.

Useful constants:

```cpp
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
```

---

## 4. Input and output

```cpp
int n;
cin >> n;                 // read one value
long long x; string s; char c; double d;
cin >> x >> s >> c >> d;  // whitespace-separated, chain as many as you like

cout << n << "\n";        // use "\n", NOT endl (endl flushes and is slow)
cout << x << " " << s << "\n";
```

Read `n` numbers into a vector:

```cpp
int n;
cin >> n;
vector<int> a(n);
for (auto &x : a) cin >> x;   // & matters: cin writes into the element itself
```

Print a vector:

```cpp
for (int x : a) cout << x << " ";
cout << "\n";
```

Read until end of input:

```cpp
int x;
while (cin >> x) { /* ... */ }
```

Read a whole line (with spaces):

```cpp
string line;
getline(cin, line);
// If you did `cin >> n;` just before, first do cin.ignore(); to eat the leftover newline.
```

Print decimals with fixed precision:

```cpp
cout << fixed << setprecision(6) << 3.14159265 << "\n";
```

Print to stderr (for debugging, judges ignore it):

```cpp
cerr << "debug: " << x << "\n";
```

---

## 5. Control flow

```cpp
if (a > b) { ... } else if (a == b) { ... } else { ... }

for (int i = 0; i < n; i++) { ... }          // i from 0 to n-1
for (int i = n - 1; i >= 0; i--) { ... }     // backwards

for (int x : v) { ... }        // copy of each element
for (auto &x : v) { ... }      // reference: can modify v's elements
for (const auto &x : v) { ... }  // reference, no copy, read-only (good for big elements)

while (cond) { ... }
break;      // exit the loop
continue;   // next iteration
```

Ternary: `int m = (a > b) ? a : b;`

Careful: `if (a = b)` assigns instead of comparing and compiles fine. Use `==`.

---

## 6. Functions

```cpp
int add(int a, int b) {
    return a + b;
}
```

Arguments are **copied by default**. For big things like vectors, pass by reference:

```cpp
void f(vector<int> &v)        { v.push_back(1); }   // can modify the caller's vector
int  g(const vector<int> &v)  { return v.size(); }  // read-only, no copy
```

Copying a big vector on every recursive call is a classic way to get Time Limit Exceeded. Use `&`.

Global variables are normal and common in CP, especially for recursion (saves you passing everything around):

```cpp
int n;
vector<int> a;     // globals start zero/empty
```

---

## 7. vector (your main container; like Rust's Vec)

```cpp
vector<int> v;              // empty
vector<int> v(n);           // n zeros
vector<int> v(n, -1);       // n copies of -1
vector<int> v = {1, 2, 3};

v.push_back(5);
v.pop_back();
v.size();                   // number of elements (unsigned, see pitfall below)
v.empty();
v.back();  v.front();
v[i];                       // NOT bounds-checked
v.at(i);                    // bounds-checked, throws. Use while debugging
v.clear();
v.resize(k);
v.insert(v.begin() + i, x); // O(n), slow
v.erase(v.begin() + i);     // O(n), slow
```

2D vector (grid / DP table):

```cpp
vector<vector<int>> grid(n, vector<int>(m, 0));   // n rows, m columns, all 0
grid[i][j] = 5;
```

Adjacency list for a graph (you'll need this in the Graphs section):

```cpp
vector<vector<int>> adj(n + 1);   // nodes 1..n
adj[a].push_back(b);
adj[b].push_back(a);              // undirected
```

**Pitfall: `v.size()` is unsigned.** If `v` is empty, `v.size() - 1` wraps to a gigantic number.

```cpp
for (int i = 0; i < v.size() - 1; i++) { }       // BUG when v is empty
for (int i = 0; i < (int)v.size() - 1; i++) { }  // fine
```

---

## 8. string

```cpp
string s = "hello";
s.size();               // length
s[i];                   // i-th char, not bounds-checked
s += "world";           // append
s.push_back('!');
s.substr(pos, len);     // len characters starting at pos
s.find("ll");           // index, or string::npos if absent
s == t;  s < t;         // comparison, lexicographic
reverse(s.begin(), s.end());

to_string(42);          // int -> string
stoi("42");             // string -> int
stoll("42");            // string -> long long
```

Char tricks:

```cpp
c - '0';                // digit char -> its number
c - 'a';                // letter -> 0..25 (handy for counting arrays)
cnt[s[i] - 'A']++;      // with vector<int> cnt(26)
```

---

## 9. pair, tuple, struct

```cpp
pair<int, int> p = {3, 4};
p.first;  p.second;
vector<pair<int, int>> v;
v.push_back({1, 2});
// Pairs compare lexicographically (first, then second), so sort(v) just works.

auto [x, y] = p;        // structured binding (C++17)

array<int, 3> t = {1, 2, 3};   // fixed-size, also compares lexicographically

struct Edge {
    int to;
    ll w;
};                      // <-- the semicolon is required
Edge e = {3, 10};
e.to;
```

---

## 10. The other containers

| C++                  | Rust equivalent | Notes                     |
| -------------------- | --------------- | ------------------------- |
| `map<K,V>`           | `BTreeMap`      | sorted by key, O(log n)   |
| `set<T>`             | `BTreeSet`      | sorted, unique, O(log n)  |
| `multiset<T>`        | none            | sorted, allows duplicates |
| `unordered_map<K,V>` | `HashMap`       | O(1) average              |
| `unordered_set<T>`   | `HashSet`       | O(1) average              |
| `stack<T>`           | `Vec` as stack  | push, top, pop            |
| `queue<T>`           | `VecDeque`      | push, front, pop          |
| `deque<T>`           | `VecDeque`      | push/pop at both ends     |
| `priority_queue<T>`  | `BinaryHeap`    | **max**-heap by default   |

On Codeforces, prefer `map` over `unordered_map` (unordered ones can be attacked with anti-hash tests). On CSES either is fine.

### map

```cpp
map<string, int> cnt;
cnt["a"]++;                      // missing keys are created with value 0
cnt.count("a");                  // 0 or 1, use as "does it exist"
cnt.erase("a");
for (auto &[key, val] : cnt) cout << key << " " << val << "\n";   // iterates in sorted order
```

### set

```cpp
set<int> s;
s.insert(5);
s.erase(5);
s.count(5);                      // 0 or 1
*s.begin();                      // smallest
*s.rbegin();                     // largest
auto it = s.lower_bound(x);      // first element >= x
if (it != s.end()) cout << *it;  // always check against end() before dereferencing
```

Careful with `multiset`: `ms.erase(x)` removes **all** copies of `x`. To remove one: `ms.erase(ms.find(x))`.

### stack / queue

```cpp
stack<int> st;  st.push(1);  st.top();  st.pop();  st.empty();
queue<int> q;   q.push(1);   q.front(); q.pop();   q.empty();
```

`pop()` returns nothing. Read with `top()` / `front()` first, then pop.

### priority_queue

```cpp
priority_queue<int> mx;                                // max-heap
priority_queue<int, vector<int>, greater<int>> mn;     // min-heap
mx.push(5);  mx.top();  mx.pop();
```

For Dijkstra-style min-heaps of pairs: `priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>>`.

---

## 11. Algorithms you'll use constantly

All of these take iterator ranges: `v.begin(), v.end()`.

```cpp
sort(v.begin(), v.end());                       // ascending
sort(v.rbegin(), v.rend());                     // descending
sort(v.begin(), v.end(), greater<int>());       // also descending
reverse(v.begin(), v.end());

*max_element(v.begin(), v.end());               // max value
*min_element(v.begin(), v.end());
accumulate(v.begin(), v.end(), 0LL);            // sum (0LL so the sum is long long!)

swap(a, b);
min(a, b);  max(a, b);                          // both args must be the SAME type
max(1LL, x);                                    // if x is long long, make the other one long long too

iota(v.begin(), v.end(), 0);                    // fills 0, 1, 2, ...
fill(v.begin(), v.end(), -1);

// remove duplicates
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());

// all permutations (start from sorted)
sort(v.begin(), v.end());
do {
    // use v
} while (next_permutation(v.begin(), v.end()));
```

### Binary search (the vector must be sorted)

```cpp
binary_search(v.begin(), v.end(), x);                 // true/false: is x present
auto it = lower_bound(v.begin(), v.end(), x);         // first element >= x
auto it2 = upper_bound(v.begin(), v.end(), x);        // first element >  x
int idx = it - v.begin();                             // iterator -> index
// if it == v.end(), no such element exists
```

### Lambdas (custom sort orders)

```cpp
sort(v.begin(), v.end(), [](int a, int b) {
    return a > b;                    // return true if a should come BEFORE b
});

vector<pair<int,int>> p;
sort(p.begin(), p.end(), [](const auto &a, const auto &b) {
    return a.second < b.second;      // sort by second element
});
```

---

## 12. Recursion patterns

You said you're bad at recursion. Here's the whole trick:

1. **Write the base case first.** When is the problem trivially small?
2. **Assume the function already works for a smaller input.** Don't trace the whole call tree.
3. **Ask: given the answer for the smaller one, what do I do to get this one's answer?**

Then trace `n = 2` or `n = 3` by hand on paper. Never try to hold the entire tree in your head.

### Pattern A: "take it or leave it" (all subsets)

```cpp
int n;
vector<int> chosen;

void search(int k) {
    if (k == n) {
        // `chosen` now holds one complete subset, process it here
        return;
    }
    search(k + 1);                 // option 1: don't take k
    chosen.push_back(k);
    search(k + 1);                 // option 2: take k
    chosen.pop_back();             // UNDO, so the next branch starts clean
}
```

### Pattern B: "pick the next one" (all permutations)

```cpp
int n;
vector<int> perm;
vector<bool> used;

void search() {
    if ((int)perm.size() == n) {
        // process perm
        return;
    }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = true;
        perm.push_back(i);
        search();
        used[i] = false;           // undo
        perm.pop_back();           // undo
    }
}
// before calling: used.assign(n, false); search();
```

The "choose, recurse, **undo**" shape is called backtracking. The undo step is the part people forget.

**Depth warning:** recursion depth of ~10^5 or more can crash with a stack overflow. If a problem needs very deep recursion, convert it to a loop with your own stack.

---

## 13. Bit tricks (you'll meet these in subset problems)

```cpp
x & 1;                 // is x odd?
1 << k;                // 2^k
x & (1 << k);          // is bit k set in x?
x | (1 << k);          // set bit k
x ^ (1 << k);          // flip bit k
__builtin_popcount(x); // number of set bits (use __builtin_popcountll for long long)

// loop over all subsets of an n-element set
for (int mask = 0; mask < (1 << n); mask++) {
    for (int i = 0; i < n; i++) {
        if (mask & (1 << i)) { /* element i is in this subset */ }
    }
}
```

---

## 14. Modular arithmetic (when the answer is "mod 10^9+7")

```cpp
const int MOD = 1e9 + 7;
ll a, b;
(a + b) % MOD;
(a * b) % MOD;                    // a, b must be long long and already < MOD
((a - b) % MOD + MOD) % MOD;      // subtraction: avoid negatives
```

Apply `% MOD` after **every** addition/multiplication inside loops, not once at the end.

---

## 15. Rust → C++ cheat sheet

| Rust                     | C++                                                                         |
| ------------------------ | --------------------------------------------------------------------------- |
| `let mut x: i64 = 0;`    | `long long x = 0;`                                                          |
| `let x = 5;` (immutable) | `const int x = 5;`                                                          |
| `Vec<i32>`               | `vector<int>`                                                               |
| `v.push(x)`              | `v.push_back(x)`                                                            |
| `v.len()`                | `v.size()`                                                                  |
| `v.sort()`               | `sort(v.begin(), v.end());`                                                 |
| `for i in 0..n`          | `for (int i = 0; i < n; i++)`                                               |
| `for x in &v`            | `for (const auto &x : v)`                                                   |
| `x as i64`               | `(long long)x`                                                              |
| `println!("{}", x)`      | `cout << x << "\n";`                                                        |
| `HashMap` / `BTreeMap`   | `unordered_map` / `map`                                                     |
| `BTreeSet`               | `set`                                                                       |
| `BinaryHeap` (max)       | `priority_queue` (also max)                                                 |
| `Option<T>`              | no equivalent: use a sentinel like `-1`, or compare an iterator to `.end()` |
| out-of-bounds → panic    | out-of-bounds → **silent garbage or weird crash**                           |
| overflow → panic (debug) | overflow → **silent wraparound**                                            |
| borrow checker           | none, so you can do anything, including breaking things                     |

---

## 16. Common mistakes checklist

When your solution fails and you don't know why, go down this list:

1. **Overflow.** Should anything be `long long`? Is `a * b` computed in `int` before being stored?
2. **`v.size() - 1` on an empty vector.** Cast to `int`.
3. **Out-of-bounds index.** Is the array big enough? 1-indexed vs 0-indexed? (Make arrays `n + 1` for 1-indexing.)
4. **Uninitialized variable.** Did you set a starting value?
5. **Resetting between test cases.** Globals/vectors from the previous test still hold old data.
6. **Mixed types in `min`/`max`.** Compile error: make both the same type.
7. **`=` instead of `==`** in an `if`.
8. **Using `endl`** in a loop that prints a lot (slow).
9. **Output format.** Trailing spaces are usually fine, but a missing newline or the wrong case (`YES` vs `Yes`) is not.
10. **Not testing the smallest input** (`n = 1`, empty, all equal).

Run with sanitizers (section 1) to catch 2, 3, and some of 1 and 4 automatically.

---

## 17. Where to look things up

- **cppreference.com**: the reference for every function above
- **cses.fi/problemset**: your problems
- **usaco.guide**: when a problem needs a concept (prefix sums, binary search, DP, graphs), read just that module, then go back to the problem
- Google "c++ <thing> example" and read the first cppreference or Stack Overflow hit. That's normal; every CP person does it.
