// Problem: Nested Ranges Count
// Problem Link: https://cses.fi/problemset/task/2169
// Approach: Coordinate-compress right endpoints and use a Fenwick tree while sweeping sorted ranges (l asc, r desc).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Range {
    int l, r, id;
};

struct BIT {
    int n;
    vector<int> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, int d) { for (; i <= n; i += i & -i) f[i] += d; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += f[i]; return s; }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<Range> a(n);
    vector<int> rs(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].l >> a[i].r;
        a[i].id = i;
        rs[i] = a[i].r;
    }
    sort(rs.begin(), rs.end());
    rs.erase(unique(rs.begin(), rs.end()), rs.end());
    int m = (int)rs.size();
    auto comp = [&](int r) {
        return (int)(lower_bound(rs.begin(), rs.end(), r) - rs.begin()) + 1;
    };
    sort(a.begin(), a.end(), [](const Range &x, const Range &y) {
        if (x.l != y.l) return x.l < y.l;
        return x.r > y.r;
    });
    vector<int> contains(n), contained(n);
    BIT bit1(m);
    for (int i = 0; i < n; i++) {
        int cr = comp(a[i].r);
        // Count earlier ranges with r >= a[i].r
        contained[a[i].id] = i - bit1.sum(cr - 1);
        bit1.add(cr, 1);
    }
    BIT bit2(m);
    for (int i = n - 1; i >= 0; i--) {
        int cr = comp(a[i].r);
        // Count later ranges with r <= a[i].r
        contains[a[i].id] = bit2.sum(cr);
        bit2.add(cr, 1);
    }
    for (int i = 0; i < n; i++) cout << contains[i] << (i + 1 == n ? '\n' : ' ');
    for (int i = 0; i < n; i++) cout << contained[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
