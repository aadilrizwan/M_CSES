// Problem: Path Queries
// Problem Link: https://cses.fi/problemset/task/1138
// Approach: Iterative Euler tour with a Fenwick tree as a difference array: node value update adds delta to [tin, tout], path sum query reads point sum at tin.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<long long> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, long long v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }
    void rangeAdd(int l, int r, long long v) {
        add(l, v);
        if (r + 1 <= n) add(r + 1, -v);
    }
    long long sum(int i) {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<long long> val(n + 1);
    for (int i = 1; i <= n; i++) cin >> val[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Iterative Euler tour
    vector<int> tin(n + 1), tout(n + 1), parent(n + 1, 0), it(n + 1, 0);
    int timer = 0;
    vector<int> st;
    st.reserve(n);
    st.push_back(1);
    tin[1] = ++timer;
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == parent[u]) continue;
            parent[v] = u;
            tin[v] = ++timer;
            st.push_back(v);
        } else {
            tout[u] = timer;
            st.pop_back();
        }
    }

    BIT bit(n);
    for (int i = 1; i <= n; i++) bit.rangeAdd(tin[i], tout[i], val[i]);

    while (q--) {
        int type, s; cin >> type >> s;
        if (type == 1) {
            long long x; cin >> x;
            bit.rangeAdd(tin[s], tout[s], x - val[s]);
            val[s] = x;
        } else {
            cout << bit.sum(tin[s]) << '\n';
        }
    }
    return 0;
}
