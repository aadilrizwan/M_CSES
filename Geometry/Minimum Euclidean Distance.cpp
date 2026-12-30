// Problem: Minimum Euclidean Distance
// Problem Link: https://cses.fi/problemset/task/2194
// Approach: Divide and conquer closest pair of points with 128-bit squared distances
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct P {
    long long x, y;
};

__int128 dist2(const P& a, const P& b) {
    __int128 dx = a.x - b.x;
    __int128 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

void print_i128(__int128 v) {
    if (v == 0) {
        cout << '0';
        return;
    }
    string s;
    while (v > 0) {
        s.push_back(char('0' + (int)(v % 10)));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

vector<P> pts, tmp;
__int128 best;

void solve(int l, int r) {
    if (r - l <= 3) {
        for (int i = l; i < r; ++i) {
            for (int j = i + 1; j < r; ++j) {
                __int128 d = dist2(pts[i], pts[j]);
                if (d < best) best = d;
            }
        }
        sort(pts.begin() + l, pts.begin() + r, [](const P& a, const P& b) {
            return a.y < b.y;
        });
        return;
    }

    int m = (l + r) >> 1;
    long long mx = pts[m].x;
    solve(l, m);
    solve(m, r);

    merge(pts.begin() + l, pts.begin() + m,
          pts.begin() + m, pts.begin() + r,
          tmp.begin(), [](const P& a, const P& b) { return a.y < b.y; });
    copy(tmp.begin(), tmp.begin() + (r - l), pts.begin() + l);

    int sz = 0;
    for (int i = l; i < r; ++i) {
        __int128 dx = pts[i].x - mx;
        if (dx * dx < best) {
            for (int j = sz - 1; j >= 0; --j) {
                __int128 dy = pts[i].y - tmp[j].y;
                if (dy * dy >= best) break;
                __int128 d = dist2(pts[i], tmp[j]);
                if (d < best) best = d;
            }
            tmp[sz++] = pts[i];
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    pts.resize(n);
    tmp.resize(n);
    for (int i = 0; i < n; ++i) cin >> pts[i].x >> pts[i].y;

    sort(pts.begin(), pts.end(), [](const P& a, const P& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });

    best = dist2(pts[0], pts[1]);
    solve(0, n);

    print_i128(best);
    cout << '\n';
    return 0;
}
