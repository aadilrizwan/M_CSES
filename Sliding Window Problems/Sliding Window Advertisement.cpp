// Problem: Sliding Window Advertisement
// Problem Link: https://cses.fi/problemset/task/3227
// Approach: Monotonic stack spans + range-max segtree for plateaus + Li Chao segment tree for ramps.
// TC: O(n log^2 n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m, b;
    long long eval(long long x) const { return m * x + b; }
};

struct LiChaoSeg {
    int n;
    vector<Line> tree;

    LiChaoSeg(int n) : n(n), tree(4 * max(1, n) + 4, {0, 0}) {}

    void push_line(int v, int l, int r, Line nw) {
        while (true) {
            int mid = (l + r) >> 1;
            bool left_better = nw.eval(l) > tree[v].eval(l);
            bool mid_better = nw.eval(mid) > tree[v].eval(mid);
            if (mid_better) swap(tree[v], nw);
            if (l == r) break;
            bool right_better = nw.eval(r) > tree[v].eval(r);
            if (left_better != mid_better) {
                v = v << 1;
                r = mid;
            } else if (right_better) {
                v = (v << 1) | 1;
                l = mid + 1;
            } else {
                break;
            }
        }
    }

    void add_seg(int v, int l, int r, int ql, int qr, Line nw) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            push_line(v, l, r, nw);
            return;
        }
        int mid = (l + r) >> 1;
        if (ql <= mid) add_seg(v << 1, l, mid, ql, qr, nw);
        if (qr > mid) add_seg((v << 1) | 1, mid + 1, r, ql, qr, nw);
    }

    void add_seg(int ql, int qr, Line nw) {
        ql = max(ql, 1);
        qr = min(qr, n);
        if (ql > qr) return;
        add_seg(1, 1, n, ql, qr, nw);
    }

    long long query(int pos) const {
        int v = 1, l = 1, r = n;
        long long res = 0;
        while (true) {
            res = max(res, tree[v].eval(pos));
            if (l == r) break;
            int mid = (l + r) >> 1;
            if (pos <= mid) {
                v = v << 1;
                r = mid;
            } else {
                v = (v << 1) | 1;
                l = mid + 1;
            }
        }
        return res;
    }
};

static void apply_pass(const vector<long long>& h, int n, int k, int m,
                       vector<long long>& ans, bool rev) {
    vector<int> L(n + 1), R(n + 1);
    vector<int> st;
    st.reserve(n);

    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        L[i] = st.empty() ? 1 : st.back() + 1;
        st.push_back(i);
    }
    st.clear();
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        R[i] = st.empty() ? n : st.back() - 1;
        st.push_back(i);
    }

    // Iterative range-max segment tree for constant plateaus (only on first pass)
    if (!rev) {
        vector<long long> seg(2 * m, 0);
        for (int i = 1; i <= n; ++i) {
            int l = L[i], r = R[i];
            int p1 = min(l, r - k + 1);
            int p2 = max(l, r - k + 1);
            int ql = max(1, p1), qr = min(m, p2);
            if (ql <= qr) {
                long long val = h[i] * min(k, r - l + 1);
                int a = ql - 1 + m, b = qr + m;
                for (; a < b; a >>= 1, b >>= 1) {
                    if (a & 1) { seg[a] = max(seg[a], val); ++a; }
                    if (b & 1) { --b; seg[b] = max(seg[b], val); }
                }
            }
        }
        for (int i = 1; i <= m; ++i) {
            long long val = 0;
            for (int p = i - 1 + m; p > 0; p >>= 1) val = max(val, seg[p]);
            ans[i] = max(ans[i], val);
        }
    }

    // Li Chao segment tree for increasing ramp: h[i] * (s + k - L[i])
    LiChaoSeg lc(m);
    for (int i = 1; i <= n; ++i) {
        int l = L[i], r = R[i];
        int p1 = min(l, r - k + 1);
        int ql = l - k + 1;
        int qr = p1;
        if (ql <= qr) {
            lc.add_seg(ql, qr, {h[i], h[i] * (long long)(k - l)});
        }
    }
    for (int s = 1; s <= m; ++s) {
        int idx = rev ? (m + 1 - s) : s;
        ans[idx] = max(ans[idx], lc.query(s));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<long long> h(n + 1);
    for (int i = 1; i <= n; ++i) cin >> h[i];

    int m = n - k + 1;
    vector<long long> ans(m + 1, 0);

    apply_pass(h, n, k, m, ans, false);
    reverse(h.begin() + 1, h.end());
    apply_pass(h, n, k, m, ans, true);

    for (int i = 1; i <= m; ++i) {
        if (i > 1) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
