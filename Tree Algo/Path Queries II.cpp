// Problem: Path Queries II
// Problem Link: https://cses.fi/problemset/task/2134
// Approach: Iterative Heavy-Light Decomposition (HLD) combined with an iterative max segment tree for fast path maximum queries and point updates.
// TC: O((n + q) log^2 n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct MaxSeg {
    int sz = 1;
    vector<int> t;
    void init(int n) {
        sz = 1;
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, 0);
    }
    void setLeaf(int idx, int val) {
        t[sz + idx] = val;
    }
    void build() {
        for (int i = sz - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    }
    void update(int idx, int val) {
        int p = sz + idx;
        t[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) t[p] = max(t[2 * p], t[2 * p + 1]);
    }
    int query(int l, int r) {
        int res = 0;
        for (l += sz, r += sz; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, t[l++]);
            if (!(r & 1)) res = max(res, t[r--]);
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++) cin >> val[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Iterative BFS for parent, depth, and topological order
    vector<int> parent(n + 1, 0), depth(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }

    // Subtree sizes and heavy child
    vector<int> sub(n + 1, 1), heavy(n + 1, 0);
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i], p = parent[u];
        sub[p] += sub[u];
        if (sub[u] > sub[heavy[p]]) heavy[p] = u;
    }

    // Iterative heavy-light decomposition
    vector<int> head(n + 1, 0), pos(n + 1, 0);
    int curPos = 0;
    vector<pair<int, int>> st;
    st.reserve(n);
    st.push_back({1, 1});
    while (!st.empty()) {
        auto [u, h] = st.back();
        st.pop_back();
        for (int x = u; x != 0; x = heavy[x]) {
            head[x] = h;
            pos[x] = curPos++;
            for (int v : adj[x]) {
                if (v == parent[x] || v == heavy[x]) continue;
                st.push_back({v, v});
            }
        }
    }

    MaxSeg seg;
    seg.init(n);
    for (int i = 1; i <= n; i++) seg.setLeaf(pos[i], val[i]);
    seg.build();

    auto queryPath = [&](int a, int b) {
        int res = 0;
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) swap(a, b);
            res = max(res, seg.query(pos[head[a]], pos[a]));
            a = parent[head[a]];
        }
        if (depth[a] > depth[b]) swap(a, b);
        res = max(res, seg.query(pos[a], pos[b]));
        return res;
    };

    bool firstOut = true;
    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int s, x; cin >> s >> x;
            seg.update(pos[s], x);
        } else {
            int a, b; cin >> a >> b;
            if (!firstOut) cout << ' ';
            firstOut = false;
            cout << queryPath(a, b);
        }
    }
    cout << '\n';
    return 0;
}
