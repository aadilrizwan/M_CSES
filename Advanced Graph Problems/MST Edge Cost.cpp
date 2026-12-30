// Problem: MST Edge Cost
// Problem Link: https://cses.fi/problemset/task/3409
// Approach: Build MST with Kruskal and query max edge weight on tree path via binary lifting
// TC: O((n + m) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    struct Edge {
        int u, v, w, id;
    };
    vector<Edge> edges(m), orig(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
        orig[i] = edges[i];
    }
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<char> inMST(m, 0);
    vector<vector<pair<int, int>>> adj(n + 1);
    long long mstCost = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            inMST[e.id] = 1;
            mstCost += e.w;
            adj[e.u].push_back({e.v, e.w});
            adj[e.v].push_back({e.u, e.w});
        }
    }

    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<vector<int>> mx(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0);

    vector<int> st = {1};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (auto [v, w] : adj[u]) {
            if (v == up[0][u]) continue;
            up[0][v] = u;
            mx[0][v] = w;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            int p = up[k - 1][i];
            up[k][i] = up[k - 1][p];
            mx[k][i] = max(mx[k - 1][i], mx[k - 1][p]);
        }
    }

    auto maxOnPath = [&](int a, int b) {
        int res = 0;
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                res = max(res, mx[k][a]);
                a = up[k][a];
            }
        }
        if (a == b) return res;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][a] != up[k][b]) {
                res = max({res, mx[k][a], mx[k][b]});
                a = up[k][a];
                b = up[k][b];
            }
        }
        return max({res, mx[0][a], mx[0][b]});
    };

    for (int i = 0; i < m; i++) {
        if (inMST[i]) {
            cout << mstCost << '\n';
        } else {
            cout << mstCost + orig[i].w - maxOnPath(orig[i].u, orig[i].v) << '\n';
        }
    }
    return 0;
}
