// Problem: Raab Game II
// Problem Link: https://cses.fi/problemset/task/3400
// Approach: Fix Player 1's order (n! ways), choose n-a-b ties, and count derangements of m=a+b elements with b excedances via binomial inversion on Eulerian numbers.
// TC: O(N^2 + t * N)
// SC: O(N^2)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int MAXN = 5000;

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

int A[MAXN + 1][MAXN + 1];
long long fact[MAXN + 1], invfact[MAXN + 1];

long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i <= MAXN; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN] = modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    A[0][0] = 1;
    for (int n = 1; n <= MAXN; n++) {
        A[n][0] = 1;
        for (int k = 1; k < n; k++) {
            long long val = 1LL * (k + 1) * A[n - 1][k] + 1LL * (n - k) * A[n - 1][k - 1];
            A[n][k] = val % MOD;
        }
    }

    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        int m = a + b;
        if (m > n) {
            cout << 0 << '\n';
            continue;
        }
        if (m == 0) {
            cout << fact[n] << '\n';
            continue;
        }
        if (a == 0 || b == 0) {
            cout << 0 << '\n';
            continue;
        }

        long long g = 0;
        for (int j = 0; j < m - b; j++) {
            long long term = C(m, j) * A[m - j][b] % MOD;
            if (j & 1) {
                g -= term;
                if (g < 0) g += MOD;
            } else {
                g += term;
                if (g >= MOD) g -= MOD;
            }
        }
        long long ans = fact[n] * C(n, m) % MOD * g % MOD;
        cout << ans << '\n';
    }
    return 0;
}
