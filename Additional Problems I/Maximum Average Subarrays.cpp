// Problem: Maximum Average Subarrays
// Problem Link: https://cses.fi/problemset/task/3301
// Approach: Maintain the strictly convex lower hull of prefix sum points (i, P[i]). When inserting Q = (i, P[i]), pop collinear or right-turning points; the point immediately before Q on the hull yields the maximum average subarray ending at i, breaking ties toward the longest length.
// TC: O(n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> hull_x;
    vector<long long> hull_y;
    hull_x.reserve(n + 1);
    hull_y.reserve(n + 1);
    hull_x.push_back(0);
    hull_y.push_back(0);

    auto cross = [](int ax, long long ay, int bx, long long by, int cx, long long cy) {
        return (long long)(bx - ax) * (cy - ay) - (by - ay) * (long long)(cx - ax);
    };

    long long pref = 0;
    for (int i = 1; i <= n; i++) {
        long long x;
        cin >> x;
        pref += x;

        while (hull_x.size() >= 2) {
            int sz = (int)hull_x.size();
            if (cross(hull_x[sz - 2], hull_y[sz - 2], hull_x[sz - 1], hull_y[sz - 1], i, pref) <= 0) {
                hull_x.pop_back();
                hull_y.pop_back();
            } else {
                break;
            }
        }

        if (i > 1) cout << ' ';
        cout << (i - hull_x.back());
        hull_x.push_back(i);
        hull_y.push_back(pref);
    }
    cout << '\n';
    return 0;
}
