// Problem: Filled Subgrid Count I
// Problem Link: https://cses.fi/problemset/task/3413
// Approach: DP storing the largest same-letter square ending at each cell with rolling rows.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> ans(k, 0);
    string prev_row, cur_row;
    vector<int> prev_dp(n, 0), cur_dp(n, 0);

    for (int i = 0; i < n; i++) {
        cin >> cur_row;
        for (int j = 0; j < n; j++) {
            char ch = cur_row[j];
            if (i > 0 && j > 0 &&
                prev_row[j] == ch && cur_row[j - 1] == ch && prev_row[j - 1] == ch) {
                cur_dp[j] = 1 + min({prev_dp[j], cur_dp[j - 1], prev_dp[j - 1]});
            } else {
                cur_dp[j] = 1;
            }
            ans[ch - 'A'] += cur_dp[j];
        }
        swap(prev_row, cur_row);
        swap(prev_dp, cur_dp);
    }

    for (int i = 0; i < k; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
