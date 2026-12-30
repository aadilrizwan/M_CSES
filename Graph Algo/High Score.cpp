// Problem: High Score
// Problem Link: https://cses.fi/problemset/task/1673
// Approach: Bellman-Ford on negated edge weights; a positive cycle yields -1 iff some relaxed vertex on the n-th pass is reachable from 1 and can reach n.
// TC: O(n * m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Edge { int u, v; ll w; };

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<Edge> edges(m);
    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; ll c; cin >> a >> b >> c;
        edges[i] = {a, b, -c};
        adj[a].push_back(b);
        radj[b].push_back(a);
    }
    auto reach = [&](int src, const vector<vector<int>> &g) {
        vector<bool> vis(n + 1, false);
        queue<int> q;
        vis[src] = true; q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : g[u]) if (!vis[v]) { vis[v] = true; q.push(v); }
        }
        return vis;
    };
    auto r1 = reach(1, adj);
    auto rn = reach(n, radj);
    const ll INF = 4e18;
    vector<ll> dist(n + 1, INF);
    dist[1] = 0;
    for (int i = 0; i < n; i++) {
        bool changed = false;
        for (auto &e : edges) {
            if (dist[e.u] == INF) continue;
            if (dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                changed = true;
                if (i == n - 1 && r1[e.v] && rn[e.v]) {
                    cout << -1 << "\n";
                    return 0;
                }
            }
        }
        if (!changed) break;
    }
    cout << -dist[n] << "\n";
    return 0;
}
