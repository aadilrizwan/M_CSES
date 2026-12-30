// Problem: Round Trip
// Problem Link: https://cses.fi/problemset/task/1669
// Approach: DFS cycle detection in an undirected graph; backtrack parent pointers to print the cycle.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> par, vis;
int cycStart = -1, cycEnd = -1;

bool dfs(int u, int p) {
    vis[u] = 1;
    par[u] = p;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (vis[v]) {
            cycStart = v;
            cycEnd = u;
            return true;
        }
        if (dfs(v, u)) return true;
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    adj.resize(n + 1);
    par.assign(n + 1, 0);
    vis.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) {
        if (!vis[i] && dfs(i, 0)) {
            vector<int> cyc;
            cyc.push_back(cycStart);
            for (int v = cycEnd; v != cycStart; v = par[v]) cyc.push_back(v);
            cyc.push_back(cycStart);
            cout << cyc.size() << "\n";
            for (size_t j = 0; j < cyc.size(); j++) {
                cout << cyc[j] << (j + 1 == cyc.size() ? '\n' : ' ');
            }
            return 0;
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
