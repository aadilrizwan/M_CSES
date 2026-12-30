// Problem: Range Updates and Sums
// Problem Link: https://cses.fi/problemset/task/1735
// Approach: Lazy segment tree maintaining both range assignment and range addition tags, with assignment taking priority and absorbing subsequent additions.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
long long arr[MAXN];
long long seg[4 * MAXN], setVal[4 * MAXN], addVal[4 * MAXN];
bool hasSet[4 * MAXN];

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

void applySet(int node, int l, int r, long long val) {
    seg[node] = val * (r - l + 1);
    hasSet[node] = true;
    setVal[node] = val;
    addVal[node] = 0;
}

void applyAdd(int node, int l, int r, long long val) {
    seg[node] += val * (r - l + 1);
    if (hasSet[node]) setVal[node] += val;
    else addVal[node] += val;
}

void push(int node, int l, int r) {
    int mid = (l + r) >> 1;
    if (hasSet[node]) {
        applySet(node << 1, l, mid, setVal[node]);
        applySet(node << 1 | 1, mid + 1, r, setVal[node]);
        hasSet[node] = false;
        setVal[node] = 0;
    } else if (addVal[node] != 0) {
        applyAdd(node << 1, l, mid, addVal[node]);
        applyAdd(node << 1 | 1, mid + 1, r, addVal[node]);
        addVal[node] = 0;
    }
}

void updateAdd(int node, int l, int r, int ql, int qr, long long val) {
    if (ql <= l && r <= qr) {
        applyAdd(node, l, r, val);
        return;
    }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) updateAdd(node << 1, l, mid, ql, qr, val);
    if (qr > mid) updateAdd(node << 1 | 1, mid + 1, r, ql, qr, val);
    seg[node] = seg[node << 1] + seg[node << 1 | 1];
}

void updateSet(int node, int l, int r, int ql, int qr, long long val) {
    if (ql <= l && r <= qr) {
        applySet(node, l, r, val);
        return;
    }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) updateSet(node << 1, l, mid, ql, qr, val);
    if (qr > mid) updateSet(node << 1 | 1, mid + 1, r, ql, qr, val);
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
        if (type == 1) {
            long long x; cin >> x;
            updateAdd(1, 1, n, a, b, x);
        } else if (type == 2) {
            long long x; cin >> x;
            updateSet(1, 1, n, a, b, x);
        } else {
            cout << query(1, 1, n, a, b) << '\n';
        }
    }
    return 0;
}
