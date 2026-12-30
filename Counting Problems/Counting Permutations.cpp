// Problem: Counting Permutations
// Problem Link: https://cses.fi/problemset/task/1075
// Approach: Insert numbers 1..n one by one, tracking the count of adjacent consecutive pairs and whether i and i-1 are adjacent.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // dp[c][b]: ways for 1..i with c bad adjacent pairs, b=1 iff (i-1, i) are adjacent
    vector<array<long long, 2>> dp(n + 2, {0, 0}), ndp(n + 2, {0, 0});
    dp[0][0] = 1;

    for (int i = 2; i <= n; i++) {
        for (int c = 0; c <= i; c++) ndp[c][0] = ndp[c][1] = 0;
        for (int c = 0; c <= i - 2; c++) {
            long long v0 = dp[c][0];
            if (v0) {
                ndp[c + 1][1] = (ndp[c + 1][1] + 2 * v0) % MOD;
                if (c > 0) {
                    ndp[c - 1][0] = (ndp[c - 1][0] + c * v0) % MOD;
                }
                int other = i - 2 - c;
                if (other > 0) {
                    ndp[c][0] = (ndp[c][0] + other * v0) % MOD;
                }
            }
            long long v1 = dp[c][1];
            if (v1) {
                ndp[c][1] = (ndp[c][1] + v1) % MOD;
                ndp[c + 1][1] = (ndp[c + 1][1] + v1) % MOD;
                if (c > 1) {
                    ndp[c - 1][0] = (ndp[c - 1][0] + (c - 1) * v1) % MOD;
                }
                int other = i - 1 - c;
                if (other > 0) {
                    ndp[c][0] = (ndp[c][0] + other * v1) % MOD;
                }
            }
        }
        dp.swap(ndp);
    }

    cout << dp[0][0] << '\n';
    return 0;
}
