// Problem: Road Construction
// Problem Link: https://cses.fi/problemset/task/1676
// Approach: DSU tracking component count and maximum component size after each union.
// TC: O((n + m) * alpha(n))
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    vector<int> p(n + 1), sz(n + 1, 1);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int x) { return p[x] == x ? x : p[x] = find(p[x]); };
    int comps = n, maxSz = 1;
    while (m--) {
        int a, b; cin >> a >> b;
        a = find(a); b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a;
            sz[a] += sz[b];
            comps--;
            maxSz = max(maxSz, sz[a]);
        }
        cout << comps << " " << maxSz << "\n";
    }
    return 0;
}
