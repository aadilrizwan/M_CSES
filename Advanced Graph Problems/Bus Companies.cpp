// Problem: Bus Companies
// Problem Link: https://cses.fi/problemset/task/3158
// Approach: Dijkstra on expanded graph with one virtual node per bus company
// TC: O((n + m + sum_k) log(n + m))
// SC: O(n + m + sum_k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> cost(m + 1);
    for (int i = 1; i <= m; i++) cin >> cost[i];

    vector<vector<pair<int, int>>> adj(n + m + 1);
    for (int j = 1; j <= m; j++) {
        int k;
        cin >> k;
        int vn = n + j;
        for (int i = 0; i < k; i++) {
            int city;
            cin >> city;
            adj[city].push_back({vn, cost[j]});
            adj[vn].push_back({city, 0});
        }
    }

    const long long INF = 4e18;
    vector<long long> dist(n + m + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << dist[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
