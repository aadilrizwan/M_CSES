// Problem: Mex Grid Queries
// Problem Link: https://cses.fi/problemset/task/1157
// Approach: The mex grid equals the nim-sum table, so the 1-indexed cell (y, x) has value (y - 1) ^ (x - 1).
// TC: O(1)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long y, x;
    cin >> y >> x;
    cout << ((y - 1) ^ (x - 1)) << '\n';
    return 0;
}
