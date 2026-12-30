// Problem: School Dance
// Problem Link: https://cses.fi/problemset/task/1696
// Approach: Maximum bipartite matching using Kuhn's augmenting path algorithm.
// TC: O(n * k)
// SC: O(n + m + k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m, k; cin >> n >> m >> k;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < k; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
    }
    vector<int> matchR(m + 1, 0), vis(m + 1, 0);
    int timer = 0;
    function<bool(int)> dfs = [&](int u) {
        for (int v : adj[u]) {
            if (vis[v] == timer) continue;
            vis[v] = timer;
            if (!matchR[v] || dfs(matchR[v])) {
                matchR[v] = u;
                return true;
            }
        }
        return false;
    };
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        timer++;
        if (dfs(i)) ans++;
    }
    cout << ans << "\n";
    for (int v = 1; v <= m; v++) {
        if (matchR[v]) cout << matchR[v] << " " << v << "\n";
    }
    return 0;
}
