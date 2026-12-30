// Problem: Movie Festival Queries
// Problem Link: https://cses.fi/problemset/task/1664
// Approach: Precompute minimum ending time of a movie starting at >= t, then build a binary lifting table to jump greedily within [a, b].
// TC: O((T + q) log T) where T = 10^6
// SC: O(T log T)

#include <bits/stdc++.h>
using namespace std;

const int MAXT = 1000000;
const int LOG = 20;
const int INF = MAXT + 1;

int up[LOG][MAXT + 2];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    for (int t = 0; t <= MAXT + 1; t++) up[0][t] = INF;
    for (int i = 0; i < n; i++) {
        int a, b; cin >> a >> b;
        if (b < up[0][a]) up[0][a] = b;
    }
    for (int t = MAXT; t >= 1; t--) {
        if (up[0][t + 1] < up[0][t]) up[0][t] = up[0][t + 1];
    }
    for (int k = 1; k < LOG; k++) {
        up[k][INF] = INF;
        for (int t = 1; t <= MAXT; t++) {
            up[k][t] = up[k - 1][up[k - 1][t]];
        }
    }
    while (q--) {
        int a, b; cin >> a >> b;
        int ans = 0, cur = a;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][cur] <= b) {
                cur = up[k][cur];
                ans += 1 << k;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
