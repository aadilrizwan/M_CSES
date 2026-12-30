// Problem: Stair Game
// Problem Link: https://cses.fi/problemset/task/1099
// Approach: Staircase Nim is equivalent to standard Nim on the even-numbered stairs (1-indexed)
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
        for (int i = 1; i <= n; ++i) {
            int p;
            cin >> p;
            if ((i & 1) == 0) xr ^= p;
        }
        cout << (xr ? "first\n" : "second\n");
    }
    return 0;
}
