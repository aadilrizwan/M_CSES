// Problem: Candy Lottery
// Problem Link: https://cses.fi/problemset/task/1727
// Approach: Tail-sum formula E[max] = sum_{x=1}^k (1 - ((x-1)/k)^n) using long double
// TC: O(k * n)
// SC: O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    long double ans = 0.0L;
    for (int x = 1; x <= k; ++x) {
        long double p = 1.0L;
        long double base = (long double)(x - 1) / k;
        for (int i = 0; i < n; ++i) p *= base;
        ans += 1.0L - p;
    }

    cout << fixed << setprecision(6) << ans << '\n';
    return 0;
}
