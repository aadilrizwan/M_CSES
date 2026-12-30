// Problem: Line Segment Intersection
// Problem Link: https://cses.fi/problemset/task/2190
// Approach: Cross-product orientation tests with collinear bounding-box overlap check
// TC: O(1) per test case
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
};

int sgn(__int128 v) { return (v > 0) - (v < 0); }

int orient(const P& a, const P& b, const P& c) {
    return sgn((__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x));
}

bool on_seg(const P& a, const P& b, const P& c) {
    return min(a.x, b.x) <= c.x && c.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= c.y && c.y <= max(a.y, b.y);
}

bool intersects(const P& a, const P& b, const P& c, const P& d) {
    int o1 = orient(a, b, c);
    int o2 = orient(a, b, d);
    int o3 = orient(c, d, a);
    int o4 = orient(c, d, b);
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && on_seg(a, b, c)) return true;
    if (o2 == 0 && on_seg(a, b, d)) return true;
    if (o3 == 0 && on_seg(c, d, a)) return true;
    if (o4 == 0 && on_seg(c, d, b)) return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        P a, b, c, d;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y >> d.x >> d.y;
        cout << (intersects(a, b, c, d) ? "YES\n" : "NO\n");
    }
    return 0;
}
