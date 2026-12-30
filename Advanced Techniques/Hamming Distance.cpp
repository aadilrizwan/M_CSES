// Problem: Hamming Distance
// Problem Link: https://cses.fi/problemset/task/2136
// Approach: Pack each binary string into a 32-bit unsigned integer and compute pairwise XOR popcounts.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<uint32_t> a(n);
    string s;
    for (int i = 0; i < n; i++) {
        cin >> s;
        uint32_t val = 0;
        for (char c : s) {
            val = (val << 1) | (uint32_t)(c - '0');
        }
        a[i] = val;
    }

    int ans = k;
    for (int i = 0; i < n && ans > 0; i++) {
        uint32_t x = a[i];
        for (int j = i + 1; j < n; j++) {
            int d = __builtin_popcount(x ^ a[j]);
            if (d < ans) {
                ans = d;
                if (ans == 0) break;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
