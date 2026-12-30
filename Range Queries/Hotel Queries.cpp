// Problem: Hotel Queries
// Problem Link: https://cses.fi/problemset/task/1143
// Approach: Segment tree storing maximum free rooms; descend left child first to find the first hotel >= required rooms.
// TC: O((n + m) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int sz;
vector<int> seg;

int findFirst(int node, int l, int r, int need) {
    if (seg[node] < need) return 0;
    if (l == r) return l;
    int mid = (l + r) / 2;
    if (seg[2 * node] >= need) return findFirst(2 * node, l, mid, need);
    return findFirst(2 * node + 1, mid + 1, r, need);
}

void update(int idx, int val) {
    int p = sz + idx - 1;
    seg[p] = val;
    for (p >>= 1; p >= 1; p >>= 1) seg[p] = max(seg[2 * p], seg[2 * p + 1]);
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m; cin >> n >> m;
    sz = 1;
    while (sz < n) sz <<= 1;
    seg.assign(2 * sz, 0);
    for (int i = 1; i <= n; i++) cin >> seg[sz + i - 1];
    for (int i = sz - 1; i >= 1; i--) seg[i] = max(seg[2 * i], seg[2 * i + 1]);
    for (int i = 0; i < m; i++) {
        int r; cin >> r;
        int pos = findFirst(1, 1, sz, r);
        cout << pos << (i + 1 == m ? '\n' : ' ');
        if (pos) update(pos, seg[sz + pos - 1] - r);
    }
    return 0;
}
