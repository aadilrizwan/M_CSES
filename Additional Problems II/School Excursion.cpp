// Problem: School Excursion
// Problem Link: https://cses.fi/problemset/task/1706
// Approach: Find connected component sizes with DSU, binary-split identical component sizes, and run bitset subset-sum DP.
// TC: O((n + m) alpha(n) + n sqrt(n) log n / w)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }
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

    int n, m;
    cin >> n >> m;
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a, b);
    }

    vector<int> cnt(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (dsu.find(i) == i) cnt[dsu.sz[i]]++;
    }

    bitset<100001> dp;
    dp[0] = 1;
    for (int w = 1; w <= n; w++) {
        int c = cnt[w];
        for (int p = 1; c > 0; p <<= 1) {
            int take = min(p, c);
            dp |= (dp << (take * w));
            c -= take;
        }
    }

    string out(n, '0');
    for (int i = 1; i <= n; i++) {
        if (dp[i]) out[i - 1] = '1';
    }
    cout << out << '\n';
    return 0;
}
