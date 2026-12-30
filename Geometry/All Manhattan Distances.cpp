// Problem: All Manhattan Distances
// Problem Link: https://cses.fi/problemset/task/3411
// Approach: Separate x and y coordinates, sort each, and sum pairwise differences in 128-bit arithmetic
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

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

__int128 axis_sum(vector<long long>& a) {
    sort(a.begin(), a.end());
    __int128 pref = 0, total = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        total += (__int128)a[i] * i - pref;
        pref += a[i];
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> xs(n), ys(n);
    for (int i = 0; i < n; ++i) cin >> xs[i] >> ys[i];

    print_i128(axis_sum(xs) + axis_sum(ys));
    cout << '\n';
    return 0;
}
