// Problem: Stick Difference
// Problem Link: https://cses.fi/problemset/task/3401
// Approach: Run two greedy sweeps (minimizing max ceil(a_i/p_i) and maximizing min floor(a_i/(p_i+1))) tracking valid cut intervals [t, high(L_t)-n] and [low(H_t)-n, t] with range-min segment tree updates.
// TC: O((n + m) log(n + m))
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int sz;
    vector<long long> t;
    SegTree(int m) {
        sz = 1;
        while (sz <= m) sz <<= 1;
        t.assign(2 * sz, LLONG_MAX);
    }
    void update(int l, int r, long long val) {
        if (l > r) return;
        for (l += sz, r += sz; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) {
                t[l] = min(t[l], val);
                l++;
            }
            if (!(r & 1)) {
                t[r] = min(t[r], val);
                r--;
            }
        }
    }
    long long get(int i) {
        long long res = LLONG_MAX;
        for (i += sz; i > 0; i >>= 1) res = min(res, t[i]);
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    long long init_min = LLONG_MAX, init_max = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        init_min = min(init_min, a[i]);
        init_max = max(init_max, a[i]);
    }

    auto ceil_div = [](long long x, long long p) {
        return (x + p - 1) / p;
    };

    SegTree seg(m);

    // Sweep 1: maximize progress reducing max ceil(a_i/p_i) (tie-break max next_lo),
    // updating interval [max(1, t), min(m, high(L_t) - n)]
    {
        vector<long long> p(n, 1), q(n, 1);
        using T1 = tuple<long long, long long, int>;
        priority_queue<T1> pq;
        priority_queue<pair<long long, int>> hq;
        for (int i = 0; i < n; i++) {
            if (a[i] > 1) {
                pq.push({ceil_div(a[i], 1), a[i] / 2, i});
                hq.push({a[i] / 2, i});
            }
        }
        long long sum_q = n;
        long long cur_min = init_min;

        for (int t = 0; t <= m; t++) {
            long long cur_max = pq.empty() ? 1 : get<0>(pq.top());
            while (!hq.empty() && sum_q < n + m && hq.top().first >= cur_min) {
                int i = hq.top().second;
                hq.pop();
                q[i]++;
                sum_q++;
                if (q[i] < a[i]) hq.push({a[i] / (q[i] + 1), i});
            }
            int l = max(1, t);
            int r = (int)min<long long>(m, sum_q - n);
            seg.update(l, r, cur_max - cur_min);

            if (t < m && !pq.empty()) {
                int i = get<2>(pq.top());
                pq.pop();
                p[i]++;
                cur_min = min(cur_min, a[i] / p[i]);
                if (p[i] < a[i]) {
                    pq.push({ceil_div(a[i], p[i]), a[i] / (p[i] + 1), i});
                }
            }
        }
    }

    // Sweep 2: maximize progress keeping min floor(a_i/p_i) high (tie-break max hi),
    // updating interval [max(1, low(H_t) - n), min(m, t)]
    {
        vector<long long> p(n, 1), r_cnt(n, 1);
        using T2 = tuple<long long, long long, int>;
        priority_queue<T2> pq;
        priority_queue<pair<long long, int>> hi_pq;
        priority_queue<pair<long long, int>> hr;
        for (int i = 0; i < n; i++) {
            hi_pq.push({ceil_div(a[i], 1), i});
            if (a[i] > 1) {
                pq.push({a[i] / 2, ceil_div(a[i], 1), i});
                hr.push({ceil_div(a[i], 1), i});
            }
        }
        long long sum_r = n;
        long long cur_min = init_min;

        for (int t = 0; t <= m; t++) {
            while (!hi_pq.empty()) {
                auto [h, i] = hi_pq.top();
                if (h == ceil_div(a[i], p[i])) break;
                hi_pq.pop();
            }
            long long cur_max = hi_pq.empty() ? 1 : hi_pq.top().first;
            while (!hr.empty() && sum_r < n + m && hr.top().first > cur_max) {
                int i = hr.top().second;
                hr.pop();
                r_cnt[i]++;
                sum_r++;
                if (r_cnt[i] < a[i]) hr.push({ceil_div(a[i], r_cnt[i]), i});
            }
            int l = (int)max<long long>(1, sum_r - n);
            int r = min(m, t);
            seg.update(l, r, cur_max - cur_min);

            if (t < m && !pq.empty()) {
                int i = get<2>(pq.top());
                pq.pop();
                p[i]++;
                cur_min = min(cur_min, a[i] / p[i]);
                hi_pq.push({ceil_div(a[i], p[i]), i});
                if (p[i] < a[i]) {
                    pq.push({a[i] / (p[i] + 1), ceil_div(a[i], p[i]), i});
                }
            }
        }
    }

    for (int k = 1; k <= m; k++) {
        if (k > 1) cout << ' ';
        cout << seg.get(k);
    }
    cout << '\n';
    return 0;
}
