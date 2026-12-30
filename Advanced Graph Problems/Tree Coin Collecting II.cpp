// Problem: Tree Coin Collecting II
// Problem Link: https://cses.fi/problemset/task/3149
// Approach: Root at a coin, find minimal Steiner subtree T of coins; answer is 2|E(T)| + da + db - dist(pa, pb)
// TC: O((n + q) log n)
// SC: O(n log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<char> hasCoin(n + 1, 0);
    int root = 1;
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        hasCoin[i] = (c == 1);
        if (c == 1) root = i;
    }

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0), order;
    order.reserve(n);

    vector<int> st = {root};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == up[0][u]) continue;
            up[0][v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }

    vector<char> inT = hasCoin;
    for (int i = n - 1; i >= 1; i--) {
        int u = order[i];
        if (inT[u]) inT[up[0][u]] = 1;
    }

    int nodesT = 0;
    vector<int> nearest(n + 1, root), dToT(n + 1, 0);
    for (int u : order) {
        if (inT[u]) {
            nodesT++;
            nearest[u] = u;
            dToT[u] = 0;
        } else {
            int p = up[0][u];
            nearest[u] = nearest[p];
            dToT[u] = dToT[p] + 1;
        }
    }
    int edgesT = nodesT - 1;

    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }

    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++) {
            if (diff & (1 << k)) a = up[k][a];
        }
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return up[0][a];
    };

    while (q--) {
        int a, b;
        cin >> a >> b;
        int pa = nearest[a], pb = nearest[b];
        int c = lca(pa, pb);
        int distP = depth[pa] + depth[pb] - 2 * depth[c];
        cout << 2LL * edgesT + dToT[a] + dToT[b] - distP << '\n';
    }
    return 0;
}
