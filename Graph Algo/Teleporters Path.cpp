// Problem: Teleporters Path
// Problem Link: https://cses.fi/problemset/task/1693
// Approach: Directed Eulerian path from 1 to n via Hierholzer's algorithm; verify out[1]-in[1]=1, in[n]-out[n]=1, all others balanced, and all m edges used.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0), outdeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        outdeg[a]++; indeg[b]++;
    }
    if (outdeg[1] - indeg[1] != 1 || indeg[n] - outdeg[n] != 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int i = 2; i < n; i++) {
        if (indeg[i] != outdeg[i]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }
    vector<int> st = {1}, path;
    while (!st.empty()) {
        int u = st.back();
        if (!adj[u].empty()) {
            int v = adj[u].back();
            adj[u].pop_back();
            st.push_back(v);
        } else {
            path.push_back(u);
            st.pop_back();
        }
    }
    if ((int)path.size() != m + 1 || path.front() != n) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    reverse(path.begin(), path.end());
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i] << (i + 1 == path.size() ? '\n' : ' ');
    }
    return 0;
}
