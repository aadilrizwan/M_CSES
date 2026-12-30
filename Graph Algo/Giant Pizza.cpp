// Problem: Giant Pizza
// Problem Link: https://cses.fi/problemset/task/1684
// Approach: 2-SAT solved with Kosaraju's SCC on the implication graph (2m nodes: +x and -x).
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    int V = 2 * m;
    vector<vector<int>> adj(V), radj(V);
    auto idx = [&](char s, int x) {
        return 2 * (x - 1) + (s == '-' ? 1 : 0);
    };
    auto addOr = [&](int a, int b) {
        adj[a ^ 1].push_back(b);
        radj[b].push_back(a ^ 1);
        adj[b ^ 1].push_back(a);
        radj[a].push_back(b ^ 1);
    };
    for (int i = 0; i < n; i++) {
        char s1, s2; int x1, x2;
        cin >> s1 >> x1 >> s2 >> x2;
        addOr(idx(s1, x1), idx(s2, x2));
    }
    vector<int> vis(V, 0), order, comp(V, -1);
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = 1;
        for (int v : adj[u]) if (!vis[v]) dfs1(v);
        order.push_back(u);
    };
    function<void(int, int)> dfs2 = [&](int u, int c) {
        comp[u] = c;
        for (int v : radj[u]) if (comp[v] == -1) dfs2(v, c);
    };
    for (int i = 0; i < V; i++) if (!vis[i]) dfs1(i);
    int c = 0;
    for (int i = V - 1; i >= 0; i--) if (comp[order[i]] == -1) dfs2(order[i], c++);
    string ans(m, '+');
    for (int i = 0; i < m; i++) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        // Later SCC in topological order gets assigned true
        ans[i] = (comp[2 * i] > comp[2 * i + 1]) ? '+' : '-';
    }
    for (int i = 0; i < m; i++) cout << ans[i] << (i + 1 == m ? '\n' : ' ');
    return 0;
}
