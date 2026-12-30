// Problem: Planets Cycles
// Problem Link: https://cses.fi/problemset/task/1751
// Approach: DFS path tracing on a functional graph; detect cycle to assign cycle length to cycle nodes and add distance for tail nodes.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> nxt(n + 1), ans(n + 1, 0), pos(n + 1, -1);
    for (int i = 1; i <= n; i++) cin >> nxt[i];
    for (int i = 1; i <= n; i++) {
        if (ans[i]) continue;
        vector<int> path;
        int u = i;
        while (!ans[u] && pos[u] == -1) {
            pos[u] = (int)path.size();
            path.push_back(u);
            u = nxt[u];
        }
        if (!ans[u]) {
            // Found a new cycle starting at index pos[u]
            int cycLen = (int)path.size() - pos[u];
            for (int j = pos[u]; j < (int)path.size(); j++) ans[path[j]] = cycLen;
            for (int j = pos[u] - 1; j >= 0; j--) ans[path[j]] = ans[nxt[path[j]]] + 1;
        } else {
            for (int j = (int)path.size() - 1; j >= 0; j--) ans[path[j]] = ans[nxt[path[j]]] + 1;
        }
        for (int v : path) pos[v] = -1;
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}
