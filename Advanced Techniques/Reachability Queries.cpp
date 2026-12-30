// Problem: Reachability Queries
// Problem Link: https://cses.fi/problemset/task/2143
// Approach: Condense the graph into SCCs via iterative Tarjan, then answer queries in chunks using reverse-topological 64-bit bitset DP.
// TC: O((n + m) * n / 64 + q)
// SC: O(n * B / 64 + n + m + q)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        adj[a].push_back(b);
    }

    // Iterative Tarjan SCC (outputs SCCs in reverse topological order: 0 is a sink SCC)
    vector<int> tin(n, -1), low(n, 0), comp(n, -1), st;
    vector<char> in_st(n, 0);
    st.reserve(n);
    int timer = 0, scc_cnt = 0;

    struct Frame { int u, idx; };
    vector<Frame> dfs_st;
    dfs_st.reserve(n);

    for (int start = 0; start < n; start++) {
        if (tin[start] != -1) continue;
        tin[start] = low[start] = timer++;
        st.push_back(start);
        in_st[start] = 1;
        dfs_st.push_back({start, 0});

        while (!dfs_st.empty()) {
            Frame& f = dfs_st.back();
            int u = f.u;
            if (f.idx < (int)adj[u].size()) {
                int v = adj[u][f.idx++];
                if (tin[v] == -1) {
                    tin[v] = low[v] = timer++;
                    st.push_back(v);
                    in_st[v] = 1;
                    dfs_st.push_back({v, 0});
                } else if (in_st[v]) {
                    low[u] = min(low[u], tin[v]);
                }
            } else {
                if (low[u] == tin[u]) {
                    while (true) {
                        int x = st.back();
                        st.pop_back();
                        in_st[x] = 0;
                        comp[x] = scc_cnt;
                        if (x == u) break;
                    }
                    scc_cnt++;
                }
                dfs_st.pop_back();
                if (!dfs_st.empty()) {
                    low[dfs_st.back().u] = min(low[dfs_st.back().u], low[u]);
                }
            }
        }
    }

    // Build condensation DAG: edges go from higher comp id to lower comp id
    vector<vector<int>> dag(scc_cnt);
    for (int u = 0; u < n; u++) {
        int cu = comp[u];
        for (int v : adj[u]) {
            int cv = comp[v];
            if (cu != cv) dag[cu].push_back(cv);
        }
    }
    for (int c = 0; c < scc_cnt; c++) {
        sort(dag[c].begin(), dag[c].end());
        dag[c].erase(unique(dag[c].begin(), dag[c].end()), dag[c].end());
    }

    static constexpr int WORDS = 16; // 1024 SCCs per chunk
    static constexpr int B = WORDS * 64;
    int num_chunks = (scc_cnt + B - 1) / B;

    vector<pair<int, int>> queries(q);
    vector<vector<int>> by_chunk(num_chunks);
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        int ca = comp[a - 1], cb = comp[b - 1];
        queries[i] = {ca, cb};
        by_chunk[cb / B].push_back(i);
    }

    vector<char> ans(q, 0);
    vector<array<uint64_t, WORDS>> dp(scc_cnt);

    for (int ch = 0; ch < num_chunks; ch++) {
        if (by_chunk[ch].empty()) continue;
        int l = ch * B;
        int r = min(scc_cnt, l + B);
        int wcnt = (r - l + 63) / 64;

        for (int c = 0; c < scc_cnt; c++) dp[c].fill(0);
        for (int c = l; c < r; c++) {
            int bit = c - l;
            dp[c][bit >> 6] |= 1ULL << (bit & 63);
        }

        // Since Tarjan emits sink SCCs first, edges go cu -> cv with cv < cu
        for (int cu = 0; cu < scc_cnt; cu++) {
            auto& du = dp[cu];
            for (int cv : dag[cu]) {
                const auto& dv = dp[cv];
                for (int w = 0; w < wcnt; w++) du[w] |= dv[w];
            }
        }

        for (int qi : by_chunk[ch]) {
            auto [ca, cb] = queries[qi];
            int bit = cb - l;
            ans[qi] = (char)((dp[ca][bit >> 6] >> (bit & 63)) & 1ULL);
        }
    }

    for (int i = 0; i < q; i++) {
        cout << (ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
