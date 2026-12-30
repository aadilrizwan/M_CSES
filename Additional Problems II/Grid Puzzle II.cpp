// Problem: Grid Puzzle II
// Problem Link: https://cses.fi/problemset/task/2131
// Approach: Min-cost max-flow on the row-column bipartite graph with negated cell costs and Johnson potentials (initialized directly from the DAG) + Dijkstra.
// TC: O(F * n^2 log n)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev, cap, cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    int need = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        need += a[i];
    }
    for (int j = 0; j < n; j++) cin >> b[j];
    vector<vector<int>> c(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> c[i][j];

    int S = 0, T = 2 * n + 1, V = 2 * n + 2;
    vector<vector<Edge>> adj(V);
    auto add_edge = [&](int u, int v, int cap, int cost) {
        adj[u].push_back({v, (int)adj[v].size(), cap, cost});
        adj[v].push_back({u, (int)adj[u].size() - 1, 0, -cost});
    };

    for (int i = 0; i < n; i++) add_edge(S, 1 + i, a[i], 0);
    for (int j = 0; j < n; j++) add_edge(1 + n + j, T, b[j], 0);
    vector<vector<int>> eid(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            eid[i][j] = (int)adj[1 + i].size();
            add_edge(1 + i, 1 + n + j, 1, -c[i][j]);
        }
    }

    const int INF = 1e9;
    vector<int> pot(V, 0), dist(V), pv(V), pe(V);
    // Initial potentials from DAG S -> row -> col -> T
    int min_col = INF;
    for (int j = 0; j < n; j++) {
        int best = INF;
        for (int i = 0; i < n; i++) best = min(best, -c[i][j]);
        pot[1 + n + j] = (best == INF ? 0 : best);
        min_col = min(min_col, pot[1 + n + j]);
    }
    pot[T] = (min_col == INF ? 0 : min_col);

    int flow = 0, min_cost = 0;
    while (flow < need) {
        fill(dist.begin(), dist.end(), INF);
        dist[S] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, S});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (int i = 0; i < (int)adj[u].size(); i++) {
                const Edge& e = adj[u][i];
                if (e.cap == 0) continue;
                int nd = d + e.cost + pot[u] - pot[e.to];
                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    pv[e.to] = u;
                    pe[e.to] = i;
                    pq.push({nd, e.to});
                }
            }
        }
        if (dist[T] == INF) break;
        for (int v = 0; v < V; v++) {
            if (dist[v] < INF) pot[v] += dist[v];
        }
        int push = need - flow;
        for (int v = T; v != S; v = pv[v]) {
            push = min(push, adj[pv[v]][pe[v]].cap);
        }
        for (int v = T; v != S; v = pv[v]) {
            Edge& e = adj[pv[v]][pe[v]];
            e.cap -= push;
            adj[v][e.rev].cap += push;
        }
        flow += push;
        min_cost += push * (pot[T] - pot[S]);
    }

    if (flow != need) {
        cout << -1 << '\n';
        return 0;
    }
    cout << -min_cost << '\n';
    for (int i = 0; i < n; i++) {
        string row(n, '.');
        for (int j = 0; j < n; j++) {
            if (adj[1 + i][eid[i][j]].cap == 0) row[j] = 'X';
        }
        cout << row << '\n';
    }
    return 0;
}
