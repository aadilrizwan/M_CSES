// Problem: Pyramid Array
// Problem Link: https://cses.fi/problemset/task/1747
// Approach: Process elements from smallest to largest; each element independently moves past the remaining larger elements either to the left end or to the right end, choosing the smaller side. Maintain active counts with a Fenwick tree.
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
        int r = 0;
        for (; i > 0; i -= i & -i) r += t[i];
        return r;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    BIT bit(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i + 1;
        bit.add(i + 1, 1);
    }
    sort(a.begin(), a.end());

    long long ans = 0;
    int rem = n;
    for (auto [val, pos] : a) {
        bit.add(pos, -1);
        rem--;
        int left = bit.sum(pos - 1);
        int right = rem - left;
        ans += min(left, right);
    }

    cout << ans << '\n';
    return 0;
}
