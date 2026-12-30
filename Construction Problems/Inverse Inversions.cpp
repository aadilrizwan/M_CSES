// Problem: Inverse Inversions
// Problem Link: https://cses.fi/problemset/task/2214
// Approach: Greedy construction from left to right using remaining range [lo, hi]; place hi if k >= hi - lo, else place lo.
// TC: O(n)
// SC: O(1) extra

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n; ll k; cin >> n >> k;
    int lo = 1, hi = n;
    for (int i = 0; i < n; i++) {
        ll rem = hi - lo;
        if (k >= rem) {
            cout << hi-- << (i + 1 == n ? '\n' : ' ');
            k -= rem;
        } else {
            cout << lo++ << (i + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}
