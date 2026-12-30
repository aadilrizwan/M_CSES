// Problem: Lines and Queries II
// Problem Link: https://cses.fi/problemset/task/3430
// Approach: Online Range-Insert Max Li Chao Tree supporting line segments on [l, r]
// TC: O(n log^2 X)
// SC: O(X)

#include <bits/stdc++.h>
using namespace std;

const int MAX_X = 100000;
const long long NEG_INF = -(1LL << 60);

struct Line {
    long long a = 0, b = NEG_INF;
    long long eval(long long x) const { return b == NEG_INF ? NEG_INF : a * x + b; }
};

Line tree[4 * (MAX_X + 5)];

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

long long query(int node, int l, int r, int x) {
    long long res = tree[node].eval(x);
    if (l == r) return res;
    int mid = (l + r) >> 1;
    if (x <= mid) return max(res, query(node << 1, l, mid, x));
    return max(res, query(node << 1 | 1, mid + 1, r, x));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        int type;
        cin >> type;
        if (type == 1) {
            long long a, b;
            int l, r;
            cin >> a >> b >> l >> r;
            add_seg(1, 0, MAX_X, l, r, {a, b});
        } else {
            int x;
            cin >> x;
            long long v = query(1, 0, MAX_X, x);
            if (v == NEG_INF) cout << "NO\n";
            else cout << v << '\n';
        }
    }
    return 0;
}
