// Problem: Bouncing Ball Steps
// Problem Link: https://cses.fi/problemset/task/3215
// Approach: Fold each axis independently modulo 2*(n-1) and 2*(m-1); count bounces via inclusion-exclusion subtracting corner hits.
// TC: O(t log(min(n, m)))
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n, m, k;
        cin >> n >> m >> k;
        long long R = n - 1, C = m - 1;
        long long g = std::gcd(R, C);
        long long L = (R / g) * C;

        long long r = k % (2 * R);
        if (r > R) r = 2 * R - r;
        long long c = k % (2 * C);
        if (c > C) c = 2 * C - c;

        long long bounces = k / R + k / C - k / L;
        cout << r + 1 << ' ' << c + 1 << ' ' << bounces << '\n';
    }
    return 0;
}
