// Problem: Necessary Cities
// Problem Link: https://cses.fi/problemset/task/2077
// Approach: Iterative Tarjan's articulation point algorithm using discovery times (tin) and low-link values (low).
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> tin(n + 1, 0), low(n + 1, 0), parent(n + 1, -1), children(n + 1, 0);
    vector<char> is_cut(n + 1, 0);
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
                int v = adj[u][f.idx++];
                if (v == parent[u]) continue;
                if (tin[v]) {
                    low[u] = min(low[u], tin[v]);
                } else {
                    parent[v] = u;
                    children[u]++;
                    tin[v] = low[v] = ++timer;
                    st.push_back({v, 0});
                }
            } else {
                st.pop_back();
                if (!st.empty()) {
                    int p = st.back().u;
                    low[p] = min(low[p], low[u]);
                    if (parent[p] != -1 && low[u] >= tin[p]) {
                        is_cut[p] = 1;
                    }
                } else if (children[u] >= 2) {
                    is_cut[u] = 1;
                }
            }
        }
    }

    vector<int> res;
    for (int i = 1; i <= n; i++) {
        if (is_cut[i]) res.push_back(i);
    }

    cout << res.size() << '\n';
    for (size_t i = 0; i < res.size(); i++) {
        cout << res[i] << (i + 1 == res.size() ? '\n' : ' ');
    }
    if (res.empty()) cout << '\n';
    return 0;
}
