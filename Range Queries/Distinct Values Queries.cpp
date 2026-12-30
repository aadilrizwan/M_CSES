// Problem: Distinct Values Queries
// Problem Link: https://cses.fi/problemset/task/1734
// Approach: Offline right-endpoint sweep with coordinate-compressed last-occurrence tracking and a Fenwick tree.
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
        return sum(r) - sum(l - 1);
    }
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
    for (int i = 1; i <= n; i++) {
        x[i] = (int)(lower_bound(vals.begin(), vals.end(), x[i]) - vals.begin());
    }

    vector<vector<pair<int, int>>> qs(n + 1);
    for (int i = 0; i < q; i++) {
        int a, b; cin >> a >> b;
        qs[b].push_back({a, i});
    }

    BIT bit(n);
    vector<int> last(vals.size(), 0), ans(q);
    for (int i = 1; i <= n; i++) {
        if (last[x[i]]) bit.add(last[x[i]], -1);
        last[x[i]] = i;
        bit.add(i, 1);
        for (auto [a, id] : qs[i]) {
            ans[id] = bit.rangeSum(a, i);
        }
    }
    for (int i = 0; i < q; i++) cout << ans[i] << '\n';
    return 0;
}
