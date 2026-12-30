// Problem: Counting Bishops
// Problem Link: https://cses.fi/problemset/task/2176
// Approach: Split the board into independent black and white diagonal sets, sort diagonals by length so they nest, run DP on each color, and convolve the results.
// TC: O(n^2)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

vector<long long> solve_color(const vector<int>& lens, int max_k) {
    int m = lens.size();
    int lim = min(max_k, m);
    vector<long long> dp(lim + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < m; i++) {
        int L = lens[i];
        int top = min(lim, i + 1);
        for (int j = top; j >= 1; j--) {
            if (L - (j - 1) > 0) {
                dp[j] = (dp[j] + dp[j - 1] * (L - (j - 1))) % MOD;
            }
        }
    }
    return dp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    if (k > 2 * n - 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> black, white;
    for (int d = 0; d <= 2 * (n - 1); d++) {
        int len = (d < n) ? (d + 1) : (2 * n - 1 - d);
        if (d % 2 == 0) black.push_back(len);
        else white.push_back(len);
    }
    sort(black.begin(), black.end());
    sort(white.begin(), white.end());

    auto db = solve_color(black, k);
    auto dw = solve_color(white, k);

    long long ans = 0;
    for (int b = 0; b <= k; b++) {
        int w = k - b;
        if (b < (int)db.size() && w < (int)dw.size()) {
            ans = (ans + db[b] * dw[w]) % MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
