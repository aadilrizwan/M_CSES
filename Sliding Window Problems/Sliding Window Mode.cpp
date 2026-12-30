// Problem: Sliding Window Mode
// Problem Link: https://cses.fi/problemset/task/3224
// Approach: Coordinate compression + frequency array + ordered set of (-freq, val) pairs.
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
    set<pair<int, int>> st; // (-freq, value)

    auto add = [&](int idx) {
        int v = vals[idx];
        int c = cnt[idx];
        if (c > 0) st.erase({-c, v});
        cnt[idx] = c + 1;
        st.insert({-(c + 1), v});
    };

    auto rem = [&](int idx) {
        int v = vals[idx];
        int c = cnt[idx];
        st.erase({-c, v});
        cnt[idx] = c - 1;
        if (c - 1 > 0) st.insert({-(c - 1), v});
    };

    for (int i = 0; i < n; ++i) {
        add(id[i]);
        if (i >= k) rem(id[i - k]);
        if (i >= k - 1) {
            if (i > k - 1) cout << ' ';
            cout << st.begin()->second;
        }
    }
    cout << '\n';
    return 0;
}
