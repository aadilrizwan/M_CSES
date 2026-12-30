// Problem: Parcel Delivery
// Problem Link: https://cses.fi/problemset/task/2121
// Approach: Min-cost max-flow using successive shortest paths with Dijkstra and Johnson potentials.
// TC: O(k * (n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

static constexpr long long INF = 4e18;

struct Edge {
    int to, rev;
    long long cap, cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long k;
    cin >> n >> m >> k;

    vector<vector<Edge>> adj(n + 1);
    auto add_edge = [&](int u, int v, long long cap, long long cost) {
        adj[u].push_back({v, (int)adj[v].size(), cap, cost});
        adj[v].push_back({u, (int)adj[u].size() - 1, 0, -cost});
    };

    for (int i = 0; i < m; i++) {
        int a, b;
        long long r, c;
        cin >> a >> b >> r >> c;
        add_edge(a, b, r, c);
    }

    int s = 1, t = n;
    vector<long long> pot(n + 1, 0), dist(n + 1);
    vector<int> pv(n + 1), pe(n + 1);

    long long flow = 0, total_cost = 0;
    while (flow < k) {
        fill(dist.begin(), dist.end(), INF);
        dist[s] = 0;
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.push({0, s});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (int i = 0; i < (int)adj[u].size(); i++) {
                const Edge& e = adj[u][i];
                if (e.cap <= 0) continue;
                long long nd = d + e.cost + pot[u] - pot[e.to];
                if (nd < dist[e.to]) {
                    dist[e.to] = nd;
                    pv[e.to] = u;
                    pe[e.to] = i;
                    pq.push({nd, e.to});
                }
            }
        }

        if (dist[t] == INF) break;
        for (int i = 1; i <= n; i++) {
            if (dist[i] < INF) pot[i] += dist[i];
        }

        long long add = k - flow;
        for (int v = t; v != s; v = pv[v]) {
            add = min(add, adj[pv[v]][pe[v]].cap);
        }
        for (int v = t; v != s; v = pv[v]) {
            Edge& e = adj[pv[v]][pe[v]];
            e.cap -= add;
            adj[v][e.rev].cap += add;
        }
        flow += add;
        total_cost += add * pot[t];
    }

    if (flow < k) cout << -1 << '\n';
    else cout << total_cost << '\n';
    return 0;
}
