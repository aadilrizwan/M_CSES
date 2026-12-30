// Problem: Removal Game
// Problem Link: https://cses.fi/problemset/task/1097
// Approach: Interval DP where dp[l][r] is max(first - second) score difference on subarray [l..r].
// TC: O(n^2)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<ll> x(n);
    ll total = 0;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
        total += x[i];
    }
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = x[i];
    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            dp[l][r] = max(x[l] - dp[l + 1][r], x[r] - dp[l][r - 1]);
        }
    }
    // first + second = total and first - second = dp[0][n-1]
    cout << (total + dp[0][n - 1]) / 2 << "\n";
    return 0;
}
