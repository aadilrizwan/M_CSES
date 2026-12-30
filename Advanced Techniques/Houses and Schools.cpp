// Problem: Houses and Schools
// Problem Link: https://cses.fi/problemset/task/2087
// Approach: Precompute optimal 1-school cost[l][r] via monotone weighted median, then apply Divide and Conquer DP optimization.
// TC: O(n^2 + k * n * log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static constexpr long long INF = 4e18;
static long long cost[3001][3001];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> prefC(n + 1, 0), prefCI(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long c;
        cin >> c;
        prefC[i] = prefC[i - 1] + c;
        prefCI[i] = prefCI[i - 1] + c * i;
    }

    for (int l = 1; l <= n; l++) {
        int med = l;
        for (int r = l; r <= n; r++) {
            long long total = prefC[r] - prefC[l - 1];
            while (med < r && 2 * (prefC[med] - prefC[l - 1]) < total) {
                med++;
            }
            long long left_c = prefC[med] - prefC[l - 1];
            long long right_c = prefC[r] - prefC[med];
            long long left_ci = prefCI[med] - prefCI[l - 1];
            long long right_ci = prefCI[r] - prefCI[med];
            cost[l][r] = (left_c * med - left_ci) + (right_ci - right_c * med);
        }
    }

    vector<long long> dp(n + 1, INF), ndp(n + 1, INF);
    for (int i = 1; i <= n; i++) dp[i] = cost[1][i];

    auto solve = [&](auto& self, int l, int r, int optl, int optr) -> void {
        if (l > r) return;
        int mid = (l + r) >> 1;
        long long best = INF;
        int opt = optl;
        int hi = min(optr, mid - 1);
        for (int j = optl; j <= hi; j++) {
            long long val = dp[j] + cost[j + 1][mid];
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
