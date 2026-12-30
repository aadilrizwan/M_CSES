// Problem: Dice Probability
// Problem Link: https://cses.fi/problemset/task/1725
// Approach: Dynamic programming over the sum distribution after n throws using long double
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;

    vector<long double> dp(6 * n + 1, 0.0L);
    dp[0] = 1.0L;
    for (int i = 1; i <= n; ++i) {
        vector<long double> ndp(6 * n + 1, 0.0L);
        for (int s = i - 1; s <= 6 * (i - 1); ++s) {
            long double p = dp[s] / 6.0L;
            for (int f = 1; f <= 6; ++f) {
                ndp[s + f] += p;
            }
        }
        dp.swap(ndp);
    }

    long double ans = 0.0L;
    for (int s = a; s <= b; ++s) ans += dp[s];

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}
