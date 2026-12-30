// Problem: Distinct Values Splits
// Problem Link: https://cses.fi/problemset/task/3190
// Approach: Sliding window maintains the leftmost valid start l for each ending index r with all distinct values; DP sums dp[l-1..r-1] via prefix sums modulo 10^9+7.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    vector<int> last(vals.size(), 0);
    vector<int> pref(n + 1, 0);
    pref[0] = 1;

    int l = 1;
    int dp = 0;
    for (int r = 1; r <= n; r++) {
        int id = (int)(lower_bound(vals.begin(), vals.end(), a[r - 1]) - vals.begin());
        l = max(l, last[id] + 1);
        last[id] = r;

        dp = pref[r - 1];
        if (l >= 2) {
            dp -= pref[l - 2];
            if (dp < 0) dp += MOD;
        }
        pref[r] = pref[r - 1] + dp;
        if (pref[r] >= MOD) pref[r] -= MOD;
    }

    cout << dp << '\n';
    return 0;
}
