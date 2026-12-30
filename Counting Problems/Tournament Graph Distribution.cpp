// Problem: Tournament Graph Distribution
// Problem Link: https://cses.fi/problemset/task/3232
// Approach: Since the condensation of a tournament is a transitive tournament, first count strongly connected tournaments by subtracting those with a smaller unique source SCC, then run DP over the number of SCCs.
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> C(n + 1, vector<int>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
            if (C[i][j] >= MOD) C[i][j] -= MOD;
        }
    }

    vector<long long> tot(n + 1);
    for (int i = 0; i <= n; i++) {
        tot[i] = modpow(2, 1LL * i * (i - 1) / 2);
    }

    vector<long long> strong(n + 1, 0);
    for (int m = 1; m <= n; m++) {
        long long s = tot[m];
        for (int j = 1; j < m; j++) {
            s -= 1LL * C[m][j] * strong[j] % MOD * tot[m - j] % MOD;
            if (s < 0) s += MOD;
        }
        strong[m] = s;
    }

    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    dp[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            long long coef = 1LL * C[i][j] * strong[j] % MOD;
            for (int k = 1; k <= i - j + 1; k++) {
                if (dp[i - j][k - 1]) {
                    dp[i][k] = (dp[i][k] + coef * dp[i - j][k - 1]) % MOD;
                }
            }
        }
    }

    for (int k = 1; k <= n; k++) {
        cout << dp[n][k] << '\n';
    }
    return 0;
}
