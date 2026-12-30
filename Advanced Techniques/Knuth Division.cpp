// Problem: Knuth Division
// Problem Link: https://cses.fi/problemset/task/2088
// Approach: Interval DP with Knuth's optimization: opt[l][r - 1] <= opt[l][r] <= opt[l + 1][r].
// TC: O(n^2)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MAXN = 5000;
static constexpr long long INF = 4e18;
static long long dp[MAXN][MAXN];
static uint16_t opt[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        pref[i + 1] = pref[i] + x;
        dp[i][i] = 0;
        opt[i][i] = (uint16_t)i;
    }

    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int r = l + len - 1;
            int lo = opt[l][r - 1];
            int hi = min((int)opt[l + 1][r], r - 1);
            long long s = pref[r + 1] - pref[l];
            long long best = INF;
            int best_m = lo;
            for (int m = lo; m <= hi; m++) {
                long long val = dp[l][m] + dp[m + 1][r];
                if (val < best) {
                    best = val;
                    best_m = m;
                }
            }
            dp[l][r] = best + s;
            opt[l][r] = (uint16_t)best_m;
        }
    }

    cout << dp[0][n - 1] << '\n';
    return 0;
}
