// Problem: Forbidden Cities
// Problem Link: https://cses.fi/problemset/task/1705
// Approach: Tarjan DFS tree low-link values with binary lifting to test if c separates a and b
// TC: O((n + m + q) log n)
// SC: O(n log n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> tin(n + 1, 0), tout(n + 1, 0), low(n + 1, 0), depth(n + 1, 0);
    int timer = 0;

    auto dfs = [&](auto&& self, int u, int p) -> void {
        tin[u] = low[u] = ++timer;
        up[0][u] = p;
        for (int v : adj[u]) {
            if (v == p) continue;
            if (!tin[v]) {
                depth[v] = depth[u] + 1;
                self(self, v, u);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], tin[v]);
            }
        }
        tout[u] = timer;
    };
    dfs(dfs, 1, 0);

    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    auto isAnc = [&](int x, int y) {
        return tin[x] <= tin[y] && tout[y] <= tout[x];
    };

    auto childTowards = [&](int c, int x) {
        int diff = depth[x] - depth[c] - 1;
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) x = up[k][x];
        }
        return x;
    };

    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (a == c || b == c) {
            cout << "NO\n";
            continue;
        }
        if (a == b) {
            cout << "YES\n";
            continue;
        }
        bool inA = isAnc(c, a);
        bool inB = isAnc(c, b);
        if (!inA && !inB) {
            cout << "YES\n";
        } else if (inA && inB) {
            int ca = childTowards(c, a);
            int cb = childTowards(c, b);
            if (ca == cb || (low[ca] < tin[c] && low[cb] < tin[c])) {
                cout << "YES\n";
            } else {
                cout << "NO\n";
            }
        } else {
            int ch = inA ? childTowards(c, a) : childTowards(c, b);
            cout << (low[ch] < tin[c] ? "YES\n" : "NO\n");
        }
    }
    return 0;
}
