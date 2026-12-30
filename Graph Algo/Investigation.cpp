// Problem: Investigation
// Problem Link: https://cses.fi/problemset/task/1202
// Approach: Dijkstra maintaining minimum distance, number of shortest paths, min edges, and max edges simultaneously.
// TC: O((n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int mod = 1e9+7;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; ll c; cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }
    const ll INF = 4e18;
    vector<ll> dist(n + 1, INF);
    vector<int> ways(n + 1, 0), mn(n + 1, 1e9), mx(n + 1, 0);
    dist[1] = 0; ways[1] = 1; mn[1] = 0; mx[1] = 0;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto &[v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                ways[v] = ways[u];
                mn[v] = mn[u] + 1;
                mx[v] = mx[u] + 1;
                pq.push({dist[v], v});
            } else if (d + w == dist[v]) {
                ways[v] += ways[u];
                if (ways[v] >= mod) ways[v] -= mod;
                mn[v] = min(mn[v], mn[u] + 1);
                mx[v] = max(mx[v], mx[u] + 1);
            }
        }
    }
    cout << dist[n] << " " << ways[n] << " " << mn[n] << " " << mx[n] << "\n";
    return 0;
}
