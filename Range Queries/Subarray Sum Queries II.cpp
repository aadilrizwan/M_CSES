// Problem: Subarray Sum Queries II
// Problem Link: https://cses.fi/problemset/task/3226
// Approach: Iterative segment tree storing total sum, max prefix, max suffix, and max subarray sum; answer range queries [a, b].
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum = 0, pref = 0, suff = 0, best = 0;
};

Node makeLeaf(long long x) {
    long long p = max(0LL, x);
    return {x, p, p, p};
}

Node mergeNode(const Node& a, const Node& b) {
    Node res;
    res.sum = a.sum + b.sum;
    res.pref = max(a.pref, a.sum + b.pref);
    res.suff = max(b.suff, b.sum + a.suff);
    res.best = max({a.best, b.best, a.suff + b.pref});
    return res;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    int sz = 1;
    while (sz < n) sz <<= 1;
    vector<Node> seg(2 * sz);
    for (int i = 0; i < n; i++) {
        long long x; cin >> x;
        seg[sz + i] = makeLeaf(x);
    }
    for (int i = sz - 1; i >= 1; i--) seg[i] = mergeNode(seg[2 * i], seg[2 * i + 1]);
    while (q--) {
        int a, b; cin >> a >> b;
        Node leftRes, rightRes;
        int l = sz + a - 1, r = sz + b - 1;
        while (l <= r) {
            if (l & 1) leftRes = mergeNode(leftRes, seg[l++]);
            if (!(r & 1)) rightRes = mergeNode(seg[r--], rightRes);
            l >>= 1;
            r >>= 1;
        }
        cout << max(0LL, mergeNode(leftRes, rightRes).best) << '\n';
    }
    return 0;
}
