// Problem: Tree Coin Collecting I
// Problem Link: https://cses.fi/problemset/task/3114
// Approach: Multi-source BFS from coins + binary lifting for distance and min coin distance on path
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> coinDist(n + 1, -1);
    queue<int> bfs;
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        if (c == 1) {
            coinDist[i] = 0;
            bfs.push(i);
        }
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    while (!bfs.empty()) {
        int u = bfs.front();
        bfs.pop();
        for (int v : adj[u]) {
            if (coinDist[v] == -1) {
                coinDist[v] = coinDist[u] + 1;
                bfs.push(v);
            }
        }
    }

    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<vector<int>> mn(LOG, vector<int>(n + 1, 1e9));
    vector<int> depth(n + 1, 0);

    vector<int> st = {1};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        mn[0][u] = coinDist[u];
        for (int v : adj[u]) {
            if (v == up[0][u]) continue;
            up[0][v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            int p = up[k - 1][i];
            up[k][i] = up[k - 1][p];
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][p]);
        }
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        int dist = depth[a] + depth[b];
        int best = min(coinDist[a], coinDist[b]);
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) {
                best = min(best, mn[k][a]);
                a = up[k][a];
            }
        }
        if (a != b) {
            for (int k = LOG - 1; k >= 0; k--) {
                if (up[k][a] != up[k][b]) {
                    best = min({best, mn[k][a], mn[k][b]});
                    a = up[k][a];
                    b = up[k][b];
                }
            }
            best = min({best, coinDist[a], coinDist[b]});
            a = up[0][a];
        }
        best = min(best, coinDist[a]);
        dist -= 2 * depth[a];
        cout << dist + 2 * best << '\n';
    }
    return 0;
}
