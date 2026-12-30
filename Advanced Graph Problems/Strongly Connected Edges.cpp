// Problem: Strongly Connected Edges
// Problem Link: https://cses.fi/problemset/task/2177
// Approach: Bridge-finding DFS (Robbins' theorem); orient tree edges down and back edges up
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

    vector<int> tin(n + 1, 0), low(n + 1, 0);
    vector<char> used(m, 0);
    vector<pair<int, int>> ans(m);
    int timer = 0, visited = 0;
    bool ok = true;

    auto dfs = [&](auto&& self, int u, int pe) -> void {
        tin[u] = low[u] = ++timer;
        visited++;
        for (auto [v, id] : adj[u]) {
            if (id == pe) continue;
            if (!used[id]) {
                used[id] = 1;
                ans[id] = {u, v};
            }
            if (!tin[v]) {
                self(self, v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) ok = false;
            } else {
                low[u] = min(low[u], tin[v]);
            }
        }
    };

    dfs(dfs, 1, -1);
    if (!ok || visited != n) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    for (auto [a, b] : ans) {
        cout << a << ' ' << b << '\n';
    }
    return 0;
}
