// Problem: Split into Two Paths
// Problem Link: https://cses.fi/problemset/task/3358
// Approach: Minimum path cover in DAG via Hopcroft-Karp bipartite matching; valid iff n - M <= 2
// TC: O(m sqrt(n))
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
    }

    vector<int> matchL(n + 1, 0), matchR(n + 1, 0), dist(n + 1, -1), q(n + 1);

    auto bfs = [&]() -> bool {
        int head = 0, tail = 0;
        bool found = false;
        for (int u = 1; u <= n; u++) {
            if (!matchL[u]) {
                dist[u] = 0;
                q[tail++] = u;
            } else {
                dist[u] = -1;
            }
        }
        while (head < tail) {
            int u = q[head++];
            for (int v : adj[u]) {
                int nu = matchR[v];
                if (!nu) {
                    found = true;
                } else if (dist[nu] == -1) {
                    dist[nu] = dist[u] + 1;
                    q[tail++] = nu;
                }
            }
        }
        return found;
    };

    vector<int> cur(n + 1, 0);
    auto dfs = [&](auto&& self, int u) -> bool {
        for (int& i = cur[u]; i < (int)adj[u].size(); i++) {
            int v = adj[u][i];
            int nu = matchR[v];
            if (!nu || (dist[nu] == dist[u] + 1 && self(self, nu))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    };

    int matching = 0;
    // Greedy initial matching for speed
    for (int u = 1; u <= n; u++) {
        for (int v : adj[u]) {
            if (!matchR[v]) {
                matchL[u] = v;
                matchR[v] = u;
                matching++;
                break;
            }
        }
    }

    while (bfs()) {
        fill(cur.begin(), cur.end(), 0);
        for (int u = 1; u <= n; u++) {
            if (!matchL[u] && dfs(dfs, u)) matching++;
        }
    }

    if (n - matching > 2) {
        cout << "NO\n";
        return 0;
    }

    vector<vector<int>> paths;
    for (int u = 1; u <= n; u++) {
        if (!matchR[u]) {
            vector<int> p;
            int x = u;
            while (x) {
                p.push_back(x);
                x = matchL[x];
            }
            paths.push_back(move(p));
        }
    }
    while (paths.size() < 2) paths.push_back({});

    cout << "YES\n";
    for (int i = 0; i < 2; i++) {
        cout << paths[i].size();
        for (int x : paths[i]) cout << ' ' << x;
        cout << '\n';
    }
    return 0;
}
