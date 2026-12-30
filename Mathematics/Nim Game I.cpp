// Problem: Nim Game I
// Problem Link: https://cses.fi/problemset/task/1730
// Approach: Classical Nim theorem: first player wins iff XOR of all heap sizes is nonzero
// TC: O(sum(n))
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int xr = 0;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            xr ^= x;
        }
        cout << (xr ? "first\n" : "second\n");
    }
    return 0;
}
