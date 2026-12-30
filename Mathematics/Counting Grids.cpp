// Problem: Counting Grids
// Problem Link: https://cses.fi/problemset/task/2210
// Approach: Burnside's lemma over the 4 rotations of an n x n grid using Fermat's Little Theorem for exponents
// TC: O(log MOD)
// SC: O(1)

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

    long long n;
    cin >> n;
    long long sq = n * n;
    long long e0 = sq;
    long long e180 = (sq + 1) / 2;
    long long e90 = (n % 2 == 0) ? (sq / 4) : ((sq + 3) / 4);

    long long phi = MOD - 1;
    long long sum = modpow(2, e0 % phi);
    sum = (sum + modpow(2, e180 % phi)) % MOD;
    sum = (sum + 2 * modpow(2, e90 % phi)) % MOD;

    long long ans = sum * modpow(4, MOD - 2) % MOD;
    cout << ans << '\n';
    return 0;
}
