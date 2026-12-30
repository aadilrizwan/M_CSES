// Problem: Message Route
// Problem Link: https://cses.fi/problemset/task/1667
// Approach: BFS from node 1 to node n tracking parents to reconstruct the shortest path.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> par(n + 1, -1);
    queue<int> q;
    q.push(1);
    par[1] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == n) break;
        for (int v : adj[u]) {
            if (par[v] == -1) {
                par[v] = u;
                q.push(v);
            }
        }
    }
    if (par[n] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> path;
    for (int v = n; v != 0; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    cout << path.size() << "\n";
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i] << (i + 1 == path.size() ? '\n' : ' ');
    }
    return 0;
}
