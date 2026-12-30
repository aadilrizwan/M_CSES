// Problem: Creating Offices
// Problem Link: https://cses.fi/problemset/task/1752
// Approach: Greedy selection in descending depth order using centroid decomposition for distance queries
// TC: O(n log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, d;
    cin >> n >> d;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Compute depths for greedy order
    vector<int> depth(n + 1, 0), order;
    order.reserve(n);
    vector<pair<int, int>> st = {{1, 0}};
    while (!st.empty()) {
        auto [u, p] = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            st.push_back({v, u});
        }
    }
    reverse(order.begin(), order.end()); // descending depth (deepest first)

    // Centroid decomposition storing (centroid, distance) ancestors per node
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> cDist(LOG, vector<int>(n + 1, 0));
    vector<int> cPar(n + 1, 0), cLvl(n + 1, 0), sub(n + 1, 0);
    vector<char> removed(n + 1, 0);
    vector<int> compNodes, par(n + 1, 0);

    auto getCentroid = [&](int entry) {
        compNodes.clear();
        par[entry] = 0;
        compNodes.push_back(entry);
        for (size_t i = 0; i < compNodes.size(); i++) {
            int u = compNodes[i];
            sub[u] = 1;
            for (int v : adj[u]) {
                if (v == par[u] || removed[v]) continue;
                par[v] = u;
                compNodes.push_back(v);
            }
        }
        int total = (int)compNodes.size();
        for (int i = total - 1; i >= 0; i--) {
            int u = compNodes[i];
            int maxPart = 0;
            for (int v : adj[u]) {
                if (v == par[u] || removed[v]) continue;
                sub[u] += sub[v];
                maxPart = max(maxPart, sub[v]);
            }
            maxPart = max(maxPart, total - sub[u]);
            if (maxPart <= total / 2) return u;
        }
        return entry;
    };

    auto decompose = [&](auto&& self, int entry, int p, int lvl) -> void {
        int c = getCentroid(entry);
        cPar[c] = p;
        cLvl[c] = lvl;
        // Fill distances from c
        compNodes.clear();
        cDist[lvl][c] = 0;
        par[c] = 0;
        compNodes.push_back(c);
        for (size_t i = 0; i < compNodes.size(); i++) {
            int u = compNodes[i];
            for (int v : adj[u]) {
                if (v == par[u] || removed[v]) continue;
                par[v] = u;
                cDist[lvl][v] = cDist[lvl][u] + 1;
                compNodes.push_back(v);
            }
        }
        removed[c] = 1;
        for (int v : adj[c]) {
            if (!removed[v]) self(self, v, c, lvl + 1);
        }
    };
    decompose(decompose, 1, 0, 0);

    const int INF = 1e9;
    vector<int> best(n + 1, INF);
    vector<int> chosen;
    for (int u : order) {
        int nearest = INF;
        for (int c = u; c != 0; c = cPar[c]) {
            nearest = min(nearest, best[c] + cDist[cLvl[c]][u]);
        }
        if (nearest >= d) {
            chosen.push_back(u);
            for (int c = u; c != 0; c = cPar[c]) {
                best[c] = min(best[c], cDist[cLvl[c]][u]);
            }
        }
    }

    cout << chosen.size() << '\n';
    for (size_t i = 0; i < chosen.size(); i++) {
        cout << chosen[i] << (i + 1 == chosen.size() ? '\n' : ' ');
    }
    return 0;
}
