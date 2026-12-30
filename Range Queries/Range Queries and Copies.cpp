// Problem: Range Queries and Copies
// Problem Link: https://cses.fi/problemset/task/1737
// Approach: Persistent segment tree using a static node pool for O(log n) point updates, range sums, and O(1) array copies.
// TC: O((n + q) log n)
// SC: O(n + q log n)

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int MAXNODES = 5000005;

int lc[MAXNODES], rc[MAXNODES], nodeCnt = 0;
long long seg[MAXNODES], arr[MAXN];

int newNode(int l, int r, long long s) {
    int id = ++nodeCnt;
    lc[id] = l;
    rc[id] = r;
    seg[id] = s;
    return id;
}

int build(int l, int r) {
    if (l == r) return newNode(0, 0, arr[l]);
    int mid = (l + r) >> 1;
    int leftId = build(l, mid);
    int rightId = build(mid + 1, r);
    return newNode(leftId, rightId, seg[leftId] + seg[rightId]);
}

int update(int prev, int l, int r, int pos, long long val) {
    if (l == r) return newNode(0, 0, val);
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        int leftId = update(lc[prev], l, mid, pos, val);
        return newNode(leftId, rc[prev], seg[leftId] + seg[rc[prev]]);
    } else {
        int rightId = update(rc[prev], mid + 1, r, pos, val);
        return newNode(lc[prev], rightId, seg[lc[prev]] + seg[rightId]);
    }
}

long long query(int node, int l, int r, int ql, int qr) {
    if (!node || ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return seg[node];
    int mid = (l + r) >> 1;
    return query(lc[node], l, mid, ql, qr) + query(rc[node], mid + 1, r, ql, qr);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> arr[i];
    vector<int> roots;
    roots.reserve(q + 1);
    roots.push_back(build(1, n));
    while (q--) {
        int type, k; cin >> type >> k;
        if (type == 1) {
            int a; long long x; cin >> a >> x;
            roots[k - 1] = update(roots[k - 1], 1, n, a, x);
        } else if (type == 2) {
            int a, b; cin >> a >> b;
            cout << query(roots[k - 1], 1, n, a, b) << '\n';
        } else {
            roots.push_back(roots[k - 1]);
        }
    }
    return 0;
}
