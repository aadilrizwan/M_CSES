// Problem: Graph Girth
// Problem Link: https://cses.fi/problemset/task/1707
// Approach: Run BFS from every node to find the shortest cycle length
// TC: O(n * (n + m))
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

    const int INF = 1e9;
    int ans = INF;
    vector<int> dist(n + 1), par(n + 1), q(n);

    for (int s = 1; s <= n && ans > 3; s++) {
        fill(dist.begin(), dist.end(), -1);
        int head = 0, tail = 0;
        dist[s] = 0;
        par[s] = -1;
        q[tail++] = s;

        while (head < tail) {
            int u = q[head++];
            if (dist[u] * 2 >= ans) break;
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                    q[tail++] = v;
                } else if (v != par[u]) {
                    ans = min(ans, dist[u] + dist[v] + 1);
                }
            }
        }
    }

    cout << (ans == INF ? -1 : ans) << '\n';
    return 0;
}
