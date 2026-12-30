// Problem: Company Queries I
// Problem Link: https://cses.fi/problemset/task/1687
// Approach: Binary lifting table up[k][x] storing the 2^k-th ancestor of employee x.
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    for (int i = 2; i <= n; i++) cin >> up[0][i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    while (q--) {
        int x, k; cin >> x >> k;
        for (int j = 0; j < LOG && x; j++) {
            if (k & (1 << j)) x = up[j][x];
        }
        cout << (x ? x : -1) << '\n';
    }
    return 0;
}
