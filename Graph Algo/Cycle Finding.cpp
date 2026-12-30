// Problem: Cycle Finding
// Problem Link: https://cses.fi/problemset/task/1197
// Approach: Bellman-Ford starting all distances at 0 (virtual super-source) to detect any negative cycle, walk back n steps to enter the cycle, and print it.
// TC: O(n * m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Edge { int u, v; ll w; };

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; i++) cin >> edges[i].u >> edges[i].v >> edges[i].w;
    vector<ll> dist(n + 1, 0);
    vector<int> par(n + 1, -1);
    int x = -1;
    for (int i = 0; i < n; i++) {
        x = -1;
        for (auto &e : edges) {
            if (dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                par[e.v] = e.u;
                x = e.v;
            }
        }
    }
    if (x == -1) {
        cout << "NO\n";
        return 0;
    }
    // Step back n times to guarantee landing inside the negative cycle
    for (int i = 0; i < n; i++) x = par[x];
    vector<int> cyc;
    for (int v = x; ; v = par[v]) {
        cyc.push_back(v);
        if (v == x && cyc.size() > 1) break;
    }
    reverse(cyc.begin(), cyc.end());
    cout << "YES\n";
    for (size_t i = 0; i < cyc.size(); i++) {
        cout << cyc[i] << (i + 1 == cyc.size() ? '\n' : ' ');
    }
    return 0;
}
