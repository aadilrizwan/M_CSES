// Problem: Meet in the Middle
// Problem Link: https://cses.fi/problemset/task/1628
// Approach: Split array into two halves, generate all subset sums <= x for each half, sort, and count matching pairs with two pointers.
// TC: O(n * 2^(n/2))
// SC: O(2^(n/2))

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    int mid = n / 2;
    auto gen = [&](int l, int r) {
        vector<long long> sums = {0};
        sums.reserve(1 << (r - l));
        for (int i = l; i < r; i++) {
            int sz = (int)sums.size();
            for (int j = 0; j < sz; j++) {
                long long ns = sums[j] + a[i];
                if (ns <= x) sums.push_back(ns);
            }
        }
        sort(sums.begin(), sums.end());
        return sums;
    };

    vector<long long> left = gen(0, mid);
    vector<long long> right = gen(mid, n);

    long long ans = 0;
    int i = 0, j = (int)right.size() - 1;
    while (i < (int)left.size() && j >= 0) {
        long long s = left[i] + right[j];
        if (s < x) {
            i++;
        } else if (s > x) {
            j--;
        } else {
            long long vl = left[i], vr = right[j];
            long long cl = 0, cr = 0;
            while (i < (int)left.size() && left[i] == vl) {
                cl++;
                i++;
            }
            while (j >= 0 && right[j] == vr) {
                cr++;
                j--;
            }
            ans += cl * cr;
        }
    }

    cout << ans << '\n';
    return 0;
}
