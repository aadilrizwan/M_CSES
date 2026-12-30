// Problem: Coin Grid
// Problem Link: https://cses.fi/problemset/task/1709
// Approach: Build bipartite graph between rows and columns with coins as edges; find maximum matching (Kuhn) and extract minimum vertex cover via Konig's theorem.
// TC: O(n^3)
// SC: O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int r = 1; r <= n; r++) {
        string s;
        cin >> s;
        for (int c = 1; c <= n; c++) {
            if (s[c - 1] == 'o') adj[r].push_back(c);
        }
    }

    vector<int> matchR(n + 1, 0), matchL(n + 1, 0), vis(n + 1, 0);
    int timer = 0;
    function<bool(int)> dfs = [&](int u) -> bool {
        if (vis[u] == timer) return false;
        vis[u] = timer;
        for (int v : adj[u]) {
            if (!matchR[v] || dfs(matchR[v])) {
                matchR[v] = u;
                matchL[u] = v;
                return true;
            }
        }
        return false;
    };

    for (int r = 1; r <= n; r++) {
        timer++;
        dfs(r);
    }

    vector<int> visL(n + 1, 0), visR(n + 1, 0);
    queue<int> q;
    for (int r = 1; r <= n; r++) {
        if (!matchL[r]) {
            visL[r] = 1;
            q.push(r);
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (!visR[v] && matchL[u] != v) {
                visR[v] = 1;
                if (matchR[v] && !visL[matchR[v]]) {
                    visL[matchR[v]] = 1;
                    q.push(matchR[v]);
                }
            }
        }
    }

    vector<pair<int, int>> ans;
    for (int r = 1; r <= n; r++) {
        if (!visL[r]) ans.push_back({1, r});
    }
    for (int c = 1; c <= n; c++) {
        if (visR[c]) ans.push_back({2, c});
    }

    cout << ans.size() << '\n';
    for (auto [t, idx] : ans) cout << t << ' ' << idx << '\n';
    return 0;
}
