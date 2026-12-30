// Problem: Fixed-Length Paths I
// Problem Link: https://cses.fi/problemset/task/2080
// Approach: Iterative centroid decomposition counting depth frequencies in each subtree and matching against previously seen depths summing to k.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, k; cin >> n >> k;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<char> removed(n + 1, 0);
    vector<int> parent(n + 1, 0), sub(n + 1, 0), depth(n + 1, 0);
    vector<int> cnt(n + 1, 0), order, curDepths;
    order.reserve(n);
    curDepths.reserve(n);
    long long ans = 0;

    vector<int> stk;
    stk.push_back(1);
    while (!stk.empty()) {
        int entry = stk.back();
        stk.pop_back();

        // Compute component order and subtree sizes
        order.clear();
        order.push_back(entry);
        parent[entry] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            sub[u] = 1;
            for (int v : adj[u]) {
                if (v == parent[u] || removed[v]) continue;
                parent[v] = u;
                order.push_back(v);
            }
        }
        int total = (int)order.size();
        for (int i = total - 1; i >= 1; i--) {
            int u = order[i];
            sub[parent[u]] += sub[u];
        }

        // Find centroid of current component
        int centroid = entry;
        while (true) {
            int heavyChild = 0;
            for (int v : adj[centroid]) {
                if (v == parent[centroid] || removed[v]) continue;
                if (sub[v] > total / 2) {
                    heavyChild = v;
                    break;
                }
            }
            if (!heavyChild) break;
            centroid = heavyChild;
        }

        // Count paths of length k passing through centroid
        cnt[0] = 1;
        int maxDepth = 0;
        for (int nb : adj[centroid]) {
            if (removed[nb]) continue;
            curDepths.clear();
            order.clear();
            order.push_back(nb);
            parent[nb] = centroid;
            depth[nb] = 1;
            int subMax = 1;
            for (int i = 0; i < (int)order.size(); i++) {
                int u = order[i];
                int d = depth[u];
                curDepths.push_back(d);
                if (d > subMax) subMax = d;
                if (d == k) continue;
                for (int v : adj[u]) {
                    if (v == parent[u] || removed[v]) continue;
                    parent[v] = u;
                    depth[v] = d + 1;
                    order.push_back(v);
                }
            }
            for (int d : curDepths) {
                if (k - d >= 0 && k - d <= maxDepth) ans += cnt[k - d];
            }
            for (int d : curDepths) cnt[d]++;
            if (subMax > maxDepth) maxDepth = subMax;
        }
        for (int d = 0; d <= maxDepth; d++) cnt[d] = 0;

        removed[centroid] = 1;
        for (int nb : adj[centroid]) {
            if (!removed[nb]) stk.push_back(nb);
        }
    }

    cout << ans << '\n';
    return 0;
}
