// Problem: Nearest Shops
// Problem Link: https://cses.fi/problemset/task/3303
// Approach: Multi-source BFS storing the two closest distinct shops for each node
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<int> shops(k);
    for (int i = 0; i < k; i++) cin >> shops[i];

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> dist1(n + 1, -1), src1(n + 1, -1);
    vector<int> dist2(n + 1, -1), src2(n + 1, -1);
    queue<tuple<int, int, int>> q;

    for (int s : shops) {
        if (dist1[s] == -1) {
            dist1[s] = 0;
            src1[s] = s;
            q.emplace(s, s, 0);
        }
    }

    while (!q.empty()) {
        auto [u, s, d] = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist1[v] == -1) {
                dist1[v] = d + 1;
                src1[v] = s;
                q.emplace(v, s, d + 1);
            } else if (src1[v] != s && dist2[v] == -1) {
                dist2[v] = d + 1;
                src2[v] = s;
                q.emplace(v, s, d + 1);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        int ans = (src1[i] != i) ? dist1[i] : dist2[i];
        cout << ans << (i == n ? '\n' : ' ');
    }
    return 0;
}
