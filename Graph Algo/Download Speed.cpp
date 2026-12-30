// Problem: Download Speed
// Problem Link: https://cses.fi/problemset/task/1694
// Approach: Dinic's maximum flow algorithm from node 1 to node n.
// TC: O(V^2 * E)
// SC: O(V + E)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Dinic {
    struct Edge { int to, rev; ll cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> lvl, ptr;
    Dinic(int n) : n(n), g(n + 1), lvl(n + 1), ptr(n + 1) {}
    void addEdge(int u, int v, ll cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);
        queue<int> q;
        lvl[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) {
                if (e.cap > 0 && lvl[e.to] == -1) {
                    lvl[e.to] = lvl[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return lvl[t] != -1;
    }
    ll dfs(int u, int t, ll pushed) {
        if (!pushed || u == t) return pushed;
        for (int &i = ptr[u]; i < (int)g[u].size(); i++) {
            auto &e = g[u][i];
            if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) {
                ll tr = dfs(e.to, t, min(pushed, e.cap));
                if (tr) {
                    e.cap -= tr;
                    g[e.to][e.rev].cap += tr;
                    return tr;
                }
            }
        }
        return 0;
    }
    ll maxFlow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (ll pushed = dfs(s, t, 4e18)) flow += pushed;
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
        int a, b; ll c; cin >> a >> b >> c;
        d.addEdge(a, b, c);
    }
    cout << d.maxFlow(1, n) << "\n";
    return 0;
}
