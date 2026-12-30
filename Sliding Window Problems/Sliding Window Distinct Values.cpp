// Problem: Sliding Window Distinct Values
// Problem Link: https://cses.fi/problemset/task/3222
// Approach: Coordinate compression with a flat frequency array and sliding window counter.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    vector<int> id(n);
    for (int i = 0; i < n; ++i) {
        id[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin());
    }

    vector<int> cnt(vals.size(), 0);
    int distinct = 0;
    for (int i = 0; i < n; ++i) {
        if (cnt[id[i]]++ == 0) ++distinct;
        if (i >= k) {
            if (--cnt[id[i - k]] == 0) --distinct;
        }
        if (i >= k - 1) {
            if (i > k - 1) cout << ' ';
            cout << distinct;
        }
    }
    cout << '\n';
    return 0;
}
