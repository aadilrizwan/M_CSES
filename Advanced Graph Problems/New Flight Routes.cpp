// Problem: New Flight Routes
// Problem Link: https://cses.fi/problemset/task/1685
// Approach: Condense SCCs into a DAG, match source-sink reachable pairs via DFS, and link cycles/leftovers
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1), radj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        radj[b].push_back(a);
    }

    // Kosaraju SCC
    vector<char> vis(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    auto dfs1 = [&](auto&& self, int u) -> void {
        vis[u] = 1;
        for (int v : adj[u]) {
            if (!vis[v]) self(self, v);
        }
        order.push_back(u);
    };
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) dfs1(dfs1, i);
    }

    vector<int> comp(n + 1, 0), rep;
    rep.push_back(0);
    int C = 0;
    auto dfs2 = [&](auto&& self, int u, int c) -> void {
        comp[u] = c;
        for (int v : radj[u]) {
            if (!comp[v]) self(self, v, c);
        }
    };
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        if (!comp[u]) {
            C++;
            rep.push_back(u);
            dfs2(dfs2, u, C);
        }
    }

    if (C == 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<vector<int>> dag(C + 1);
    vector<int> indeg(C + 1, 0), outdeg(C + 1, 0);
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            if (comp[u] != comp[v]) {
                dag[comp[u]].push_back(comp[v]);
                outdeg[comp[u]]++;
                indeg[comp[v]]++;
            }
        }
    }

    vector<char> dvis(C + 1, 0), matchedS(C + 1, 0), matchedT(C + 1, 0);
    auto findSink = [&](auto&& self, int u) -> int {
        if (dvis[u]) return 0;
        dvis[u] = 1;
        if (outdeg[u] == 0) return u;
        for (int v : dag[u]) {
            int t = self(self, v);
            if (t) return t;
        }
        return 0;
    };

    vector<int> ms, mt;
    for (int i = 1; i <= C; i++) {
        if (indeg[i] == 0) {
            int t = findSink(findSink, i);
            if (t) {
                matchedS[i] = 1;
                matchedT[t] = 1;
                ms.push_back(i);
                mt.push_back(t);
            }
        }
    }

    vector<int> us, ut;
    for (int i = 1; i <= C; i++) {
        if (indeg[i] == 0 && !matchedS[i]) us.push_back(i);
        if (outdeg[i] == 0 && !matchedT[i]) ut.push_back(i);
    }

    vector<pair<int, int>> added;
    int r = (int)ms.size();
    for (int i = 0; i < r; i++) {
        added.push_back({rep[mt[i]], rep[ms[(i + 1) % r]]});
    }

    int mn = (int)min(us.size(), ut.size());
    for (int i = 0; i < mn; i++) {
        added.push_back({rep[ut[i]], rep[us[i]]});
    }
    for (int i = mn; i < (int)us.size(); i++) {
        added.push_back({rep[mt[0]], rep[us[i]]});
    }
    for (int i = mn; i < (int)ut.size(); i++) {
        added.push_back({rep[ut[i]], rep[ms[0]]});
    }

    cout << added.size() << '\n';
    for (auto [a, b] : added) {
        cout << a << ' ' << b << '\n';
    }
    return 0;
}
