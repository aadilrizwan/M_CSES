// Problem: Another Game
// Problem Link: https://cses.fi/problemset/task/2208
// Approach: First player wins iff at least one heap has an odd number of coins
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
        bool has_odd = false;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            if (x & 1) has_odd = true;
        }
        cout << (has_odd ? "first\n" : "second\n");
    }
    return 0;
}
