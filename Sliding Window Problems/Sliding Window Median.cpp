// Problem: Sliding Window Median
// Problem Link: https://cses.fi/problemset/task/1076
// Approach: Two balanced multisets (lower half and upper half); median is *lo.rbegin().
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

    multiset<int> lo, hi;

    auto rebalance = [&]() {
        while (lo.size() > hi.size() + 1) {
            auto it = prev(lo.end());
            hi.insert(*it);
            lo.erase(it);
        }
        while (lo.size() < hi.size()) {
            auto it = hi.begin();
            lo.insert(*it);
            hi.erase(it);
        }
    };

    auto add = [&](int v) {
        if (lo.empty() || v <= *lo.rbegin()) lo.insert(v);
        else hi.insert(v);
        rebalance();
    };

    auto rem = [&](int v) {
        auto it = lo.find(v);
        if (it != lo.end()) lo.erase(it);
        else hi.erase(hi.find(v));
        rebalance();
    };

    for (int i = 0; i < n; ++i) {
        add(a[i]);
        if (i >= k) rem(a[i - k]);
        if (i >= k - 1) {
            if (i > k - 1) cout << ' ';
            cout << *lo.rbegin();
        }
    }
    cout << '\n';
    return 0;
}
