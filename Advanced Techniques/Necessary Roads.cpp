// Problem: Necessary Roads
// Problem Link: https://cses.fi/problemset/task/2076
// Approach: Iterative Tarjan's bridge-finding algorithm tracking discovery times (tin) and low-link values (low).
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
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        edges[i] = {a, b};
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }

    vector<int> tin(n + 1, 0), low(n + 1, 0), pe(n + 1, -1);
    vector<pair<int, int>> bridges;
    int timer = 0;

    struct Frame { int u, idx; };
    vector<Frame> st;
    st.reserve(n);

    for (int s = 1; s <= n; s++) {
        if (tin[s]) continue;
        tin[s] = low[s] = ++timer;
        st.push_back({s, 0});
        while (!st.empty()) {
            Frame& f = st.back();
            int u = f.u;
            if (f.idx < (int)adj[u].size()) {
                auto [v, ei] = adj[u][f.idx++];
                if (ei == pe[u]) continue;
                if (tin[v]) {
                    low[u] = min(low[u], tin[v]);
                } else {
                    pe[v] = ei;
                    tin[v] = low[v] = ++timer;
                    st.push_back({v, 0});
                }
            } else {
                st.pop_back();
                if (!st.empty()) {
                    int p = st.back().u;
                    low[p] = min(low[p], low[u]);
                    if (low[u] > tin[p]) {
                        bridges.push_back({min(p, u), max(p, u)});
                    }
                }
            }
        }
    }

    cout << bridges.size() << '\n';
    for (auto [a, b] : bridges) {
        cout << a << ' ' << b << '\n';
    }
    return 0;
}
