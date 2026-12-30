// Problem: Grid Coloring II
// Problem Link: https://cses.fi/problemset/task/3312
// Approach: Each cell has exactly two allowed colors (different from its original), reducing the problem to 2-SAT solved with iterative Tarjan's SCC.
// TC: O(nm)
// SC: O(nm)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    for (int i = 0; i < n; i++) cin >> g[i];

    int cells = n * m;
    int nodes = 2 * cells;
    vector<int> head(nodes, -1);
    vector<int> to, nxt;
    to.reserve(nodes * 4);
    nxt.reserve(nodes * 4);

    auto add_edge = [&](int u, int v) {
        to.push_back(v);
        nxt.push_back(head[u]);
        head[u] = (int)to.size() - 1;
    };

    auto opt = [&](int r, int c, int b) {
        int orig = g[r][c] - 'A';
        return (orig + 1 + b) % 3;
    };

    auto add_pair = [&](int r1, int c1, int r2, int c2) {
        int u = r1 * m + c1;
        int v = r2 * m + c2;
        for (int a = 0; a < 2; a++) {
            for (int b = 0; b < 2; b++) {
                if (opt(r1, c1, a) == opt(r2, c2, b)) {
                    // NOT (u==a AND v==b)
                    add_edge(2 * u + a, 2 * v + (b ^ 1));
                    add_edge(2 * v + b, 2 * u + (a ^ 1));
                }
            }
        }
    };

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < m; c++) {
            if (r + 1 < n) add_pair(r, c, r + 1, c);
            if (c + 1 < m) add_pair(r, c, r, c + 1);
        }
    }

    // Iterative Tarjan's SCC
    vector<int> disc(nodes, -1), low(nodes, 0), comp(nodes, -1);
    vector<unsigned char> in_st(nodes, 0);
    vector<int> st;
    st.reserve(nodes);
    int timer = 0, scc_cnt = 0;

    vector<pair<int, int>> call;
    call.reserve(nodes);
    for (int start = 0; start < nodes; start++) {
        if (disc[start] != -1) continue;
        disc[start] = low[start] = timer++;
        st.push_back(start);
        in_st[start] = 1;
        call.push_back({start, head[start]});

        while (!call.empty()) {
            int u = call.back().first;
            int e = call.back().second;
            if (e != -1) {
                call.back().second = nxt[e];
                int v = to[e];
                if (disc[v] == -1) {
                    disc[v] = low[v] = timer++;
                    st.push_back(v);
                    in_st[v] = 1;
                    call.push_back({v, head[v]});
                } else if (in_st[v]) {
                    if (disc[v] < low[u]) low[u] = disc[v];
                }
            } else {
                call.pop_back();
                if (!call.empty()) {
                    int p = call.back().first;
                    if (low[u] < low[p]) low[p] = low[u];
                }
                if (low[u] == disc[u]) {
                    while (true) {
                        int x = st.back();
                        st.pop_back();
                        in_st[x] = 0;
                        comp[x] = scc_cnt;
                        if (x == u) break;
                    }
                    scc_cnt++;
                }
            }
        }
    }

    for (int i = 0; i < cells; i++) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }

    for (int r = 0; r < n; r++) {
        string row(m, 'A');
        for (int c = 0; c < m; c++) {
            int i = r * m + c;
            // In Tarjan, SCCs are numbered in reverse topological order
            int chosen = (comp[2 * i + 1] < comp[2 * i]) ? 1 : 0;
            row[c] = char('A' + opt(r, c, chosen));
        }
        cout << row << '\n';
    }
    return 0;
}
