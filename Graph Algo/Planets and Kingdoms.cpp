// Problem: Planets and Kingdoms
// Problem Link: https://cses.fi/problemset/task/1683
// Approach: Kosaraju's algorithm for Strongly Connected Components (two DFS passes on G and G^R).
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, radj;
vector<int> vis, comp, order;

void dfs1(int u) {
    vis[u] = 1;
    for (int v : adj[u]) if (!vis[v]) dfs1(v);
    order.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : radj[u]) if (!comp[v]) dfs2(v, c);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    adj.resize(n + 1); radj.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);
    }
    vis.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs1(i);
    comp.assign(n + 1, 0);
    int k = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        if (!comp[u]) dfs2(u, ++k);
    }
    cout << k << "\n";
    for (int i = 1; i <= n; i++) cout << comp[i] << (i == n ? '\n' : ' ');
    return 0;
}
