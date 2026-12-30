// Problem: MST Edge Set Check
// Problem Link: https://cses.fi/problemset/task/3408
// Approach: Group query edges by weight; check acyclicity per query on Kruskal-contracted components
// TC: O((m + sum_k) log m)
// SC: O(n + m + q)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    struct Edge {
        int u, v, w;
    };
    vector<Edge> edges(m + 1);
    vector<int> order(m);
    for (int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        order[i - 1] = i;
    }
    sort(order.begin(), order.end(), [&](int a, int b) {
        return edges[a].w < edges[b].w;
    });

    struct QueryEdge {
        int w, qid, eid;
    };
    vector<QueryEdge> qedges;
    for (int i = 0; i < q; i++) {
        int k;
        cin >> k;
        for (int j = 0; j < k; j++) {
            int eid;
            cin >> eid;
            qedges.push_back({edges[eid].w, i, eid});
        }
    }
    sort(qedges.begin(), qedges.end(), [](const QueryEdge& a, const QueryEdge& b) {
        if (a.w != b.w) return a.w < b.w;
        return a.qid < b.qid;
    });

    DSU dsu(n);
    vector<char> ans(q, 1);
    vector<int> tp(n + 1, 0), tsz(n + 1, 0), touched;
    auto tfind = [&](auto&& self, int x) -> int {
        if (!tp[x]) {
            tp[x] = x;
            tsz[x] = 1;
            touched.push_back(x);
            return x;
        }
        return tp[x] == x ? x : tp[x] = self(self, tp[x]);
    };

    int ei = 0, qi = 0;
    int qm = (int)qedges.size();
    while (ei < m) {
        int w = edges[order[ei]].w;
        while (qi < qm && qedges[qi].w == w) {
            int curQ = qedges[qi].qid;
            int qj = qi;
            while (qj < qm && qedges[qj].w == w && qedges[qj].qid == curQ) qj++;
            if (ans[curQ]) {
                for (int k = qi; k < qj; k++) {
                    int eid = qedges[k].eid;
                    int a = tfind(tfind, dsu.find(edges[eid].u));
                    int b = tfind(tfind, dsu.find(edges[eid].v));
                    if (a == b) {
                        ans[curQ] = 0;
                        break;
                    }
                    if (tsz[a] < tsz[b]) swap(a, b);
                    tp[b] = a;
                    tsz[a] += tsz[b];
                }
                for (int x : touched) tp[x] = 0;
                touched.clear();
            }
            qi = qj;
        }
        while (ei < m && edges[order[ei]].w == w) {
            dsu.unite(edges[order[ei]].u, edges[order[ei]].v);
            ei++;
        }
    }

    for (int i = 0; i < q; i++) {
        cout << (ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
