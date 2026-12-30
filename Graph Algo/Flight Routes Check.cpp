// Problem: Flight Routes Check
// Problem Link: https://cses.fi/problemset/task/1682
// Approach: Check if node 1 can reach all nodes in G and in reversed graph G^R; any unvisited node gives a counterexample pair.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

vector<bool> bfs(int n, const vector<vector<int>> &g) {
    vector<bool> vis(n + 1, false);
    queue<int> q;
    vis[1] = true; q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (!vis[v]) { vis[v] = true; q.push(v); }
    }
    return vis;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);
    }
    auto v1 = bfs(n, adj);
    for (int i = 1; i <= n; i++) {
        if (!v1[i]) {
            cout << "NO\n1 " << i << "\n";
            return 0;
        }
    }
    auto v2 = bfs(n, radj);
    for (int i = 1; i <= n; i++) {
        if (!v2[i]) {
            cout << "NO\n" << i << " 1\n";
            return 0;
        }
    }
    cout << "YES\n";
    return 0;
}
