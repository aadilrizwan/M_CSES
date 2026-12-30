// Problem: Fibonacci Numbers
// Problem Link: https://cses.fi/problemset/task/1722
// Approach: Fast doubling recurrence modulo 1e9+7
// TC: O(log n)
// SC: O(log n)

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;

pair<long long, long long> fib(long long n) {
    if (n == 0) return {0, 1};
    auto [a, b] = fib(n >> 1);
    long long c = a * ((2 * b - a + MOD) % MOD) % MOD;
    long long d = (a * a + b * b) % MOD;
    if (n & 1) return {d, (c + d) % MOD};
    return {c, d};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;
    cout << fib(n).first << '\n';
    return 0;
}
