// Problem: Two Stacks Sorting
// Problem Link: https://cses.fi/problemset/task/2402
// Approach: 2-color the conflict graph (edge between i < j iff a[i] < a[j] and some k > j has a[k] < a[i]) via BFS using a max-value segtree over indices and a min-index segtree over values, then verify by simulating both stacks.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct MaxValSeg {
    int sz;
    vector<pair<int, int>> t; // (val, idx)
    MaxValSeg(int n, const vector<int>& a) {
        sz = 1;
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, {0, -1});
        for (int i = 0; i < n; i++) t[sz + i] = {a[i], i};
        for (int i = sz - 1; i >= 1; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    }
    void remove(int i) {
        i += sz;
        t[i] = {0, -1};
        for (i >>= 1; i >= 1; i >>= 1) t[i] = max(t[2 * i], t[2 * i + 1]);
    }
    pair<int, int> query(int l, int r) {
        pair<int, int> res = {0, -1};
        for (l += sz, r += sz; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, t[l++]);
            if (!(r & 1)) res = max(res, t[r--]);
        }
        return res;
    }
};

struct MinPosSeg {
    int sz;
    int inf;
    vector<pair<int, int>> t; // (pos, val)
    MinPosSeg(int n, const vector<int>& pos) : inf(n + 1) {
        sz = 1;
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, {inf, -1});
        for (int v = 1; v <= n; v++) t[sz + v - 1] = {pos[v], v};
        for (int i = sz - 1; i >= 1; i--) t[i] = min(t[2 * i], t[2 * i + 1]);
    }
    void remove(int v) {
        int i = sz + v - 1;
        t[i] = {inf, -1};
        for (i >>= 1; i >= 1; i >>= 1) t[i] = min(t[2 * i], t[2 * i + 1]);
    }
    pair<int, int> query(int vl, int vr) {
        pair<int, int> res = {inf, -1};
        if (vl > vr) return res;
        int l = vl - 1 + sz, r = vr - 1 + sz;
        for (; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = min(res, t[l++]);
            if (!(r & 1)) res = min(res, t[r--]);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), pos(n + 1);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }

    vector<int> suff_min(n);
    suff_min[n - 1] = n + 1;
    for (int i = n - 2; i >= 0; i--) {
        suff_min[i] = min(suff_min[i + 1], a[i + 1]);
    }

    vector<int> r_lim(n);
    for (int i = 0; i < n; i++) {
        r_lim[i] = (int)(lower_bound(suff_min.begin(), suff_min.end(), a[i]) - suff_min.begin()) - 1;
    }

    MaxValSeg segMax(n, a);
    MinPosSeg segMin(n, pos);
    vector<int> col(n, -1);
    queue<int> q;

    for (int s = 0; s < n; s++) {
        if (col[s] != -1) continue;
        col[s] = 0;
        segMax.remove(s);
        segMin.remove(a[s]);
        q.push(s);
        while (!q.empty()) {
            int i = q.front();
            q.pop();
            int nc = col[i] ^ 1;
            // Forward edges: j in (i, r_lim[i]] with a[j] > a[i]
            if (i + 1 <= r_lim[i]) {
                while (true) {
                    auto [val, j] = segMax.query(i + 1, r_lim[i]);
                    if (val <= a[i]) break;
                    col[j] = nc;
                    segMax.remove(j);
                    segMin.remove(val);
                    q.push(j);
                }
            }
            // Backward edges: j < i with suff_min[i] < a[j] < a[i]
            int vl = suff_min[i] + 1, vr = a[i] - 1;
            if (vl <= vr) {
                while (true) {
                    auto [j, val] = segMin.query(vl, vr);
                    if (j >= i) break;
                    col[j] = nc;
                    segMax.remove(j);
                    segMin.remove(val);
                    q.push(j);
                }
            }
        }
    }

    // Verify by simulating the two stacks
    stack<int> st[2];
    int want = 1;
    for (int i = 0; i < n; i++) {
        int c = col[i];
        st[c].push(a[i]);
        while (true) {
            if (!st[0].empty() && st[0].top() == want) {
                st[0].pop();
                want++;
            } else if (!st[1].empty() && st[1].top() == want) {
                st[1].pop();
                want++;
            } else {
                break;
            }
        }
    }

    if (want != n + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int i = 0; i < n; i++) {
        if (i) cout << ' ';
        cout << col[i] + 1;
    }
    cout << '\n';
    return 0;
}
