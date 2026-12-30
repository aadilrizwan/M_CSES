// Problem: New Roads Queries
// Problem Link: https://cses.fi/problemset/task/2101
// Approach: Union-by-size DSU without path compression recording edge addition time; answer queries by climbing the smaller-weight node until meeting.
// TC: O((n + m + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<int> p(n + 1), sz(n + 1, 1), w(n + 1, INF);
    iota(p.begin(), p.end(), 0);

    auto find_root = [&](int x) {
        while (p[x] != x) x = p[x];
        return x;
    };

    for (int day = 1; day <= m; day++) {
        int a, b;
        cin >> a >> b;
        a = find_root(a);
        b = find_root(b);
        if (a == b) continue;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        w[b] = day;
        sz[a] += sz[b];
    }

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        if (a == b) {
            cout << 0 << '\n';
            continue;
        }
        int ans = 0;
        while (a != b) {
            if (w[a] == INF && w[b] == INF) {
                ans = -1;
                break;
            }
            if (w[a] < w[b]) {
                ans = w[a];
                a = p[a];
            } else {
                ans = w[b];
                b = p[b];
            }
        }
        cout << ans << '\n';
    }

    return 0;
}
