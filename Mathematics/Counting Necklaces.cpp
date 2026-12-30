// Problem: Counting Necklaces
// Problem Link: https://cses.fi/problemset/task/2209
// Approach: Burnside's lemma: (1/n) * sum_{d|n} phi(n/d) * m^d mod 1e9+7
// TC: O(sqrt(n) + d(n) * log n)
// SC: O(omega(n))

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;

long long modpow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    cin >> n >> m;

    vector<long long> primes;
    long long tmp = n;
    for (long long d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            primes.push_back(d);
            while (tmp % d == 0) tmp /= d;
        }
    }
    if (tmp > 1) primes.push_back(tmp);

    auto phi = [&](long long x) {
        long long res = x;
        for (long long p : primes) {
            if (x % p == 0) {
                res -= res / p;
                while (x % p == 0) x /= p;
            }
        }
        return res;
    };

    long long sum = 0;
    for (long long d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum = (sum + phi(n / d) % MOD * modpow(m, d)) % MOD;
            if (d * d != n) {
                long long d2 = n / d;
                sum = (sum + phi(n / d2) % MOD * modpow(m, d2)) % MOD;
            }
        }
    }

    long long ans = sum * modpow(n, MOD - 2) % MOD;
    cout << ans << '\n';
    return 0;
}
