// Problem: Sliding Window Cost
// Problem Link: https://cses.fi/problemset/task/1077
// Approach: Two balanced multisets tracking sums of both halves around the window median.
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
    long long sum_lo = 0, sum_hi = 0;

    auto rebalance = [&]() {
        while (lo.size() > hi.size() + 1) {
            auto it = prev(lo.end());
            sum_lo -= *it;
            sum_hi += *it;
            hi.insert(*it);
            lo.erase(it);
        }
        while (lo.size() < hi.size()) {
            auto it = hi.begin();
            sum_hi -= *it;
            sum_lo += *it;
            lo.insert(*it);
            hi.erase(it);
        }
    };

    auto add = [&](int v) {
        if (lo.empty() || v <= *lo.rbegin()) {
            lo.insert(v);
            sum_lo += v;
        } else {
            hi.insert(v);
            sum_hi += v;
        }
        rebalance();
    };

    auto rem = [&](int v) {
        auto it = lo.find(v);
        if (it != lo.end()) {
            sum_lo -= v;
            lo.erase(it);
        } else {
            sum_hi -= v;
            hi.erase(hi.find(v));
        }
        rebalance();
    };

    for (int i = 0; i < n; ++i) {
        add(a[i]);
        if (i >= k) rem(a[i - k]);
        if (i >= k - 1) {
            long long med = *lo.rbegin();
            long long cost = med * (long long)lo.size() - sum_lo + sum_hi - med * (long long)hi.size();
            if (i > k - 1) cout << ' ';
            cout << cost;
        }
    }
    cout << '\n';
    return 0;
}
