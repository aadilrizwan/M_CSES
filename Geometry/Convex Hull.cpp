// Problem: Convex Hull
// Problem Link: https://cses.fi/problemset/task/2195
// Approach: Andrew's monotone chain retaining all collinear boundary vertices
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
};

__int128 cross(const P& a, const P& b, const P& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<P> pts(n);
    for (int i = 0; i < n; ++i) cin >> pts[i].x >> pts[i].y;

    sort(pts.begin(), pts.end(), [](const P& a, const P& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });

    bool all_collinear = true;
    for (int i = 2; i < n; ++i) {
        if (cross(pts[0], pts[n - 1], pts[i]) != 0) {
            all_collinear = false;
            break;
        }
    }

    vector<P> hull;
    if (all_collinear) {
        hull = pts;
    } else {
        vector<P> lower, upper;
        for (const auto& p : pts) {
            while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), p) < 0) {
                lower.pop_back();
            }
            lower.push_back(p);
        }
        for (int i = n - 1; i >= 0; --i) {
            const auto& p = pts[i];
            while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), p) < 0) {
                upper.pop_back();
            }
            upper.push_back(p);
        }
        lower.pop_back();
        upper.pop_back();
        hull = lower;
        hull.insert(hull.end(), upper.begin(), upper.end());
    }

    cout << hull.size() << '\n';
    for (const auto& p : hull) {
        cout << p.x << ' ' << p.y << '\n';
    }
    return 0;
}
