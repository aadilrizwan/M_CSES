// Problem: Two Sets II
// Problem Link: https://cses.fi/problemset/task/1093
// Approach: 0/1 knapsack counting subsets summing to n(n+1)/4 using elements 1..n-1 (fixes n in the other set to avoid double-counting).
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    int total = n * (n + 1) / 2;
    if (total % 2 != 0) {
        cout << 0 << "\n";
        return 0;
    }
    int target = total / 2;
    vector<int> dp(target + 1, 0);
    dp[0] = 1;
    // Exclude n so each partition is counted once (the set not containing n)
    for (int i = 1; i < n; i++) {
        for (int s = target; s >= i; s--) {
            dp[s] = (dp[s] + dp[s - i]) % mod;
        }
    }
    cout << dp[target] << "\n";
    return 0;
}
