// Problem: Round Trip II
// Problem Link: https://cses.fi/problemset/task/1678
// Approach: 3-color DFS on a directed graph to detect a back-edge to an active stack node and reconstruct the cycle.
// TC: O(n + m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> state, par;
int cycStart = -1, cycEnd = -1;

bool dfs(int u) {
    state[u] = 1; // on recursion stack
    for (int v : adj[u]) {
        if (state[v] == 1) {
            cycStart = v;
            cycEnd = u;
            return true;
        }
        if (state[v] == 0) {
            par[v] = u;
            if (dfs(v)) return true;
        }
    }
    state[u] = 2; // finished
    return false;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    adj.resize(n + 1);
    state.assign(n + 1, 0);
    par.assign(n + 1, -1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
    }
    for (int i = 1; i <= n; i++) {
        if (state[i] == 0 && dfs(i)) {
            vector<int> cyc;
            cyc.push_back(cycStart);
            for (int v = cycEnd; v != cycStart; v = par[v]) cyc.push_back(v);
            cyc.push_back(cycStart);
            reverse(cyc.begin(), cyc.end());
            cout << cyc.size() << "\n";
            for (size_t j = 0; j < cyc.size(); j++) {
                cout << cyc[j] << (j + 1 == cyc.size() ? '\n' : ' ');
            }
            return 0;
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
