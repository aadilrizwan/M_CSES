// Problem: Range Interval Queries
// Problem Link: https://cses.fi/problemset/task/3163
// Approach: Offline sweep over array index with coordinate-compressed Fenwick tree counting values in [c, d].
// TC: O((n + q) log n)
// SC: O(n + q)

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }
    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }
    int rangeSum(int l, int r) {
        return l > r ? 0 : sum(r) - sum(l - 1);
    }
};

struct Event {
    int l, r, id, sgn;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> x(n + 1), vals(n);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        vals[i - 1] = x[i];
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = (int)vals.size();

    vector<vector<Event>> events(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b, c, d; cin >> a >> b >> c >> d;
        int l = (int)(lower_bound(vals.begin(), vals.end(), c) - vals.begin()) + 1;
        int r = (int)(upper_bound(vals.begin(), vals.end(), d) - vals.begin());
        if (l <= r) {
            events[b].push_back({l, r, i, 1});
            if (a > 1) events[a - 1].push_back({l, r, i, -1});
        }
    }

    BIT bit(m);
    vector<int> ans(q, 0);
    for (int i = 1; i <= n; i++) {
        int id = (int)(lower_bound(vals.begin(), vals.end(), x[i]) - vals.begin()) + 1;
        bit.add(id, 1);
        for (const auto& ev : events[i]) {
            ans[ev.id] += ev.sgn * bit.rangeSum(ev.l, ev.r);
        }
    }
    for (int i = 0; i < q; i++) cout << ans[i] << '\n';
    return 0;
}
