// Problem: Counting Sequences
// Problem Link: https://cses.fi/problemset/task/2228
// Approach: Inclusion-exclusion counting surjections from [1..n] onto [1..k].
// TC: O(k log n)
// SC: O(k)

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

    int n, k;
    cin >> n >> k;

    vector<long long> fact(k + 1), invfact(k + 1);
    fact[0] = 1;
    for (int i = 1; i <= k; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[k] = modpow(fact[k], MOD - 2);
    for (int i = k; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    long long ans = 0;
    for (int i = 0; i < k; i++) {
        long long c = fact[k] * invfact[i] % MOD * invfact[k - i] % MOD;
        long long term = c * modpow(k - i, n) % MOD;
        if (i & 1) {
            ans -= term;
            if (ans < 0) ans += MOD;
        } else {
            ans += term;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
