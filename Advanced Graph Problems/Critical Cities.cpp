// Problem: Critical Cities
// Problem Link: https://cses.fi/problemset/task/1703
// Approach: Lengauer-Tarjan dominator tree rooted at node 1; trace idom chain from n to 1
// TC: O((n + m) log n)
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

    vector<int> dfn(n + 1, 0), rev(n + 1, 0), par(n + 1, 0);
    int timer = 0;

    auto dfs = [&](auto&& self, int u) -> void {
        dfn[u] = ++timer;
        rev[timer] = u;
        for (int v : adj[u]) {
            if (!dfn[v]) {
                self(self, v);
                par[dfn[v]] = dfn[u];
            }
        }
    };
    dfs(dfs, 1);

    vector<int> sdom(timer + 1), idom(timer + 1, 0), dsu(timer + 1), label(timer + 1);
    vector<vector<int>> bucket(timer + 1);
    for (int i = 1; i <= timer; i++) {
        sdom[i] = dsu[i] = label[i] = i;
    }

    auto findDSU = [&](auto&& self, int v) -> int {
        if (dsu[v] == v) return v;
        int r = self(self, dsu[v]);
        if (sdom[label[dsu[v]]] < sdom[label[v]]) {
            label[v] = label[dsu[v]];
        }
        return dsu[v] = r;
    };

    for (int i = timer; i >= 2; i--) {
        int u = rev[i];
        for (int pv : radj[u]) {
            int p = dfn[pv];
            if (!p) continue;
            findDSU(findDSU, p);
            sdom[i] = min(sdom[i], sdom[label[p]]);
        }
        bucket[sdom[i]].push_back(i);
        int pi = par[i];
        dsu[i] = pi;
        for (int v : bucket[pi]) {
            findDSU(findDSU, v);
            int w = label[v];
            idom[v] = (sdom[w] < sdom[v]) ? w : pi;
        }
        bucket[pi].clear();
    }

    for (int i = 2; i <= timer; i++) {
        if (idom[i] != sdom[i]) idom[i] = idom[idom[i]];
    }

    vector<int> crit;
    for (int cur = dfn[n]; cur != 0; cur = idom[cur]) {
        crit.push_back(rev[cur]);
        if (cur == 1) break;
    }
    sort(crit.begin(), crit.end());

    cout << crit.size() << '\n';
    for (size_t i = 0; i < crit.size(); i++) {
        cout << crit[i] << (i + 1 == crit.size() ? '\n' : ' ');
    }
    return 0;
}
