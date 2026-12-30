// Problem: Counting Tilings
// Problem Link: https://cses.fi/problemset/task/2181
// Approach: Broken-profile bitmask DP filling column by column; DFS generates all valid transitions from column mask to next mask.
// TC: O(m * 2^n * avg_transitions)
// SC: O(2^n)

#include <bits/stdc++.h>
using namespace std;
const int mod = 1e9+7;

int n, m;
vector<int> dp, ndp;

void genNext(int row, int mask, int nextMask, int ways) {
    if (row == n) {
        ndp[nextMask] += ways;
        if (ndp[nextMask] >= mod) ndp[nextMask] -= mod;
        return;
    }
    if (mask & (1 << row)) {
        genNext(row + 1, mask, nextMask, ways);
    } else {
        // Place horizontal domino extending into next column
        genNext(row + 1, mask, nextMask | (1 << row), ways);
        // Place vertical domino covering row and row+1 in current column
        if (row + 1 < n && !(mask & (1 << (row + 1)))) {
            genNext(row + 2, mask, nextMask, ways);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> n >> m;
    int full = 1 << n;
    dp.assign(full, 0);
    ndp.assign(full, 0);
    dp[0] = 1;
    for (int col = 0; col < m; col++) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int mask = 0; mask < full; mask++) {
            if (dp[mask]) genNext(0, mask, 0, dp[mask]);
        }
        dp.swap(ndp);
    }
    cout << dp[0] << "\n";
    return 0;
}
