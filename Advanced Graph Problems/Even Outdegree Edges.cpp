// Problem: Even Outdegree Edges
// Problem Link: https://cses.fi/problemset/task/2179
// Approach: DFS spanning tree; orient back edges arbitrarily and fix child parity via tree edges
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }

    vector<char> vis(n + 1, 0), used(m, 0), parity(n + 1, 0);
    vector<pair<int, int>> ans(m);

    auto dfs = [&](auto&& self, int u) -> void {
        vis[u] = 1;
        for (auto [v, id] : adj[u]) {
            if (used[id]) continue;
            used[id] = 1;
            if (!vis[v]) {
                self(self, v);
                if (parity[v]) {
                    ans[id] = {v, u};
                    parity[v] ^= 1;
                } else {
                    ans[id] = {u, v};
                    parity[u] ^= 1;
                }
            } else {
                ans[id] = {u, v};
                parity[u] ^= 1;
            }
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            dfs(dfs, i);
            if (parity[i]) {
                cout << "IMPOSSIBLE\n";
                return 0;
            }
        }
    }

    for (auto [a, b] : ans) {
        cout << a << ' ' << b << '\n';
    }
    return 0;
}
