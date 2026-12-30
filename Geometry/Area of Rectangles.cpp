// Problem: Area of Rectangles
// Problem Link: https://cses.fi/problemset/task/1741
// Approach: Sweep line over x-coordinates with coordinate-compressed segment tree tracking union length
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Event {
    long long x;
    int y1, y2, delta;
    bool operator<(const Event& o) const { return x < o.x; }
};

vector<long long> ys;
vector<int> cnt;
vector<long long> len;

void pull(int node, int l, int r) {
    if (cnt[node] > 0) {
        len[node] = ys[r] - ys[l];
    } else if (r - l == 1) {
        len[node] = 0;
    } else {
        len[node] = len[node << 1] + len[node << 1 | 1];
    }
}

void update(int node, int l, int r, int ql, int qr, int delta) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
        cnt[node] += delta;
        pull(node, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(node << 1, l, mid, ql, qr, delta);
    update(node << 1 | 1, mid, r, ql, qr, delta);
    pull(node, l, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<tuple<long long, long long, long long, long long>> rects;
    rects.reserve(n);
    ys.reserve(2 * n);

    for (int i = 0; i < n; ++i) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        if (x1 == x2 || y1 == y2) continue;
        rects.emplace_back(x1, y1, x2, y2);
        ys.push_back(y1);
        ys.push_back(y2);
    }

    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    int m = (int)ys.size();
    if (m <= 1) {
        cout << 0 << '\n';
        return 0;
    }

    vector<Event> events;
    events.reserve(2 * rects.size());
    for (auto [x1, y1, x2, y2] : rects) {
        int i1 = (int)(lower_bound(ys.begin(), ys.end(), y1) - ys.begin());
        int i2 = (int)(lower_bound(ys.begin(), ys.end(), y2) - ys.begin());
        events.push_back({x1, i1, i2, 1});
        events.push_back({x2, i1, i2, -1});
    }
    sort(events.begin(), events.end());

    cnt.assign(4 * m, 0);
    len.assign(4 * m, 0);

    long long area = 0;
    long long prev_x = events[0].x;
    for (size_t i = 0; i < events.size(); ) {
        long long cur_x = events[i].x;
        area += (cur_x - prev_x) * len[1];
        while (i < events.size() && events[i].x == cur_x) {
            update(1, 0, m - 1, events[i].y1, events[i].y2, events[i].delta);
            ++i;
        }
        prev_x = cur_x;
    }

    cout << area << '\n';
    return 0;
}
