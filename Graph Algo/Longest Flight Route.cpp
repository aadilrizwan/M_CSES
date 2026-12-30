// Problem: Longest Flight Route
// Problem Link: https://cses.fi/problemset/task/1680
// Approach: Topological sort on DAG followed by DP tracking max cities visited from node 1 and parent pointers.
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
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
    }
    queue<int> q;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push(i);
    vector<int> dp(n + 1, -1), par(n + 1, 0);
    dp[1] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dp[u] != -1 && dp[u] + 1 > dp[v]) {
                dp[v] = dp[u] + 1;
                par[v] = u;
            }
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if (dp[n] == -1) {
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
