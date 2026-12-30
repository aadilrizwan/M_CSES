// Problem: List Removals
// Problem Link: https://cses.fi/problemset/task/1749
// Approach: Fenwick tree storing 1 for remaining elements; use binary lifting on the BIT to find and remove the p-th element.
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> f;
    BIT(int n) : n(n), f(n + 1, 0) {}
    void add(int i, int v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }
    int kth(int k) {
        int pos = 0;
        for (int pw = 1 << 18; pw > 0; pw >>= 1) {
            if (pos + pw <= n && f[pos + pw] < k) {
                pos += pw;
                k -= f[pos];
            }
        }
        return pos + 1;
    }
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<int> x(n + 1);
    BIT bit(n);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        bit.add(i, 1);
    }
    for (int i = 0; i < n; i++) {
        int p; cin >> p;
        int idx = bit.kth(p);
        cout << x[idx] << (i + 1 == n ? '\n' : ' ');
        bit.add(idx, -1);
    }
    return 0;
}
