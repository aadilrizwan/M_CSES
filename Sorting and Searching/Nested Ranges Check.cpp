// Problem: Nested Ranges Check
// Problem Link: https://cses.fi/problemset/task/2168
// Approach: Sort by left ascending, right descending. Sweep right-to-left for "contains" and left-to-right for "contained".
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

struct Range {
    int l, r, id;
};

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; cin >> n;
    vector<Range> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].l >> a[i].r;
        a[i].id = i;
    }
    sort(a.begin(), a.end(), [](const Range &x, const Range &y) {
        if (x.l != y.l) return x.l < y.l;
        return x.r > y.r;
    });
    vector<int> contains(n, 0), contained(n, 0);
    int maxR = 0;
    for (int i = 0; i < n; i++) {
        if (a[i].r <= maxR) contained[a[i].id] = 1;
        maxR = max(maxR, a[i].r);
    }
    int minR = INT_MAX;
    for (int i = n - 1; i >= 0; i--) {
        if (a[i].r >= minR) contains[a[i].id] = 1;
        minR = min(minR, a[i].r);
    }
    for (int i = 0; i < n; i++) cout << contains[i] << (i + 1 == n ? '\n' : ' ');
    for (int i = 0; i < n; i++) cout << contained[i] << (i + 1 == n ? '\n' : ' ');
    return 0;
}
