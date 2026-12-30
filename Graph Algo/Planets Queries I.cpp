// Problem: Planets Queries I
// Problem Link: https://cses.fi/problemset/task/1750
// Approach: Binary lifting table up[k][u] storing the 2^k-th successor in a functional graph (k <= 10^9 < 2^30).
// TC: O((n + q) log K)
// SC: O(n log K)

#include <bits/stdc++.h>
using namespace std;

const int LOG = 30;
const int MAXN = 200005;
int up[LOG][MAXN];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> up[0][i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    while (q--) {
        int x, k; cin >> x >> k;
        for (int b = 0; b < LOG; b++) {
            if (k & (1 << b)) x = up[b][x];
        }
        cout << x << "\n";
    }
    return 0;
}
