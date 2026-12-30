// Problem: Palindrome Queries
// Problem Link: https://cses.fi/problemset/task/2420
// Approach: Double polynomial rolling hash maintained in forward and reverse Fenwick trees
// TC: O((n + m) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const long long MOD1 = 1e9 + 7;
const long long MOD2 = 1e9 + 9;

struct BIT {
    int n;
    long long mod;
    vector<long long> bit;
    BIT(int n, long long mod) : n(n), mod(mod), bit(n + 1, 0) {}
    void add(int idx, long long delta) {
        delta %= mod;
        if (delta < 0) delta += mod;
        for (++idx; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
            if (bit[idx] >= mod) bit[idx] -= mod;
        }
    }
    long long sum(int idx) const {
        long long res = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
            if (res >= mod) res -= mod;
        }
        return res;
    }
    long long range(int l, int r) const {
        long long res = sum(r) - (l ? sum(l - 1) : 0);
        if (res < 0) res += mod;
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string s;
    cin >> n >> m >> s;

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    long long B1 = uniform_int_distribution<long long>(131, MOD1 - 1)(rng);
    long long B2 = uniform_int_distribution<long long>(137, MOD2 - 1)(rng);

    vector<long long> p1(n + 1, 1), p2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        p1[i] = p1[i - 1] * B1 % MOD1;
        p2[i] = p2[i - 1] * B2 % MOD2;
    }

    BIT fwd1(n, MOD1), rev1(n, MOD1);
    BIT fwd2(n, MOD2), rev2(n, MOD2);

    auto set_char = [&](int i, char old_c, char new_c) {
        long long diff = (long long)(new_c - old_c);
        fwd1.add(i, diff * p1[i] % MOD1);
        rev1.add(i, diff * p1[n - 1 - i] % MOD1);
        fwd2.add(i, diff * p2[i] % MOD2);
        rev2.add(i, diff * p2[n - 1 - i] % MOD2);
    };

    for (int i = 0; i < n; ++i) {
        long long v = s[i] - 'a' + 1;
        fwd1.add(i, v * p1[i] % MOD1);
        rev1.add(i, v * p1[n - 1 - i] % MOD1);
        fwd2.add(i, v * p2[i] % MOD2);
        rev2.add(i, v * p2[n - 1 - i] % MOD2);
    }

    while (m--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            char x;
            cin >> k >> x;
            --k;
            set_char(k, s[k], x);
            s[k] = x;
        } else {
            int l, r;
            cin >> l >> r;
            --l; --r;
            long long f1 = fwd1.range(l, r) * p1[n - 1 - r] % MOD1;
            long long r1 = rev1.range(l, r) * p1[l] % MOD1;
            long long f2 = fwd2.range(l, r) * p2[n - 1 - r] % MOD2;
            long long r2 = rev2.range(l, r) * p2[l] % MOD2;
            cout << (f1 == r1 && f2 == r2 ? "YES\n" : "NO\n");
        }
    }
    return 0;
}
