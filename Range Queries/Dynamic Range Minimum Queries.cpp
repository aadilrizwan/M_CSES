// Problem: Dynamic Range Minimum Queries
// Problem Link: https://cses.fi/problemset/task/1649
// Approach: Iterative segment tree for point update and range minimum query.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    int sz = 1;
    while (sz < n) sz <<= 1;
    const int INF = 1e9 + 7;
    vector<int> seg(2 * sz, INF);
    for (int i = 0; i < n; i++) cin >> seg[sz + i];
    for (int i = sz - 1; i >= 1; i--) seg[i] = min(seg[2 * i], seg[2 * i + 1]);
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int k, u; cin >> k >> u;
            int p = sz + k - 1;
            seg[p] = u;
            for (p >>= 1; p >= 1; p >>= 1) seg[p] = min(seg[2 * p], seg[2 * p + 1]);
        } else {
            int l, r; cin >> l >> r;
            l += sz - 1; r += sz - 1;
            int ans = INF;
            while (l <= r) {
                if (l & 1) ans = min(ans, seg[l++]);
                if (!(r & 1)) ans = min(ans, seg[r--]);
                l >>= 1; r >>= 1;
            }
            cout << ans << "\n";
        }
    }
    return 0;
}
