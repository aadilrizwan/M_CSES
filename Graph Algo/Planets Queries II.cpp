// Problem: Planets Queries II
// Problem Link: https://cses.fi/problemset/task/1160
// Approach: Functional graph decomposition via binary lifting + distance to cycle entry (len[u]); jump u by len[u] - len[v] or enter cycle and compare positions.
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

const int LOG = 19;
const int MAXN = 200005;
int up[LOG][MAXN], len[MAXN], vis[MAXN];

void dfs(int u) {
    if (vis[u]) return;
    vis[u] = 1;
    dfs(up[0][u]);
    len[u] = len[up[0][u]] + 1;
}

int jump(int u, int k) {
    if (k < 0) return -1;
    for (int b = 0; b < LOG; b++) {
        if (k & (1 << b)) u = up[b][u];
    }
    return u;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> up[0][i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) up[k][i] = up[k - 1][up[k - 1][i]];
    }
    // len[u] counts steps from u until reaching the first repeated node (cycle entry + cycle length)
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs(i);
    while (q--) {
        int a, b; cin >> a >> b;
        int cycNode = jump(a, len[a]);
        if (jump(a, len[a] - len[b]) == b) {
            cout << len[a] - len[b] << "\n";
        } else if (jump(cycNode, len[cycNode] - len[b]) == b) {
            cout << len[a] + len[cycNode] - len[b] << "\n";
        } else {
            cout << -1 << "\n";
        }
    }
    return 0;
}
