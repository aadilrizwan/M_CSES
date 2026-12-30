// Problem: Maximum Xor Subset
// Problem Link: https://cses.fi/problemset/task/3191
// Approach: Build a linear XOR basis over GF(2) and greedily maximize from MSB to LSB.
// TC: O(n log V)
// SC: O(log V)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int basis[30] = {};
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int b = 29; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                break;
            }
            x ^= basis[b];
        }
    }

    int ans = 0;
    for (int b = 29; b >= 0; --b) {
        ans = max(ans, ans ^ basis[b]);
    }

    cout << ans << '\n';
    return 0;
}
