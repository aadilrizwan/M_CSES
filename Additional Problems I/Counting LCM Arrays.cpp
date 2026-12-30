// Problem: Counting LCM Arrays
// Problem Link: https://cses.fi/problemset/task/3169
// Approach: Factorize k into prime powers; each prime factor p^e is independent and requires an array of exponents in [0, e] with no two adjacent elements both < e, counted via 2x2 matrix exponentiation.
// TC: O(sqrt(K) + t * (pi(sqrt(K)) + omega(K) * log n))
// SC: O(sqrt(K))

#include <bits/stdc++.h>
using namespace std;

static constexpr long long MOD = 1'000'000'007;

struct Mat {
    long long a[2][2]{};
};

static Mat mul(const Mat& x, const Mat& y) {
    Mat r;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            r.a[i][j] = (x.a[i][0] * y.a[0][j] + x.a[i][1] * y.a[1][j]) % MOD;
        }
    }
    return r;
}

static long long solve_prime(long long n, int e) {
    Mat base;
    base.a[0][0] = 0; base.a[0][1] = e;
    base.a[1][0] = 1; base.a[1][1] = 1;

    Mat res;
    res.a[0][0] = res.a[1][1] = 1;
    long long p = n - 1;
    while (p > 0) {
        if (p & 1) res = mul(res, base);
        base = mul(base, base);
        p >>= 1;
    }

    long long v0 = (res.a[0][0] * e + res.a[0][1] * 1) % MOD;
    long long v1 = (res.a[1][0] * e + res.a[1][1] * 1) % MOD;
    return (v0 + v1) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    static constexpr int LIMIT = 31623;
    vector<bool> is_comp(LIMIT + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIMIT; i++) {
        if (!is_comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIMIT) {
                for (int j = i * i; j <= LIMIT; j += i) is_comp[j] = true;
            }
        }
    }

    int t;
    cin >> t;
    while (t--) {
        long long n, k;
        cin >> n >> k;
        long long ans = 1;
        long long rem = k;
        for (int pr : primes) {
            if (1LL * pr * pr > rem) break;
            if (rem % pr == 0) {
                int e = 0;
                while (rem % pr == 0) {
                    rem /= pr;
                    e++;
                }
                ans = ans * solve_prime(n, e) % MOD;
            }
        }
        if (rem > 1) {
            ans = ans * solve_prime(n, 1) % MOD;
        }
        cout << ans << '\n';
    }
    return 0;
}
