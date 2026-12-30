// Problem: Range Update Queries
// Problem Link: https://cses.fi/problemset/task/1651
// Approach: Fenwick tree over the difference array: range add [a,b] becomes two point updates; point query is a prefix sum.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<ll> bit(n + 2, 0);
    auto add = [&](int i, ll d) { for (; i <= n; i += i & -i) bit[i] += d; };
    auto sum = [&](int i) { ll s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    ll prev = 0;
    for (int i = 1; i <= n; i++) {
        ll x; cin >> x;
        add(i, x - prev);
        prev = x;
    }
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int a, b; ll u; cin >> a >> b >> u;
            add(a, u);
            if (b + 1 <= n) add(b + 1, -u);
        } else {
            int k; cin >> k;
            cout << sum(k) << "\n";
        }
    }
    return 0;
}
