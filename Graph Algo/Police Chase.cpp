// Problem: Police Chase
// Problem Link: https://cses.fi/problemset/task/1695
// Approach: Min-cut via Dinic's max-flow (unit undirected capacity); edges crossing from reachable to unreachable set form the cut.
// TC: O(E * sqrt(V)) typical for unit graphs
// SC: O(V + E)

#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev, cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> lvl, ptr;
    Dinic(int n) : n(n), g(n + 1), lvl(n + 1), ptr(n + 1) {}
    void addEdge(int u, int v, int cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, cap});
    }
    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);
        queue<int> q; lvl[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) if (e.cap > 0 && lvl[e.to] == -1) {
                lvl[e.to] = lvl[u] + 1; q.push(e.to);
            }
        }
        return lvl[t] != -1;
    }
    int dfs(int u, int t, int pushed) {
        if (!pushed || u == t) return pushed;
        for (int &i = ptr[u]; i < (int)g[u].size(); i++) {
            auto &e = g[u][i];
            if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) {
                int tr = dfs(e.to, t, min(pushed, e.cap));
                if (tr) { e.cap -= tr; g[e.to][e.rev].cap += tr; return tr; }
            }
        }
        return 0;
    }
    int maxFlow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (int pushed = dfs(s, t, 1e9)) flow += pushed;
        }
        return flow;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    Dinic d(n);
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        edges[i] = {a, b};
        d.addEdge(a, b, 1);
    }
    d.maxFlow(1, n);
    // BFS in residual graph gives S-side of minimum cut
    d.bfs(1, n);
    vector<pair<int, int>> cut;
    for (auto &[a, b] : edges) {
        if ((d.lvl[a] != -1) != (d.lvl[b] != -1)) cut.push_back({a, b});
    }
    cout << cut.size() << "\n";
    for (auto &[a, b] : cut) cout << a << " " << b << "\n";
    return 0;
}
