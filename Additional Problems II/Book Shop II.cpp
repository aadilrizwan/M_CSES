// Problem: Book Shop II
// Problem Link: https://cses.fi/problemset/task/1159
// Approach: Bounded knapsack using monotonic queue optimization per residue class modulo item price h_i.
// TC: O(n * x)
// SC: O(x)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> h(n), s(n), k(n);
    for (int i = 0; i < n; i++) cin >> h[i];
    for (int i = 0; i < n; i++) cin >> s[i];
    for (int i = 0; i < n; i++) cin >> k[i];

    vector<int> dp(x + 1, 0), ndp(x + 1, 0);
    for (int i = 0; i < n; i++) {
        int w = h[i], val = s[i], cnt = k[i];
        ndp = dp;
        for (int rem = 0; rem < w; rem++) {
            deque<pair<int, int>> dq; // (q, dp[rem + q*w] - q*val)
            for (int q = 0; rem + q * w <= x; q++) {
                int cost = rem + q * w;
                int cur = dp[cost] - q * val;
                while (!dq.empty() && dq.back().second <= cur) dq.pop_back();
                dq.push_back({q, cur});
                while (!dq.empty() && q - dq.front().first > cnt) dq.pop_front();
                ndp[cost] = dq.front().second + q * val;
            }
        }
        dp.swap(ndp);
    }

    cout << dp[x] << '\n';
    return 0;
}
