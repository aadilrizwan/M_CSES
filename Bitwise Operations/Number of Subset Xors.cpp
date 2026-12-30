// Problem: Number of Subset Xors
// Problem Link: https://cses.fi/problemset/task/3211
// Approach: Compute rank r of the linear XOR basis over GF(2); answer is 2^r.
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
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int b = 29; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                ++rank;
                break;
            }
            x ^= basis[b];
        }
    }

    cout << (1LL << rank) << '\n';
    return 0;
}
