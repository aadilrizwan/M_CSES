// Problem: Projects
// Problem Link: https://cses.fi/problemset/task/1140
// Approach: Weighted interval scheduling DP; sort by end day and binary search for the last non-overlapping project.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Proj {
    int a, b;
    ll p;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<Proj> v(n);
    for (int i = 0; i < n; i++) cin >> v[i].a >> v[i].b >> v[i].p;
    sort(v.begin(), v.end(), [](const Proj &x, const Proj &y) {
        return x.b < y.b;
    });
    vector<int> ends(n);
    for (int i = 0; i < n; i++) ends[i] = v[i].b;
    vector<ll> dp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        // First project with end >= start; j is count of projects ending strictly before start
        int j = (int)(lower_bound(ends.begin(), ends.begin() + (i - 1), v[i - 1].a) - ends.begin());
        dp[i] = max(dp[i - 1], dp[j] + v[i - 1].p);
    }
    cout << dp[n] << "\n";
    return 0;
}
