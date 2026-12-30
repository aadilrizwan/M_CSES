// Problem: Next Prime
// Problem Link: https://cses.fi/problemset/task/3396
// Approach: Deterministic Miller-Rabin primality test for 64-bit integers starting from n + 1
// TC: O(t * g * log^3 n) where g is the prime gap after n
// SC: O(1)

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        u64 n;
        cin >> n;
        if (n < 2) {
            cout << 2 << '\n';
            continue;
        }
        u64 cand = n + 1;
        if ((cand & 1) == 0) ++cand;
        while (!is_prime(cand)) cand += 2;
        cout << cand << '\n';
    }
    return 0;
}
