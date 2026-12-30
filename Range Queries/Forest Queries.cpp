// Problem: Forest Queries
// Problem Link: https://cses.fi/problemset/task/1652
// Approach: 2D prefix sums for O(1) subrectangle tree count queries.
// TC: O(n^2 + q)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<vector<int>> pref(n + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) {
        string row; cin >> row;
        for (int j = 1; j <= n; j++) {
            pref[i][j] = (row[j - 1] == '*') + pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1];
        }
    }
    while (q--) {
        int y1, x1, y2, x2; cin >> y1 >> x1 >> y2 >> x2;
        cout << pref[y2][x2] - pref[y1 - 1][x2] - pref[y2][x1 - 1] + pref[y1 - 1][x1 - 1] << "\n";
    }
    return 0;
}
