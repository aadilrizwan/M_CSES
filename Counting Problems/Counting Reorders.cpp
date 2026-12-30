// Problem: Counting Reorders
// Problem Link: https://cses.fi/problemset/task/2421
// Approach: Inclusion-exclusion via exponential generating functions: multiply per-character polynomials splitting count c into k runs with weight (-1)^(c-k) * C(c-1, k-1) / k!, then multiply the coefficient of x^s by s!.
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

    string s;
    cin >> s;
    int n = s.size();

    array<int, 26> cnt{};
    for (char ch : s) cnt[ch - 'a']++;

    vector<long long> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    auto C = [&](int a, int b) -> long long {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };

    vector<long long> poly = {1};
    for (int c : cnt) {
        if (c == 0) continue;
        vector<long long> f(c + 1, 0);
        for (int k = 1; k <= c; k++) {
            long long term = C(c - 1, k - 1) * invfact[k] % MOD;
            if ((c - k) & 1) {
                term = term ? (MOD - term) : 0;
            }
            f[k] = term;
        }
        vector<long long> npoly(poly.size() + c, 0);
        for (int i = 0; i < (int)poly.size(); i++) {
            long long pi = poly[i];
            if (!pi) continue;
            for (int k = 1; k <= c; k++) {
                npoly[i + k] = (npoly[i + k] + pi * f[k]) % MOD;
            }
        }
        poly.swap(npoly);
    }

    long long ans = 0;
    for (int k = 0; k < (int)poly.size(); k++) {
        ans = (ans + poly[k] * fact[k]) % MOD;
    }

    cout << ans << '\n';
    return 0;
}
