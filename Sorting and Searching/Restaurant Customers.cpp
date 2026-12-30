// Problem: Restaurant Customers
// Problem Link: https://cses.fi/problemset/task/1619
// Approach: Sweep line over arrival (+1) and departure (-1) events sorted by time.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<pair<int, int>> events;
    events.reserve(2 * n);
    for (int i = 0; i < n; i++) {
        int a, b; cin >> a >> b;
        events.push_back({a, 1});
        events.push_back({b, -1});
    }
    sort(events.begin(), events.end());
    int cur = 0, ans = 0;
    for (auto &[t, d] : events) {
        cur += d;
        ans = max(ans, cur);
    }
    cout << ans << "\n";
    return 0;
}
