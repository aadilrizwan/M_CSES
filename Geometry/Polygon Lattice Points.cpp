// Problem: Polygon Lattice Points
// Problem Link: https://cses.fi/problemset/task/2193
// Approach: Shoelace formula for 2*A, edge GCD sum for B, Pick's theorem for I
// TC: O(n log C)
// SC: O(n)

#include <bits/stdc++.h>
using namespace std;

void print_i128(__int128 v) {
    if (v == 0) {
        cout << '0';
        return;
    }
    if (v < 0) {
        cout << '-';
        v = -v;
    }
    string s;
    while (v > 0) {
        s.push_back(char('0' + (int)(v % 10)));
        v /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];

    __int128 area2 = 0, boundary = 0;
    for (int i = 0; i < n; ++i) {
        int j = (i + 1 == n ? 0 : i + 1);
        area2 += (__int128)x[i] * y[j] - (__int128)x[j] * y[i];
        boundary += std::gcd(llabs(x[j] - x[i]), llabs(y[j] - y[i]));
    }
    if (area2 < 0) area2 = -area2;
    __int128 interior = (area2 - boundary + 2) / 2;

    print_i128(interior);
    cout << ' ';
    print_i128(boundary);
    cout << '\n';
    return 0;
}
