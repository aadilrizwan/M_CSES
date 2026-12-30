// Problem: Dynamic Range Sum Queries
// Problem Link: https://cses.fi/problemset/task/1648
// Approach: Fenwick tree (BIT) supporting point updates and prefix sums.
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
    vector<ll> a(n + 1), bit(n + 1, 0);
    auto add = [&](int i, ll d) { for (; i <= n; i += i & -i) bit[i] += d; };
    auto sum = [&](int i) { ll s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; };
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        add(i, a[i]);
    }
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int k; ll u; cin >> k >> u;
            add(k, u - a[k]);
            a[k] = u;
        } else {
            int a1, b1; cin >> a1 >> b1;
            cout << sum(b1) - sum(a1 - 1) << "\n";
        }
    }
    return 0;
}
