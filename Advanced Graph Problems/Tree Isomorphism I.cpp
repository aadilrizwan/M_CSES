// Problem: Tree Isomorphism I
// Problem Link: https://cses.fi/problemset/task/1700
// Approach: Canonical AHU bottom-up labeling of rooted trees using sorted child IDs
// TC: O(sum(n log n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int encodeRooted(int n, const vector<vector<int>>& adj, int root, map<vector<int>, int>& mp) {
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    vector<int> st = {root};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            st.push_back(v);
        }
    }

    vector<int> id(n + 1, 0);
    vector<int> children;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        children.clear();
        for (int v : adj[u]) {
            if (v != par[u]) children.push_back(id[v]);
        }
        sort(children.begin(), children.end());
        auto it = mp.find(children);
        if (it == mp.end()) {
            int nxt = (int)mp.size();
            id[u] = nxt;
            mp.emplace(children, nxt);
        } else {
            id[u] = it->second;
        }
    }
    return id[root];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> g1(n + 1), g2(n + 1);
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            g1[a].push_back(b);
            g1[b].push_back(a);
        }
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            g2[a].push_back(b);
            g2[b].push_back(a);
        }
        map<vector<int>, int> mp;
        cout << (encodeRooted(n, g1, 1, mp) == encodeRooted(n, g2, 1, mp) ? "YES\n" : "NO\n");
    }
    return 0;
}
