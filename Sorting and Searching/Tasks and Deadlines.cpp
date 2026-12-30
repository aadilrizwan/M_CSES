// Problem: Tasks and Deadlines
// Problem Link: https://cses.fi/problemset/task/1630
// Approach: Greedy (Shortest Processing Time first); sum(d_i) is constant, so sorting by duration minimizes sum of finish times.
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
    vector<ll> a(n);
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll d; cin >> a[i] >> d;
        ans += d;
    }
    sort(a.begin(), a.end());
    ll t = 0;
    for (ll dur : a) {
        t += dur;
        ans -= t;
    }
    cout << ans << "\n";
    return 0;
}
