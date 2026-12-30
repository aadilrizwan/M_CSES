// Problem: Mail Delivery
// Problem Link: https://cses.fi/problemset/task/1691
// Approach: Hierholzer's algorithm for an Eulerian circuit on an undirected graph; verify all degrees are even and all m edges are traversed.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
        deg[a]++; deg[b]++;
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] % 2 != 0) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }
    vector<bool> used(m, false);
    vector<int> ptr(n + 1, 0), st = {1}, tour;
    while (!st.empty()) {
        int u = st.back();
        while (ptr[u] < (int)adj[u].size() && used[adj[u][ptr[u]].second]) ptr[u]++;
        if (ptr[u] == (int)adj[u].size()) {
            tour.push_back(u);
            st.pop_back();
        } else {
            auto [v, id] = adj[u][ptr[u]++];
            used[id] = true;
            st.push_back(v);
        }
    }
    if ((int)tour.size() != m + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (size_t i = 0; i < tour.size(); i++) {
        cout << tour[i] << (i + 1 == tour.size() ? '\n' : ' ');
    }
    return 0;
}
