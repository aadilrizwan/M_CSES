// Problem: Flight Discount
// Problem Link: https://cses.fi/problemset/task/1195
// Approach: Dijkstra on a 2-layer state graph (node, coupon_used).
// TC: O((n + m) log n)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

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
    vector<array<ll, 2>> dist(n + 1, {INF, INF});
    using State = tuple<ll, int, int>;
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    while (!pq.empty()) {
        auto [d, u, used] = pq.top(); pq.pop();
        if (d != dist[u][used]) continue;
        for (auto &[v, w] : adj[u]) {
            if (d + w < dist[v][used]) {
                dist[v][used] = d + w;
                pq.push({dist[v][used], v, used});
            }
            if (!used && d + w / 2 < dist[v][1]) {
                dist[v][1] = d + w / 2;
                pq.push({dist[v][1], v, 1});
            }
        }
    }
    cout << dist[n][1] << "\n";
    return 0;
}
