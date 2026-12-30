// Problem: Fixed Length Walk Queries
// Problem Link: https://cses.fi/problemset/task/3357
// Approach: Precompute shortest even and odd walks from every node via bipartite-state BFS
// TC: O(n * (n + m) + q)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

static constexpr uint16_t INF = 60000;
static uint16_t distArr[2501][2501][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> bfs(2 * (n + 1));
    for (int s = 1; s <= n; s++) {
        for (int i = 1; i <= n; i++) {
            distArr[s][i][0] = distArr[s][i][1] = INF;
        }
        int head = 0, tail = 0;
        distArr[s][s][0] = 0;
        bfs[tail++] = s << 1;

        while (head < tail) {
            int state = bfs[head++];
            int u = state >> 1;
            int p = state & 1;
            uint16_t nd = distArr[s][u][p] + 1;
            int np = p ^ 1;
            for (int v : adj[u]) {
                if (distArr[s][v][np] == INF) {
                    distArr[s][v][np] = nd;
                    bfs[tail++] = (v << 1) | np;
                }
            }
        }
    }

    while (q--) {
        int a, b, x;
        cin >> a >> b >> x;
        uint16_t d = distArr[a][b][x & 1];
        cout << (d != INF && d <= x ? "YES\n" : "NO\n");
    }
    return 0;
}
