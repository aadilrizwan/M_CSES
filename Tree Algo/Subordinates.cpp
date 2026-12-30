// Problem: Subordinates
// Problem Link: https://cses.fi/problemset/task/1674
// Approach: Iterative tree traversal to compute subtree sizes in reverse topological order.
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
    for (int i = 2; i <= n; i++) {
        int boss; cin >> boss;
        adj[boss].push_back(i);
    }
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) order.push_back(v);
    }
    vector<int> sub(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        for (int v : adj[u]) sub[u] += sub[v] + 1;
    }
    for (int i = 1; i <= n; i++) cout << sub[i] << (i == n ? '\n' : ' ');
    return 0;
}
