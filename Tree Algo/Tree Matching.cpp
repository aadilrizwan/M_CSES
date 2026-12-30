// Problem: Tree Matching
// Problem Link: https://cses.fi/problemset/task/1130
// Approach: Iterative bottom-up greedy matching: match a node with its parent whenever both are unmatched.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<char> used(n + 1, 0);
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], p = parent[u];
        if (p != 0 && !used[u] && !used[p]) {
            used[u] = used[p] = 1;
            ans++;
        }
    }
    cout << ans << '\n';
    return 0;
}
