// Problem: Coding Company
// Problem Link: https://cses.fi/problemset/task/1665
// Approach: Sort coders by skill and apply open-close interval DP tracking the number of open teams and accumulated penalty sum up to x.
// TC: O(n^2 * x)
// SC: O(n * x)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> t(n);
    for (int i = 0; i < n; i++) cin >> t[i];
    sort(t.begin(), t.end());

    vector<vector<int>> dp(n + 1, vector<int>(x + 1, 0));
    vector<vector<int>> ndp(n + 1, vector<int>(x + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < n; i++) {
        int diff = (i > 0 ? t[i] - t[i - 1] : 0);
        for (int j = 0; j <= i + 1; j++) fill(ndp[j].begin(), ndp[j].end(), 0);
        for (int j = 0; j <= i; j++) {
            int add = j * diff;
            if (add > x) continue;
            for (int p = 0; p + add <= x; p++) {
                int ways = dp[j][p];
                if (!ways) continue;
                int np = p + add;
                // Solo team or join existing open team without closing
                long long keep = (long long)ways * (j + 1);
                ndp[j][np] = (int)((ndp[j][np] + keep) % MOD);
                // Open a new team
                ndp[j + 1][np] += ways;
                if (ndp[j + 1][np] >= MOD) ndp[j + 1][np] -= MOD;
                // Close an existing open team
                if (j > 0) {
                    long long close = (long long)ways * j;
                    ndp[j - 1][np] = (int)((ndp[j - 1][np] + close) % MOD);
                }
            }
        }
        dp.swap(ndp);
    }

    int ans = 0;
    for (int p = 0; p <= x; p++) {
        ans += dp[0][p];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
    return 0;
}
