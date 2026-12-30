// Problem: And Subset Count
// Problem Link: https://cses.fi/problemset/task/3141
// Approach: SOS DP over supermasks to count supersets, then inverse SOS DP (Mobius inversion).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int B = 0;
    while ((1 << B) <= n) ++B;
    int M = 1 << B;

    vector<int> sup(M, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        ++sup[x];
    }

    for (int b = 0; b < B; ++b) {
        int bit = 1 << b;
        for (int mask = 0; mask < M; ++mask) {
            if (!(mask & bit)) {
                sup[mask] += sup[mask | bit];
            }
        }
    }

    vector<int> pow2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }

    vector<int> f(M, 0);
    for (int mask = 0; mask < M; ++mask) {
        f[mask] = (pow2[sup[mask]] - 1 + MOD) % MOD;
    }

    for (int b = 0; b < B; ++b) {
        int bit = 1 << b;
        for (int mask = 0; mask < M; ++mask) {
            if (!(mask & bit)) {
                f[mask] -= f[mask | bit];
                if (f[mask] < 0) f[mask] += MOD;
            }
        }
    }

    for (int k = 0; k <= n; ++k) {
        if (k) cout << ' ';
        cout << f[k];
    }
    cout << '\n';
    return 0;
}
