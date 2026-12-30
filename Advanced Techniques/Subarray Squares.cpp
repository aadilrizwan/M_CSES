// Problem: Subarray Squares
// Problem Link: https://cses.fi/problemset/task/2086
// Approach: Divide and Conquer DP optimization exploiting monotonicity of the optimal split point.
// TC: O(k * n * log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr long long INF = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }

    vector<long long> dp(n + 1, INF), ndp(n + 1, INF);
    for (int i = 1; i <= n; i++) dp[i] = pref[i] * pref[i];

    auto solve = [&](auto& self, int l, int r, int optl, int optr) -> void {
        if (l > r) return;
        int mid = (l + r) >> 1;
        long long best = INF;
        int opt = optl;
        int hi = min(optr, mid - 1);
        for (int j = optl; j <= hi; j++) {
            long long diff = pref[mid] - pref[j];
            long long val = dp[j] + diff * diff;
            if (val < best) {
                best = val;
                opt = j;
            }
        }
        ndp[mid] = best;
        self(self, l, mid - 1, optl, opt);
        self(self, mid + 1, r, opt, optr);
    };

    for (int g = 2; g <= k; g++) {
        fill(ndp.begin(), ndp.end(), INF);
        solve(solve, g, n, g - 1, n - 1);
        swap(dp, ndp);
    }

    cout << dp[n] << '\n';
    return 0;
}
