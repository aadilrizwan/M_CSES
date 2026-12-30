// Problem: Counting Numbers
// Problem Link: https://cses.fi/problemset/task/2220
// Approach: Digit DP counting integers in [0, x] with no two adjacent equal digits, tracking leading zeros.
// TC: O(digits * 10 * 2 * 2)
// SC: O(digits * 10)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll memo[20][11][2][2];
string s;

ll dfs(int pos, int prev, bool tight, bool started) {
    if (pos == (int)s.size()) return 1;
    ll &res = memo[pos][prev][tight][started];
    if (res != -1) return res;
    res = 0;
    int lim = tight ? (s[pos] - '0') : 9;
    for (int d = 0; d <= lim; d++) {
        if (started && d == prev) continue;
        bool nStarted = started || (d != 0);
        res += dfs(pos + 1, nStarted ? d : 10, tight && (d == lim), nStarted);
    }
    return res;
}

ll countUpto(ll x) {
    if (x < 0) return 0;
    s = to_string(x);
    memset(memo, -1, sizeof(memo));
    return dfs(0, 10, true, false);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ll a, b; cin >> a >> b;
    cout << countUpto(b) - countUpto(a - 1) << "\n";
    return 0;
}
