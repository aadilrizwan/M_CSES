// Problem: Stack Weights
// Problem Link: https://cses.fi/problemset/task/2425
// Approach: Assign +1 to left stack and -1 to right stack. Because weights are arbitrary strictly increasing positive reals, left is guaranteed heavier iff all suffix sums are >= 0, and right iff all suffix sums are <= 0. Maintain suffix sums with a lazy min/max segment tree.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> mn, mx, lz;

    SegTree(int n) : n(n), mn(4 * n + 4, 0), mx(4 * n + 4, 0), lz(4 * n + 4, 0) {}

    void push(int v) {
        if (lz[v] != 0) {
            int d = lz[v];
            for (int c : {2 * v, 2 * v + 1}) {
                mn[c] += d;
                mx[c] += d;
                lz[c] += d;
            }
            lz[v] = 0;
        }
    }

    void add(int v, int l, int r, int ql, int qr, int d) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) {
            mn[v] += d;
            mx[v] += d;
            lz[v] += d;
            return;
        }
        push(v);
        int mid = (l + r) / 2;
        add(2 * v, l, mid, ql, qr, d);
        add(2 * v + 1, mid + 1, r, ql, qr, d);
        mn[v] = min(mn[2 * v], mn[2 * v + 1]);
        mx[v] = max(mx[2 * v], mx[2 * v + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    SegTree st(n);

    for (int i = 0; i < n; i++) {
        int c, s;
        cin >> c >> s;
        st.add(1, 1, n, 1, c, s == 1 ? 1 : -1);
        if (st.mn[1] >= 0) cout << ">\n";
        else if (st.mx[1] <= 0) cout << "<\n";
        else cout << "?\n";
    }
    return 0;
}
