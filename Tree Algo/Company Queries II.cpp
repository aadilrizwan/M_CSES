// Problem: Company Queries II
// Problem Link: https://cses.fi/problemset/task/1688
// Approach: Compute depths via BFS and answer lowest common ancestor queries using binary lifting.
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<vector<int>> children(n + 1);
    for (int i = 2; i <= n; i++) {
        cin >> up[0][i];
        children[up[0][i]].push_back(i);
    }
    vector<int> depth(n + 1, 0);
    queue<int> bfs;
    bfs.push(1);
    while (!bfs.empty()) {
        int u = bfs.front(); bfs.pop();
        for (int v : children[u]) {
            depth[v] = depth[u] + 1;
            bfs.push(v);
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
    while (q--) {
        int a, b; cin >> a >> b;
        cout << lca(a, b) << '\n';
    }
    return 0;
}
