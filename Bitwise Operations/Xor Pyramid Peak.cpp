// Problem: Xor Pyramid Peak
// Problem Link: https://cses.fi/problemset/task/2419
// Approach: By Lucas's theorem, C(n-1, i) is odd iff i is a submask of n-1.
// TC: O(n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    int mask = n - 1;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if ((i & mask) == i) ans ^= x;
    }

    cout << ans << '\n';
    return 0;
}
