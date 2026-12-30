// Problem: Removing Digits II
// Problem Link: https://cses.fi/problemset/task/2174
// Approach: Precompute greedy digit-subtraction transitions dp[k][m][s] over blocks of k nines followed by ones digit s with prefix max digit m, then jump across trailing-nine blocks.
// TC: O(log^2 n)
// SC: O(log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    pair<long long, int> dp[19][10][10];
    for (int m = 1; m <= 9; m++) {
        for (int s = 0; s <= 9; s++) {
            long long steps = 0;
            int cur = s;
            while (cur >= 0) {
                cur -= max(m, cur);
                steps++;
            }
            dp[0][m][s] = {steps, cur + 10};
        }
    }
    for (int k = 1; k <= 18; k++) {
        for (int m = 1; m <= 9; m++) {
            for (int s = 0; s <= 9; s++) {
                long long steps = 0;
                int cur = s;
                for (int dig = 9; dig >= 0; dig--) {
                    auto [st, ns] = dp[k - 1][max(m, dig)][cur];
                    steps += st;
                    cur = ns;
                }
                dp[k][m][s] = {steps, cur};
            }
        }
    }

    long long pow10[19];
    pow10[0] = 1;
    for (int i = 1; i <= 18; i++) pow10[i] = pow10[i - 1] * 10;

    auto max_digit = [](long long x) {
        int m = 0;
        while (x > 0) {
            m = max(m, (int)(x % 10));
            x /= 10;
        }
        return m;
    };

    long long ans = 0;
    while (n >= 10) {
        long long t = n / 10;
        int k = 0;
        while (t >= 10 && t % 10 == 9) {
            k++;
            t /= 10;
        }
        int m = max_digit(t);
        auto [st, ns] = dp[k][m][n % 10];
        ans += st;
        n = t * pow10[k + 1] - 10 + ns;
    }
    if (n > 0) ans++;
    cout << ans << '\n';
    return 0;
}
