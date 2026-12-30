// Problem: Elevator Rides
// Problem Link: https://cses.fi/problemset/task/1653
// Approach: Bitmask DP storing (min rides used, weight used in the current ride) for each subset of people.
// TC: O(n * 2^n)
// SC: O(2^n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; ll x; cin >> n >> x;
    vector<ll> w(n);
    for (int i = 0; i < n; i++) cin >> w[i];
    int full = 1 << n;
    vector<pair<int, ll>> dp(full, {n + 1, 0});
    dp[0] = {1, 0};
    for (int mask = 0; mask < full; mask++) {
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) continue;
            auto [rides, cur] = dp[mask];
            pair<int, ll> nxt;
            if (cur + w[i] <= x) nxt = {rides, cur + w[i]};
            else nxt = {rides + 1, w[i]};
            dp[mask | (1 << i)] = min(dp[mask | (1 << i)], nxt);
        }
    }
    cout << dp[full - 1].first << "\n";
    return 0;
}
