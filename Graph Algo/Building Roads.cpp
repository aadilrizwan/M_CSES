// Problem: Building Roads
// Problem Link: https://cses.fi/problemset/task/1666
// Approach: DSU to find connected component representatives and chain them with k-1 edges.
// TC: O((n + m) * alpha(n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        dsu.unite(a, b);
    }
    vector<int> reps;
    for (int i = 1; i <= n; i++) {
        if (dsu.find(i) == i) reps.push_back(i);
    }
    cout << reps.size() - 1 << "\n";
    for (size_t i = 1; i < reps.size(); i++) {
        cout << reps[i - 1] << " " << reps[i] << "\n";
    }
    return 0;
}
