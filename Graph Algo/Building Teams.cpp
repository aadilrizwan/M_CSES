// Problem: Building Teams
// Problem Link: https://cses.fi/problemset/task/1668
// Approach: Check bipartiteness using BFS 2-coloring across all connected components.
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
    vector<int> col(n + 1, 0);
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (col[i]) continue;
        col[i] = 1;
        q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (!col[v]) {
                    col[v] = 3 - col[u];
                    q.push(v);
                } else if (col[v] == col[u]) {
                    cout << "IMPOSSIBLE\n";
                    return 0;
                }
            }
        }
    }
    for (int i = 1; i <= n; i++) cout << col[i] << (i == n ? '\n' : ' ');
    return 0;
}
