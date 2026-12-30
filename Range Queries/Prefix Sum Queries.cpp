// Problem: Prefix Sum Queries
// Problem Link: https://cses.fi/problemset/task/2166
// Approach: Iterative segment tree storing {total sum, maximum prefix sum} for each interval.
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum = 0;
    long long pref = 0;
};

Node mergeNode(const Node& a, const Node& b) {
    return {a.sum + b.sum, max(a.pref, a.sum + b.pref)};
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
        seg[sz + i] = {x, max(0LL, x)};
    }
    for (int i = sz - 1; i >= 1; i--) {
        seg[i] = mergeNode(seg[2 * i], seg[2 * i + 1]);
    }
    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int k; long long u; cin >> k >> u;
            int p = sz + k - 1;
            seg[p] = {u, max(0LL, u)};
            for (p >>= 1; p >= 1; p >>= 1) {
                seg[p] = mergeNode(seg[2 * p], seg[2 * p + 1]);
            }
        } else {
            int a, b; cin >> a >> b;
            Node leftRes, rightRes;
            int l = sz + a - 1, r = sz + b - 1;
            while (l <= r) {
                if (l & 1) leftRes = mergeNode(leftRes, seg[l++]);
                if (!(r & 1)) rightRes = mergeNode(seg[r--], rightRes);
                l >>= 1;
                r >>= 1;
            }
            cout << max(0LL, mergeNode(leftRes, rightRes).pref) << '\n';
        }
    }
    return 0;
}
