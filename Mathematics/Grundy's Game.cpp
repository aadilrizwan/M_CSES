// Problem: Grundy's Game
// Problem Link: https://cses.fi/problemset/task/2207
// Approach: Precompute Sprague-Grundy values up to LIMIT=2000; all n >= 1223 are winning positions
// TC: O(LIMIT^2 + t)
// SC: O(LIMIT)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int LIMIT = 2000;
    vector<int> g(LIMIT + 1, 0);
    vector<int> seen(LIMIT + 1, 0);
    int timer = 0;

    for (int i = 3; i <= LIMIT; ++i) {
        ++timer;
        for (int j = 1; j < i - j; ++j) {
            int v = g[j] ^ g[i - j];
            if (v <= LIMIT) seen[v] = timer;
        }
        int mex = 0;
        while (seen[mex] == timer) ++mex;
        g[i] = mex;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        if (n > LIMIT || g[n] != 0) cout << "first\n";
        else cout << "second\n";
    }
    return 0;
}
