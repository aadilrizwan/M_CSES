// Problem: Maximum Subarray Sum II
// Problem Link: https://cses.fi/problemset/task/1644
// Approach: Prefix sums + monotonic deque maintaining minimum prefix sum in sliding window [r-b, r-a].
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, a, b; cin >> n >> a >> b;
    vector<ll> pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        ll x; cin >> x;
        pref[i] = pref[i - 1] + x;
    }
    deque<int> dq;
    ll ans = LLONG_MIN;
    for (int r = a; r <= n; r++) {
        int addIdx = r - a;
        while (!dq.empty() && pref[dq.back()] >= pref[addIdx]) dq.pop_back();
        dq.push_back(addIdx);
        while (!dq.empty() && dq.front() < r - b) dq.pop_front();
        ans = max(ans, pref[r] - pref[dq.front()]);
    }
    cout << ans << "\n";
    return 0;
}
