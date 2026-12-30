// Problem: Flight Route Requests
// Problem Link: https://cses.fi/problemset/task/1699
// Approach: Per weakly connected component of size s, need s - 1 edges if acyclic else s edges
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1), uadj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        indeg[b]++;
        uadj[a].push_back(b);
        uadj[b].push_back(a);
    }

    vector<char> vis(n + 1, 0);
    vector<int> comp, q;
    int ans = 0;

    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        comp.clear();
        q.clear();
        vis[i] = 1;
        q.push_back(i);
        for (size_t head = 0; head < q.size(); head++) {
            int u = q[head];
            comp.push_back(u);
            for (int v : uadj[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push_back(v);
                }
            }
        }

        q.clear();
        for (int u : comp) {
            if (indeg[u] == 0) q.push_back(u);
        }
        size_t processed = 0;
        while (processed < q.size()) {
            int u = q[processed++];
            for (int v : adj[u]) {
                if (--indeg[v] == 0) q.push_back(v);
            }
        }

        int sz = (int)comp.size();
        ans += (processed == comp.size() ? sz - 1 : sz);
    }

    cout << ans << '\n';
    return 0;
}
