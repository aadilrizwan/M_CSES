// Problem: Permutation Inversions
// Problem Link: https://cses.fi/problemset/task/2229
// Approach: DP over permutation length using a sliding window sum to add 0..i-1 inversions when inserting element i.
// TC: O(n * k)
// SC: O(k)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> dp(k + 1, 0), ndp(k + 1, 0);
    dp[0] = 1;

    for (int i = 2; i <= n; i++) {
        long long win = 0;
        for (int j = 0; j <= k; j++) {
            win += dp[j];
            if (j >= i) win -= dp[j - i];
            if (win >= MOD) win -= MOD;
            if (win < 0) win += MOD;
            ndp[j] = win;
        }
        dp.swap(ndp);
    }

    cout << dp[k] << '\n';
    return 0;
}
