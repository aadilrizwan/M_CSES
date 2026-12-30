// Problem: Collecting Numbers Distribution
// Problem Link: https://cses.fi/problemset/task/3157
// Approach: The number of rounds equals 1 plus the number of descents in the inverse permutation, so the distribution is given by the Eulerian numbers A(n, k-1).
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

    vector<long long> dp(n, 0), ndp(n, 0);
    dp[0] = 1;

    for (int i = 2; i <= n; i++) {
        ndp[0] = 1;
        for (int j = 1; j < i; j++) {
            ndp[j] = ((j + 1) * dp[j] + (i - j) * dp[j - 1]) % MOD;
        }
        dp.swap(ndp);
    }

    for (int k = 0; k < n; k++) {
        cout << dp[k] << '\n';
    }
    return 0;
}
