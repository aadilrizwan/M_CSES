// Problem: Static Range Minimum Queries
// Problem Link: https://cses.fi/problemset/task/1647
// Approach: Sparse table for O(1) idempotent range minimum queries.
// TC: O(n log n + q)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> st(LOG, vector<int>(n));
    for (int i = 0; i < n; i++) cin >> st[0][i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 0; i + (1 << k) <= n; i++) {
            st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
        }
    }
    vector<int> lg(n + 1, 0);
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;
    while (q--) {
        int a, b; cin >> a >> b;
        a--; b--;
        int k = lg[b - a + 1];
        cout << min(st[k][a], st[k][b - (1 << k) + 1]) << "\n";
    }
    return 0;
}
