// Problem: Reachable Nodes
// Problem Link: https://cses.fi/problemset/task/2138
// Approach: Topological sort the DAG and propagate reachability in chunked 64-bit bitsets (cache-friendly, low memory).
// TC: O((n + m) * n / 64)
// SC: O(n * B / 64 + n + m)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    vector<int> indeg(n, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        adj[a].push_back(b);
        indeg[b]++;
    }

    vector<int> topo;
    topo.reserve(n);
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) topo.push_back(i);
    }
    for (int i = 0; i < (int)topo.size(); i++) {
        int u = topo[i];
        for (int v : adj[u]) {
            if (--indeg[v] == 0) topo.push_back(v);
        }
    }

    static constexpr int WORDS = 16; // 1024 nodes per chunk
    static constexpr int B = WORDS * 64;

    vector<long long> ans(n, 0);
    vector<array<uint64_t, WORDS>> dp(n);

    for (int l = 0; l < n; l += B) {
        int r = min(n, l + B);
        for (int i = 0; i < n; i++) dp[i].fill(0);
        for (int i = l; i < r; i++) {
            int bit = i - l;
            dp[i][bit >> 6] |= 1ULL << (bit & 63);
        }

        int wcnt = (r - l + 63) / 64;
        for (int idx = n - 1; idx >= 0; idx--) {
            int u = topo[idx];
            auto& du = dp[u];
            for (int v : adj[u]) {
                const auto& dv = dp[v];
                for (int w = 0; w < wcnt; w++) du[w] |= dv[w];
            }
            int c = 0;
            for (int w = 0; w < wcnt; w++) c += __builtin_popcountll(du[w]);
            ans[u] += c;
        }
    }

    for (int i = 0; i < n; i++) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }
    return 0;
}
