// Problem: Inversion Sorting
// Problem Link: https://cses.fi/problemset/task/3140
// Approach: Insertion sort via prefix reversals using exact inversion delta (<= 4n - 5 ops).
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

static long long rev_op(int l, int r) {
    cout << l << ' ' << r << endl;
    long long inv;
    if (!(cin >> inv)) exit(0);
    if (inv == 0) exit(0);
    return inv;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    // Query initial inversion count with a no-op reversal.
    long long cur_inv = rev_op(1, 1);

    for (int i = 2; i <= n; ++i) {
        long long inv_after = rev_op(1, i);
        long long pairs = 1LL * i * (i - 1) / 2;
        long long c = (pairs - (inv_after - cur_inv)) / 2;
        cur_inv = inv_after;

        if (c == 0) {
            // a[i] is already the largest in [1..i]; undo reversal.
            cur_inv = rev_op(1, i);
        } else if (c == i - 1) {
            // a[i] belongs at index 1; reverse [2..i] to restore [1..i-1].
            if (i > 2) cur_inv = rev_op(2, i);
        } else {
            int p = (int)(i - c);
            cur_inv = rev_op(1, i);
            cur_inv = rev_op(p, i);
            if (p + 1 < i) cur_inv = rev_op(p + 1, i);
        }
    }

    return 0;
}
