// Problem: Reading Books
// Problem Link: https://cses.fi/problemset/task/1631
// Approach: Answer is max(sum of all times, 2 * max single book time) since both readers must read the longest book without overlap.
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    ll sum = 0, mx = 0;
    for (int i = 0; i < n; i++) {
        ll t; cin >> t;
        sum += t;
        mx = max(mx, t);
    }
    cout << max(sum, 2 * mx) << "\n";
    return 0;
}
