// Problem: Counting Paths
// Problem Link: https://cses.fi/problemset/task/1136
// Approach: Tree difference array with binary lifting LCA; aggregate path counts bottom-up iteratively.
// TC: O((n + m) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == up[0][u]) continue;
            up[0][v] = u;
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j)) a = up[j][a];
        }
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    };
    vector<int> cnt(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        int c = lca(a, b);
        cnt[a]++;
        cnt[b]++;
        cnt[c]--;
        if (up[0][c]) cnt[up[0][c]]--;
    }
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i];
        cnt[up[0][u]] += cnt[u];
    }
    for (int i = 1; i <= n; i++) cout << cnt[i] << (i == n ? '\n' : ' ');
    return 0;
}
