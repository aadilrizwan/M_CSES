// Problem: Game Routes
// Problem Link: https://cses.fi/problemset/task/1681
// Approach: Kahn's topological sort + DP counting directed paths from 1 to n modulo 1e9+7.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
const int mod = 1e9+7;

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
    vector<int> dp(n + 1, 0);
    dp[1] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            dp[v] += dp[u];
            if (dp[v] >= mod) dp[v] -= mod;
            if (--indeg[v] == 0) q.push(v);
        }
    }
    cout << dp[n] << "\n";
    return 0;
}
