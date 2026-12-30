// Problem: Tree Distances I
// Problem Link: https://cses.fi/problemset/task/1132
// Approach: Find both endpoints (a, b) of a diameter via BFS; for every node u, max distance is max(dist(a, u), dist(b, u)).
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int bfs(int start, const vector<vector<int>>& adj, vector<int>& dist) {
    dist.assign(adj.size(), -1);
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
    return far;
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
    vector<int> distA, distB;
    int a = bfs(1, adj, distA);
    int b = bfs(a, adj, distA);
    bfs(b, adj, distB);
    for (int i = 1; i <= n; i++) {
        cout << max(distA[i], distB[i]) << (i == n ? '\n' : ' ');
    }
    return 0;
}
