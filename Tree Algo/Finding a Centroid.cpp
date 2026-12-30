// Problem: Finding a Centroid
// Problem Link: https://cses.fi/problemset/task/2079
// Approach: Compute subtree sizes iteratively via BFS order, then greedily step into any child with subtree size > n / 2.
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
    vector<int> sub(n + 1, 1);
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i];
        sub[parent[u]] += sub[u];
    }
    int cur = 1;
    while (true) {
        int moved = 0;
        for (int v : adj[cur]) {
            if (v == parent[cur]) continue;
            if (sub[v] > n / 2) {
                cur = v;
                moved = 1;
                break;
            }
        }
        if (!moved) break;
    }
    cout << cur << '\n';
    return 0;
}
