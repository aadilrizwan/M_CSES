// Problem: Grid Paths II
// Problem Link: https://cses.fi/problemset/task/1078
// Approach: Sort traps by coordinates and compute paths reaching each trap first via DP with binomial coefficients modulo 10^9+7.
// TC: O(n + m^2)
// SC: O(n + m)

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

    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> pts(m);
    for (int i = 0; i < m; i++) {
        cin >> pts[i].first >> pts[i].second;
    }
    sort(pts.begin(), pts.end());
    pts.emplace_back(n, n);

    int maxf = 2 * n;
    vector<long long> fact(maxf + 1), invfact(maxf + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxf; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[maxf] = modpow(fact[maxf], MOD - 2);
    for (int i = maxf; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    auto ways = [&](int dy, int dx) -> long long {
        return fact[dy + dx] * invfact[dy] % MOD * invfact[dx] % MOD;
    };

    vector<long long> dp(m + 1, 0);
    for (int i = 0; i <= m; i++) {
        int y = pts[i].first, x = pts[i].second;
        long long w = ways(y - 1, x - 1);
        for (int j = 0; j < i; j++) {
            int py = pts[j].first, px = pts[j].second;
            if (px <= x) {
                w -= dp[j] * ways(y - py, x - px) % MOD;
                if (w < 0) w += MOD;
            }
        }
        dp[i] = w;
    }

    cout << dp[m] << '\n';
    return 0;
}
