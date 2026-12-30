// Problem: Sum of Four Squares
// Problem Link: https://cses.fi/problemset/task/3355
// Approach: Precompute representable sums of two squares up to max(n), then match s + (n - s) = n
// TC: O(max(n) + sum(n))
// SC: O(max(n))

#include <bits/stdc++.h>
using namespace std;

int isqrt(int x) {
    int r = int(sqrt(double(x)));
    while (1LL * (r + 1) * (r + 1) <= x) ++r;
    while (1LL * r * r > x) --r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    vector<int> queries(t);
    int max_n = 0;
    for (int i = 0; i < t; ++i) {
        cin >> queries[i];
        max_n = max(max_n, queries[i]);
    }

    vector<int16_t> sq1(max_n + 1, -1);
    for (int a = 0; a * a <= max_n; ++a) {
        int aa = a * a;
        for (int b = a; aa + b * b <= max_n; ++b) {
            sq1[aa + b * b] = static_cast<int16_t>(a);
        }
    }

    for (int n : queries) {
        int shift = 0;
        int m = n;
        while (m > 0 && (m & 3) == 0) {
            m >>= 2;
            ++shift;
        }
        int mult = 1 << shift;
        for (int s = 0; s <= m / 2; ++s) {
            if (sq1[s] != -1 && sq1[m - s] != -1) {
                int a = sq1[s];
                int b = isqrt(s - a * a);
                int c = sq1[m - s];
                int d = isqrt(m - s - c * c);
                cout << a * mult << ' ' << b * mult << ' ' << c * mult << ' ' << d * mult << '\n';
                break;
            }
        }
    }
    return 0;
}
