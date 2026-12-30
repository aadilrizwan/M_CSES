// Problem: Sliding Window Inversions
// Problem Link: https://cses.fi/problemset/task/3223
// Approach: Coordinate compression + Fenwick tree maintaining inversion count as window slides.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> t;
    BIT(int n) : n(n), t(n + 1, 0) {}
    void add(int i, int d) {
        for (; i <= n; i += i & -i) t[i] += d;
    }
    int sum(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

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
        id[i] = (int)(lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin()) + 1;
    }

    BIT bit((int)vals.size());
    long long inv = 0;
    int sz = 0;

    for (int i = 0; i < n; ++i) {
        if (i >= k) {
            int rem_v = id[i - k];
            inv -= bit.sum(rem_v - 1);
            bit.add(rem_v, -1);
            --sz;
        }
        int add_v = id[i];
        inv += sz - bit.sum(add_v);
        bit.add(add_v, 1);
        ++sz;

        if (i >= k - 1) {
            if (i > k - 1) cout << ' ';
            cout << inv;
        }
    }
    cout << '\n';
    return 0;
}
