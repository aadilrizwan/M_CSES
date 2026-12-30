// Problem: Salary Queries
// Problem Link: https://cses.fi/problemset/task/1144
// Approach: Offline coordinate compression of all initial salaries, updates, and query bounds with a Fenwick tree for range counts.
// TC: O((n + q) log(n + q))
// SC: O(n + q)

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }
    int sum(int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }
    int rangeSum(int l, int r) {
        return l > r ? 0 : sum(r) - sum(l - 1);
    }
};

struct Query {
    char type;
    int a, b;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, q; cin >> n >> q;
    vector<int> p(n + 1);
    vector<int> coords;
    coords.reserve(n + 2 * q);
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        coords.push_back(p[i]);
    }
    vector<Query> qs(q);
    for (int i = 0; i < q; i++) {
        cin >> qs[i].type >> qs[i].a >> qs[i].b;
        if (qs[i].type == '!') {
            coords.push_back(qs[i].b);
        } else {
            coords.push_back(qs[i].a);
            coords.push_back(qs[i].b);
        }
    }
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    auto id = [&](int x) {
        return (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin()) + 1;
    };
    BIT bit((int)coords.size());
    for (int i = 1; i <= n; i++) bit.add(id(p[i]), 1);
    for (const auto& qu : qs) {
        if (qu.type == '!') {
            bit.add(id(p[qu.a]), -1);
            p[qu.a] = qu.b;
            bit.add(id(p[qu.a]), 1);
        } else {
            cout << bit.rangeSum(id(qu.a), id(qu.b)) << '\n';
        }
    }
    return 0;
}
