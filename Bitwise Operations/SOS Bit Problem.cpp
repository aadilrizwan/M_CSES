// Problem: SOS Bit Problem
// Problem Link: https://cses.fi/problemset/task/1654
// Approach: SOS DP over submasks and supermasks; non-zero AND count is n - sub[ALL ^ x].
// TC: O(n + V log V)
// SC: O(V)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    const int B = 20;
    const int M = 1 << B;
    const int ALL = M - 1;

    vector<int> a(n), sub(M, 0), sup(M, 0);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        ++sub[a[i]];
        ++sup[a[i]];
    }

    for (int b = 0; b < B; ++b) {
        int bit = 1 << b;
        for (int mask = 0; mask < M; ++mask) {
            if (mask & bit) {
                sub[mask] += sub[mask ^ bit];
            } else {
                sup[mask] += sup[mask | bit];
            }
        }
    }

    for (int x : a) {
        cout << sub[x] << ' ' << sup[x] << ' ' << (n - sub[ALL ^ x]) << '\n';
    }
    return 0;
}
