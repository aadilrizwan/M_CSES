// Problem: Triangle Number Sums
// Problem Link: https://cses.fi/problemset/task/3406
// Approach: By Gauss's Eureka theorem answer is <= 3; check 1 via 8n+1 square, 2 via 8n+2 sum of two squares (Pollard's rho)
// TC: O(t * n^{1/4} log n) expected
// SC: O(log n)

#include <bits/stdc++.h>
using namespace std;

using u64 = unsigned long long;
using u128 = unsigned __int128;

u64 modpow(u64 base, u64 exp, u64 mod) {
    u64 res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (u128)res * base % mod;
        base = (u128)base * base % mod;
        exp >>= 1;
    }
    return res;
}

bool is_prime(u64 n) {
    if (n < 2) return false;
    static const u64 small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 p : small) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    for (u64 a : small) {
        if (a >= n) break;
        u64 x = modpow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = (u128)x * x % n;
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

mt19937_64 rng(0x9e3779b97f4a7c15ULL);

u64 pollard_rho(u64 n) {
    if ((n & 1) == 0) return 2;
    while (true) {
        u64 c = uniform_int_distribution<u64>(1, n - 1)(rng);
        auto f = [&](u64 x) { return (u64)(((u128)x * x + c) % n); };
        u64 x = uniform_int_distribution<u64>(0, n - 1)(rng);
        u64 y = x, d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            u64 diff = x > y ? x - y : y - x;
            d = std::gcd(diff, n);
        }
        if (d != n) return d;
    }
}

void factor(u64 n, map<u64, int>& cnt) {
    if (n <= 1) return;
    if (is_prime(n)) {
        ++cnt[n];
        return;
    }
    u64 d = pollard_rho(n);
    factor(d, cnt);
    factor(n / d, cnt);
}

bool is_square(u64 x) {
    u64 r = (u64)sqrtl((long double)x);
    while ((u128)(r + 1) * (r + 1) <= x) ++r;
    while ((u128)r * r > x) --r;
    return (u128)r * r == x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        u64 n;
        cin >> n;
        if (is_square(8 * n + 1)) {
            cout << 1 << '\n';
            continue;
        }
        u64 m = 8 * n + 2;
        map<u64, int> cnt;
        while ((m & 1) == 0) {
            ++cnt[2];
            m >>= 1;
        }
        factor(m, cnt);
        bool two = true;
        for (auto [p, e] : cnt) {
            if (p % 4 == 3 && (e & 1)) {
                two = false;
                break;
            }
        }
        cout << (two ? 2 : 3) << '\n';
    }
    return 0;
}
