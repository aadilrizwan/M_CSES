// Problem: Functional Graph Distribution
// Problem Link: https://cses.fi/problemset/task/2415
// Approach: A functional graph with k components has m cycle nodes forming k directed cycles (unsigned Stirling numbers of the first kind) and a rooted forest on n nodes with those m roots (m * n^(n-m-1) by generalized Cayley's formula).
// TC: O(n^2)
// SC: O(n)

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

    vector<long long> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    auto C = [&](int a, int b) -> long long {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };

    vector<long long> pow_n(n + 1, 1);
    for (int i = 1; i <= n; i++) pow_n[i] = pow_n[i - 1] * n % MOD;

    // Rolling unsigned Stirling numbers of the first kind |s(m, k)|
    vector<long long> s(n + 1, 0), ans(n + 1, 0);
    s[0] = 1;

    for (int m = 1; m <= n; m++) {
        for (int k = m; k >= 1; k--) {
            s[k] = (s[k - 1] + (m - 1) * s[k]) % MOD;
        }
        s[0] = 0;

        long long forest = (m == n) ? 1 : (1LL * m * pow_n[n - m - 1] % MOD);
        long long w = C(n, m) * forest % MOD;
        for (int k = 1; k <= m; k++) {
            ans[k] = (ans[k] + w * s[k]) % MOD;
        }
    }

    for (int k = 1; k <= n; k++) {
        cout << ans[k] << '\n';
    }
    return 0;
}
