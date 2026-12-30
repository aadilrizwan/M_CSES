// Problem: Distinct Routes
// Problem Link: https://cses.fi/problemset/task/1711
// Approach: Unit-capacity Dinic's max-flow to find max edge-disjoint paths, then DFS along saturated original edges to extract each path.
// TC: O(E * sqrt(V)) typical for unit graphs
// SC: O(V + E)

#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge { int to, rev, cap; bool orig; };
    int n;
    vector<vector<Edge>> g;
    vector<int> lvl, ptr;
    Dinic(int n) : n(n), g(n + 1), lvl(n + 1), ptr(n + 1) {}
    void addEdge(int u, int v, int cap) {
        g[u].push_back({v, (int)g[v].size(), cap, true});
        g[v].push_back({u, (int)g[u].size() - 1, 0, false});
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
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        d.addEdge(a, b, 1);
    }
    int k = d.maxFlow(1, n);
    cout << k << "\n";
    for (int p = 0; p < k; p++) {
        vector<int> path;
        int u = 1;
        path.push_back(u);
        while (u != n) {
            for (auto &e : d.g[u]) {
                if (e.orig && e.cap == 0) {
                    e.cap = 1; // mark edge consumed
                    u = e.to;
                    path.push_back(u);
                    break;
                }
            }
        }
        cout << path.size() << "\n";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i] << (i + 1 == path.size() ? '\n' : ' ');
        }
    }
    return 0;
}
