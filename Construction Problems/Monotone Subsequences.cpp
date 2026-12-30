// Problem: Monotone Subsequences
// Problem Link: https://cses.fi/problemset/task/2215
// Approach: By Erdos-Szekeres, impossible iff k^2 < n. Otherwise partition 1..n into blocks of size k and reverse each block.
// TC: O(n) per test case
// SC: O(1) extra

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t; cin >> t;
    while (t--) {
        int n, k; cin >> n >> k;
        if (k * k < n) {
            cout << "IMPOSSIBLE\n";
            continue;
        }
        bool first = true;
        for (int l = 1; l <= n; l += k) {
            int r = min(n, l + k - 1);
            for (int x = r; x >= l; x--) {
                if (!first) cout << ' ';
                cout << x;
                first = false;
            }
        }
        cout << "\n";
    }
    return 0;
}
