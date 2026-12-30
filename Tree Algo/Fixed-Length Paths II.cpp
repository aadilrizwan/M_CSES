// Problem: Fixed-Length Paths II
// Problem Link: https://cses.fi/problemset/task/2081
// Approach: Iterative centroid decomposition sorting child subtrees by height and using a sliding window sum over previous depth counts for O(n log n) total time.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, k1, k2; cin >> n >> k1 >> k2;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<char> removed(n + 1, 0);
    vector<int> parent(n + 1, 0), sub(n + 1, 0), depth(n + 1, 0);
    vector<long long> cnt(n + 1, 0), subCnt(n + 1, 0);
    vector<int> order;
    vector<pair<int, int>> children;
    order.reserve(n);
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

        // Find centroid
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

        // Sort child subtrees by max depth (capped at k2) ascending
        children.clear();
        for (int nb : adj[centroid]) {
            if (removed[nb]) continue;
            order.clear();
            order.push_back(nb);
            parent[nb] = centroid;
            depth[nb] = 1;
            int h = 1;
            for (int i = 0; i < (int)order.size(); i++) {
                int u = order[i];
                int d = depth[u];
                if (d > h) h = d;
                if (d == k2) continue;
                for (int v : adj[u]) {
                    if (v == parent[u] || removed[v]) continue;
                    parent[v] = u;
                    depth[v] = d + 1;
                    order.push_back(v);
                }
            }
            children.push_back({h, nb});
        }
        sort(children.begin(), children.end());

        // Sliding window count of paths with length in [k1, k2]
        cnt[0] = 1;
        int maxPrev = 0;
        for (auto [subMax, nb] : children) {
            order.clear();
            order.push_back(nb);
            parent[nb] = centroid;
            depth[nb] = 1;
            for (int i = 0; i < (int)order.size(); i++) {
                int u = order[i];
                int d = depth[u];
                subCnt[d]++;
                if (d == k2) continue;
                for (int v : adj[u]) {
                    if (v == parent[u] || removed[v]) continue;
                    parent[v] = u;
                    depth[v] = d + 1;
                    order.push_back(v);
                }
            }

            long long curSum = 0;
            int lo = max(0, k1 - 1), hi = min(maxPrev, k2 - 1);
            for (int x = lo; x <= hi; x++) curSum += cnt[x];
            for (int d = 1; d <= subMax; d++) {
                ans += subCnt[d] * curSum;
                int addIdx = k1 - d - 1;
                if (addIdx >= 0 && addIdx <= maxPrev) curSum += cnt[addIdx];
                int remIdx = k2 - d;
                if (remIdx >= 0 && remIdx <= maxPrev) curSum -= cnt[remIdx];
            }

            for (int d = 1; d <= subMax; d++) {
                cnt[d] += subCnt[d];
                subCnt[d] = 0;
            }
            maxPrev = subMax;
        }
        for (int d = 0; d <= maxPrev; d++) cnt[d] = 0;

        removed[centroid] = 1;
        for (int nb : adj[centroid]) {
            if (!removed[nb]) stk.push_back(nb);
        }
    }

    cout << ans << '\n';
    return 0;
}
