// Problem: Throwing Dice
// Problem Link: https://cses.fi/problemset/task/1096
// Approach: 6x6 matrix exponentiation for the linear recurrence dp[n] = sum_{i=1}^6 dp[n-i]
// TC: O(6^3 log n)
// SC: O(6^2)

#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;
using Mat = array<array<long long, 6>, 6>;

Mat mul(const Mat& a, const Mat& b) {
    Mat c{};
    for (int i = 0; i < 6; ++i) {
        for (int k = 0; k < 6; ++k) {
            if (a[i][k] == 0) continue;
            for (int j = 0; j < 6; ++j) {
                c[i][j] = (c[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    Mat base{};
    for (int j = 0; j < 6; ++j) base[0][j] = 1;
    for (int i = 1; i < 6; ++i) base[i][i - 1] = 1;

    Mat res{};
    for (int i = 0; i < 6; ++i) res[i][i] = 1;

    while (n > 0) {
        if (n & 1) res = mul(res, base);
        base = mul(base, base);
        n >>= 1;
    }

    cout << res[0][0] << '\n';
    return 0;
}
