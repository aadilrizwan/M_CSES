// Problem: Line Segments Trace I
// Problem Link: https://cses.fi/problemset/task/3427
// Approach: Max Li Chao Tree over integer domain [0, m]
// TC: O((n + m) log m)
// SC: O(m)

#include <bits/stdc++.h>
using namespace std;

const long long NEG_INF = -(1LL << 60);

struct Line {
    long long a = 0, b = NEG_INF;
    long long eval(long long x) const { return a * x + b; }
};

struct LiChao {
    int n;
    vector<Line> tree;
    LiChao(int n) : n(n), tree(4 * (n + 1)) {}

    void add(int node, int l, int r, Line nw) {
        int mid = (l + r) >> 1;
        bool lef = nw.eval(l) > tree[node].eval(l);
        bool md = nw.eval(mid) > tree[node].eval(mid);
        if (md) swap(tree[node], nw);
        if (l == r) return;
        if (lef != md) add(node << 1, l, mid, nw);
        else add(node << 1 | 1, mid + 1, r, nw);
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
        long long y1, y2;
        cin >> y1 >> y2;
        long long a = (y2 - y1) / m;
        long long b = y1;
        lc.add(1, 0, m, {a, b});
    }

    for (int x = 0; x <= m; ++x) {
        if (x) cout << ' ';
        cout << lc.query(1, 0, m, x);
    }
    cout << '\n';
    return 0;
}
