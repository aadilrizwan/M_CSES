// Problem: Xor Pyramid Diagonal
// Problem Link: https://cses.fi/problemset/task/3194
// Approach: Row r leftmost value equals XOR of a[i] over all submasks i of r via SOS DP.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int m = 1;
    while (m < n) m <<= 1;

    vector<int> dp(m, 0);
    for (int i = 0; i < n; ++i) cin >> dp[i];

    for (int b = 1; b < m; b <<= 1) {
        for (int mask = 0; mask < m; ++mask) {
            if (mask & b) dp[mask] ^= dp[mask ^ b];
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << dp[i];
    }
    cout << '\n';
    return 0;
}
