// Problem: Tree Isomorphism II
// Problem Link: https://cses.fi/problemset/task/1701
// Approach: Find centroids of both unrooted trees and compare canonical AHU encodings rooted at centroids
// TC: O(sum(n log n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

vector<int> findCentroids(int n, const vector<vector<int>>& adj) {
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    vector<int> st = {1};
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

    vector<int> sz(n + 1, 1), centroids;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        int maxPart = 0;
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            sz[u] += sz[v];
            maxPart = max(maxPart, sz[v]);
        }
        maxPart = max(maxPart, n - sz[u]);
        if (maxPart <= n / 2) centroids.push_back(u);
    }
    return centroids;
}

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

    vector<int> id(n + 1, 0), children;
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

        auto c1 = findCentroids(n, g1);
        auto c2 = findCentroids(n, g2);
        if (c1.size() != c2.size()) {
            cout << "NO\n";
            continue;
        }

        map<vector<int>, int> mp;
        int h1 = encodeRooted(n, g1, c1[0], mp);
        bool ok = false;
        for (int r2 : c2) {
            if (encodeRooted(n, g2, r2, mp) == h1) {
                ok = true;
                break;
            }
        }
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
