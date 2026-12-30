// Problem: Maximum Manhattan Distances
// Problem Link: https://cses.fi/problemset/task/3410
// Approach: Rotate coordinates to (x+y, x-y) and track running min and max
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long mn_s = LLONG_MAX, mx_s = LLONG_MIN;
    long long mn_d = LLONG_MAX, mx_d = LLONG_MIN;
    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        long long s = x + y, d = x - y;
        mn_s = min(mn_s, s);
        mx_s = max(mx_s, s);
        mn_d = min(mn_d, d);
        mx_d = max(mx_d, d);
        cout << max(mx_s - mn_s, mx_d - mn_d) << '\n';
    }
    return 0;
}
