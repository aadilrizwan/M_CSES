// Problem: Distinct Values Queries II
// Problem Link: https://cses.fi/problemset/task/3356
// Approach: Maintain previous occurrence of each index with per-value sets and a max segment tree; [a, b] is all distinct iff max prev in [a, b] < a.
// TC: O((n + q) log(n + q))
// SC: O(n + q)

#include <bits/stdc++.h>
using namespace std;

struct MaxSeg {
    int sz = 1;
    vector<int> t;
    MaxSeg(int n) {
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, 0);
    }
    void setVal(int idx, int val) {
        int p = sz + idx - 1;
        t[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) t[p] = max(t[2 * p], t[2 * p + 1]);
    }
    int query(int l, int r) {
        int res = 0;
        for (l += sz - 1, r += sz - 1; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, t[l++]);
            if (!(r & 1)) res = max(res, t[r--]);
        }
        return res;
    }
};

struct Query {
    int type, a, b;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> x(n + 1), coords;
    coords.reserve(n + q);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        coords.push_back(x[i]);
    }
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        cin >> qs[i].type >> qs[i].a >> qs[i].b;
        if (qs[i].type == 1) coords.push_back(qs[i].b);
    }
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    auto cid = [&](int v) {
        return (int)(lower_bound(coords.begin(), coords.end(), v) - coords.begin());
    };

    vector<set<int>> pos(coords.size());
    MaxSeg seg(n);
    for (int i = 1; i <= n; i++) {
        x[i] = cid(x[i]);
        auto& s = pos[x[i]];
        int pr = s.empty() ? 0 : *s.rbegin();
        seg.setVal(i, pr);
        s.insert(i);
    }

    for (const auto& qu : qs) {
        if (qu.type == 1) {
            int k = qu.a, u = cid(qu.b);
            if (x[k] == u) continue;

            // Remove k from old value set
            auto& oldSet = pos[x[k]];
            auto it = oldSet.find(k);
            int pr = (it == oldSet.begin()) ? 0 : *prev(it);
            auto nit = next(it);
            if (nit != oldSet.end()) seg.setVal(*nit, pr);
            oldSet.erase(it);

            // Insert k into new value set
            x[k] = u;
            auto& newSet = pos[u];
            auto [ins, ok] = newSet.insert(k);
            int npr = (ins == newSet.begin()) ? 0 : *prev(ins);
            seg.setVal(k, npr);
            auto nnit = next(ins);
            if (nnit != newSet.end()) seg.setVal(*nnit, k);
        } else {
            cout << (seg.query(qu.a, qu.b) < qu.a ? "YES\n" : "NO\n");
        }
    }
    return 0;
}
