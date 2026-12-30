// Problem: Dynamic Connectivity
// Problem Link: https://cses.fi/problemset/task/2133
// Approach: Offline segment tree over event times [0, k] paired with a rollback union-by-size DSU to track component counts.
// TC: O((m + k) log k * log n)
// SC: O((m + k) log k + n)

#include <bits/stdc++.h>
using namespace std;

struct RollbackDSU {
    vector<int> p, sz;
    vector<pair<int, int>> hist;
    int comps;

    RollbackDSU(int n) : p(n + 1), sz(n + 1, 1), comps(n) {
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) const {
        while (p[x] != x) x = p[x];
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            hist.push_back({-1, -1});
            return;
        }
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        comps--;
        hist.push_back({a, b});
    }

    int snapshot() const { return (int)hist.size(); }

    void rollback(int snap) {
        while ((int)hist.size() > snap) {
            auto [a, b] = hist.back();
            hist.pop_back();
            if (a != -1) {
                sz[a] -= sz[b];
                p[b] = b;
                comps++;
            }
        }
    }
};

struct EdgeEvent {
    int u, v, t;
    bool operator<(const EdgeEvent& o) const {
        if (u != o.u) return u < o.u;
        if (v != o.v) return v < o.v;
        return t < o.t;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<EdgeEvent> events;
    events.reserve(m + k);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        events.push_back({a, b, 0});
    }
    for (int i = 1; i <= k; i++) {
        int type, a, b;
        cin >> type >> a >> b;
        if (a > b) swap(a, b);
        events.push_back({a, b, i});
    }

    sort(events.begin(), events.end());

    vector<vector<pair<int, int>>> seg(4 * (k + 1));
    auto add_range = [&](auto& self, int idx, int l, int r, int ql, int qr, pair<int, int> e) -> void {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) {
            seg[idx].push_back(e);
            return;
        }
        int mid = (l + r) >> 1;
        self(self, idx << 1, l, mid, ql, qr, e);
        self(self, idx << 1 | 1, mid + 1, r, ql, qr, e);
    };

    for (size_t i = 0; i < events.size(); ) {
        size_t j = i;
        while (j < events.size() && events[j].u == events[i].u && events[j].v == events[i].v) {
            j++;
        }
        for (size_t t = i; t < j; t += 2) {
            int l = events[t].t;
            int r = (t + 1 < j) ? (events[t + 1].t - 1) : k;
            if (l <= r) add_range(add_range, 1, 0, k, l, r, {events[t].u, events[t].v});
        }
        i = j;
    }

    RollbackDSU dsu(n);
    vector<int> ans(k + 1);

    auto dfs = [&](auto& self, int idx, int l, int r) -> void {
        int snap = dsu.snapshot();
        for (auto [u, v] : seg[idx]) {
            dsu.unite(u, v);
        }
        if (l == r) {
            ans[l] = dsu.comps;
        } else {
            int mid = (l + r) >> 1;
            self(self, idx << 1, l, mid);
            self(self, idx << 1 | 1, mid + 1, r);
        }
        dsu.rollback(snap);
    };

    dfs(dfs, 1, 0, k);

    for (int i = 0; i <= k; i++) {
        cout << ans[i] << (i == k ? '\n' : ' ');
    }
    return 0;
}
