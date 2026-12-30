// Problem: Visiting Cities
// Problem Link: https://cses.fi/problemset/task/1203
// Approach: Build shortest-path DAG via forward/reverse Dijkstra; find dominators via bypass intervals on one shortest path
// TC: O((n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    struct Edge {
        int u, v, w;
    };
    vector<Edge> edges(m);
    vector<vector<pair<int, int>>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        adj[edges[i].u].push_back({edges[i].v, edges[i].w});
        radj[edges[i].v].push_back({edges[i].u, edges[i].w});
    }

    const long long INF = 4e18;
    auto dijkstra = [&](int src, const vector<vector<pair<int, int>>>& g) {
        vector<long long> dist(n + 1, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (auto [v, w] : g[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    };

    auto d1 = dijkstra(1, adj);
    auto dn = dijkstra(n, radj);
    long long shortest = d1[n];

    vector<vector<int>> dag(n + 1), rdag(n + 1);
    vector<pair<int, int>> spEdges;
    for (const auto& e : edges) {
        if (d1[e.u] + e.w + dn[e.v] == shortest) {
            dag[e.u].push_back(e.v);
            rdag[e.v].push_back(e.u);
            spEdges.push_back({e.u, e.v});
        }
    }

    vector<int> nodes;
    for (int i = 1; i <= n; i++) {
        if (d1[i] + dn[i] == shortest) nodes.push_back(i);
    }
    sort(nodes.begin(), nodes.end(), [&](int a, int b) {
        return d1[a] < d1[b];
    });

    vector<int> path = {1};
    while (path.back() != n) {
        path.push_back(dag[path.back()][0]);
    }
    int k = (int)path.size();
    vector<int> pos(n + 1, -1);
    for (int i = 0; i < k; i++) pos[path[i]] = i;

    const int PINF = 1e9;
    vector<int> firstReach(n + 1, PINF), lastReach(n + 1, -1);
    for (int i = 0; i < k; i++) {
        firstReach[path[i]] = i;
        lastReach[path[i]] = i;
    }

    for (int u : nodes) {
        if (pos[u] != -1) continue;
        for (int p : rdag[u]) {
            firstReach[u] = min(firstReach[u], firstReach[p]);
        }
    }
    for (int i = (int)nodes.size() - 1; i >= 0; i--) {
        int u = nodes[i];
        if (pos[u] != -1) continue;
        for (int v : dag[u]) {
            lastReach[u] = max(lastReach[u], lastReach[v]);
        }
    }

    vector<int> diff(k + 1, 0);
    for (auto [u, v] : spEdges) {
        if (pos[u] != -1 && pos[v] == pos[u] + 1) continue;
        int l = firstReach[u];
        int r = lastReach[v];
        if (l + 1 < r) {
            diff[l + 1]++;
            diff[r]--;
        }
    }

    vector<int> ans;
    int active = 0;
    for (int i = 0; i < k; i++) {
        active += diff[i];
        if (active == 0) ans.push_back(path[i]);
    }
    sort(ans.begin(), ans.end());

    cout << ans.size() << '\n';
    for (size_t i = 0; i < ans.size(); i++) {
        cout << ans[i] << (i + 1 == ans.size() ? '\n' : ' ');
    }
    return 0;
}
