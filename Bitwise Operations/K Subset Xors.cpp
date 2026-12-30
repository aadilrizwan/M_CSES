// Problem: K Subset Xors
// Problem Link: https://cses.fi/problemset/task/3192
// Approach: Row-reduced XOR basis; each distinct XOR repeats 2^(n-r) times in bit-index order.
// TC: O(n log V + k log V)
// SC: O(log V)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    int basis[30] = {};
    int r = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int b = 29; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (!basis[b]) {
                basis[b] = x;
                ++r;
                break;
            }
            x ^= basis[b];
        }
    }

    // Reduce basis to RREF so each pivot bit appears only in its own vector.
    for (int b = 29; b >= 0; --b) {
        if (!basis[b]) continue;
        for (int j = b - 1; j >= 0; --j) {
            if (basis[j] && ((basis[b] >> j) & 1)) {
                basis[b] ^= basis[j];
            }
        }
    }

    vector<int> vecs;
    for (int b = 0; b < 30; ++b) {
        if (basis[b]) vecs.push_back(basis[b]);
    }

    int free_bits = n - r;
    if (free_bits >= 20) {
        for (int i = 0; i < k; ++i) {
            if (i) cout << ' ';
            cout << 0;
        }
        cout << '\n';
        return 0;
    }

    long long dup = 1LL << free_bits;
    for (int i = 0; i < k; ++i) {
        long long m = i / dup;
        int val = 0;
        for (int j = 0; j < r; ++j) {
            if ((m >> j) & 1) val ^= vecs[j];
        }
        if (i) cout << ' ';
        cout << val;
    }
    cout << '\n';
    return 0;
}
