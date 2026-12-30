// Problem: Moving Robots
// Problem Link: https://cses.fi/problemset/task/1726
// Approach: Simulate each robot independently with DP and sum empty-square probabilities via linearity of expectation
// TC: O(64^2 * k)
// SC: O(64)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};

    long double empty[8][8];
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) empty[r][c] = 1.0L;
    }

    for (int sr = 0; sr < 8; ++sr) {
        for (int sc = 0; sc < 8; ++sc) {
            long double dp[8][8]{};
            dp[sr][sc] = 1.0L;
            for (int step = 0; step < k; ++step) {
                long double ndp[8][8]{};
                for (int r = 0; r < 8; ++r) {
                    for (int c = 0; c < 8; ++c) {
                        if (dp[r][c] == 0.0L) continue;
                        int dirs = 0;
                        for (int d = 0; d < 4; ++d) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) ++dirs;
                        }
                        long double p = dp[r][c] / dirs;
                        for (int d = 0; d < 4; ++d) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                                ndp[nr][nc] += p;
                            }
                        }
                    }
                }
                memcpy(dp, ndp, sizeof(dp));
            }
            for (int r = 0; r < 8; ++r) {
                for (int c = 0; c < 8; ++c) {
                    empty[r][c] *= (1.0L - dp[r][c]);
                }
            }
        }
    }

    long double ans = 0.0L;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) ans += empty[r][c];
    }

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}
