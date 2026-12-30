// Problem: Tree Distances II
// Problem Link: https://cses.fi/problemset/task/1133
// Approach: Iterative rerooting DP: compute subtree sizes and root distance sum in reverse BFS order, then reroot in BFS order.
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
    vector<int> parent(n + 1, 0), depth(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    long long rootSum = 0;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        rootSum += depth[u];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }
    vector<long long> sub(n + 1, 1);
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i];
        sub[parent[u]] += sub[u];
    }
    vector<long long> ans(n + 1, 0);
    ans[1] = rootSum;
    for (int i = 1; i < n; i++) {
        int u = order[i];
        ans[u] = ans[parent[u]] + n - 2 * sub[u];
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << (i == n ? '\n' : ' ');
    return 0;
}
