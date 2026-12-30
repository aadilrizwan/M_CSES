// Problem: Bit Substrings
// Problem Link: https://cses.fi/problemset/task/2115
// Approach: Count prefix sums of ones and cross-correlate via double-mod NTT with CRT to get exact counts for all k = 1..n; compute k = 0 directly.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

template <int MOD, int G>
struct NTT {
    static long long mod_pow(long long a, long long e) {
        long long r = 1;
        a %= MOD;
        while (e > 0) {
            if (e & 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    }

    static void ntt(vector<int>& a, bool inv) {
        int n = (int)a.size();
        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;
            for (; j & bit; bit >>= 1) j ^= bit;
            j ^= bit;
            if (i < j) swap(a[i], a[j]);
        }
        for (int len = 2; len <= n; len <<= 1) {
            long long wlen = mod_pow(G, (MOD - 1) / len);
            if (inv) wlen = mod_pow(wlen, MOD - 2);
            for (int i = 0; i < n; i += len) {
                long long w = 1;
                for (int j = 0; j < len / 2; j++) {
                    int u = a[i + j];
                    int v = (int)(a[i + j + len / 2] * w % MOD);
                    a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                    a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                    w = w * wlen % MOD;
                }
            }
        }
        if (inv) {
            long long inv_n = mod_pow(n, MOD - 2);
            for (int& x : a) x = (int)(x * inv_n % MOD);
        }
    }

    static vector<int> multiply(const vector<int>& A, const vector<int>& B) {
        int sz = 1;
        while (sz < (int)(A.size() + B.size() - 1)) sz <<= 1;
        vector<int> fa(sz, 0), fb(sz, 0);
        for (int i = 0; i < (int)A.size(); i++) fa[i] = A[i] % MOD;
        for (int i = 0; i < (int)B.size(); i++) fb[i] = B[i] % MOD;
        ntt(fa, false);
        ntt(fb, false);
        for (int i = 0; i < sz; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
        ntt(fa, true);
        return fa;
    }
};

static constexpr int M1 = 998244353;
static constexpr int M2 = 469762049;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = (int)s.size();
    vector<int> cnt(n + 1, 0);
    int pref = 0;
    cnt[0] = 1;
    for (char c : s) {
        if (c == '1') pref++;
        cnt[pref]++;
    }

    vector<int> rev_cnt(cnt.rbegin(), cnt.rend());
    auto c1 = NTT<M1, 3>::multiply(cnt, rev_cnt);
    auto c2 = NTT<M2, 3>::multiply(cnt, rev_cnt);

    long long inv_m1_mod_m2 = NTT<M2, 3>::mod_pow(M1, M2 - 2);

    long long ans0 = 0;
    for (int i = 0; i <= n; i++) ans0 += 1LL * cnt[i] * (cnt[i] - 1) / 2;
    cout << ans0;

    for (int k = 1; k <= n; k++) {
        // sum_v cnt[v + k] * cnt[v] = coefficient of x^(n + k) in cnt(x) * rev_cnt(x)
        int idx = n + k;
        long long r1 = c1[idx];
        long long r2 = c2[idx];
        long long t = ((r2 - r1) % M2 + M2) % M2 * inv_m1_mod_m2 % M2;
        long long val = r1 + t * M1;
        cout << ' ' << val;
    }
    cout << '\n';
    return 0;
}
