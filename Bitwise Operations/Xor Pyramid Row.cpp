// Problem: Xor Pyramid Row
// Problem Link: https://cses.fi/problemset/task/3195
// Approach: Advance up d = n - k rows in binary using (x+1)^(2^b) = x^(2^b) + 1 (mod 2).
// TC: O(n log n)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int d = n - k;
    int len = n;
    for (int b = 0; (1 << b) <= d; ++b) {
        if ((d >> b) & 1) {
            int step = 1 << b;
            for (int i = 0; i < len - step; ++i) {
                a[i] ^= a[i + step];
            }
            len -= step;
        }
    }

    for (int i = 0; i < k; ++i) {
        if (i) cout << ' ';
        cout << a[i];
    }
    cout << '\n';
    return 0;
}
