// Problem: Tree Diameter
// Problem Link: https://cses.fi/problemset/task/1131
// Approach: Two BFS passes; first finds a farthest node from node 1, second finds the maximum distance from that node.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

pair<int, int> bfs(int start, const vector<vector<int>>& adj) {
    int n = (int)adj.size() - 1;
    vector<int> dist(n + 1, -1);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    int far = start;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (dist[u] > dist[far]) far = u;
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return {far, dist[far]};
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    auto [u, d1] = bfs(1, adj);
    auto [v, d2] = bfs(u, adj);
    cout << d2 << '\n';
    return 0;
}
