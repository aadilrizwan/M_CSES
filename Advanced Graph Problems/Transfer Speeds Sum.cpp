// Problem: Transfer Speeds Sum
// Problem Link: https://cses.fi/problemset/task/3111
// Approach: Sort edges descending by weight and merge components using DSU
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    long long unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return 0;
        if (sz[a] < sz[b]) swap(a, b);
        long long pairs = 1LL * sz[a] * sz[b];
        p[b] = a;
        sz[a] += sz[b];
        return pairs;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    struct Edge {
        int u, v, w;
    };
    vector<Edge> edges(n - 1);
    for (int i = 0; i < n - 1; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w > b.w;
    });

    DSU dsu(n);
    long long ans = 0;
    for (const auto& e : edges) {
        ans += dsu.unite(e.u, e.v) * e.w;
    }
    cout << ans << '\n';
    return 0;
}
