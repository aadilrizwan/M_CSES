// Problem: Empty String
// Problem Link: https://cses.fi/problemset/task/1080
// Approach: Interval DP pairing the first character s[l] with a matching s[k], multiplying inner and right ways by the binomial coefficient for interleaving their removal steps.
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    if (n & 1) {
        cout << 0 << '\n';
        return 0;
    }

    int half = n / 2;
    vector<vector<int>> C(half + 1, vector<int>(half + 1, 0));
    for (int i = 0; i <= half; i++) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
            if (C[i][j] >= MOD) C[i][j] -= MOD;
        }
    }

    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));
    for (int i = 0; i <= n; i++) dp[i + 1][i] = 1;

    for (int len = 2; len <= n; len += 2) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            long long ways = 0;
            int total_ops = len / 2;
            for (int k = l + 1; k <= r; k += 2) {
                if (s[k] != s[l]) continue;
                int left_ops = (k - l + 1) / 2;
                long long prod = dp[l + 1][k - 1] * dp[k + 1][r] % MOD;
                ways = (ways + prod * C[total_ops][left_ops]) % MOD;
            }
            dp[l][r] = ways;
        }
    }

    cout << dp[0][n - 1] << '\n';
    return 0;
}
