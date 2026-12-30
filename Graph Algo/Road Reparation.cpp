// Problem: Road Reparation
// Problem Link: https://cses.fi/problemset/task/1675
// Approach: Kruskal's MST with DSU; output IMPOSSIBLE if fewer than n-1 edges are added.
// TC: O(m log m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Edge { int u, v; ll w; };

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].u >> edges[i].v >> edges[i].w;
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });
    DSU dsu(n);
    ll cost = 0;
    int used = 0;
    for (auto &e : edges) {
        if (dsu.unite(e.u, e.v)) {
            cost += e.w;
            used++;
        }
    }
    if (used != n - 1) cout << "IMPOSSIBLE\n";
    else cout << cost << "\n";
    return 0;
}
