// Problem: Monster Game II
// Problem Link: https://cses.fi/problemset/task/2085
// Approach: Li Chao tree over coordinate-compressed monster strengths s_i supporting arbitrary slopes f_i and queries s_i.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

static constexpr long long INF = 4e18;

struct Line {
    long long m, b;
    long long eval(long long x) const { return m * x + b; }
};

struct LiChao {
    int n;
    vector<long long> xs;
    vector<Line> seg;

    LiChao(const vector<long long>& coords) : n((int)coords.size()), xs(coords), seg(4 * max(1, n), {0, INF}) {}

    void add(int idx, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool lef = nw.eval(xs[l]) < seg[idx].eval(xs[l]);
        bool mi = nw.eval(xs[mid]) < seg[idx].eval(xs[mid]);
        if (mi) swap(seg[idx], nw);
        if (l == r) return;
        if (lef != mi) add(idx << 1, l, mid, nw);
        else add(idx << 1 | 1, mid + 1, r, nw);
    }

    void add_line(Line nw) { add(1, 0, n - 1, nw); }

    long long query(int idx, int l, int r, int pos) const {
        long long res = seg[idx].eval(xs[pos]);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (pos <= mid) return min(res, query(idx << 1, l, mid, pos));
        return min(res, query(idx << 1 | 1, mid + 1, r, pos));
    }

    long long get_min(int pos) const { return query(1, 0, n - 1, pos); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> s(n), f(n);
    for (int i = 0; i < n; i++) cin >> s[i];
    for (int i = 0; i < n; i++) cin >> f[i];

    vector<long long> coords = s;
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    LiChao lc(coords);
    lc.add_line({x, 0});

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int pos = (int)(lower_bound(coords.begin(), coords.end(), s[i]) - coords.begin());
        long long dp = lc.get_min(pos);
        if (i == n - 1) ans = dp;
        lc.add_line({f[i], dp});
    }

    cout << ans << '\n';
    return 0;
}
