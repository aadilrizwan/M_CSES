// Problem: Coin Collector
// Problem Link: https://cses.fi/problemset/task/1686
// Approach: Compress SCCs via Kosaraju into a condensation DAG, then run DP for the maximum coin path.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<ll> k(n + 1);
    for (int i = 1; i <= n; i++) cin >> k[i];
    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);
    }
    vector<int> vis(n + 1, 0), order, comp(n + 1, 0);
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (int v : adj[u]) if (!vis[v]) dfs1(v);
        order.push_back(u);
    };
    function<void(int, int)> dfs2 = [&](int u, int c) {
        comp[u] = c;
        for (int v : radj[u]) if (!comp[v]) dfs2(v, c);
    };
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs1(i);
    int C = 0;
    for (int i = n - 1; i >= 0; i--) if (!comp[order[i]]) dfs2(order[i], ++C);
    vector<ll> coinSum(C + 1, 0);
    for (int i = 1; i <= n; i++) coinSum[comp[i]] += k[i];
    vector<vector<int>> dag(C + 1);
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            if (comp[u] != comp[v]) dag[comp[u]].push_back(comp[v]);
        }
    }
    // Kosaraju numbers SCCs in topological order (comp[u] < comp[v] for edge u->v)
    vector<ll> dp(C + 1, 0);
    ll ans = 0;
    for (int c = C; c >= 1; c--) {
        ll best = 0;
        for (int nc : dag[c]) best = max(best, dp[nc]);
        dp[c] = coinSum[c] + best;
        ans = max(ans, dp[c]);
    }
    cout << ans << "\n";
    return 0;
}
