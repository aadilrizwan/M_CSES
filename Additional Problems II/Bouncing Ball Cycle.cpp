// Problem: Bouncing Ball Cycle
// Problem Link: https://cses.fi/problemset/task/3216
// Approach: Let R=n-1, C=m-1, g=gcd(R,C), r=R/g, c=C/g, L=g*r*c. Period is 2L; half-path visits L+1 timestamps minus (r-1)(c-1)/2 interior crossings.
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
        long long n, m;
        cin >> n >> m;
        long long R = n - 1, C = m - 1;
        long long g = std::gcd(R, C);
        long long r = R / g, c = C / g;
        long long L = r * C;

        long long steps = 2 * L;
        long long cells = L + 1 - (r - 1) * (c - 1) / 2;
        cout << steps << ' ' << cells << '\n';
    }
    return 0;
}
