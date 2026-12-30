// Problem: Colored Chairs
// Problem Link: https://cses.fi/problemset/task/3273
// Approach: Binary search on [1, n+1] using alternating-color parity invariant (<= 19 queries).
// TC: O(log n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

static int ask(int i) {
    cout << "? " << i << endl;
    char c;
    if (!(cin >> c)) exit(0);
    return (c == 'R') ? 1 : 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int c1 = ask(1);
    int lo = 1, hi = n + 1;
    int p_lo = c1 ^ (lo & 1);
    // Chair n+1 is chair 1 with opposite index parity since n is odd.

    while (hi - lo > 1) {
        int mid = (lo + hi) >> 1;
        int c_mid = ask(mid);
        int p_mid = c_mid ^ (mid & 1);
        if (p_mid != p_lo) {
            hi = mid;
        } else {
            lo = mid;
            p_lo = p_mid;
        }
    }

    cout << "! " << lo << endl;
    return 0;
}
