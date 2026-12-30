// Problem: Nearest Campsites II
// Problem Link: https://cses.fi/problemset/task/3307
// Approach: Decompose Manhattan distance into 4 quadrants by flipping x/y signs; sweep by x with a coordinate-compressed prefix-max Fenwick tree on y to find the nearest reserved campsite distance for each free campsite.
// TC: O((n + m) log(n + m))
// SC: O(n + m)

#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y, id; // id == -1 for reserved, >= 0 for free
};

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, INT_MIN) {}
    void reset() { fill(t.begin(), t.end(), INT_MIN); }
    void update(int i, int val) {
        for (; i <= n; i += i & -i) t[i] = max(t[i], val);
    }
    int query(int i) const {
        int res = INT_MIN;
        for (; i > 0; i -= i & -i) res = max(res, t[i]);
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Point> base(n + m);
    for (int i = 0; i < n; i++) {
        cin >> base[i].x >> base[i].y;
        base[i].id = -1;
    }
    for (int i = 0; i < m; i++) {
        cin >> base[n + i].x >> base[n + i].y;
        base[n + i].id = i;
    }

    vector<int> best(m, INT_MAX);
    vector<Point> pts(n + m);
    vector<int> ys(n + m);
    BIT bit(n + m);

    for (int fx = 0; fx < 2; fx++) {
        for (int fy = 0; fy < 2; fy++) {
            ys.resize(n + m);
            for (int i = 0; i < n + m; i++) {
                pts[i].x = fx ? -base[i].x : base[i].x;
                pts[i].y = fy ? -base[i].y : base[i].y;
                pts[i].id = base[i].id;
                ys[i] = pts[i].y;
            }
            sort(ys.begin(), ys.end());
            ys.erase(unique(ys.begin(), ys.end()), ys.end());
            sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
                if (a.x != b.x) return a.x < b.x;
                return a.id < b.id;
            });

            bit.reset();
            for (const auto& p : pts) {
                int cy = (int)(lower_bound(ys.begin(), ys.end(), p.y) - ys.begin()) + 1;
                if (p.id == -1) {
                    bit.update(cy, p.x + p.y);
                } else {
                    int mx = bit.query(cy);
                    if (mx != INT_MIN) {
                        best[p.id] = min(best[p.id], (p.x + p.y) - mx);
                    }
                }
            }
        }
    }

    for (int i = 0; i < m; i++) {
        if (i) cout << ' ';
        cout << best[i];
    }
    cout << '\n';
    return 0;
}
