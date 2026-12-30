// Problem: Point in Polygon
// Problem Link: https://cses.fi/problemset/task/2192
// Approach: Exact integer boundary check and horizontal ray-casting parity test
// TC: O(n * m)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
};

__int128 cross(const P& a, const P& b, const P& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

bool on_seg(const P& a, const P& b, const P& c) {
    return cross(a, b, c) == 0 &&
           min(a.x, b.x) <= c.x && c.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= c.y && c.y <= max(a.y, b.y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<P> poly(n);
    for (int i = 0; i < n; ++i) cin >> poly[i].x >> poly[i].y;

    while (m--) {
        P p;
        cin >> p.x >> p.y;
        bool boundary = false;
        int crossings = 0;
        for (int i = 0; i < n; ++i) {
            P a = poly[i];
            P b = poly[(i + 1 == n ? 0 : i + 1)];
            if (on_seg(a, b, p)) {
                boundary = true;
                break;
            }
            if (a.y > b.y) swap(a, b);
            if (a.y <= p.y && p.y < b.y && cross(a, b, p) > 0) {
                ++crossings;
            }
        }
        if (boundary) cout << "BOUNDARY\n";
        else cout << (crossings & 1 ? "INSIDE\n" : "OUTSIDE\n");
    }
    return 0;
}
