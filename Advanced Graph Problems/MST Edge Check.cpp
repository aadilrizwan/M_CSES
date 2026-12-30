// Problem: MST Edge Check
// Problem Link: https://cses.fi/problemset/task/3407
// Approach: Process Kruskal edges in equal-weight batches; check distinct components before merging
// TC: O(m log m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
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
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
    }
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    vector<char> ok(m, 0);
    for (int i = 0; i < m; ) {
        int j = i;
        while (j < m && edges[j].w == edges[i].w) j++;
        for (int k = i; k < j; k++) {
            if (dsu.find(edges[k].u) != dsu.find(edges[k].v)) {
                ok[edges[k].id] = 1;
            }
        }
        for (int k = i; k < j; k++) {
            dsu.unite(edges[k].u, edges[k].v);
        }
        i = j;
    }

    for (int i = 0; i < m; i++) {
        cout << (ok[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
