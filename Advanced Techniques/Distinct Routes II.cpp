// Problem: Distinct Routes II
// Problem Link: https://cses.fi/problemset/task/2130
// Approach: Min-cost max-flow with Dijkstra and Johnson potentials (cap=1, cost=1 per edge), then decompose k edge-disjoint paths.
// TC: O(k * (n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

static constexpr long long INF = 4e18;

struct Edge {
    int to, rev, cap;
    long long cost;
    bool is_orig;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<Edge>> adj(n + 1);
    auto add_edge = [&](int u, int v) {
        adj[u].push_back({v, (int)adj[v].size(), 1, 1, true});
        adj[v].push_back({u, (int)adj[u].size() - 1, 0, -1, false});
    };

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a == b) continue;
        add_edge(a, b);
    }

    int s = 1, t = n;
    vector<long long> pot(n + 1, 0), dist(n + 1);
    vector<int> pv(n + 1), pe(n + 1);

    int flow = 0;
    long long total_cost = 0;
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

        for (int v = t; v != s; v = pv[v]) {
            Edge& e = adj[pv[v]][pe[v]];
            e.cap -= 1;
            adj[v][e.rev].cap += 1;
        }
        flow++;
        total_cost += pot[t];
    }

    if (flow < k) {
        cout << -1 << '\n';
        return 0;
    }

    cout << total_cost << '\n';
    for (int i = 0; i < k; i++) {
        vector<int> path = {s};
        int u = s;
        while (u != t) {
            for (Edge& e : adj[u]) {
                if (e.is_orig && e.cap == 0) {
                    e.cap = 1; // mark edge consumed
                    u = e.to;
                    path.push_back(u);
                    break;
                }
            }
        }
        cout << path.size() << '\n';
        for (size_t j = 0; j < path.size(); j++) {
            cout << path[j] << (j + 1 == path.size() ? '\n' : ' ');
        }
    }

    return 0;
}
