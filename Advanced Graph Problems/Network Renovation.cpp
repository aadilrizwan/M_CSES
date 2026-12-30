// Problem: Network Renovation
// Problem Link: https://cses.fi/problemset/task/1704
// Approach: Collect leaves in DFS order and pair leaves[i] with leaves[i + L/2]
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int root = 1;
    for (int i = 1; i <= n; i++) {
        if (adj[i].size() >= 2) {
            root = i;
            break;
        }
    }

    vector<int> leaves;
    vector<pair<int, int>> st = {{root, 0}};
    while (!st.empty()) {
        auto [u, p] = st.back();
        st.pop_back();
        if (adj[u].size() == 1) leaves.push_back(u);
        for (int v : adj[u]) {
            if (v != p) st.push_back({v, u});
        }
    }

    int L = (int)leaves.size();
    int k = (L + 1) / 2;
    cout << k << '\n';
    for (int i = 0; i < L / 2; i++) {
        cout << leaves[i] << ' ' << leaves[i + L / 2] << '\n';
    }
    if (L % 2 == 1) {
        cout << leaves[L - 1] << ' ' << leaves[0] << '\n';
    }
    return 0;
}
