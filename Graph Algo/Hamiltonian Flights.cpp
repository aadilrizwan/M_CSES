// Problem: Hamiltonian Flights
// Problem Link: https://cses.fi/problemset/task/1690
// Approach: Bitmask DP dp[mask][v] counting paths from 0 to v visiting exactly the cities in mask; skip masks containing n-1 before full.
// TC: O(2^n * n^2)
// SC: O(2^n * n)

#include <bits/stdc++.h>
using namespace std;
const int mod = 1e9+7;

int dp[1 << 20][20];

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> radj(n);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        radj[b - 1].push_back(a - 1);
    }
    dp[1][0] = 1;
    int full = 1 << n;
    for (int mask = 2; mask < full; mask++) {
        if (!(mask & 1)) continue;
        // Do not visit destination n-1 until the very end
        if ((mask & (1 << (n - 1))) && mask != full - 1) continue;
        for (int v = 0; v < n; v++) {
            if (!(mask & (1 << v))) continue;
            int prev = mask ^ (1 << v);
            long long sum = 0;
            for (int u : radj[v]) {
                if (prev & (1 << u)) sum += dp[prev][u];
            }
            dp[mask][v] = (int)(sum % mod);
        }
    }
    cout << dp[full - 1][n - 1] << "\n";
    return 0;
}
