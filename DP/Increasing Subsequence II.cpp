// Problem: Increasing Subsequence II
// Problem Link: https://cses.fi/problemset/task/1748
// Approach: Coordinate compress values and use a Fenwick tree to sum counts of strictly increasing subsequences ending at smaller values.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> a(n), vals(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        vals[i] = a[i];
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();
    vector<int> bit(m + 1, 0);
    auto add = [&](int i, int v) {
        for (; i <= m; i += i & -i) {
            bit[i] += v;
            if (bit[i] >= mod) bit[i] -= mod;
        }
    };
    auto sum = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) {
            s += bit[i];
            if (s >= mod) s -= mod;
        }
        return s;
    };
    int ans = 0;
    for (int x : a) {
        int idx = (int)(lower_bound(vals.begin(), vals.end(), x) - vals.begin()) + 1;
        int ways = (sum(idx - 1) + 1) % mod;
        add(idx, ways);
        ans += ways;
        if (ans >= mod) ans -= mod;
    }
    cout << ans << "\n";
    return 0;
}
