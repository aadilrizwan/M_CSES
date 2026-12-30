// Problem: Permutation Rounds
// Problem Link: https://cses.fi/problemset/task/3398
// Approach: Decompose permutation into cycles and compute LCM of cycle lengths mod 1e9+7 via prime factorization
// TC: O(n log log n)
// SC: O(n)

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

    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];

    vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if (1LL * i * i <= n) {
                for (int j = i * i; j <= n; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }
    }

    vector<char> vis(n + 1, 0);
    vector<int> max_exp(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        if (vis[i]) continue;
        int cur = i, len = 0;
        while (!vis[cur]) {
            vis[cur] = 1;
            cur = p[cur];
            ++len;
        }
        int x = len;
        while (x > 1) {
            int pr = spf[x], cnt = 0;
            while (x % pr == 0) {
                x /= pr;
                ++cnt;
            }
            if (cnt > max_exp[pr]) max_exp[pr] = cnt;
        }
    }

    long long ans = 1;
    for (int i = 2; i <= n; ++i) {
        if (max_exp[i] > 0) {
            ans = ans * modpow(i, max_exp[i]) % MOD;
        }
    }
    cout << ans << '\n';
    return 0;
}
