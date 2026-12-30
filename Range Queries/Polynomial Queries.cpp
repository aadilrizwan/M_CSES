// Problem: Polynomial Queries
// Problem Link: https://cses.fi/problemset/task/1736
// Approach: Lazy segment tree storing arithmetic progression tags (base, step) for range updates and sum queries.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
long long arr[MAXN];
long long seg[4 * MAXN], lazyBase[4 * MAXN], lazyStep[4 * MAXN];

void build(int node, int l, int r) {
    if (l == r) {
        seg[node] = arr[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    seg[node] = seg[node << 1] + seg[node << 1 | 1];
}

void apply(int node, int l, int r, long long base, long long step) {
    long long len = r - l + 1;
    seg[node] += base * len + step * len * (len - 1) / 2;
    lazyBase[node] += base;
    lazyStep[node] += step;
}

void push(int node, int l, int r) {
    if (lazyBase[node] == 0 && lazyStep[node] == 0) return;
    int mid = (l + r) >> 1;
    long long leftLen = mid - l + 1;
    apply(node << 1, l, mid, lazyBase[node], lazyStep[node]);
    apply(node << 1 | 1, mid + 1, r, lazyBase[node] + lazyStep[node] * leftLen, lazyStep[node]);
    lazyBase[node] = 0;
    lazyStep[node] = 0;
}

void update(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        apply(node, l, r, l - ql + 1, 1);
        return;
    }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr);
    seg[node] = seg[node << 1] + seg[node << 1 | 1];
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[node];
    push(node, l, r);
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += query(node << 1, l, mid, ql, qr);
    if (qr > mid) res += query(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    build(1, 1, n);
    while (q--) {
        int type, a, b; cin >> type >> a >> b;
        if (type == 1) update(1, 1, n, a, b);
        else cout << query(1, 1, n, a, b) << '\n';
    }
    return 0;
}
