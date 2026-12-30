// Problem: Network Breakdown
// Problem Link: https://cses.fi/problemset/task/1677
// Approach: Process edge removals offline in reverse order using DSU
// TC: O((m + k) log m)
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    int comps;
    DSU(int n) : p(n + 1), sz(n + 1, 1), comps(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        comps--;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        edges[i] = {a, b};
    }

    vector<pair<int, int>> broken(k);
    vector<pair<int, int>> brokenSorted(k);
    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        broken[i] = brokenSorted[i] = {a, b};
    }
    sort(brokenSorted.begin(), brokenSorted.end());

    DSU dsu(n);
    for (const auto& e : edges) {
        if (!binary_search(brokenSorted.begin(), brokenSorted.end(), e)) {
            dsu.unite(e.first, e.second);
        }
    }

    vector<int> ans(k);
    for (int i = k - 1; i >= 0; i--) {
        ans[i] = dsu.comps;
        dsu.unite(broken[i].first, broken[i].second);
    }

    for (int i = 0; i < k; i++) {
        cout << ans[i] << (i + 1 == k ? '\n' : ' ');
    }
    return 0;
}
