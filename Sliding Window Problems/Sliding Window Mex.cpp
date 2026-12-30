// Problem: Sliding Window Mex
// Problem Link: https://cses.fi/problemset/task/3219
// Approach: Track frequencies in [0, k] and maintain absent values in an ordered set.
// TC: O(n log k)
// SC: O(k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> cnt(k + 1, 0);
    set<int> missing;
    for (int i = 0; i <= k; ++i) missing.insert(i);

    for (int i = 0; i < n; ++i) {
        if (a[i] <= k) {
            if (cnt[a[i]]++ == 0) missing.erase(a[i]);
        }
        if (i >= k && a[i - k] <= k) {
            if (--cnt[a[i - k]] == 0) missing.insert(a[i - k]);
        }
        if (i >= k - 1) {
            if (i > k - 1) cout << ' ';
            cout << *missing.begin();
        }
    }
    cout << '\n';
    return 0;
}
