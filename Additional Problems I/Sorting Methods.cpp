// Problem: Sorting Methods
// Problem Link: https://cses.fi/problemset/task/1162
// Approach: (1) Adjacent swaps = inversion count via Fenwick tree; (2) Any swaps = n - cycle count; (3) Move to any position = n - LIS; (4) Move to front = n - longest suffix (k..n) already in increasing order of positions.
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
    vector<int> a(n + 1), pos(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }

    // 1. Adjacent swaps = inversions
    BIT bit(n);
    long long inv = 0;
    for (int i = 1; i <= n; i++) {
        inv += (i - 1) - bit.sum(a[i]);
        bit.add(a[i], 1);
    }

    // 2. Any swaps = n - cycles
    vector<bool> vis(n + 1, false);
    int cycles = 0;
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            cycles++;
            for (int cur = i; !vis[cur]; cur = a[cur]) vis[cur] = true;
        }
    }
    int any_swaps = n - cycles;

    // 3. Move anywhere = n - LIS
    vector<int> tails;
    tails.reserve(n);
    for (int i = 1; i <= n; i++) {
        auto it = lower_bound(tails.begin(), tails.end(), a[i]);
        if (it == tails.end()) tails.push_back(a[i]);
        else *it = a[i];
    }
    int move_any = n - (int)tails.size();

    // 4. Move to front = n - longest increasing-position suffix k..n
    int stay = 1;
    for (int v = n - 1; v >= 1; v--) {
        if (pos[v] < pos[v + 1]) stay++;
        else break;
    }
    int move_front = n - stay;

    cout << inv << ' ' << any_swaps << ' ' << move_any << ' ' << move_front << '\n';
    return 0;
}
