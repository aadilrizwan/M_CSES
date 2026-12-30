// Problem: Array Division
// Problem Link: https://cses.fi/problemset/task/1085
// Approach: Binary search on the maximum allowed subarray sum; greedily pack elements left-to-right to check feasibility.
// TC: O(n log(sum))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, k; cin >> n >> k;
    vector<ll> x(n);
    ll lo = 0, hi = 0;
    for (int i = 0; i < n; i++) {
        cin >> x[i];
        lo = max(lo, x[i]);
        hi += x[i];
    }
    auto ok = [&](ll cap) {
        int parts = 1;
        ll cur = 0;
        for (ll v : x) {
            if (cur + v > cap) {
                parts++;
                cur = v;
                if (parts > k) return false;
            } else {
                cur += v;
            }
        }
        return true;
    };
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << "\n";
    return 0;
}
