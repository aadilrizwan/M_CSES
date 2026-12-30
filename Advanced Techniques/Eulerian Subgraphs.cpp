// Problem: Eulerian Subgraphs
// Problem Link: https://cses.fi/problemset/task/2078
// Approach: The number of Eulerian subgraphs is 2^(m - n + c) = 2^(cycle-closing edges) mod (10^9 + 7), counted via DSU.
// TC: O((n + m) * alpha(n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr int MOD = 1000000007;

struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n + 1), r(n + 1, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    DSU dsu(n);
    int ans = 1;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (!dsu.unite(a, b)) {
            ans *= 2;
            if (ans >= MOD) ans -= MOD;
        }
    }

    cout << ans << '\n';
    return 0;
}
