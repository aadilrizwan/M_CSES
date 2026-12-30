// Problem: Subarray Sum Constraints
// Problem Link: https://cses.fi/problemset/task/3294
// Approach: Express constraints as prefix sum differences p[r] - p[l-1] = s and validate/assign potentials using a weighted DSU; recover x[i] = p[i] - p[i-1].
// TC: O((n + m) * alpha(n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    vector<long long> pot; // p[x] - p[parent[x]]

    DSU(int n) : parent(n), pot(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        int r = find(parent[x]);
        pot[x] += pot[parent[x]];
        parent[x] = r;
        return r;
    }

    // Enforce p[v] - p[u] = w
    bool unite(int u, int v, long long w) {
        int ru = find(u);
        int rv = find(v);
        if (ru == rv) {
            return (pot[v] - pot[u]) == w;
        }
        parent[rv] = ru;
        pot[rv] = pot[u] + w - pot[v];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    DSU dsu(n + 1);
    bool ok = true;

    for (int i = 0; i < m; i++) {
        int l, r;
        long long s;
        cin >> l >> r >> s;
        if (ok && !dsu.unite(l - 1, r, s)) {
            ok = false;
        }
    }

    if (!ok) {
        cout << "NO\n";
        return 0;
    }

    for (int i = 0; i <= n; i++) dsu.find(i);

    cout << "YES\n";
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ' ';
        cout << (dsu.pot[i] - dsu.pot[i - 1]);
    }
    cout << '\n';
    return 0;
}
