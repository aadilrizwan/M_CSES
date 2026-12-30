// Problem: Distinct Colors
// Problem Link: https://cses.fi/problemset/task/1139
// Approach: Iterative Euler tour converting each subtree to [tin, tout], then offline distinct-values sweep using a Fenwick tree and last-occurrence array.
// TC: O(n log n)
// SC: O(n)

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
    int n; cin >> n;
    vector<int> color(n + 1), vals(n);
    for (int i = 1; i <= n; i++) {
        cin >> color[i];
        vals[i - 1] = color[i];
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int i = 1; i <= n; i++) {
        color[i] = (int)(lower_bound(vals.begin(), vals.end(), color[i]) - vals.begin());
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Iterative Euler tour
    vector<int> tin(n + 1), tout(n + 1), parent(n + 1, 0), it(n + 1, 0), flat(n + 1);
    int timer = 0;
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    tin[1] = ++timer;
    flat[timer] = color[1];
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == parent[u]) continue;
            parent[v] = u;
            tin[v] = ++timer;
            flat[timer] = color[v];
            st.push_back(v);
        } else {
            tout[u] = timer;
            st.pop_back();
        }
    }

    vector<vector<pair<int, int>>> qs(n + 1);
    for (int u = 1; u <= n; u++) {
        qs[tout[u]].push_back({tin[u], u});
    }

    BIT bit(n);
    vector<int> last(vals.size(), 0), ans(n + 1, 0);
    for (int r = 1; r <= n; r++) {
        int c = flat[r];
        if (last[c]) bit.add(last[c], -1);
        last[c] = r;
        bit.add(r, 1);
        for (auto [l, u] : qs[r]) {
            ans[u] = bit.rangeSum(l, r);
        }
    }

    for (int i = 1; i <= n; i++) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}
