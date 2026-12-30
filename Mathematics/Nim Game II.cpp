// Problem: Nim Game II
// Problem Link: https://cses.fi/problemset/task/1098
// Approach: Sprague-Grundy theorem: Grundy value of a heap of size x with moves {1,2,3} is x % 4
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
            xr ^= (x & 3);
        }
        cout << (xr ? "first\n" : "second\n");
    }
    return 0;
}
