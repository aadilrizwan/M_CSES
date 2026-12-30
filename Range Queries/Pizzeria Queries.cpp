// Problem: Pizzeria Queries
// Problem Link: https://cses.fi/problemset/task/2206
// Approach: Two min segment trees storing p[i] - i (for left orders) and p[i] + i (for right orders).
// TC: O((n + q) log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

const long long INF = (long long)4e18;

struct MinSeg {
    int sz = 1;
    vector<long long> t;
    MinSeg(int n) {
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, INF);
    }
    void setVal(int idx, long long val) {
        int p = sz + idx - 1;
        t[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) t[p] = min(t[2 * p], t[2 * p + 1]);
    }
    long long query(int l, int r) {
        long long res = INF;
        for (l += sz - 1, r += sz - 1; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, t[l++]);
            if (!(r & 1)) res = min(res, t[r--]);
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    MinSeg leftTree(n), rightTree(n);
    for (int i = 1; i <= n; i++) {
        long long p; cin >> p;
        leftTree.setVal(i, p - i);
        rightTree.setVal(i, p + i);
    }
    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int k; long long x; cin >> k >> x;
            leftTree.setVal(k, x - k);
            rightTree.setVal(k, x + k);
        } else {
            int k; cin >> k;
            long long ans = min(leftTree.query(1, k) + k, rightTree.query(k, n) - k);
            cout << ans << '\n';
        }
    }
    return 0;
}
