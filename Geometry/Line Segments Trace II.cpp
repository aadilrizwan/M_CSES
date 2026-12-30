// Problem: Line Segments Trace II
// Problem Link: https://cses.fi/problemset/task/3428
// Approach: Range-insert Max Li Chao Tree over integer domain [0, m]
// TC: O(n log^2 m + m log m)
// SC: O(m)

#include <bits/stdc++.h>
using namespace std;

const long long NEG_INF = -(1LL << 60);

struct Line {
    long long a = 0, b = NEG_INF;
    long long eval(long long x) const { return b == NEG_INF ? NEG_INF : a * x + b; }
};

struct LiChao {
    int n;
    vector<Line> tree;
    LiChao(int n) : n(n), tree(4 * (n + 1)) {}

    void add_line(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool lef = nw.eval(l) > tree[node].eval(l);
        bool md = nw.eval(mid) > tree[node].eval(mid);
        if (md) swap(tree[node], nw);
        if (l == r || nw.b == NEG_INF) return;
        if (lef != md) add_line(node << 1, l, mid, nw);
        else add_line(node << 1 | 1, mid + 1, r, nw);
    }

    void add_seg(int node, int l, int r, int ql, int qr, Line nw) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            add_line(node, l, r, nw);
            return;
        }
        int mid = (l + r) >> 1;
        add_seg(node << 1, l, mid, ql, qr, nw);
        add_seg(node << 1 | 1, mid + 1, r, ql, qr, nw);
    }

    long long query(int node, int l, int r, int x) const {
        long long res = tree[node].eval(x);
        if (l == r) return res;
        int mid = (l + r) >> 1;
        if (x <= mid) return max(res, query(node << 1, l, mid, x));
        return max(res, query(node << 1 | 1, mid + 1, r, x));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    LiChao lc(m);
    for (int i = 0; i < n; ++i) {
        int x1, x2;
        long long y1, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        long long a = (y2 - y1) / (x2 - x1);
        long long b = y1 - a * x1;
        lc.add_seg(1, 0, m, x1, x2, {a, b});
    }

    for (int x = 0; x <= m; ++x) {
        if (x) cout << ' ';
        long long v = lc.query(1, 0, m, x);
        cout << (v == NEG_INF ? -1 : v);
    }
    cout << '\n';
    return 0;
}
